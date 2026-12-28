/*
 * Plays the game's MIDI tunes without Windows' MIDI player, which can take many seconds to start.
 *
 * The instruments are the ones that Windows' own player uses: the file gm.dls, which is part of
 * Windows. synth.cpp makes the sound, and it goes out as an ordinary wave, a little at a time.
 * TuneCommand takes the same commands as mciSendCommand and sends the same MM_MCINOTIFY messages.
 */
#include <windows.h>
#include <mmsystem.h>

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "display.h"
#include "synth.h"

static const int BLOCKS = 4;
static const int BLOCK_FRAMES = synth::Player::RATE / 25;       /* 40 ms, so 160 ms lie ready */

static synth::Bank g_bank;
static CRITICAL_SECTION g_lock;

/* guarded by g_lock */
static std::unique_ptr<synth::Player> g_player;     /* the tune that sounds */
static MCIDEVICEID g_playing;                       /* its device */
static HWND g_notify;                               /* who wants to know when it ends */

/* used by the music thread only */
static std::map<MCIDEVICEID, synth::Tune> g_tunes;
static MCIDEVICEID g_last;

static bool ReadFileWhole(const std::string &path, std::vector<uint8_t> &data)
{
    const HANDLE file = CreateFileA(path.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    DWORD read = 0;
    const DWORD size = GetFileSize(file, NULL);
    if (size != INVALID_FILE_SIZE)
    {
        data.resize(size);
        if (!ReadFile(file, data.data(), size, &read, NULL))
            read = 0;
    }
    CloseHandle(file);
    return read && read == size;
}

static bool LoadInstruments()
{
    char windows[MAX_PATH];
    if (!GetWindowsDirectoryA(windows, sizeof(windows)))
        return false;
    /* To a 32-bit program System32 is another folder; Sysnative is the real one. */
    for (const char *folder : { "\\System32\\drivers\\gm.dls", "\\Sysnative\\drivers\\gm.dls" })
    {
        std::vector<uint8_t> data;
        if (ReadFileWhole(std::string(windows) + folder, data) && g_bank.Load(data.data(), data.size()))
            return true;
    }
    return false;
}

static void Fill(WAVEHDR &block)
{
    EnterCriticalSection(&g_lock);
    if (g_player)
    {
        g_player->Render((int16_t *)block.lpData, BLOCK_FRAMES);
        if (g_player->IsOver())
        {
            g_player.reset();
            if (g_notify)
                PostMessageA(g_notify, MM_MCINOTIFY, MCI_NOTIFY_SUCCESSFUL, g_playing);
            g_notify = NULL;
        }
    }
    else
        memset(block.lpData, 0, block.dwBufferLength);
    LeaveCriticalSection(&g_lock);
}

struct Output
{
    HWAVEOUT device;
    HANDLE done;
};

static DWORD WINAPI SoundThread(void *parameter)
{
    const Output output = *std::unique_ptr<Output>((Output *)parameter);
    static int16_t samples[BLOCKS][2 * BLOCK_FRAMES];
    WAVEHDR blocks[BLOCKS] = {};
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    for (int i = 0; i < BLOCKS; i++)
    {
        blocks[i].lpData = (LPSTR)samples[i];
        blocks[i].dwBufferLength = sizeof(samples[i]);
        waveOutPrepareHeader(output.device, &blocks[i], sizeof(blocks[i]));
        blocks[i].dwFlags |= WHDR_DONE;
    }
    for (;;)
    {
        for (WAVEHDR &block : blocks)
        {
            while (!(((volatile WAVEHDR &)block).dwFlags & WHDR_DONE))
                WaitForSingleObject(output.done, 100);
            Fill(block);
            const MMRESULT error = waveOutWrite(output.device, &block, sizeof(block));
            if (error)
            {
                Log("The music stops: Windows takes no more sound, error %u", error);
                return 0;
            }
        }
    }
}

bool StartTunes()
{
    const DWORD start = GetTickCount();
    if (!LoadInstruments())
    {
        Log("gm.dls is missing or can't be read, so Windows plays the music");
        return false;
    }
    WAVEFORMATEX format = {};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = synth::Player::RATE;
    format.wBitsPerSample = 16;
    format.nBlockAlign = 4;
    format.nAvgBytesPerSec = format.nSamplesPerSec * format.nBlockAlign;
    Output output = { NULL, CreateEventA(NULL, FALSE, FALSE, NULL) };
    const MMRESULT error = waveOutOpen(&output.device, WAVE_MAPPER, &format, (DWORD_PTR)output.done, 0, CALLBACK_EVENT);
    if (error)
    {
        Log("No sound device for the music: error %u", error);
        CloseHandle(output.done);
        return false;
    }
    InitializeCriticalSection(&g_lock);
    CloseHandle(CreateThread(NULL, 0, SoundThread, new Output(output), 0, NULL));
    Log("The music player was ready after %lu ms, level %.2f", GetTickCount() - start, g_bank.level);
    return true;
}

/* Ends the tune that sounds, if it belongs to the device. */
static void Stop(MCIDEVICEID device, WPARAM reason)
{
    EnterCriticalSection(&g_lock);
    if (g_player && g_playing == device)
    {
        g_player.reset();
        if (g_notify)
            PostMessageA(g_notify, MM_MCINOTIFY, reason, device);
        g_notify = NULL;
    }
    LeaveCriticalSection(&g_lock);
}

MCIERROR WINAPI TuneCommand(MCIDEVICEID device, UINT message, DWORD_PTR flags, DWORD_PTR parameters)
{
    const HWND notify = flags & MCI_NOTIFY ? (HWND)((MCI_GENERIC_PARMS *)parameters)->dwCallback : NULL;
    switch (message)
    {
    case MCI_OPEN:
    {
        auto *open = (MCI_OPEN_PARMSA *)parameters;
        synth::Tune tune;
        if (flags & MCI_OPEN_ELEMENT)       /* the game also opens the player without a tune */
        {
            std::vector<uint8_t> data;
            if (!ReadFileWhole(open->lpstrElementName, data))
                return MCIERR_FILE_NOT_FOUND;
            if (!tune.Load(data.data(), data.size()))
                return MCIERR_INVALID_FILE;
        }
        open->wDeviceID = ++g_last;
        g_tunes[g_last] = std::move(tune);
        return 0;
    }
    case MCI_PLAY:
    {
        const auto tune = g_tunes.find(device);
        if (tune == g_tunes.end())
            return MCIERR_INVALID_DEVICE_ID;
        std::unique_ptr<synth::Player> player(new synth::Player(g_bank, tune->second));
        EnterCriticalSection(&g_lock);
        if (g_player && g_notify)
            PostMessageA(g_notify, MM_MCINOTIFY, MCI_NOTIFY_SUPERSEDED, g_playing);
        g_player.swap(player);
        g_playing = device;
        g_notify = notify;
        LeaveCriticalSection(&g_lock);
        return 0;
    }
    case MCI_STOP:
        Stop(device, MCI_NOTIFY_ABORTED);
        if (notify)
            PostMessageA(notify, MM_MCINOTIFY, MCI_NOTIFY_SUCCESSFUL, device);
        return 0;
    case MCI_CLOSE:
        Stop(device, MCI_NOTIFY_ABORTED);
        g_tunes.erase(device);
        return 0;
    default:
        return MCIERR_UNSUPPORTED_FUNCTION;
    }
}

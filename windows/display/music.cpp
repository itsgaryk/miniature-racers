/*
 * Plays the game's music from threads of their own.
 *
 * The game opens Windows' MIDI player when it starts and again for every tune, and waits for it.
 * Today's Windows can take seconds over that, and the game stands still meanwhile. Here the game's
 * commands go into a queue and "succeed" at once, and a thread carries them out in order. If one
 * fails there is no music, as before.
 *
 * Even so the main menu stayed silent for a while on such a computer. So the tunes are not given to
 * Windows' MIDI player any more, but to our own (tunes.cpp), which is ready at once. Windows' player
 * is only used if ours can't start.
 *
 * The CD player has a queue and a thread to itself. The game opens it just before the main menu's
 * tune, and on a computer without a disc drive that can take so long that the menu stays silent.
 *
 * Every device belongs to the thread that opened it, so all its commands go through one queue. The
 * game gets numbers of our own for the devices, because the real ones are not known yet.
 */
#include <windows.h>
#include <mmsystem.h>

#include <deque>
#include <map>
#include <string>

#include "display.h"

struct Command
{
    MCIDEVICEID device;         /* our number */
    UINT message;
    DWORD flags;
    HWND notify;
    std::string type, element;  /* for MCI_OPEN */
    DWORD typeId;
    DWORD from, to, format;     /* for MCI_PLAY and MCI_SET */
    DWORD asked;                /* when the game gave it */
};

/* One thread and the commands that wait for it */
struct Player
{
    CRITICAL_SECTION lock;
    std::deque<Command> queue;
    HANDLE ready;

    /* used by the thread only */
    HWND listener;
    HWND gameWindow;
    std::map<MCIDEVICEID, MCIDEVICEID> devices;     /* our number: the real one */
    std::map<MCIDEVICEID, std::string> tunes;       /* our number: its file */
    MCIERROR(WINAPI *send)(MCIDEVICEID, UINT, DWORD_PTR, DWORD_PTR);
};

static const DWORD FIRST_DEVICE = 0x100;

static Player g_midi, g_cd;

/* used by the game's thread only */
static MCIDEVICEID g_lastDevice = FIRST_DEVICE;
static MCIDEVICEID g_cdDevice;

/* Whether the game has already stopped a tune that is still waiting to be opened */
static bool IsStopped(Player &player, MCIDEVICEID device)
{
    bool stopped = false;
    EnterCriticalSection(&player.lock);
    for (const Command &command : player.queue)
        stopped |= command.device == device && (command.message == MCI_STOP || command.message == MCI_CLOSE);
    LeaveCriticalSection(&player.lock);
    return stopped;
}

static void Carry(Player &player, const Command &command)
{
    const DWORD start = GetTickCount();
    MCIERROR error;
    if (command.notify)
        player.gameWindow = command.notify;

    if (command.message == MCI_OPEN)
    {
        if (IsStopped(player, command.device))
        {
            Log("Left out %s: stopped before it could start", command.element.c_str());
            return;
        }
        MCI_OPEN_PARMSA open = {};
        open.lpstrDeviceType = command.flags & MCI_OPEN_TYPE_ID && command.typeId ? (LPCSTR)(DWORD_PTR)command.typeId
                                                                                 : command.type.c_str();
        open.lpstrElementName = command.element.c_str();
        error = player.send(0, MCI_OPEN, command.flags, (DWORD_PTR)&open);
        if (!error)
        {
            player.devices[command.device] = open.wDeviceID;
            player.tunes[command.device] = command.element;
        }
        LogIfSlow(&player == &g_cd ? "Opening the CD player" : "Opening the music player", start);
        if (error)
            Log("The music player did not open %s: error %lu",
                command.element.empty() ? command.type.c_str() : command.element.c_str(), error);
        return;
    }

    const auto device = player.devices.find(command.device);
    if (device == player.devices.end())
        return;
    union
    {
        MCI_GENERIC_PARMS any;
        MCI_PLAY_PARMS play;
        MCI_SET_PARMS set;
    } parameters = {};
    parameters.any.dwCallback = (DWORD_PTR)player.listener;
    if (command.message == MCI_PLAY)
    {
        parameters.play.dwFrom = command.from;
        parameters.play.dwTo = command.to;
    }
    else if (command.message == MCI_SET)
        parameters.set.dwTimeFormat = command.format;
    error = player.send(device->second, command.message, command.flags, (DWORD_PTR)&parameters);
    LogIfSlow(command.message == MCI_PLAY ? "Starting the music" : "A music command", start);
    if (command.message == MCI_CLOSE)
    {
        player.devices.erase(command.device);
        player.tunes.erase(command.device);
    }
    else if (error)
        Log("Music command 0x%x failed: error %lu", command.message, error);
    else if (command.message == MCI_PLAY && &player == &g_midi)
        Log("Playing %s, %lu ms after the game asked", player.tunes[command.device].c_str(),
            GetTickCount() - command.asked);
}

/* Passes Windows' "this tune has ended" on to the game, with our number for the device. */
static LRESULT CALLBACK Listen(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message != MM_MCINOTIFY)
        return DefWindowProcA(window, message, wParam, lParam);
    const auto *player = (const Player *)GetWindowLongPtrA(window, GWLP_USERDATA);
    for (const auto &device : player->devices)
        if (device.second == (MCIDEVICEID)lParam)
            PostMessageA(player->gameWindow, message, wParam, device.first);
    return 0;
}

static DWORD WINAPI MusicThread(void *parameter)
{
    Player &player = *(Player *)parameter;
    WNDCLASSA listener = {};
    listener.lpfnWndProc = Listen;
    listener.hInstance = GetModuleHandleA(NULL);
    listener.lpszClassName = "Music listener";
    RegisterClassA(&listener);      /* fails for the second thread, which uses the same class */
    player.listener = CreateWindowA(listener.lpszClassName, "", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL,
                                    listener.hInstance, NULL);
    SetWindowLongPtrA(player.listener, GWLP_USERDATA, (LONG_PTR)&player);
    player.send = &player == &g_midi && StartTunes() ? TuneCommand : mciSendCommandA;
    for (;;)
    {
        MsgWaitForMultipleObjects(1, &player.ready, FALSE, INFINITE, QS_ALLINPUT);
        MSG message;
        while (PeekMessageA(&message, NULL, 0, 0, PM_REMOVE))
            DispatchMessageA(&message);
        for (;;)
        {
            EnterCriticalSection(&player.lock);
            if (player.queue.empty())
            {
                LeaveCriticalSection(&player.lock);
                break;
            }
            const Command command = player.queue.front();
            player.queue.pop_front();
            LeaveCriticalSection(&player.lock);
            Carry(player, command);
        }
    }
}

/* What the game calls instead of mciSendCommand */
static MCIERROR WINAPI QueueCommand(MCIDEVICEID device, UINT message, DWORD_PTR flags, DWORD_PTR parameters)
{
    Command command = {};
    command.device = device;
    command.message = message;
    command.flags = flags;
    command.asked = GetTickCount();
    if (flags & MCI_NOTIFY && parameters)
        command.notify = (HWND)((MCI_GENERIC_PARMS *)parameters)->dwCallback;
    switch (message)
    {
    case MCI_OPEN:
    {
        auto *open = (MCI_OPEN_PARMSA *)parameters;
        if ((flags & MCI_OPEN_TYPE_ID) == MCI_OPEN_TYPE_ID)
            command.typeId = (DWORD)(DWORD_PTR)open->lpstrDeviceType;
        else if (flags & MCI_OPEN_TYPE)
            command.type = open->lpstrDeviceType;
        if (flags & MCI_OPEN_ELEMENT)
            command.element = open->lpstrElementName;
        open->wDeviceID = command.device = ++g_lastDevice;
        if (command.type == "cdaudio")
            g_cdDevice = command.device;
        break;
    }
    case MCI_PLAY:
        command.from = ((MCI_PLAY_PARMS *)parameters)->dwFrom;
        command.to = ((MCI_PLAY_PARMS *)parameters)->dwTo;
        break;
    case MCI_SET:
        command.format = ((MCI_SET_PARMS *)parameters)->dwTimeFormat;
        break;
    }

    Player &player = command.device == g_cdDevice ? g_cd : g_midi;
    EnterCriticalSection(&player.lock);
    player.queue.push_back(command);
    LeaveCriticalSection(&player.lock);
    SetEvent(player.ready);
    return 0;
}

void MoveMusicToThread()
{
    for (Player *player : { &g_midi, &g_cd })
    {
        InitializeCriticalSection(&player->lock);
        player->ready = CreateEventA(NULL, FALSE, FALSE, NULL);
        CloseHandle(CreateThread(NULL, 0, MusicThread, player, 0, NULL));
    }
    ReplaceImport("winmm.dll", "mciSendCommandA", (void *)QueueCommand);
}

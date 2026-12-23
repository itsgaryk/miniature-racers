/*
 * Plays the game's music from a thread of its own.
 *
 * The game opens Windows' MIDI player when it starts and again for every tune, and waits for it.
 * Today's Windows can take seconds over that, and the game stands still meanwhile. Here the game's
 * commands go into a queue and "succeed" at once, and the thread carries them out in order. If one
 * fails there is no music, as before.
 *
 * Every device belongs to the thread that opened it, so all commands go through the queue. The game
 * gets numbers of our own for the devices, because the real ones are not known yet.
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
};

static const DWORD FIRST_DEVICE = 0x100;

static CRITICAL_SECTION g_lock;
static std::deque<Command> g_queue;
static HANDLE g_ready;
static MCIDEVICEID g_lastDevice = FIRST_DEVICE;

/* used by the music thread only */
static HWND g_listener;
static HWND g_gameWindow;
static std::map<MCIDEVICEID, MCIDEVICEID> g_devices;    /* our number: the real one */

static void Carry(const Command &command)
{
    const DWORD start = GetTickCount();
    MCIERROR error;
    if (command.notify)
        g_gameWindow = command.notify;

    if (command.message == MCI_OPEN)
    {
        MCI_OPEN_PARMSA open = {};
        open.lpstrDeviceType = command.flags & MCI_OPEN_TYPE_ID && command.typeId ? (LPCSTR)(DWORD_PTR)command.typeId
                                                                                 : command.type.c_str();
        open.lpstrElementName = command.element.c_str();
        error = mciSendCommandA(0, MCI_OPEN, command.flags, (DWORD_PTR)&open);
        if (!error)
            g_devices[command.device] = open.wDeviceID;
        LogIfSlow("Opening the music player", start);
        if (error)
            Log("The music player did not open %s: error %lu",
                command.element.empty() ? command.type.c_str() : command.element.c_str(), error);
        return;
    }

    const auto device = g_devices.find(command.device);
    if (device == g_devices.end())
        return;
    union
    {
        MCI_GENERIC_PARMS any;
        MCI_PLAY_PARMS play;
        MCI_SET_PARMS set;
    } parameters = {};
    parameters.any.dwCallback = (DWORD_PTR)g_listener;
    if (command.message == MCI_PLAY)
    {
        parameters.play.dwFrom = command.from;
        parameters.play.dwTo = command.to;
    }
    else if (command.message == MCI_SET)
        parameters.set.dwTimeFormat = command.format;
    error = mciSendCommandA(device->second, command.message, command.flags, (DWORD_PTR)&parameters);
    LogIfSlow(command.message == MCI_PLAY ? "Starting the music" : "A music command", start);
    if (command.message == MCI_CLOSE)
        g_devices.erase(command.device);
    else if (error)
        Log("Music command 0x%x failed: error %lu", command.message, error);
}

/* Passes Windows' "this tune has ended" on to the game, with our number for the device. */
static LRESULT CALLBACK Listen(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message != MM_MCINOTIFY)
        return DefWindowProcA(window, message, wParam, lParam);
    for (const auto &device : g_devices)
        if (device.second == (MCIDEVICEID)lParam)
            PostMessageA(g_gameWindow, message, wParam, device.first);
    return 0;
}

static DWORD WINAPI MusicThread(void *)
{
    WNDCLASSA listener = {};
    listener.lpfnWndProc = Listen;
    listener.hInstance = GetModuleHandleA(NULL);
    listener.lpszClassName = "Music listener";
    RegisterClassA(&listener);
    g_listener = CreateWindowA(listener.lpszClassName, "", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, listener.hInstance, NULL);
    for (;;)
    {
        MsgWaitForMultipleObjects(1, &g_ready, FALSE, INFINITE, QS_ALLINPUT);
        MSG message;
        while (PeekMessageA(&message, NULL, 0, 0, PM_REMOVE))
            DispatchMessageA(&message);
        for (;;)
        {
            EnterCriticalSection(&g_lock);
            if (g_queue.empty())
            {
                LeaveCriticalSection(&g_lock);
                break;
            }
            const Command command = g_queue.front();
            g_queue.pop_front();
            LeaveCriticalSection(&g_lock);
            Carry(command);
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

    EnterCriticalSection(&g_lock);
    if (message == MCI_OPEN)
        ((MCI_OPEN_PARMSA *)parameters)->wDeviceID = command.device = ++g_lastDevice;
    g_queue.push_back(command);
    LeaveCriticalSection(&g_lock);
    SetEvent(g_ready);
    return 0;
}

void MoveMusicToThread()
{
    InitializeCriticalSection(&g_lock);
    g_ready = CreateEventA(NULL, FALSE, FALSE, NULL);
    CloseHandle(CreateThread(NULL, 0, MusicThread, NULL, 0, NULL));
    ReplaceImport("winmm.dll", "mciSendCommandA", (void *)QueueCommand);
}

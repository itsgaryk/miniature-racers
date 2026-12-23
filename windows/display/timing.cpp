/*
 * Notes in mm3.log what makes the player wait:
 *
 *   - Windows functions that take long, by name
 *   - times when the game stands still for any reason, with the places in the program where it was.
 *     tools/link.py writes micro.map, which tells the function at each place.
 */
#include <windows.h>
#include <mmsystem.h>
#define DIRECTINPUT_VERSION 0x0500
#include <dinput.h>
#include <dsound.h>

#include "display.h"

static const DWORD SLOW = 100;          /* milliseconds from which a call is logged */
static const DWORD STANDSTILL = 400;    /* milliseconds without a turn of the game's main loop */
static const DWORD LOOK_EVERY = 100;
static const int MOST_PLACES = 24;      /* places to log for one standstill */

static volatile DWORD g_lastTurn;
static HANDLE g_gameThread;
static bool g_started;

void LogIfSlow(const char *name, DWORD start)
{
    const DWORD time = GetTickCount() - start;
    if (time >= SLOW)
        Log("%s took %lu ms", name, time);
}

/* -- slow functions -- */

/* A stand-in for one Windows function, that calls it and measures the time. */
template <int Number, typename Result, typename... Arguments>
struct Timed
{
    static inline Result(WINAPI *function)(Arguments...);
    static inline const char *name;

    static Result WINAPI Call(Arguments... arguments)
    {
        const DWORD start = GetTickCount();
        const Result result = function(arguments...);
        const DWORD error = GetLastError();
        LogIfSlow(name, start);
        SetLastError(error);
        return result;
    }
};

template <int Number, typename Result, typename... Arguments>
static void Time(const char *library, const char *import, const char *name, Result(WINAPI *function)(Arguments...))
{
    typedef Timed<Number, Result, Arguments...> timed_t;
    timed_t::function = function;
    timed_t::name = name;
    ReplaceImport(library, import, (void *)timed_t::Call);
}

#define TIME(library, name) Time<__COUNTER__>(library, #name, #name, name)

/* Looks a function up, for a library that this one does not link to. */
template <typename Function>
static void TimeLoaded(const char *library, const char *import, const char *name)
{
    if (auto function = (Function *)(void *)GetProcAddress(GetModuleHandleA(library), import))
        Time<__COUNTER__>(library, import, name, function);
}

/* -- standstills -- */

static BOOL WINAPI NextMessage(MSG *message, HWND window, UINT first, UINT last, UINT remove)
{
    g_lastTurn = GetTickCount();
    if (!g_started)
    {
        g_started = true;
        Log("The game has started up");
    }
    return PeekMessageA(message, window, first, last, remove);
}

/* Notes where the game's thread is. Nothing may allocate or log while the thread is stopped,
   because it could hold a lock that this needs. */
static int Look(DWORD *places, int most, DWORD *at)
{
    static DWORD stack[2048];
    CONTEXT context = {};
    context.ContextFlags = CONTEXT_CONTROL;
    int length = 0;
    if (SuspendThread(g_gameThread) == (DWORD)-1)
        return 0;
    if (GetThreadContext(g_gameThread, &context))
        length = CopyStack((const DWORD *)context.Esp, stack, 2048);
    ResumeThread(g_gameThread);
    *at = context.Eip;
    return FindCallers(stack, length, places, most);
}

static DWORD WINAPI Watch(void *)
{
    DWORD turn = 0, last[3] = {};
    int logged = 0;
    bool still = false;
    for (;;)
    {
        Sleep(LOOK_EVERY);
        const DWORD now = g_lastTurn;
        if (still && now != turn)
        {
            Log("The game stood still for %lu ms", now - turn);
            still = false;
        }
        if (now != turn)
        {
            turn = now;
            logged = 0;
            memset(last, 0, sizeof(last));
        }
        if (GetTickCount() - turn < STANDSTILL)
            continue;
        still = true;
        DWORD places[3] = {}, at = 0;
        const int count = Look(places, 3, &at);
        if (!count || logged >= MOST_PLACES || !memcmp(places, last, sizeof(last)))
            continue;
        memcpy(last, places, sizeof(last));
        logged++;
        char name[MAX_PATH + 16];
        NameAddress((const void *)at, name, sizeof(name));
        Log("Waiting in %s, from micro.exe+0x%lx, +0x%lx, +0x%lx", name, places[0],
            places[1], places[2]);
    }
}

void WatchTime()
{
    TIME("winmm.dll", joyGetPosEx);
    TIME("winmm.dll", joyGetNumDevs);
    TIME("winmm.dll", joyGetDevCapsA);
    TIME("winmm.dll", auxGetNumDevs);
    TIME("winmm.dll", auxGetDevCapsA);
    TIME("winmm.dll", auxGetVolume);
    TIME("winmm.dll", auxSetVolume);
    TIME("winmm.dll", waveOutGetNumDevs);
    TIME("winmm.dll", waveOutGetDevCapsA);
    TIME("winmm.dll", waveOutGetVolume);
    TIME("winmm.dll", waveOutSetVolume);
    TIME("kernel32.dll", ReadFile);
    TIME("kernel32.dll", CopyFileA);
    TIME("user32.dll", SystemParametersInfoA);
    TIME("ole32.dll", CoInitialize);
    TIME("ole32.dll", CoCreateInstance);
    TimeLoaded<decltype(DirectSoundCreate)>("dsound.dll", MAKEINTRESOURCEA(1), "DirectSoundCreate");
    TimeLoaded<decltype(DirectInputCreateA)>("dinput.dll", "DirectInputCreateA", "DirectInputCreate");
    ReplaceImport("user32.dll", "PeekMessageA", (void *)NextMessage);

    g_lastTurn = GetTickCount();
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_gameThread, 0, FALSE,
                    DUPLICATE_SAME_ACCESS);
    CloseHandle(CreateThread(NULL, 0, Watch, NULL, 0, NULL));
}

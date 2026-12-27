/*
 * Gives the game a clock that is fine enough for its speed, and notes in mm3.log how many frames it
 * reaches and what makes the player wait:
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

/* -- the game's clock -- */

/* The game starts a frame when timeGetTime is 40 ms further, so 25 times a second. The usual step of
   that clock on Windows is 15.6 ms, which turns 40 ms into 46.9 ms, or 21 frames a second. Menus
   count frames, so they get slower. Races catch up by moving 2 to 4 ticks of 20 ms per frame, so
   they keep their speed but jerk. This clock has steps of 1 ms everywhere. */
static LONGLONG g_ticksPerSecond;

static LONGLONG Ticks()
{
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return now.QuadPart;
}

static DWORD g_windowsStep;             /* the smallest step of timeGetTime since the last report */

static DWORD WINAPI GameTime()
{
    static const DWORD offset = timeGetTime();
    static const LONGLONG start = Ticks();
    static DWORD lastWindows = offset;
    static LONGLONG last = start;
    const DWORD windows = timeGetTime();
    const LONGLONG now = Ticks();
    /* The game asks all the time while it waits, so between two such calls the clock only moves by
       one step. */
    if (windows != lastWindows && (now - last) * 1000 < g_ticksPerSecond &&
        (!g_windowsStep || windows - lastWindows < g_windowsStep))
        g_windowsStep = windows - lastWindows;
    lastWindows = windows;
    last = now;
    return offset + (DWORD)((now - start) * 1000 / g_ticksPerSecond);
}

/* -- frames -- */

static const DWORD REPORT_EVERY = 30;   /* seconds */
static const DWORD LATE = 45;           /* milliseconds between frames that count as too many */

static LONGLONG g_frameStart;           /* the last turn of the main loop, in ticks */

static double Milliseconds(LONGLONG ticks)
{
    return ticks * 1000.0 / g_ticksPerSecond;
}

void FrameShown(LONGLONG showStart)
{
    static LONGLONG first, last, work, show, longest;
    static int frames, late;
    const LONGLONG now = Ticks();
    if (!last || Milliseconds(now - last) >= STANDSTILL)
    {
        /* the first frame, or one after a load or a video: start counting again */
        first = last = now;
        frames = late = 0;
        work = show = longest = 0;
        return;
    }
    frames++;
    late += Milliseconds(now - last) >= LATE;
    work += showStart - g_frameStart;
    show += now - showStart;
    if (now - g_frameStart > longest)
        longest = now - g_frameStart;
    last = now;
    if (now - first < REPORT_EVERY * g_ticksPerSecond)
        return;
    Log("%.1f frames a second, %d of %d late; %.1f ms to draw one and %.1f ms to show it, at most %.1f ms; "
        "Windows' clock has steps of %lu ms",
        frames * 1000.0 / Milliseconds(now - first), late, frames, Milliseconds(work) / frames,
        Milliseconds(show) / frames, Milliseconds(longest), g_windowsStep);
    first = now;
    frames = late = 0;
    work = show = longest = 0;
    g_windowsStep = 0;
}

LONGLONG FrameDrawn()
{
    return Ticks();
}

/* -- standstills -- */

static BOOL WINAPI NextMessage(MSG *message, HWND window, UINT first, UINT last, UINT remove)
{
    g_lastTurn = GetTickCount();
    g_frameStart = Ticks();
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
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    g_ticksPerSecond = frequency.QuadPart;
    ReplaceImport("winmm.dll", "timeGetTime", (void *)GameTime);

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

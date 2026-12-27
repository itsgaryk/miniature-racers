/*
 * mm3.log, beside the program: what this computer is, how the picture is drawn, and where the game
 * stopped if it crashed. It holds one run, and nothing about the player beyond the game's folder.
 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "display.h"

static HANDLE g_file = INVALID_HANDLE_VALUE;
static DWORD g_start;

void Log(const char *format, ...)
{
    if (g_file == INVALID_HANDLE_VALUE)
        return;
    char line[512];
    int length = snprintf(line, sizeof(line), "%7.2f  ", (GetTickCount() - g_start) / 1000.0);
    va_list arguments;
    va_start(arguments, format);
    const int more = vsnprintf(line + length, sizeof(line) - length - 2, format, arguments);
    va_end(arguments);
    if (more > 0)
        length += more < (int)sizeof(line) - length - 2 ? more : (int)sizeof(line) - length - 3;
    memcpy(line + length, "\r\n", 2);
    DWORD written;
    WriteFile(g_file, line, length + 2, &written, NULL);
}

void NameAddress(const void *address, char *text, size_t size)
{
    HMODULE module;
    char path[MAX_PATH];
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)address, &module) &&
        GetModuleFileNameA(module, path, MAX_PATH))
    {
        const char *name = strrchr(path, '\\');
        snprintf(text, size, "%s+0x%lx", name ? name + 1 : path, (DWORD)address - (DWORD)module);
    }
    else
        snprintf(text, size, "0x%p", address);
}

int FindCallers(const DWORD *stack, int length, DWORD *callers, int most)
{
    BYTE *base = (BYTE *)GetModuleHandleA(NULL);
    const auto *headers = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    const DWORD first = headers->OptionalHeader.BaseOfCode;
    int count = 0;
    for (int i = 0; i < length && count < most; i++)
    {
        const DWORD place = stack[i] - (DWORD)base;
        if (place >= first && place < first + headers->OptionalHeader.SizeOfCode)
            callers[count++] = place;
    }
    return count;
}

int CopyStack(const DWORD *stack, DWORD *copy, int most)
{
    MEMORY_BASIC_INFORMATION region;
    if (!VirtualQuery(stack, &region, sizeof(region)) || region.State != MEM_COMMIT)
        return 0;
    const SIZE_T left = (const DWORD *)((BYTE *)region.BaseAddress + region.RegionSize) - stack;
    const SIZE_T length = left < (SIZE_T)most ? left : most;
    return ReadProcessMemory(GetCurrentProcess(), stack, copy, length * sizeof(*copy), NULL) ? length : 0;
}

static void LogCallers(const DWORD *stack)
{
    DWORD copy[1024], callers[16];
    const int count = FindCallers(copy, CopyStack(stack, copy, 1024), callers, 16);
    for (int i = 0; i < count; i++)
        Log("  from micro.exe+0x%lx", callers[i]);
}

static LONG WINAPI Crashed(EXCEPTION_POINTERS *info)
{
    const EXCEPTION_RECORD *record = info->ExceptionRecord;
    char place[MAX_PATH + 16];
    NameAddress(record->ExceptionAddress, place, sizeof(place));
    Log("CRASH 0x%08lx at %s", record->ExceptionCode, place);
    if (record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && record->NumberParameters >= 2)
        Log("  %s address 0x%08lx", record->ExceptionInformation[0] ? "writing" : "reading",
            (DWORD)record->ExceptionInformation[1]);
    LogCallers((const DWORD *)info->ContextRecord->Esp);
    return EXCEPTION_CONTINUE_SEARCH;
}

/* Leaves the error as it was, since the program may ask for it. */
static void LogMissing(LPCSTR name)
{
    static LONG count;
    const DWORD error = GetLastError();
    if (InterlockedIncrement(&count) <= 100)        /* a file may be tried again and again */
        Log("Could not open %s (Windows error %lu)", name, error);
    SetLastError(error);
}

static HANDLE WINAPI OpenFileLogged(LPCSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES security,
                                    DWORD creation, DWORD flags, HANDLE other)
{
    FrameFinish();
    HANDLE file = CreateFileA(name, access, share, security, creation, flags, other);
    if (file == INVALID_HANDLE_VALUE)
        LogMissing(name);
    return file;
}

/* The game looks for a file this way before it opens it. */
static HANDLE WINAPI FindFileLogged(LPCSTR name, LPWIN32_FIND_DATAA found)
{
    HANDLE search = FindFirstFileA(name, found);
    if (search == INVALID_HANDLE_VALUE)
        LogMissing(name);
    return search;
}

static void WINAPI ExitLogged(UINT code)
{
    Log("The game ends itself, with code %d", (int)code);
    LogCallers((const DWORD *)__builtin_frame_address(0));
    ExitProcess(code);
}

void WatchProgram()
{
    ReplaceImport("kernel32.dll", "CreateFileA", (void *)OpenFileLogged);
    ReplaceImport("kernel32.dll", "FindFirstFileA", (void *)FindFileLogged);
    ReplaceImport("kernel32.dll", "ExitProcess", (void *)ExitLogged);
}

void StartLog(HMODULE self)
{
    wchar_t path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(self, path, MAX_PATH);
    if (length == 0 || length > MAX_PATH - 16)
        return;
    wcscpy(wcsrchr(path, L'\\') + 1, L"mm3.log");
    g_file = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    g_start = GetTickCount();
    SetUnhandledExceptionFilter(Crashed);

    /* GetVersionEx reports Windows 8 to old programs, RtlGetVersion does not. */
    typedef LONG(WINAPI * version_t)(OSVERSIONINFOW *);
    OSVERSIONINFOW windows = {};
    windows.dwOSVersionInfoSize = sizeof(windows);
    if (auto version = (version_t)(void *)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"))
        version(&windows);
    Log("Windows %lu.%lu.%lu, screen %d x %d", windows.dwMajorVersion, windows.dwMinorVersion, windows.dwBuildNumber,
        GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
    Log("Command line: %s", GetCommandLineA());
}

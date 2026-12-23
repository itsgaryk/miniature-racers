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

/* "micro.exe+0x3a4b0": the module that an address is in */
static void Name(const void *address, char *text, size_t size)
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

static LONG WINAPI Crashed(EXCEPTION_POINTERS *info)
{
    const EXCEPTION_RECORD *record = info->ExceptionRecord;
    char place[MAX_PATH + 16];
    Name(record->ExceptionAddress, place, sizeof(place));
    Log("CRASH 0x%08lx at %s", record->ExceptionCode, place);
    if (record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && record->NumberParameters >= 2)
        Log("  %s address 0x%08lx", record->ExceptionInformation[0] ? "writing" : "reading",
            (DWORD)record->ExceptionInformation[1]);
    /* Every value on the stack that points into the program's code is likely a caller. */
    BYTE *base = (BYTE *)GetModuleHandleA(NULL);
    const auto *headers = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    const DWORD first = (DWORD)base + headers->OptionalHeader.BaseOfCode;
    const DWORD last = first + headers->OptionalHeader.SizeOfCode;
    const DWORD *stack = (const DWORD *)info->ContextRecord->Esp;
    for (int i = 0, found = 0; i < 1024 && found < 16 && !IsBadReadPtr(stack + i, 4); i++)
    {
        if (stack[i] < first || stack[i] >= last)
            continue;
        Log("  from micro.exe+0x%lx", stack[i] - (DWORD)base);
        found++;
    }
    return EXCEPTION_CONTINUE_SEARCH;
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

/*
 * A fault in the video library, smackw32.dll, that can stop the game for good.
 *
 * The library plays a video's sound from a timer thread, without locks, and that thread can lose a
 * piece of sound that the game's thread adds at the same moment. SmackClose first stops the sound
 * and then waits, without a limit, for all pieces to be marked as played, so it never returns if
 * one was lost. Nothing plays any more at that point, so the wait is left out.
 *
 * Seen under Wine on a busy computer: the pictures of the drivers before a race stood still.
 */
#include <string.h>

#include "display.h"

/* the wait, in the only version of the library that the game came with */
static const DWORD WAIT_OFFSET = 0x7df2;
static const BYTE WAIT[] = {
    0x8b, 0x42, 0x64, 0xf6, 0x40, 0x10, 0x01, 0x74, 0xf7,   /* until the first piece is done */
    0x8b, 0x5a, 0x68, 0xf6, 0x43, 0x10, 0x01, 0x74, 0xee    /* and the second */
};
static const BYTE NO_OPERATION = 0x90;

void MendSmacker()
{
    BYTE *base = (BYTE *)GetModuleHandleW(L"smackw32.dll");
    if (!base)
        return;
    const auto *headers = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    BYTE *wait = base + WAIT_OFFSET;
    DWORD protection;
    if (headers->OptionalHeader.SizeOfImage < WAIT_OFFSET + sizeof(WAIT) || memcmp(wait, WAIT, sizeof(WAIT)) ||
        !VirtualProtect(wait, sizeof(WAIT), PAGE_EXECUTE_READWRITE, &protection))
        return;
    memset(wait + 7, NO_OPERATION, 2);
    memset(wait + 16, NO_OPERATION, 2);
    VirtualProtect(wait, sizeof(WAIT), protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), wait, sizeof(WAIT));
}

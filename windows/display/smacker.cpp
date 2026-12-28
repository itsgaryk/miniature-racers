/*
 * Two faults in the video library, smackw32.dll.
 *
 * One can stop the game for good. The library plays a video's sound from a timer thread, without locks, and that thread can lose a
 * piece of sound that the game's thread adds at the same moment. SmackClose first stops the sound
 * and then waits, without a limit, for all pieces to be marked as played, so it never returns if
 * one was lost. Nothing plays any more at that point, so the wait is left out.
 *
 * Seen under Wine on a busy computer: the pictures of the drivers before a race stood still.
 *
 * The other makes the drivers' voices come after the movements of their mouths. The library shows
 * each picture when the sound that goes with it has been played, but takes sound as played from
 * the moment it is queued. The queue ends in a DirectSound buffer that is kept full, a quarter of
 * a second long, so every voice was heard 0.2 s after its picture, in the original game too. Here
 * the library is told how much has really been heard. It has a second of sound in hand, so the
 * pictures can wait for it.
 */
#include <dsound.h>
#include <stddef.h>
#include <string.h>

#include "display.h"

/* the wait, in the only version of the library that the game came with */
static const DWORD WAIT_OFFSET = 0x7df2;
static const BYTE WAIT[] = {
    0x8b, 0x42, 0x64, 0xf6, 0x40, 0x10, 0x01, 0x74, 0xf7,   /* until the first piece is done */
    0x8b, 0x5a, 0x68, 0xf6, 0x43, 0x10, 0x01, 0x74, 0xee    /* and the second */
};
static const BYTE NO_OPERATION = 0x90;

/* A sound buffer of the library: a ring of four parts. A timer fills the part that was played last. */
struct Ring
{
    void *queue;
    IDirectSoundBuffer *buffer;
    Ring *next;
    DWORD partSize, size;
    DWORD writeOffset;          /* the next part to fill, which is also the oldest sound */
    DWORD written, silence;     /* bytes filled so far, and how many of them for want of sound */
};

/* The sound of a video, as far as it is used here. */
struct Track
{
    BYTE unk_0[0x14];
    DWORD rate;                 /* 0x14 bytes a second */
    BYTE unk_18[0x14];
    DWORD decoded;              /* 0x2c bytes read from the video so far */
    BYTE unk_30[0x10];
    Ring *ring;                 /* 0x40 */
};

typedef DWORD(__stdcall *PlayedFunction)(Track *track);
typedef void(__stdcall *ResetFunction)(Track *track);

/* where the library's DirectSound functions are, and the instructions that choose them */
static const DWORD PLAYED_OFFSET = 0x7b80, PLAYED_CHOICE = 0x78c8;
static const DWORD RESET_OFFSET = 0x7a20, RESET_CHOICE = 0x78a2;
static const DWORD TIMER_BUSY_OFFSET = 0x11b10;

static_assert(offsetof(Track, ring) == 0x40);

static PlayedFunction g_queued;
static ResetFunction g_reset;
static const volatile LONG *g_timerBusy;

/* The game plays one video at a time. */
static struct
{
    Ring *ring = NULL;
    bool shortOfSound = false;  /* so the pictures can't wait for it */
    DWORD sound = 0;            /* sound put in the ring so far */
    DWORD silence = 0;          /* silence put in the ring before the newest sound */
    DWORD heard = 0;            /* the last answer */
    DWORD queued = 0;           /* and the library's own */
} g_voice;

/* The video starts again, which only happens to the commentary of the driving school. */
static void __stdcall Reset(Track *track)
{
    g_reset(track);
    g_voice = {track->ring, true};
}

/*
 * How many bytes of a video's sound have been heard.
 *
 * The first picture of a video brings a second of sound. When the game skips it, as it does with
 * the commentary of the driving school, sound comes no sooner than it is needed, and waiting for it
 * would leave gaps. There is nothing to see in that video, so the library's own answer will do.
 */
static DWORD __stdcall Played(Track *track)
{
    const DWORD queued = g_queued(track);   /* also passes on new sound */
    Ring *ring = track->ring;
    if (!ring || !queued)
        return queued;
    if (ring != g_voice.ring || queued < g_voice.queued)
        g_voice = {ring, track->decoded < track->rate / 2};     /* another video */
    g_voice.queued = queued;
    if (g_voice.shortOfSound)
        return queued;

    /* The timer has its own thread, so take values that belong together, or wait for the next call. */
    const DWORD written = ring->written, silence = ring->silence, writeOffset = ring->writeOffset;
    DWORD playing;
    if (*g_timerBusy)
        return g_voice.heard;
    if (ring->buffer->GetCurrentPosition(&playing, NULL) != DS_OK)
        return queued;
    if (*g_timerBusy || ring->written != written)
        return g_voice.heard;

    const DWORD sound = written - silence;
    if (sound != g_voice.sound)
    {
        g_voice.sound = sound;
        g_voice.silence = silence;
    }
    const DWORD waiting = ring->size - (playing + ring->size - writeOffset) % ring->size;
    int heard = (int)(written - waiting - g_voice.silence);
    if (heard > (int)sound)
        heard = sound;          /* the rest was silence */
    if (heard > (int)g_voice.heard)
        g_voice.heard = heard;
    return g_voice.heard;
}

/* Puts another function in the place of one that the library is about to choose. */
static bool Choose(BYTE *base, DWORD choice, DWORD offset, void *replacement)
{
    BYTE *const function = base + offset;
    DWORD protection;
    if (memcmp(base + choice, &function, sizeof(function)) ||
        !VirtualProtect(base + choice, sizeof(function), PAGE_EXECUTE_READWRITE, &protection))
        return false;
    memcpy(base + choice, &replacement, sizeof(replacement));
    VirtualProtect(base + choice, sizeof(function), protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), base + choice, sizeof(function));
    return true;
}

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

    g_queued = (PlayedFunction)(base + PLAYED_OFFSET);
    g_reset = (ResetFunction)(base + RESET_OFFSET);
    g_timerBusy = (const volatile LONG *)(base + TIMER_BUSY_OFFSET);
    if (Choose(base, RESET_CHOICE, RESET_OFFSET, (void *)Reset))
        Choose(base, PLAYED_CHOICE, PLAYED_OFFSET, (void *)Played);
}

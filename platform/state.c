/* state.c - saves all that the game knows to a file, and goes back to it.

   A state is a copy of the game's variables and of what it has allocated, not a list of what is in
   them. For that, tools/link.py puts the variables next to each other and lets the game allocate
   here, always at the same address, so that a pointer is still right the next time that the program
   runs. What belongs to Windows is not in it: the window, DirectX and the music player. Textures
   and sounds are made again from the game's data, and music that plays goes on.

   The addresses are only right for the very program that saved the state, so a state from another
   build is refused. */
#include <string.h>
#include "directx_local.h"
#include "car.h"
#include "comm_local.h"
#include "game.h"
#include "gamemode.h"
#include "race.h"
#include "sndevent.h"
#include "debug_local.h"
#include "video.h"
#include "winmain.h"

/* -- memory -- */

#define ARENA_PLACE     0x20000000      /* far from where Windows puts programs and libraries */
#define ARENA_SIZE      0x4000000
#define ALIGNMENT       16

typedef struct block_s
{
    struct block_s  *next;              /* the block behind it, NULL for the last */
    unsigned        size;               /* without this */
    int             used;
    int             unused;
} block_t;                              /* 0x10 */

typedef struct
{
    block_t         *first;
    char            *top;               /* the end of the last block */
    int             unused[2];
} arena_t;                              /* 0x10 */

static arena_t *g_arena;                /* at the start of the memory it describes */

static int StartArena(void)
{
    char *memory = VirtualAlloc((void *)ARENA_PLACE, ARENA_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

    if (!memory)        /* then states only work until the game ends */
        memory = VirtualAlloc(NULL, ARENA_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!memory)
        return 0;
    g_arena = (arena_t *)memory;
    g_arena->top = memory + sizeof(arena_t);
    return 1;
}

/* Used by the game instead of malloc */
void *__cdecl StateAlloc(size_t wanted)
{
    unsigned size = (wanted + ALIGNMENT - 1) & ~(ALIGNMENT - 1);
    block_t *last = NULL;
    block_t *block;

    if (size < wanted || (!g_arena && !StartArena()))
        return NULL;
    if (!size)
        size = ALIGNMENT;
    for (block = g_arena->first; block; block = block->next)
    {
        last = block;
        if (block->used || block->size < size)
            continue;
        if (block->size >= size + sizeof(block_t) + ALIGNMENT)
        {
            block_t *rest = (block_t *)((char *)(block + 1) + size);

            rest->next = block->next;
            rest->size = block->size - size - sizeof(block_t);
            rest->used = 0;
            block->next = rest;
            block->size = size;
        }
        block->used = 1;
        return block + 1;
    }
    if ((unsigned)((char *)g_arena + ARENA_SIZE - g_arena->top) < size + sizeof(block_t))
        return NULL;
    block = (block_t *)g_arena->top;
    block->next = NULL;
    block->size = size;
    block->used = 1;
    if (last)
        last->next = block;
    else
        g_arena->first = block;
    g_arena->top = (char *)(block + 1) + size;
    return block + 1;
}

/* Used by the game instead of free */
void __cdecl StateFree(void *memory)
{
    block_t *block;

    if (!memory)
        return;
    ((block_t *)memory - 1)->used = 0;
    for (block = g_arena->first; block; block = block->next)
    {
        while (!block->used && block->next && !block->next->used)
        {
            block->size += sizeof(block_t) + block->next->size;
            block->next = block->next->next;
        }
    }
}

/* -- the file -- */

#define SCHOOL_VOICE    110             /* number of the video, as in src/comment.c */
#define MAGIC           0x5453524d      /* "MRST" */

typedef struct
{
    int             looping;
    DWORD           frequency;
    LONG            volume;
} playing_t;

typedef struct
{
    DWORD           magic;
    DWORD           build;              /* when the program was linked */
    DWORD           size;               /* of the file */
    void            *arena;
    DWORD           dataSize, memorySize, arenaSize;
    DWORD           clock;
    /* DirectX variables that belong to the game */
    D3DCOLORVALUE   background;
    char            *carSamples;
    sampleChunk_t   *carChunks[CAR_SLOTS * CAR_SAMPLES];
    playing_t       playing[MAX_SOUND_BUFFERS];
} header_t;

/* marks that tools/link.py puts around the variables */
extern char g_stateDataFirst[], g_stateDataLast[], g_stateMemoryFirst[], g_stateMemoryLast[];

static playing_t g_playing[MAX_SOUND_BUFFERS];
static int g_silent;                    /* why: a HOLD_ for each reason */

static DWORD Build(void)
{
    char *program = (char *)GetModuleHandle(NULL);

    return ((IMAGE_NT_HEADERS *)(program + ((IMAGE_DOS_HEADER *)program)->e_lfanew))->FileHeader.TimeDateStamp;
}

static void NotePlaying(playing_t *playing)
{
    DWORD status;
    int i;

    memset(playing, 0, sizeof(g_playing));
    for (i = 0; g_soundAvailable && i < MAX_SOUND_BUFFERS; i++)
    {
        LPDIRECTSOUNDBUFFER buffer = g_soundBuffers[i];

        if (!buffer || IDirectSoundBuffer_GetStatus(buffer, &status) != DS_OK || !(status & DSBSTATUS_LOOPING))
            continue;
        playing[i].looping = 1;
        IDirectSoundBuffer_GetFrequency(buffer, &playing[i].frequency);
        IDirectSoundBuffer_GetVolume(buffer, &playing[i].volume);
    }
}

static void PlayAgain(const playing_t *playing)
{
    int i;

    for (i = 0; g_soundAvailable && i < MAX_SOUND_BUFFERS; i++)
    {
        LPDIRECTSOUNDBUFFER buffer = g_soundBuffers[i];

        if (!buffer || !playing[i].looping)
            continue;
        IDirectSoundBuffer_SetFrequency(buffer, playing[i].frequency);
        IDirectSoundBuffer_SetVolume(buffer, playing[i].volume);
        IDirectSoundBuffer_Play(buffer, 0, 0, DSBPLAY_LOOPING);
    }
}

/* Sounds that do not repeat are over by the time the game goes on. */
void StateHoldSound(int reason, int hold, int goOn)
{
    int before = g_silent;

    g_silent = hold ? g_silent | reason : g_silent & ~reason;
    if (g_silent && !before)
    {
        NotePlaying(g_playing);
        sub_444110();
    }
    else if (before && !goOn)
        memset(g_playing, 0, sizeof(g_playing));
    else if (before && !g_silent)
        PlayAgain(g_playing);
}

void __cdecl StateSetSound(int on)
{
    StateHoldSound(HOLD_DEBUG, !on, 1);
}

const char *__cdecl StateWhyNot(void)
{
    if (!g_4734c8 || !g_arena)
        return "needs a 3D card";
    if (g_592af0.hostId)
        return "not in a network game";
    return NULL;
}

static int Write(HANDLE file, const void *from, DWORD size)
{
    DWORD written;

    return WriteFile(file, from, size, &written, NULL) && written == size;
}

const char *__cdecl StateSave(HANDLE file, DWORD clock)
{
    static header_t header;
    D3DMATERIAL material;

    if (StateWhyNot())
        return StateWhyNot();
    memset(&header, 0, sizeof(header));
    header.magic = MAGIC;
    header.build = Build();
    header.arena = g_arena;
    header.dataSize = g_stateDataLast - g_stateDataFirst;
    header.memorySize = g_stateMemoryLast - g_stateMemoryFirst;
    header.arenaSize = g_arena->top - (char *)g_arena;
    header.size = sizeof(header) + header.dataSize + header.memorySize + header.arenaSize;
    header.clock = clock;
    memset(&material, 0, sizeof(material));
    material.dwSize = sizeof(material);
    IDirect3DMaterial2_GetMaterial(g_background, &material);
    header.background = material.diffuse;
    header.carSamples = g_4ca5b8;
    memcpy(header.carChunks, g_4cc710, sizeof(header.carChunks));
    if (g_silent)
        memcpy(header.playing, g_playing, sizeof(header.playing));
    else
        NotePlaying(header.playing);
    if (!Write(file, &header, sizeof(header)) ||
        !Write(file, g_stateDataFirst, header.dataSize) ||
        !Write(file, g_stateMemoryFirst, header.memorySize) ||
        !Write(file, g_arena, header.arenaSize))
        return "the file could not be written";
    return NULL;
}

static void MakeSounds(void)
{
    int i;

    if (!g_soundAvailable)
        return;
    sub_444190(0);
    for (i = FIRST_CAR_BUFFER; i < MAX_SOUND_BUFFERS; i++)
    {
        if (g_soundBuffers[i])
        {
            IDirectSoundBuffer_Release(g_soundBuffers[i]);
            g_soundBuffers[i] = NULL;
        }
    }
    memset(g_4c7190, 0, sizeof(g_4c7190));
    if (g_4734ec != MODE_RACE || !g_4ca5b8)
        return;
    for (i = 0; i < g_race.carCount; i++)
        sub_444640(i, g_game->players[i].team);
}

const char *__cdecl StateLoad(HANDLE file, DWORD *clock)
{
    DWORD size = GetFileSize(file, NULL);
    DWORD read;
    header_t *header;
    const char *wrong = NULL;
    char *from;
    int video;

    if (StateWhyNot())
        return StateWhyNot();
    if (size < sizeof(header_t) || size > ARENA_SIZE * 2)
        return "the file is damaged";
    header = VirtualAlloc(NULL, size, MEM_COMMIT, PAGE_READWRITE);
    if (!header)
        return "out of memory";
    if (!ReadFile(file, header, size, &read, NULL) || read != size || header->magic != MAGIC)
        wrong = "the file is damaged";
    else if (header->build != Build() || header->arena != g_arena)
        wrong = "it is from another build of the game";
    else if (header->size != size || header->dataSize != (DWORD)(g_stateDataLast - g_stateDataFirst) ||
             header->memorySize != (DWORD)(g_stateMemoryLast - g_stateMemoryFirst) ||
             header->arenaSize > ARENA_SIZE ||
             sizeof(header_t) + header->dataSize + header->memorySize + header->arenaSize != size)
        wrong = "the file is damaged";
    if (wrong)
    {
        VirtualFree(header, 0, MEM_RELEASE);
        return wrong;
    }

    sub_444110();
    sub_45cce0();
    from = (char *)(header + 1);
    memcpy(g_stateDataFirst, from, header->dataSize);
    from += header->dataSize;
    memcpy(g_stateMemoryFirst, from, header->memorySize);
    from += header->memorySize;
    memcpy(g_arena, from, header->arenaSize);
    g_4ca5b8 = header->carSamples;
    memcpy(g_4cc710, header->carChunks, sizeof(header->carChunks));

    sub_442c10();
    sub_443440();
    sub_443490();
    sub_442d60();
    g_currentTexture = (D3DTEXTUREHANDLE)-1;
    sub_442340((int)(header->background.r * 255 + 0.5f), (int)(header->background.g * 255 + 0.5f),
               (int)(header->background.b * 255 + 0.5f));
    MakeSounds();
    memcpy(g_playing, header->playing, sizeof(g_playing));
    g_silent &= ~HOLD_PAUSE;
    if (g_4734ec == MODE_RACE && g_race.unk_124)
        g_silent |= HOLD_PAUSE;         /* the state was saved on the pause screen */
    if (!g_silent)
        PlayAgain(g_playing);

    /* The video that played was closed. In driving school it is the teacher's voice, which starts
       with silence; elsewhere the game goes on as if the video were over. */
    video = g_47546c;
    g_475468 = NULL;
    g_47546c = 0;
    g_475474 = -1;
    if (video && g_4734ec == MODE_RACE && g_race.unk_108)
        sub_45ce60(SCHOOL_VOICE);

    PauseLoaded();
    SmoothForget();
    StartFrame();
    *clock = header->clock;
    VirtualFree(header, 0, MEM_RELEASE);
    return NULL;
}

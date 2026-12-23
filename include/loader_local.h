/* loader_local.h -- what only loader.c needs: the car cache and the chunk tags */

#ifndef LOADER_LOCAL_H
#define LOADER_LOCAL_H

#include "loader.h"

#define LEVEL_COUNT         84  /* entries in g_levelNames */
#define LEVEL_FILE_COUNT    80  /* levels below this are copied to the hard disc before loading */
#define LEVEL_CARS          83  /* index of cars.bin in g_levelNames */
#define LESSON_COUNT        5
#define CAR_SLOTS           8
#define CAR_PAGES           3
#define CAR_SAMPLES         5
#define CAR_MODELS          128 /* first car model in g_levelData.models */
#define CAR_FIRST_PAGE      128 /* first car page in g_levelData.pages */

#define TAG_CARS MAKEFOURCC('C', 'A', 'R', 'S')
#define TAG_SHAD MAKEFOURCC('S', 'H', 'A', 'D')
#define TAG_CRED MAKEFOURCC('C', 'R', 'E', 'D')
#define TAG_PSHD MAKEFOURCC('P', 'S', 'H', 'D')
#define TAG_PAGE MAKEFOURCC('P', 'A', 'G', 'E')
#define TAG_PALE MAKEFOURCC('P', 'A', 'L', 'E')
#define TAG_BOBJ MAKEFOURCC('B', 'O', 'B', 'J')
#define TAG_FMAK MAKEFOURCC('F', 'M', 'A', 'K')
#define TAG_ANIM MAKEFOURCC('A', 'N', 'I', 'M')
#define TAG_MARK MAKEFOURCC('M', 'A', 'R', 'K')
#define TAG_BPAL MAKEFOURCC('B', 'P', 'A', 'L')
#define TAG_EPAL MAKEFOURCC('E', 'P', 'A', 'L')
#define TAG_COLL MAKEFOURCC('C', 'O', 'L', 'L')
#define TAG_CAMP MAKEFOURCC('C', 'A', 'M', 'P')
#define TAG_SELS MAKEFOURCC('S', 'E', 'L', 'S')
#define TAG_IPOS MAKEFOURCC('I', 'P', 'O', 'S')
#define TAG_SHET MAKEFOURCC('S', 'H', 'E', 'T')
#define TAG_OBJT MAKEFOURCC('O', 'B', 'J', 'T')
#define TAG_SAMP MAKEFOURCC('S', 'A', 'M', 'P')

/* values of level_t.loadError (names are guesses) */
enum
{
    LOAD_OK,
    LOAD_NO_LEVEL_FILE,
    LOAD_NOT_INSTALLED,
    LOAD_BAD_LEVEL,
    LOAD_NO_TILE_FILE
};

/* one entry of the directory in cars.bin */
typedef struct
{
    s32         offset;             /* 0x0 */
    s32         size;               /* 0x4 */
} carEntry_t;                       /* 0x8 */

typedef struct
{
    u8          *buffer;                    /* 0x00 the car's chunks */
    u8          *pages[CAR_PAGES];          /* 0x04 */
    model_t     *models[2];                 /* 0x10 */
    s32         modelSizes[2];              /* 0x18 */
    s32         *samples[CAR_SAMPLES];      /* 0x20 */
    s32         sampleSizes[CAR_SAMPLES];   /* 0x34 */
    s32         uses;                       /* 0x48 players driving this car */
    s32         car;                        /* 0x4c index into the cars.bin directory */
    s32         failed;                     /* 0x50 */
} carSlot_t;                                /* 0x54 */

typedef struct
{
    s32         count;                      /* 0x00 cars copied into the cache */
    u8          *next;                      /* 0x04 */
    u8          *buffer;                    /* 0x08 0x30000 bytes of texture, then the models */
    model_t     *models[CAR_SLOTS * 2];     /* 0x0c */
} carCache_t;                               /* 0x4c */

/* source rectangle of a car's first texture page */
typedef struct
{
    s16         page, x, y;
} carPageRect_t;

typedef struct
{
    s16         x, y;
} carRect_t;

extern carCache_t g_carCache;                       // 0x0046d760
extern carEntry_t *g_carDirectory;                  // 0x0046d7ac
extern s32 g_46d7b0;
extern s32 g_levelFileSize;                         // 0x0046d7b4
extern u8 *g_levelFile;                             // 0x0046d7b8
extern void *g_tileData;                            // 0x0046d7bc
extern s32 g_tileSize;                              // 0x0046d7c0
extern char *g_levelNames[LEVEL_COUNT];             // 0x0046d7c8
extern char *g_tileSetNames[10];                    // 0x0046d918
extern char *g_lessonNames[LESSON_COUNT + 1];       // 0x0046d940
extern carPageRect_t g_carRects[CAR_SLOTS];         // 0x0046d958
extern carRect_t g_carSmallRects[CAR_SLOTS];        // 0x0046d988
extern s16 g_539d80[CAR_SLOTS];                     /* car chosen for each slot */
extern carSlot_t g_carSlots[CAR_SLOTS];             // 0x00592e30
extern image_t g_5930d0;                            /* the car models' colour image */

#endif

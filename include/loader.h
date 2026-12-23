/* loader.h -- loading track and image data */

#ifndef LOADER_H
#define LOADER_H

#include "geometry.h"
#include "menumodel.h"
#include "raster.h"
#include "draw2d.h"

#define CAR_SLOTS           8
#define CAR_SAMPLES         5

#define MAX_PAGES           256
#define LEVEL_MODELS        256
#define MAX_SHADOWS         100

/* one entry of level_t.shadows, filled from the SHAD chunks */
typedef struct
{
    SVECTOR     position;           /* 0x00 */
    model_t     *model;             /* 0x08 0 if there is no shadow */
    s32         radius;             /* 0x0c of the model */
    s32         depthBias;          /* 0x10 */
} shadow_t;                         /* 0x14 */

/* One blink or talk cycle of a character portrait */
typedef struct
{
    u16         frames;             /* 0x0 */
    u16         delay;              /* 0x2 ticks per frame */
    u16         minPause;           /* 0x4 */
    u16         maxPause;           /* 0x6 */
} faceCycle_t;                      /* 0x8 */

/* Animation of one character's portrait texture */
typedef struct
{
    faceCycle_t cycle[2];           /* 0x00 */
    s16         state;              /* 0x10 */
    u16         unk_12;             /* 0x12 */
    u16         frame;              /* 0x14 */
    u16         timer;              /* 0x16 */
    s32         sprite;             /* 0x18 index into the rectangle table */
    u32         offsets[1];         /* 0x1c per frame, byte offset of the pixels from here */
} faceAnim_t;

/* A loaded track or front end: the number of the level and everything a load fills in */
typedef struct
{
    s32         number;                     /* 0x0000 index into g_levelNames */
    u8          *pages[MAX_PAGES];          /* 0x0004 PAGE: texture pages, 256 x 256 */
    image_t     *images;                    /* 0x0404 IPOS: flags holds the texture page */
    model_t     *models[LEVEL_MODELS];        /* 0x0408 OBJT, by object_t.model; 0 if empty */
    floatVector_t *normals[LEVEL_MODELS];      /* 0x0808 of the vertices of each model */
    u8          *collision[256];            /* 0x0c08 COLL */
    struct tagRGBQUAD *palette;             /* 0x1008 PALE */
    u8          *sheetData;                 /* 0x100c SHET */
    u8          *credits;                   /* 0x1010 CRED */
    s32         imageCount;                 /* 0x1014 */
    imageBases_t *marks;                    /* 0x1018 MARK */
    imageGroups_t *groups;                  /* 0x101c FMAK */
    faceAnim_t  *anims[256];                /* 0x1020 ANIM */
    u8          *sels;                      /* 0x1420 SELS */
    struct gridPoint_t *camp;                     /* 0x1424 CAMP */
    u16         *bobj;                      /* 0x1428 BOBJ */
    u8          *bpal[14];                  /* 0x142c BPAL */
    u8          *epal[11];                  /* 0x1464 EPAL: palettes of the front end */
    s32         loadError;                  /* 0x1490 */
    shadow_t    shadows[MAX_SHADOWS];       /* 0x1494 SHAD, and where scene.c puts them */
    s32         shadowCount;                /* 0x1c64 */
    u8          *pshd;                      /* 0x1c68 PSHD */
} level_t;                                  /* 0x1c6c */

extern level_t g_levelData;                         // 0x005930e0

void sub_4133e0(char **data, int *size);
s32 sub_4133f0(char *path, char *drive);
s32 sub_4134d0(char *path, char *drive, s32 *size);
s32 sub_413580(char *path, char *drive, void **data, s32 *size);
void sub_4135d0(s32 level);
void sub_413710(s32 lesson);
void sub_413840(void);
void sub_413e30(void);
void sub_413e70(void);
void sub_413eb0(void);
void sub_413f10(s32 **samples, s32 *sizes);
void sub_413f50(s32 slot);
void sub_413f60(void);
void sub_4142a0(void);
void sub_414420(s32 car, s32 slot, s32 colour);
void sub_414630(s32 slot, s32 colour);
void sub_4148f0(s32 slot, u8 colour);
void sub_414980(void);
void sub_4149d0(model_t *model, s32 page, s32 x, s32 y, image_t *pos);
void sub_414ad0(void);
void sub_414c20(void);

extern s16 g_539d80[];              /* car of each player */

#endif

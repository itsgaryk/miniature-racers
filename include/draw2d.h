/* draw2d.h -- 2D draw list: sprites queued into depth buckets, then drawn in order */

#ifndef DRAW2D_H
#define DRAW2D_H

#include "types.h"

#define DEPTH_MAX 0x100

#define IMAGE_DOUBLE    0x0100     /* the draw offset is applied twice */
#define IMAGE_FLAG_1000 0x1000     /* selects the alternative blitter */
#define IMAGE_FLAG_8000 0x8000     /* copied out by sub_43c780 */

/* A position on the screen */
typedef struct
{
    s16 x;
    s16 y;
} iconPos_t;

typedef struct
{
    u8 w;
    u8 h;
} imageSize_t;

typedef struct
{
    union
    {
        u32 all;
        u16 colour;             /* all that a plain box sets */
    } flags;
    u8 u;
    u8 v;
    imageSize_t size;
} image_t;                      /* 8 bytes */

/* Number of the first image of each group */
typedef struct
{
    s32 unk_0;                  /* 0x00 */
    s32 unk_4;                  /* 0x04 the sinking effect */
    s32 unk_8;                  /* 0x08 */
    s32 unk_c;                  /* 0x0c the digits of the lap times */
    u8 unk_10[0xc];             /* 0x10 */
    s32 unk_1c;                 /* 0x1c banners */
    s32 unk_20;                 /* 0x20 HUD panels */
    s32 unk_24;                 /* 0x24 the player's HUD icon */
    u8 unk_28[8];               /* 0x28 */
    s32 unk_30;                 /* 0x30 */
    s32 unk_34;                 /* 0x34 */
    s32 unk_38;                 /* 0x38 */
    u8 unk_3c[4];               /* 0x3c */
    s32 unk_40;                 /* 0x40 font */
    u8 unk_44[4];               /* 0x44 */
    s32 unk_48;                 /* 0x48 */
    s32 unk_4c;                 /* 0x4c */
    u8 unk_50[4];               /* 0x50 */
    s32 unk_54;                 /* 0x54 score and ranking pips */
} imageBases_t;

typedef struct prim_t
{
    image_t *spr;
    s32 x;
    s32 y;
    struct prim_t *next;
} prim_t;                       /* 16 bytes */

/* Template for a one-off sprite, see sub_43c3b0. */
typedef struct
{
    s32 w;
    s32 h;
    u8 unk_8;
    u8 unk_9;
    u8 unk_a;
    u8 unk_b;                   /* non-zero: the flags are replaced by 0x2400 */
    u32 flags;
} spriteDef_t;

typedef struct
{
    u8 unk_0[0x2c];
    s32 unk_2c;                 /* 0x2c image a video stream is shown with */
    u8 unk_30[0xc];             /* 0x30 */
    s32 unk_3c;                 /* 0x3c first sprite of the panel drawn by sub_43c240 */
    u8 unk_40[0x1c];            /* 0x40 */
    s32 unk_5c;                 /* 0x5c */
} unk5940fc_t;

extern s32 g_51b86c;            /* draw offset x */
extern s32 g_51b870;            /* draw offset y */
extern s32 g_51b874;            /* draw order and depth scale selector */
extern s32 g_520080;            /* non-zero: always use sub_40c110 */
extern s32 g_470a08;            /* depth bucket splitting the two passes */
extern spriteDef_t g_470a10;
extern s32 g_470a20[];
extern image_t g_4d1a00[];     /* pool of one-off sprites */
extern prim_t g_4f3210[];       /* pool of list entries */
extern prim_t *g_51fc78;        /* next free list entry */
extern image_t *g_52007c;      /* next free one-off sprite */
extern prim_t *g_543570[DEPTH_MAX + 1];
extern image_t *g_5934e4;       /* image table */
extern imageBases_t *g_5940f8;
extern unk5940fc_t *g_5940fc;

void sub_43c1b0(image_t *spr, s32 depth, s32 x, s32 y);
void sub_43c240(s32 depth, s32 x, s32 y, s32 frame);
void sub_43c3b0(spriteDef_t *def, s32 depth, s32 x, s32 y);
void sub_43c470(u32 flags, s32 depth, s32 x, s32 y, s32 w, s32 h);
void sub_43c520(s32 firstPass);
void sub_43c6d0(void);
void sub_43c700(s32 x, s32 y);
void sub_43c710(s32 degrees, s32 width, s32 height);
void sub_43c780(prim_t *out);
void sub_43c7e0(prim_t *p);

#endif

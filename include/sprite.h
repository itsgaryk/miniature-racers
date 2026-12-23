/* sprite.h -- flat textured rectangles in the 3D scene */

#ifndef SPRITE_H
#define SPRITE_H

#include "geometry.h"

#define MAX_SPRITES     300

/* The same layout as a primitive in an OBJT chunk (docs/ASSET_FORMATS.md) */
typedef struct
{
    u16         vertex;             /* 0x00 */
    u16         texture;            /* 0x02 */
    s32         u;                  /* 0x04 */
    s32         v;                  /* 0x08 */
} corner_t;                         /* 0x0c */

typedef struct sprite_s
{
    u16         size;               /* 0x00 */
    u16         cornerCount;        /* 0x02 */
    corner_t    corners[5];         /* 0x04 the last repeats the first */
    u8          unk_40[0x18];       /* 0x40 */
    SVECTOR     unk_58;             /* 0x58 */
    SVECTOR     unk_60;             /* 0x60 */
    s16         width;              /* 0x68 */
    s16         height;             /* 0x6a */
    s16         unk_6c;             /* 0x6c */
    s16         unk_6e;             /* 0x6e */
    SVECTOR     vertices[4];        /* 0x70 */
    struct sprite_s *next;          /* 0x90 */
    s16         unk_94;             /* 0x94 */
    s16         unk_96;             /* 0x96 */
    u32         unk_98[8];          /* 0x98 colours, probably */
    s32         unk_b8;             /* 0xb8 */
} sprite_t;                         /* 0xbc */

/* A rectangle of a texture page */
typedef struct
{
    u32         page;               /* 0x0 the low byte is the page */
    u8          x;                  /* 0x4 */
    u8          y;                  /* 0x5 */
    u8          w;                  /* 0x6 */
    u8          h;                  /* 0x7 */
} texRect_t;                        /* 0x8 */

typedef struct
{
    s16         x;
    s16         y;
} screenPos_t;

/* A sprite on the screen, from sub_420cd0 */
typedef struct
{
    texRect_t   *texture;           /* 0x0 */
    s32         unk_4;              /* 0x4 */
    s16         unk_8;              /* 0x8 -0x8000 to show it, 0 to hide it */
    s16         unk_a;              /* 0xa */
} quad_t;

/* Where each group of textures starts in g_5934e4 */
typedef struct
{
    s32         unk_0;              /* 0x00 */
    s32         unk_4;              /* 0x04 */
    s32         unk_8;              /* 0x08 */
    s32         unk_c;              /* 0x0c the digits of the lap times */
    s32         unk_10[3];          /* 0x10 */
    s32         unk_1c;             /* 0x1c the banners */
    s32         unk_20[13];         /* 0x20 */
    s32         unk_54;             /* 0x54 */
} textureBases_t;

extern texRect_t *g_5934e4;
extern textureBases_t *g_5940f8;
extern sprite_t *g_freeSprites;                 // 0x0050db6c
extern sprite_t *g_sprites;                     // 0x0050db70
extern s32 g_freeSpriteCount;                   // 0x0050db74
extern sprite_t g_spritePool[MAX_SPRITES];      // 0x004f7310

#endif

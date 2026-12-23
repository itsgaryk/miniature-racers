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

extern sprite_t *g_freeSprites;                 // 0x0050db6c
extern sprite_t *g_sprites;                     // 0x0050db70
extern s32 g_freeSpriteCount;                   // 0x0050db74
extern sprite_t g_spritePool[MAX_SPRITES];      // 0x004f7310

#endif

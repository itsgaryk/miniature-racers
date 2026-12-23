/* globals.h -- game-wide variables at 0x0050d1c4-0x0050db74 that several units use
 *
 * These are probably members of one struct: after a store to one of the arrays the original
 * reads the counts again (sub_41ff50, sub_420190, sub_420230, sub_420c50), which the compiler
 * does not do for separate variables. car.h, game.h, object.h, sheet.h and sprite.h declare
 * others from the same range. They stay separate here until the whole struct is known.
 */

#ifndef GLOBALS_H
#define GLOBALS_H

#include "geometry.h"

/* a race camera */
typedef struct camera_t
{
    SVECTOR angle;          /* 0x00 */
    s32 x, y, z;            /* 0x08 */
    s32 targetX;            /* 0x14 */
    s32 targetY;            /* 0x18 */
    s32 targetZ;            /* 0x1c */
    u8 pad_20[0x54 - 0x20];
    s32 unk_54;             /* 0x54 */
    s32 started;            /* 0x58 */
    s32 unk_5c;             /* 0x5c */
    u8 unk_60[0xc];         /* 0x60 */
    s16 unk_6c;             /* 0x6c */
    u8 unk_6e[2];           /* 0x6e */
} camera_t;                 /* 0x70 the end is not proven */

extern camera_t g_50d1c4;
extern s32 g_50d2a4;                /* a car index, -1 for none */
extern s32 g_50d2a8;
extern s32 g_50d2ac;
extern s32 g_50d2c8;
extern s32 g_50d2cc;
extern s32 g_50d2d8;
extern s32 g_50d2f4;
extern s32 g_50d2f8;                /* non-zero for team play */
extern s32 g_50d31c;                /* number of players */
extern s32 g_50d328;
extern s32 g_50d370;
extern s32 g_50d378;
extern s32 g_50d37c;
extern s16 g_50d3a0;                /* screen width */
extern s16 g_50d3a2;                /* screen height */
extern s16 g_50d3a8;                /* camera offset, x */
extern s16 g_50d3aa;                /* camera offset, y */
extern s32 g_50d3dc;                /* farthest depth drawn */
extern s16 g_50d410;
extern s32 g_50d414;
extern s32 g_50d514;                /* screen offset */
extern s32 g_50d518;
extern s32 g_50d51c;
extern s32 g_50d528;                /* counts calls of sub_43cf70 */
extern s32 g_50d52c;                /* speed scale, 4.12 */
extern s32 g_50d53c;                /* number of active cars */
extern s32 g_50d540;
extern s32 g_50d544;
extern s32 g_50d548;
extern s32 g_50d54c;
extern s32 g_50d550;
extern s32 g_50d578;
extern s32 g_50d57c;
extern s32 g_50d584;
extern s32 g_50d608;                /* number of sides shown on the HUD */
extern s32 g_50d614;                /* number of free icons */
extern s32 g_50d61c;                /* clock is running */
extern s32 g_50d620;                /* countdown is running */
extern s32 g_50d628;                /* countdown elapsed time */
extern s32 g_50d630;                /* countdown limit, 0x7fffffff if none */
extern u8 g_50d63c[8];              /* clock digits, as ASCII */
extern u8 g_50d644[8];              /* split time digits */
extern u8 g_50d64c[8];              /* clock digits at the previous split */
extern s16 g_50d7c0[8];             /* score of each side */
extern s32 g_50d7d0;                /* pips needed to win */
extern s32 g_50d7d4;
extern s32 g_50d7d8;
extern s16 g_50d7e0[8];             /* car numbers in ranking order */
extern s32 g_50d7f0[8][24];         /* state of each side's pips */
extern s32 g_50daf0[8];             /* side's panel is on the right */
extern s16 g_50db10[8];             /* energy bar: shown value */
extern s16 g_50db20[8];             /* energy bar: length */
extern s16 g_50db30[8];             /* energy bar: style */
extern s32 g_50db40;                /* number of glyph icons */
extern s32 g_50db44;
extern s32 g_50db58;                /* number of placement records */

#endif

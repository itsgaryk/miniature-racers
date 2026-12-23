/* trackmap.h -- the cars that drive over the map between the races of a tournament */

#ifndef TRACKMAP_H
#define TRACKMAP_H

#include "cheat.h"
#include "loader.h"
#include "types.h"

#define MAP_CARS        8
#define MAP_COLUMNS     30
/* A path over the map is an array of these with, in some squares, a number in the low bits. */
#define MAP_HEADING     0xf000
#define MAP_UP          0x1000
#define MAP_DOWN        0x2000
#define MAP_RIGHT       0x4000
#define MAP_LEFT        0x8000

/* A car on the map. Positions are in pixels * 4096, and a square is 5 by 5 pixels. */
typedef struct
{
    s32 x, y;                       /* 0x00 */
    s32 targetX, targetY;           /* 0x08 */
    s32 column, row;                /* 0x10 */
    s16 unk_18;                     /* 0x18 */
    s16 unk_1a;                     /* 0x1a */
    s16 unk_1c;                     /* 0x1c */
    s32 speed;                      /* 0x20 */
    u16 heading;                    /* 0x24 */
    s32 forward;                    /* 0x28 not 0 if it drives towards the later races */
    s32 step;                       /* 0x2c 1 or -1: how to get to the next square in path */
    u16 *path;                      /* 0x30 the current square */
    s16 unk_34;                     /* 0x34 */
    u16 squares;                    /* 0x36 squares left to drive */
    s32 state;                      /* 0x38 */
    u16 frame;                      /* 0x3c frames since the state began */
    u16 delay;                      /* 0x3e frames before it leaves */
    s32 arrived;                    /* 0x40 */
    u16 unk_44;                     /* 0x44 */
    u16 character;                  /* 0x46 */
    image_t *sprite;             /* 0x48 */
} mapCar_t;                         /* 0x4c */

/* A race of the tournament and the way to it from the one before */
typedef struct
{
    s32 unk_0[4];                   /* 0x00 */
    u8 track;                       /* 0x10 see sub_445cc0 */
    u8 unk_11;                      /* 0x11 */
    u16 squares;                    /* 0x12 */
    u16 unk_14;                     /* 0x14 */
    u16 path[101];                  /* 0x16 */
} mapRace_t;                        /* 0xe0 */

void sub_4214f0(mapCar_t *car);
s32 sub_421930(mapCar_t *car, s16 *across, s16 *down, s32 frame, s32 image, u16 *turn);
s32 sub_421aa0(mapCar_t *car, s16 *across, s16 *down, s32 frame, s32 image, u16 *turn);
s32 sub_421c10(void);
s32 sub_421cf0(mapCar_t *car, u16 number);
void sub_421d90(mapCar_t *car, u16 number);
void sub_421f10(mapCar_t *car, u16 number);
s32 sub_422060(mapCar_t *car, u16 number);
void sub_4220c0(mapRace_t *race, u16 squares, s32 forward);
void sub_4223f0(s32 column, s32 row);
void sub_422550(u16 count);

extern s16 g_46e180;
extern u8 g_472438[];               /* what is in each square of the map */
extern s32 g_473620[8];             /* speeds, pixels * 16 a frame */
extern s32 g_473640[22];
extern s32 g_473698[22];
extern s32 g_4736f0[22];
extern s32 g_473748[8];
extern u16 g_473768[];              /* turned by, in 16ths of a turn */
extern u16 g_473780[];
extern u16 g_4737b0[];
extern u16 g_4737e0[];
extern u16 g_473810[];
extern u16 g_473828[];
extern u16 g_473834[];
extern u16 g_473860[];
extern s16 g_473878[];
extern s16 g_473890[];
extern s16 g_4738a8[];
extern s16 g_4738d8[];
extern s16 g_473908[];
extern s16 g_473938[];
extern s16 g_473968[];
extern s16 g_473978[];
extern s16 g_473988[];
extern s16 g_473998[];
extern mapRace_t *g_47b898;         /* the race to drive to, or from */
extern s16 g_47b89c;
extern u16 g_47b89e;
extern u16 g_47b8a0;                /* cars that have left */
extern u16 g_47b8a2;                /* squares between the cars at the end */
extern s32 g_47b8a4;                /* mapCar_t.forward of the next cars to leave */
extern s32 g_47b8a8;                /* cars still have to leave */
extern u16 g_5169b8[1000];          /* the path so far */
extern u16 g_517188;                /* its length */
extern s32 g_51719c;
extern image_t *g_5171a0;        /* sprites of the map */

#endif

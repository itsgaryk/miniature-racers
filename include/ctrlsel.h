/* ctrlsel.h -- choosing controllers */

#ifndef CTRLSEL_H
#define CTRLSEL_H

#include "types.h"
#include "gametype.h"
#include "menu.h"

typedef struct gridPoint_t
{
    s32 x;
    s32 y;
} gridPoint_t;

/* The cursor that glides between grid positions; 24.8 fixed point. */
typedef struct glide_t
{
    s32 x;
    s32 y;
    s32 speedX;
    s32 speedY;
    s32 accelX;
    s32 accelY;
    s32 targetX;
    s32 targetY;
    s32 topX;
    s32 topY;
    s32 pending;
    u16 steps;
} glide_t;

/* Track choice */
typedef struct courseCursor_t
{
    u8 group;
    u8 course[8]; /* the course picked in each group */
} courseCursor_t;

extern u8 g_470548[8];
extern u8 g_470550[8];
extern u8 g_470558[8];
extern u8 g_470560[8];
extern u8 g_470568[8];
extern u8 g_470570[8];
extern u8 g_470578[8];
extern u8 g_470580[8];
extern u8 g_470588[8];
extern u8 g_470590[8];
extern u8 g_470598[10];
extern char *g_473588[];
extern panel_t g_ctrlsel_5176b8;
extern menuModel_t g_ctrlsel_5176f8;
extern u8 g_ctrlsel_517786;
extern u8 g_ctrlsel_517787;
extern u8 g_ctrlsel_517788; /* tween ids */
extern u8 g_ctrlsel_51778a;
extern glide_t g_5191d4;
extern s32 g_519204; /* bounds */
extern s32 g_519208;
extern s32 g_51920c;
extern s32 g_519210;
extern gridPoint_t *g_519214; /* 30 per row */
extern courseCursor_t g_519b1e;
extern u8 g_519b2a[8]; /* tracks available in each group */
extern u8 g_519b32[];  /* the available tracks */

s32 sub_433860(void);
void sub_433a10(s32 *x, s32 *y);
void sub_433a30(s32 x, s32 y);
void sub_433a70(s32 column, s32 row);
void sub_433a90(s32 minY, s32 maxY, s32 minX, s32 maxX);
void sub_433ac0(s32 column, s32 row);
void sub_433bb0(void);
s32 sub_433ca0(s32 refresh);
s32 sub_433e20(s32 group, s32 index);
void sub_433e50(void);
s32 sub_4340f0(void);
s32 sub_434160(s32 group);
void sub_434190(s32 count);

#endif

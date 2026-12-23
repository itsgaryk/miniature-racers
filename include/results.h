/* results.h -- the results screen */

#ifndef RESULTS_H
#define RESULTS_H

#include "netgame.h"
#include "sound.h"
#include "menumodel.h"
#include "types.h"
#include "geometry.h"
#include "draw2d.h"
#include "text.h"

/* The race results screen. Its box columns have to be one object: the
   compiler reaches one set from a pointer into the other. */
typedef struct resultsScreen_t
{
    textBox_t title[3];      /* 519DF8 */
    textBox_t drivers[3][8]; /* 519E64: position, name, value */
    u8 unk_3cc[0x50];
    s32 points[8];          /* 51A214: points still to be counted */
    textBox_t totals[3][8]; /* 51A234 */
    u8 offsetTween;         /* 51A594 */
    u8 pointTween;          /* 51A595 */
    s8 row;                 /* row whose points are being counted */
    s8 wait;                /* frames until the next point */
    u8 state;               /* step of the points animation */
} resultsScreen_t;

extern spriteDef_t g_46db60;
extern resultsScreen_t g_results_519df8;
extern s32 g_51b5e8[8]; /* value shown on each row */
extern s32 g_592e18;
extern s32 g_592e20;

void sub_41a830(s32 screen, s16 x, s16 y);
void sub_41aa40(textBox_t (*boxes)[8], s32 screen, s16 x);
void sub_41aab0(textBox_t (*boxes)[8], s32 i, s32 screen, s16 x);
void sub_41af70(s32 screen, s16 x, s16 y);
void sub_41b230(s32 i, s16 points);
void sub_41b320(void);
u8 sub_41b760(void);

#endif

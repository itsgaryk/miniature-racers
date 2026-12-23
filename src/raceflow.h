/* raceflow.h -- times, scores and ammunition shown during a race */

#ifndef RACEFLOW_H
#define RACEFLOW_H

#include <string.h>

#include "netgame.h"

#define TIME_DIGITS     8

/* INTERIM SHARED TYPES: sub_40c4e0 belongs to another unit. */

/* How sub_40c4e0 draws an icon */
typedef struct
{
    s32         unk_0;              /* 0x0 which icon */
    s16         unk_4;              /* 0x4 */
    u8          unk_6;              /* 0x6 */
    u8          unk_7;              /* 0x7 */
} iconStyle_t;

/* end INTERIM SHARED TYPES */

extern s32 g_4734dc;                /* height of the screen in pixels, by its use */
extern s16 g_46e528[TIME_DIGITS];   /* x of each character of the best time */
extern s16 g_46e538[TIME_DIGITS];   /* y */
extern s16 g_46e548[TIME_DIGITS];   /* its first texture */
extern s32 g_46e558[TIME_DIGITS];   /* added to a digit to find its texture */
extern s16 g_46e598[];              /* icon by player_t.controller */
extern iconStyle_t g_46e5a8;
extern s32 g_46e5b0[TIME_DIGITS];
extern s32 g_46e5d0[TIME_DIGITS];
extern s32 g_50d2c4;
extern quad_t *g_50d618;
extern s32 g_50d624;
extern s32 g_50d630;                /* the best time */
extern u8 g_50d634[TIME_DIGITS];    /* its digits; 0 hides one */
extern u8 g_50d63c[TIME_DIGITS];
extern u8 g_50d644[TIME_DIGITS];
extern quad_t *g_50d654[TIME_DIGITS + 1];
extern quad_t *g_50d678[TIME_DIGITS];
extern quad_t *g_50d698[TIME_DIGITS + 1];
extern s16 g_50db10[];
extern s16 g_50db30[];
extern s32 g_592df8;

/* Functions of other units */
void sub_40c4e0(iconStyle_t *style, s32 x, s32 y, s32 a4);
void sub_41ff50(void);
void sub_420250(void);
void sub_43cbf0(s32 time, char *text);

void sub_41f5e0(void);
void sub_41f770(void);
void sub_41fa70(s32 player);
void sub_41fbf0(void);
void sub_41fc60(void);
void sub_41fcd0(s32 used);

#endif

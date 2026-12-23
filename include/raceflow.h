/* raceflow.h -- times, scores and ammunition shown during a race */

#ifndef RACEFLOW_H
#define RACEFLOW_H

#include <string.h>

#include "netgame.h"
#include "raster.h"
#include "table.h"

#define TIME_DIGITS     8

extern s16 g_46e528[TIME_DIGITS];   /* x of each character of the best time */
extern s16 g_46e538[TIME_DIGITS];   /* y */
extern s16 g_46e548[TIME_DIGITS];   /* its first texture */
extern s32 g_46e558[TIME_DIGITS];   /* added to a digit to find its texture */
extern s16 g_46e598[];              /* icon by player_t.controller */
extern image_t g_46e5a8;
extern s32 g_46e5b0[TIME_DIGITS];
extern s32 g_46e5d0[TIME_DIGITS];
extern s32 g_50d2c4;
extern icon_t *g_50d618;
extern s32 g_50d624;
extern u8 g_50d634[TIME_DIGITS];    /* its digits; 0 hides one */
extern icon_t *g_50d654[TIME_DIGITS + 1];
extern icon_t *g_50d678[TIME_DIGITS];
extern icon_t *g_50d698[TIME_DIGITS + 1];

/* Functions of other units */
void sub_41ff50(void);
void sub_420250(void);

void sub_41f5e0(void);
void sub_41f770(void);
void sub_41fa70(s32 player);
void sub_41fbf0(void);
void sub_41fc60(void);
void sub_41fcd0(s32 used);

#endif

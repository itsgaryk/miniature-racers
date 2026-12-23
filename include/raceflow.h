/* raceflow.h -- times, scores and ammunition shown during a race */

#ifndef RACEFLOW_H
#define RACEFLOW_H

#include <string.h>

#include "digits.h"
#include "netgame.h"
#include "raster.h"
#include "table.h"
#include "video.h"

#define TIME_DIGITS     8

extern s16 g_46e4f8[TIME_DIGITS];   /* the clock: x of each character */
extern s16 g_46e508[TIME_DIGITS];   /* y */
extern s16 g_46e518[TIME_DIGITS];   /* its first image */
extern s16 g_46e528[TIME_DIGITS];   /* x of each character of the best time */
extern s16 g_46e538[TIME_DIGITS];   /* y */
extern s16 g_46e548[TIME_DIGITS];   /* its first texture */
extern s32 g_46e558[TIME_DIGITS];   /* added to a digit to find its texture */
extern s32 g_46e578[];              /* pip image by player_t.controller */
extern s16 g_46e598[];              /* icon by player_t.controller */
extern image_t g_46e5a8;
extern s32 g_46e5b0[TIME_DIGITS];
extern s32 g_46e5d0[TIME_DIGITS];

/* Functions of other units */
void sub_41ff50(void);
void sub_420190(void);
void sub_420250(void);
void sub_420430(void);
void sub_420710(void);
void sub_427710(void);

void sub_41f1e0(void);
void sub_41f5e0(void);
void sub_41f770(void);
void sub_41fa70(s32 player);
void sub_41fbf0(void);
void sub_41fc60(void);
void sub_41fcd0(s32 used);

#endif

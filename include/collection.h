/* collection.h -- cars won in a challenge: the checks and the collection screen */

#ifndef COLLECTION_H
#define COLLECTION_H

#include "game.h"
#include "geometry.h"
#include "menumodel.h"
#include "raster.h"
#include "text.h"

extern s8 g_46dae8[6];
extern s32 g_46daf0[6]; /* percentages of the course time */
extern s8 g_46db08[8];  /* level unlocked on each course, by kind of award */
extern s8 g_46db10[8];
extern s8 g_46db18[8];
extern s8 g_46db20[8];
extern s8 g_46db28[8];
extern s8 g_46db30[8];

void sub_418950(s32 screen, s16 x, s16 y);
s32 sub_4192e0(s32 withExit);
s32 sub_419410(void);
s32 sub_419580(void);
void sub_419690(character_t *player, s32 level);
s32 sub_419740(void);
s32 sub_419790(void);
s32 sub_419800(void);
s32 sub_419870(void);
s32 sub_4198e0(void);
s32 sub_4199a0(void);
void sub_419a60(void);
void sub_419ad0(worldObject_t *model, MATRIX *camera);

#endif

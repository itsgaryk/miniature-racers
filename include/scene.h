/* scene.h -- the shadows of the objects on a track */

#ifndef SCENE_H
#define SCENE_H

#include "game.h"
#include "geometry.h"
#include "loader.h"
#include "race.h"
#include "raster.h"

extern s32 g_46c2e8[4];
extern u8 g_46c5b0[TRACK_COUNT];
extern s32 g_4734d0;                    /* not 0: draw shadows */
extern s32 g_4734f0;
extern s32 g_471ddc;
extern s32 g_471de0;
extern SVECTOR g_47b5f0;
extern MATRIX g_47b5f8;
extern s32 g_58f868;

void sub_404880(void);
void sub_404bb0(SVECTOR *v);
void sub_404bf0(MATRIX *m);
void sub_404cb0(shadow_t *shadow, MATRIX *m);
s32 sub_404d20(s32 track);
void sub_404d40(s32 toMenu);

sprite_t *sub_4088b0(s16 vehicle, s16 width, s16 depth);

#endif

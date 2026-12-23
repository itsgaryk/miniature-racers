/* scene.h -- the shadows of the objects on a track */

#ifndef SCENE_H
#define SCENE_H

#include "car.h"
#include "types.h"
#include "game.h"
#include "geometry.h"
#include "race.h"
#include "raster.h"

#define MAX_SHADOWS     100

typedef struct
{
    SVECTOR     position;           /* 0x00 */
    model_t     *model;             /* 0x08 0 if there is no shadow */
    s32         radius;             /* 0x0c of the model */
    s32         depthBias;          /* 0x10 */
} shadow_t;                         /* 0x14 */

extern s32 g_46c2e8[4];
extern u8 g_46c5b0[TRACK_COUNT];
extern s32 g_4734d0;                    /* not 0: draw shadows */
extern s32 g_4734f0;
extern s32 g_471ddc;
extern s32 g_471de0;
extern SVECTOR g_47b5f0;
extern MATRIX g_47b5f8;
extern s32 g_58f868;
extern u8 *g_594568;
extern shadow_t g_594574[MAX_SHADOWS];
extern s32 g_594d44;                    /* number of shadow models */

void sub_404880(void);
void sub_404bb0(SVECTOR *v);
void sub_404bf0(MATRIX *m);
void sub_404cb0(shadow_t *shadow, MATRIX *m);
s32 sub_404d20(s32 track);
void sub_404d40(s32 toMenu);

sprite_t *sub_4088b0(s16 vehicle, s16 width, s16 depth);

#endif

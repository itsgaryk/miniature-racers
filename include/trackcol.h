/* trackcol.h -- finding a way out of walls, loading the shape of a track */

#ifndef TRACKCOL_H
#define TRACKCOL_H

#include "race.h"
#include "gamemath.h"
#include "results.h"
#include "geometry.h"
#include "loader.h"
#include "sheet.h"
#include "types.h"

#define MAX_CHECKPOINTS 100
#define MAX_VIEWS       100
#define CHECKPOINTS_END 0xffff

typedef struct
{
    float x, y, z;
} normal_t;

/* A range of roadTile_t.progress */
typedef struct
{
    u16 first, last;
} progressRange_t;

/* A camera setting */
typedef struct
{
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;                      /* distance, probably */
} viewPreset_t;

s32 sub_402eb0(void);
void sub_4030e0(void);
s32 sub_4033c0(void);
void sub_403580(void);
void sub_403650(void);
void sub_403670(s32 *x);
void sub_4036b0(s32 *y);
s32 sub_4036f0(void);
sheet_t *sub_403790(u8 *data);
s32 sub_404300(s32 player);
void sub_4043a0(void);
void sub_404500(s16 car);
void sub_404540(normal_t *vector, normal_t *out);
void sub_404580(model_t *model);
void sub_4045c0(void);
void sub_404610(s32 number);

extern s16 g_46c208[4];             /* angle that leads out of each side of a wall */
extern s16 g_46c210[2];
extern s16 g_46c214[2];
extern u8 g_46c248[][80];           /* car by player and track */
extern SVECTOR g_47b5c8;
extern SVECTOR g_47b5d0;
extern char g_47b5d8[];             /* name of the sheet being loaded */
extern viewPreset_t g_4d1040[MAX_VIEWS];
extern char g_504f60[];             /* the same for the textures */
extern s32 g_516878;                /* nonzero to turn some objects into obstacles */
extern progressRange_t g_5207e0[MAX_CHECKPOINTS];
extern normal_t *g_5938e8[256];     /* a normal for every vertex of g_5934e8 */

#endif

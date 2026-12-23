/* shot.h -- effects in use, and the shots fired by weapons */

#ifndef SHOT_H
#define SHOT_H

#include "effect.h"

#define MAX_EFFECTS 250

extern SVECTOR g_4720a8; /* rotation of a shot */
extern color_t g_4720b0;
extern color_t g_4720b4;
extern SVECTOR g_4720b8; /* of a mine */
extern color_t g_4720c0;
extern SVECTOR g_4720c8; /* of a type 2 effect */
extern color_t g_4720d0;
extern color_t g_4720d4;
extern effect_t g_50db78[MAX_EFFECTS];
extern effect_t *g_515c60; /* free */
extern effect_t *g_515c64; /* in use */

void sub_44b060(void);
void sub_44b080(effect_t *shot);
void sub_44b290(void);
effect_t *sub_44b2d0(s16 id);
void sub_44b2f0(void);
s32 sub_44b470(effect_t *shot, groundHit_t *ground, s32 bounce, s32 stop);
void sub_44b5a0(effect_t *shot);
void sub_44b5d0(effect_t *shot, groundHit_t *ground);
s32 sub_44b700(groundHit_t *ground, s32 dx, s32 dy);
effect_t *sub_44b880(void);
void sub_44b8d0(effect_t *shot);
effect_t *sub_44b9e0(VECTOR *pos, SVECTOR *vel, s32 owner, s32 unk_96);
void sub_44bb10(effect_t *shot);
effect_t *sub_44bce0(VECTOR *pos, s32 owner, s32 unk_96);
void sub_44bdc0(effect_t *shot);
effect_t *sub_44bf90(VECTOR *pos, SVECTOR *vel);

#endif

/* tween.h -- values that glide, to move menus on and off the screen */

#ifndef TWEEN_H
#define TWEEN_H

#include "menu.h"

#define BOUNCE_FRAMES 17

extern u8 g_4732b0;
extern s8 g_4739c7[BOUNCE_FRAMES];
extern tween_t g_5171bc[MAX_TWEENS];

s32 sub_458010(u8 id);
s16 sub_458060(u8 id);
void sub_458210(u8 *id, s32 curve, s32 frames, s32 delay, s32 start, s32 end, u8 hold);
u8 sub_4583b0(u8 id);
u8 sub_4583d0(void);
void sub_458410(void); /* free every tween */

#endif

/* lapmenu.h -- lap menu unit */

#ifndef LAPMENU_H
#define LAPMENU_H

#include "car.h"
#include "globals.h"

void sub_4578d0(camera_t *camera, s16 a2, s16 a3, s16 a4, s16 a5);
void sub_457b00(camera_t *camera);
void sub_457be0(camera_t *camera, s32 x, s32 y, s32 z);
s32 sub_458010(u8 slide);
s16 sub_458060(u8 slide);
void sub_458210(u8 *slide, s32 a, s32 frames, s32 from, s32 to, s32 b, s32 c);

#endif

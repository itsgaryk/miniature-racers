/* caranim.h -- per-car animation */

#ifndef CARANIM_H
#define CARANIM_H

#include "game.h"

typedef struct
{
    u8 unk_0[0x4c];
} carAnim_t;

extern carAnim_t g_4d12a0[];

s32 sub_420f50(carAnim_t *anim, u16 car);

#endif

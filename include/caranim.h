/* caranim.h -- per-car animation */

#ifndef CARANIM_H
#define CARANIM_H

#include "game.h"

typedef struct
{
    s32 unk_0;
    s32 unk_4;
    u8 unk_8[0x1c];
    s16 unk_24;
    u8 unk_26[0x12];
    s32 unk_38;
    u8 unk_3c[0xa];
    s16 unk_46;
    u8 unk_48[4];
} carAnim_t; /* 0x4c */

extern carAnim_t g_4d12a0[];

s32 sub_420f50(carAnim_t *anim, u16 car);

#endif

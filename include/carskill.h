/* carskill.h -- how a character's skill with a car changes */

#ifndef CARSKILL_H
#define CARSKILL_H

#include "game.h"

typedef struct phraseBlend_t
{
    u8 from[8];
    u8 to[8];
} phraseBlend_t; /* 0x10 */

extern phraseBlend_t g_46e1d8[];

void sub_41ddc0(character_t *speaker, s32 phrase);
s32 sub_41e130(character_t *speaker, s32 kind);

#endif

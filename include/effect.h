/* effect.h -- effects unit */

#ifndef EFFECT_H
#define EFFECT_H

#include "car.h"

void sub_44c250(VECTOR *pos);
void sub_44c430(VECTOR *pos);
void sub_44c560(VECTOR *pos, s32 a);
void sub_44c9f0(VECTOR *pos, s32 *data);
void sub_44d680(VECTOR *pos, s32 a);
effectPart_t *sub_44dd10(VECTOR *pos, s32 size, s32 height);

#endif

/* results.h -- prototypes of the results unit (0x0041a830) */

#ifndef RESULTS_H
#define RESULTS_H

#include "menumodel.h"
#include "types.h"
#include "geometry.h"

void sub_41bae0(SVECTOR *normal, s32 red, s32 green, s32 blue, s32 *colour);
void sub_41bce0(s32 model, void *light, void *matrix, s32 unk);
s16 sub_41c380(s32 id, SVECTOR *a, SVECTOR *b, s32 c, s32 d, s32 e);
void sub_41c470(void);

#endif

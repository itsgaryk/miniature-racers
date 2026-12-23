/* gametype.h -- game type screen unit */

#ifndef GAMETYPE_H
#define GAMETYPE_H

#include "panel.h"
#include "types.h"

typedef struct gameWidget_t gameWidget_t;           /* layout belongs to this unit */

void sub_433a10(s32 *x, s32 *y);
void sub_433a70(s32 col, s32 row);
void sub_433a90(s32 minX, s32 minY, s32 maxX, s32 maxY);

#endif

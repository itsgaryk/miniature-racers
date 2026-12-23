/* gametype.h -- game type screen unit */

#ifndef GAMETYPE_H
#define GAMETYPE_H

#include "types.h"

typedef struct gameWidget_t gameWidget_t;           /* layout belongs to this unit */

void sub_4323c0(gameWidget_t *w, s16 x, s16 y);
void sub_4323f0(gameWidget_t *w, gameWidget_t *style, s32 x, s32 y, s32 width, s32 height);
void sub_432560(const char *text, gameWidget_t *w, s32 flags);
void sub_4328f0(gameWidget_t *w, s32 selected, s32 flags);

#endif

/* sound.h -- sound unit */

#ifndef SOUND_H
#define SOUND_H

#include "car.h"
#include "object.h"

void sub_41c470(void);
void sub_41c690(MATRIX *view);
void sub_41c800(void);
void sub_41c9b0(object_t *object);
object_t *sub_41cb00(s32 a, u8 *data, SVECTOR *pos, sheet_t *sheet);
void sub_41ccc0(void);
void sub_41ce70(MATRIX *view);
void sub_41d010(void);
void sub_41d040(void);
void sub_41d070(s16 sound, s32 player, s16 a, s16 volume, VECTOR *pos);
s16 sub_41d140(s16 a, s16 id, s32 b, s32 c, s32 d, VECTOR *pos);
void sub_41d250(s16 handle, s32 a, VECTOR *pos, s32 volume);
void sub_41d350(s16 handle, s32 player);
void sub_41d3b0(s32 sound, s32 flags);
void sub_41d3f0(void);

#endif

/* sound.h -- sound unit */

#ifndef SOUND_H
#define SOUND_H

#include "types.h"
#include "geometry.h"
#include "car.h"
#include "object.h"

void sub_41c9b0(object_t *object);
object_t *sub_41cb00(s32 model, SVECTOR *rotation, SVECTOR *position, sheet_t *sheet);
void sub_41d070(s16 sound, s32 player, s16 a, s16 volume, VECTOR *pos);
s16 sub_41d140(s16 channel, s16 sound, s32 car, s16 pitch, s16 volume, VECTOR *position);
void sub_41d250(s16 voice, s32 car, VECTOR *position, s16 volume);
void sub_41d3b0(s32 sound, s32 flags);

void sub_41c850(s32 handle, SVECTOR *position, SVECTOR *rotation);
void sub_41c8b0(s32 handle, SVECTOR *velocity);
void sub_41ca10(void);
void sub_41d230(s16 voice, s32 car, s16 pitch);
void sub_41d350(s16 voice, s32 car);
void sub_41d3a0(s16 unk_1, s16 unk_2);

#endif

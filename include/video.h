/* video.h -- video unit */

#ifndef VIDEO_H
#define VIDEO_H

#include "game.h"
#include "types.h"

s32 sub_45c840(s32 value);
void sub_45ca40(character_t *character, s32 a, s32 b, s32 place);
void sub_45bba0(void);
s32 sub_45cc20(s32 a, s32 b);

void sub_45c5f0(void);
void sub_45c630(void);
s32 sub_45ccc0(void);
s32 sub_45ccd0(void);
void sub_45cce0(void);
void sub_45cd10(void);
void sub_45ce60(s32 character);
void sub_45d060(struct IDirectSound *sound);

#endif

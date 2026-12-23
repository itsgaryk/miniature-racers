/* video.h -- video unit */

#ifndef VIDEO_H
#define VIDEO_H

#include "types.h"
#include "game.h"

s32 sub_45cc20(s32 a, s32 b);

s32 sub_45ccc0(void);
s32 sub_45ccd0(void);
void sub_45cce0(void);
void sub_45ce60(s32 character);

s32 sub_45c840(s32 course);
s32 sub_45c870(s32 course, s32 race);
s32 sub_45c8b0(void);
char *sub_45c990(s32 index);
s32 sub_45c9c0(character_t *player, s32 course, s32 race);
s32 sub_45ccb0(s32 course);

u8 sub_45cbe0(character_t *player);
void sub_45cc50(void);

#endif

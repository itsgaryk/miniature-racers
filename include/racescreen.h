/* racescreen.h -- screens between the races of a challenge */

#ifndef RACESCREEN_H
#define RACESCREEN_H

#include "text.h"

extern char *g_473a28[]; /* "1ST" */
extern textBox_t g_challenge_519d8c;
extern textBox_t g_challenge_519db0;
extern u8 g_racescreen_51a234; /* tween id */
extern u16 g_51b608;           /* frames on the lives screen */

void sub_41a220(s32 screen, s16 x, s16 y);
void sub_41a480(s32 screen, s16 x, s16 y);
void sub_41a570(void);
void sub_41a5e0(void);
void sub_41a600(s32 screen, s16 x, s16 y);
void sub_41a760(s32 screen, s16 x, s16 y);

#endif

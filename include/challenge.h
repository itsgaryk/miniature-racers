/* challenge.h -- the challenge screens before a race */

#ifndef CHALLENGE_H
#define CHALLENGE_H

#include "draw2d.h"
#include "geometry.h"
#include "menu.h"
#include "menumodel.h"
#include "sound.h"
#include "text.h"

/* The outline of the sunburst that sub_417ce0 draws */
typedef struct
{
    SVECTOR     points[64];             /* 0x000 */
    SVECTOR     screen[64];             /* 0x200 projected */
} sunburst_t;                               /* 0x400 */

extern s32 g_46da48;
extern u8 g_46db48[][8]; /* colour ramps */

void sub_417350(s32 screen, s32 hideLeft, s32 hideRight);
void sub_417560(void);
u8 sub_417590(void);
s32 sub_417830(void);
s32 sub_417960(void);
void sub_4179b0(void);
void sub_417c30(void);
void sub_417ce0(s16 angle, s32 distance);
u8 sub_417fa0(u8 *ramp);

#endif

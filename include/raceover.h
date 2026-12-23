/* raceover.h -- the screen after a challenge has been lost or won */

#ifndef RACEOVER_H
#define RACEOVER_H

#include "draw2d.h"
#include "menu.h"

extern u8 g_473f90[]; /* lives and medals table: group * 10 + race + 1 */
extern panel_t g_raceover_51a234[7];
extern image_t *g_raceover_51a3f4;
extern u8 g_raceover_51a3f8;  /* state of the screen */
extern u8 g_raceover_51a3f9;  /* blink counter */
extern u8 g_raceover_51a3fa;  /* number of groups */
extern u8 g_raceover_51a3fc;  /* the race has been counted */
extern u8 g_raceover_51a3fd;  /* tween id */
extern u16 g_raceover_51a3fe; /* delay */
extern s32 g_51b618;

void sub_419c00(s32 screen, s16 x, s16 y);

#endif

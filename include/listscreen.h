/* listscreen.h -- a screen with a table of results */

#ifndef LISTSCREEN_H
#define LISTSCREEN_H

#include "draw2d.h"
#include "menu.h"
#include "text.h"

#define LIST_ROWS 8

extern u16 g_listscreen_519b9c;
extern panel_t g_listscreen_51a234;
extern s32 g_listscreen_51a274;
extern s32 g_listscreen_51a278;
extern s32 g_listscreen_51a27c;
extern image_t *g_listscreen_51a280;
extern u8 g_listscreen_51a284; /* tweens */
extern u8 g_listscreen_51a285;
extern u8 g_listscreen_51a287;
extern u8 g_listscreen_51a288;
extern textBox_t g_listscreen_51a28c;
extern textBox_t g_listscreen_51a2b0;
extern textBox_t g_listscreen_51a2d4;
extern textBox_t g_listscreen_51a2f8[5 * LIST_ROWS]; /* five columns */
extern u8 g_listscreen_51a898[];

void sub_41e280(void);

#endif

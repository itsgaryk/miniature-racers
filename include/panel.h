/* panel.h -- framed panels */

#ifndef PANEL_H
#define PANEL_H

#include "menu.h"
#include "draw2d.h"

void sub_432340(panel_t *panel, u8 r, u8 g, u8 b, u8 brightness, s32 unk_18, s32 scale);
void sub_4323c0(panel_t *panel, s16 offsetX, s16 offsetY);
void sub_4323e0(image_t *frame);
void sub_4323f0(panel_t *panel, font_t *font, s16 x, s16 y, s16 width, s16 height);
void sub_432560(char *text, panel_t *panel, u16 depth);
void sub_4328f0(panel_t *panel, s32 selected, s32 scale);

#endif

/* raster.h -- drawing unit */

#ifndef RASTER_H
#define RASTER_H

#include "menu.h"

void sub_40c110(image_t *spr, s16 x, s16 y, s32 z);
void sub_40c4e0(image_t *spr, s16 x, s16 y, s32 z);
s16 sub_40cb40(font_t *font, char *text);               /* width of the text */
void sub_40cbe0(textBox_t *box, u8 r, u8 g, u8 b, s32 unk_18, s16 scale);
void sub_40cca0(textBox_t *box, s16 offsetX, s16 offsetY);
void sub_40cd30(textBox_t *box, font_t *font, s32 alignX, s32 alignY, s16 x, s16 y, s16 width,
                s16 height);
void sub_40cda0(char *text, textBox_t *box, u16 depth);

#endif

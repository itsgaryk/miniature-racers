/* text.h -- text boxes: strings measured, aligned and drawn with a font of images */

#ifndef TEXT_H
#define TEXT_H

#include "draw2d.h"

#define ALIGN_START     0
#define ALIGN_CENTRE    1
#define ALIGN_END       2

#define FONT_GLYPHS     50
#define TEXT_SCALE_ONE  0x1000

typedef struct
{
    u16         height;             /* 0x00 of a line */
    u8          *widths;            /* 0x04 half the width of each character, from ' ' */
    s32         unk_8;              /* 0x08 */
    void        *unk_c;             /* 0x0c */
    image_t     *glyphs;            /* 0x10 from ' ' */
} font_t;                           /* 0x14 */

/* Positions and sizes are in units of two pixels. */
typedef struct
{
    s16         x;                  /* 0x00 */
    s16         y;                  /* 0x02 */
    s16         width;              /* 0x04 */
    s16         height;             /* 0x06 */
    s8          alignX;             /* 0x08 ALIGN_ */
    s8          alignY;             /* 0x09 */
    u8          r;                  /* 0x0a */
    u8          g;                  /* 0x0b */
    u8          b;                  /* 0x0c */
    u8          unk_d;              /* 0x0d */
    s16         drawX;              /* 0x0e the point that the text is aligned to */
    s16         drawY;              /* 0x10 */
    s16         offsetX;            /* 0x12 */
    s16         offsetY;            /* 0x14 */
    s16         unk_16;             /* 0x16 */
    s32         unk_18;             /* 0x18 */
    s16         scale;              /* 0x1c 4096 = 1.0 */
    s16         unk_1e;             /* 0x1e */
    font_t      *font;              /* 0x20 */
} textBox_t;                        /* 0x24 */

extern font_t *g_51b7a4;

s16 sub_40cb40(font_t *font, char *text);
s16 sub_40cb80(image_t *glyphs, font_t *font, u8 *widths, void *unk_c);
void sub_40cbe0(textBox_t *box, u8 r, u8 g, u8 b, s32 unk_18, s16 scale);
void sub_40cc10(textBox_t *box, s16 x, s16 y);
void sub_40cca0(textBox_t *box, s16 x, s16 y);
void sub_40cd30(textBox_t *box, font_t *font, s32 alignX, s32 alignY, s16 x, s16 y, s16 w, s16 h);
void sub_40cda0(char *text, textBox_t *box, u16 depth);
s16 sub_40cee0(font_t *font, char *text);
s16 sub_40cf10(s16 x, s16 y, char c, textBox_t *box, u16 depth);

#endif

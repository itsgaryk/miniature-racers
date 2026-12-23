/* text.c -- text boxes: strings measured, aligned and drawn with a font of images */

#include "text.h"

// GLOBAL: 0x0051b7a4
font_t *g_51b7a4;

/* Width in pixels of the first line of a string. */
// FUNCTION: 0x0040cb40
s16 sub_40cb40(font_t *font, char *text)
{
    s16 width;

    width = 0;
    while (*text != '\n' && *text != 0)
    {
        if (*text >= ' ' && *text <= 0x7f)
        {
            width += font->widths[*text - ' '] * 2;
        }
        text++;
    }
    return width;
}

/* Fill in a font; its line height is that of the first glyph that has one. */
// FUNCTION: 0x0040cb80
s16 sub_40cb80(image_t *glyphs, font_t *font, u8 *widths, s32 unk_c)
{
    s32 i = 0;

    g_51b7a4 = font;
    g_51b7a4->widths = widths;
    g_51b7a4->unk_c = unk_c;
    g_51b7a4->glyphs = glyphs;
    for (; i < FONT_GLYPHS; i++)
    {
        if (g_51b7a4->glyphs[i].size.h != 0)
        {
            break;
        }
    }
    g_51b7a4->height = g_51b7a4->glyphs[i].size.h;
    return 0;
}

/* Set the colour and scale of a text box. */
// FUNCTION: 0x0040cbe0
void sub_40cbe0(textBox_t *box, u8 r, u8 g, u8 b, s32 unk_18, s16 scale)
{
    if (box)
    {
        box->r = r;
        box->g = g;
        box->b = b;
        box->unk_18 = unk_18;
        box->scale = scale;
    }
}

/* Move a text box. */
// FUNCTION: 0x0040cc10
void sub_40cc10(textBox_t *box, s16 x, s16 y)
{
    box->x = x;
    box->y = y;
    switch (box->alignX)
    {
    case ALIGN_START:
        box->drawX = x;
        break;
    case ALIGN_CENTRE:
        box->drawX = x + box->width / 2;
        break;
    case ALIGN_END:
        box->drawX = x + box->width;
        break;
    }
    switch (box->alignY)
    {
    case ALIGN_START:
        box->drawY = y;
        break;
    case ALIGN_CENTRE:
        box->drawY = y + box->height / 2;
        break;
    case ALIGN_END:
        box->drawY = y + box->height;
        break;
    }
}

/* Set the offset of a text box from its position. */
// FUNCTION: 0x0040cca0
void sub_40cca0(textBox_t *box, s16 x, s16 y)
{
    box->offsetX = x;
    box->offsetY = y;
    x += box->x;
    y += box->y;
    switch (box->alignX)
    {
    case ALIGN_START:
        box->drawX = x;
        break;
    case ALIGN_CENTRE:
        box->drawX = x + box->width / 2;
        break;
    case ALIGN_END:
        box->drawX = x + box->width;
        break;
    }
    switch (box->alignY)
    {
    case ALIGN_START:
        box->drawY = y;
        break;
    case ALIGN_CENTRE:
        box->drawY = y + box->height / 2;
        break;
    case ALIGN_END:
        box->drawY = y + box->height;
        break;
    }
}

/* Set up a text box. */
// FUNCTION: 0x0040cd30
void sub_40cd30(textBox_t *box, font_t *font, s32 alignX, s32 alignY, s16 x, s16 y, s16 w, s16 h)
{
    box->font = font;
    box->alignX = alignX;
    box->alignY = alignY;
    box->width = w;
    box->height = h;
    box->offsetX = 0;
    box->offsetY = 0;
    sub_40cbe0(box, 0x80, 0x80, 0x80, 0, TEXT_SCALE_ONE);
    sub_40cc10(box, x, y);
}

/* Draw a string of one or more lines in a text box. */
// FUNCTION: 0x0040cda0
void sub_40cda0(char *text, textBox_t *box, u16 depth)
{
    font_t *font;
    s16 size;
    s16 x, y;

    font = box->font;
    size = sub_40cee0(font, text);
    switch (box->alignY)
    {
    case ALIGN_START:
        y = (box->y + box->offsetY) * 2;
        break;
    case ALIGN_CENTRE:
        y = (box->y + box->offsetY) * 2 + (box->height * 2 - size) / 2;
        break;
    case ALIGN_END:
        y = (box->y + box->offsetY + box->height) * 2 - size;
        break;
    default:
        return;
    }
    while (*text)
    {
        size = sub_40cb40(font, text);
        switch (box->alignX)
        {
        case ALIGN_START:
            x = (box->offsetX + box->x) * 2;
            break;
        case ALIGN_CENTRE:
            x = (box->offsetX + box->x) * 2 + (box->width * 2 - size) / 2;
            break;
        case ALIGN_END:
            x = (box->offsetX + box->width + box->x) * 2 - size;
            break;
        default:
            return;
        }
        while (*text != '\n' && *text != 0)
        {
            x = sub_40cf10(x, y, *text, box, depth);
            text++;
        }
        y += font->height;
        if (*text)
        {
            text++;
        }
    }
}

/* Height in pixels of all the lines of a string. */
// FUNCTION: 0x0040cee0
s16 sub_40cee0(font_t *font, char *text)
{
    s16 line;
    s16 height;

    line = font->height;
    height = line;
    while (*text)
    {
        if (*text == '\n' || *text == 0) /* the second test is never true */
        {
            height += line;
        }
        text++;
    }
    return height;
}

/* Draw one character and return the x of the next one. */
// FUNCTION: 0x0040cf10
s16 sub_40cf10(s16 x, s16 y, char c, textBox_t *box, u16 depth)
{
    font_t *font;
    image_t *glyph;

    font = box->font;
    glyph = &font->glyphs[c - ' '];
    if (box && c >= ' ' && c <= 0x7f)
    {
        if (glyph->size.w != 0 && c != ' ')
        {
            glyph->flags.all |= 0x100;
            if (box->unk_18 == 0 && box->scale == TEXT_SCALE_ONE)
            {
                sub_43c1b0(glyph, depth, x, y);
            }
        }
        x += font->widths[c - ' '] * 2;
    }
    return x;
}

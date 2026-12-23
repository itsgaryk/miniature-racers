/* panel.c -- framed panels */

#include "draw2d.h"
#include "menu.h"
#include "panel.h"
#include "raster.h"

// FUNCTION: 0x00432340
void sub_432340(panel_t *panel, u8 r, u8 g, u8 b, u8 brightness, s32 unk_18, s32 scale)
{
    s32 red = r * brightness / 128;
    s32 green = g * brightness / 128;
    s32 blue = b * brightness / 128;

    panel->brightness = brightness;
    panel->fill.flags = 0x4c;
    if (brightness >= 0x80)
        panel->fill.flags = 0x12;
    sub_40cbe0(&panel->text, red, green, blue, unk_18, scale);
}

// FUNCTION: 0x004323c0
void sub_4323c0(panel_t *panel, s16 offsetX, s16 offsetY)
{
    panel->offsetX = offsetX;
    panel->offsetY = offsetY;
    sub_40cca0(&panel->text, offsetX, offsetY);
}

// FUNCTION: 0x004323e0
void sub_4323e0(image_t *frame)
{
    g_58fd20 = frame;
}

// FUNCTION: 0x004323f0
void sub_4323f0(panel_t *panel, void *font, s16 x, s16 y, s16 width, s16 height)
{
    panel->x = x;
    panel->y = y;
    panel->fill.unk_b = 0;
    panel->fill.flags = 0x12;
    panel->pulse = panel->offsetY = panel->offsetX = 0;
    panel->fill.w = width - g_58fd20[0].size.w - g_58fd20[16].size.w;
    panel->fill.h = height - g_58fd20[0].size.h - g_58fd20[56].size.h;
    panel->brightness = 0x80;

    width = width - (g_58fd20[16].size.w + g_58fd20[0].size.w);
    width = (g_58fd20[8].size.w + width - 1) / g_58fd20[8].size.w * g_58fd20[8].size.w;
    width = width + g_58fd20[16].size.w + g_58fd20[0].size.w;

    height = height - (g_58fd20[56].size.h + g_58fd20[0].size.h);
    height = (g_58fd20[24].size.h + height - 1) / g_58fd20[24].size.h * g_58fd20[24].size.h;
    height = height + g_58fd20[56].size.h + g_58fd20[0].size.h;

    sub_40cd30(&panel->text, font, 1, 1, x - width / 2, y - height / 2 - 1, width, height);
}

// STUB: 0x00432560
void sub_432560(char *text, panel_t *panel, u16 depth)
{
    s32 width, height, x, y, left, top, right, bottom, i, dim;

    y = panel->offsetY + panel->text.y + 1;
    x = panel->offsetX + panel->text.x;
    top = y + g_58fd20[0].size.h;
    left = x + g_58fd20[0].size.w;
    height = panel->text.height;
    width = panel->text.width;
    bottom = y + height - g_58fd20[56].size.h;
    right = x + width - g_58fd20[56].size.w;
    dim = 0;
    if (panel->brightness < 0x80)
        dim = 0x60;

    switch (*text)
    {
    case '<':
        sub_43c1b0(&g_58fd20[panel->pulse + dim + 64], depth, x + 1, y);
        return;
    case '>':
        sub_43c1b0(&g_58fd20[panel->pulse + dim + 72], depth, x + 2, y);
        return;
    case '^':
        sub_43c1b0(&g_58fd20[panel->pulse + dim + 80], depth, x, y + 1);
        return;
    case 'v':
        sub_43c1b0(&g_58fd20[panel->pulse + dim + 88], depth, x, y + 2);
        return;
    default:
        sub_40cda0(text, &panel->text, depth);
        break;
    }
    for (i = left; i < right; i += g_58fd20[8].size.w)
    {
        sub_43c1b0(&g_58fd20[panel->pulse + dim + 8], depth, i, y);
        sub_43c1b0(&g_58fd20[panel->pulse + dim + 48], depth, i, bottom);
    }
    for (i = top; i < bottom; i += g_58fd20[24].size.h)
    {
        sub_43c1b0(&g_58fd20[panel->pulse + dim + 24], depth, x, i);
        sub_43c1b0(&g_58fd20[panel->pulse + dim + 32], depth, right, i);
    }
    sub_43c1b0(&g_58fd20[panel->pulse + dim], depth, x, y);
    sub_43c1b0(&g_58fd20[panel->pulse + dim + 16], depth, right, y);
    sub_43c1b0(&g_58fd20[panel->pulse + dim + 40], depth, x, bottom);
    sub_43c1b0(&g_58fd20[panel->pulse + dim + 56], depth, right, bottom);
    sub_43c3b0(&panel->fill, depth, left, top);
}

// FUNCTION: 0x004328f0
void sub_4328f0(panel_t *panel, s32 selected, s32 scale)
{
    if (selected)
    {
        if (panel->pulse == 7)
            panel->pulse = 0;
        else
            panel->pulse++;
        sub_432340(panel, 0x90, 0x90, 0x90, panel->brightness, 0, 0x1000);
    }
    else
        sub_432340(panel, 0x70, 0x70, 0x70, panel->brightness, 0, 0x1000);
}

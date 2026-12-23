#include "panels.h"

void sub_432340(Panel *panel, u8 r, u8 g, u8 b, u8 brightness, int field_18, int scale)
{
    int red = r * brightness / 128;
    int green = g * brightness / 128;
    int blue = b * brightness / 128;

    panel->field_A = brightness;
    panel->field_18 = 0x4c;
    if (brightness >= 0x80)
        panel->field_18 = 0x12;
    sub_40CBE0(&panel->text, red, green, blue, field_18, scale);
}

void sub_4323C0(Panel *panel, s16 offsetX, s16 offsetY)
{
    panel->offsetX = offsetX;
    panel->offsetY = offsetY;
    sub_40CCA0(&panel->text, offsetX, offsetY);
}

void sub_4323E0(Sprite *frame)
{
    g_58FD20 = frame;
}

/* NONMATCHING: same size; the original keeps three stack locals (ours two) and reloads
   them in a different order while rounding width and height up to whole tiles. */
void sub_4323F0(Panel *panel, void *font, s16 x, s16 y, s16 width, s16 height)
{
    u16 step;
    s16 first, last;

    panel->x = x;
    panel->field_17 = 0;
    panel->field_18 = 0x12;
    panel->y = y;
    panel->offsetX = 0;
    panel->offsetY = 0;
    panel->pulse = 0;
    panel->field_C = width - g_58FD20[0].width - g_58FD20[16].width;
    panel->field_10 = height - g_58FD20[0].height - g_58FD20[56].height;
    panel->field_A = 0x80;

    first = g_58FD20[0].width;
    last = g_58FD20[16].width;
    step = g_58FD20[8].width;
    width -= first + last;
    width = (width + step - 1) / step * step;
    width += first + last;

    first = g_58FD20[0].height;
    last = g_58FD20[56].height;
    step = g_58FD20[24].height;
    height -= first + last;
    height = (height + step - 1) / step * step;
    height += first + last;

    sub_40CD30(&panel->text, font, 1, 1, x - width / 2, y - height / 2 - 1, width, height);
}

/* NONMATCHING: the original uses a larger stack frame (0x30) and keeps the corner
   sizes and the text box dimensions in separate stack locals. */
void sub_432560(char *text, Panel *panel, u16 depth)
{
    int x, y, left, top, right, bottom, i, dim;

    y = panel->offsetY + panel->text.y + 1;
    x = panel->offsetX + panel->text.x;
    top = y + g_58FD20[0].height;
    left = x + g_58FD20[0].width;
    bottom = y + (panel->text.height - g_58FD20[56].height);
    right = x + (panel->text.width - g_58FD20[56].width);
    dim = panel->field_A < 0x80 ? 0x60 : 0;

    switch (*text) {
    case '<':
        sub_43C1B0(&g_58FD20[panel->pulse + dim + 64], depth, x + 1, y);
        return;
    case '>':
        sub_43C1B0(&g_58FD20[panel->pulse + dim + 72], depth, x + 2, y);
        return;
    case '^':
        sub_43C1B0(&g_58FD20[panel->pulse + dim + 80], depth, x, y + 1);
        return;
    case 'v':
        sub_43C1B0(&g_58FD20[panel->pulse + dim + 88], depth, x, y + 2);
        return;
    default:
        sub_40CDA0(text, &panel->text, depth);
        break;
    }
    for (i = left; i < right; i += g_58FD20[8].width) {
        sub_43C1B0(&g_58FD20[panel->pulse + dim + 8], depth, i, y);
        sub_43C1B0(&g_58FD20[panel->pulse + dim + 48], depth, i, bottom);
    }
    for (i = top; i < bottom; i += g_58FD20[24].height) {
        sub_43C1B0(&g_58FD20[panel->pulse + dim + 24], depth, x, i);
        sub_43C1B0(&g_58FD20[panel->pulse + dim + 32], depth, right, i);
    }
    sub_43C1B0(&g_58FD20[panel->pulse + dim], depth, x, y);
    sub_43C1B0(&g_58FD20[panel->pulse + dim + 16], depth, right, y);
    sub_43C1B0(&g_58FD20[panel->pulse + dim + 40], depth, x, bottom);
    sub_43C1B0(&g_58FD20[panel->pulse + dim + 56], depth, right, bottom);
    sub_43C3B0((Fill *)&panel->field_C, depth, left, top);
}

void sub_4328F0(Panel *panel, int selected, int scale)
{
    if (selected) {
        if (panel->pulse == 7)
            panel->pulse = 0;
        else
            panel->pulse++;
        sub_432340(panel, 0x90, 0x90, 0x90, panel->field_A, 0, 0x1000);
    } else
        sub_432340(panel, 0x70, 0x70, 0x70, panel->field_A, 0, 0x1000);
}

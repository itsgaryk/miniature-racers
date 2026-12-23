/* titlebar.c -- the title bar with its animated text */

#include <stdlib.h>
#include <string.h>

#include "draw2d.h"
#include "menu.h"
#include "titlebar.h"
#include "tween.h"

// FUNCTION: 0x00455180
void sub_455180(s16 offset)
{
}

// FUNCTION: 0x00455190
void sub_455190(char *title, s32 icon, s32 buttons)
{
    g_51b7a8.length = strlen(title);
    g_51b7a8.icon = icon;
    g_51b7a8.buttons = buttons;
    strcpy(g_51b7a8.title, title);
}

// FUNCTION: 0x004551e0
s32 sub_4551e0(void)
{
    s32 i;

    sub_455310(g_51b7a8.title);
    sub_455690(g_51b7a8.icon);
    sub_4555b0(g_51b7a8.buttons);
    sub_458060(g_51b7a8.textTween);
    switch (g_51b7a8.state)
    {
    case 4:
        return !sub_458010(g_51b7a8.textTween);
    case 5:
        if (g_51b7a8.step + g_51b7a8.length == 0)
        {
            g_51b7a8.state = 4;
        }
        else if (g_51b7a8.flags & 1)
        {
            for (i = 0; i < g_51b7a8.length; i++)
            {
                s32 n = g_51b7a8.step + i;
                if (n >= 0)
                    g_51b7a8.rise[g_51b7a8.length - i - 1] = (n + 1) * n * 2;
            }
        }
        break;
    case 6:
        if (g_51b7a8.step + g_51b7a8.length == -12)
        {
            g_51b7a8.state = 4;
        }
        else if (g_51b7a8.flags & 1)
        {
            for (i = 0; i < g_51b7a8.length; i++)
            {
                s32 n = g_51b7a8.step + i;
                if (n <= 0)
                    g_51b7a8.rise[i] = (n - 1) * n * 2;
            }
        }
        break;
    }
    g_51b7a8.step--;
    return 0;
}

// FUNCTION: 0x00455310
void sub_455310(char *text)
{
    u16 width = sub_455360(text);
    char *line = text;
    s32 length = 0;

    for (; *text; text++)
    {
        if (*text == '\n')
        {
            sub_455440(line, length, width);
            line = text + 1;
            length = -1;
            g_51b7a8.character++;
        }
        length++;
    }
    sub_455440(line, length, width);
}

// FUNCTION: 0x00455360
u16 sub_455360(char *text)
{
    u16 widths[4];
    u16 widest;
    u8 lines = 0;
    char *line = text;
    s32 length = 0;
    s16 d;
    s32 shift;

    widths[0] = 0;
    widths[1] = 0;
    widths[2] = 0;
    widest = 0;
    widths[3] = 0;
    for (;;)
    {
        if (*text == '\n' || *text == '\0')
        {
            widths[lines] = sub_455410(line, length);
            line = text + 1;
            length = -1;
            if (widest < widths[lines])
                widest = widths[lines];
            lines++;
            if (!*text)
                break;
        }
        length++;
        text++;
    }
    d = widths[1] - widths[0] - 80;
    if (d > 0)
        shift = (s16)(d / 2);
    else
        shift = 0;
    g_51b7a8.firstLine = 1;
    g_51b7a8.character = 0;
    g_51b7a8.lineY = shift - 94;
    return widest;
}

// FUNCTION: 0x00455410
s16 sub_455410(char *text, s32 length)
{
    s16 width = 0;

    for (; length > 0; length--, text++)
        width += g_517664.widths[*text - ' '] - 7;
    return width;
}

// FUNCTION: 0x00455440
void sub_455440(char *text, s32 length, u16 width)
{
    s16 advance = 0;
    u16 lineWidth = sub_455410(text, length);
    s16 x;
    s16 y;

    if (g_51b7a8.firstLine)
        g_51b7a8.lineY += ((width - lineWidth) / 2 + lineWidth) / 2;
    else
        g_51b7a8.lineY += 20;
    g_51b7a8.firstLine = 0;
    x = (width - lineWidth) / 2 * 2 - 312;
    y = (g_51b7a8.lineY + (lineWidth - width) / 4) * 2;
    while (*text >= ' ')
    {
        image_t *glyph = &g_517664.glyphs[*text - ' '];
        if (glyph->size.w)
        {
            s16 rise = g_474088[*text - ' '] - glyph->size.h;
            s16 offset = g_51b7a8.rise[g_51b7a8.character];
            s16 left = x - offset + advance;
            s16 top = y + (rise - advance / 2 + offset / 2);
            glyph->flags.all |= 0x100;
            sub_43c1b0(glyph, g_51b7a8.depth, left, top);
        }
        advance += g_517664.widths[*text - ' '] * 2 - 14;
        g_51b7a8.character++;
        text++;
    }
}

// FUNCTION: 0x004555b0
void sub_4555b0(u32 buttons)
{
    u32 i;
    s16 x = g_51768c[2].size.w * 2 - 160;
    s32 count = 0;

    for (i = 0; i < 32; i++)
    {
        if (buttons & (1 << i))
        {
            x = x - g_51768c[1].size.w + 6;
            sub_43c1b0(&g_51768c[3 + i], g_51b7a8.depth - count - 1, g_51b7a8.x + x + 4,
                       -66 - g_51768c[0].size.h);
            sub_43c1b0(&g_51768c[1], g_51b7a8.depth - count - 1, g_51b7a8.x + x,
                       -70 - g_51768c[0].size.h);
            count++;
        }
    }
}

// FUNCTION: 0x00455690
void sub_455690(s32 icon)
{
    if (icon == -1)
        return;
    if (g_51b7a8.state != 4 && (g_51b7a8.flags & 2))
        g_51b7a8.x = sub_458060(g_51b7a8.barTween);
    sub_43c1b0(&g_51768c[icon], g_51b7a8.depth, g_51b7a8.x + g_51768c[2].size.w * 2 - 156,
               -66 - g_51768c[0].size.h);
    sub_43c1b0(&g_51768c[2], g_51b7a8.depth, g_51b7a8.x - 160, -70 - g_51768c[2].size.h);
    sub_43c1b0(&g_51768c[2], g_51b7a8.depth, g_51768c[2].size.w + g_51b7a8.x - 160,
               -70 - g_51768c[2].size.h);
    sub_43c1b0(&g_51768c[0], g_51b7a8.depth, g_51b7a8.x + g_51768c[2].size.w * 2 - 160,
               -70 - g_51768c[0].size.h);
}

// FUNCTION: 0x004557b0
void sub_4557b0(s16 a, s16 depth)
{
    g_51b7a8.unk_c0 = a;
    g_51b7a8.depth = depth;
}

// FUNCTION: 0x004557c0
void sub_4557c0(s32 state, u8 flags)
{
    s32 i;

    g_51b7a8.flags = flags;
    g_51b7a8.state = state;
    switch (state)
    {
    case 2:
        for (i = 0; i < 40; i++)
            g_51b7a8.rise[i] = 200;
        sub_458210(&g_51b7a8.barTween, 0, 1, 0, -320, -320, 1);
        g_51b7a8.state = 4;
        g_51b7a8.step = 0;
        break;
    case 3:
        for (i = 0; i < 40; i++)
            g_51b7a8.rise[i] = 0;
    case 0:
    case 1:
        sub_458210(&g_51b7a8.barTween, 0, 1, 0, -320, -320, 1);
        g_51b7a8.state = 4;
        g_51b7a8.step = 0;
        break;
    case 5:
        sub_458210(&g_51b7a8.barTween, 2, 12, 0, -320, 0, 1);
        g_51b7a8.step = 12;
        for (i = 0; i < 40; i++)
            g_51b7a8.rise[i] = 200;
        break;
    case 6:
        sub_458210(&g_51b7a8.barTween, 3, 12, 0, 0, -320, 1);
        g_51b7a8.step = 0;
        for (i = 0; i < 40; i++)
            g_51b7a8.rise[i] = 0;
        break;
    }
    sub_458210(&g_51b7a8.textTween, 0, 12, g_51b7a8.length, 0, 0, 1);
    sub_4557b0(0, 10);
}

/* The title bar at the top of the menus, with its animated text. */
#include <string.h>
#include "title_bar.h"

void sub_455180(void)
{
}

void sub_455190(char *title, int icon, int buttons)
{
    g_51B7A8.length = strlen(title);
    g_51B7A8.icon = icon;
    g_51B7A8.buttons = buttons;
    strcpy(g_51B7A8.title, title);
}

int sub_4551E0(void)
{
    int i;

    sub_455310(g_51B7A8.title);
    sub_455690(g_51B7A8.icon);
    sub_4555B0(g_51B7A8.buttons);
    sub_458060(g_51B7A8.textTween);
    switch (g_51B7A8.state) {
    case 4:
        return !sub_458010(g_51B7A8.textTween);
    case 5:
        if (g_51B7A8.step + g_51B7A8.length == 0) {
            g_51B7A8.state = 4;
        } else if (g_51B7A8.flags & 1) {
            for (i = 0; i < g_51B7A8.length; i++) {
                int n = g_51B7A8.step + i;
                if (n >= 0)
                    g_51B7A8.rise[g_51B7A8.length - i - 1] = (n + 1) * n * 2;
            }
        }
        break;
    case 6:
        if (g_51B7A8.step + g_51B7A8.length == -12) {
            g_51B7A8.state = 4;
        } else if (g_51B7A8.flags & 1) {
            for (i = 0; i < g_51B7A8.length; i++) {
                int n = g_51B7A8.step + i;
                if (n <= 0)
                    g_51B7A8.rise[i] = (n - 1) * n * 2;
            }
        }
        break;
    }
    g_51B7A8.step--;
    return 0;
}

void sub_455310(char *text)
{
    u16 width = sub_455360(text);
    char *line = text;
    int length = 0;

    for (; *text; text++) {
        if (*text == '\n') {
            sub_455440(line, length, width);
            line = text + 1;
            length = -1;
            g_51B7A8.character++;
        }
        length++;
    }
    sub_455440(line, length, width);
}

u16 sub_455360(char *text)
{
    u16 widths[4];
    u16 widest;
    u8 lines = 0;
    char *line = text;
    int length = 0;
    s16 d;
    int shift;

    widths[0] = 0;
    widths[1] = 0;
    widths[2] = 0;
    widest = 0;
    widths[3] = 0;
    for (;;) {
        if (*text == '\n' || *text == '\0') {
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
    g_51B7A8.firstLine = 1;
    g_51B7A8.character = 0;
    g_51B7A8.lineY = shift - 94;
    return widest;
}

s16 sub_455410(char *text, int length)
{
    s16 width = 0;

    for (; length > 0; length--, text++)
        width += g_517668[*text - ' '] - 7;
    return width;
}

/* NONMATCHING: 20 bytes; the text pointer and the line width swap registers. */
void sub_455440(char *text, int length, u16 width)
{
    s16 advance = 0;
    u16 lineWidth = sub_455410(text, length);
    s16 x;
    s16 y;

    if (g_51B7A8.firstLine)
        g_51B7A8.lineY += ((width - lineWidth) / 2 + lineWidth) / 2;
    else
        g_51B7A8.lineY += 20;
    g_51B7A8.firstLine = 0;
    x = (width - lineWidth) / 2 * 2 - 312;
    y = (g_51B7A8.lineY + (lineWidth - width) / 4) * 2;
    while (*text >= ' ') {
        Sprite *glyph = &g_517674[*text - ' '];
        if (glyph->width) {
            s16 rise = g_474088[*text - ' '] - glyph->height;
            s16 offset = g_51B7A8.rise[g_51B7A8.character];
            s16 left = x - offset + advance;
            s16 top = y + (rise - advance / 2 + offset / 2);
            glyph->flags |= 0x100;
            sub_43C1B0(glyph, g_51B7A8.depth, left, top);
        }
        advance += g_517668[*text - ' '] * 2 - 14;
        g_51B7A8.character++;
        text++;
    }
}

void sub_4555B0(u32 buttons)
{
    u32 i;
    s16 x = g_51768C[2].width * 2 - 160;
    int count = 0;

    for (i = 0; i < 32; i++) {
        if (buttons & (1 << i)) {
            x = x - g_51768C[1].width + 6;
            sub_43C1B0(&g_51768C[3 + i], g_51B7A8.depth - count - 1, g_51B7A8.x + x + 4, -66 - g_51768C[0].height);
            sub_43C1B0(&g_51768C[1], g_51B7A8.depth - count - 1, g_51B7A8.x + x, -70 - g_51768C[0].height);
            count++;
        }
    }
}

void sub_455690(int icon)
{
    if (icon == -1)
        return;
    if (g_51B7A8.state != 4 && (g_51B7A8.flags & 2))
        g_51B7A8.x = sub_458060(g_51B7A8.barTween);
    sub_43C1B0(&g_51768C[icon], g_51B7A8.depth, g_51B7A8.x + g_51768C[2].width * 2 - 156, -66 - g_51768C[0].height);
    sub_43C1B0(&g_51768C[2], g_51B7A8.depth, g_51B7A8.x - 160, -70 - g_51768C[2].height);
    sub_43C1B0(&g_51768C[2], g_51B7A8.depth, g_51768C[2].width + g_51B7A8.x - 160, -70 - g_51768C[2].height);
    sub_43C1B0(&g_51768C[0], g_51B7A8.depth, g_51B7A8.x + g_51768C[2].width * 2 - 160, -70 - g_51768C[0].height);
}

void sub_4557B0(s16 a, s16 depth)
{
    g_51B7A8.field_C0 = a;
    g_51B7A8.depth = depth;
}

void sub_4557C0(int state, u8 flags)
{
    int i;

    g_51B7A8.flags = flags;
    g_51B7A8.state = state;
    switch (state) {
    case 2:
        for (i = 0; i < 40; i++)
            g_51B7A8.rise[i] = 200;
        sub_458210(&g_51B7A8.barTween, 0, 1, 0, -320, -320, 1);
        g_51B7A8.state = 4;
        g_51B7A8.step = 0;
        break;
    case 3:
        for (i = 0; i < 40; i++)
            g_51B7A8.rise[i] = 0;
    case 0:
    case 1:
        sub_458210(&g_51B7A8.barTween, 0, 1, 0, -320, -320, 1);
        g_51B7A8.state = 4;
        g_51B7A8.step = 0;
        break;
    case 5:
        sub_458210(&g_51B7A8.barTween, 2, 12, 0, -320, 0, 1);
        g_51B7A8.step = 12;
        for (i = 0; i < 40; i++)
            g_51B7A8.rise[i] = 200;
        break;
    case 6:
        sub_458210(&g_51B7A8.barTween, 3, 12, 0, 0, -320, 1);
        g_51B7A8.step = 0;
        for (i = 0; i < 40; i++)
            g_51B7A8.rise[i] = 0;
        break;
    }
    sub_458210(&g_51B7A8.textTween, 0, 12, g_51B7A8.length, 0, 0, 1);
    sub_4557B0(0, 10);
}

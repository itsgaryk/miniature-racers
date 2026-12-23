/* credits.c -- scrolling credits */

#include <stdlib.h>
#include <string.h>

#include "credits.h"
#include "menu.h"
#include "raster.h"

/* Returns non-zero once the end of the text has left the screen. */
// FUNCTION: 0x00461770
s32 sub_461770(scroller_t *scroller, s16 x)
{
    char *text = scroller->text;
    s32 line = scroller->first;
    s32 y = scroller->scroll / 2;

    while (y < 0 && *text != '#')
    {
        sub_40cca0(&scroller->lines[line], x, y);
        y += sub_461840(scroller, &text, line) * 12;
        line = (line + 1) % SCROLL_LINES;
        if (y < -240)
        {
            scroller->text = text;
            scroller->scroll = y * 2;
        }
    }
    scroller->scroll -= 2;
    return y < -240 && *text == '#';
}

/* Draws the left, centre and right columns; returns the height in lines. */
// FUNCTION: 0x00461840
s32 sub_461840(scroller_t *scroller, char **text, s32 line)
{
    textBox_t *box = &scroller->lines[line];
    s32 left;
    s32 centre;
    s32 right;

    box->alignX = 0;
    sub_40cda0(*text, box, 1);
    left = sub_461910(*text);
    *text += strlen(*text) + 1;
    box->alignX = 1;
    sub_40cda0(*text, box, 1);
    centre = sub_461910(*text);
    *text += strlen(*text) + 1;
    box->alignX = 2;
    sub_40cda0(*text, box, 1);
    right = sub_461910(*text);
    *text += strlen(*text) + 1;
    return max(max(right, left), centre);
}

// FUNCTION: 0x00461910
s32 sub_461910(char *text)
{
    s32 count = 0;

    while (*text)
    {
        if (*text == '\n')
            count++;
        text++;
    }
    return count;
}

// FUNCTION: 0x00461930
void sub_461930(scroller_t *scroller, char *text)
{
    s32 first = 1;
    s32 i;

    for (i = 0; i < SCROLL_LINES; i++)
        sub_40cd30(&scroller->lines[i], &g_51763c, 0, 0, -0x82, 0x78, 0x104, 0xc);
    for (; *text != '#'; text++)
    {
        if (*text == '*')
        {
            *text = 0;
            if (first)
            {
                scroller->scroll = 0;
                scroller->text = text + 1;
                scroller->first = 0;
                first = 0;
            }
        }
    }
}

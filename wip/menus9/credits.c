/* Scrolling credits: '*' ends the preamble, '#' ends the text. */
#include <stdlib.h>
#include <string.h>
#include "menus9.h"

#define SCROLL_LINES 12

typedef struct Scroller {
    TextBox lines[SCROLL_LINES];
    u8 first;                /* line box at the top */
    s16 scroll;              /* half pixels */
    char *text;
} Scroller;

int sub_461770(Scroller *scroller, s16 x);
int sub_461840(Scroller *scroller, char **text, int line);
int sub_461910(char *text);
void sub_461930(Scroller *scroller, char *text);

/* Returns non-zero once the end of the text has left the screen. */
int sub_461770(Scroller *scroller, s16 x)
{
    char *text = scroller->text;
    int line = scroller->first;
    int y = scroller->scroll / 2;

    while (y < 0 && *text != '#') {
        sub_40CCA0(&scroller->lines[line], x, y);
        y += sub_461840(scroller, &text, line) * 12;
        line = (line + 1) % SCROLL_LINES;
        if (y < -240) {
            scroller->text = text;
            scroller->scroll = y * 2;
        }
    }
    scroller->scroll -= 2;
    return y < -240 && *text == '#';
}

/* Draws the left, centre and right columns; returns the height in lines. */
int sub_461840(Scroller *scroller, char **text, int line)
{
    TextBox *box = &scroller->lines[line];
    int left;
    int centre;
    int right;

    box->alignX = 0;
    sub_40CDA0(*text, box, 1);
    left = sub_461910(*text);
    *text += strlen(*text) + 1;
    box->alignX = 1;
    sub_40CDA0(*text, box, 1);
    centre = sub_461910(*text);
    *text += strlen(*text) + 1;
    box->alignX = 2;
    sub_40CDA0(*text, box, 1);
    right = sub_461910(*text);
    *text += strlen(*text) + 1;
    return max(max(right, left), centre);
}

int sub_461910(char *text)
{
    int count = 0;

    while (*text) {
        if (*text == '\n')
            count++;
        text++;
    }
    return count;
}

void sub_461930(Scroller *scroller, char *text)
{
    int first = 1;
    int i;

    for (i = 0; i < SCROLL_LINES; i++)
        sub_40CD30(&scroller->lines[i], g_51763C, 0, 0, -0x82, 0x78, 0x104, 0xC);
    for (; *text != '#'; text++) {
        if (*text == '*') {
            *text = 0;
            if (first) {
                scroller->scroll = 0;
                scroller->text = text + 1;
                scroller->first = 0;
                first = 0;
            }
        }
    }
}

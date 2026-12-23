/* credits.h -- scrolling credits */

#ifndef CREDITS_H
#define CREDITS_H

#include "menu.h"

#define SCROLL_LINES 12

typedef struct scroller_t
{
    textBox_t lines[SCROLL_LINES];
    u8 first;   /* line box at the top */
    s16 scroll; /* half pixels */
    char *text;
} scroller_t;

s32 sub_461770(scroller_t *scroller, s16 x);
s32 sub_461840(scroller_t *scroller, char **text, s32 line);
s32 sub_461910(char *text);
void sub_461930(scroller_t *scroller, char *text);

#endif

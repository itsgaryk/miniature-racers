/* titlebar.h -- the title bar with its animated text */

#ifndef TITLEBAR_H
#define TITLEBAR_H

#include "types.h"

typedef struct titleBar_t
{
    s16 rise[40]; /* slide offset of each character */
    s16 x;        /* bar position */
    u8 barTween;
    u8 textTween;
    u8 flags;
    u8 unk_55[3];
    s32 state;    /* movement state */
    s8 step;      /* text animation step */
    u8 character; /* character being drawn */
    s16 lineY;
    s32 firstLine; /* drawing the first line */
    char title[80];
    s32 length;
    s32 buttons; /* button bits */
    s32 icon;
    s16 unk_c0;
    u16 depth;
} titleBar_t; /* 0xC4 */

extern u8 g_474000[];                   /* character widths of three fonts */
extern s8 g_474088[]; /* character baselines, from ' ' */
extern u8 g_474100[];
extern u8 g_474188[];
extern titleBar_t g_51b7a8;

void sub_455180(s16 offset);
void sub_455190(char *title, s32 icon, s32 buttons);
s32 sub_4551e0(void);
void sub_455310(char *text);
u16 sub_455360(char *text);
s16 sub_455410(char *text, s32 length);
void sub_455440(char *text, s32 length, u16 width);
void sub_4555b0(u32 buttons);
void sub_455690(s32 icon);
void sub_4557b0(s16 a, s16 depth);
void sub_4557c0(s32 state, u8 flags);

#endif

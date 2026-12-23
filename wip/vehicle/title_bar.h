/* The title bar. */
#ifndef TITLE_BAR_H
#define TITLE_BAR_H

#include "vehicle.h"

/* Title bar --------------------------------------------------------------- */

typedef struct TitleBar {
    s16 rise[40];        /* slide offset of each character */
    s16 x;               /* bar position */
    u8 barTween;
    u8 textTween;
    u8 flags;
    u8 field_55[3];
    int state;           /* movement state */
    s8 step;             /* text animation step */
    u8 character;        /* character being drawn */
    s16 lineY;
    int firstLine;       /* drawing the first line */
    char title[80];
    int length;
    int buttons;         /* button bits */
    int icon;
    s16 field_C0;
    u16 depth;
} TitleBar; /* 0xC4 */

extern Sprite *g_517674;     /* font characters, from ' ' */
void sub_4557B0(s16 a, s16 depth);
void sub_455180(void);
void sub_455310(char *text);
extern u8 *g_517668;         /* character widths, from ' ' */
void sub_455690(int icon);
extern s8 g_474088[];        /* character baselines, from ' ' */
s16 sub_455410(char *text, int length);
void sub_455440(char *text, int length, u16 width);
extern TitleBar g_51B7A8;
u16 sub_455360(char *text);
extern Sprite *g_51768C;     /* title bar pieces, icons and buttons */
void sub_4555B0(u32 buttons);

#endif

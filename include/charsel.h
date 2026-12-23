/* charsel.h -- choosing a character */

#ifndef CHARSEL_H
#define CHARSEL_H

#include "draw2d.h"
#include "menu.h"

/* One object: the compiler treats these bytes as members, not as separate globals. */
typedef struct charSelect_t
{
    u8 playerOfPad[18];
    s16 listX;
    u16 cursor;
    s32 padsDone; /* pads that have chosen */
    u8 listTween;
    u8 scrollTween;
    u8 fadeTween;
    u8 volumeTween;
    u8 prevState;
    u8 state;
    u8 nextState;
    u8 chooser;    /* pad that is choosing */
    s8 videoEntry; /* list entry whose video is playing */
    u8 anyPad;
    u8 unk_26;
    u8 answer; /* yes/no */
} charSelect_t;

extern char *g_47a640[]; /* character names */
extern s32 g_47a660;
extern char g_4cd418[];
extern u8 g_4cd458[]; /* list entry -> character */
extern textBox_t g_charsel_5176b8;
extern textBox_t g_charsel_5176dc;
extern textBox_t g_charsel_517700;
extern textBox_t g_charsel_517724;
extern image_t *g_charsel_517748; /* character portraits */
extern panel_t g_charsel_51775c;
extern panel_t g_charsel_51779c;
extern char g_charsel_5177dc[];
extern charSelect_t g_charsel_51787c;
extern u16 g_520090[]; /* pad buttons */

s32 sub_45f6b0(s32 character);
void sub_45f700(void);
void sub_45f720(void);
void sub_45f920(void);
s32 sub_45fa40(s32 player);
s32 sub_45fa90(s32 character);
s32 sub_45fae0(s32 entry);
s32 sub_45fb50(s32 entry);
s32 sub_45fb80(s32 character);
s32 sub_45fbc0(void);
s32 sub_45fbd0(void);
s32 sub_460380(void);
void sub_460420(void);
s32 sub_4604a0(void);
s32 sub_460820(void);
void sub_460a40(s32 next);
void sub_460ae0(void);
void sub_460d80(s32 character);

#endif

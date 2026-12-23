/* postrace.h -- setting up the screens after a race */

#ifndef POSTRACE_H
#define POSTRACE_H

#include "netgame.h"
#include "text.h"
#include "table.h"
#include "menu.h"
#include "menumodel.h"
#include "option.h"
#include "panel.h"
#include "credits.h"
#include "raceflow.h"
#include "stats.h"
#include "titlebar.h"
#include "tween.h"
#include "video.h"

/* A pair of objects on a results screen */
typedef struct
{
    s32         object;             /* 0x0 index into g_4cdcf8 */
    s32         unk_4;              /* 0x4 */
} objectSlot_t;                     /* 0x8 */

/* Screens after a race, in g_51b60e. The names of the others are not known. */
#define SCREEN_8        8
#define SCREEN_LEAVE    12

typedef union
{
    image_t     *image;
    char        *text;              /* the credits */
} screenItem_t;                     /* 0x4 */

/* The screens reuse the memory from 0x0051a234, each with its own layout. */

/* sub_418950: shows the players' objects one after the other */
typedef struct
{
    textBox_t   name;               /* 0x00 of the player */
    u8          unk_24;             /* 0x24 a tween */
    SVECTOR     position[4];        /* 0x26 of each object */
    SVECTOR     rotation[4];        /* 0x46 */
    s32         objects[4];         /* 0x68 index into g_4cdcb0 */
    s32         unk_78;             /* 0x78 more objects */
    s32         unk_7c;             /* 0x7c */
    u8          tweens[14];         /* 0x80 */
    u8          unk_8e;             /* 0x8e state */
    s8          unk_8f;             /* 0x8f the player shown */
} winnerScreen_t;                   /* 0x90 */

/* sub_417fe0 and sub_418270: what the boss says, and the credits */
typedef struct
{
    textBox_t   unk_0;              /* 0x00 */
    textBox_t   unk_24;             /* 0x24 */
    u8          unk_48;             /* 0x48 a tween */
    u8          unk_49;             /* 0x49 state */
    u16         unk_4a;             /* 0x4a a countdown */
    scroller_t  credits;            /* 0x4c */
} creditScreen_t;

/* sub_41af70: a table with a row for each car */
typedef struct
{
    textBox_t   columns[3][8];      /* 0x000 */
    u8          unk_360;            /* 0x360 tweens */
    u8          unk_361;            /* 0x361 */
    u8          lastRow;            /* 0x362 */
    u8          unk_363;            /* 0x363 */
    u8          unk_364;            /* 0x364 state */
} tableScreen_t;

/* sub_419c00: panels to choose from */
typedef struct
{
    panel_t     rows[7];            /* 0x000 */
    image_t     *unk_1c0;           /* 0x1c0 */
    u8          unk_1c4;            /* 0x1c4 */
    u8          unk_1c5;            /* 0x1c5 */
    u8          unk_1c6;            /* 0x1c6 */
    u8          unk_1c7;            /* 0x1c7 */
    u8          unk_1c8;            /* 0x1c8 */
    u8          unk_1c9;            /* 0x1c9 a tween */
} rowScreen_t;

typedef union
{
    winnerScreen_t winner;
    creditScreen_t credit;
    tableScreen_t table;
    rowScreen_t rows;
    u8          unk_0;              /* sub_41a220: a tween */
} postScreen_t;

extern s32 g_46da48;
extern s16 g_46da50[8];
extern s16 g_46da60[8];
extern s16 g_46da70[8][3];
extern s16 g_46daa0[8][3];
extern panel_t g_519d0c;            /* buttons */
extern panel_t g_519d4c;
extern textBox_t g_519d8c;
extern textBox_t g_519db0;
extern textBox_t g_519dd4;
extern textBox_t g_519e1c;
extern textBox_t g_519e40;
extern textBox_t g_519f84[6];
extern s32 g_519b98;
extern image_t *g_51a1c8;
extern u8 g_51a1ce;
extern objectSlot_t g_51a1d0[2];
extern s16 g_51a1e0;
extern s8 g_51a210;
extern s32 g_51a214[];
extern postScreen_t g_51a234;
extern screenItem_t g_51b5dc;
extern u8 g_51b5e4;                 /* tweens */
extern u8 g_51b5e5;
extern u8 g_51b5e6;
extern s16 g_51b608;
extern u8 g_51b60a;
extern u8 g_51b60b;
extern u8 g_51b60c;                 /* the previous screen, probably */
extern u8 g_51b60d;                 /* state of the screen */
extern u8 g_51b60e;                 /* the screen */
extern u8 g_51b610;
extern s32 g_592e1c;

/* Functions of other units */
void sub_4085f0(void);
void sub_414c20(void);
void sub_415280(char *title, s32 buttons);
void sub_415440(void);
void sub_415630(s32 tune);
void sub_415640(void);
void sub_415670(s32 tune, s32 delay);
void sub_415a60(s32 a1);
void sub_4160b0(void);
void sub_41b780(void);

s16 sub_4166d0(s16 *out);
void sub_416780(void);
void sub_417100(s32 set);
void sub_417190(void);
image_t *sub_417220(void);
void sub_417240(void);

#endif

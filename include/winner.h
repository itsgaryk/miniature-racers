/* winner.h -- the winner and standings screens */

#ifndef WINNER_H
#define WINNER_H

#include "chalresult.h"
#include "draw2d.h"
#include "geometry.h"
#include "menu.h"
#include "text.h"

typedef struct standing_t
{
    s16 wins;
    s16 points;
    u8 unk_4[0x10];
} standing_t; /* 0x14 */

/* The boxes of the screen; like the results screen they are one object. */
typedef struct winnerScreen_t
{
    panel_t title; /* 51A234 */
    s32 page;      /* 51A274 */
    s32 nextPage;
    s32 oldPage;      /* page shown while waiting */
    image_t *sprites; /* 51A280 */
    u8 headTween;     /* 51A284 */
    u8 inTween;
    u8 outTween;
    u8 listTween;
    u8 winsTween;
    u8 modelTween; /* 51A289 */
    u8 unk_56[2];
    textBox_t nameBox;     /* 51A28C */
    textBox_t bottomBox;   /* 51A2B0 */
    textBox_t topBox;      /* 51A2D4 */
    textBox_t order[2][8]; /* 51A2F8: position and name */
    textBox_t wins[3][8];  /* 51A538: position, name, wins */
} winnerScreen_t;

typedef struct standings_t
{
    s16 count; /* entries in use */
    u8 unk_2[0x10];
    standing_t entry[8]; /* 592B50 */
} standings_t;

extern s32 g_46e3ac[][8];
extern lightSetup_t g_46e3c8[];
extern spriteDef_t g_46e3e0;
extern image_t *g_winner_519c4c;
extern winnerScreen_t g_winner_51a234;
extern light_t g_winner_51aee0[3];
extern SVECTOR g_winner_51af34; /* trophy position */
extern SVECTOR g_winner_51af3c; /* trophy angle */
extern s32 g_winner_51af44;
extern textBox_t g_winner_51af48;
extern textBox_t g_winner_51af6c;
extern s8 g_592638[8]; /* drivers in finishing order */
extern s8 g_592640[8];
extern s8 g_592648[8]; /* drivers in order of wins */
extern s8 g_592650[8];
extern standing_t g_592a50[];
extern standings_t g_592b3e;

void sub_41e490(void);
void sub_41e5c0(s16 x);
void sub_41e6c0(s16 x);
void sub_41e7b0(s16 x, s32 driver);
void sub_41e820(void);
void sub_41eaa0(s32 page);
s32 sub_41ee90(void);
void sub_41f160(void);

#endif

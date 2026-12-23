/* challenge.h -- the challenge screens before a race */

#ifndef CHALLENGE_H
#define CHALLENGE_H

#include "draw2d.h"
#include "geometry.h"
#include "menu.h"
#include "menumodel.h"
#include "sound.h"
#include "text.h"

/* The outline of the sunburst that sub_417ce0 draws */
typedef struct
{
    SVECTOR     points[64];             /* 0x000 */
    SVECTOR     screen[64];             /* 0x200 projected */
} sunburst_t;                               /* 0x400 */

extern s32 g_46da48;
extern u8 g_46db48[][8]; /* colour ramps */
extern MATRIX g_519b78;  /* camera */
extern char g_519bd2[];  /* text being built */
extern worldObject_t *g_challenge_519cc4;
extern SVECTOR g_challenge_519cd4; /* rotation of the unlocked car */
extern VECTOR g_challenge_519cdc;  /* its position */
extern s32 g_challenge_519cf0;
extern panel_t g_challenge_519d0c;
extern panel_t g_challenge_519d4c;
extern textBox_t g_challenge_519dd4;
extern textBox_t g_challenge_519df8;
extern textBox_t g_challenge_519e1c;
extern textBox_t g_challenge_519e40;
extern textBox_t g_challenge_519e64[24]; /* three columns of eight */
extern image_t *g_challenge_51a1c4;
extern u8 g_challenge_51a1ce;
extern sunburst_t g_challenge_51a234; /* shares its memory with the text boxes of other screens */
extern u8 g_challenge_51a3fb;
extern s16 g_challenge_51a634;
extern s32 g_challenge_51a638;
extern textBox_t g_challenge_51a63c;
extern u8 g_challenge_51a661;
extern u8 g_challenge_51a663;
extern u16 g_challenge_51a664;
extern u8 g_challenge_51a666; /* tween ids */
extern u8 g_challenge_51a667;
extern u8 g_51b5d8;
extern u8 g_51b5e4; /* tween ids */
extern u8 g_51b5e5;
extern u8 g_51b5e6;
extern u8 g_51b5e7;
extern u8 g_51b60a; /* "YES" is highlighted */
extern u8 g_51b60c; /* previous screen */
extern u8 g_51b60d; /* current screen */
extern u8 g_51b60e; /* next screen */

void sub_417350(s32 screen, s32 hideLeft, s32 hideRight);
void sub_417560(void);
u8 sub_417590(void);
s32 sub_417830(void);
s32 sub_417960(void);
void sub_4179b0(void);
void sub_417c30(void);
void sub_417ce0(s16 angle, s32 distance);
u8 sub_417fa0(u8 *ramp);

#endif

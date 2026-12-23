/* The screens shown when a game has a winner. */
#ifndef WINNER_H
#define WINNER_H

#include "frontend.h"
#include "models.h"

typedef struct Standing {
    s16 wins;
    s16 points;
    u8 field_4[0x10];
} Standing; /* 0x14 */

typedef struct SceneEntry {
    s16 x;
    s16 y;
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
} SceneEntry; /* 0x8 */

typedef struct SceneSprite {
    u8 field_0[0x1C];
} SceneSprite;

/* The boxes of the screen; like the results screen they are one object. */
typedef struct WinnerScreen {
    Panel title;               /* 51A234 */
    int page;                  /* 51A274 */
    int nextPage;
    int oldPage;               /* page shown while waiting */
    Sprite *sprites;           /* 51A280 */
    u8 headTween;              /* 51A284 */
    u8 inTween;
    u8 outTween;
    u8 listTween;
    u8 winsTween;
    u8 modelTween;             /* 51A289 */
    u8 field_56[2];
    TextBox nameBox;           /* 51A28C */
    TextBox bottomBox;         /* 51A2B0 */
    TextBox topBox;            /* 51A2D4 */
    TextBox order[2][8];       /* 51A2F8: position and name */
    TextBox wins[3][8];        /* 51A538: position, name, wins */
} WinnerScreen;

extern WinnerScreen g_51A234;

void sub_41E490(void);
void sub_41E5C0(s16 x);
void sub_41E6C0(s16 x);
void sub_41E7B0(s16 x, int driver);
void sub_41E820(void);
void sub_41EAA0(int page);
int sub_41EE90(void);
void sub_41F160(void);

/* digits.c */
void sub_41F170(void);
void sub_41F1C0(void);
void sub_41F1E0(void);

#endif

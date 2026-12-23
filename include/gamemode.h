/* gamemode.h -- front end, menus and race modes */

#ifndef GAMEMODE_H
#define GAMEMODE_H

#include "types.h"

/* values of g_4734ec and g_4734f0 (the names are guesses) */
#define MODE_FRONTEND       1
#define MODE_FRONTEND_EXIT  2
#define MODE_MENU           3
#define MODE_RACE           4

extern s32 g_471dd8;
extern s32 g_471de4;
extern s32 g_471de8;
extern s32 g_471dec;
extern s32 g_471df0;
extern s32 g_4734ec;                    /* current mode */
extern s32 g_4cd980;
extern s32 g_5171a0;
extern s32 g_5171b0;
extern u8 g_519b78[0x1a98];
extern s32 g_5200c4;
extern u8 g_544860[480][640];
extern s32 g_58f860;
extern s32 g_58f884;

void sub_4473c0(void);
void sub_447400(void);
void sub_447470(void);
void sub_447600(void);
s32 sub_447760(void);
void sub_447770(void);
void sub_447830(void);
void sub_447b00(void);
s32 sub_447c50(void);
void sub_447ef0(void);
void sub_4480a0(void);
void sub_4484d0(void);
void sub_4488f0(void);
void sub_448910(void);

#endif

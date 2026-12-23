/* Declarations for the character select, records, mode select and credits screens. */
#ifndef MENUS9_H
#define MENUS9_H

/* frontend.h lacks the font parameter of sub_4323F0 (six arguments, ret 0x10). */
#define sub_4323F0 sub_4323F0_without_font
#include "frontend.h"
#undef sub_4323F0

void sub_4323F0(Panel *panel, void *font, s16 x, s16 y, s16 width, s16 height);

extern u8 g_51763C[];                /* fonts */
extern u8 g_517650[];
extern int g_517690;                 /* next screen */
extern TextBox g_517694;
extern TextBox g_5176B8;
extern int g_51919C;
extern int g_5191A0;
extern int g_5191CC;
extern u8 g_520084;
extern int g_520088;
extern int g_52008C;

void sub_408F90(void);
void sub_461350(void);
int sub_431D80(u16 buttons);
void sub_44FDE0(int screen);
void sub_44FFB0(void);
void sub_44FFD0(void);

#endif

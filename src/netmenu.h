#ifndef NETMENU_H
#define NETMENU_H

#include "types_media.h"

/* Menu functions and data used by the network screen. */
extern u8 g_51763c[];
extern u8 g_517650[];
extern u8 g_517694[];
extern u8 g_5176b8[];
extern u8 g_5176dc[];
extern u8 g_51771c[];
extern u8 g_51775c[];
extern u8 g_51779c[];
extern u16 g_5177dc;
extern u16 g_5177de;        /* network menu choice */
extern u8 g_5177e0[];
extern s32 g_4cd870;
extern u32 g_591e3c;
void sub_40cd30(u8 *a, u8 *b, int c, int d, int x, int y, int w, int h);
void sub_41d3b0(int a, int b);
void sub_431c70(void);
void sub_432320(u8 *item, u8 shade);
void sub_4323f0(u8 *item, u8 *style, int x, int y, int w, int h);
void sub_43c700(int x, int y);
void sub_455190(const char *title, int a, int b);
void sub_4557c0(int a, int b);
void sub_458210(u8 *a, int b, int c, int d, int e, int f, int g);

void sub_45d090(void);

#endif

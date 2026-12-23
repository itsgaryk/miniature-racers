/* nameentry.h -- entering a name, and the cheats typed there */

#ifndef NAMEENTRY_H
#define NAMEENTRY_H

#include "menu.h"

typedef struct cheat_t
{
    u8 flag;
    char *on;
    char *off;
} cheat_t;

extern cheat_t g_470420[4];
extern s32 g_47045c;
extern char g_474248[]; /* "ABC...": the name entry grid */
extern textBox_t g_518ba0[40];
extern textBox_t g_519140;
extern textBox_t g_519164;
extern char g_519188[]; /* name being entered */
extern u8 g_519197;
extern u8 g_51919a;
extern u8 g_51919b; /* tween ids */
extern s32 g_5200cc;

s32 sub_432020(void);
void sub_432100(s32 selected);
void sub_4322d0(void);
void sub_432320(panel_t *panel, u8 brightness);

#endif

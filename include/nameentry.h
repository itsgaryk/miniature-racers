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

/* The name being typed and the keyboard cursor */
typedef struct
{
    char        name[15];           /* 0x00 */
    u8          length;             /* 0x0f */
    u8          row;                /* 0x10 */
    u8          column;             /* 0x11 */
    u8          state;              /* 0x12 */
    u8          anim;               /* 0x13 */
} nameEntry_t;

extern cheat_t g_470420[4];
extern s32 g_47045c;
extern char g_474248[]; /* "ABC...": the name entry grid */
extern textBox_t g_518ba0[40];
extern textBox_t g_519140;
extern textBox_t g_519164;
extern nameEntry_t g_519188;
extern s32 g_5200cc;

s32 sub_432020(void);
void sub_432100(s32 selected);
void sub_4322d0(void);
void sub_432320(panel_t *panel, u8 brightness);

#endif

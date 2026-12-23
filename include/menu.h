/* menu.h -- types and helpers that every menu screen uses */

#ifndef MENU_H
#define MENU_H

#include "draw2d.h"

typedef struct
{
    s32         unk_0;              /* 0x00 */
    u8          *widths;            /* 0x04 of each character, from ' ' */
    s32         unk_8;              /* 0x08 */
    s32         unk_c;              /* 0x0c */
    image_t     *glyphs;            /* 0x10 from ' ' */
} font_t;                           /* 0x14 */

typedef struct
{
    s16         x;                  /* 0x00 */
    s16         y;                  /* 0x02 */
    s16         width;              /* 0x04 */
    s16         height;             /* 0x06 */
    s8          alignX;             /* 0x08 0 left, 1 centre, 2 right */
    s8          alignY;             /* 0x09 */
    u8          color[3];           /* 0x0a */
    u8          unk_d;              /* 0x0d */
    s16         drawX;              /* 0x0e */
    s16         drawY;              /* 0x10 */
    s16         offsetX;            /* 0x12 */
    s16         offsetY;            /* 0x14 */
    s16         unk_16;             /* 0x16 */
    s32         unk_18;             /* 0x18 */
    s16         scale;              /* 0x1c 4096 = 1.0 */
    s16         unk_1e;             /* 0x1e */
    font_t      *font;              /* 0x20 */
} textBox_t;                        /* 0x24 */

/* A framed box with text in it */
typedef struct
{
    s16         x;                  /* 0x00 */
    s16         y;                  /* 0x02 */
    s16         offsetX;            /* 0x04 */
    s16         offsetY;            /* 0x06 */
    s16         pulse;              /* 0x08 frame of the glow while selected, 0 to 7 */
    u8          brightness;         /* 0x0a 128 = normal */
    u8          unk_b;              /* 0x0b */
    spriteDef_t fill;               /* 0x0c */
    textBox_t   text;               /* 0x1c */
} panel_t;                          /* 0x40 */

/* A value that glides from start to end, to move things on and off the screen */

#define MAX_TWEENS      32

enum
{
    TWEEN_LINEAR,
    TWEEN_BOUNCE,
    TWEEN_SLOW_IN,
    TWEEN_SLOW_OUT,
    TWEEN_SLOW_BOUNCE,
    TWEEN_FREE
};

typedef struct
{
    u8          curve;              /* 0x00 */
    s8          sign;               /* 0x01 */
    u16         frames;             /* 0x02 */
    s32         origin;             /* 0x04 */
    s32         end;                /* 0x08 */
    s32         start;              /* 0x0c */
    u8          hold;               /* 0x10 */
    u8          unk_11[3];          /* 0x11 */
    u8          checksum;           /* 0x14 */
    u8          unk_15[3];          /* 0x15 */
    s32         step;               /* 0x18 */
    u8          *owner;             /* 0x1c */
    u16         delay;              /* 0x20 */
    u16         frame;              /* 0x22 */
} tween_t;                          /* 0x24 */

extern font_t g_51763c;
extern font_t g_517650;
extern font_t g_517664;
extern font_t g_517678;
extern image_t *g_51768c;           /* title bar pieces, icons and buttons */
extern image_t *g_58fd20;           /* pieces of the panel frame, eight images each */

/* Shared by all menus. The screens also reuse the memory from 0x005176b8 to 0x005179ff, each with
   its own layout; those variables are named g_<unit>_<address> in the header of the unit. */
extern s32 g_517690;                /* the next screen */
extern textBox_t g_517694;
extern s32 g_51919c;
extern s32 g_5191a0;                /* the player choosing */
extern s32 g_5191cc;
extern s32 g_520088;
extern s32 g_52008c;

#endif

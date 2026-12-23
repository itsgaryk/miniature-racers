/* Declarations shared by the option and selection menus. */
#ifndef OPTIONS_H
#define OPTIONS_H

/* frontend.h declares sub_4323F0 without its font argument */
#define sub_4323F0 sub_4323F0_without_font
#include "frontend.h"
#undef sub_4323F0

void sub_4323F0(Panel *panel, void *font, s16 x, s16 y, s16 width, s16 height);

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

typedef struct Matrix {
    s16 m[3][3];
    s16 pad;
    int t[3];
} Matrix; /* 0x20 */

typedef struct Vec3i {
    int x;
    int y;
    int z;
} Vec3i;

typedef struct Video {
    u8 field_0[4];
    int field_4;
    u8 field_8[4];
    int field_C;
    u8 field_10[0x18];
    int field_28;
    u8 field_2C[0x10];
    int field_3C;
} Video;

extern Video *g_5940F8;

#endif

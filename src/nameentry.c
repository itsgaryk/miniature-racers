/* nameentry.c -- entering a name, and the cheats typed there */

#include <stdio.h>
#include <string.h>

#include "loader.h"
#include "draw2d.h"
#include "game.h"
#include "menu.h"
#include "menustate.h"
#include "nameentry.h"
#include "raster.h"
#include "sound.h"
#include "trackobj.h"
#include "tween.h"

// GLOBAL: 0x00470420
cheat_t g_470420[4] =
{
    { 1, "TANKS4ME", "NOTANKS" },
    { 2, "GIMMEALL", "#" },
    { 3, "WINTERY", "CONFETTI" },
    { 4, "CATLIVES", "3LIVES" }
};
// GLOBAL: 0x0047045c
s32 g_47045c = 0;
// GLOBAL: 0x00474248
char g_474248[40] =
{
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80,
    81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 48, 49, 50, 51, 52, 53,
    54, 55, 56, 57, 46, 33, 60, 64
};

// GLOBAL: 0x005200cc
s32 g_5200cc;

// GLOBAL: 0x00518ba0
textBox_t g_518ba0[40];
// GLOBAL: 0x00519140
textBox_t g_519140;
// GLOBAL: 0x00519164
textBox_t g_519164;
// GLOBAL: 0x00519188
nameEntry_t g_519188;

// FUNCTION: 0x00432020
s32 sub_432020(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (strcmp(g_519188.name, g_470420[i].on) == 0)
        {
            g_game->unk_65[g_470420[i].flag] = 1;
            g_5200cc = 1;
        }
        else if (strcmp(g_519188.name, g_470420[i].off) == 0)
        {
            g_game->unk_65[g_470420[i].flag] = 0;
            g_5200cc = 1;
        }
        if (g_5200cc)
        {
            g_519188.length = 0;
            g_519188.name[0] = 0;
            sub_41d3b0(11, 0);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00432100
void sub_432100(s32 selected)
{
    s32 i;
    s16 x;
    char buf[32];

    x = sub_458060(g_519188.anim);
    g_47045c = (g_47045c + 1) % 12;
    buf[1] = 0;
    for (i = 0; i < 40; i++)
    {
        buf[0] = g_474248[i];
        if (i == selected && g_47045c < 8)
            sub_40cca0(&g_518ba0[i], x, -1000);
        else
            sub_40cca0(&g_518ba0[i], x, 0);
        sub_44fd70(&g_518ba0[i], i == selected);
        sub_40cda0(buf, &g_518ba0[i], 0xfb);
    }
    sprintf(buf, ">%s", g_519188.name);
    if (g_47045c < 8)
        sub_43c1b0(&g_levelData.images[g_levelData.groups->first[2] + 63], 1,
                   (sub_40cb40(&g_51763c, buf) >> 1) + x - 111, 82);
    if (g_517690 == 0 && g_519188.state == 2)
        sub_40cca0(&g_menuPage.common.unk_0, x, 0);
    sub_40cca0(&g_519140, x, 0);
    sub_40cca0(&g_519164, x, 0);
    sub_40cda0("ENTER NEW NAME...", &g_519140, 0xfb);
    sub_40cda0(buf, &g_519164, 0xfb);
    if (g_519188.length == 0)
    {
        if (g_517690 == 14)
            sprintf(buf, ">%s", g_game->unk_7a);
        else
            sprintf(buf, ">%s", g_game->characters[g_game->unk_9c - 1].name);
        sub_40cda0(buf, &g_519164, 0xfb);
    }
}

// FUNCTION: 0x004322d0
void sub_4322d0(void)
{
    if (g_517690 == 0)
    {
        g_519188.state = 2;
        sub_458210(&g_519188.anim, TWEEN_SLOW_OUT, 6, 0, 0, -160, 1);
    }
    else
    {
        g_519188.state = 2;
        sub_458210(&g_519188.anim, TWEEN_SLOW_OUT, 12, 0, 80, -160, 1);
    }
}

// FUNCTION: 0x00432320
void sub_432320(panel_t *panel, u8 brightness)
{
    panel->brightness = brightness;
    if (brightness < 0x80)
        panel->fill.flags = 0x4c;
    else
        panel->fill.flags = 0x12;
}

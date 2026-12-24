/* players.c -- the screen for the number of players */

#include <stdlib.h>

#include "loader.h"
#include "draw2d.h"
#include "menu.h"
#include "menustate.h"
#include "panel.h"
#include "players.h"
#include "raster.h"
#include "titlebar.h"
#include "tween.h"

// GLOBAL: 0x00473208
s16 g_473208[8] = { 126, 175, 223, 95, 143, 31, 79, 127 };
// GLOBAL: 0x00473218
s16 g_473218[8] = { 28, 52, 76, 60, 84, 76, 100, 124 };
// GLOBAL: 0x00473228
s16 g_473228[4] = { 126, 174, 72, 120 };
// GLOBAL: 0x00473230
s16 g_473230[4] = { 52, 76, 78, 102 };

/* Not matched yet: register choice and the order of the sprite index sum (208 bytes). */
// FUNCTION: 0x00454f80
s32 sub_454f80(void)
{
    s16 slide = sub_458060(g_menuPage.players.unk_139);
    s16 drop = sub_458060(g_menuPage.players.unk_13a);
    s32 titleShown;
    s32 i;

    sub_40cca0(&g_menuPage.common.unk_0, slide, 0);
    sub_4323c0(&g_menuPage.players.unk_24, 0, slide);
    sub_4323c0(&g_menuPage.players.unk_64, 0, slide);
    sub_4323c0((panel_t *)&g_menuPage.players.unk_a4, 0, slide);
    sub_4328f0(&g_menuPage.players.unk_24, g_menuPage.players.unk_134 == 4, 0x1800);
    sub_4328f0(&g_menuPage.players.unk_64, g_menuPage.players.unk_134 == 5, 0x1800);
    sub_4328f0((panel_t *)&g_menuPage.players.unk_a4, g_menuPage.players.unk_134 == 6, 0x1800);
    titleShown = sub_4551e0();
    sub_40cda0("CHOOSE NUMBER OF PLAYERS", &g_menuPage.common.unk_0, 0xfb);
    sub_432560("<", &g_menuPage.players.unk_24, 0xfb);
    sub_432560("OK", &g_menuPage.players.unk_64, 0xfb);
    sub_432560(">", (panel_t *)&g_menuPage.players.unk_a4, 0xfb);
    i = g_menuPage.players.unk_148 != 4;
    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[19] + i], 0xf0, drop - 112,
               -52 - (s16)(drop / 2));
    for (i = 0; i < 8; i++)
    {
        s16 fall = sub_458060(g_menuPage.players.unk_13b[i]);
        if (g_menuPage.players.unk_148 == 4)
            sub_43c1b0(&g_levelData.images[g_levelData.groups->first[19] + i + 2], 0xef, g_473228[i] - fall - 180,
                       g_473230[i] + (s16)(fall / 2) - 86);
        else
            sub_43c1b0(&g_levelData.images[g_levelData.groups->first[19] + i + 2], 0xef, g_473208[i] - fall - 180,
                       g_473218[i] + (s16)(fall / 2) - 86);
    }
    return titleShown;
}

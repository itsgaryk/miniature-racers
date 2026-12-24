/* listscreen.c -- a screen with a table of results */

#include "comm.h"
#include "menustate.h"
#include "particles.h"
#include "draw2d.h"
#include "game.h"
#include "listscreen.h"
#include "loader.h"
#include "menu.h"
#include "nameentry.h"
#include "panel.h"
#include "text.h"
#include "titlebar.h"
#include "tween.h"
#include "standings.h"

// FUNCTION: 0x0041e280
void sub_41e280(void)
{
    s32 i;

    sub_458410();
    sub_414f70();
    sub_4151b0(0);
    sub_4557c0(5, 3);
    sub_458210(&g_menuState.listscreen.unk_70c, TWEEN_SLOW_IN, 12, 0, -320, 0, 1);
    sub_458210(&g_menuState.listscreen.unk_70d, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_458210(&g_menuState.listscreen.unk_70f, TWEEN_LINEAR, 1, 0, 0, 0, 1);
    sub_458210(&g_menuState.listscreen.unk_710, TWEEN_LINEAR, 1, 0, 0, 0, 1);
    sub_40cd30(&g_menuState.listscreen.unk_714, &g_51763c, 1, 1, -128, 66, 128, 12);
    sub_40cd30(&g_menuState.listscreen.unk_738, &g_517650, 1, 1, -128, 84, 128, 16);
    sub_40cd30(&g_menuState.listscreen.unk_75c, &g_51763c, 2, 0, -160, -70, 304, 12);
    for (i = 0; i < LIST_ROWS; i++)
    {
        sub_40cd30(&g_menuState.listscreen.unk_780[i], &g_51763c, 0, 1, 8, i * 14 - 48, 32, 12);
        sub_40cd30(&g_menuState.listscreen.unk_780[LIST_ROWS + i], &g_51763c, 0, 1, 40,
                   i * 14 - 48, 64, 12);
        sub_40cd30(&g_menuState.listscreen.unk_780[2 * LIST_ROWS + i], &g_51763c, 0, 1, 8,
                   i * 14 - 48, 32,
                   12);
        sub_40cd30(&g_menuState.listscreen.unk_780[3 * LIST_ROWS + i], &g_51763c, 0, 1, 40,
                   i * 14 - 48, 64,
                   12);
        sub_40cd30(&g_menuState.listscreen.unk_780[4 * LIST_ROWS + i], &g_51763c, 0, 1, 104,
                   i * 14 - 48, 64,
                   12);
    }
    sub_4323f0(&g_menuState.listscreen.unk_6bc, &g_51763c, 120, 88, 48, 24);
    if (!g_netActive)
        sub_432320(&g_menuState.listscreen.unk_6bc, 0x40);
    g_menuState.listscreen.unk_24 = 0;
    g_menuState.listscreen.unk_704 = 0;
    g_menuState.listscreen.unk_6fc = 0;
    g_menuState.listscreen.unk_700 = 1;
    g_menuState.listscreen.unk_708 = g_levelData.images + g_levelData.groups->first[21];
    sub_423000(0);
    sub_45b890(g_menuState.listscreen.unk_d20);
    sub_415630(0x11);
}

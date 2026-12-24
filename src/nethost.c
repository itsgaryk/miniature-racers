/* nethost.c -- the menu for starting or joining a network game */

#include "draw2d.h"
#include "game.h"
#include "memcard.h"
#include "menu.h"
#include "menustate.h"
#include "nameentry.h"
#include "nethost.h"
#include "option.h"
#include "panel.h"
#include "playercount.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

// FUNCTION: 0x0041d690
void sub_41d690(void)
{
    sub_43c700(160, 120);
    sub_4557c0(5, 3);
    sub_40cd30(&g_menuPage.common.unk_0, &g_517650, 1, 1, -160, -44, 320, 32);
    sub_4323f0(&g_menuPage.nethost.unk_24, &g_51763c, -36, 48, 64, 24);
    sub_4323f0(&g_menuPage.nethost.unk_64, &g_51763c, 36, 48, 64, 24);
    g_menuPage.nethost.unk_a4 = 0;
    sub_458210(&g_menuPage.nethost.unk_a5, TWEEN_SLOW_IN, 12, 0, -240, 0, 1);
    sub_41d3b0(9, 0);
    sub_455190("HOST GAME", 21, 0);
    sub_431c70();
}

// FUNCTION: 0x0041d750
s32 sub_41d750(void)
{
    u16 buttons;
    s32 done;

    buttons = sub_409bb0(sub_450eb0(), 5);
    done = sub_41da20();
    switch (g_menuPage.nethost.unk_a4)
    {
    case 0:
        sub_431d80(0);
        if (!sub_458010(g_menuPage.nethost.unk_a5) && done)
            g_menuPage.nethost.unk_a4 = 1;
        break;
    case 1:
        sub_431d80(buttons);
        if (g_519188.state == 2)
        {
            g_menuPage.nethost.unk_a4 = 2;
            sub_458210(&g_menuPage.nethost.unk_a5, TWEEN_SLOW_OUT, 12, 0, 0, -240, 1);
            sub_41d3b0(10, 0);
        }
        if (buttons & 0x80)
        {
            sub_44ffb0();
            sub_4322d0();
            g_menuPage.nethost.unk_a4 = 5;
            sub_458210(&g_menuPage.nethost.unk_a5, TWEEN_SLOW_OUT, 12, 0, 0, -240, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        break;
    case 2:
        sub_431d80(0);
        if (!sub_458010(g_menuPage.nethost.unk_a5) && done)
        {
            g_menuPage.nethost.unk_a4 = 3;
            sub_458210(&g_menuPage.nethost.unk_a5, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_41d3b0(9, 0);
        }
        break;
    case 3:
        if (!sub_458010(g_menuPage.nethost.unk_a5) && done)
            g_menuPage.nethost.unk_a4 = 4;
        break;
    case 4:
        if ((buttons & 1) && g_game->unk_6e == 0)
        {
            sub_41d3b0(0, 0);
            g_game->unk_6e = 1;
        }
        if ((buttons & 2) && g_game->unk_6e == 1)
        {
            sub_41d3b0(0, 0);
            g_game->unk_6e = 0;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            g_menuPage.nethost.unk_a4 = 7;
            sub_458210(&g_menuPage.nethost.unk_a5, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_41d3b0(10, 0);
        }
        if (buttons & 0x80)
        {
            sub_44ffb0();
            g_menuPage.nethost.unk_a4 = 6;
            sub_458210(&g_menuPage.nethost.unk_a5, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        break;
    case 5:
        sub_431d80(0);
    case 6:
        if (!sub_458010(g_menuPage.nethost.unk_a5) && done)
            return 1;
        break;
    case 7:
        if (!sub_458010(g_menuPage.nethost.unk_a5) && done)
        {
            sub_4547b0(0, 0);
            g_517690 = 2;
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x0041da20
s32 sub_41da20(void)
{
    s16 offset = sub_458060(g_menuPage.nethost.unk_a5);

    sub_40cca0(&g_menuPage.common.unk_0, offset, 0);
    switch (g_menuPage.nethost.unk_a4)
    {
    case 0:
    case 1:
    case 2:
    case 5:
        sub_40cda0("ENTER SESSION NAME", &g_menuPage.common.unk_0, 251);
        break;
    case 3:
    case 4:
    case 6:
    case 7:
        sub_4323c0(&g_menuPage.nethost.unk_24, 0, offset);
        sub_4323c0(&g_menuPage.nethost.unk_64, 0, offset);
        sub_4328f0(&g_menuPage.nethost.unk_24, g_game->unk_6e == 1, 0x1800);
        sub_4328f0(&g_menuPage.nethost.unk_64, g_game->unk_6e == 0, 0x1800);
        sub_432560("SPRINT", &g_menuPage.nethost.unk_24, 1);
        sub_432560("BATTLE", &g_menuPage.nethost.unk_64, 1);
        sub_40cda0("SELECT GAME MODE", &g_menuPage.common.unk_0, 1);
        break;
    }
    return sub_4551e0();
}

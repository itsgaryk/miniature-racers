/* netname.c -- the connection menu of a network game: the player's name, then TCP/IP or IPX */

#include <string.h>

#include "netname.h"
#include "comm.h"
#include "draw2d.h"
#include "game.h"
#include "memcard.h"
#include "menu.h"
#include "menustate.h"
#include "nameentry.h"
#include "option.h"
#include "panel.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"

// GLOBAL: 0x00475668
char g_475668[12] = "NONAME";

// FUNCTION: 0x0045d210
s32 sub_45d210(void)
{
    u16 buttons;
    s32 done;
    s32 i;
    character_t *character;

    buttons = sub_409bb0(sub_450eb0(), 5);
    done = sub_45d790();
    switch (g_menuPage.netname.unk_148)
    {
    case 0:
        if (!sub_458010(g_menuPage.netname.unk_14c) && done)
            g_menuPage.netname.unk_148 = 1;
        break;
    case 1:
        if (g_591e3c)
        {
            if ((buttons & 1) && !g_4cd870)
            {
                sub_41d3b0(0, 0);
                g_4cd870 = 1;
            }
            if ((buttons & 2) && g_4cd870)
            {
                sub_41d3b0(0, 0);
                g_4cd870 = 0;
            }
            if ((buttons & 0x80) || (buttons & 0x140))
            {
                if (!(buttons & 0x80) && g_4cd870)
                {
                    sub_41d3b0(6, 0);
                }
                else
                {
                    sub_44ffb0();
                    sub_4557c0(6, 3);
                    g_4cd870 = 0;
                }
                g_menuPage.netname.unk_148 = 2;
                sub_458210(&g_menuPage.netname.unk_14c, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
                sub_41d3b0(10, 0);
            }
        }
        else if (buttons & 0x7fff)
        {
            sub_44ffb0();
            sub_4557c0(6, 3);
            g_menuPage.netname.unk_148 = 2;
            sub_458210(&g_menuPage.netname.unk_14c, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_41d3b0(10, 0);
        }
        break;
    case 2:
        if (!sub_458010(g_menuPage.netname.unk_14c) && done)
        {
            if (!g_4cd870)
                return 1;
            g_menuPage.netname.unk_148 = 3;
            sub_458210(&g_menuPage.netname.unk_14c, TWEEN_SLOW_IN, 12, 0, -240, 0, 1);
            sub_41d3b0(9, 0);
            for (i = 0; i < g_game->unk_9c; i++)
                sub_409340(&g_game->characters[i]);
            g_game->unk_9c = 1;
            character = g_game->characters;
            character->unk_a = 8;
            strcpy(character->name, g_475668);
        }
        break;
    case 3:
        sub_431d80(0);
        if (!sub_458010(g_menuPage.netname.unk_14c) && done)
            g_menuPage.netname.unk_148 = 4;
        break;
    case 4:
        sub_431d80(buttons);
        if (g_519188.state == 2)
        {
            g_menuPage.netname.unk_148 = 5;
            g_game->controllers[sub_450f80(0x140)] = 0;
            sub_458210(&g_menuPage.netname.unk_14c, TWEEN_SLOW_OUT, 12, 0, 0, -240, 1);
            sub_41d3b0(10, 0);
            strcpy(g_475668, g_game->characters[0].name);
        }
        if (buttons & 0x80)
        {
            sub_44ffb0();
            sub_4322d0();
            g_menuPage.netname.unk_148 = 8;
            sub_458210(&g_menuPage.netname.unk_14c, TWEEN_SLOW_OUT, 12, 0, 0, -240, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        break;
    case 5:
        sub_431d80(0);
        if (!sub_458010(g_menuPage.netname.unk_14c) && done)
        {
            g_menuPage.netname.unk_148 = 6;
            sub_458210(&g_menuPage.netname.unk_14c, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_41d3b0(9, 0);
        }
        break;
    case 6:
        if (!sub_458010(g_menuPage.netname.unk_14c) && done)
            g_menuPage.netname.unk_148 = 7;
        break;
    case 7:
        if ((buttons & 4) && g_menuPage.netname.unk_14a > 0)
        {
            for (i = g_menuPage.netname.unk_14a - 1; i >= 0; i--)
            {
                if (g_591e3c & (1 << i))
                {
                    g_menuPage.netname.unk_14a = i;
                    sub_41d3b0(0, 0);
                    break;
                }
            }
        }
        if ((buttons & 8) && g_menuPage.netname.unk_14a < 2)
        {
            for (i = g_menuPage.netname.unk_14a + 1; i < 2; i++)
            {
                if (g_591e3c & (1 << i))
                {
                    g_menuPage.netname.unk_14a = i;
                    sub_41d3b0(0, 0);
                    break;
                }
            }
        }
        if (buttons & 0x80)
        {
            sub_44ffb0();
            g_menuPage.netname.unk_148 = 9;
            sub_458210(&g_menuPage.netname.unk_14c, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        if (buttons & 0x140)
        {
            g_menuPage.netname.unk_148 = 9;
            g_game->unk_6f = g_menuPage.netname.unk_14a;
            sub_458210(&g_menuPage.netname.unk_14c, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(6, 0);
            sub_41d3b0(10, 0);
        }
        break;
    case 8:
        sub_431d80(0);
    case 9:
        if (!sub_458010(g_menuPage.netname.unk_14c) && done)
            return 1;
        break;
    }
    return 0;
}

// FUNCTION: 0x0045d790
s32 sub_45d790(void)
{
    s16 offset = sub_458060(g_menuPage.netname.unk_14c);

    sub_40cca0(&g_menuPage.common.unk_0, offset, 0);
    switch (g_menuPage.netname.unk_148)
    {
    case 0:
    case 1:
    case 2:
        if (g_591e3c)
        {
            sub_40cda0("REMOVE ALL CHARACTERS?", &g_menuPage.common.unk_0, 251);
            sub_4323c0(&g_menuPage.netname.unk_48, 0, offset);
            sub_4323c0(&g_menuPage.netname.unk_88, 0, offset);
            sub_4328f0(&g_menuPage.netname.unk_48, g_4cd870, 0x1800);
            sub_4328f0(&g_menuPage.netname.unk_88, g_4cd870 == 0, 0x1800);
            sub_432560("YES", &g_menuPage.netname.unk_48, 1);
            sub_432560("NO", &g_menuPage.netname.unk_88, 1);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 8:
        sub_40cda0("ENTER NAME", &g_menuPage.common.unk_0, 251);
        break;
    case 6:
    case 7:
    case 9:
        sub_4323c0(&g_menuPage.netname.unk_c8, 0, offset);
        sub_4323c0(&g_menuPage.netname.unk_108, 0, offset);
        sub_4328f0(&g_menuPage.netname.unk_c8, g_menuPage.netname.unk_14a == 0, 0x1800);
        sub_4328f0(&g_menuPage.netname.unk_108, g_menuPage.netname.unk_14a == 1, 0x1800);
        sub_432560("TCP/IP", &g_menuPage.netname.unk_c8, 1);
        sub_432560("IPX", &g_menuPage.netname.unk_108, 1);
        sub_40cda0("SELECT CONNECTION", &g_menuPage.common.unk_0, 251);
        break;
    }
    if (!g_591e3c)
    {
        sub_40cda0("NO CONNECTION'S AVAILABLE", &g_menuPage.netname.unk_24, 0);
        sub_43c3b0(&g_473058, 0, -160, -20);
        sub_43c3b0(&g_473058, 0, 0, -20);
    }
    return sub_4551e0();
}

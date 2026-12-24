/* lapmenu.c -- choosing the number of laps */

#include <stdlib.h>

#include "draw2d.h"
#include "game.h"
#include "lapmenu.h"
#include "menu.h"
#include "menustate.h"
#include "panel.h"
#include "raster.h"
#include "sound.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

// FUNCTION: 0x00457170
void sub_457170(void)
{
    sub_43c700(160, 120);
    sub_4557c0(5, 3);
    sub_40cd30(&g_menuPage.common.unk_0, &g_517650, 1, 1, -160, -32, 320, 64);
    sub_4323f0(&g_menuPage.lapmenu.unk_24, &g_51763c, -40, 48, 64, 24);
    sub_4323f0(&g_menuPage.lapmenu.unk_64, &g_51763c, 40, 48, 64, 24);
    g_menuPage.lapmenu.unk_a4 = 0;
    sub_458210(&g_menuPage.lapmenu.unk_a5, 2, 12, 0, 320, 0, 1);
    sub_41d3b0(9, 0);
    switch (g_game->gameType)
    {
    case 2:
        sub_455190("TIME TRIAL\nCHALLENGE", 0x17, 0);
        break;
    case 3:
        sub_455190("TIME TRIAL\nSINGLE RACE", 0x18, 0);
        break;
    case 4:
        sub_455190("TIME TRIAL\nTOURNAMENT", 0x19, 0);
        break;
    case 11:
        sub_455190("TEST\nDRIVE", 0x1e, 0);
        break;
    }
}

// FUNCTION: 0x004572a0
s32 sub_4572a0(void)
{
    u16 buttons;
    s32 titleShown;

    if (!g_game->mode)
        buttons = sub_451180(0);
    else
        buttons = sub_450eb0();
    titleShown = sub_457420();
    switch (g_menuPage.lapmenu.unk_a4)
    {
    case 0:
        if (!sub_458010(g_menuPage.lapmenu.unk_a5) && titleShown)
            g_menuPage.lapmenu.unk_a4 = 1;
        break;
    case 1:
        if ((buttons & 2) && g_game->unk_6b == 1)
        {
            sub_41d3b0(0, 0);
            g_game->unk_6b = 3;
        }
        if ((buttons & 1) && g_game->unk_6b == 3)
        {
            sub_41d3b0(0, 0);
            g_game->unk_6b = 1;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            g_menuPage.lapmenu.unk_a4 = 2;
            sub_458210(&g_menuPage.lapmenu.unk_a5, 3, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        if (buttons & 0x80)
        {
            sub_44ffb0();
            g_menuPage.lapmenu.unk_a4 = 2;
            sub_458210(&g_menuPage.lapmenu.unk_a5, 3, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        break;
    case 2:
        if (!sub_458010(g_menuPage.lapmenu.unk_a5) && titleShown)
            return 1;
        break;
    }
    return 0;
}

// FUNCTION: 0x00457420
s32 sub_457420(void)
{
    s16 slide = sub_458060(g_menuPage.lapmenu.unk_a5);

    sub_4323c0(&g_menuPage.lapmenu.unk_24, 0, slide);
    sub_4323c0(&g_menuPage.lapmenu.unk_64, 0, slide);
    sub_40cca0(&g_menuPage.common.unk_0, slide, 0);
    sub_4328f0(&g_menuPage.lapmenu.unk_24, g_game->unk_6b == 1, 0x1800);
    sub_4328f0(&g_menuPage.lapmenu.unk_64, g_game->unk_6b == 3, 0x1800);
    sub_432560("1 LAP", &g_menuPage.lapmenu.unk_24, 1);
    sub_432560("3 LAPS", &g_menuPage.lapmenu.unk_64, 1);
    sub_40cda0("SELECT NUMBER\nOF LAPS TO RACE", &g_menuPage.common.unk_0, 1);
    return sub_4551e0();
}

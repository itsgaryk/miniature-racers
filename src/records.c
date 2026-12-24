/* records.c -- choosing which player records to see */

#include <stdio.h>

#include "game.h"
#include "menu.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "raster.h"
#include "records.h"
#include "sound.h"
#include "stats.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

// GLOBAL: 0x00474230
char *g_474230[6] =
{
    "HEAD-TO-HEAD", "CHALLENGE", "TIME TRIAL CHALLENGE", "TIME TRIAL",
    "TEST DRIVE", "VEHICLE COLLECTION"
};

// FUNCTION: 0x00460e20
void sub_460e20(void)
{
    s32 i;

    sub_44ffd0();
    sub_4557c0(5, 3);
    sub_40cd30(&g_menuPage.common.unk_0, &g_51763c, 2, 0, -0xa0, -0x46, 0x130, 0xc);
    sub_40cd30(&g_menuPage.records.unk_24, &g_517650, 1, 1, 0, -0x20, 0x80, 0x30);
    for (i = 0; i < 6; i++)
        sub_4323f0(&g_menuPage.records.unk_48[i], &g_51763c, 0, i * 20 - 34, 0xd0, 0x10);
    sub_4323f0(&g_menuPage.records.unk_1c8, &g_51763c, 0, 0x5c, 0x38, 0x18);
    g_menuPage.records.unk_2d0 = 0;
    g_menuPage.records.unk_2d4 = 0;
    sub_458210(&g_menuPage.records.unk_2d8, 2, 0xc, 0, -0x140, 0, 1);
    sub_458210(&g_menuPage.records.unk_2d9, 2, 0xc, 0, 0x140, 0, 1);
    sub_41d3b0(9, 0);
    sub_455190("PLAYER\nRECORDS", 0x22, 0);
}

// FUNCTION: 0x00460f30
s32 sub_460f30(void)
{
    s32 shown = sub_461200();
    u16 buttons;

    switch (g_menuPage.records.unk_2d0)
    {
    case 0:
        if (!sub_458010(g_menuPage.records.unk_2d8) && !sub_458010(g_menuPage.records.unk_2d9) &&
            shown)
            g_menuPage.records.unk_2d0 = 1;
        break;
    case 1:
        buttons = sub_409bb0(sub_451180(g_5191a0), 5);
        if ((buttons & 4) && g_menuPage.records.unk_2d4 > 0)
        {
            sub_41d3b0(0, 0);
            g_menuPage.records.unk_2d4--;
        }
        if ((buttons & 8) && g_menuPage.records.unk_2d4 < 6)
        {
            sub_41d3b0(0, 0);
            g_menuPage.records.unk_2d4++;
        }
        if (buttons & 0x80)
        {
            sub_44ffb0();
            g_menuPage.records.unk_2d0 = 3;
            sub_458210(&g_menuPage.records.unk_2d9, 3, 0xc, 0, 0, 0x140, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(0xa, 0);
        }
        else if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            g_menuPage.records.unk_2d0 = 3;
            sub_458210(&g_menuPage.records.unk_2d9, 3, 0xc, 0, 0, 0x140, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(0xa, 0);
        }
        break;
    case 3:
        if (!sub_458010(g_menuPage.records.unk_2d8) && !sub_458010(g_menuPage.records.unk_2d9) &&
            shown)
        {
            if (g_5191cc)
                return 1;
            switch (g_menuPage.records.unk_2d4)
            {
            case 0:
                g_5191a0 = 0;
                g_520088 = 0;
                g_game->gameType = 1;
                g_517690 = 7;
                sub_44fde0(g_517690);
                break;
            case 1:
                g_5191a0 = 0;
                g_520088 = 0;
                g_game->gameType = 0;
                g_517690 = 7;
                sub_44fde0(g_517690);
                break;
            case 2:
                g_5191a0 = 0;
                g_520088 = 0;
                g_game->gameType = 2;
                g_517690 = 7;
                sub_44fde0(g_517690);
                break;
            case 3:
                g_5191a0 = 0;
                g_520084 = 2;
                g_517690 = 5;
                sub_44fde0(g_517690);
                break;
            case 4:
                g_5191a0 = 0;
                g_520084 = 3;
                g_517690 = 5;
                sub_44fde0(g_517690);
                break;
            case 5:
                g_5191a0 = 0;
                g_52008c = 1;
                g_517690 = 4;
                sub_44fde0(g_517690);
                break;
            case 6:
                return 1;
            }
            return 0;
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x00461200
s32 sub_461200(void)
{
    s16 x;
    s32 shown;
    s16 y;
    s32 i;

    y = sub_458060(g_menuPage.records.unk_2d8);
    x = sub_458060(g_menuPage.records.unk_2d9);
    shown = sub_4551e0();
    switch (g_menuPage.records.unk_2d0)
    {
    case 0:
    case 1:
    case 3:
        sprintf(g_menuPage.records.unk_208, "%s\n%s", "SELECT RECORDS TO VIEW",
                g_game->characters[g_game->players[g_5191a0].character].name);
        sub_40cca0(&g_menuPage.common.unk_0, x, 0);
        sub_40cda0(g_menuPage.records.unk_208, &g_menuPage.common.unk_0, 0xfb);
        for (i = 0; i < 6; i++)
        {
            panel_t *panel = &g_menuPage.records.unk_48[i];

            sub_4323c0(panel, x, 0);
            sub_4328f0(panel, i == g_menuPage.records.unk_2d4, 0x1800);
            sub_432560(g_474230[i], panel, 0xfd);
        }
        sub_4323c0(&g_menuPage.records.unk_1c8, x, 0);
        sub_4328f0(&g_menuPage.records.unk_1c8, g_menuPage.records.unk_2d4 == 6, 0x1800);
        sub_432560("OK", &g_menuPage.records.unk_1c8, 0xfd);
        break;
    }
    return shown;
}

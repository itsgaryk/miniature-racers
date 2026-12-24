/* powerups.c -- the "use power-ups?" screen */

#include "powerups.h"
#include "draw2d.h"
#include "game.h"
#include "menustate.h"
#include "panel.h"
#include "raster.h"
#include "sound.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

/* Set up the screen. */
// FUNCTION: 0x0043be70
void sub_43be70(void)
{
    s32 message;

    sub_43c700(160, 120);
    sub_4557c0(5, 3);
    sub_40cd30(&g_menuPage.common.unk_0, &g_517650, 1, 1, -160, -32, 320, 64);
    sub_4323f0(&g_menuPage.powerups.unk_24, &g_51763c, -32, 48, 56, 24);
    sub_4323f0(&g_menuPage.powerups.unk_64, &g_51763c, 32, 48, 56, 24);
    g_menuPage.powerups.unk_a4 = 0;
    sub_458210(&g_menuPage.powerups.unk_a5, 2, 12, 0, 320, 0, 1);
    sub_41d3b0(9, 0);

    /* BUG: message stays unset for any other mode */
    switch (g_game->gameType)
    {
    case 5:
        message = 0x15;
        break;
    case 6:
        message = 0x16;
        break;
    case 7:
        message = 0x13;
        break;
    case 8:
        message = 0x14;
        break;
    case 9:
        switch (g_game->playerCount)
        {
        case 4:
            message = 0x1a;
            break;
        case 6:
            message = 0x1b;
            break;
        case 8:
            message = 0x1c;
            break;
        }
        break;
    }
    sub_455190("WEAPON\nSELECTION", message, 0);
}

/* Run one frame; returns 1 once the screen has slid away. */
// FUNCTION: 0x0043bfa0
s32 sub_43bfa0(void)
{
    u16 buttons;
    s32 done;

    buttons = sub_450eb0();
    done = sub_43c100();
    switch (g_menuPage.powerups.unk_a4)
    {
    case 0:
        if (!sub_458010(g_menuPage.powerups.unk_a5) && done)
        {
            g_menuPage.powerups.unk_a4 = 1;
        }
        break;
    case 1:
        if ((buttons & 1) && !g_game->unk_75)
        {
            sub_41d3b0(0, 0);
            g_game->unk_75 = 1;
        }
        if ((buttons & 2) && g_game->unk_75)
        {
            sub_41d3b0(0, 0);
            g_game->unk_75 = 0;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            g_menuPage.powerups.unk_a4 = 2;
            sub_458210(&g_menuPage.powerups.unk_a5, 3, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        if (buttons & 0x80)
        {
            sub_44ffb0();
            g_menuPage.powerups.unk_a4 = 2;
            sub_458210(&g_menuPage.powerups.unk_a5, 3, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        break;
    case 2:
        if (!sub_458010(g_menuPage.powerups.unk_a5) && done)
        {
            return 1;
        }
        break;
    }
    return 0;
}

/* Position and draw the widgets. */
// FUNCTION: 0x0043c100
s32 sub_43c100(void)
{
    s16 offset;

    offset = sub_458060(g_menuPage.powerups.unk_a5);
    sub_4323c0(&g_menuPage.powerups.unk_24, 0, offset);
    sub_4323c0(&g_menuPage.powerups.unk_64, 0, offset);
    sub_40cca0(&g_menuPage.common.unk_0, offset, 0);
    sub_4328f0(&g_menuPage.powerups.unk_24, g_game->unk_75, 0x1800);
    sub_4328f0(&g_menuPage.powerups.unk_64, !g_game->unk_75, 0x1800);
    sub_432560("YES", &g_menuPage.powerups.unk_24, 1);
    sub_432560("NO", &g_menuPage.powerups.unk_64, 1);
    sub_40cda0("USE POWER-UPS?", &g_menuPage.common.unk_0, 1);
    return sub_4551e0();
}

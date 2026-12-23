/* playercount.c -- choosing the number of players */

#include <stddef.h>

#include "game.h"
#include "option.h"
#include "panel.h"
#include "playercount.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

// GLOBAL: 0x004731c8
char *g_4731c8[8] =
{
    "MULTI\nPLAYER", "TEAMS",
    "TIME TRIAL\nSINGLE RACE", "TIME TRIAL\nTOURNAMENT",
    "KEEPSIES", "KNOCKOUT",
    "PLAYER\nSHARE", 0
};
// GLOBAL: 0x004731e8
s32 g_4731e8[8] = { 33, 32, 24, 25, 19, 20, 26, 0 };

/* set the screen up */
// FUNCTION: 0x004547b0
void sub_4547b0(s32 unused1, s32 unused2)
{
    s32 controllers;
    s32 i;

    controllers = sub_450ed0(g_game->gameType == 9);
    sub_43c700(160, 120);
    if (g_game->mode != 4)
    {
        sub_4557c0(5, 3);
    }
    sub_41d3b0(9, 0);
    sub_40cd30(&g_517694, &g_51763c, 2, 1, -160, -70, 304, 12);
    sub_4323f0(&g_players_5176b8, &g_51763c, 60, 88, 24, 24);
    sub_4323f0(&g_players_5176f8, &g_51763c, 96, 88, 40, 24);
    sub_4323f0((panel_t *)&g_players_517738, &g_51763c, 132, 88, 24, 24);
    switch (g_game->mode)
    {
    case 1:
        switch (g_game->gameType)
        {
        default:
            g_players_5177dc = PLAYERS_MULTI;
            break;
        case 3:
            g_players_5177dc = PLAYERS_SINGLE_RACE;
            break;
        case 4:
            g_players_5177dc = PLAYERS_TOURNAMENT;
            break;
        }
        break;
    case 2:
        g_players_5177dc = PLAYERS_TEAMS;
        break;
    case 3:
        switch (g_game->gameType)
        {
        case 7:
            g_players_5177dc = PLAYERS_KEEPSIES;
            break;
        case 8:
            g_players_5177dc = PLAYERS_KNOCKOUT;
            break;
        case 9:
            g_players_5177dc = PLAYERS_SHARE;
            break;
        }
        break;
    case 4:
        g_players_5177dc = PLAYERS_NETWORK;
        break;
    }
    g_players_5177c8 = PLAYERS_ENTERING;
    if (g_players_5177dc != PLAYERS_KNOCKOUT && g_players_5177dc != PLAYERS_SHARE
            && g_players_5177dc != PLAYERS_TEAMS)
    {
        g_playercount_5177ca = 2;
    }
    else
    {
        g_playercount_5177ca = 4;
    }
    g_playercount_5177cb = g_players_5177dc == PLAYERS_KEEPSIES ? 4 : 8;
    if (g_players_5177dc != PLAYERS_TEAMS && g_players_5177dc != PLAYERS_SHARE)
    {
        g_playercount_5177cc = 1;
    }
    else
    {
        g_playercount_5177cc = 2;
    }
    sub_458210(&g_players_5177cd, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_458210(&g_players_5177ce, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    for (i = 0; i < 8; i++)
    {
        sub_458210(&g_players_5177cf[i], TWEEN_LINEAR, 1, 0, 320, 320, 0);
    }
    sub_41d3b0(10, 0);
    g_playercount_5177d8 = g_players_5177dc == PLAYERS_NETWORK ? (s8 *)&g_game->unk_70
            : &g_game->playerCount;
    if (*g_playercount_5177d8 < g_playercount_5177ca)
    {
        *g_playercount_5177d8 = g_playercount_5177ca;
    }
    if (*g_playercount_5177d8 > g_playercount_5177cb)
    {
        *g_playercount_5177d8 = g_playercount_5177cb;
    }
    if (*g_playercount_5177d8 > controllers)
    {
        *g_playercount_5177d8 = g_playercount_5177ca > controllers ? g_playercount_5177ca
                : controllers;
    }
    if (g_4731c8[g_players_5177dc] != NULL)
    {
        sub_455190(g_4731c8[g_players_5177dc], g_4731e8[g_players_5177dc], 0);
    }
}

/* run the screen for one frame; not 0 when it is done */
// FUNCTION: 0x00454a70
s32 sub_454a70(void)
{
    u16 buttons;
    s32 titleShown;
    s32 i;
    s32 most;

    buttons = sub_409bb0(sub_450eb0(), -1);
    titleShown = sub_454f80();
    if ((buttons & 0x80) && (g_players_5177c8 == PLAYERS_FEWER || g_players_5177c8 == PLAYERS_OK
            || g_players_5177c8 == PLAYERS_MORE))
    {
        sub_44ffb0();
        g_players_5177c8 = PLAYERS_DEPARTING;
        for (i = 0; i < *g_playercount_5177d8; i++)
        {
            sub_458210(&g_players_5177cf[i], TWEEN_SLOW_OUT, 12,
                    (*g_playercount_5177d8 - i - 1) * 4, 0, 320, 1);
        }
        sub_41d3b0(10, 0);
        return 0;
    }
    switch (g_players_5177c8)
    {
    case PLAYERS_ENTERING:
        if (!sub_458010(g_players_5177cd) && titleShown)
        {
            g_players_5177c8 = PLAYERS_ARRIVING;
            for (i = 0; i < *g_playercount_5177d8; i++)
            {
                sub_458210(&g_players_5177cf[i], TWEEN_SLOW_IN, 12, i * 4, 320, 0, 1);
            }
            sub_41d3b0(9, 0);
        }
        break;
    case PLAYERS_LEAVING:
        if (!sub_458010(g_players_5177cd) && titleShown)
        {
            if (g_5191cc != 0)
            {
                return 1;
            }
            if (g_players_5177dc != PLAYERS_KEEPSIES && g_players_5177dc != PLAYERS_MULTI)
            {
                if (g_players_5177dc != PLAYERS_NETWORK)
                {
                    g_517690 = 3;
                    sub_44fde0(g_517690);
                }
                else
                {
                    return 1;
                }
            }
            else
            {
                g_517690 = 0;
                sub_44fde0(g_517690);
            }
        }
        break;
    case PLAYERS_ARRIVING:
        if (!sub_458010(g_players_5177cf[0]))
        {
            g_players_5177c8 = PLAYERS_OK;
        }
        break;
    case PLAYERS_DEPARTING:
        if (!sub_458010(g_players_5177cf[0]))
        {
            g_players_5177c8 = PLAYERS_LEAVING;
            sub_458210(&g_players_5177cd, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
            if (g_5191cc != 0)
            {
                sub_458210(&g_players_5177ce, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            }
            else
            {
                sub_458210(&g_players_5177ce, TWEEN_SLOW_OUT, 12, 0, 0, -320, 1);
            }
        }
        break;
    case PLAYERS_FEWER:
        if (buttons & 2)
        {
            sub_41d3b0(0, 0);
            g_players_5177c8 = PLAYERS_OK;
        }
        if (buttons & 0x140)
        {
            if (*g_playercount_5177d8 > g_playercount_5177ca)
            {
                sub_41d3b0(6, 0);
                g_playercount_5177c9 = g_players_5177c8;
                *g_playercount_5177d8 -= g_playercount_5177cc;
                for (i = 0; i < g_playercount_5177cc; i++)
                {
                    sub_458210(&g_players_5177cf[*g_playercount_5177d8 + i], TWEEN_SLOW_OUT, 12,
                            i * 4, 0, 320, 1);
                }
            }
        }
        break;
    case PLAYERS_OK:
        if (buttons & 1)
        {
            sub_41d3b0(0, 0);
            g_players_5177c8 = PLAYERS_FEWER;
        }
        if (buttons & 2)
        {
            sub_41d3b0(0, 0);
            g_players_5177c8 = PLAYERS_MORE;
        }
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            g_players_5177c8 = PLAYERS_DEPARTING;
            for (i = 0; i < *g_playercount_5177d8; i++)
            {
                sub_458210(&g_players_5177cf[i], TWEEN_SLOW_OUT, 12, i * 4, 0, -320, 1);
            }
            sub_41d3b0(10, 0);
        }
        break;
    case PLAYERS_MORE:
        if (buttons & 1)
        {
            sub_41d3b0(0, 0);
            g_players_5177c8 = PLAYERS_OK;
        }
        if (buttons & 0x140)
        {
            /* BUG: most is not set if the screen is for something else */
            switch (g_players_5177dc)
            {
            case PLAYERS_MULTI:
            case PLAYERS_TEAMS:
            case PLAYERS_KEEPSIES:
                most = sub_450ed0(0) >= g_playercount_5177cb ? g_playercount_5177cb
                        : sub_450ed0(0);
                break;
            case PLAYERS_SINGLE_RACE:
            case PLAYERS_TOURNAMENT:
            case PLAYERS_KNOCKOUT:
            case PLAYERS_NETWORK:
                most = g_playercount_5177cb;
                break;
            case PLAYERS_SHARE:
                most = sub_450ed0(1) * 2 >= g_playercount_5177cb ? g_playercount_5177cb
                        : sub_450ed0(1) * 2;
                break;
            }
            if (*g_playercount_5177d8 < most)
            {
                sub_41d3b0(6, 0);
                g_playercount_5177c9 = g_players_5177c8;
                for (i = 0; i < g_playercount_5177cc; i++)
                {
                    sub_458210(&g_players_5177cf[*g_playercount_5177d8 + i], TWEEN_SLOW_IN, 12,
                            i * 4, 320, 0, 1);
                }
                *g_playercount_5177d8 += g_playercount_5177cc;
            }
        }
        break;
    }
    return 0;
}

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

/* set the screen up */
/* NOT MATCHING: only because progress/functions.csv gives this function 1996 bytes. It has 704, and
   the rest is a second function, at 0x454a70. These 704 bytes are exact. */
// STUB: 0x004547b0
void sub_4547b0(void)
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

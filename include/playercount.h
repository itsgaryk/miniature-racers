/* playercount.h -- choosing the number of players
 *
 * players.h has the variables that the drawing code, sub_454f80, also uses.
 */

#ifndef PLAYERCOUNT_H
#define PLAYERCOUNT_H

#include "players.h"

/* g_players_5177dc, what the screen is for. It picks the title and the limits. */
enum
{
    PLAYERS_MULTI,
    PLAYERS_TEAMS,
    PLAYERS_SINGLE_RACE,
    PLAYERS_TOURNAMENT,
    PLAYERS_KEEPSIES,
    PLAYERS_KNOCKOUT,
    PLAYERS_SHARE,
    PLAYERS_NETWORK                 /* a guess: used when gameState_t.mode is 4 */
};

/* g_players_5177c8, what the screen is doing */
enum
{
    PLAYERS_ENTERING,
    PLAYERS_LEAVING,
    PLAYERS_ARRIVING,               /* the figures slide in */
    PLAYERS_DEPARTING,              /* the figures slide out */
    PLAYERS_FEWER,                  /* "<" is selected */
    PLAYERS_OK,                     /* "OK" is selected */
    PLAYERS_MORE                    /* ">" is selected */
};

extern char *g_4731c8[8];           /* titles */
extern s32 g_4731e8[8];             /* icons beside them */
extern u8 g_playercount_5177c9;     /* the button selected at the last change */
extern u8 g_playercount_5177ca;     /* fewest players */
extern u8 g_playercount_5177cb;     /* most players */
extern u8 g_playercount_5177cc;     /* players added or taken away at a time */
extern s8 *g_playercount_5177d8;    /* the number being chosen */

/* other units */
s32 sub_450ed0(s32 shared);         /* number of controllers, or of those that can be shared */

/* this unit */
void sub_4547b0(s32 unused1, s32 unused2);      /* sub_41d750 passes two zeros */
s32 sub_454a70(void);

#endif

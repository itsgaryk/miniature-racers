/* modesel.c -- menu actions that set the game mode */

#include "game.h"
#include "menu.h"
#include "modesel.h"
#include "option.h"
#include "stats.h"
#include "trackobj.h"

// FUNCTION: 0x00461350
void sub_461350(void)
{
}

// FUNCTION: 0x00461360
void sub_461360(void)
{
    g_game->playerCount = 1;
    g_game->mode = 0;
    g_game->gameType = 10;
}

// FUNCTION: 0x00461380
void sub_461380(void)
{
    sub_450f60(g_game->controllers);
    g_game->playerCount = 1;
    g_game->mode = 0;
    g_game->gameType = 12;
}

// FUNCTION: 0x004613b0
void sub_4613b0(void)
{
    sub_450f60(g_game->controllers);
    g_game->mode = 1;
    g_game->gameType = 12;
}

// FUNCTION: 0x004613e0
void sub_4613e0(void)
{
    sub_450f60(g_game->controllers);
    g_game->mode = 2;
    g_game->gameType = 12;
}

// FUNCTION: 0x00461410
void sub_461410(void)
{
    g_5191a0 = 0;
    g_520088 = 1;
    g_game->unk_2977 = g_game->players[0].character;
    g_game->gameType = 1;
    g_game->unk_6b = 3;
    sub_408f90();
}

// FUNCTION: 0x00461450
void sub_461450(void)
{
    g_520088 = 1;
    g_5191a0 = 0;
    g_game->unk_2977 = g_game->players[0].character;
    g_game->gameType = 0;
    g_game->unk_6b = 3;
    sub_408f90();
}

// FUNCTION: 0x00461490
void sub_461490(void)
{
    g_5191a0 = 0;
    g_520088 = 1;
    g_game->unk_2977 = g_game->players[0].character;
    g_game->gameType = 2;
    g_game->unk_6b = 3;
    sub_408f90();
}

// FUNCTION: 0x004614d0
void sub_4614d0(void)
{
    g_game->gameType = 3;
    sub_408f90();
}

// FUNCTION: 0x004614e0
void sub_4614e0(void)
{
    sub_450f60(g_game->controllers);
    g_game->mode = 3;
    g_game->gameType = 7;
    g_game->unk_6b = 3;
    g_5191a0 = 0;
    g_51919c = 1;
}

// FUNCTION: 0x00461530
void sub_461530(void)
{
    g_game->mode = 1;
    g_game->gameType = 4;
    sub_408f90();
}

// FUNCTION: 0x00461550
void sub_461550(void)
{
    g_game->mode = 1;
    g_game->gameType = 3;
    sub_408f90();
}

// FUNCTION: 0x00461570
void sub_461570(void)
{
    g_game->gameType = 5;
    g_game->unk_6b = 3;
    sub_408f90();
}

// FUNCTION: 0x00461590
void sub_461590(void)
{
    g_game->gameType = 6;
    g_game->unk_6b = 3;
    sub_408f90();
}

// FUNCTION: 0x004615b0
void sub_4615b0(void)
{
    sub_450f60(g_game->controllers);
    g_game->gameType = 8;
    g_game->mode = 3;
    g_game->unk_6b = 3;
    sub_408f90();
}

// FUNCTION: 0x004615f0
void sub_4615f0(void)
{
    sub_450f60(g_game->controllers);
    g_game->gameType = 9;
    g_game->mode = 3;
    g_game->unk_6b = 3;
    sub_408f90();
}

// FUNCTION: 0x00461630
void sub_461630(void)
{
    sub_450f60(g_game->controllers);
    g_5191a0 = 0;
    g_game->playerCount = 1;
    g_51919c = 0;
    g_52008c = 1;
}

// FUNCTION: 0x00461670
void sub_461670(void)
{
    g_520084 = 0;
}

// FUNCTION: 0x00461680
void sub_461680(void)
{
    g_520084 = 1;
    sub_450f60(g_game->controllers);
}

// FUNCTION: 0x004616a0
void sub_4616a0(void)
{
    sub_450f60(g_game->controllers);
    g_5191a0 = 0;
    g_game->playerCount = 1;
    g_game->mode = 0;
    g_game->gameType = 11;
    g_51919c = 1;
}

// FUNCTION: 0x004616e0
void sub_4616e0(void)
{
    sub_450f60(g_game->controllers);
    g_game->mode = 4;
    g_game->playerCount = 1;
    g_game->gameType = 12;
    g_game->unk_70 = 0;
    g_game->unk_89 = 0;
}

// FUNCTION: 0x00461730
void sub_461730(void)
{
    g_game->unk_6e = 0;
    g_game->unk_89 = 1;
}

// FUNCTION: 0x00461750
void sub_461750(void)
{
    g_5191a0 = 0;
    g_520088 = 1;
    sub_408f90();
}

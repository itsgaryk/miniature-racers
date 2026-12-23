/* players.h -- the screen for the number of players */

#ifndef PLAYERS_H
#define PLAYERS_H

#include "titlebar.h"
#include "types.h"
#include "sheet.h"
#include "menu.h"

extern s16 g_473208[8];
extern s16 g_473218[8];
extern s16 g_473228[8];
extern s16 g_473230[8];
extern panel_t g_players_5176b8;
extern panel_t g_players_5176f8;
extern u8 g_players_5177c8;
extern u8 g_players_5177cd;
extern u8 g_players_5177ce;
extern u8 g_players_5177cf[8];
extern s32 g_players_5177dc;
extern u8 g_players_517738;

s32 sub_454f80(void);

tile_t *sub_455940(s32 columns, s32 rows);
sheet_t *sub_4559d0(void);

#endif

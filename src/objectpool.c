/* objectpool.c -- lists of free and used sheets */

#include <stdlib.h>

#include "objectpool.h"
#include "carupdate.h"
#include "race.h"
#include "view.h"

// GLOBAL: 0x004d5d50
tile_t g_sheetTiles[SHEET_TILES];
// GLOBAL: 0x004f7310
sprite_t g_spritePool[MAX_SPRITES];
// GLOBAL: 0x00509830
s8 g_directionMaps[200][8][8];
// GLOBAL: 0x005240a0
roadTile_t g_roadTiles[SHEET_TILES];
// GLOBAL: 0x00532b00
s8 g_surfaceMaps[220][8][8];

// FUNCTION: 0x004558d0
void sub_4558d0(void)
{
    s32 i;

    for (i = 0; i < MAX_SHEETS; i++)
        g_sheetPool[i].next = &g_sheetPool[i + 1];
    g_sheetPool[MAX_SHEETS - 1].next = 0;
    g_race.freeSheets = g_sheetPool;
    g_race.sheets = 0;
    g_race.sheetTilesUsed = 0;
    g_race.unk_218 = 3000;
    sub_444720();
    g_race.minX = 1000000;
    g_race.maxX = -1000000;
    g_race.minY = 1000000;
    g_race.maxY = -1000000;
}

/* Take tiles for a sheet. */
// FUNCTION: 0x00455940
tile_t *sub_455940(s32 columns, s32 rows)
{
    tile_t *tiles = &g_sheetTiles[g_race.sheetTilesUsed];
    s32 column;
    s32 row;

    g_race.sheetTilesUsed += columns * rows;
    if (g_race.sheetTilesUsed > SHEET_TILES)
        exit(1);
    for (row = 0; row < rows; row++)
    {
        for (column = 0; column < columns; column++)
        {
            tiles[column * rows + row].sprite = 0;
            tiles[column * rows + row].height = 0;
        }
    }
    return tiles;
}

/* Take a free sheet. */
// FUNCTION: 0x004559d0
sheet_t *sub_4559d0(void)
{
    sheet_t *sheet = g_race.freeSheets;

    g_race.freeSheets = sheet->next;
    sheet->next = g_race.sheets;
    g_race.sheets = sheet;
    sheet->movement.vx = 0;
    sheet->movement.vy = 0;
    sheet->movement.vz = 0;
    return sheet;
}

// FUNCTION: 0x00455a10
void sub_455a10(void)
{
    sheet_t *sheet;

    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
        InitSheet(sheet);
}

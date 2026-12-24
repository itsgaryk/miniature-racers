/* trackcol.c -- finding a way out of walls, loading the shape of a track */

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "objectpool.h"
#include "trackcol.h"
#include "ground.h"
#include "game.h"
#include "raster.h"
#include "carupdate.h"
#include "directx.h"
#include "hud.h"
#include "players.h"
#include "sound.h"
#include "tourney.h"
#include "squarefx.h"
#include "racecamera.h"

// GLOBAL: 0x0046c208
s16 g_46c208[4] = { -1024, 0, 1024, -2048 };
// GLOBAL: 0x0046c210
s16 g_46c210[2] = { -1024, 1024 };
// GLOBAL: 0x0046c214
s16 g_46c214[2] = { -2048, 0 };
// GLOBAL: 0x0046c248
u8 g_46c248[2][80] =
{
    {
         0,  4,  8, 24, 20, 27,  8, 11,  0,  0,  0, 18,  9, 16,  0, 21,
         6, 10, 10, 10,  0,  4, 18, 21, 11, 18,  0,  0,  0,  0,  0, 27,
         4, 16, 11, 23, 14, 14,  0,  0,  0, 31, 31, 31, 31, 31,  0,  0,
         0,  0,  0, 23,  9,  0,  0, 21,  0,  0,  0,  0,  0, 20, 15, 15,
        14,  0, 27,  8,  0,  0,  0, 27,  9, 27, 18, 27,  8
    },
    {
         0, 27, 11,  3, 17,  8, 27,  8,  0,  0,  0, 16, 21,  9, 18,  6,
        10,  6,  6,  6,  0, 16,  0, 15,  8,  9,  0,  0,  0,  0,  0,  8,
        18,  0, 27,  4, 15, 15,  0,  0,  0, 17, 18, 19, 20, 21,  0,  0,
         0,  0,  0,  0, 17, 16, 20, 20, 23,  0,  0,  0,  0, 17, 20, 14,
        16, 23,  0, 27,  0,  0,  0, 23, 21,  8,  9,  0, 27
    }
};
// GLOBAL: 0x0047b5c8
SVECTOR g_47b5c8 = { 0, 0, 0, 0 };
// GLOBAL: 0x0047b5d0
SVECTOR g_47b5d0 = { 0, 0, 0, 0 };
// GLOBAL: 0x0047b5d8
char g_47b5d8[24] = { 0 };

// GLOBAL: 0x00504f60
char g_504f60[32];
// GLOBAL: 0x005207e0
progressRange_t g_5207e0[MAX_CHECKPOINTS];
// GLOBAL: 0x00516878
s32 g_516878;

#define CELL_SIZE       0x40                    /* a cell in the units of collisionLine_t */
#define FAR_AWAY        0xff

/* Take a value from the track file. READ_S16 sets only the low half of the members and globals that
 * are 32 bits wide; the rest is zero already. */
#define READ_U8(out)        (memcpy(&(out), data, 1), data += 1)
#define READ_S16(out)       (memcpy(&(out), data, 2), data += 2)
#define READ_SVECTOR(out)   (memcpy(&(out), data, 8), data += 8)
#define READ_STRING(string) for (out = (string); (*out = *data++) != 0; out++)

// FUNCTION: 0x00402eb0
s32 sub_402eb0(void)
{
    s16 side, rows, columns, row, column;
    s32 offsetX, offsetY;

    for (;;)
    {
        side = g_5168ac.insideBox->kind & KIND_SIDE;
        if (side)
        {
            break;
        }
        g_51687c.cell = g_5168ac.insideCell;
        columns = 1;
        rows = 1;
        offsetX = 0;
        offsetY = 0;
        g_5168ac.startX = (g_5168ac.path.x0 >> 7) & 0x3f;
        g_5168ac.startY = (g_5168ac.path.y0 >> 7) & 0x3f;
        g_5168ac.pathBounds.x1 = g_5168ac.insideBox->bounds.x1;
        g_5168ac.pathBounds.y0 = g_5168ac.insideBox->bounds.y0;
        g_5168ac.pathBounds.y1 = g_5168ac.insideBox->bounds.y1;
        g_5168ac.pathBounds.x0 = g_5168ac.insideBox->bounds.x0;
        if (g_5168ac.pathBounds.x0 == 0)
        {
            columns = 2;
            g_51687c.cell = g_5168ac.insideCell - 1;
            offsetX = CELL_SIZE;
        }
        if (g_5168ac.pathBounds.y0 == 0)
        {
            rows = 2;
            g_51687c.cell -= g_51687c.map->width;
            offsetY = CELL_SIZE;
        }
        if (g_5168ac.pathBounds.x1 == CELL_SIZE)
        {
            columns++;
        }
        if (g_5168ac.pathBounds.y1 == CELL_SIZE)
        {
            rows++;
        }
        g_5168ac.exitDistance = FAR_AWAY;
        g_5168ac.pathBounds.x1 += offsetX;
        g_5168ac.pathBounds.x0 += offsetX;
        g_5168ac.pathBounds.y0 += offsetY;
        g_5168ac.pathBounds.y1 += offsetY;
        g_5168ac.startX += offsetX;
        g_5168ac.startY += offsetY;
        g_5168ac.cellY = 0;
        for (row = rows; row; row--)
        {
            g_5168ac.cellX = 0;
            for (column = columns; column; column--)
            {
                sub_4030e0();
                g_51687c.cell++;
                g_5168ac.cellX += CELL_SIZE;
            }
            g_51687c.cell += g_51687c.map->width - columns;
            g_5168ac.cellY += CELL_SIZE;
        }
        if (g_5168ac.exitDistance == FAR_AWAY)
        {
            return sub_4033c0();
        }
        if (g_51687c.nearestBox->bounds.x1 == g_51687c.nearestBox->bounds.x0
            || g_51687c.nearestBox->bounds.y1 == g_51687c.nearestBox->bounds.y0)
        {
            g_5168ac.turnAngle = g_46c208[g_5168ac.exitSide];
            return 1;
        }
        g_5168ac.insideBox = g_51687c.nearestBox;
    }
    g_51687c.nearestBox = g_5168ac.insideBox;
    g_5168ac.turnAngle = (g_51687c.nearestBox->angle ^ 0xfc00) & 0x7ff;
    if (side != 0x40)
    {
        g_5168ac.turnAngle |= 0xf800;
    }
    return 1;
}

// FUNCTION: 0x004030e0
void sub_4030e0(void)
{
    collisionLine_t *box;
    s16 count, side, distance;

    box = g_51687c.map->cells[g_51687c.cell];
    for (count = g_51687c.map->counts[g_51687c.cell]; count; count--)
    {
        if (g_5168ac.insideBox != box && (box->kind & KIND_SIDE))
        {
            distance = 0xfff;
            if (box->bounds.x1 < box->bounds.x0)
            {
                g_5168ac.wallBounds.x1 = box->bounds.x0 + g_5168ac.cellX;
                g_5168ac.wallBounds.x0 = box->bounds.x1 + g_5168ac.cellX;
            }
            else
            {
                g_5168ac.wallBounds.x0 = box->bounds.x0 + g_5168ac.cellX;
                g_5168ac.wallBounds.x1 = box->bounds.x1 + g_5168ac.cellX;
            }
            if (box->bounds.y1 < box->bounds.y0)
            {
                g_5168ac.wallBounds.y1 = box->bounds.y0 + g_5168ac.cellY;
                g_5168ac.wallBounds.y0 = box->bounds.y1 + g_5168ac.cellY;
            }
            else
            {
                g_5168ac.wallBounds.y0 = box->bounds.y0 + g_5168ac.cellY;
                g_5168ac.wallBounds.y1 = box->bounds.y1 + g_5168ac.cellY;
            }
            if ((g_5168ac.wallBounds.x1 == g_5168ac.pathBounds.x0
                    || g_5168ac.wallBounds.x0 == g_5168ac.pathBounds.x1)
                && g_5168ac.wallBounds.y1 != g_5168ac.wallBounds.y0
                && g_5168ac.wallBounds.y0 < g_5168ac.pathBounds.y1
                && g_5168ac.wallBounds.y1 > g_5168ac.pathBounds.y0)
            {
                if (g_5168ac.wallBounds.x1 == g_5168ac.pathBounds.x0)
                {
                    side = 3;
                    distance = g_5168ac.startX - g_5168ac.pathBounds.x0;
                }
                else
                {
                    side = 1;
                    distance = g_5168ac.pathBounds.x1 - g_5168ac.startX;
                }
                if (g_5168ac.wallBounds.y0 < g_5168ac.startY)
                {
                    if (g_5168ac.wallBounds.y1 < g_5168ac.startY)
                    {
                        distance += g_5168ac.startY - g_5168ac.wallBounds.y1;
                    }
                }
                else
                {
                    distance += g_5168ac.wallBounds.y0 - g_5168ac.startY;
                }
            }
            else if ((g_5168ac.wallBounds.y1 == g_5168ac.pathBounds.y0
                    || g_5168ac.wallBounds.y0 == g_5168ac.pathBounds.y1)
                && g_5168ac.wallBounds.x1 != g_5168ac.wallBounds.x0
                && g_5168ac.wallBounds.x0 < g_5168ac.pathBounds.x1
                && g_5168ac.wallBounds.x1 > g_5168ac.pathBounds.x0)
            {
                if (g_5168ac.wallBounds.y1 == g_5168ac.pathBounds.y0)
                {
                    side = 0;
                    distance = g_5168ac.startY - g_5168ac.pathBounds.y0;
                }
                else
                {
                    side = 2;
                    distance = g_5168ac.pathBounds.y1 - g_5168ac.startY;
                }
                if (g_5168ac.wallBounds.x0 < g_5168ac.startX)
                {
                    if (g_5168ac.wallBounds.x1 < g_5168ac.startX)
                    {
                        distance += g_5168ac.startX - g_5168ac.wallBounds.x1;
                    }
                }
                else
                {
                    distance += g_5168ac.wallBounds.x0 - g_5168ac.startX;
                }
            }
            distance = abs(distance);
            if (g_5168ac.exitDistance > distance)
            {
                g_5168ac.exitDistance = distance;
                g_51687c.nearestBox = box;
                g_5168ac.exitSide = side;
            }
        }
        box++;
    }
}

// FUNCTION: 0x004033c0
s32 sub_4033c0(void)
{
    s16 row, firstRow, firstColumn;
    s16 rows, columns, column;

    g_5168ac.startX = ((g_5168ac.path.x0 >> 7) & 0x3f) + CELL_SIZE;
    g_5168ac.startY = ((g_5168ac.path.y0 >> 7) & 0x3f) + CELL_SIZE;
    firstColumn = g_5168ac.insideCell % g_51687c.map->width;
    firstRow = g_5168ac.insideCell / g_51687c.map->width;
    rows = columns = 3;
    firstRow--;
    if (firstRow < 0)
    {
        rows = 2;
        g_5168ac.startY -= CELL_SIZE;
        firstRow = 0;
    }
    if (g_51687c.map->height - 2 < firstRow)
    {
        rows--;
    }
    firstColumn--;
    if (firstColumn < 0)
    {
        columns = 2;
        g_5168ac.startX -= CELL_SIZE;
        firstColumn = 0;
    }
    if (g_51687c.map->width - 2 < firstColumn)
    {
        columns--;
    }
    g_51687c.cell = g_51687c.map->width * firstRow + firstColumn;
    g_5168ac.exitDistance = FAR_AWAY;
    g_5168ac.cellY = 0;
    for (row = rows; row; row--)
    {
        g_5168ac.cellX = 0;
        for (column = columns; column; column--)
        {
            sub_403580();
            g_51687c.cell++;
            g_5168ac.cellX += CELL_SIZE;
        }
        g_51687c.cell += g_51687c.map->width - columns;
        g_5168ac.cellY += CELL_SIZE;
    }
    if (g_5168ac.exitDistance == FAR_AWAY)
    {
        return 0;
    }
    if (g_51687c.nearestBox->bounds.x1 == g_51687c.nearestBox->bounds.x0)
    {
        g_5168ac.turnAngle = g_46c214[g_5168ac.exitSide & 1];
        return 1;
    }
    if (g_51687c.nearestBox->bounds.y1 != g_51687c.nearestBox->bounds.y0)
    {
        g_5168ac.turnAngle = g_46c210[g_5168ac.exitSide >> 1];
        return 1;
    }
    g_5168ac.insideBox = g_51687c.nearestBox;
    return sub_402eb0();
}

// FUNCTION: 0x00403580
void sub_403580(void)
{
    collisionLine_t *box;
    s16 count;
    s32 x, y, side;

    box = g_51687c.map->cells[g_51687c.cell];
    for (count = g_51687c.map->counts[g_51687c.cell]; count; count--)
    {
        if (box->kind & KIND_SIDE)
        {
            y = ((box->bounds.y1 + box->bounds.y0) >> 1) + g_5168ac.cellY;
            side = 3;
            x = ((box->bounds.x1 + box->bounds.x0) >> 1) - g_5168ac.startX + g_5168ac.cellX;
            if (x < 0)
            {
                x = -x;
                side = 2;
            }
            y -= g_5168ac.startY;
            if (y < 0)
            {
                y = -y;
                side = 1;
            }
            if (y > x)
            {
                x = y;
            }
            if (g_5168ac.exitDistance > x)
            {
                g_5168ac.exitDistance = x;
                g_51687c.nearestBox = box;
                g_5168ac.exitSide = side;
            }
        }
        box++;
    }
}

// FUNCTION: 0x00403650
void sub_403650(void)
{
    g_51687c.isStuck = 1;
    g_51687c.hasHit = g_51687c.isInside = 0;
}

// FUNCTION: 0x00403670
void sub_403670(s32 *x)
{
    s32 cells;

    cells = (-*x >> 13) + 1;
    g_5168ac.column -= cells;
    cells <<= 5;
    g_5168ac.originX -= cells;
    cells <<= 8;
    g_5168ac.path.x1 += cells;
    g_5168ac.path.x0 += cells;
}

// FUNCTION: 0x004036b0
void sub_4036b0(s32 *y)
{
    s32 cells;

    cells = (-*y >> 13) + 1;
    g_5168ac.row -= cells;
    cells <<= 5;
    g_5168ac.originY -= cells;
    cells <<= 8;
    g_5168ac.path.y1 += cells;
    g_5168ac.path.y0 += cells;
}

// FUNCTION: 0x004036f0
s32 sub_4036f0(void)
{
    g_5168ac.crossingX = g_5168ac.pathBounds.x0;
    sub_402b90(&g_5168ac.wall);
    if (g_5168ac.solidSide == 0x40)
    {
        if (g_5168ac.path.y0 < g_5168ac.crossingY)
        {
            g_5168ac.insideBox = g_51687c.box;
            g_5168ac.insideCell = g_51687c.cell;
            g_51687c.isInside = 1;
            return 0;
        }
    }
    else if (g_5168ac.path.y0 > g_5168ac.crossingY)
    {
        g_5168ac.insideBox = g_51687c.box;
        g_5168ac.insideCell = g_51687c.cell;
        g_51687c.isInside = 1;
        return 0;
    }
    if (g_5168ac.pathBounds.y0 <= g_5168ac.crossingY
        && g_5168ac.pathBounds.y1 >= g_5168ac.crossingY)
    {
        return 1;
    }
    return 0;
}

// STUB: 0x00403790
sheet_t *sub_403790(u8 *data)
{
    sheet_t *sheet;
    object_t *object;
    char *out;
    s32 sheetTiles, columns, rows, column, row, i, j;
    u16 sheetCount, sheetNumber, model, unk, kind, spawnCount;
    u16 directionMapCount, viewCount, surfaceMapCount;
    u8 value, b1, b2;
    s16 first, last, otherFirst, otherLast;
    s32 swapped;
    s16 tempFirst, tempLast;
    s16 skipped, skipped2;
    s16 viewX, viewY;

    sheetTiles = 0;
    READ_STRING(g_4d3700);
    READ_STRING(g_504f60);
    READ_S16(viewX);
    READ_S16(viewY);
    if (g_race.unk_3d0 == -1)
    {
        g_race.unk_3d0 = viewX;
    }
    if (g_race.unk_3d4 == -1)
    {
        g_race.unk_3d4 = viewY;
    }
    g_race.unk_118 = 1;
    if (*data == 0)
    {
        g_race.unk_118 = 0;
    }
    data++;
    READ_S16(sheetCount);
    for (sheetNumber = 0; sheetNumber < sheetCount; sheetNumber++)
    {
        sheet = sub_4559d0();
        READ_S16(sheet->id);
        READ_STRING(g_47b5d8);
        READ_SVECTOR(sheet->position);
        READ_SVECTOR(sheet->rotation);
        READ_S16(sheet->columns);
        READ_S16(sheet->rows);
        READ_S16(sheet->tileWidth);
        READ_S16(sheet->tileHeight);
        columns = sheet->columns;
        rows = sheet->rows;
        sheetTiles += rows * columns;
        sheet->tiles = sub_455940(columns, rows);
        for (column = 0; column < columns; column++)
        {
            for (row = 0; row < rows; row++)
            {
                READ_S16(sheet->tiles[column * rows + row].sprite);
                READ_S16(sheet->tiles[column * rows + row].height);
            }
        }
        READ_S16(sheet->hasRoad);
        READ_S16(sheet->hasCornerHeights);
        READ_S16(sheet->uneven);
        READ_S16(sheet->unk_ac);
        READ_U8(b2);
        sheet->unk_c0 = b2;
        READ_S16(sheet->depthBias);
        sheet->unk_c8 = 0;
        if (g_levelData.number == 2 && sheet->id == 109)
        {
            sheet->depthBias = -20;
        }
        if (g_levelData.number == 12 && sheet->id == 303)
        {
            sheet->depthBias = 30;
        }
        if (g_levelData.number == 14 && sheet->id == 302)
        {
            sheet->depthBias = -60;
        }
        if (g_levelData.number == 15 && sheet->id == 303)
        {
            sheet->depthBias = 0;
        }
        if (g_levelData.number == 16 && sheet->id == 302)
        {
            sheet->depthBias = -20;
        }
        if (g_levelData.number == 17 && sheet->id == 311)
        {
            sheet->depthBias = 1;
        }
        if (g_levelData.number == 21 && sheet->id == 201)
        {
            sheet->depthBias = 10;
        }
        if (g_levelData.number == 23 && sheet->id == 201)
        {
            sheet->depthBias = 20;
        }
        if (g_levelData.number == 23 && sheet->id == 202)
        {
            sheet->depthBias = -20;
        }
        if (g_levelData.number == 23 && sheet->id == 203)
        {
            sheet->depthBias = -100;
        }
        if (g_levelData.number == 24 && sheet->id == 202)
        {
            sheet->depthBias = -30;
        }
        if (g_levelData.number == 24 && sheet->id == 206)
        {
            sheet->depthBias = -30;
        }
        if (g_levelData.number == 25 && sheet->id == 202)
        {
            sheet->depthBias = -30;
        }
        if (g_levelData.number == 35 && (sheet->id == 226 || sheet->id == 227))
        {
            sheet->depthBias = 100;
        }
        if (g_levelData.number == 71 && sheet->id == 211)
        {
            sheet->depthBias = -30;
        }
        if (sheetNumber == 0)
        {
            sheet->hasCornerHeights = 1;
        }
        sheet->unk_aa = 1;
        if (g_levelData.number == 11 && sheet->id == 310)
        {
            sheet->unk_aa = 0;
        }
        if (g_levelData.number == 12 && sheet->id == 310)
        {
            sheet->unk_aa = 0;
        }
        if (g_levelData.number == 12 && sheet->id == 309)
        {
            sheet->unk_aa = 0;
        }
        if (g_levelData.number == 13 && sheet->id == 313)
        {
            sheet->unk_aa = 0;
        }
        if (g_levelData.number == 14 && sheet->id == 307)
        {
            sheet->unk_aa = 0;
        }
        if (g_levelData.number == 15 && sheet->id == 308)
        {
            sheet->unk_aa = 0;
        }
        if (g_levelData.number == 16 && sheet->id == 302)
        {
            sheet->unk_aa = 0;
        }
        if (sheet->hasRoad == 1)
        {
            sheet->road = sub_444730(columns, rows);
            for (column = 0; column < columns; column++)
            {
                for (row = 0; row < rows; row++)
                {
                    READ_S16(sheet->road[column * rows + row].directionMap);
                    READ_U8(sheet->road[column * rows + row].ground);
                    READ_U8(sheet->road[column * rows + row].unk_7);
                    READ_U8(sheet->road[column * rows + row].rotation);
                    READ_U8(value);
                    sheet->road[column * rows + row].progress = value;
                    READ_U8(b1);
                    sheet->road[column * rows + row].surfaceMap = b1;
                    sheet->road[column * rows + row].respawn = *data++;
                }
            }
        }
        READ_S16(sheet->objectCount);
        for (i = 0; i < sheet->objectCount; i++)
        {
            READ_SVECTOR(g_47b5d0);
            READ_SVECTOR(g_47b5c8);
            READ_S16(model);
            if (model == 0x24 && g_516878)
            {
                g_47b5c8.vz -= 75;
                READ_S16(skipped);
                READ_S16(unk);
                sub_43f830(&g_47b5c8, sheet, unk);
            }
            else
            {
                object = sub_41cb00(model, &g_47b5d0, &g_47b5c8, sheet);
                READ_U8(object->castsShadow);
                READ_U8(object->collides);
                READ_S16(object->depthBias);
                if (g_levelData.number == 64)
                {
                    if (model == 0x17)
                    {
                        object->depthBias = 10;
                    }
                    if (model == 0x18)
                    {
                        object->depthBias = 15;
                    }
                    if (model == 0xc && g_47b5c8.vx == 2847)
                    {
                        object->depthBias = 30;
                    }
                }
                if (g_levelData.number == 71)
                {
                    if (model == 0x34 && object->position.vx == 3326)
                    {
                        object->unk_6c = 0;
                    }
                    if (model == 0x33 && object->position.vz == -1)
                    {
                        object->unk_6c = 0;
                    }
                }
                if (g_levelData.number == 11)
                {
                    if (model == 0x34)
                    {
                        object->depthBias = -100;
                    }
                    if (model == 0x33)
                    {
                        object->depthBias = -100;
                    }
                }
                if (g_levelData.number == 15 && model == 0x14)
                {
                    object->depthBias -= 30;
                }
                if (g_levelData.number == 17 && model == 0x24)
                {
                    object->depthBias = 10;
                }
                if (g_levelData.number == 25 && model == 0x17)
                {
                    object->depthBias = -40;
                }
                if (g_levelData.number == 2 && (model == 0x11 || model == 0x12))
                {
                    object->depthBias = 10;
                }
                if (g_levelData.number == 21 && model == 0x1f)
                {
                    object->depthBias = -10;
                }
                if ((model == 0x34 || model == 0x2c) && g_race.track / 10 == 3)
                {
                    object->unk_70 = 0;
                }
                else
                {
                    object->unk_70 = 1;
                }
                if (g_race.track == 75 && model == 5)
                {
                    object->unk_74 = 500;
                }
                else if (g_race.track / 10 == 7 && model == 0x24)
                {
                    object->unk_74 = 250;
                }
                else if (g_race.track == 34 && model == 0x25)
                {
                    object->unk_74 = 340;
                }
                else if (g_race.track / 10 == 3 && model == 0x13)
                {
                    object->unk_74 = 500;
                }
                else
                {
                    object->unk_74 = 100;
                }
            }
        }
        READ_S16(spawnCount);
        for (i = 0; i < spawnCount; i++)
        {
            READ_S16(kind);
            READ_S16(skipped2);
            READ_SVECTOR(g_47b5c8);
            sub_40cfa0(kind, &g_47b5c8, sheet);
        }
    }

    READ_S16(g_race.unk_1a8);
    for (i = 0; i < g_race.unk_1a8; i++)
    {
        READ_U8(value);
        if (i >= MAX_CHECKPOINTS)
        {
            exit(1);
        }
        g_5207e0[i].first = value;
        READ_U8(value);
        g_5207e0[i].last = value;
    }
    for (i = 0; i < g_race.unk_1a8 - 1; i++)
    {
        for (j = i + 1; j < g_race.unk_1a8; j++)
        {
            otherFirst = g_5207e0[j].first;
            first = g_5207e0[i].first;
            last = g_5207e0[i].last;
            otherLast = g_5207e0[j].last;
            if ((first >= otherFirst && first <= otherLast)
                || (last >= otherFirst && last <= otherLast)
                || (otherFirst >= first && otherFirst <= last)
                || (otherLast >= first && otherLast <= last))
            {
                exit(1);
            }
        }
    }
    do
    {
        swapped = 0;
        for (i = 0; i < g_race.unk_1a8 - 1; i++)
        {
            if (g_5207e0[i + 1].first < g_5207e0[i].first)
            {
                tempFirst = g_5207e0[i].first;
                g_5207e0[i].first = g_5207e0[i + 1].first;
                g_5207e0[i + 1].first = tempFirst;
                tempLast = g_5207e0[i].last;
                g_5207e0[i].last = g_5207e0[i + 1].last;
                g_5207e0[i + 1].last = tempLast;
                swapped = 1;
            }
        }
    } while (swapped);
    g_5207e0[g_race.unk_1a8].first = CHECKPOINTS_END;
    g_5207e0[g_race.unk_1a8].last = CHECKPOINTS_END;
    g_race.unk_1a8++;

    READ_S16(directionMapCount);
    for (i = 0; i < directionMapCount; i++)
    {
        if (i >= 200)
        {
            exit(1);
        }
        for (j = 0; j < 64; j++)
        {
            READ_U8(g_directionMaps[i][0][j]);
        }
    }

    READ_S16(viewCount);
    for (i = 0; i < viewCount; i++)
    {
        if (i >= MAX_VIEWS)
        {
            exit(1);
        }
        READ_S16(g_4d1040[i].heading);
        READ_S16(g_4d1040[i].distance);
        READ_S16(g_4d1040[i].height);
    }
    g_race.unk_1d0 = g_4d1040[START_VIEW].heading = 0x200;
    g_4d1040[START_VIEW].distance = 400;
    g_4d1040[START_VIEW].height = 700;

    READ_S16(surfaceMapCount);
    for (i = 0; i < surfaceMapCount; i++)
    {
        if (i >= 220)
        {
            exit(1);
        }
        for (j = 0; j < 64; j++)
        {
            READ_U8(g_surfaceMaps[i][0][j]);
        }
    }
    if (g_race.track == 25)
    {
        sub_41ca10();
    }
    return sheet;                   /* BUG: undefined if there are no sheets */
}

// FUNCTION: 0x00404300
s32 sub_404300(s32 player)
{
    if (g_game->mode == 4 && !g_netActive)
    {
        return g_game->unk_71;
    }
    if (g_game->unk_65[1] && g_race.unk_e8 == 0 && g_game->mode && g_game->gameType != 7)
    {
        g_game->unk_71 = 14;
        return 14;
    }
    switch (g_game->gameType)
    {
    case 7:
    case 11:
        return g_game->unk_76[player];
    default:
        g_game->unk_71 = g_46c248[player][g_race.track];
        return g_game->unk_71;
    }
}

// FUNCTION: 0x004043a0
void sub_4043a0(void)
{
    s32 count, i;
    s32 *textures[40];
    s32 unk[40];

    count = 2;
    if (g_game->gameType == 7)
    {
        count = g_game->playerCount;
    }
    for (i = 0; i < count; i++)
    {
        g_539d80[i] = sub_404300(i);
    }
    sub_413eb0();
    for (i = 0; i < g_race.carCount; i++)
    {
        sub_413f50(g_game->players[i].team);
    }
    if (g_race.track == 15)
    {
        sub_413f50(g_game->players[0].team + 1);
    }
    sub_413f60();
    for (i = 0; i < g_race.carCount; i++)
    {
        sub_414630(g_game->players[i].team, g_game->players[i].controller);
    }
    if (g_race.track == 15)
    {
        sub_414630(g_game->players[0].team + 1, g_game->players[0].controller);
    }
    for (i = 0; i < count; i++)
    {
        sub_4148f0(i, 1);
    }
    sub_413f10(textures, unk);
    sub_444570(textures, unk);
    for (i = 0; i < g_race.carCount; i++)
    {
        sub_444640(i, g_game->players[i].team);
    }
    sub_414980();
}

// FUNCTION: 0x00404500
void sub_404500(s32 car)
{
    g_539d80[0] = car;
    sub_413eb0();
    sub_413f50(0);
    sub_413f60();
    sub_414630(0, g_game->players[0].controller);
    sub_414c20();
    sub_414980();
}

// FUNCTION: 0x00404540
void sub_404540(floatVector_t *vector, floatVector_t *out)
{
    float scale;

    scale = 1.0 / sqrt(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
    out->x = vector->x * scale;
    out->y = vector->y * scale;
    out->z = vector->z * scale;
}

// FUNCTION: 0x00404580
void sub_404580(model_t *model)
{
    if (model->vertices)
    {
        model->vertices = (SVECTOR *)((s32)model->vertices + (s32)model);
    }
    if (model->polygons)
    {
        model->polygons = (poly_t *)((s32)model->polygons + (s32)model);
    }
    if (model->unk_18)
    {
        model->unk_18 = (void *)((s32)model->unk_18 + (s32)model);
    }
    if (model->unk_1c)
    {
        model->unk_1c = (void *)((s32)model->unk_1c + (s32)model);
    }
}

// FUNCTION: 0x004045c0
void sub_4045c0(void)
{
    model_t *model;
    s32 i;
    poly_t *face;

    if (g_4734c8 && g_levelData.models[0])
    {
        model = g_levelData.models[0];
        face = model->polygons;
        for (i = 0; i < model->polygonCount; i++)
        {
            face->corners[0].texture = (face->corners[0].texture & 0xff00) | 0x4a;
            face = (poly_t *)((u8 *)face + face->size);
        }
    }
}

// FUNCTION: 0x00404610
void sub_404610(s32 number)
{
    model_t *model;
    floatVector_t *normal;
    poly_t *face;
    floatVector_t edge0, edge1, cross;
    s32 vertex0, vertex1, vertex2;
    s32 vertex, i, corner;

    if (g_4734c8 && g_levelData.models[number])
    {
        model = g_levelData.models[number];
        if (g_levelData.normals[number])
        {
            free(g_levelData.normals[number]);
            g_levelData.normals[number] = 0;
        }
        g_levelData.normals[number] = malloc(model->vertexCount * sizeof(floatVector_t));
        memset(g_levelData.normals[number], 0, model->vertexCount * sizeof(floatVector_t));
        normal = g_levelData.normals[number];
        for (vertex = 0; vertex < model->vertexCount; vertex++)
        {
            face = model->polygons;
            for (i = 0; i < model->polygonCount; i++)
            {
                for (corner = 0; corner < face->cornerCount; corner++)
                {
                    if ((s16)face->corners[corner].vertex == vertex)
                    {
                        vertex0 = face->corners[0].vertex;
                        vertex1 = face->corners[1].vertex;
                        vertex2 = face->corners[2].vertex;
                        edge0.x = (float)model->vertices[vertex1].vx
                            - (float)model->vertices[vertex0].vx;
                        edge0.y = (float)model->vertices[vertex1].vy
                            - (float)model->vertices[vertex0].vy;
                        edge0.z = (float)model->vertices[vertex1].vz
                            - (float)model->vertices[vertex0].vz;
                        edge1.x = (float)model->vertices[vertex2].vx
                            - (float)model->vertices[vertex0].vx;
                        edge1.y = (float)model->vertices[vertex2].vy
                            - (float)model->vertices[vertex0].vy;
                        edge1.z = (float)model->vertices[vertex2].vz
                            - (float)model->vertices[vertex0].vz;
                        cross.x = edge1.y * edge0.z - edge1.z * edge0.y;
                        cross.y = edge1.z * edge0.x - edge1.x * edge0.z;
                        cross.z = edge1.x * edge0.y - edge1.y * edge0.x;
                        sub_404540(&cross, &cross);
                        normal->x += cross.x;
                        normal->y += cross.y;
                        normal->z += cross.z;
                        break;
                    }
                }
                face = (poly_t *)((u8 *)face + face->size);
            }
            sub_404540(normal, normal);
            normal++;
        }
    }
}

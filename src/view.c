/* view.c -- sheets, the flat pieces that a track is built from: set-up and drawing */

#include "view.h"
#include "directx.h"
#include "game.h"
#include "gamemath.h"
#include "loader.h"
#include "raster.h"
#include "results.h"

// GLOBAL: 0x00473258
s32 g_473258 = 0;
// GLOBAL: 0x0047325c
s32 g_47325c = 0;
// GLOBAL: 0x00473260
s32 g_473260 = 0;
// GLOBAL: 0x00473264
s32 g_473264 = 0;
// GLOBAL: 0x00473268
s32 g_473268 = 0;
// GLOBAL: 0x0047326c
s32 g_47326c = 0;
// GLOBAL: 0x00473270
s32 g_473270 = 0;
// GLOBAL: 0x00473274
s32 g_473274 = 0;
// GLOBAL: 0x00473278
s32 g_473278 = 0;
// GLOBAL: 0x0047327c
s32 g_47327c = 0;
// GLOBAL: 0x00473280
s32 g_473280 = 0;

// GLOBAL: 0x00543ad8
s32 g_543ad8;

// GLOBAL: 0x004cd340
SVECTOR g_tileCorners[4];
// GLOBAL: 0x004cd388
point_t *g_leftEdge[10];
// GLOBAL: 0x004cd3b0
point_t *g_rightEdge[10];
// GLOBAL: 0x004cd3d8
s32 g_isCorner[10];
// GLOBAL: 0x00520970
sheet_t g_sheetPool[MAX_SHEETS];

#define MIN(a, b)   ((a) < (b) ? (a) : (b))
#define MAX(a, b)   ((a) > (b) ? (a) : (b))

// FUNCTION: 0x00455a30
void InitSheet(sheet_t *sheet)
{
    SVECTOR angle;
    MATRIX  m;
    s32     lightAngle, x0, x1, y0, y1;

    angle.vx = sheet->rotation.vx;
    angle.vy = 0;
    angle.vz = 0;
    RotMatrix(&angle, &sheet->unk_38);
    angle.vx = 0;
    angle.vy = sheet->rotation.vy;
    angle.vz = 0;
    RotMatrix(&angle, &m);
    MulMatrix2(&m, &sheet->unk_38);
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = sheet->rotation.vz;
    RotMatrix(&angle, &m);
    MulMatrix2(&m, &sheet->unk_38);

    angle.vx = -sheet->rotation.vx;
    angle.vy = -sheet->rotation.vy;
    angle.vz = -sheet->rotation.vz;
    RotMatrix(&angle, &sheet->matrix);
    sheet->matrix.t[0] = sheet->position.vx;
    sheet->matrix.t[1] = sheet->position.vy;
    sheet->matrix.t[2] = sheet->position.vz;

    if (sheet->uneven)
    {
        sheet->corners[3].vx = sheet->corners[1].vx = (sheet->columns - 1) * sheet->tileWidth - 1;
        sheet->corners[2].vy = sheet->corners[3].vy = (sheet->rows - 1) * sheet->tileHeight - 1;
        sheet->visibleColumns = sheet->columns - 1;
        sheet->visibleRows = sheet->rows - 1;
    }
    else
    {
        sheet->corners[3].vx = sheet->corners[1].vx = sheet->columns * sheet->tileWidth - 1;
        sheet->corners[2].vy = sheet->corners[3].vy = sheet->rows * sheet->tileHeight - 1;
        sheet->visibleColumns = sheet->columns;
        sheet->visibleRows = sheet->rows;
    }
    sheet->corners[2].vx = sheet->corners[1].vy = sheet->corners[0].vy = sheet->corners[0].vx = 0;
    sheet->corners[2].vz = sheet->corners[3].vz = sheet->corners[1].vz = sheet->corners[0].vz = 0;

    if (sheet->rotation.vx == 0 && sheet->rotation.vy == 0 && sheet->rotation.vz == 0)
    {
        if (g_race.minX > sheet->position.vx)
        {
            g_race.minX = sheet->position.vx;
        }
        if (g_race.minY > sheet->position.vy)
        {
            g_race.minY = sheet->position.vy;
        }
        if (g_race.maxX < sheet->position.vx + sheet->corners[1].vx)
        {
            g_race.maxX = sheet->position.vx + sheet->corners[1].vx;
        }
        if (g_race.maxY < sheet->position.vy + sheet->corners[3].vy)
        {
            /* BUG: means g_race.maxY */
            g_race.minY = sheet->position.vy + sheet->corners[3].vy;
        }
    }

    if (sheet->rotation.vx == 0 && sheet->rotation.vy == 0)
    {
        sheet->unk_b4 = 1;
    }
    else
    {
        sheet->unk_b4 = 0;
    }
    sheet->unk_bc = 0;
    switch (g_race.track)
    {
    case 31:
        if (sheet->id == 204)
        {
            sheet->unk_bc = 1;
        }
        break;
    case 33:
        if (sheet->id == 217)
        {
            sheet->unk_bc = 1;
        }
        break;
    }

    if (sub_455e10(sheet) && g_race.track != 31 && g_race.track != 33)
    {
        sheet->unk_b8 = 0;
    }
    else
    {
        sheet->unk_b8 = sheet->unk_b4;
    }

    if (sheet->hasRoad)
    {
        if (sheet->uneven)
        {
            sub_455f70(sheet);
        }
        sheet->unk_88 = sub_456320(sheet, 2048);
        sheet->unk_8c = sub_456320(sheet, 1024);
        if (g_race.unk_3d4 == 1024 && sheet->rotation.vx == 0 && sheet->rotation.vy == 0)
        {
            sheet->unk_90 = 0;
            sheet->unk_94 = 0;
            return;
        }
        lightAngle = sheet->rotation.vz + g_race.unk_3d0 - 3072;
        x0 = ArcTan(Cos(lightAngle), Tan(g_race.unk_3d4));
        y0 = ArcTan(Cos(lightAngle - 1024), Tan(g_race.unk_3d4));
        x1 = ArcTan(4096, sheet->unk_88);
        y1 = ArcTan(4096, sheet->unk_8c);
        sheet->unk_90 = 4096 * 4096 / Tan(x0 - x1);
        sheet->unk_94 = 4096 * 4096 / Tan(y0 - y1);
    }
}

// FUNCTION: 0x00455dc0
void sub_455dc0(sheet_t *sheet)
{
    SVECTOR position = {0, 0, 0};   /* never used, but the original's frame has it */
    MATRIX  m;

    sub_41c470();
    sub_44a7c0(&g_race.unk_2f8, &m);
    MulMatrix(&m, &sheet->matrix);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
}

// FUNCTION: 0x00455e10
s32 sub_455e10(sheet_t *sheet)
{
    s32     x, y;
    s32     found = 0;
    SVECTOR normal = {0, 0, -4096};
    tile_t *tiles = sheet->tiles;

    sub_455dc0(sheet);
    for (y = 0; y < sheet->rows; y++)
    {
        for (x = 0; x < sheet->columns; x++)
        {
            if (tiles[x * sheet->rows + y].sprite == g_levelData.marks->unk_50)
            {
                found = 1;
            }
        }
    }
    if (sheet->unk_aa)
    {
        sub_41bae0(&normal, 128, 128, 128, sheet->unk_cc[0]);
        sub_41bae0(&normal, 128, 128, 128, sheet->unk_cc[1]);
        sub_41bae0(&normal, 128, 128, 128, sheet->unk_cc[2]);
        sub_41bae0(&normal, 128, 128, 128, sheet->unk_cc[3]);
    }
    else
    {
        sheet->unk_cc[3][0] = sheet->unk_cc[2][0] =
            sheet->unk_cc[1][0] = sheet->unk_cc[0][0] = -1;
        sheet->unk_cc[3][1] = sheet->unk_cc[2][1] =
            sheet->unk_cc[1][1] = sheet->unk_cc[0][1] = 0;
    }
    return found;
}

// FUNCTION: 0x00455f70
void sub_455f70(sheet_t *sheet)
{
    tile_t *tiles, *tile;
    s32     x, y;

    tiles = sheet->tiles;
    for (y = 0; y < sheet->rows; y++)
    {
        for (x = 0; x < sheet->columns; x++)
        {
            tile = &tiles[x * sheet->rows + y];
            tile->angleX0 = ((tiles[(x + 1) * sheet->rows + y].height - tile->height) << 12)
                / sheet->tileWidth;
            tile->angleX1 = ((tiles[(x + 1) * sheet->rows + y + 1].height
                - tiles[x * sheet->rows + y + 1].height) << 12) / sheet->tileWidth;
            tile->angleY0 = ((tiles[x * sheet->rows + y + 1].height - tile->height) << 12)
                / sheet->tileHeight;
            tile->angleY1 = ((tiles[(x + 1) * sheet->rows + y + 1].height
                - tiles[(x + 1) * sheet->rows + y].height) << 12) / sheet->tileHeight;
            tile->angleX0 = -ArcTan(4096, tile->angleX0);
            tile->angleX1 = -ArcTan(4096, tile->angleX1);
            tile->angleY0 = ArcTan(4096, tile->angleY0);
            tile->angleY1 = ArcTan(4096, tile->angleY1);
        }
    }
}

// FUNCTION: 0x004560f0
void MoveSheets(void)
{
    sheet_t *sheet;

    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
    {
        sheet->position.vx += sheet->movement.vx;
        sheet->position.vy += sheet->movement.vy;
        sheet->position.vz += sheet->movement.vz;
    }
}

// FUNCTION: 0x00456120
void sub_456120(MATRIX *view)
{
    sheet_t *sheet;
    s32      done;

    done = 0;
    sub_42b300();
    g_race.unk_214 = 0;
    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
    {
        sheet->matrix.t[0] = sheet->position.vx;
        sheet->matrix.t[1] = sheet->position.vy;
        sheet->matrix.t[2] = sheet->position.vz;
        if (sheet->unk_bc)
        {
            sheet->unk_b0 = 1;
        }
        else
        {
            sheet->unk_b0 = !done;
        }
        if (sheet->unk_ac && !done)
        {
            done = sub_42bad0(view, sheet);
        }
    }
}

// FUNCTION: 0x004561a0
void SortSheets(void)
{
    sheet_t *sheets[35];
    s32      depths[35];
    sheet_t *sheet, *otherSheet;
    s32      count, i, swapped, depth;

    count = 0;
    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
    {
        sheets[count] = sheet;
        depths[count] = GetSheetDepth(sheet);
        count++;
    }
    do
    {
        swapped = 0;
        for (i = 0; i < count - 1; i++)
        {
            if (depths[i + 1] < depths[i])
            {
                depth = depths[i];
                depths[i] = depths[i + 1];
                depths[i + 1] = depth;
                otherSheet = sheets[i];
                sheets[i] = sheets[i + 1];
                sheets[i + 1] = otherSheet;
                swapped = 1;
            }
        }
    } while (swapped);
    g_race.sheets = sheets[0];
    for (i = 0; i < count - 1; i++)
    {
        sheets[i]->next = sheets[i + 1];
    }
    sheets[count - 1]->next = 0;
}

// FUNCTION: 0x00456270
s32 GetSheetDepth(sheet_t *sheet)
{
    SVECTOR angle, centre;
    MATRIX  m;
    VECTOR  out;

    angle.vx = -sheet->rotation.vx;
    angle.vy = -sheet->rotation.vy;
    angle.vz = -sheet->rotation.vz;
    RotMatrix(&angle, &m);
    m.t[0] = sheet->position.vx;
    m.t[1] = sheet->position.vy;
    m.t[2] = sheet->position.vz;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    centre.vx = (sheet->corners[0].vx + sheet->corners[1].vx) / 2;
    centre.vy = (sheet->corners[0].vy + sheet->corners[2].vy) / 2;
    centre.vz = 0;
    sub_4491c0(&centre, &g_5445a0, &out);
    return out.vz;
}

// FUNCTION: 0x00456320
s32 sub_456320(sheet_t *sheet, s32 angle)
{
    s32 pitch, tangent, slope, direction, divisor;

    if (sheet->rotation.vy == 0)
    {
        pitch = sheet->rotation.vx;
        direction = (-1024 - angle) & 4095;
        slope = ArcTan(0, Tan(pitch)) - 1024;
        divisor = Cos(slope);
        return Cos(slope - direction) * Tan(pitch) / divisor;
    }
    pitch = sheet->rotation.vx;
    tangent = Tan(sheet->rotation.vy);
    slope = ArcTan(Tan(pitch) * Cos(pitch) / 4096, tangent) - 1024;
    divisor = Cos(sheet->rotation.vx) * Cos(slope) / 4096;
    if (divisor == 0)
    {
        divisor = 1;
    }
    return Cos(slope - angle) * Tan(sheet->rotation.vy) / divisor;
}

// FUNCTION: 0x00456420
s32 GetSlope(point_t *a, point_t *b)
{
    if (b->y == a->y)
    {
        return 1;
    }
    return ((a->x - b->x) << 12) / (a->y - b->y);
}

// FUNCTION: 0x00456450
void sub_456450(void)
{
    image_t *from, *to;
    s16       x, y;

    if (g_levelData.marks->unk_14 != -1)
    {
        from = &g_levelData.images[g_levelData.marks->unk_10];
        to = &g_levelData.images[g_levelData.marks->unk_14];
        for (y = 0; y < 4; y++)
        {
            for (x = 0; x < 4; x++)
            {
                to[x + y * 4].flags.all = from->flags.all;
                to[x + y * 4].size.w = 33;
                to[x + y * 4].size.h = 33;
                to[x + y * 4].u = x * 32;
                to[x + y * 4].v = y * 32;
            }
        }
    }
}

// FUNCTION: 0x004564e0
void sub_4564e0(camera_t *camera)
{
    image_t *sprites;
    s32       x, y;

    g_473258 += sub_4297b0(g_473260 - camera->targetX, g_race.unk_210 * 5, &g_473274) + 128;
    g_47325c += sub_4297b0(g_473264 - camera->targetY, g_race.unk_210 * 5, &g_473278) + 128;
    if (camera->z)
    {
        g_473268 += (camera->z - g_473270) * g_473268 / camera->z;
        g_47326c += (camera->z - g_473270) * g_47326c / camera->z;
    }
    g_473258 += sub_4297b0(camera->x - g_473268, g_race.unk_210 * 3, &g_47327c);
    g_47325c += sub_4297b0(camera->y - g_47326c, g_race.unk_210 * 3, &g_473280);
    g_473258 %= 128;
    g_47325c %= 128;
    g_473260 = camera->targetX;
    g_473264 = camera->targetY;
    g_473268 = camera->x;
    g_47326c = camera->y;
    g_473270 = camera->z;

    sprites = &g_levelData.images[g_levelData.marks->unk_14];
    for (y = 0; y < 4; y++)
    {
        for (x = 0; x < 4; x++)
        {
            sprites[x + y * 4].u = x * 32 + g_473258;
            sprites[x + y * 4].v = y * 32 + g_47325c;
        }
    }
}

// STUB: 0x004566b0
void DrawSheet(point_t *points, s32 count, sheet_t *sheet)
{
    s32      tileWidth = sheet->tileWidth;
    s32      tileHeight = sheet->tileHeight;
    s32      leftIndex = 1;
    s32      rightIndex = 1;
    s32      isFirst = 1;
    s32      i, j, same, low, high, lowY, highY, lowX, highX;
    s32      leftCount, rightCount, slope, leftSlope, rightSlope;
    s32      row, column, firstColumn, lastColumn;
    point_t *swapped, *leftNext, *rightNext;
    point_t  left, right;
    tile_t  *tiles, *tile;

    g_543ad8++;
    if (g_levelData.number == 15 && sheet->id == 303)
    {
        g_depthBias = sheet->depthBias * 4 + 1120;
    }
    else
    {
        g_depthBias = sheet->depthBias * 4 + 1520;
    }

    /* Of three or more points in a vertical line, keep only the two ends */
    for (i = 0; i < count; i++)
    {
        g_isCorner[i] = 1;
    }
    same = 0;
    for (i = 0; i < count - 2 && same < 3; i++)
    {
        same = 0;
        for (j = i + 1; j < count; j++)
        {
            if (points[j].x == points[i].x)
            {
                same++;
            }
        }
        if (same > 2)
        {
            lowY = highY = points[i].y;
            low = high = i;
            for (j = i + 1; j < count; j++)
            {
                if (points[j].x == points[i].x)
                {
                    if (lowY > points[j].y)
                    {
                        lowY = points[j].y;
                        low = j;
                    }
                    if (highY < points[j].y)
                    {
                        highY = points[j].y;
                        high = j;
                    }
                }
            }
            for (j = i; j < count; j++)
            {
                if (points[j].x == points[i].x && high != j && low != j)
                {
                    g_isCorner[j] = 0;
                }
            }
        }
    }

    lowY = 100000000;
    highY = -100000000;
    lowX = 100000000;
    highX = -100000000;
    for (i = 0; i < count; i++)
    {
        if (g_isCorner[i])
        {
            if (lowY > points[i].y)
            {
                lowY = points[i].y;
                low = i;
            }
            else if (lowY == points[i].y && lowX > points[i].x)
            {
                lowX = points[i].x;
                low = i;
            }
            if (highY < points[i].y)
            {
                highY = points[i].y;
                high = i;
            }
            else if (highY == points[i].y && highX < points[i].x)
            {
                highX = points[i].x;
                high = i;
            }
        }
    }

    /* Sort the other points into the left and the right edge of the shape */
    leftCount = 1;
    rightCount = 1;
    g_leftEdge[0] = &points[low];
    g_rightEdge[0] = &points[low];
    slope = GetSlope(&points[low], &points[high]);
    for (i = 0; i < count; i++)
    {
        if (g_isCorner[i] && low != i && high != i)
        {
            if (points[low].x + (points[i].y - points[low].y) * slope / 4096 > points[i].x)
            {
                g_leftEdge[leftCount++] = &points[i];
            }
            else
            {
                g_rightEdge[rightCount++] = &points[i];
            }
        }
    }
    if (leftCount > 2)
    {
        if (leftCount == 3)
        {
            if (g_leftEdge[1]->y > g_leftEdge[2]->y)
            {
                swapped = g_leftEdge[1];
                g_leftEdge[1] = g_leftEdge[2];
                g_leftEdge[2] = swapped;
            }
        }
        else
        {
            do
            {
                swapped = 0;
                for (i = 1; i < leftCount - 1; i++)
                {
                    if (g_leftEdge[i + 1]->y < g_leftEdge[i]->y
                        || (g_leftEdge[i + 1]->y == g_leftEdge[i]->y
                            && g_leftEdge[i + 1]->x < g_leftEdge[i]->x))
                    {
                        swapped = g_leftEdge[i];
                        g_leftEdge[i] = g_leftEdge[i + 1];
                        g_leftEdge[i + 1] = swapped;
                    }
                }
            } while (swapped);
        }
    }
    if (rightCount > 2)
    {
        if (rightCount == 3)
        {
            if (g_rightEdge[1]->y > g_rightEdge[2]->y)
            {
                swapped = g_rightEdge[1];
                g_rightEdge[1] = g_rightEdge[2];
                g_rightEdge[2] = swapped;
            }
        }
        else
        {
            do
            {
                swapped = 0;
                for (i = 1; i < rightCount - 1; i++)
                {
                    if (g_rightEdge[i + 1]->y < g_rightEdge[i]->y
                        || (g_rightEdge[i + 1]->y == g_rightEdge[i]->y
                            && g_rightEdge[i + 1]->x < g_rightEdge[i]->x))
                    {
                        swapped = g_rightEdge[i];
                        g_rightEdge[i] = g_rightEdge[i + 1];
                        g_rightEdge[i + 1] = swapped;
                    }
                }
            } while (swapped);
        }
    }
    g_leftEdge[leftCount++] = &points[high];
    g_rightEdge[rightCount++] = &points[high];

    /* Go down both edges and draw the tiles between them, row by row */
    left.x = g_leftEdge[0]->x;
    left.y = g_leftEdge[0]->y;
    leftNext = g_leftEdge[1];
    leftSlope = GetSlope(leftNext, &left);
    right.x = g_rightEdge[0]->x;
    right.y = g_rightEdge[0]->y;
    rightNext = g_rightEdge[1];
    rightSlope = GetSlope(rightNext, &right);
    row = left.y / tileHeight;
    tiles = sheet->tiles;
    while (leftIndex < leftCount)
    {
        firstColumn = left.x / tileWidth;
        while (leftNext->y / tileHeight == row && leftIndex < leftCount)
        {
            left.x = leftNext->x;
            left.y = leftNext->y;
            firstColumn = MIN(left.x / tileWidth, firstColumn);
            leftIndex++;
            if (leftIndex < leftCount)
            {
                leftNext = g_leftEdge[leftIndex];
                leftSlope = GetSlope(leftNext, &left);
            }
        }
        if (leftIndex < leftCount)
        {
            left.x += ((row + 1) * tileHeight - left.y) * leftSlope / 4096;
            left.y = (row + 1) * tileHeight;
            firstColumn = MIN(left.x / tileWidth, firstColumn);
        }

        lastColumn = right.x / tileWidth;
        while (rightNext->y / tileHeight == row && rightIndex < rightCount)
        {
            right.x = rightNext->x;
            right.y = rightNext->y;
            lastColumn = MAX(right.x / tileWidth, lastColumn);
            rightIndex++;
            if (rightIndex < rightCount)
            {
                rightNext = g_rightEdge[rightIndex];
                rightSlope = GetSlope(rightNext, &right);
            }
        }
        if (rightIndex < rightCount)
        {
            right.x += ((row + 1) * tileHeight - right.y) * rightSlope / 4096;
            right.y = (row + 1) * tileHeight;
            lastColumn = MAX(right.x / tileWidth, lastColumn);
        }

        if (g_levelData.marks->unk_14 != -1 && !g_race.unk_210)
        {
            g_race.unk_210 = 2;
            sub_4564e0(&g_race.camera);
        }
        if (row >= 0 && row < sheet->rows)
        {
            g_tileCorners[0].vy = row * tileHeight;
            g_tileCorners[1].vy = row * tileHeight;
            g_tileCorners[2].vy = (row + 1) * tileHeight;
            g_tileCorners[3].vy = (row + 1) * tileHeight;
            for (column = firstColumn; column <= lastColumn; column++)
            {
                if (column >= 0 && column < sheet->columns)
                {
                    if (isFirst)
                    {
                        g_tileCorners[0].vx = column * tileWidth;
                        g_tileCorners[0].vz = 0;
                        g_tileCorners[1].vx = (column + 1) * tileWidth;
                        g_tileCorners[1].vz = 0;
                        g_tileCorners[2].vx = (column + 1) * tileWidth;
                        g_tileCorners[2].vz = 0;
                        g_tileCorners[3].vx = column * tileWidth;
                        g_tileCorners[3].vz = 0;
                        if (sub_456fc0(g_tileCorners))
                        {
                            return;
                        }
                        isFirst = 0;
                    }
                    tile = &tiles[column * sheet->rows + row];
                    if (tile->sprite != g_levelData.marks->unk_50)
                    {
                        g_tileCorners[0].vx = column * tileWidth;
                        g_tileCorners[1].vx = (column + 1) * tileWidth;
                        g_tileCorners[2].vx = (column + 1) * tileWidth;
                        g_tileCorners[3].vx = column * tileWidth;
                        switch (sheet->hasCornerHeights)
                        {
                        case 0:
                            g_tileCorners[0].vz = 0;
                            g_tileCorners[1].vz = 0;
                            g_tileCorners[2].vz = 0;
                            g_tileCorners[3].vz = 0;
                            sub_457030(g_tileCorners, tile->sprite, tileWidth, sheet->unk_cc);
                            break;
                        case 1:
                            g_tileCorners[0].vz = tile->height;
                            g_tileCorners[1].vz = tiles[(column + 1) * sheet->rows + row].height;
                            g_tileCorners[2].vz =
                                tiles[(column + 1) * sheet->rows + row + 1].height;
                            g_tileCorners[3].vz = tile[1].height;
                            sub_457030(g_tileCorners, tile->sprite, tileWidth, sheet->unk_cc);
                            break;
                        }
                    }
                }
            }
        }
        row++;
    }
    g_race.unk_210 = 0;
}

// FUNCTION: 0x00456fc0
s32 sub_456fc0(SVECTOR *corners)
{
    s32 i;

    for (i = 0; i < 3; i++)
    {
        RotTransPers(&corners[i], &g_5445a0, &g_7ad8c0[i].pos, &g_7ad8c0[i].z);
    }
    return (g_7ad8c0[2].pos.y - g_7ad8c0[0].pos.y) * (g_7ad8c0[0].pos.x - g_7ad8c0[1].pos.x)
        + (g_7ad8c0[0].pos.y - g_7ad8c0[1].pos.y) * (g_7ad8c0[0].pos.x - g_7ad8c0[2].pos.x) > 0;
}

// FUNCTION: 0x00457030
void sub_457030(SVECTOR *corners, s32 sprite, s32 size, s32 *shades)
{
    poly_t face;
    s32    right, bottom, left, top;
    s32    flags;
    u8    *data;
    s32    i;

    flags = 0;
    for (i = 0; i < 4; i++)
    {
        flags += RotTransPers(&corners[i], &g_5445a0, &g_7ad8c0[i].pos, &g_7ad8c0[i].z);
    }

    data = (u8 *)&g_levelData.images[sprite];
    face.corners[0].texture = *(u16 *)data;
    data += 4;
    left = *data++;
    left <<= 16;
    top = *data++;
    top <<= 16;
    right = *data++;
    right--;
    right <<= 16;
    bottom = *data;
    bottom--;
    bottom <<= 16;

    face.corners[0].u = left;
    face.corners[0].v = top;
    face.corners[4].u = left;
    face.corners[4].v = top;
    right += left;
    face.corners[1].u = right;
    face.corners[1].v = top;
    face.corners[2].u = right;
    bottom += top;
    face.corners[2].v = bottom;
    face.corners[3].u = left;
    face.corners[3].v = bottom;
    face.corners[0].vertex = 0;
    face.corners[4].vertex = 0;
    face.cornerCount = 4;
    face.corners[1].vertex = 1;
    face.corners[2].vertex = 2;
    face.corners[3].vertex = 3;

    if (g_4734c8)
    {
        face.corners[0].u = left + 0x8000;
        face.corners[0].v = top + 0x8000;
        face.corners[4].u = left + 0x8000;
        face.corners[4].v = top + 0x8000;
        face.corners[1].u = right - 0x8000;
        face.corners[1].v = top + 0x8000;
        face.corners[2].u = right - 0x8000;
        face.corners[2].v = bottom - 0x8000;
        face.corners[3].u = left + 0x8000;
        face.corners[3].v = bottom - 0x8000;
        sub_443590(&face, g_7ad8c0, shades);
    }
    else
    {
        sub_40ad00(&face);
    }
}

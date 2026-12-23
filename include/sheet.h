/* sheet.h -- the flat sheets of tiles that make up a track */

#ifndef SHEET_H
#define SHEET_H

#include "geometry.h"

/* A track is built from flat sheets of tiles placed in space: the table, its sides, the floor.
   docs/ASSET_FORMATS.md describes the SHET chunk these are loaded from. */

#define MAX_SHEETS      35
#define SHEET_TILES     6000    /* tiles, and road tiles, shared by all sheets */

typedef struct
{
    u16         sprite;             /* 0x00 */
    s16         height;             /* 0x02 */
    s16         unk_4[4];           /* 0x04 */
    s16         angleY0;            /* 0x0c slopes of an uneven tile's edges: along y */
    s16         angleX0;            /* 0x0e and x from this corner, */
    s16         angleY1;            /* 0x10 and along y and x */
    s16         angleX1;            /* 0x12 to the opposite corner */
} tile_t;                           /* 0x14 */

typedef struct
{
    u16         directionMap;       /* 0x00 which way to drive in each 8 x 8 square */
    u16         surfaceMap;         /* 0x02 what each square is made of */
    u16         progress;           /* 0x04 position round the lap */
    u8          ground;             /* 0x06 */
    u8          unk_7;              /* 0x07 */
    u8          rotation;           /* 0x08 */
    u8          respawn;            /* 0x09 square to put a car back on: x << 4 | y */
} roadTile_t;                       /* 0x0a */

typedef struct sheet_s
{
    SVECTOR     position;           /* 0x00 */
    SVECTOR     rotation;           /* 0x08 */
    SVECTOR     movement;           /* 0x10 added to position by MoveSheets */
    SVECTOR     corners[4];         /* 0x18 */
    MATRIX      unk_38;             /* 0x38 rotation from world to sheet */
    MATRIX      matrix;             /* 0x58 from sheet to world */
    s32         columns;            /* 0x78 */
    s32         rows;               /* 0x7c */
    s32         tileWidth;          /* 0x80 */
    s32         tileHeight;         /* 0x84 */
    s32         unk_88;             /* 0x88 */
    s32         unk_8c;             /* 0x8c */
    s32         unk_90;             /* 0x90 */
    s32         unk_94;             /* 0x94 */
    tile_t      *tiles;             /* 0x98 [column * rows + row] */
    roadTile_t  *road;              /* 0x9c the same order; only if hasRoad */
    s32         unk_a0;             /* 0xa0 */
    s16         hasRoad;            /* 0xa4 */
    u16         hasCornerHeights;   /* 0xa6 */
    s16         uneven;             /* 0xa8 */
    s16         unk_aa;             /* 0xaa */
    s16         unk_ac;             /* 0xac */
    s16         unk_ae;             /* 0xae */
    s32         unk_b0;             /* 0xb0 */
    s32         unk_b4;             /* 0xb4 1 if the sheet is level */
    s32         unk_b8;             /* 0xb8 */
    s32         unk_bc;             /* 0xbc */
    s16         unk_c0;             /* 0xc0 */
    s16         depthBias;          /* 0xc2 */
    u16         objectCount;        /* 0xc4 */
    u16         id;                 /* 0xc6 */
    s32         unk_c8;             /* 0xc8 */
    s32         unk_cc[4][2];       /* 0xcc from sub_41bae0; colours, probably */
    struct sheet_s *next;           /* 0xec */
    s32         visibleColumns;     /* 0xf0 columns, or one less if uneven (name is a guess) */
    s32         visibleRows;        /* 0xf4 */
} sheet_t;                          /* 0xf8 */

/* One tile of one sheet */
typedef struct
{
    sheet_t     *sheet;             /* 0x00 */
    s16         column;             /* 0x04 */
    s16         row;                /* 0x06 */
    roadTile_t  *road;              /* 0x08 */
} tileRef_t;                        /* 0x0c */

/* What sub_4118e0 finds below a point */
typedef struct
{
    s32         z;                  /* 0x00 */
    s16         x;                  /* 0x04 position on the sheet */
    s16         y;                  /* 0x06 */
    s16         unk_8;              /* 0x08 */
    s16         unk_a;              /* 0x0a */
    s16         tileX;              /* 0x0c position in the tile */
    s16         tileY;              /* 0x0e */
    s32         unk_10;             /* 0x10 */
    sheet_t     *sheet;             /* 0x14 */
    tile_t      *tile;              /* 0x18 */
    roadTile_t  *road;              /* 0x1c */
    s16         triangle;           /* 0x20 1 for the half of the tile at its origin */
    s16         slopeX;             /* 0x22 */
    s16         slopeY;             /* 0x24 */
    s16         surface;            /* 0x26 1 road, 7 water, 8 hole */
} groundHit_t;                      /* 0x28 */

extern tile_t g_sheetTiles[SHEET_TILES];        // 0x004d5d50
extern s8 g_directionMaps[200][8][8];           // 0x00509830
extern sheet_t g_sheetPool[MAX_SHEETS];         // 0x00520970
extern roadTile_t g_roadTiles[SHEET_TILES];     // 0x005240a0
extern s8 g_surfaceMaps[220][8][8];             // 0x00532b00

#endif

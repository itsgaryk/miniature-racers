/* ground.h -- collision of cars and characters with the outlines of tracks and objects */

#ifndef GROUND_H
#define GROUND_H

#include "sndevent.h"
#include "raceflow.h"
#include "geometry.h"
#include "car.h"
#include "object.h"
#include "types.h"

/* The ways that something can move along or bounce off a surface, by collisionBox_t.kind */
#define KIND_SURFACE    0x1f        /* surface: index into g_46c188 */
#define KIND_FLIPPED    0x20        /* the edge runs from the top right to the bottom left */
#define KIND_SIDE       0xc0        /* side that is solid; 0 for a wall that is solid on both */

/* A wall: the diagonal of a box, in 1/64ths of a cell */
typedef struct
{
    u8 x0, y0, x1, y1;
    u8 kind;
    u8 unk_05;
    s16 slope;                      /* 256 = 45 degrees */
    s16 angle;
} collisionBox_t;

/* Walls sorted into the cells of a grid. A cell is 32 units wide. */
typedef struct
{
    s16 width, height;              /* cells */
    s16 centreX, centreY;
    collisionBox_t **cells;
    s32 scale;
    s32 inverseScale;
    u8 *counts;                     /* boxes in each cell */
} collisionMap_t;

/* A line, or a movement, in 1/256ths of a unit from the corner of the current cell */
typedef struct
{
    s32 x0, y0;
    s32 x1, y1;
} line_t;

/* The sides of an upright box. x1 and y1 are the larger ones. */
typedef struct
{
    s16 x1, x0;
    s16 y1, y0;
} bounds_t;

/* The state of the test, in two parts. The original code reads these from memory again after each
 * store, as the compiler does for members but not for separate globals. Only a split before
 * position makes sub_401e50 and sub_402bf0 exact. */
typedef struct
{
    collisionMap_t *map;
    s16 escapes;                    /* steps out of a wall so far */
    s16 bounces;                    /* since the last nudge */
    s16 unk_08;
    s16 unk_0a;
    s32 isInside;                   /* started on the solid side of a wall */
    s32 hasHit;
    s32 isStuck;                    /* found no way out of a wall */
    collisionBox_t *ignoredBox;     /* the wall that the path starts on */
    collisionBox_t *box;            /* being tested */
    collisionBox_t *nearestBox;
    s32 unk_24;
    s32 cell;                       /* being tested */
    s32 nearestCell;
} collisionTest_t;

typedef struct
{
    VECTOR position;
    s32 unk_POS;
    s16 originX, originY;           /* corner of the current cell */
    s16 column, row;                /* current cell */
    line_t path;                    /* movement in this frame */
    line_t wall;                    /* being tested */
    SVECTOR velocity;
    s32 crossingX, crossingY;       /* where the path meets the wall */
    s32 nearestX, nearestY;         /* the nearest of those */
    bounds_t pathBounds;
    bounds_t wallBounds;
    s16 pathSlope, wallSlope;       /* 256 = 45 degrees */
    s16 pathSteepness, wallSteepness;
    s16 unk_68;                     /* bounces, never reset */
    s16 solidSide;                  /* KIND_SIDE part of the wall */
    s16 surface;
    s16 unk_6e;
    collisionBox_t *insideBox;      /* the wall to get out of */
    collisionBox_t *tiedBox;        /* a wall as near as the nearest */
    s32 insideCell;
    s32 tiedCell;
    s16 turns;                      /* small turns made to break a tie */
    s16 material;
    s16 wallAngle;
    s16 heading;                    /* angle of the velocity */
    u16 turnAngle;                  /* angle to turn the path by */
    s16 speed;
    s16 speedAlong;                 /* along the wall */
    s16 speedInto;                  /* into the wall */
    s16 isBackward;                 /* moves against the direction of the wall */
    s16 isBehind;                   /* moves in from the back of the wall */
    s16 unk_94;                     /* one of the last two, not both */
    s16 speedAcross;                /* speedAlong as a spin */
    s16 spin;
    s16 exitDistance;               /* to the nearest open side */
    s16 exitSide;                   /* index into g_46c208 */
    s16 cellX, cellY;               /* corner of the cell being tested */
    s16 startX, startY;             /* the start of the path, in box units */
    s16 hitSurface;
    s16 hitSpeed;
    s16 hasHitAny;
    s16 hasHitObject;               /* the same, for the current object */
    s16 pushX, pushY;               /* push away from the wall */
} collisionPath_t;

/* Provisional: a movable obstacle, 0x90 bytes */
typedef struct obstacle_s
{
    s32 unk_00;
    s16 x, y, z;
    s16 unk_0a;
    struct obstacle_s *next;
} obstacle_t;

/* Provisional: a character on foot */
typedef struct
{
    s32 x, y;
    s32 unk_08;
    VECTOR position;
    s32 unk_POS;
    s32 unk_1c[2];
    s16 velocityX, velocityY;
    s16 unk_28;
    s16 unk_2a;
    s32 unk_2c[2];
    sheet_t *sheet;
} walker_t;

void sub_401000(void);
void sub_401090(s32 collisionMap, MATRIX *toObject, MATRIX *toWorld);
void sub_401280(car_t *car);
void sub_401360(car_t *car);
void sub_401600(VECTOR *position, s32 loudness, s32 player);
void sub_401730(walker_t *walker);
s32 sub_401bd0(void);
void sub_401c80(void);
void sub_401d50(void);
void sub_401dc0(void);
s32 sub_401e00(void);
s32 sub_401e50(void);
s32 sub_401ee0(void);
s32 sub_401f80(void);
s32 sub_401fc0(void);
void sub_402000(collisionBox_t *box);
void sub_4020c0(void);
void sub_4021b0(void);
s32 sub_402210(void);
void sub_402450(void);
void sub_402560(void);
void sub_4026c0(void);
void sub_4026d0(void);
void sub_402790(void);
void sub_4028b0(void);
void sub_402a80(void);
void sub_402ae0(s32 angle);
void sub_402b30(s32 angle);
s32 sub_402b80(s32 x, s32 y);
void sub_402b90(line_t *line);
s32 sub_402bf0(void);
s32 sub_402da0(void);
s32 sub_402dc0(void);
void sub_402df0(void);

extern s16 g_46c030;                /* scrape sounds until a surface may make its other sound */
extern u8 g_46c038[8][21];          /* sound of each surface, by kind of track */
extern u8 g_46c0e0[8][21];          /* how it is played: 1 now and then, more is another sound */
extern s16 g_46c188[40];            /* material of each surface */
extern s16 g_46c1d8[8];             /* how much each material scrapes */
extern s16 g_46c1e8[8];             /* how much each material grips */
extern s16 g_46c1f8[8];             /* shift for the speed that the grip costs */
extern VECTOR g_47b590;
extern VECTOR g_47b5a0;
extern SVECTOR g_47b5b0;
extern SVECTOR g_47b5b8;
extern collisionMap_t g_50ca30[];
extern obstacle_t *g_516870;
extern collisionTest_t g_51687c;
extern collisionPath_t g_5168ac;
extern object_t *g_516960;    /* last object that was hit */
extern MATRIX g_516964;             /* the same pair for obstacles */
extern MATRIX g_516984;
extern s32 g_5169a4;

#endif

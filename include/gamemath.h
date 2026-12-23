/* gamemath.h -- trigonometry, moving track parts, visible windows */

#ifndef GAMEMATH_H
#define GAMEMATH_H

#include "race.h"
#include "raceflow.h"
#include "effect.h"
#include "geometry.h"
#include "loader.h"
#include "sheet.h"
#include "types.h"

typedef struct
{
    s32 x, y, z;
} point_t;

/* One side of a window */
typedef struct
{
    s32 unk_0;                      /* 0x00 done with */
    s32 unk_4;                      /* 0x04 no corner of a sheet lies beyond it */
    DVECTOR points[5];              /* 0x08 corners of a sheet beyond it */
    u16 count;                      /* 0x1c */
    s16 unk_1e;                     /* 0x1e */
} windowSide_t;                     /* 0x20 */

/* A rectangle of the screen in which sheets can still be seen. The nearest sheets are drawn first,
   and what they cover is taken away. */
typedef struct window_s
{
    s16 x0, y0, x1, y1;             /* 0x00 */
    s16 width, height;              /* 0x08 */
    windowSide_t sides[4];          /* 0x0c top, right, bottom, left */
    struct window_s *next;          /* 0x8c */
} window_t;                         /* 0x90 */

/* Movements of track parts. Two can run at a time. */
typedef struct
{
    s32 frame[2];                   /* frames since it began */
    s32 length[2];                  /* length in frames */
    s32 kind[2];
} movements_t;

s32 Sin(s32 angle);                                         // 0x00429550
s32 Cos(s32 angle);                                         // 0x004295b0
s32 Tan(s32 angle);                                         // 0x00429610
s32 ArcTan(s32 x, s32 y);                                   // 0x00429670
s32 SquareRoot(s32 value);                                  // 0x00429710
s32 sub_429750(s32 value);
s32 SumOfSquares(s32 a, s32 b);                             // 0x00429760
void sub_429770(void);
s16 sub_4297b0(s32 value, s32 divisor, s32 *remainder);
void sub_4297e0(void);
void sub_429990(s32 kind);
void sub_429a80(void);
void sub_429a90(effect_t *effect);
void sub_429b10(effect_t *effect);
void sub_429b90(effect_t *effect);
void sub_429c10(void);
void sub_429fa0(void);
void sub_42a210(void);
void sub_42a2d0(void);
void sub_42a850(void);
void sub_42a9c0(void);
void sub_42aaf0(void);
void sub_42ab70(void);
void sub_42aca0(void);
void sub_42ad50(void);
void sub_42ae00(void);
void sub_42af90(void);
void sub_42b0c0(void);
void sub_42b130(void);
void sub_42b1a0(void);
void sub_42b1d0(void);
void sub_42b260(u16 track);
void sub_42b2f0(void);
void sub_42b300(void);
void sub_42b440(EVECTOR **corners, s16 count, window_t *window);
void sub_42b560(window_t *windows);
void sub_42b5a0(EVECTOR **corners, s16 count, window_t *window);
void sub_42b6e0(DVECTOR *point, windowSide_t *side);
s16 sub_42b710(window_t *window, s16 side);
s16 sub_42b760(window_t *window, s16 side);
s16 sub_42b7b0(window_t *window, s16 side);
s16 sub_42b800(window_t *window, s16 side);
void sub_42b850(window_t *window, window_t *out, s16 side);
void sub_42b990(window_t *window, window_t *out, s16 side);
s32 sub_42bad0(MATRIX *camera, sheet_t *sheet);
void sub_42bde0(MATRIX *matrix, MATRIX *out, window_t *window);
void sub_42bec0(window_t *windows);
s32 sub_42bef0(MATRIX *matrix, sheet_t *sheet);

extern u16 g_46ebc0[1028];          /* sines of 0 to 90 degrees */
extern u16 g_46f3c8[1028];          /* tangents of 0 to 90 degrees */
extern u16 g_46fbd0[512];           /* square roots of 0 to 511, times 16 */
extern EVECTOR g_47b8b0[24];
extern MATRIX g_47bc70;             /* from a sheet to the current window */
extern MATRIX g_47bc90;             /* from a sheet to the camera */
extern EVECTOR *g_47bcb0[30];
extern point_t g_47bd28[30];      /* the length is a guess */
extern effect_t *g_516048;
extern object_t *g_51604c;
extern object_t *g_516050;
extern model_t *g_516054[2];         /* models with moving parts */
extern movements_t g_51605c;
extern window_t g_536200[10];
extern SVECTOR g_590d30[20];        /* where the vertices in g_590dd0 were at first */
extern SVECTOR *g_590dd0[40];       /* vertices that move */

s32 sub_429550(s32 angle);
s32 sub_4295b0(s32 angle);
s32 sub_429670(s32 y, s32 x);           /* arctangent */

#endif

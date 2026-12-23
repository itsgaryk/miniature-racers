/* geometry.h -- vectors, matrices, projection */

#ifndef GEOMETRY_H
#define GEOMETRY_H

#include "types.h"

#define ONE     4096        /* 1.0 in the 20.12 fixed-point format */

/*
 * These follow the PlayStation SDK's libgte: same members, same layout, and the functions below
 * do what the libgte functions of the same name do. The source is a PlayStation port, so the
 * names are very likely the original ones, but the executable does not contain them.
 */
typedef struct
{
    s16 vx, vy, vz;
    s16 pad;                /* pad: libgte's name */
} SVECTOR;

typedef struct
{
    s32 vx, vy, vz;
} VECTOR;

typedef struct
{
    s16 m[3][3];            /* rotation, 4096 = 1.0 */
    s32 t[3];               /* translation */
} MATRIX;

/* A projected point. sub_449250 writes both halves at once. */
typedef struct
{
    s16         x;                  /* 0x0 */
    s16         y;                  /* 0x2 */
} screenPoint_t;                    /* 0x4 */

typedef struct light_s
{
    VECTOR      direction;          /* 0x00 */
    s16         r;                  /* 0x0c 4096 = full */
    s16         g;                  /* 0x0e */
    s16         b;                  /* 0x10 */
    s32         unk_14;             /* 0x14 */
    struct light_s *next;           /* 0x18 */
} light_t;                          /* 0x1c */

void sub_448cd0(light_t *light);                            /* clear */
void sub_448cf0(light_t *light);                            /* add to the list of lights */
void sub_448d10(light_t *light, s16 x, s16 y);              /* direction from two angles */
void sub_448da0(light_t *light, u8 r, u8 g, u8 b);          /* colour */
s32 sub_448f40(s32 value);                                  /* square root */
void sub_448f80(s32 x, s32 y);                              /* projection centre */
void sub_448f90(s32 distance);                              /* projection distance */
void SetRotMatrix(MATRIX *m);                               // 0x00448fa0
void SetTransMatrix(MATRIX *m);                             // 0x00448fe0
void PopMatrix(void);                                       // 0x00449020
void PushMatrix(void);                                      // 0x00449060
void ApplyMatrix(SVECTOR *v, MATRIX *m, VECTOR *out);       // 0x004490a0
void ApplyMatrixSV(SVECTOR *v, MATRIX *m, SVECTOR *out);    // 0x00449130
void sub_4491c0(SVECTOR *v, MATRIX *m, VECTOR *out);        /* rotate and translate */
s32 sub_449250(SVECTOR *in, MATRIX *m, screenPoint_t *out, s32 *z);
s32 sub_449410(SVECTOR *v, MATRIX *m, s32 radius);          /* depth, or less than 0 if not in view */
s32 sub_449510(s32 y, s32 x);                               /* arctangent */
void sub_4495b0(SVECTOR *rotation, MATRIX *m);              // 0x004495b0
void sub_449870(MATRIX *m, VECTOR *scale);                   // 0x00449870
void sub_449cd0(MATRIX *a, MATRIX *b, MATRIX *out);         // 0x00449cd0

extern MATRIX g_4734f8;             /* view matrix */
extern MATRIX g_5445a0;             /* current matrix */
extern MATRIX g_5445d0[20];         /* saved by PushMatrix */
extern s32 g_471fd8;                /* number of saved matrices */

void sub_448e50(s32 arg);
void sub_44a7c0(MATRIX *in, MATRIX *out);

void sub_448df0(s32 r, s32 g, s32 b);

#endif

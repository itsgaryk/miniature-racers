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

void sub_448ad0(void);
void sub_448b30(void);
int sub_448c30(void);
void sub_448da0(SVECTOR *v, u8 r, u8 g, u8 b);
void sub_448f80(s32 x, s32 y);                              /* projection centre */
void sub_448f90(s32 distance);                              /* projection distance */
void SetRotMatrix(MATRIX *m);                               // 0x00448fa0
void SetTransMatrix(MATRIX *m);                             // 0x00448fe0
void PopMatrix(void);                                       // 0x00449020
void PushMatrix(void);                                      // 0x00449060
void ApplyMatrix(SVECTOR *v, MATRIX *m, VECTOR *out);       // 0x004490a0
void ApplyMatrixSV(SVECTOR *v, MATRIX *m, SVECTOR *out);    // 0x00449130
void sub_4491c0(SVECTOR *v, MATRIX *m, VECTOR *out);        /* rotate and translate */
s32 sub_449410(SVECTOR *v, MATRIX *m, s32 radius);          /* depth, or less than 0 if not in view */
void sub_4495b0(SVECTOR *rotation, MATRIX *m);              // 0x004495b0
void sub_449870(MATRIX *m, VECTOR *scale);                  /* scale the matrix */
void sub_449cd0(MATRIX *a, MATRIX *b, MATRIX *out);         // 0x00449cd0
void sub_44a7c0(MATRIX *source, MATRIX *m);                 /* copy the rotation */

extern MATRIX g_4734f8;             /* view matrix */
extern MATRIX g_5445a0;             /* current matrix */
extern MATRIX g_5445d0[20];         /* saved by PushMatrix */
extern s32 g_471fd8;                /* number of saved matrices */

#endif

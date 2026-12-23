/* geometry.h -- vectors, matrices, projection, lights */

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
    s32 vx, vy, vz;         /* libgte's fourth member has no room in stack frames here */
} VECTOR;

/* libgte macros */
#define setVector(v, x, y, z) \
    ((v)->vx = (x), (v)->vy = (y), (v)->vz = (z))
#define copyVector(v0, v1) \
    ((v0)->vx = (v1)->vx, (v0)->vy = (v1)->vy, (v0)->vz = (v1)->vz)

/* Three coordinates without the padding of SVECTOR, as in network messages */
typedef struct
{
    s16 x, y, z;
} shortVec_t;                       /* 0x6 */

typedef struct
{
    s16 vx, vy;
} DVECTOR;

typedef struct
{
    s16 m[3][3];            /* rotation, 4096 = 1.0 */
    s32 t[3];               /* translation */
} MATRIX;

/* A projected point. RotTransPers writes both halves at once. */
typedef struct
{
    s16         x;                  /* 0x0 */
    s16         y;                  /* 0x2 */
} screenPoint_t;                    /* 0x4 */

/* A corner of a polygon that is being clipped */
typedef struct
{
    SVECTOR v;
    VECTOR sxyz;            /* 0x08 in screen coordinates */
    DVECTOR sxy;            /* 0x14 on the screen */
    s32 chx, chy;           /* 0x18 half the width and height of the view at this depth */
} EVECTOR;

/* A directional light, probably */
typedef struct light_s
{
    VECTOR direction;       /* 0x00 */
    s16 red, green, blue;   /* 0x0c 4096 = full */
    s32 unk_14;             /* 0x14 */
    struct light_s *next;   /* 0x18 */
} light_t;

void sub_448990(u32 buttons);
void sub_448ad0(void);
void sub_448b30(void);
s32 sub_448c30(void);
s32 sub_448c40(void);
void sub_448cd0(light_t *light);
void sub_448cf0(light_t *light);
void sub_448d10(light_t *light, s16 heading, s16 height);
void sub_448da0(light_t *light, u8 red, u8 green, u8 blue);
void sub_448df0(u8 red, u8 green, u8 blue);
void sub_448e50(void);
s32 sub_448ee0(u32 value);                                  /* leading zero bits */
s32 SquareRoot12(u32 value);                                // 0x00448f40
void SetGeomOffset(s32 x, s32 y);                           // 0x00448f80
void SetGeomScreen(s32 h);                                  // 0x00448f90
void SetRotMatrix(MATRIX *m);                               // 0x00448fa0
void SetTransMatrix(MATRIX *m);                             // 0x00448fe0
void SetLightMatrix(MATRIX *m);                             // 0x00449000
void SetColorMatrix(MATRIX *m);                             // 0x00449010
void PopMatrix(void);                                       // 0x00449020
void PushMatrix(void);                                      // 0x00449060
void ApplyMatrix(SVECTOR *v, MATRIX *m, VECTOR *out);       // 0x004490a0
void ApplyMatrixSV(SVECTOR *v, MATRIX *m, SVECTOR *out);    // 0x00449130
void sub_4491c0(SVECTOR *v, MATRIX *m, VECTOR *out);        /* rotate and translate */
s32 RotTransPers(SVECTOR *v, MATRIX *m, void *sxy, s32 *sz);    // 0x00449250
s32 sub_449330(SVECTOR *v, MATRIX *m, s32 *sxy, s32 *sz);   /* RotTransPers without the offset */
s32 sub_449410(SVECTOR *v, MATRIX *m, s32 radius);          /* 0 if a ball is out of view */
void TransMatrix(MATRIX *m, VECTOR *v);                     // 0x004494f0
s32 ratan2(s32 y, s32 x);                                   // 0x00449510
MATRIX *RotMatrix(SVECTOR *rotation, MATRIX *m);            // 0x004495b0
MATRIX *RotMatrixZ(s32 angle, MATRIX *m);                   // 0x00449760
MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);              // 0x00449870
MATRIX *MulMatrix(MATRIX *a, MATRIX *b);                    // 0x00449940 a = a * b
MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);                   // 0x00449b00 b = a * b
MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *out);      // 0x00449cd0
void InitClip(EVECTOR *work, s32 width, s32 height, s32 h, s32 nearZ, s32 farZ);    // 0x00449eb0
s32 Clip4F(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, EVECTOR **out);  // 0x00449f30
s32 sub_449fa0(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, EVECTOR **out);
s32 sub_44a070(s32 count, EVECTOR **corners);
void sub_44a6e0(EVECTOR *a, EVECTOR *b, EVECTOR *out, s32 part, s32 whole);
void LoadAverageShort12(SVECTOR *a, SVECTOR *b, s32 partA, s32 partB, SVECTOR *out);  // 0x0044a750
void sub_44a7c0(MATRIX *from, MATRIX *to);                  /* copies the rotation only */
void sub_44a7f0(s32 red, s32 green, s32 blue);

extern u32 g_471df8[3][8];          /* button sequences */
extern s32 g_471e58;                /* buttons of the sequence pressed so far */
extern s32 g_471e5c;                /* sequence being entered, or -1 */
extern u32 g_471e60;                /* buttons in the last frame */
extern VECTOR g_471e78;             /* no translation */
extern MATRIX g_471e90;             /* light directions */
extern MATRIX g_471eb0;             /* light colours */
extern light_t *g_471ed0;
extern u8 g_471ed8[256];            /* leading zero bits of a byte */
extern s32 g_471fd8;                /* number of saved matrices */
extern s32 g_471fdc;                /* set by SetGeomOffset */
extern s32 g_471fe0;
extern s32 g_471fe4;                /* set by SetGeomScreen, 16.16 */
extern s32 g_4756e0[4096];          /* cosine << 16 | sine */
extern s16 g_4796e0[192];            /* square roots of 64 to 255 */
extern s16 g_479bb0[];              /* arc tangents */
extern s32 g_544588;                /* set by InitClip, like the others below */
extern s32 g_54458c;
extern s32 g_544590;
extern MATRIX g_4734f8;             /* view matrix */
extern MATRIX g_5445a0;             /* current matrix */
extern s32 g_5445c0;
extern s32 g_5445c4;
extern MATRIX g_5445d0[20];         /* saved by PushMatrix */
extern EVECTOR *g_544850;
extern s32 g_544854;
extern s32 g_4734d4;

#endif

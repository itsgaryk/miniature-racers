/* menumodel.h -- 3D models and lighting for the menus */

#ifndef MENUMODEL_H
#define MENUMODEL_H

#include "geometry.h"
#include "sheet.h"

#define MAX_MODELS 100

/* A model placed in the scene, by the menus and for the car in a race */
typedef struct
{
    MATRIX local;     /* 0x00 built from angle */
    MATRIX world;     /* 0x20 */
    SVECTOR angle;    /* 0x40 */
    SVECTOR position; /* 0x48 */
    s32 model;        /* 0x50 index into g_5934e8, -1 when free */
    s32 unk_54;       /* 0x54 */
    s16 unk_58;       /* 0x58 */
    s16 unk_5a;       /* 0x5a */
    s16 unk_5c;       /* 0x5c */
    s16 unk_5e;       /* 0x5e */
    s32 unk_60;       /* 0x60 */
    sheet_t *unk_64;  /* 0x64 */
    s32 next;         /* 0x68 */
    s32 unk_6c;       /* 0x6c */
    u32 *colours;     /* 0x70 lit colour of every face corner */
} placedModel_t;      /* 0x74 */

typedef struct floatVector_t
{
    float x;
    float y;
    float z;
} floatVector_t;

extern placedModel_t g_4cdcb0[MAX_MODELS];
extern floatVector_t *g_5938e8[]; /* vertices of each mesh */

void sub_41b780(void);
void sub_41b790(void);
void sub_41b800(int handle);
void sub_41b8b0(void);
void sub_41b8e0(s32 id);
u32 sub_41b950(SVECTOR *normal, s32 r, s32 g, s32 b);
void sub_41bae0(SVECTOR *normal, s32 r, s32 g, s32 b, u32 *out);
void sub_41bce0(s32 mesh, u32 *colours, placedModel_t *model, s32 draw);
void sub_41c2f0(placedModel_t *model);
s32 sub_41c380(s32 mesh, SVECTOR *position, SVECTOR *angle, s16 a, s16 b, s32 c);
void sub_41c850(s32 id, SVECTOR *position, SVECTOR *angle);

#endif

/* menumodel.h -- 3D models and lighting for the menus */

#ifndef MENUMODEL_H
#define MENUMODEL_H

#include "geometry.h"
#include "sheet.h"

struct worldObject_s;

#define MAX_MODELS 100

typedef struct floatVector_t
{
    float x;
    float y;
    float z;
} floatVector_t;

extern floatVector_t *g_5938e8[]; /* vertices of each mesh */

void sub_41b780(void);
void sub_41b790(void);
void sub_41b800(int handle);
void sub_41b8b0(void);
void sub_41b8e0(s32 id);
u32 sub_41b950(SVECTOR *normal, s32 r, s32 g, s32 b);
void sub_41bae0(SVECTOR *normal, s32 r, s32 g, s32 b, u32 *out);
void sub_41bce0(s32 mesh, s32 *colours, MATRIX *rotation, s32 draw);
void sub_41c2f0(struct worldObject_s *model);
s32 sub_41c380(s32 mesh, SVECTOR *position, SVECTOR *angle, s16 a, s16 b, s32 c);

#endif

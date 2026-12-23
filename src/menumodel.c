/* menumodel.c -- 3D models and lighting for the menus */

#include <stdlib.h>
#include <string.h>

#include "loader.h"
#include "menumodel.h"
#include "directx.h"
#include "geometry.h"
#include "hud.h"
#include "object.h"
#include "race.h"
#include "raster.h"
#include "sound.h"

// FUNCTION: 0x0041b780
void sub_41b780(void)
{
    sub_41b790();
    sub_41ce00();
}

// FUNCTION: 0x0041b790
void sub_41b790(void)
{
    s32 i;

    for (i = 0; i < MAX_MODELS; i++)
    {
        g_4cdcb0[i].next = i + 1;
        g_4cdcb0[i].unk_6c = -1;
        g_4cdcb0[i].model = -1;
        g_4cdcb0[i].unk_54 = 0;
    }
    g_race.unk_298 = 0;
    g_4cdcb0[MAX_MODELS - 1].next = -1;
    g_race.unk_29c = -1;
    g_race.unk_2a0 = -1;
    for (i = 0; i < 150; i++)
        g_objectPool[i].unk_14 = -1;
}

/* Takes a model out of the used list and queues it for freeing. */
// FUNCTION: 0x0041b800
void sub_41b800(s32 id)
{
    s32 i = g_race.unk_29c;

    if (id == i)
    {
        g_race.unk_29c = g_4cdcb0[id].next;
    }
    else
    {
        while (g_4cdcb0[i].next != id)
            i = g_4cdcb0[i].next;
        g_4cdcb0[i].next = g_4cdcb0[id].next;
    }
    g_4cdcb0[id].next = g_race.unk_2a0;
    g_race.unk_2a0 = id;
}

// FUNCTION: 0x0041b8b0
void sub_41b8b0(void)
{
    while (g_race.unk_2a0 != -1)
        sub_41b8e0(g_race.unk_2a0);
}

/* Frees the first queued model. */
// FUNCTION: 0x0041b8e0
void sub_41b8e0(s32 id)
{
    if (g_4cdcb0[id].model != -1)
        g_4cdcb0[id].model = -1;
    if (g_4cdcb0[id].colours)
    {
        free(g_4cdcb0[id].colours);
        g_4cdcb0[id].colours = 0;
    }
    g_race.unk_2a0 = g_4cdcb0[id].next;
    g_4cdcb0[id].next = g_race.unk_298;
    g_race.unk_298 = id;
}

/* One row of the light matrix applied to the lit intensities. */
static __inline s32 lit(s16 *row, s16 back, VECTOR *light)
{
    return (row[0] * light->vx + row[1] * light->vy + row[2] * light->vz + (back << 16)) >> 12;
}

/* Colour of a flat corner under the menu lights. */
// FUNCTION: 0x0041b950
u32 sub_41b950(SVECTOR *normal, s32 r, s32 g, s32 b)
{
    VECTOR light;
    s32 cr;
    s32 cg;
    s32 cb;

    sub_4491c0(normal, &g_5445a0, &light);
    if (light.vx < 0)
        light.vx = 0;
    if (light.vy < 0)
        light.vy = 0;
    if (light.vz < 0)
        light.vz = 0;
    cr = lit(g_race.unk_2b8.m[0], g_race.unk_3fa.vx, &light);
    cg = lit(g_race.unk_2b8.m[1], g_race.unk_3fa.vy, &light);
    cb = lit(g_race.unk_2b8.m[2], g_race.unk_3fa.vz, &light);
    if (cr > 0x8000)
        cr = 0x8000;
    if (cg > 0x8000)
        cg = 0x8000;
    if (cb > 0x8000)
        cb = 0x8000;
    if (cr < 0)
        cr = 0;
    if (cg < 0)
        cg = 0;
    if (cb < 0)
        cb = 0;
    r = (r * cr) >> 12;
    g = (g * cg) >> 12;
    b = (b * cb) >> 12;
    if (r > 0xff)
        r = 0xff;
    if (r < 0)
        r = 0;
    if (g > 0xff)
        g = 0xff;
    if (g < 0)
        g = 0;
    if (b > 0xff)
        b = 0xff;
    if (b < 0)
        b = 0;
    return 0xff000000 | (r << 16) | (g << 8) | b;
}

/* Colours of a textured corner: the modulating colour and the highlight. */
/* Not matched yet: register allocation and order of the high-colour clamps (411 bytes,
   3 shorter); depends on the declarations in the file like sub_41b950. */
// STUB: 0x0041bae0
void sub_41bae0(SVECTOR *normal, s32 r, s32 g, s32 b, u32 *out)
{
    VECTOR light;
    s32 cr;
    s32 cg;
    s32 cb;
    s32 hr;
    s32 hg;
    s32 hb;

    sub_4491c0(normal, &g_5445a0, &light);
    if (light.vx < 0)
        light.vx = 0;
    if (light.vy < 0)
        light.vy = 0;
    if (light.vz < 0)
        light.vz = 0;
    cr = lit(g_race.unk_2b8.m[0], g_race.unk_3fa.vx, &light);
    cg = lit(g_race.unk_2b8.m[1], g_race.unk_3fa.vy, &light);
    cb = lit(g_race.unk_2b8.m[2], g_race.unk_3fa.vz, &light);
    if (cr > 0x8000)
        cr = 0x8000;
    if (cg > 0x8000)
        cg = 0x8000;
    if (cb > 0x8000)
        cb = 0x8000;
    if (cr < 0)
        cr = 0;
    if (cg < 0)
        cg = 0;
    if (cb < 0)
        cb = 0;
    r = (r * cr) >> 12;
    g = (g * cg) >> 12;
    b = (b * cb) >> 12;
    hr = r * 2 - 0x100;
    hg = g * 2 - 0x100;
    hb = b * 2 - 0x100;
    if (hr > 0xff)
        hr = 0xff;
    if (hr < 0)
        hr = 0;
    if (hg > 0xff)
        hg = 0xff;
    if (hg < 0)
        hg = 0;
    if (hb > 0xff)
        hb = 0xff;
    if (hb < 0)
        hb = 0;
    r *= 2;
    g *= 2;
    b *= 2;
    if (r > 0xff)
        r = 0xff;
    if (r < 0)
        r = 0;
    if (g > 0xff)
        g = 0xff;
    if (g < 0)
        g = 0;
    if (b > 0xff)
        b = 0xff;
    if (b < 0)
        b = 0;
    out[0] = 0xff000000 | (r << 16) | (g << 8) | b;
    out[1] = (hr << 16) | (hg << 8) | hb;
}

static __inline void toSVec(SVECTOR *out, floatVector_t *in)
{
    out->vx = (s16)(in->x * 4096.0f);
    out->vy = (s16)(in->y * 4096.0f);
    out->vz = (s16)(in->z * 4096.0f);
}

/* Lights every face corner of a model. */
// FUNCTION: 0x0041bce0
void sub_41bce0(s32 mesh, s32 *colours, MATRIX *rotation, s32 draw)
{
    model_t *m = g_levelData.models[mesh];
    u16 flags;
    MATRIX matrix;
    s32 r;
    poly_t *face;
    s32 b;
    s32 v0;
    s32 v2;
    SVECTOR v;
    s32 v1;
    s32 n;
    s32 v3;
    s32 g;
    s32 i;
    floatVector_t *vertices;

    n = 0;
    if (colours && g_levelData.normals[mesh])
    {
        vertices = g_levelData.normals[mesh];
        sub_44a7c0(&g_race.unk_2f8, &matrix);
        MulMatrix(&matrix, rotation);
        matrix.t[0] = 0;
        matrix.t[1] = 0;
        matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        face = m->polygons;
        for (i = 0; i < m->polygonCount; i++)
        {
            v0 = face->corners[0].vertex;
            v1 = face->corners[1].vertex;
            v2 = face->corners[2].vertex;
            v3 = face->corners[3].vertex;
            flags = face->corners[0].texture;
            if (flags & 0x8000)
            {
                if (flags & 0x4000)
                {
                    toSVec(&v, &vertices[v0]);
                    sub_41bae0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    colours[n + 1] = 0;
                    n += 2;
                    toSVec(&v, &vertices[v1]);
                    sub_41bae0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    colours[n + 1] = 0;
                    n += 2;
                    toSVec(&v, &vertices[v2]);
                    sub_41bae0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    colours[n + 1] = 0;
                    n += 2;
                    if (face->cornerCount == 4)
                    {
                        toSVec(&v, &vertices[v3]);
                        sub_41bae0(&v, 0x80, 0x80, 0x80, &colours[n]);
                        colours[n + 1] = 0;
                        n += 2;
                    }
                }
                else
                {
                    toSVec(&v, &vertices[v0]);
                    sub_41bae0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    n += 2;
                    toSVec(&v, &vertices[v1]);
                    sub_41bae0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    n += 2;
                    toSVec(&v, &vertices[v2]);
                    sub_41bae0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    n += 2;
                    if (face->cornerCount == 4)
                    {
                        toSVec(&v, &vertices[v3]);
                        sub_41bae0(&v, 0x80, 0x80, 0x80, &colours[n]);
                        n += 2;
                    }
                }
            }
            else
            {
                b = ((u8 *)g_levelData.palette)[(flags & 0xff) * 4];
                g = ((u8 *)g_levelData.palette)[(flags & 0xff) * 4 + 1];
                r = ((u8 *)g_levelData.palette)[(flags & 0xff) * 4 + 2];
                toSVec(&v, &vertices[v0]);
                colours[n++] = sub_41b950(&v, r, g, b);
                toSVec(&v, &vertices[v1]);
                colours[n++] = sub_41b950(&v, r, g, b);
                toSVec(&v, &vertices[v2]);
                colours[n++] = sub_41b950(&v, r, g, b);
                if (face->cornerCount == 4)
                {
                    toSVec(&v, &vertices[v3]);
                    colours[n++] = sub_41b950(&v, r, g, b);
                }
            }
            face = (poly_t *)((u8 *)face + face->size);
        }
    }
}

// FUNCTION: 0x0041c2f0
void sub_41c2f0(worldObject_t *model)
{
    model_t *mesh = g_levelData.models[model->model];
    poly_t *face;
    s32 count;
    s32 i;

    if (mesh)
    {
        if (model->colours)
        {
            free(model->colours);
            model->colours = 0;
        }
        face = mesh->polygons;
        count = 0;
        for (i = 0; i < mesh->polygonCount; i++)
        {
            count += face->cornerCount;
            if (face->corners[0].texture & 0x8000)
                count += face->cornerCount;
            face = (poly_t *)((u8 *)face + face->size);
        }
        model->colours = malloc(count * 4);
        memset(model->colours, 0, count * 4);
        sub_41bce0(model->model, model->colours, &model->local, 1);
    }
}

/* Moves the first free model to the head of the used list. */
static __inline s32 takeModel(void)
{
    s32 id = g_race.unk_298;

    g_race.unk_298 = g_4cdcb0[id].next;
    g_4cdcb0[id].next = g_race.unk_29c;
    g_race.unk_29c = id;
    return id;
}

// FUNCTION: 0x0041c380
s32 sub_41c380(s32 mesh, SVECTOR *position, SVECTOR *angle, s16 a, s16 b, s32 c)
{
    worldObject_t *model;
    s32 id;

    if (g_race.unk_298 == -1)
        return -1;
    id = takeModel();
    model = &g_4cdcb0[id];
    model->unk_6c = -1;
    model->rot.vx = angle->vx;
    model->rot.vy = angle->vy;
    model->rot.vz = angle->vz;
    RotMatrix(&model->rot, &model->local);
    model->pos.vx = position->vx;
    model->pos.vy = position->vy;
    model->pos.vz = position->vz;
    model->model = mesh;
    model->unk_58 = 1;
    model->unk_5a = a;
    model->unk_5c = b;
    model->unk_60 = c;
    model->unk_54 = 0;
    model->owner = 0;
    model->colours = 0;
    if (g_4734c8)
        sub_41c2f0(model);
    return id;
}

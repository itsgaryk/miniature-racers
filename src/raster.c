/* raster.c -- the software renderer */

#include <windows.h>
#include <mmsystem.h>
#include <string.h>

#include "savefile.h"
#include "raster.h"
#include "comm.h"
#include "directx.h"
#include "game.h"
#include "loader.h"

// GLOBAL: 0x0046cd60
s32 g_46cd60 = 0;
// GLOBAL: 0x0046cd64
s32 g_46cd64 = 0;
// GLOBAL: 0x0046cd68
s32 g_46cd68 = 0;
// GLOBAL: 0x0046cd6c
s32 g_46cd6c = 0;
// GLOBAL: 0x0046cd70
s32 g_46cd70 = 0;
// GLOBAL: 0x0046cd74
s32 g_depthBias = 0;
// GLOBAL: 0x0046cd78
edge_t g_46cd78 = { 0x7fffffff, 0, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, 0, 0, 0 };
// GLOBAL: 0x0046cdbc
s32 g_46cdbc = 320;
// GLOBAL: 0x0046cdc0
s32 g_46cdc0 = 240;
// GLOBAL: 0x0046cdc8
screenVertex_t g_46cdc8[4] =
{ { { 0, 0 }, 5000 }, { { 640, 0 }, 5000 }, { { 640, 480 }, 5000 }, { { 0, 480 }, 5000 } };
// GLOBAL: 0x0046cdf0
s32 g_46cdf0 = 0;
// GLOBAL: 0x0046cdf8
s32 g_46cdf8[4] = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };

// GLOBAL: 0x0047b620
s32 g_47b620;
// GLOBAL: 0x0047b624
s32 g_47b624;
// GLOBAL: 0x0047b628
s32 g_47b628;
// GLOBAL: 0x0047b62c
s32 g_47b62c;
// GLOBAL: 0x0047b630
s32 g_47b630;
// GLOBAL: 0x0047b634
s32 g_47b634;
// GLOBAL: 0x00590e24
s32 g_590e24;
// GLOBAL: 0x00594d60
edge_t g_594d60[MAX_LINES];
// GLOBAL: 0x0059d230
edge_t g_59d230;
// GLOBAL: 0x0059d280
edge_t *g_59d280[MAX_LINES];
// GLOBAL: 0x0059da50
span_t *g_59da50[MAX_LINES];
// GLOBAL: 0x0059e230
u8 g_59e230[256];
// GLOBAL: 0x0059e330
span_t g_59e330[MAX_SPANS];
// GLOBAL: 0x006fdc30
span_t g_6fdc30[MAX_MASKED_SPANS];
// GLOBAL: 0x007ad8c0
screenVertex_t g_7ad8c0[MAX_MODEL_VERTICES + MAX_CLIP_VERTICES];
// GLOBAL: 0x007ae900
edge_t *g_7ae900[MAX_LINES];
// GLOBAL: 0x007af0d0
face_t g_7af0d0[MAX_FACES];
// GLOBAL: 0x00810b60
edge_t g_810b60[MAX_EDGES];
// GLOBAL: 0x008b6ba0
s32 g_8b6ba0;
// GLOBAL: 0x008b6bd8
edge_t *g_8b6bd8;
// GLOBAL: 0x008b6bdc
u32 g_8b6bdc;
// GLOBAL: 0x008b6c30
edge_t g_8b6c30[MAX_LINES];

// GLOBAL: 0x0047b618
s32 g_47b618;
// GLOBAL: 0x0047b61c
s32 g_47b61c;
// GLOBAL: 0x00594d4c
face_t *g_594d4c;
// GLOBAL: 0x00594d50
span_t *g_594d50;
// GLOBAL: 0x0059d274
u8 *g_59d274;
// GLOBAL: 0x0059e220
s32 g_59e220;
// GLOBAL: 0x007ad8b0
s32 g_7ad8b0;
// GLOBAL: 0x00810b50
s32 g_810b50;
// GLOBAL: 0x008b6ba4
span_t *g_8b6ba4;
// GLOBAL: 0x008b6bb0
face_t g_8b6bb0;
// GLOBAL: 0x008b6be0
edge_t g_8b6be0;
// GLOBAL: 0x008b6c24
s32 g_8b6c24;

#define SWAP(a, b)      { (a) ^= (b); (b) ^= (a); (a) ^= (b); }

/* Turn one side of a polygon into an edge. */
// FUNCTION: 0x00409f90
void sub_409f90(poly_t *poly, s32 corner)
{
    s32 y1;
    s32 y0;
    s32 x;
    s32 v1;
    s32 u1;
    s32 flag;
    s32 dv;
    s32 du;
    screenVertex_t *t;
    screenVertex_t *a;
    s32 skipped;
    edgeSide_t *side;
    edge_t *e;
    screenVertex_t *b;
    s32 u0;
    s32 height;
    s32 v0;
    corner_t *c;

    skipped = 0;
    c = &poly->corners[corner];
    a = &g_7ad8c0[(s16)c[0].vertex];
    b = &g_7ad8c0[(s16)c[1].vertex];
    y0 = a->pos.y;
    y1 = b->pos.y;
    if (a->pos.x < 0 || b->pos.x < 0)
    {
        y0 = 0;
    }
    if (y1 < 0 && y0 < 0)
    {
        return;
    }
    height = y1 - y0;
    if (height != 0)
    {
        if (height < 0)
        {
            t = a;
            a = b;
            b = t;
            SWAP(y0, y1);
        }
        x = a->pos.x;
        g_8b6bd8->dx = (s32)((double)(b->pos.x - x) / (double)(b->pos.y - a->pos.y) * 65536.0);
        if (y0 < 0)
        {
            g_8b6bd8->x = (x << 16) - g_8b6bd8->dx * y0;
            skipped = -y0;
            y0 = 0;
        }
        else
        {
            g_8b6bd8->x = x << 16;
        }
        if (y1 > g_46cdc0)
        {
            y1 = g_46cdc0;
        }
    }
    if (y1 - y0 > 0)
    {
        if (g_594d4c->flags & POLY_TEXTURED)
        {
            u0 = c[0].u;
            v0 = c[0].v;
            u1 = c[1].u;
            v1 = c[1].v;
            flag = corner & 0x800;
            if ((flag || height < 0) && (!flag || height >= 0))
            {
                SWAP(u0, u1);
                SWAP(v0, v1);
            }
            if (height < 0)
            {
                height = -height;
                side = &g_8b6bd8->enter;
            }
            else
            {
                side = &g_8b6bd8->leave;
            }
            u1 -= u0;
            v1 -= v0;
            du = u1 / height;
            dv = v1 / height;
            if (skipped)
            {
                u0 += du * skipped;
                v0 += dv * skipped;
            }
            side->u = u0;
            side->v = v0;
            side->du = du;
            side->dv = dv;
        }
        else
        {
            if (height < 0)
            {
                side = &g_8b6bd8->enter;
            }
            else
            {
                side = &g_8b6bd8->leave;
            }
        }
        side->face = g_594d4c;
        if (g_594d4c->layer & (POLY_MASKED >> 8))
        {
            g_8b6bd8->nextEnding = g_7ae900[y1 - 1];
            g_7ae900[y1 - 1] = g_8b6bd8;
            e = &g_8b6c30[y0];
        }
        else
        {
            g_8b6bd8->nextEnding = g_59d280[y1 - 1];
            g_59d280[y1 - 1] = g_8b6bd8;
            e = &g_594d60[y0];
        }
        while (e->next->x < g_8b6bd8->x)
        {
            e = e->next;
        }
        g_8b6bd8->next = e->next;
        e->next = g_8b6bd8;
        if (g_8b6bd8 < &g_810b60[MAX_EDGES])
        {
            g_8b6bd8++;
        }
        g_8b6bd8->enter.face = 0;
        g_8b6bd8->leave.face = 0;
    }
}

/* Fill in the next free face from a polygon. */
// FUNCTION: 0x0040a250
void sub_40a250(poly_t *poly)
{
    g_594d4c->open = 0;
    g_594d4c->left = 0;
    g_594d4c->right = 0;
    g_594d4c->depth = (g_depthBias * 3 + g_7ad8c0[poly->corners[0].vertex].z
                       + g_7ad8c0[poly->corners[1].vertex].z + g_7ad8c0[poly->corners[2].vertex].z)
                      / 3;
    g_594d4c->flags = poly->corners[0].texture;
    if (g_594d4c->flags & POLY_TEXTURED)
    {
        g_594d4c->texture = g_levelData.pages[poly->corners[0].texture & 0xff];
        if (g_594d4c->texture == 0)
        {
            g_594d4c->texture = g_levelData.pages[0];
        }
    }
    g_594d4c->layer = (u16)(poly->corners[0].texture >> 8);
    if (g_594d4c->layer & (POLY_MASKED >> 8))
    {
        g_8b6ba0++;
    }
}

/* Decide whether a polygon can be seen. Returns 0 if not, else CLIP_VISIBLE
 * and the screen sides it crosses. The first clip vertex is reset too. */
// FUNCTION: 0x0040a340
s32 sub_40a340(poly_t *poly)
{
    corner_t *corner;
    screenVertex_t *a, *b, *c, *d;
    s32 result;

    g_7ad8b0 = MAX_MODEL_VERTICES;
    corner = poly->corners;
    if (poly->cornerCount == 4)
    {
        a = &g_7ad8c0[(s16)corner->vertex];
        corner++;
        b = &g_7ad8c0[(s16)corner->vertex];
        corner++;
        c = &g_7ad8c0[(s16)corner->vertex];
        corner++;
        d = &g_7ad8c0[(s16)corner->vertex];
        if (a->z <= 0 || b->z <= 0 || c->z <= 0 || d->z <= 0)
        {
            return 0;
        }
        if ((c->pos.y - a->pos.y) * (a->pos.x - b->pos.x)
                + (a->pos.y - b->pos.y) * (a->pos.x - c->pos.x)
            > 0)
        {
            return 0;
        }
        if (a->pos.y < 0 && b->pos.y < 0 && c->pos.y < 0 && d->pos.y < 0)
        {
            return 0;
        }
        if (g_46cdc0 < a->pos.y && g_46cdc0 < b->pos.y && g_46cdc0 < c->pos.y
            && g_46cdc0 < d->pos.y)
        {
            return 0;
        }
        if (a->pos.x <= 0 && b->pos.x <= 0 && c->pos.x <= 0 && d->pos.x <= 0)
        {
            return 0;
        }
        if (g_46cdbc <= a->pos.x && g_46cdbc <= b->pos.x && g_46cdbc <= c->pos.x
            && g_46cdbc <= d->pos.x)
        {
            return 0;
        }
        result = CLIP_VISIBLE;
        if (g_46cdbc < a->pos.x || g_46cdbc < b->pos.x || g_46cdbc < c->pos.x
            || g_46cdbc < d->pos.x)
        {
            result |= CLIP_RIGHT;
        }
        if (a->pos.x < 0 || b->pos.x < 0 || c->pos.x < 0 || d->pos.x < 0)
        {
            result |= CLIP_LEFT;
        }
    }
    else if (poly->cornerCount == 3)
    {
        a = &g_7ad8c0[(s16)corner->vertex];
        corner++;
        b = &g_7ad8c0[(s16)corner->vertex];
        corner++;
        c = &g_7ad8c0[(s16)corner->vertex];
        if (a->z <= 0 || b->z <= 0 || c->z <= 0)
        {
            return 0;
        }
        if ((c->pos.y - a->pos.y) * (a->pos.x - b->pos.x)
                + (a->pos.y - b->pos.y) * (a->pos.x - c->pos.x)
            > 0)
        {
            return 0;
        }
        if (a->pos.y < 0 && b->pos.y < 0 && c->pos.y < 0)
        {
            return 0;
        }
        if (g_46cdc0 < a->pos.y && g_46cdc0 < b->pos.y && g_46cdc0 < c->pos.y)
        {
            return 0;
        }
        if (a->pos.x <= 0 && b->pos.x <= 0 && c->pos.x <= 0)
        {
            return 0;
        }
        if (g_46cdbc <= a->pos.x && g_46cdbc <= b->pos.x && g_46cdbc <= c->pos.x)
        {
            return 0;
        }
        result = CLIP_VISIBLE;
        if (g_46cdbc < a->pos.x || g_46cdbc < b->pos.x || g_46cdbc < c->pos.x)
        {
            result |= CLIP_RIGHT;
        }
        if (a->pos.x < 0 || b->pos.x < 0 || c->pos.x < 0)
        {
            result |= CLIP_LEFT;
        }
    }
    return result;
}

/* Clip a polygon to the left side of the screen. */
// FUNCTION: 0x0040a6d0
void sub_40a6d0(poly_t *in, poly_t *out)
{
    s32 aInside;
    corner_t *src;
    float t;
    screenVertex_t *b;
    s32 i;
    s32 bInside;
    s32 *dst;
    screenVertex_t *a;

    i = 0;
    src = in->corners;
    dst = (s32 *)out->corners;
    a = &g_7ad8c0[src->vertex];
    aInside = a->pos.x > 0;
    out->cornerCount = 0;
    out->corners[0].texture = in->corners[0].texture;
    for (; i < in->cornerCount; i++)
    {
        if (aInside)
        {
            *dst++ = *(s32 *)src;
            *dst++ = src->u;
            *dst++ = src->v;
            out->cornerCount++;
        }
        b = &g_7ad8c0[src[1].vertex];
        bInside = b->pos.x > 0;
        if (bInside != aInside)
        {
            if (aInside)
            {
                t = (float)b->pos.x / (float)(b->pos.x - a->pos.x);
                g_7ad8c0[g_7ad8b0].pos.x = 0;
                g_7ad8c0[g_7ad8b0].pos.y = (s16)(b->pos.y - ((b->pos.y - a->pos.y) * t));
                g_7ad8c0[g_7ad8b0].z = (s16)(b->z - ((b->z - a->z) * t));
                *(u16 *)dst = g_7ad8b0;
                g_7ad8b0++;
                if (in->corners[0].texture & POLY_TEXTURED)
                {
                    dst[1] = (s32)(src[1].u - ((src[1].u - src[0].u) * t));
                    dst[2] = (s32)(src[1].v - ((src[1].v - src[0].v) * t));
                }
            }
            else
            {
                t = (float)a->pos.x / (float)(a->pos.x - b->pos.x);
                g_7ad8c0[g_7ad8b0].pos.x = 0;
                g_7ad8c0[g_7ad8b0].pos.y = (s16)(a->pos.y - ((a->pos.y - b->pos.y) * t));
                g_7ad8c0[g_7ad8b0].z = (s16)(a->z - ((a->z - b->z) * t));
                *(u16 *)dst = g_7ad8b0;
                g_7ad8b0++;
                if (in->corners[0].texture & POLY_TEXTURED)
                {
                    dst[1] = (s32)(src[0].u - ((src[0].u - src[1].u) * t));
                    dst[2] = (s32)(src[0].v - ((src[0].v - src[1].v) * t));
                }
            }
            dst += 3;
            out->cornerCount++;
        }
        src++;
        a = b;
        aInside = bInside;
    }
    *dst++ = *(s32 *)out->corners;
    *dst++ = out->corners[0].u;
    *dst++ = out->corners[0].v;
}

/* Clip a polygon to the right side of the screen. */
// FUNCTION: 0x0040a9c0
void sub_40a9c0(poly_t *in, poly_t *out)
{
    s32 *dst;
    s32 aInside;
    screenVertex_t *b;
    s32 bInside;
    float t;
    corner_t *src;
    s32 i;
    screenVertex_t *a;

    i = 0;
    src = in->corners;
    dst = (s32 *)out->corners;
    a = &g_7ad8c0[src->vertex];
    aInside = a->pos.x < g_46cdbc;
    out->cornerCount = 0;
    out->corners[0].texture = in->corners[0].texture;
    for (; i < in->cornerCount; i++)
    {
        if (aInside)
        {
            *dst++ = *(s32 *)src;
            *dst++ = src->u;
            *dst++ = src->v;
            out->cornerCount++;
        }
        b = &g_7ad8c0[src[1].vertex];
        bInside = b->pos.x < g_46cdbc;
        if (bInside != aInside)
        {
            if (aInside)
            {
                t = ((float)g_46cdbc - (float)b->pos.x) / (float)(a->pos.x - b->pos.x);
                g_7ad8c0[g_7ad8b0].pos.x = g_46cdbc;
                g_7ad8c0[g_7ad8b0].pos.y = (s16)(b->pos.y - ((b->pos.y - a->pos.y) * t));
                g_7ad8c0[g_7ad8b0].z = (s16)(b->z - ((b->z - a->z) * t));
                *(u16 *)dst = g_7ad8b0;
                g_7ad8b0++;
                if (in->corners[0].texture & POLY_TEXTURED)
                {
                    dst[1] = (s32)(src[1].u - ((src[1].u - src[0].u) * t));
                    dst[2] = (s32)(src[1].v - ((src[1].v - src[0].v) * t));
                }
            }
            else
            {
                t = ((float)g_46cdbc - (float)a->pos.x) / (float)(b->pos.x - a->pos.x);
                g_7ad8c0[g_7ad8b0].pos.x = g_46cdbc;
                g_7ad8c0[g_7ad8b0].pos.y = (s16)(a->pos.y - ((a->pos.y - b->pos.y) * t));
                g_7ad8c0[g_7ad8b0].z = (s16)(a->z - ((a->z - b->z) * t));
                *(u16 *)dst = g_7ad8b0;
                g_7ad8b0++;
                if (in->corners[0].texture & POLY_TEXTURED)
                {
                    dst[1] = (s32)(src[0].u - ((src[0].u - src[1].u) * t));
                    dst[2] = (s32)(src[0].v - ((src[0].v - src[1].v) * t));
                }
            }
            dst += 3;
            out->cornerCount++;
        }
        src++;
        a = b;
        aInside = bInside;
    }
    *dst++ = *(s32 *)out->corners;
    *dst++ = out->corners[0].u;
    *dst++ = out->corners[0].v;
}

/* Add the edges of a polygon. */
// FUNCTION: 0x0040acd0
void sub_40acd0(poly_t *poly)
{
    s32 i;

    if (poly->cornerCount < 3)
    {
        return;
    }
    for (i = 0; i < poly->cornerCount; i++)
    {
        sub_409f90(poly, i);
    }
}

/* Clip a polygon and add it to the scene. */
// FUNCTION: 0x0040ad00
void sub_40ad00(poly_t *poly)
{
    poly_t clipped;
    poly_t clippedTwice;
    s32 visible;

    g_8b6bd8->enter.face = 0;
    g_8b6bd8->leave.face = 0;
    visible = sub_40a340(poly);
    if (visible)
    {
        sub_40a250(poly);
        switch (visible & (CLIP_RIGHT | CLIP_LEFT))
        {
        case CLIP_RIGHT:
            sub_40a9c0(poly, &clipped);
            poly = &clipped;
            break;
        case CLIP_LEFT:
            sub_40a6d0(poly, &clipped);
            poly = &clipped;
            break;
        case CLIP_RIGHT | CLIP_LEFT:
            sub_40a9c0(poly, &clipped);
            sub_40a6d0(&clipped, &clippedTwice);
            poly = &clippedTwice;
            break;
        }
        sub_40acd0(poly);
    }
    g_594d4c++;
}

/* Draw a model with the current matrix. colours has one entry per corner, and
 * a second set for textured polygons. */
// FUNCTION: 0x0040adb0
void sub_40adb0(model_t *model, s32 depth, s32 *colours)
{
    poly_t *poly;
    s32 i;

    if (model == 0)
    {
        return;
    }
    g_depthBias = depth * 4 + 1000;
    for (i = 0; i < model->vertexCount; i++)
    {
        RotTransPers(&model->vertices[i], &g_5445a0, &g_7ad8c0[i].pos, &g_7ad8c0[i].z);
    }
    poly = model->polygons;
    if (g_4734c8)
    {
        for (i = 0; i < model->polygonCount; i++)
        {
            if (sub_40a340(poly))
            {
                sub_443590(poly, g_7ad8c0, colours);
            }
            if (colours)
            {
                colours += poly->cornerCount;
                if (poly->corners[0].texture & POLY_TEXTURED)
                {
                    colours += poly->cornerCount;
                }
            }
            poly = (poly_t *)((char *)poly + poly->size);
        }
    }
    else
    {
        for (i = 0; i < model->polygonCount; i++)
        {
            sub_40ad00(poly);
            poly = (poly_t *)((char *)poly + poly->size);
        }
    }
}

/* Draw a model as a shadow. */
// FUNCTION: 0x0040ae80
void sub_40ae80(model_t *model, s32 depth, s32 *colours)
{
    poly_t *poly;
    s32 i;

    if (model == 0)
    {
        return;
    }
    g_depthBias = depth * 4 + 1000;
    for (i = 0; i < model->vertexCount; i++)
    {
        RotTransPers(&model->vertices[i], &g_5445a0, &g_7ad8c0[i].pos, &g_7ad8c0[i].z);
    }
    poly = model->polygons;
    if (g_4734c8)
    {
        for (i = 0; i < model->polygonCount; i++)
        {
            poly->corners[0].texture = 0x200;
            if (sub_40a340(poly))
            {
                sub_443590(poly, g_7ad8c0, colours);
            }
            poly = (poly_t *)((char *)poly + poly->size);
        }
    }
    else
    {
        for (i = 0; i < model->polygonCount; i++)
        {
            sub_40ad00(poly);
            poly = (poly_t *)((char *)poly + poly->size);
        }
    }
}

/* Clear the screen to black. */
// FUNCTION: 0x0040af40
void sub_40af40(void)
{
    poly_t poly;

    if (g_4734c8)
    {
        poly.cornerCount = 4;
        poly.corners[0].texture = 0;
        poly.corners[0].vertex = 0;
        poly.corners[1].vertex = 1;
        poly.corners[2].vertex = 2;
        poly.corners[3].vertex = 3;
        poly.corners[4].vertex = 0;
        sub_443590(&poly, g_46cdc8, 0);
    }
    else
    {
        g_590e24 = 0;
    }
}

// FUNCTION: 0x0040afa0
void sub_40afa0(sprite_t *sprite)
{
    s32 depth;

    depth = sprite->unk_96 * 4;
    RotTransPers(&sprite->vertices[0], &g_5445a0, &g_7ad8c0[0].pos, &g_7ad8c0[0].z);
    RotTransPers(&sprite->vertices[1], &g_5445a0, &g_7ad8c0[1].pos, &g_7ad8c0[1].z);
    RotTransPers(&sprite->vertices[2], &g_5445a0, &g_7ad8c0[2].pos, &g_7ad8c0[2].z);
    RotTransPers(&sprite->vertices[3], &g_5445a0, &g_7ad8c0[3].pos, &g_7ad8c0[3].z);
    g_7ad8c0[0].z += depth;
    g_7ad8c0[1].z += depth;
    g_7ad8c0[2].z += depth;
    g_7ad8c0[3].z += depth;
    if (g_4734c8)
    {
        if (sprite->corners[0].texture & POLY_SHADED)
        {
            sub_443590((poly_t *)sprite, g_7ad8c0, sprite->unk_98);
        }
        else
        {
            sub_443590((poly_t *)sprite, g_7ad8c0, 0);
        }
    }
    else
    {
        sub_40ad00((poly_t *)sprite);
    }
}

// FUNCTION: 0x0040b0a0
void sub_40b0a0(placedQuad_t *quad)
{
    g_depthBias = quad->depthBias * 4 + 1000;
    RotTransPers(&quad->vertices[0], &g_5445a0, &g_7ad8c0[0].pos, &g_7ad8c0[0].z);
    RotTransPers(&quad->vertices[1], &g_5445a0, &g_7ad8c0[1].pos, &g_7ad8c0[1].z);
    RotTransPers(&quad->vertices[2], &g_5445a0, &g_7ad8c0[2].pos, &g_7ad8c0[2].z);
    RotTransPers(&quad->vertices[3], &g_5445a0, &g_7ad8c0[3].pos, &g_7ad8c0[3].z);
    if (g_4734c8)
    {
        sub_443590(&quad->poly, g_7ad8c0, 0);
    }
    else
    {
        sub_40ad00(&quad->poly);
    }
}

/* Draw a scaled sprite as a polygon. scale is 0x1000 for the usual two pixels
 * per texel. */
// FUNCTION: 0x0040b140
void sub_40b140(image_t *image, s16 x, s16 y, s32 scale)
{
    poly_t poly;
    s32 w, h;

    x *= 2;
    y *= 2;
    w = ((image->size.w * scale) >> 12) * 2;
    h = ((image->size.h * scale) >> 12) * 2;
    g_7ad8c0[0].pos.x = x;
    g_7ad8c0[0].pos.y = y;
    g_7ad8c0[0].z = 1500;
    g_7ad8c0[1].pos.x = x + w;
    g_7ad8c0[1].pos.y = y;
    g_7ad8c0[1].z = 1500;
    g_7ad8c0[2].pos.x = x + w;
    g_7ad8c0[2].pos.y = y + h;
    g_7ad8c0[2].z = 1500;
    g_7ad8c0[3].pos.x = x;
    g_7ad8c0[3].pos.y = y + h;
    g_7ad8c0[3].z = 1500;
    poly.cornerCount = 4;
    poly.corners[0].texture = image->flags.all | ((image->flags.all >> 2) & POLY_MASKED);
    poly.corners[0].vertex = 0;
    poly.corners[1].vertex = 1;
    poly.corners[2].vertex = 2;
    poly.corners[3].vertex = 3;
    poly.corners[4].vertex = 0;
    poly.corners[0].u = image->u << 16;
    poly.corners[0].v = image->v << 16;
    poly.corners[1].u = (image->u + image->size.w - 1) << 16;
    poly.corners[1].v = image->v << 16;
    poly.corners[2].u = (image->u + image->size.w - 1) << 16;
    poly.corners[2].v = (image->v + image->size.h - 1) << 16;
    poly.corners[3].u = image->u << 16;
    poly.corners[3].v = (image->v + image->size.h - 1) << 16;
    poly.corners[4].u = image->u << 16;
    poly.corners[4].v = image->v << 16;
    g_depthBias = 1000;
    if (g_4734c8)
    {
        if (sub_40a340(&poly))
        {
            sub_443590(&poly, g_7ad8c0, 0);
        }
    }
    else
    {
        sub_40ad00(&poly);
    }
}

/* Empty the edge lists of every line. */
// FUNCTION: 0x0040b2b0
void sub_40b2b0(void)
{
    s32 i;

    for (i = 0; i < g_46cdc0; i++)
    {
        g_59d280[i] = 0;
        g_7ae900[i] = 0;
        g_594d60[i].next = &g_46cd78;
        g_8b6c30[i].next = &g_46cd78;
    }
}

/* Make the spans of the opaque faces, line by line. */
// FUNCTION: 0x0040b2f0
void sub_40b2f0(void)
{
    s32 x;
    s32 line;
    u32 depth;
    face_t *out;
    face_t *in;
    face_t *f;
    edge_t *next;
    edge_t *e;
    edge_t *at;

    g_59d230.prev = 0;
    g_59d230.next = &g_8b6be0;
    g_59d230.x = -0xffff;
    g_59d230.enter.face = &g_8b6bb0;
    g_8b6be0.prev = &g_59d230;
    g_8b6be0.leave.face = &g_8b6bb0;
    g_8b6be0.x = g_46cdbc << 16;
    g_8b6bb0.prev = &g_8b6bb0;
    g_8b6bb0.next = &g_8b6bb0;
    g_8b6be0.next = 0;
    g_8b6bb0.flags = g_590e24;
    g_8b6bb0.left = &g_59d230;
    g_8b6bb0.right = &g_8b6be0;
    g_8b6bb0.depth = 0x7fffffff;
    for (line = 0; line < g_46cdc0; line++)
    {
        g_59da50[line] = g_8b6ba4;

        /* Merge the edges that start on this line into the active ones. */
        e = g_594d60[line].next;
        at = &g_59d230;
        if (e != &g_46cd78)
        {
            g_594d60[line].next = &g_46cd78;
        }
        while (e != &g_46cd78)
        {
            while (at->next->x < e->x)
            {
                at = at->next;
            }
            next = e->next;
            e->next = at->next;
            e->prev = at;
            at->next->prev = e;
            at->next = e;
            if (e->enter.face)
            {
                e->enter.face->left = e;
            }
            if (e->leave.face)
            {
                e->leave.face->right = e;
            }
            at = e;
            e = next;
            g_46cd70++;
        }

        /* Walk along the line, keeping the open faces sorted by depth. */
        g_8b6bb0.open = 1;
        g_8b6bb0.spanX = 0;
        for (e = g_59d230.next; e; e = e->next)
        {
            in = e->enter.face;
            if (in && ++in->open == 1)
            {
                depth = in->depth;
                f = g_8b6bb0.next;
                if (f->depth >= depth)
                {
                    x = (e->x + 0xffff) >> 16;
                    g_8b6ba4->length = x - f->spanX;
                    if (g_8b6ba4->length > 0)
                    {
                        g_8b6ba4->x = f->spanX;
                        g_8b6ba4->depth = f->depth;
                        g_8b6ba4->flags = f->flags;
                        if (g_8b6ba4->flags & POLY_TEXTURED)
                        {
                            g_8b6ba4->skipLeft = f->spanX - (f->left->x >> 16);
                            g_8b6ba4->texture = f->texture;
                            g_8b6ba4->u0 = f->left->enter.u;
                            g_8b6ba4->v0 = f->left->enter.v;
                            g_8b6ba4->u1 = f->right->leave.u;
                            g_8b6ba4->v1 = f->right->leave.v;
                            g_8b6ba4->skipRight = (f->right->x >> 16) - x + 1;
                        }
                        g_8b6ba4++;
                    }
                    in->spanX = x;
                    in->next = f;
                    f->prev = in;
                    g_8b6bb0.next = in;
                    in->prev = &g_8b6bb0;
                }
                else
                {
                    do
                    {
                        f = f->next;
                    } while (f->depth < depth);
                    in->next = f;
                    in->prev = f->prev;
                    f->prev->next = in;
                    f->prev = in;
                }
            }
            out = e->leave.face;
            if (out && --out->open == 0)
            {
                if (g_8b6bb0.next == out)
                {
                    x = (e->x + 0xffff) >> 16;
                    g_8b6ba4->length = x - out->spanX;
                    if (g_8b6ba4->length > 0)
                    {
                        g_8b6ba4->x = out->spanX;
                        g_8b6ba4->depth = out->depth;
                        g_8b6ba4->flags = out->flags;
                        if (g_8b6ba4->flags & POLY_TEXTURED)
                        {
                            g_8b6ba4->skipRight = 0;
                            g_8b6ba4->texture = out->texture;
                            g_8b6ba4->u1 = e->leave.u;
                            g_8b6ba4->v1 = e->leave.v;
                            g_8b6ba4->u0 = e->leave.face->left->enter.u;
                            g_8b6ba4->v0 = e->leave.face->left->enter.v;
                            g_8b6ba4->skipLeft = out->spanX - (e->leave.face->left->x >> 16);
                        }
                        g_8b6ba4++;
                    }
                    out->next->spanX = x;
                }
                out->next->prev = out->prev;
                out->prev->next = out->next;
            }
        }
        g_8b6ba4->x = 0;
        g_8b6ba4->flags = SPAN_NEXT_LINE;
        g_8b6ba4++;

        /* Remove the edges that end on this line. */
        e = g_59d280[line];
        if (e)
        {
            g_59d280[line] = 0;
        }
        while (e)
        {
            e->prev->next = e->next;
            e->next->prev = e->prev;
            e = e->nextEnding;
        }

        /* Move the others to the next line and sort them again. */
        e = g_59d230.next;
        while (e != &g_8b6be0)
        {
            next = e->next;
            e->x += e->dx;
            if (e->x < 0)
            {
                e->x = 0;
            }
            e->enter.u += e->enter.du;
            e->enter.v += e->enter.dv;
            e->leave.u += e->leave.du;
            e->leave.v += e->leave.dv;
            while (e->prev->x > e->x)
            {
                at = e->prev;
                at->next = e->next;
                e->next->prev = at;
                at->prev->next = e;
                e->prev = at->prev;
                e->next = at;
                at->prev = e;
            }
            e = next;
        }
    }
    g_8b6ba4->x = SPAN_END;
    g_8b6ba4++;
    g_594d50 = g_8b6ba4;
    g_8b6ba4 = g_6fdc30;
}

/* Make the spans of the masked faces, line by line. These are drawn over the
 * opaque ones, so every face gets its whole span. */
/* NOT MATCHING: from the store of u1 on, the original uses ebx and ebp where ours has ebp and
   eax, in 16 instructions; nothing else differs. */
// STUB: 0x0040b7c0
void sub_40b7c0(void)
{
    s32 line;
    u32 depth;
    face_t *out;
    edge_t *e;
    face_t *f;
    edge_t *next;
    face_t *in;
    edge_t *at;

    g_59d230.next = &g_8b6be0;
    g_59d230.prev = 0;
    g_59d230.x = -0xffff;
    g_8b6be0.next = 0;
    g_59d230.enter.face = &g_8b6bb0;
    g_8b6be0.prev = &g_59d230;
    g_8b6be0.x = g_46cdbc << 16;
    g_8b6be0.leave.face = &g_8b6bb0;
    g_8b6bb0.prev = &g_8b6bb0;
    g_8b6bb0.flags = 0;
    g_8b6bb0.next = &g_8b6bb0;
    g_8b6bb0.depth = 0xffffffff;
    g_8b6bb0.left = &g_59d230;
    g_8b6bb0.right = &g_8b6be0;
    for (line = 0; line < g_46cdc0; line++)
    {
        e = g_8b6c30[line].next;
        at = &g_59d230;
        if (e != &g_46cd78)
        {
            g_8b6c30[line].next = &g_46cd78;
        }
        while (e != &g_46cd78)
        {
            while (at->next->x < e->x)
            {
                at = at->next;
            }
            next = e->next;
            e->next = at->next;
            e->prev = at;
            at->next->prev = e;
            at->next = e;
            if (e->enter.face)
            {
                e->enter.face->left = e;
            }
            if (e->leave.face)
            {
                e->leave.face->right = e;
            }
            at = e;
            e = next;
            g_46cd70++;
        }

        g_8b6bb0.spanX = 0;
        g_8b6bb0.open = 1;
        for (e = g_59d230.next; e; e = e->next)
        {
            in = e->enter.face;
            if (in && ++in->open == 1)
            {
                depth = in->depth;
                f = g_8b6bb0.next;
                if (f->depth >= depth)
                {
                    g_8b6ba4->length = ((e->x + 0xffff) >> 16) - f->spanX;
                    in->spanX = (e->x + 0xffff) >> 16;
                    in->next = f;
                    f->prev = in;
                    g_8b6bb0.next = in;
                    in->prev = &g_8b6bb0;
                }
                else
                {
                    in->spanX = (e->x + 0xffff) >> 16;
                    do
                    {
                        f = f->next;
                    } while (f->depth < depth);
                    in->next = f;
                    in->prev = f->prev;
                    f->prev->next = in;
                    f->prev = in;
                }
            }
            out = e->leave.face;
            if (out && --out->open == 0)
            {
                g_8b6ba4->length = ((e->x + 0xffff) >> 16) - out->spanX;
                if (g_8b6ba4->length > 0 && out != &g_8b6bb0)
                {
                    g_59e220++;
                    g_8b6ba4->line = line;
                    g_8b6ba4->x = out->spanX;
                    g_8b6ba4->depth = out->depth;
                    g_8b6ba4->flags = out->flags;
                    if (g_8b6ba4->flags & POLY_TEXTURED)
                    {
                        g_8b6ba4->skipRight = 0;
                        g_8b6ba4->texture = out->texture;
                        g_8b6ba4->u1 = e->leave.u;
                        g_8b6ba4->v1 = e->leave.v;
                        g_8b6ba4->u0 = e->leave.face->left->enter.u;
                        g_8b6ba4->v0 = e->leave.face->left->enter.v;
                        g_8b6ba4->skipLeft = 0;
                    }
                    g_8b6ba4++;
                }
                out->next->prev = out->prev;
                out->prev->next = out->next;
            }
        }
        g_8b6ba4->x = 0;
        g_8b6ba4->flags = SPAN_NEXT_LINE;
        g_8b6ba4++;

        e = g_7ae900[line];
        if (e)
        {
            g_7ae900[line] = 0;
        }
        while (e)
        {
            e->prev->next = e->next;
            e->next->prev = e->prev;
            e = e->nextEnding;
        }

        e = g_59d230.next;
        while (e != &g_8b6be0)
        {
            next = e->next;
            e->x += e->dx;
            if (e->x < 0)
            {
                e->x = 0;
            }
            e->enter.u += e->enter.du;
            e->enter.v += e->enter.dv;
            e->leave.u += e->leave.du;
            e->leave.v += e->leave.dv;
            while (e->prev->x > e->x)
            {
                at = e->prev;
                at->next = e->next;
                e->next->prev = at;
                at->prev->next = e;
                e->prev = at->prev;
                e->next = at;
                at->prev = e;
            }
            e = next;
        }
    }
    g_8b6ba4->x = SPAN_END;
}

/* Draw an opaque textured span. The loop is assembly in the original too: it steps u and v with
   adc on al and ah, and packs four pixels with ror. */
/* NOT MATCHING: the original loads the texture through the span pointer that the compiler left in
   edi, and keeps the span in edx until after the first test. */
// STUB: 0x0040bb70
void sub_40bb70(u8 *dst, span_t *span)
{
    s32 total;
    s32 step;

    if (span->skipLeft < 0)
    {
        return;
    }
    g_47b628 = span->length;
    if (g_47b628 < 1)
    {
        return;
    }
    total = span->skipLeft + g_47b628 + span->skipRight;
    if (total == 0)
    {
        return;
    }
    g_47b61c = span->u0;
    g_47b618 = (span->u1 - g_47b61c) / total;
    g_47b620 = span->v0;
    g_47b62c = (span->v1 - g_47b620) / total;
    if (span->skipLeft)
    {
        g_47b61c += span->skipLeft * g_47b618;
        g_47b620 += span->skipLeft * g_47b62c;
    }
    step = g_47b618;
    g_47b618 = (u32)step >> 16;
    g_47b630 = step << 16;
    step = g_47b62c;
    g_47b62c = (u32)step >> 16;
    g_47b634 = step << 16;
    __asm   // asm: adc on al and ah, as a compiler never uses them
    {
        mov esi, dst
        mov edi, span
        mov edi, [edi]span_t.texture
        push ebp
         /* al = u, ah = v, high halves of ebx and edx = their fractions */
        mov eax, g_47b61c
        mov ecx, g_47b620
        mov bx, ax
        shl ebx, 16
        mov dx, cx
        shl edx, 16
        shr eax, 16
        shr ecx, 8
        and eax, 0ffh
        mov ah, ch
         /* a short span is drawn by the last loop only */
        cmp g_47b628, 4
        jle tail
        mov ecx, esi
        and ecx, 3
        je aligned
        cmp ecx, 4
        jge aligned
        inc ecx
        mov g_47b624, ecx
    lead: /* pixel by pixel, until dst is a multiple of four */
        mov cl, [edi + eax]
        add ebx, g_47b630
        adc al, byte ptr g_47b618
        add edx, g_47b634
        adc ah, byte ptr g_47b62c
        mov [esi], cl
        inc esi
        mov ecx, g_47b624
        inc g_47b624
        dec g_47b628
        cmp ecx, 4
        jl lead
    aligned:
        cmp g_47b628, 4
        jl tail
        mov ecx, g_47b628
        shr ecx, 2
        mov g_47b624, ecx
        shl ecx, 2
        sub g_47b628, ecx
    four: /* four pixels in ecx, stored at once */
        mov cl, [edi + eax]
        add ebx, g_47b630
        adc al, byte ptr g_47b618
        add edx, g_47b634
        adc ah, byte ptr g_47b62c
        add ebx, g_47b630
        mov ch, [edi + eax]
        adc al, byte ptr g_47b618
        add edx, g_47b634
        adc ah, byte ptr g_47b62c
        ror ecx, 16
        mov cl, [edi + eax]
        add ebx, g_47b630
        adc al, byte ptr g_47b618
        add edx, g_47b634
        adc ah, byte ptr g_47b62c
        add ebx, g_47b630
        mov ch, [edi + eax]
        adc al, byte ptr g_47b618
        add edx, g_47b634
        adc ah, byte ptr g_47b62c
        ror ecx, 16
        mov [esi], ecx
        add esi, 4
        mov ecx, g_47b624
        dec g_47b624
        jne four
    tail:
        mov ecx, g_47b628
        dec g_47b628
        test ecx, ecx
        jle done
    last: /* the rest */
        mov cl, [edi + eax]
        add ebx, g_47b630
        adc al, byte ptr g_47b618
        add edx, g_47b634
        adc ah, byte ptr g_47b62c
        mov [esi], cl
        inc esi
        mov ecx, g_47b628
        dec g_47b628
        test ecx, ecx
        jg last
    done:
        pop ebp
    }
}

/* Draw a masked textured span: pixels of colour 0 are left out. The loop is assembly in the
   original too, for the same reasons as in sub_40bb70. */
/* NOT MATCHING: as sub_40bb70. */
// STUB: 0x0040bdb0
void sub_40bdb0(u8 *dst, span_t *span)
{
    s32 width;
    s32 total;
    s32 count;
    s32 u;
    s32 v;
    s32 du;
    s32 dv;

    if (span->skipLeft < 0)
    {
        return;
    }
    width = span->length;
    if (width < 1)
    {
        return;
    }
    total = span->skipLeft + width + span->skipRight;
    if (total == 0)
    {
        return;
    }
    u = span->u0;
    du = (span->u1 - u) / total;
    v = span->v0;
    dv = (span->v1 - v) / total;
    if (span->skipLeft)
    {
        u += span->skipLeft * du;
        v += span->skipLeft * dv;
    }
    __asm   // asm: adc on al and ah, as a compiler never uses them
    {
        mov esi, dst
        mov edi, span
        mov edi, [edi]span_t.texture
         /* al = u, ah = v, bx and dx = their fractions */
        mov eax, u
        mov ecx, v
        mov bx, ax
        mov dx, cx
        shr eax, 16
        shr ecx, 8
        and eax, 0ffh
        mov ah, ch
        cmp width, 4
        jle tail
        mov ecx, esi
        and ecx, 3
        je aligned
        cmp ecx, 4
        jge aligned
        inc ecx
        mov count, ecx
    lead: /* pixel by pixel, until dst is a multiple of four */
        mov cl, [edi + eax]
        add bx, word ptr du
        adc al, byte ptr du + 2
        test cl, cl
        je lead_clear
        mov [esi], cl
    lead_clear:
        add dx, word ptr dv
        adc ah, byte ptr dv + 2
        inc esi
        mov ecx, count
        inc count
        dec width
        cmp ecx, 4
        jl lead
    aligned:
        cmp width, 4
        jl tail
        jge tail /* with the jl this always jumps, so the next loop is never used */
        mov ecx, width
        shr ecx, 2
        mov count, ecx
        shl ecx, 2
        sub width, ecx
    four: /* four pixels, without a test for texel 0 */
        mov cl, [edi + eax]
        add bx, word ptr du
        adc al, byte ptr du + 2
        add dx, word ptr dv
        adc ah, byte ptr dv + 2
        mov ch, [edi + eax]
        add bx, word ptr du
        adc al, byte ptr du + 2
        mov [esi], cx
        add dx, word ptr dv
        adc ah, byte ptr dv + 2
        add esi, 2
        mov cl, [edi + eax]
        add bx, word ptr du
        adc al, byte ptr du + 2
        add dx, word ptr dv
        adc ah, byte ptr dv + 2
        mov ch, [edi + eax]
        add bx, word ptr du
        adc al, byte ptr du + 2
        mov [esi], cx
        add dx, word ptr dv
        adc ah, byte ptr dv + 2
        add esi, 2
        mov ecx, count
        dec count
        jne four
    tail:
        mov ecx, width
        dec width
        test ecx, ecx
        jle done
    last: /* the rest */
        mov cl, [edi + eax]
        test cl, cl
        je last_clear
        mov [esi], cl
    last_clear:
        add bx, word ptr du
        adc al, byte ptr du + 2
        add dx, word ptr dv
        adc ah, byte ptr dv + 2
        inc esi
        mov ecx, width
        dec width
        test ecx, ecx
        jg last
    done:
    }
}

/* Draw a span of a single colour. */
// FUNCTION: 0x0040bf60
void sub_40bf60(u8 *dst, span_t *span)
{
    s32 colour;
    s32 length;
    s32 i;

    colour = span->flags & 0xff;
    length = span->length;
    if (length > 4)
    {
        i = (s32)dst & 3;
        if (i)
        {
            while (i++ < 4)
            {
                *dst++ = colour;
                length--;
            }
        }
        colour |= colour << 8;
        colour |= colour << 16;
        while (length >= 4)
        {
            *(u32 *)dst = colour;
            dst += 4;
            length -= 4;
        }
    }
    while (length-- > 0)
    {
        *dst++ = colour;
    }
}

/* Draw all spans: first those of the opaque faces, then the masked ones. */
// FUNCTION: 0x0040bfe0
void sub_40bfe0(u8 *frame, s32 pitch)
{
    span_t *span;
    u8 *line;

    line = frame;
    if (g_46cdf0)
    {
        for (span = g_59e330; span->x != SPAN_END; span++)
        {
            if (span->flags == SPAN_NEXT_LINE)
            {
                line += pitch;
            }
            else
            {
                g_46cd6c++;
                if (span->flags & POLY_TEXTURED)
                {
                    sub_40bb70(line + span->x, span);
                }
                else
                {
                    sub_40bf60(line + span->x, span);
                }
            }
        }
        for (span++; span->x != SPAN_END; span++)
        {
            if (span->flags == SPAN_NEXT_LINE)
            {
                frame += pitch;
            }
            else
            {
                sub_40bdb0(frame + span->x, span);
                g_46cd6c++;
            }
        }
    }
    else
    {
        for (span = g_59e330; span->x != SPAN_END; span++)
        {
            if (span->flags == SPAN_NEXT_LINE)
            {
                line += pitch;
            }
            else
            {
                g_46cd6c++;
                if (span->flags & POLY_TEXTURED)
                {
                    sub_40bb70(line + span->x, span);
                }
                else if (span->flags)
                {
                    sub_40bf60(line + span->x, span);
                }
            }
        }
        for (span++; span->x != SPAN_END; span++)
        {
            if (span->flags == SPAN_NEXT_LINE)
            {
                frame += pitch;
            }
            else
            {
                sub_40bdb0(frame + span->x, span);
                g_46cd6c++;
            }
        }
    }
}

#define DOUBLE_PIXEL(c) (((c) << 8) | (c))

/* Draw an image at twice its size. */
// FUNCTION: 0x0040c110
void sub_40c110(image_t *image, s16 x, s16 y, s32 depth)
{
    u16 flags;
    u8 *below;
    s32 height;
    u8 *dst;
    s32 u;
    s32 width;
    u8 *texel;
    u16 *line2;
    u8 *src;
    s32 v;
    s32 i;
    s32 j;
    u16 *line1;

    dst = g_59d274;
    if (image->flags.all & IMAGE_DOUBLE)
    {
        sub_40c4e0(image, x, y, depth);
        return;
    }
    if (g_4734c8)
    {
        if (image->flags.all & POLY_SHADED)
        {
            sub_443cf0(image, x, y, 1, depth, g_46cdf8);
        }
        else
        {
            sub_443cf0(image, x, y, 1, depth, 0);
        }
        return;
    }
    if (g_59d274 == 0)
    {
        return;
    }
    flags = ((image->flags.all >> 2) & POLY_MASKED) | image->flags.all;
    u = image->u;
    v = image->v;
    width = image->size.w;
    height = image->size.h;
    if (y < 0)
    {
        if (y + image->size.h < 0)
        {
            return;
        }
        v -= y;
        height += y;
        y = 0;
    }
    else
    {
        if (y >= g_46cdc0 / 2)
        {
            return;
        }
        if (y + image->size.h > g_46cdc0 / 2)
        {
            height = g_46cdc0 / 2 - y;
        }
    }
    if (x < 0)
    {
        if (x + image->size.w < 0)
        {
            return;
        }
        u -= x;
        width += x;
        x = 0;
    }
    else
    {
        if (x >= g_46cdbc / 2)
        {
            return;
        }
        if (x + image->size.w > g_46cdbc / 2)
        {
            width = g_46cdbc / 2 - x;
        }
    }
    x *= 2;
    y *= 2;
    if (flags & POLY_TEXTURED)
    {
        src = g_levelData.pages[flags & 0xff];
        if (src == 0)
        {
            return;
        }
        src += (v << 8) + u;
        dst += y * g_8b6c24 + x;
        if (flags & POLY_MASKED)
        {
            for (j = height; j > 0; j--)
            {
                line1 = (u16 *)dst;
                line2 = line1 + (g_8b6c24 >> 1);
                texel = src;
                for (i = width; i > 0; i--)
                {
                    if (*texel)
                    {
                        *line1 = DOUBLE_PIXEL(*texel);
                        *line2 = DOUBLE_PIXEL(*texel);
                    }
                    texel++;
                    line1++;
                    line2++;
                }
                dst += g_8b6c24 * 2;
                src += 256;
            }
        }
        else
        {
            for (j = height; j > 0; j--)
            {
                line1 = (u16 *)dst;
                line2 = line1 + (g_8b6c24 >> 1);
                texel = src;
                for (i = width; i > 0; i--)
                {
                    *line1++ = DOUBLE_PIXEL(*texel);
                    *line2++ = DOUBLE_PIXEL(*texel);
                    texel++;
                }
                dst += g_8b6c24 * 2;
                src += 256;
            }
        }
    }
    else
    {
        dst += y * g_8b6c24 + x;
        if (flags & POLY_DARKEN)
        {
            for (j = 0; j < height; j++)
            {
                below = dst + g_8b6c24;
                for (i = 0; i < width * 2; i++)
                {
                    dst[i] = g_59e230[dst[i]];
                    below[i] = g_59e230[below[i]];
                }
                dst += g_8b6c24 * 2;
            }
        }
        else
        {
            for (j = 0; j < height; j++)
            {
                line1 = (u16 *)dst;
                line2 = line1 + (g_8b6c24 >> 1);
                memset(line1, flags & 0xff, width * 2);
                memset(line2, flags & 0xff, width * 2);
                dst += g_8b6c24 * 2;
            }
        }
    }
}

/* Draw an image at its real size. */
// FUNCTION: 0x0040c4e0
void sub_40c4e0(image_t *image, s16 x, s16 y, s32 depth)
{
    u8 *dst;
    s32 v;
    s32 i;
    u8 *src;
    s32 w;
    u16 flags;
    s32 h;
    s32 j;
    s32 u;

    dst = g_59d274;
    if (g_4734c8)
    {
        if (image->flags.all & POLY_SHADED)
        {
            sub_443cf0(image, x, y, 0, depth, g_46cdf8);
        }
        else
        {
            sub_443cf0(image, x, y, 0, depth, 0);
        }
        return;
    }
    flags = ((image->flags.all >> 2) & POLY_MASKED) | image->flags.all;
    u = image->u;
    v = image->v;
    w = image->size.w;
    h = image->size.h;
    if (y < 0)
    {
        if (y + image->size.h < 0)
        {
            return;
        }
        v -= y;
        h += y;
        y = 0;
    }
    else
    {
        if (y >= g_46cdc0)
        {
            return;
        }
        if (y + image->size.h > g_46cdc0)
        {
            h = g_46cdc0 - y;
        }
    }
    if (x < 0)
    {
        if (x + image->size.w < 0)
        {
            return;
        }
        u -= x;
        w += x;
        x = 0;
    }
    else
    {
        if (x >= g_46cdbc)
        {
            return;
        }
        if (x + image->size.w > g_46cdbc)
        {
            w = g_46cdbc - x;
        }
    }
    if (flags & POLY_TEXTURED)
    {
        src = g_levelData.pages[flags & 0xff];
        if (src == 0)
        {
            return;
        }
        src += (v << 8) + u;
        dst += y * g_8b6c24 + x;
        if (flags & POLY_MASKED)
        {
            for (j = 0; j < h; j++)
            {
                for (i = 0; i < w; i++)
                {
                    if (src[i])
                    {
                        dst[i] = src[i];
                    }
                }
                dst += g_8b6c24;
                src += 256;
            }
        }
        else
        {
            for (j = 0; j < h; j++)
            {
                memcpy(dst, src, w);
                dst += g_8b6c24;
                src += 256;
            }
        }
    }
    else
    {
        dst += y * g_8b6c24 + x;
        if (flags & POLY_DARKEN)
        {
            for (j = 0; j < h; j++)
            {
                for (i = 0; i < w; i++)
                {
                    dst[i] = g_59e230[dst[i]];
                }
                dst += g_8b6c24;
            }
        }
        else
        {
            for (j = 0; j < h; j++)
            {
                for (i = 0; i < w; i++)
                {
                    dst[i] = (u8)flags;
                }
                dst += g_8b6c24;
            }
        }
    }
}

/* Hide the masked spans behind the opaque ones: copy the visible parts of each to the end of the
   opaque list. */
// FUNCTION: 0x0040c750
void sub_40c750(void)
{
    span_t *out;
    span_t *span;
    s32 start;
    s32 end;
    s32 x;

    out = g_594d50;
    start = -1;
    for (g_8b6ba4 = g_6fdc30; g_8b6ba4->x != SPAN_END; g_8b6ba4++)
    {
        if (g_8b6ba4->flags == SPAN_NEXT_LINE)
        {
            *out++ = *g_8b6ba4;
        }
        else
        {
            end = g_8b6ba4->x + g_8b6ba4->length;
            for (span = g_59da50[g_8b6ba4->line]; span->flags != SPAN_NEXT_LINE; span++)
            {
                x = span->x;
                if (x > end)
                {
                    break;
                }
                if (x + span->length > g_8b6ba4->x)
                {
                    if (start == -1)
                    {
                        if (span->depth > g_8b6ba4->depth)
                        {
                            start = g_8b6ba4->x > x ? g_8b6ba4->x : x;
                        }
                    }
                    else if (span->depth <= g_8b6ba4->depth)
                    {
                        *out++ = *g_8b6ba4;
                        out[-1].x = start;
                        out[-1].skipLeft += start - g_8b6ba4->x;
                        out[-1].skipRight += g_8b6ba4->x + g_8b6ba4->length - x;
                        out[-1].length = x - start;
                        start = -1;
                    }
                }
            }
            if (start != -1)
            {
                *out = *g_8b6ba4;
                out->x = start;
                out->skipLeft += start - g_8b6ba4->x;
                out->length += g_8b6ba4->x - start;
                out++;
                start = -1;
            }
        }
    }
    out->x = SPAN_END;
}

/* Find the palette entry nearest to a colour. */
// FUNCTION: 0x0040c8d0
s32 sub_40c8d0(u8 r, u8 g, u8 b)
{
    s32 d;
    s32 distance;
    s32 best;
    u32 i;
    s32 bestDistance;
    u8 *entry;

    best = 0;
    bestDistance = 255 * 255 * 3;
    entry = (u8 *)g_levelData.palette;
    for (i = 0; i < 256; i++)
    {
        d = r - entry[2];
        distance = d * d;
        d = g - entry[1];
        distance += d * d;
        d = b - entry[0];
        distance += d * d;
        if (distance < bestDistance)
        {
            bestDistance = distance;
            best = i;
        }
        entry += 4;
    }
    return best;
}

/* Make the table that darkens colours to 3/5. */
// FUNCTION: 0x0040c960
void sub_40c960(void)
{
    u8 *entry;
    s16 r, g, b;
    s32 i;

    for (i = 0; i < 256; i++)
    {
        entry = &((u8 *)g_levelData.palette)[i * 4];
        b = entry[0] * 3 / 5;
        g = entry[1] * 3 / 5;
        r = entry[2] * 3 / 5;
        g_59e230[i] = sub_40c8d0(r, g, b);
    }
}

/* Set the screen size. */
// FUNCTION: 0x0040c9c0
void sub_40c9c0(s32 width, s32 height)
{
    g_46cdbc = width;
    g_46cdc0 = height;
    SetGeomOffset(width >> 1, height >> 1);
    if (!g_4734c8)
    {
        sub_40b2b0();
    }
}

/* Reset the statistics. */
// FUNCTION: 0x0040c9f0
void sub_40c9f0(void)
{
    g_46cd60 = 0;
    g_46cd64 = 0;
    g_46cd68 = 0;
    g_46cd6c = 0;
    g_46cd70 = 0;
}

/* Start a frame. */
// FUNCTION: 0x0040ca10
void sub_40ca10(u8 *frame, s32 pitch)
{
    g_59d274 = frame;
    g_8b6c24 = pitch;
    g_8b6bd8 = g_810b60;
    g_594d4c = g_7af0d0;
    g_8b6ba0 = 0;
    g_59e220 = 0;
    g_8b6ba4 = g_59e330;
    sub_40b2b0();
    sub_40c9f0();
    g_8b6bdc = timeGetTime();
    g_810b50 = sub_447c50();
    if (g_netActive)
    {
        sub_423040();
    }
}

/* Finish a frame: make the spans and draw them. */
// FUNCTION: 0x0040ca80
void sub_40ca80(u8 *frame, s32 pitch)
{
    if (g_810b50 & 0x40)
    {
        return;
    }
    g_46cd68 = timeGetTime() - g_8b6bdc;
    g_8b6bdc = timeGetTime();
    sub_40b2f0();
    if (g_8b6ba0)
    {
        sub_40b7c0();
    }
    g_46cd64 = timeGetTime() - g_8b6bdc;
    if (g_59e220)
    {
        sub_40c750();
    }
    else
    {
        g_8b6ba4 = g_594d50;
        g_8b6ba4->x = SPAN_END;
    }
    g_8b6bdc = timeGetTime();
    if (frame)
    {
        sub_40bfe0(frame, pitch);
    }
    g_46cd60 = timeGetTime() - g_8b6bdc;
}

// FUNCTION: 0x0040cb20
s32 sub_40cb20(u8 *frame, s32 pitch)
{
    g_depthBias = 1000;
    if (!(g_810b50 & 0x20))
    {
        sub_4488f0();
    }
    return g_810b50;
}

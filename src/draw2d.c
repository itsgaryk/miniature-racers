/* draw2d.c -- 2D draw list */

#include <string.h>

#include "loader.h"
#include "draw2d.h"
#include "directx.h"
#include "gamemath.h"
#include "geometry.h"
#include "raster.h"

// GLOBAL: 0x00470a08
s32 g_470a08 = 1;
// GLOBAL: 0x00470a10
spriteDef_t g_470a10 = { 101, 31, { 1, 1, 1 }, 0, 18 };
// GLOBAL: 0x00470a20
s32 g_470a20[8] = { -0x7f7f80, 0, -0x7f7f80, 0, -0x7f7f80, 0, -0x7f7f80, 0 };

// GLOBAL: 0x004d1a00
image_t g_4d1a00[128];
// GLOBAL: 0x004f3210
prim_t g_4f3210[1024];
// GLOBAL: 0x0051b86c
s32 g_51b86c;
// GLOBAL: 0x0051b870
s32 g_51b870;
// GLOBAL: 0x0052007c
image_t *g_52007c;
// GLOBAL: 0x00520080
s32 g_520080;

// GLOBAL: 0x0051b874
s32 g_51b874;
// GLOBAL: 0x0051fc78
prim_t *g_51fc78;
// GLOBAL: 0x00543570
prim_t *g_543570[DEPTH_MAX + 1];

/* Queue a sprite at a depth. */
// FUNCTION: 0x0043c1b0
void sub_43c1b0(image_t *spr, s32 depth, s32 x, s32 y)
{
    if (spr->flags.all & IMAGE_DOUBLE)
    {
        x += g_51b86c * 2;
        y += g_51b870 * 2;
    }
    else
    {
        x += g_51b86c;
        y += g_51b870;
    }
    g_51fc78->spr = spr;
    g_51fc78->x = x;
    g_51fc78->y = y;
    if (depth > DEPTH_MAX)
    {
        depth = DEPTH_MAX;
    }
    if (depth < 0)
    {
        depth = 0;
    }
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;
}

/* Queue a panel made of four sprites, with a backing sprite from frame 4 up. */
// FUNCTION: 0x0043c240
void sub_43c240(s32 depth, s32 x, s32 y, s32 frame)
{
    image_t *spr;

    spr = g_levelData.images + g_levelData.groups->first[15];
    if (depth > DEPTH_MAX)
    {
        depth = DEPTH_MAX;
    }
    if (depth < 0)
    {
        depth = 0;
    }
    if (frame >= 4)
    {
        sub_43c3b0(&g_470a10, depth, x + 2, y + 4);
    }
    g_51fc78->spr = &spr[frame];
    g_51fc78->x = x;
    g_51fc78->y = y;
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;

    g_51fc78->spr = &spr[frame + 8];
    g_51fc78->x = x;
    g_51fc78->y = y + 34;
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;

    g_51fc78->spr = &spr[frame + 16];
    g_51fc78->x = x;
    g_51fc78->y = y + 4;
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;

    g_51fc78->spr = &spr[frame + 24];
    g_51fc78->x = x + 104;
    g_51fc78->y = y + 4;
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;
}

/* Build a one-off sprite from a template and queue it. */
// FUNCTION: 0x0043c3b0
void sub_43c3b0(spriteDef_t *def, s32 depth, s32 x, s32 y)
{
    x += g_51b86c;
    y += g_51b870;
    g_51fc78->spr = g_52007c;
    g_51fc78->x = x;
    g_51fc78->y = y;
    g_52007c->size.w = def->w;
    g_52007c->size.h = def->h;
    if (def->unk_b)
    {
        g_52007c->flags.all = 0x2400;
    }
    else
    {
        g_52007c->flags.all = def->flags;
    }
    if (depth > DEPTH_MAX)
    {
        depth = DEPTH_MAX;
    }
    if (depth < 0)
    {
        depth = 0;
    }
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;
    g_52007c++;
}

/* Same, with the sprite described by the arguments. */
// FUNCTION: 0x0043c470
void sub_43c470(u32 flags, s32 depth, s32 x, s32 y, s32 w, s32 h)
{
    x += g_51b86c;
    y += g_51b870;
    g_51fc78->spr = g_52007c;
    g_51fc78->x = x;
    g_51fc78->y = y;
    g_52007c->size.w = w;
    g_52007c->size.h = h;
    g_52007c->flags.all = flags;
    if (depth > DEPTH_MAX)
    {
        depth = DEPTH_MAX;
    }
    if (depth < 0)
    {
        depth = 0;
    }
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;
    g_52007c++;
}

/* Draw the buckets on one side of g_470a08. */
// FUNCTION: 0x0043c520
void sub_43c520(s32 firstPass)
{
    s32 i, first, last, z;

    if (g_51b874)
    {
        if (firstPass)
        {
            first = 0;
            last = g_470a08;
        }
        else
        {
            first = g_470a08 + 1;
            last = 0xff;
        }
        for (i = first; i < last; i++)
        {
            z = i * 128;
            for (g_51fc78 = g_543570[i]; g_51fc78; g_51fc78 = g_51fc78->next, z++)
            {
                if (g_520080)
                {
                    sub_40c110(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                }
                else if (g_51fc78->spr->flags.all & IMAGE_FLAG_1000)
                {
                    sub_40c110(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                }
                else
                {
                    sub_40c4e0(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                }
            }
        }
    }
    else
    {
        if (firstPass)
        {
            last = g_470a08;
            first = 0;
        }
        else
        {
            last = 0xff;
            first = g_470a08 + 1;
        }
        for (i = last; i >= first; i--)
        {
            z = i * 200;
            for (g_51fc78 = g_543570[i]; g_51fc78; g_51fc78 = g_51fc78->next, z--)
            {
                if (g_520080)
                {
                    sub_40c110(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                }
                else if (g_51fc78->spr->flags.all & IMAGE_FLAG_1000)
                {
                    sub_40c110(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                }
                else
                {
                    sub_40c4e0(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                }
            }
        }
    }
}

/* Empty the draw list. */
// FUNCTION: 0x0043c6d0
void sub_43c6d0(void)
{
    /* BUG: the last bucket, DEPTH_MAX, is not cleared */
    memset(g_543570, 0, DEPTH_MAX * sizeof(prim_t *));
    g_51fc78 = g_4f3210;
    g_52007c = g_4d1a00;
}

/* Set the draw offset. */
// FUNCTION: 0x0043c700
void sub_43c700(s32 x, s32 y)
{
    g_51b86c = x;
    g_51b870 = y;
}

/* Set the projection distance from a field of view and screen size. */
// FUNCTION: 0x0043c710
void sub_43c710(s32 degrees, s32 width, s32 height)
{
    s32 half, distance;

    half = (degrees << 12) / 360 / 2;
    distance = Cos(half) * width / (Sin(half) * 2);
    if (distance == 0)
    {
        distance = 1;
    }
    SetGeomScreen(distance);
    SetGeomOffset(width / 2, height / 2);
}

/* Copy the flagged entries, deepest first, into a list ended by a null next. */
// FUNCTION: 0x0043c780
void sub_43c780(prim_t *out)
{
    s32 i;
    prim_t *p;

    for (i = 0xff; i > 0; i--)
    {
        for (p = g_543570[i]; p; p = p->next)
        {
            if (p->spr->flags.all & IMAGE_FLAG_8000)
            {
                *out = *p;
                out->next = (prim_t *)1;        /* not a link: marks a used entry */
                out++;
            }
        }
    }
    out->next = 0;
}

/* Draw a list made by sub_43c780. */
// FUNCTION: 0x0043c7e0
void sub_43c7e0(prim_t *p)
{
    s32 z;

    for (z = 60000; p->next; z--, p++)
    {
        if (p->spr->flags.all & IMAGE_FLAG_1000)
        {
            sub_443cf0(p->spr, p->x, p->y, 1, z, g_470a20);
        }
        else
        {
            sub_443cf0(p->spr, p->x, p->y, 0, z, g_470a20);
        }
    }
}

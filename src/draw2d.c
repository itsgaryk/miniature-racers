/* 2D draw list (0x43c1b0 - 0x43c821). */
#include <string.h>
#include "draw2d.h"

/* Queue a sprite at a depth. */
void sub_43c1b0(Sprite *spr, int depth, int x, int y)
{
    if (spr->flags & SPRITE_DOUBLE) {
        x += g_51b86c * 2;
        y += g_51b870 * 2;
    } else {
        x += g_51b86c;
        y += g_51b870;
    }
    g_51fc78->spr = spr;
    g_51fc78->x = x;
    g_51fc78->y = y;
    if (depth > DEPTH_MAX) depth = DEPTH_MAX;
    if (depth < 0) depth = 0;
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;
}

/* Queue a panel made of four sprites, with a backing sprite from frame 4 up. */
void sub_43c240(int depth, int x, int y, int frame)
{
    Sprite *spr;

    spr = g_5934e4 + g_5940fc->unk_3c;
    if (depth > DEPTH_MAX) depth = DEPTH_MAX;
    if (depth < 0) depth = 0;
    if (frame >= 4)
        sub_43c3b0(&g_470a10, depth, x + 2, y + 4);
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
void sub_43c3b0(SpriteDef *def, int depth, int x, int y)
{
    x += g_51b86c;
    y += g_51b870;
    g_51fc78->spr = g_52007c;
    g_51fc78->x = x;
    g_51fc78->y = y;
    g_52007c->w = def->w;
    g_52007c->h = def->h;
    if (def->unk_b)
        g_52007c->flags = 0x2400;
    else
        g_52007c->flags = def->flags;
    if (depth > DEPTH_MAX) depth = DEPTH_MAX;
    if (depth < 0) depth = 0;
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;
    g_52007c++;
}

/* Same, with the sprite described by the arguments. */
void sub_43c470(unsigned int flags, int depth, int x, int y, int w, int h)
{
    x += g_51b86c;
    y += g_51b870;
    g_51fc78->spr = g_52007c;
    g_51fc78->x = x;
    g_51fc78->y = y;
    g_52007c->w = w;
    g_52007c->h = h;
    g_52007c->flags = flags;
    if (depth > DEPTH_MAX) depth = DEPTH_MAX;
    if (depth < 0) depth = 0;
    g_51fc78->next = g_543570[depth];
    g_543570[depth] = g_51fc78;
    g_51fc78++;
    g_52007c++;
}

/* Draw the buckets on one side of g_470a08. */
/* NOT MATCHING: the descending loop's entry test is cmp edi,ecx/jl, original cmp ecx,edi/jg (98.6%) */
void sub_43c520(int first_pass)
{
    int i, first, last, z;

    if (g_51b874) {
        if (first_pass) {
            first = 0;
            last = g_470a08;
        } else {
            first = g_470a08 + 1;
            last = 0xff;
        }
        for (i = first; i < last; i++) {
            z = i * 128;
            for (g_51fc78 = g_543570[i]; g_51fc78; g_51fc78 = g_51fc78->next, z++) {
                if (g_520080)
                    sub_40c110(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                else if (g_51fc78->spr->flags & SPRITE_FLAG_1000)
                    sub_40c110(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                else
                    sub_40c4e0(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
            }
        }
    } else {
        if (first_pass) {
            last = g_470a08;
            first = 0;
        } else {
            last = 0xff;
            first = g_470a08 + 1;
        }
        for (i = last; i >= first; i--) {
            z = i * 200;
            for (g_51fc78 = g_543570[i]; g_51fc78; g_51fc78 = g_51fc78->next, z--) {
                if (g_520080)
                    sub_40c110(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                else if (g_51fc78->spr->flags & SPRITE_FLAG_1000)
                    sub_40c110(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
                else
                    sub_40c4e0(g_51fc78->spr, g_51fc78->x, g_51fc78->y, z);
            }
        }
    }
}

/* Empty the draw list. */
void sub_43c6d0(void)
{
    memset(g_543570, 0, DEPTH_MAX * sizeof(Prim *));
    g_51fc78 = g_4f3210;
    g_52007c = g_4d1a00;
}

/* Set the draw offset. */
void sub_43c700(int x, int y)
{
    g_51b86c = x;
    g_51b870 = y;
}

/* Set the projection distance from a field of view and screen size. */
void sub_43c710(int degrees, int width, int height)
{
    int half, distance;

    half = (degrees << 12) / 360 / 2;
    distance = sub_4295b0(half) * width / (sub_429550(half) * 2);
    if (distance == 0)
        distance = 1;
    sub_448f90(distance);
    sub_448f80(width / 2, height / 2);
}

/* Copy the flagged entries, deepest first, into a list ended by a null next. */
void sub_43c780(Prim *out)
{
    int i;
    Prim *p;

    for (i = 0xff; i > 0; i--) {
        for (p = g_543570[i]; p; p = p->next) {
            if (p->spr->flags & SPRITE_FLAG_8000) {
                *out = *p;
                out->next = (Prim *)1;
                out++;
            }
        }
    }
    out->next = 0;
}

/* Draw a list made by sub_43c780. */
void sub_43c7e0(Prim *p)
{
    int z;

    for (z = 60000; p->next; z--, p++) {
        if (p->spr->flags & SPRITE_FLAG_1000)
            sub_443cf0(p->spr, p->x, p->y, 1, z, g_470a20);
        else
            sub_443cf0(p->spr, p->x, p->y, 0, z, g_470a20);
    }
}

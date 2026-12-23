/* tween.c -- values that glide, to move menus on and off the screen */

#include "menu.h"
#include "tween.h"

// GLOBAL: 0x004732b0
u8 g_4732b0 = 0;
// GLOBAL: 0x004739c8
s8 g_4739c8[BOUNCE_FRAMES] = { 3, 6, 6, 3, 0, 2, 4, 4, 2, 0, 1, 2, 2, 1, 0, 1, 0 };

// GLOBAL: 0x005171bc
tween_t g_5171bc[MAX_TWEENS];

// FUNCTION: 0x00458010
s32 sub_458010(u8 id)
{
    tween_t *t = &g_5171bc[id];

    if (t->hold)
        return t->frame < t->frames + 3;
    return t->frame < t->frames;
}

// FUNCTION: 0x00458060
s16 sub_458060(u8 id)
{
    tween_t *t = &g_5171bc[id];
    s16 v;
    u16 f;
    s16 n;

    f = t->frame;
    if (f >= t->frames)
        f = t->frames;
    if (t->delay)
    {
        t->delay--;
        return t->start;
    }
    switch (t->curve)
    {
    case TWEEN_LINEAR:
        v = (u8)f;
        break;
    case TWEEN_BOUNCE:
        if ((u8)f > t->frames - BOUNCE_FRAMES)
        {
            v = g_4739c8[(u8)f - t->frames + BOUNCE_FRAMES - 1] * t->sign;
            t->step = 0x1000;
        }
        else
            v = t->frames - (u8)f - BOUNCE_FRAMES;
        break;
    case TWEEN_SLOW_IN:
        n = t->frames - (u8)f;
        v = (n + 1) * n / 2;
        break;
    case TWEEN_SLOW_OUT:
        n = (u8)f;
        v = (n + 1) * n / 2;
        break;
    case TWEEN_SLOW_BOUNCE:
        if ((u8)f > t->frames - BOUNCE_FRAMES)
        {
            v = g_4739c8[(u8)f - t->frames + BOUNCE_FRAMES - 1] * t->sign;
            t->step = 0x1000;
        }
        else
        {
            n = t->frames - (u8)f - BOUNCE_FRAMES;
            v = (n + 1) * n / 2;
        }
        break;
    }
    if (t->frame < t->frames + 3)
        t->frame++;
    if (t->curve != TWEEN_BOUNCE && (u8)f >= t->frames)
        return t->end;
    return t->step * v / 0x1000 + t->origin;
}

// FUNCTION: 0x00458210
void sub_458210(u8 *id, s32 curve, s32 frames, s32 delay, s32 start, s32 end, u8 hold)
{
    tween_t *t;
    s16 sum = (frames + 1) * frames / 2;

    if (*id < MAX_TWEENS && g_5171bc[*id].checksum == sub_4583b0(*id) && g_5171bc[*id].owner == id)
        g_5171bc[*id].curve = TWEEN_FREE;
    *id = sub_4583d0();
    t = &g_5171bc[*id];
    switch (curve)
    {
    case TWEEN_LINEAR:
        t->step = ((end - start) << 12) / frames;
        t->origin = start;
        break;
    case TWEEN_BOUNCE:
        t->step = ((start - end) << 12) / frames;
        frames += BOUNCE_FRAMES;
        t->origin = end;
        break;
    case TWEEN_SLOW_IN:
        t->step = ((start - end) << 12) / sum;
        t->origin = end;
        break;
    case TWEEN_SLOW_OUT:
        t->step = ((end - start) << 12) / sum;
        t->origin = start;
        break;
    case TWEEN_SLOW_BOUNCE:
        t->step = ((start - end) << 12) / sum;
        t->origin = end;
        frames += BOUNCE_FRAMES;
        break;
    }
    t->curve = curve;
    t->frames = frames;
    t->sign = t->step >= 0 ? 1 : -1;
    t->hold = hold;
    t->start = start;
    t->end = end;
    t->delay = delay;
    t->owner = id;
    t->frame = 0;
    t->checksum = sub_4583b0(*id);
}

// STUB: 0x004583b0
u8 sub_4583b0(u8 id)
{
    u8 *p = (u8 *)&g_5171bc[id];
    u8 sum = id;
    s32 i;
    for (i = 0; i < 20; i++)
        sum |= *p++;
    return sum;
}

// FUNCTION: 0x004583d0
u8 sub_4583d0(void)
{
    s32 i;
    for (i = 0; i < MAX_TWEENS; i++)
    {
        if (g_5171bc[g_4732b0].curve == TWEEN_FREE)
            break;
        g_4732b0 = (g_4732b0 + 1) % MAX_TWEENS;
    }
    return g_4732b0;
}

// FUNCTION: 0x00458410
void sub_458410(void)
{
    s32 i;
    for (i = 0; i < MAX_TWEENS; i++)
        g_5171bc[i].curve = TWEEN_FREE;
}

#include "frontend.h"

#define BOUNCE_FRAMES 17

extern Tween g_5171BC[MAX_TWEENS];
extern u8 g_4732B0;
extern s8 g_4739C7[BOUNCE_FRAMES];

u8 sub_4583B0(u8 id);
u8 sub_4583D0(void);

int sub_458010(u8 id)
{
    Tween *t = &g_5171BC[id];

    if (t->hold)
        return t->frame < t->frames + 3;
    return t->frame < t->frames;
}

s16 sub_458060(u8 id)
{
    Tween *t = &g_5171BC[id];
    s16 v;
    u16 f;
    s16 n;

    f = t->frame;
    if (f >= t->frames) f = t->frames;
    if (t->delay) {
        t->delay--;
        return t->start;
    }
    switch (t->curve) {
    case TWEEN_LINEAR:
        v = (u8)f;
        break;
    case TWEEN_BOUNCE:
        if ((u8)f > t->frames - BOUNCE_FRAMES) {
            v = g_4739C7[(u8)f - t->frames + BOUNCE_FRAMES] * t->sign;
            t->step = 0x1000;
        } else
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
        if ((u8)f > t->frames - BOUNCE_FRAMES) {
            v = g_4739C7[(u8)f - t->frames + BOUNCE_FRAMES] * t->sign;
            t->step = 0x1000;
        } else {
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

void sub_458210(u8 *id, int curve, int frames, int delay, int start, int end, u8 hold)
{
    Tween *t;
    s16 sum = (frames + 1) * frames / 2;

    if (*id < MAX_TWEENS && g_5171BC[*id].checksum == sub_4583B0(*id) && g_5171BC[*id].owner == id)
        g_5171BC[*id].curve = TWEEN_FREE;
    *id = sub_4583D0();
    t = &g_5171BC[*id];
    switch (curve) {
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
    t->checksum = sub_4583B0(*id);
}

u8 sub_4583B0(u8 id)
{
    u8 *p = (u8 *)&g_5171BC[id];
    u8 sum = id;
    int i;
    for (i = 0; i < 20; i++)
        sum |= *p++;
    return sum;
}

u8 sub_4583D0(void)
{
    int i;
    for (i = 0; i < MAX_TWEENS; i++) {
        if (g_5171BC[g_4732B0].curve == TWEEN_FREE)
            break;
        g_4732B0 = (g_4732B0 + 1) % MAX_TWEENS;
    }
    return g_4732B0;
}

void sub_458410(void)
{
    int i;
    for (i = 0; i < MAX_TWEENS; i++)
        g_5171BC[i].curve = TWEEN_FREE;
}

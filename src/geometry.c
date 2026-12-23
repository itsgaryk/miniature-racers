/* geometry.c -- vectors, matrices, projection, lights */

#include <string.h>
#include <windows.h>
#include "hud.h"
#include "geometry.h"
#include "game.h"
#include "racehud.h"
#include "loader.h"
#include "music.h"
#include "raceflow.h"
#include "raster.h"
#include "results.h"
#include "sound.h"
#include "trackobj.h"
#include "view.h"
#include "winmain.h"

// FUNCTION: 0x00448990
void sub_448990(u32 buttons)
{
    u32 pressed;
    s32 i;

    pressed = buttons & ~g_471e60;
    g_471e60 = buttons;
    if (pressed == 0)
    {
        return;
    }
    if (g_471e5c == -1)
    {
        for (i = 0; i < 3; i++)
        {
            if (g_471df8[i][0] == pressed)
            {
                g_471e58 = 1;
                g_471e5c = i;
            }
        }
        return;
    }
    if (g_471df8[g_471e5c][g_471e58] == pressed)
    {
        g_471e58++;
        if (g_471e58 != 8)
        {
            return;
        }
        sub_41d070(1, 0, 0, 128, 0);
        switch (g_471e5c)
        {
        case 0:
            g_race.unk_180 = 1;
            g_race.unk_164 = g_race.unk_164 == 0;
            sub_40e430();
            break;
        case 1:
            g_race.unk_184 = 1;
            g_race.unk_168 = g_race.unk_168 == 0;
            break;
        case 2:
            g_race.unk_18c = 1;
            g_race.unk_170 = g_race.unk_170 == 0;
            break;
        }
        g_game->unk_65[0] = 1;
        g_471e58 = 0;
        g_471e5c = -1;
        return;
    }
    g_471e58 = 0;
    g_471e5c = -1;
}

// FUNCTION: 0x00448ad0
void sub_448ad0(void)
{
    sub_450fd0(g_game->gameType == 9);
    if (g_race.unk_11c)
    {
        sub_448990(sub_450eb0());
    }
    if (g_race.unk_130 && (sub_4512c0() || (sub_450eb0() & 0x7fff)))
    {
        g_race.unk_dc = g_race.unk_10c = 1;
    }
}

// FUNCTION: 0x00448b30
void sub_448b30(void)
{
    screenPoint_t position;

    if (!g_race.unk_124)
    {
        sub_45f150();
        sub_45f020();
        g_race.unk_124 = 1;
        if (g_4734cc)
        {
            position.x = 160;
            position.y = 270;
            sub_420bd0("PAUSED", 303, -1);
        }
        else
        {
            position.x = 0;
            position.y = 100;
            sub_420bd0("PAUSED", 130, -1);
        }
        g_race.unk_144 = sub_420d40(0, &position, ICON_VISIBLE, 160, 80);
        position.x += 160;
        g_race.unk_148 = sub_420d40(0, &position, ICON_VISIBLE, 160, 80);
    }
    if (!g_4734d4)
    {
        g_race.unk_11c = 0;
        g_race.unk_124 = 0;
        sub_420c50();
        if (g_race.unk_144)
        {
            sub_420eb0(g_race.unk_144);
        }
        if (g_race.unk_148)
        {
            sub_420eb0(g_race.unk_148);
        }
        sub_45f170();
        sub_45f340(g_race.track);
    }
}

// FUNCTION: 0x00448c30
s32 sub_448c30(void)
{
    return g_race.unk_11c;
}

/* Whether the disc is in the drive: sub_4133f0 finds the drive */
// FUNCTION: 0x00448c40
s32 sub_448c40(void)
{
    char path[512];
    WIN32_FIND_DATA found;
    HANDLE search;

    if (!sub_4133f0(0, path))
    {
        return 0;
    }
    strcat(path, "micro.eng");
    search = FindFirstFile(path, &found);
    FindClose(search);
    return search != INVALID_HANDLE_VALUE;
}

// FUNCTION: 0x00448cd0
void sub_448cd0(light_t *light)
{
    light->red = light->green = light->blue = 0;
    light->direction.vx = light->direction.vy = light->direction.vz = 0;
    light->unk_14 = 0;
    light->next = NULL;
}

// FUNCTION: 0x00448cf0
void sub_448cf0(light_t *light)
{
    if (!light->next)
    {
        light->next = g_471ed0;
        g_471ed0 = light;
    }
}

// FUNCTION: 0x00448d10
void sub_448d10(light_t *light, s16 heading, s16 height)
{
    SVECTOR rotation, forward;
    MATRIX m;

    rotation.vx = 0;
    rotation.vy = (heading << 12) / -360;
    rotation.vz = (height << 12) / -360;
    rotation.pad = forward.vy = 0;
    forward.vx = -ONE;
    forward.vz = 0;
    forward.pad = 0;
    RotMatrix(&rotation, &m);
    TransMatrix(&m, &g_471e78);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    sub_4491c0(&forward, &g_5445a0, &light->direction);
}

// FUNCTION: 0x00448da0
void sub_448da0(light_t *light, u8 red, u8 green, u8 blue)
{
    light->red = (red << 12) / 256;
    light->green = (green << 12) / 256;
    light->blue = (blue << 12) / 256;
}

// FUNCTION: 0x00448df0
void sub_448df0(u8 red, u8 green, u8 blue)
{
    sub_44a7f0(red, green, blue);
    g_race.unk_3fa.vx = red;
    g_race.unk_3fa.vy = green;
    g_race.unk_3fa.vz = blue;
}

// FUNCTION: 0x00448e50
void sub_448e50(void)
{
    light_t *light;
    s32 i;

    light = g_471ed0;
    for (i = 0; i < 3; i++)
    {
        if (!light)
        {
            break;
        }
        g_471e90.m[i][0] = light->direction.vx;
        g_471e90.m[i][1] = light->direction.vy;
        g_471e90.m[i][2] = light->direction.vz;
        g_471eb0.m[0][i] = light->red;
        g_471eb0.m[1][i] = light->green;
        g_471eb0.m[2][i] = light->blue;
        light = light->next;
    }
    SetColorMatrix(&g_471eb0);
    SetLightMatrix(&g_471e90);
    sub_44a7c0(&g_471eb0, &g_race.unk_2b8);
    sub_44a7c0(&g_471e90, &g_race.unk_2f8);
}

// FUNCTION: 0x00448ee0
s32 sub_448ee0(u32 a)
{
    u32 b;

    if (a == 0)
        return 32;
    b = a >> 24;
    if (b)
        return g_471ed8[b];
    b = a >> 16;
    if (b)
        return g_471ed8[b] + 8;
    b = a >> 8;
    if (b)
        return g_471ed8[b] + 16;
    return g_471ed8[a] + 24;
}

// FUNCTION: 0x00448f40
s32 SquareRoot12(u32 a)
{
    s32 lz, shift;
    u32 half;

    if (a == 0)
        return 0;
    lz = sub_448ee0(a) & ~1;
    half = (u32)(31 - lz) >> 1;
    shift = lz - 24;
    if (shift >= 0)
        a <<= shift;
    else
        a >>= 24 - lz;
    return (u32)(g_479660[a] << half) >> 12;
}

// FUNCTION: 0x00448f80
void SetGeomOffset(s32 ofx, s32 ofy)
{
    g_471fdc = ofx;
    g_471fe0 = ofy;
}

// FUNCTION: 0x00448f90
void SetGeomScreen(s32 h)
{
    g_471fe4 = h << 16;
}

// FUNCTION: 0x00448fa0
void SetRotMatrix(MATRIX *m)
{
    s32 *src = (s32 *)m;
    s32 *dst = (s32 *)&g_5445a0;

    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
}

// FUNCTION: 0x00448fe0
void SetTransMatrix(MATRIX *m)
{
    s32 *src = m->t;
    s32 *dst = g_5445a0.t;

    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
}

// FUNCTION: 0x00449000
void SetLightMatrix(MATRIX *m)
{
    /* does nothing on the PC */
}

// FUNCTION: 0x00449010
void SetColorMatrix(MATRIX *m)
{
    /* does nothing on the PC */
}

// FUNCTION: 0x00449020
void PopMatrix(void)
{
    if (g_471fd8 > 0)
    {
        g_471fd8--;
        g_5445a0 = g_5445d0[g_471fd8 * 20];     /* BUG: PushMatrix saves at g_5445d0[n] */
    }
    else
        g_471fd8 = 0;
}

// FUNCTION: 0x00449060
void PushMatrix(void)
{
    if (g_471fd8 < 20)
    {
        g_5445d0[g_471fd8] = g_5445a0;
        g_471fd8++;
    }
    else
        g_471fd8 = 0;
}

// FUNCTION: 0x004490a0
void ApplyMatrix(SVECTOR *v0, MATRIX *m, VECTOR *v1)
{
    v1->vx = (m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12;
    v1->vy = (m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12;
    v1->vz = (m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12;
}

// FUNCTION: 0x00449130
void ApplyMatrixSV(SVECTOR *v0, MATRIX *m, SVECTOR *v1)
{
    v1->vx = (m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12;
    v1->vy = (m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12;
    v1->vz = (m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12;
}

// FUNCTION: 0x004491c0
void sub_4491c0(SVECTOR *v0, MATRIX *m, VECTOR *v1)
{
    s32 x, y, z;

    x = (m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12;
    y = (m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12;
    z = (m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12;
    v1->vx = x + m->t[0];
    v1->vy = y + m->t[1];
    v1->vz = z + m->t[2];
}

// FUNCTION: 0x00449250
s32 RotTransPers(SVECTOR *v0, MATRIX *m, void *sxy, s32 *sz)
{
    s32 x, y, z, p;

    x = ((m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12) + m->t[0];
    y = ((m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12) + m->t[1];
    z = ((m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12) + m->t[2];
    *sz = z;
    if (z < g_471fe4 >> 18)
        z = g_471fe4 >> 18;
    p = g_471fe4 / z;
    *(s32 *)sxy = (((x * p >> 16) + g_471fdc) & 0xffff) | ((y * p & 0xffff0000) + (g_471fe0 << 16));
    if (z > 0)
        return z >> 2;
    return 0;
}

// FUNCTION: 0x00449330
s32 sub_449330(SVECTOR *v0, MATRIX *m, s32 *sxy, s32 *sz)
{
    s32 x, y, z, p;

    x = ((m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12) + m->t[0];
    y = ((m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12) + m->t[1];
    z = ((m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12) + m->t[2];
    *sz = z;
    if (z < g_471fe4 >> 16)
        z = g_471fe4 >> 16;
    p = g_471fe4 / z;
    x *= p;
    y *= p;
    if (x > 0x7fff)
        x = 0x7fff;
    if (y > 0x7fff)
        y = 0x7fff;
    *sxy = ((x >> 16) & 0xffff) | (y & 0xffff0000);
    if (z > 0)
        return z >> 2;
    return 0;
}

// FUNCTION: 0x00449410
s32 sub_449410(SVECTOR *v0, MATRIX *m, s32 radius)
{
    s32 x, y, z, p, r;

    x = ((m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12) + m->t[0];
    y = ((m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12) + m->t[1];
    z = ((m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12) + m->t[2];
    if (z < g_471fe4 >> 18)
        z = g_471fe4 >> 18;
    p = g_471fe4 / z;
    x *= p;
    y *= p;
    r = radius * p;
    if (x - r > g_471fdc << 16 || x + r < -(g_471fdc << 16) ||
        y - r > g_471fe0 << 16 || y + r < -(g_471fe0 << 16))
        return 0;
    return ((r >> 16) + z) >> 2;
}

// FUNCTION: 0x004494f0
void TransMatrix(MATRIX *m, VECTOR *v)
{
    m->t[0] = v->vx;
    m->t[1] = v->vy;
    m->t[2] = v->vz;
}

// FUNCTION: 0x00449510
s32 ratan2(s32 y, s32 x)
{
    s32 xNeg = 0, yNeg = 0;
    s32 a, steep;

    if (x < 0)
    {
        x = -x;
        xNeg = 1;
    }
    if (y < 0)
    {
        y = -y;
        yNeg = 1;
    }
    if (x == 0 && y == 0)
        return 0;
    steep = x > y;
    if (steep)
    {
        if (y & 0x7fe00000)
            a = y / (x >> 10);
        else
            a = (y << 10) / x;
        a = g_479bb0[a];
    }
    else
    {
        if (x & steep)          /* BUG: always 0; it should test for large values as above */
            a = x / (y >> 10);
        else
            a = (x << 10) / y;
        a = 1024 - g_479bb0[a];
    }
    if (xNeg)
        a = 2048 - a;
    if (yNeg)
        a = -a;
    return a;
}

// STUB: 0x004495b0
MATRIX *RotMatrix(SVECTOR *r, MATRIX *m)
{
    s32 sx, sy, sz, cx, cy, cz, sysz, sycz;
    s32 *out = (s32 *)m;

    if (r->vx < 0)
    {
        cx = g_4756e0[-r->vx & 0xfff];
        sx = -(s16)cx;
    }
    else
    {
        cx = g_4756e0[r->vx & 0xfff];
        sx = (s16)cx;
    }
    cx >>= 16;
    if (r->vy < 0)
    {
        cy = g_4756e0[-r->vy & 0xfff];
        sy = -(s16)cy;
    }
    else
    {
        cy = g_4756e0[r->vy & 0xfff];
        sy = (s16)cy;
    }
    cy >>= 16;
    if (r->vz < 0)
    {
        cz = g_4756e0[-r->vz & 0xfff];
        sz = -(s16)cz;
    }
    else
    {
        cz = g_4756e0[r->vz & 0xfff];
        sz = (s16)cz;
    }
    cz >>= 16;

    sy = -sy;
    sycz = sy * cz >> 12;
    sysz = sy * sz >> 12;
    out[0] = ((cz * cy >> 12) & 0xffff) | (-(sz * cy) >> 12 << 16);
    out[1] = (-sy & 0xffff) | (((sz * cx >> 12) - (sx * sycz >> 12)) << 16);
    out[2] = (((cz * cx >> 12) + (sx * sysz >> 12)) & 0xffff) | (-(cy * sx) >> 12 << 16);
    cz = (cz * sx >> 12) - (sysz * cx >> 12);
    cz <<= 16;
    out[3] = (((sz * sx >> 12) + (sycz * cx >> 12)) & 0xffff) | cz;
    out[4] = (cy * cx >> 12) & 0xffff;
    return m;
}

// STUB: 0x00449760
MATRIX *RotMatrixZ(s32 r, MATRIX *m)
{
    s32 *out = (s32 *)m;
    s32 s, c, a, b, d, a0, a1, b0, b1, d0, d1;

    if (r < 0)
    {
        c = g_4756e0[-r & 0xfff];
        s = -(s16)c;
    }
    else
    {
        c = g_4756e0[r & 0xfff];
        s = (s16)c;
    }
    c >>= 16;
    a = out[0];
    b = out[1];
    d = out[2];
    a0 = (s16)a;
    a1 = a >> 16;
    b0 = (s16)b;
    b1 = b >> 16;
    d0 = (s16)d;
    d1 = d >> 16;
    out[0] = (((c * a0 - s * b1) >> 12) & 0xffff) | ((c * a1 - s * d0) >> 12 << 16);
    out[1] = (((c * b0 - s * d1) >> 12) & 0xffff) | ((c * b1 + s * a0) >> 12 << 16);
    out[2] = (((c * d0 + s * a1) >> 12) & 0xffff) | ((c * d1 + s * b0) >> 12 << 16);
    return m;
}

// STUB: 0x00449870
MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v)
{
    s32 *out = (s32 *)m;
    s32 x = v->vx, y = v->vy, z = v->vz;
    s32 a;

    a = out[0];
    out[0] = (((s16)a * x >> 12) & 0xffff) | ((a >> 16) * y >> 12 << 16);
    a = out[1];
    out[1] = (((s16)a * z >> 12) & 0xffff) | ((a >> 16) * x >> 12 << 16);
    a = out[2];
    out[2] = (((s16)a * y >> 12) & 0xffff) | ((a >> 16) * z >> 12 << 16);
    a = out[3];
    out[3] = (((s16)a * x >> 12) & 0xffff) | ((a >> 16) * y >> 12 << 16);
    a = out[4];
    out[4] = (s16)a * z >> 12;
    return m;
}

#define ROW(r, n, c) \
    ((r##0 * n->m[0][c] >> 12) + (r##1 * n->m[1][c] >> 12) + (r##2 * n->m[2][c] >> 12))

// STUB: 0x00449940
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1)
{
    s32 *p = (s32 *)m0;
    s32 a, b, c, d;
    s32 a0, a1, a2, b0, b1, b2, c0, c1, c2;

    a = p[0];
    b = p[1];
    c = p[2];
    d = p[3];
    a0 = (s16)a;
    a1 = a >> 16;
    a2 = (s16)b;
    m0->m[0][0] = ROW(a, m1, 0);
    m0->m[0][1] = ROW(a, m1, 1);
    m0->m[0][2] = ROW(a, m1, 2);
    b0 = b >> 16;
    b1 = (s16)c;
    b2 = c >> 16;
    m0->m[1][0] = ROW(b, m1, 0);
    m0->m[1][1] = ROW(b, m1, 1);
    m0->m[1][2] = ROW(b, m1, 2);
    c0 = (s16)d;
    c1 = d >> 16;
    c2 = m0->m[2][2];
    m0->m[2][0] = ROW(c, m1, 0);
    m0->m[2][1] = ROW(c, m1, 1);
    m0->m[2][2] = ROW(c, m1, 2);
    return m0;
}

#define COL(n, r, a) \
    ((n->m[r][0] * a##0 >> 12) + (n->m[r][1] * a##1 >> 12) + (n->m[r][2] * a##2 >> 12))

// STUB: 0x00449b00
MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1)
{
    s32 *p = (s32 *)m1;
    s32 a, b, c, d;
    s32 a0, a1, a2;

    a = p[0];
    b = p[1];
    c = p[2];
    d = p[3];
    a0 = (s16)a;
    a1 = b >> 16;
    a2 = (s16)d;
    m1->m[0][0] = COL(m0, 0, a);
    m1->m[1][0] = COL(m0, 1, a);
    m1->m[2][0] = COL(m0, 2, a);
    a0 = a >> 16;
    a1 = (s16)c;
    a2 = d >> 16;
    m1->m[0][1] = COL(m0, 0, a);
    m1->m[1][1] = COL(m0, 1, a);
    m1->m[2][1] = COL(m0, 2, a);
    a0 = (s16)b;
    a1 = c >> 16;
    a2 = m1->m[2][2];
    m1->m[0][2] = COL(m0, 0, a);
    m1->m[1][2] = COL(m0, 1, a);
    m1->m[2][2] = COL(m0, 2, a);
    return m1;
}

#define MUL(r, c) \
    ((m0->m[r][0] * m1->m[0][c] >> 12) + (m0->m[r][1] * m1->m[1][c] >> 12) \
        + (m0->m[r][2] * m1->m[2][c] >> 12))

// FUNCTION: 0x00449cd0
MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2)
{
    m2->m[0][0] = MUL(0, 0);
    m2->m[0][1] = MUL(0, 1);
    m2->m[0][2] = MUL(0, 2);
    m2->m[1][0] = MUL(1, 0);
    m2->m[1][1] = MUL(1, 1);
    m2->m[1][2] = MUL(1, 2);
    m2->m[2][0] = MUL(2, 0);
    m2->m[2][1] = MUL(2, 1);
    m2->m[2][2] = MUL(2, 2);
    return m2;
}

/* The view is halved by hand, as libgte does it: rounded towards 0. */
// FUNCTION: 0x00449eb0
void InitClip(EVECTOR *work, s32 hw, s32 vw, s32 h, s32 nearZ, s32 farZ)
{
    s32 scaleX, scaleY;

    if (hw < 0)
        hw++;
    hw >>= 1;
    scaleX = (h << 12) / hw;
    if (vw < 0)
        vw++;
    vw >>= 1;
    scaleY = (h << 12) / vw;
    hw <<= 12;
    hw /= h;
    vw <<= 12;
    vw /= h;
    g_544854 = nearZ;
    g_544588 = farZ;
    g_544850 = work;
    g_54458c = scaleX;
    g_544590 = scaleY;
    g_5445c0 = hw;
    g_5445c4 = vw;
}

// FUNCTION: 0x00449f30
s32 Clip4F(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, EVECTOR **corners)
{
    EVECTOR *ev;
    s32 n, i, p, x, y;

    n = sub_449fa0(v0, v1, v2, v3, corners);
    for (i = 0; i < n; i++)
    {
        ev = corners[i];
        p = g_471fe4 / ev->sxyz.vz;
        x = (ev->sxyz.vx * p >> 16) + g_471fdc;
        y = (ev->sxyz.vy * p >> 16 << 16) + (g_471fe0 << 16);
        *(s32 *)&ev->sxy = (x & 0xffff) | y;
    }
    return n;
}

// FUNCTION: 0x00449fa0
s32 sub_449fa0(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, EVECTOR **corners)
{
    s32 i;

    g_544850[0].v = *v0;
    g_544850[1].v = *v1;
    g_544850[2].v = *v3;
    g_544850[3].v = *v2;
    for (i = 0; i < 4; i++)
    {
        sub_4491c0(&g_544850[i].v, &g_5445a0, &g_544850[i].sxyz);
        g_544850[i].chx = g_544850[i].sxyz.vz * g_5445c0 >> 12;
        g_544850[i].chy = g_544850[i].sxyz.vz * g_5445c4 >> 12;
        corners[i] = &g_544850[i];
    }
    return sub_44a070(4, corners);
}

/* Clip a polygon against the six sides of the view, one side at a time. corners points to the
 * corners in order and has room for 20: each pass reads one half and writes the other, so the
 * result ends up where it started. New corners go to g_544850, after the first count. */
/* NOT MATCHING: same code, but the compiler gives the variables other registers. */
// STUB: 0x0044a070
s32 sub_44a070(s32 count, EVECTOR **corners)
{
    EVECTOR **other = corners + 10;
    EVECTOR *corner, *next;
    s32 i, n, kept, used;

    used = n = count;

    /* The far plane */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = corners[i];
        if (i == n - 1)
        {
            next = corners[0];
        }
        else
        {
            next = corners[i + 1];
        }
        if (g_544588 > corner->sxyz.vz)
        {
            other[kept++] = corner;
            if (g_544588 <= next->sxyz.vz)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           g_544588 - next->sxyz.vz,
                           corner->sxyz.vz - next->sxyz.vz);
                other[kept++] = &g_544850[used++];
            }
        }
        else if (g_544588 > next->sxyz.vz)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       g_544588 - corner->sxyz.vz,
                       next->sxyz.vz - corner->sxyz.vz);
            other[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The near plane */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = other[i];
        if (i == n - 1)
        {
            next = other[0];
        }
        else
        {
            next = other[i + 1];
        }
        if (g_544854 <= corner->sxyz.vz)
        {
            corners[kept++] = corner;
            if (g_544854 > next->sxyz.vz)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           g_544854 - next->sxyz.vz,
                           corner->sxyz.vz - next->sxyz.vz);
                corners[kept++] = &g_544850[used++];
            }
        }
        else if (g_544854 <= next->sxyz.vz)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       g_544854 - corner->sxyz.vz,
                       next->sxyz.vz - corner->sxyz.vz);
            corners[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The top of the view */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = corners[i];
        if (i == n - 1)
        {
            next = corners[0];
        }
        else
        {
            next = corners[i + 1];
        }
        if (-corner->chy <= corner->sxyz.vy)
        {
            other[kept++] = corner;
            if (-next->chy > next->sxyz.vy)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           (next->sxyz.vy * g_544590 >> 12) + next->sxyz.vz,
                           next->sxyz.vz - corner->sxyz.vz
                               + ((next->sxyz.vy - corner->sxyz.vy) * g_544590 >> 12));
                other[kept++] = &g_544850[used++];
            }
        }
        else if (-next->chy <= next->sxyz.vy)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       (corner->sxyz.vy * g_544590 >> 12) + corner->sxyz.vz,
                       corner->sxyz.vz - next->sxyz.vz
                           + ((corner->sxyz.vy - next->sxyz.vy) * g_544590 >> 12));
            other[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The bottom of the view */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = other[i];
        if (i == n - 1)
        {
            next = other[0];
        }
        else
        {
            next = other[i + 1];
        }
        if (corner->chy > corner->sxyz.vy)
        {
            corners[kept++] = corner;
            if (next->chy <= next->sxyz.vy)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           next->sxyz.vz - (next->sxyz.vy * g_544590 >> 12),
                           next->sxyz.vz
                               - ((next->sxyz.vy - corner->sxyz.vy) * g_544590 >> 12) - corner->sxyz.vz);
                corners[kept++] = &g_544850[used++];
            }
        }
        else if (next->chy > next->sxyz.vy)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       corner->sxyz.vz - (corner->sxyz.vy * g_544590 >> 12),
                       corner->sxyz.vz
                           - ((corner->sxyz.vy - next->sxyz.vy) * g_544590 >> 12) - next->sxyz.vz);
            corners[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The left of the view */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = corners[i];
        if (i == n - 1)
        {
            next = corners[0];
        }
        else
        {
            next = corners[i + 1];
        }
        if (-corner->chx <= corner->sxyz.vx)
        {
            other[kept++] = corner;
            if (-next->chx > next->sxyz.vx)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           (next->sxyz.vx * g_54458c >> 12) + next->sxyz.vz,
                           next->sxyz.vz - corner->sxyz.vz
                               + ((next->sxyz.vx - corner->sxyz.vx) * g_54458c >> 12));
                other[kept++] = &g_544850[used++];
            }
        }
        else if (-next->chx <= next->sxyz.vx)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       (corner->sxyz.vx * g_54458c >> 12) + corner->sxyz.vz,
                       corner->sxyz.vz - next->sxyz.vz
                           + ((corner->sxyz.vx - next->sxyz.vx) * g_54458c >> 12));
            other[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The right of the view */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = other[i];
        if (i == n - 1)
        {
            next = other[0];
        }
        else
        {
            next = other[i + 1];
        }
        if (corner->chx > corner->sxyz.vx)
        {
            corners[kept++] = corner;
            if (next->chx <= next->sxyz.vx)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           next->sxyz.vz - (next->sxyz.vx * g_54458c >> 12),
                           next->sxyz.vz
                               - ((next->sxyz.vx - corner->sxyz.vx) * g_54458c >> 12) - corner->sxyz.vz);
                corners[kept++] = &g_544850[used++];
            }
        }
        else if (next->chx > next->sxyz.vx)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       corner->sxyz.vz - (corner->sxyz.vx * g_54458c >> 12),
                       corner->sxyz.vz
                           - ((corner->sxyz.vx - next->sxyz.vx) * g_54458c >> 12) - next->sxyz.vz);
            corners[kept++] = &g_544850[used++];
        }
    }
    return kept;
}

// FUNCTION: 0x0044a6e0
void sub_44a6e0(EVECTOR *a, EVECTOR *b, EVECTOR *out, s32 part, s32 whole)
{
    s32 rest;

    if (whole)
        whole = (part << 12) / whole;
    rest = ONE - whole;
    LoadAverageShort12(&a->v, &b->v, rest, whole, &out->v);
    sub_4491c0(&out->v, &g_5445a0, &out->sxyz);
    out->chx = out->sxyz.vz * g_5445c0 >> 12;
    out->chy = out->sxyz.vz * g_5445c4 >> 12;
}

// FUNCTION: 0x0044a750
void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2)
{
    s32 *packed = (s32 *)v2;
    s32 x, y, z;

    x = (v0->vx * p0 >> 12) + (v1->vx * p1 >> 12);
    y = (v0->vy * p0 >> 12 << 16) + (v1->vy * p1 >> 12 << 16);
    z = (v0->vz * p0 >> 12) + (v1->vz * p1 >> 12);
    packed[0] = (x & 0xffff) | y;
    packed[4] = z;              /* BUG: vz is in packed[1]; this is the corner's sxyz.vz */
}

// FUNCTION: 0x0044a7c0
void sub_44a7c0(MATRIX *src, MATRIX *dst)
{
    s32 *s = (s32 *)src;
    s32 *d = (s32 *)dst;

    *d++ = *s++;
    *d++ = *s++;
    *d++ = *s++;
    *d++ = *s++;
    *d++ = *s++;
}

// FUNCTION: 0x0044a7f0
void sub_44a7f0(s32 r, s32 g, s32 b)
{
    /* does nothing on the PC */
}

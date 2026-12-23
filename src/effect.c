/* effect.c -- short-lived effects: spawn and update. One original unit: its static data is laid
 * out in function order from 0x4720d8 to 0x47227c. */

#include "loader.h"
#include "effect.h"

#include "carctrl.h"
#include "carfx.h"
#include "draw2d.h"
#include "game.h"
#include "gamemath.h"
#include "menumodel.h"
#include "overlay.h"
#include "shot.h"
#include "sound.h"
#include "trackobj.h"
#include "spritesize.h"

// GLOBAL: 0x004720d8
u8 g_4720d8[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 100, 100, 100, 0 };
// GLOBAL: 0x004720e4
u8 g_4720e4[12] = { 1, 1, 1, 0, 120, 0, 0, 0, 90, 90, 0, 0 };
// GLOBAL: 0x004720f0
u8 g_4720f0[8] = { 0 };
// GLOBAL: 0x004720f8
u8 g_4720f8[40] =
{
    250, 250, 250,   0,   1,   1,   1,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    250, 250, 250,   0,   1,   1,   1,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    250, 250, 250,   0,   1,   1,   1,   0
};
// GLOBAL: 0x00472120
u8 g_472120[8] = { 0 };
// GLOBAL: 0x00472128
u8 g_472128[8] = { 250, 250, 250, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472130
SVECTOR g_472130 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472138
u8 g_472138[8] = { 40, 40, 40, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472140
s16 g_472140 = 12;
// GLOBAL: 0x00472148
SVECTOR g_472148 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472150
u8 g_472150[8] = { 200, 200, 200, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472158
s16 g_472158 = 12;
// GLOBAL: 0x00472160
SVECTOR g_472160 = { 0, 0, 0, 0 };
// GLOBAL: 0x0047216c
s16 g_47216c = 12;
// GLOBAL: 0x00472170
SVECTOR g_472170 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472178
u8 g_472178[8] = { 150, 150, 150, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472180
s16 g_472180 = 12;
// GLOBAL: 0x00472188
SVECTOR g_472188 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472190
u8 g_472190[8] = { 150, 150, 150, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472198
s16 g_472198 = 12;
// GLOBAL: 0x004721a0
SVECTOR g_4721a0 = { 0, 0, 0, 0 };
// GLOBAL: 0x004721a8
u8 g_4721a8[4] = { 150, 150, 150, 0 };
// GLOBAL: 0x004721ac
s16 g_4721ac = 12;
// GLOBAL: 0x004721b0
SVECTOR g_4721b0 = { 0, 0, 0, 0 };
// GLOBAL: 0x004721b8
u8 g_4721b8[8] = { 150, 150, 150, 0, 1, 1, 1, 0 };
// GLOBAL: 0x004721c0
s16 g_4721c0 = 12;
// GLOBAL: 0x004721c8
SVECTOR g_4721c8 = { 0, 0, 0, 0 };
// GLOBAL: 0x004721d0
u8 g_4721d0[4] = { 128, 128, 128, 0 };
// GLOBAL: 0x004721d4
u8 g_4721d4[4] = { 1, 1, 1, 0 };
// GLOBAL: 0x004721d8
s16 g_4721d8 = 12;
// GLOBAL: 0x004721e0
SVECTOR g_4721e0 = { 0, 0, 0, 0 };
// GLOBAL: 0x004721f0
u8 g_4721f0[8] = { 37, 57, 37, 53, 0, 60, 61, 65 };
// GLOBAL: 0x004721f8
u8 g_4721f8[8] = { 200, 200, 200 };
// GLOBAL: 0x00472200
SVECTOR g_472200 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472208
u8 g_472208[8] = { 250, 250, 250, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472210
SVECTOR g_472210 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472218
u8 g_472218[8] = { 100, 100, 100, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472220
s32 g_472220 = 0;
// GLOBAL: 0x00472228
SVECTOR g_472228 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472230
u8 g_472230[8] = { 100, 100, 100, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472238
s16 g_472238 = 12;
// GLOBAL: 0x00472240
SVECTOR g_472240 = { 0, 1024, 0, 0 };
// GLOBAL: 0x00472248
u8 g_472248[4] = { 240, 240, 100, 0 };
// GLOBAL: 0x0047224c
s16 g_47224c = 12;
// GLOBAL: 0x00472250
SVECTOR g_472250 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472258
u8 g_472258[8] = { 100, 100, 100, 0, 1, 1, 1, 0 };
// GLOBAL: 0x00472260
s16 g_472260 = 12;
// GLOBAL: 0x00472268
SVECTOR g_472268 = { 0, 0, 0, 0 };
// GLOBAL: 0x00472270
u8 g_472270[8] = { 200, 200, 200, 0, 128, 128, 128, 0 };
// GLOBAL: 0x00472278
s16 g_472278 = 12;
// GLOBAL: 0x0047227c
s16 g_47227c = 0;

// GLOBAL: 0x004cd200
MATRIX g_4cd200;
// GLOBAL: 0x004cd22c
color_t g_4cd22c;
// GLOBAL: 0x004cd230
MATRIX g_4cd230;
// GLOBAL: 0x004cd250
color_t g_4cd250;
// GLOBAL: 0x004cd990
pickupSpawn_t g_4cd990[50];
// GLOBAL: 0x00515c68
SVECTOR g_515c68[124];
// GLOBAL: 0x00544858
s32 g_544858;
// GLOBAL: 0x0058f8c2
s16 g_58f8c2;

/* a sprite with a ground shadow, thrown with the given velocity */
// FUNCTION: 0x0044c090
effect_t *sub_44c090(VECTOR *pos, SVECTOR *velocity)
{
    effect_t *e;
    s16 id;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->unk_42 = g_58f8c2;
            id = g_levelData.marks->unk_c + 0x16;
            e->u.s.sprite = sub_408630(id, pos, g_4720d8, 20, 20, g_4720e4, 1, 1, 0);
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->velocity.vx = velocity->vx;
            e->velocity.vy = velocity->vy;
            e->velocity.vz = velocity->vz;
            e->unk_30 = 0;
            e->bounces = 1;
            id = g_levelData.marks->unk_c + 0x17;
            e->shadow = sub_408630(id, pos, g_4720d8, 20, 20, g_4720e4, 0, 0, 1);
            e->u.s.life = 0;
            e->unk_38 = 1;
            e->type = 2;
            return e;
        }
    }
    return NULL;
}

/* update: fall until something is hit, then burst. A stub although the bytes are the same,
 * because of the MATCH-PENDING arms below. */
// STUB: 0x0044c190
void sub_44c190(effect_t *e)
{
    s16 id;
    groundHit_t hit;

    if (!sub_44b470(e, &hit, 1, 0) && e->unk_30 == 0)
    {
        sub_44fc10(e, &hit);
        e->u.s.sprite->rotation.vz += 300;
        if (e->u.s.life != 0)
        {
            e->u.s.life++;
            id = g_levelData.marks->unk_4 + ((e->u.s.life & 2) >> 1) + 0x21;
            sub_408cd0(e->u.s.sprite, id);
        }
    }
    else
    {
        sub_41d070(0x13, 0, 0, 0x80, &e->world);
        sub_44e710(&e->world);
        sub_44c250(&e->world);
        if (g_game->mode != 4 || g_netActive != 0)
        {
            /* MATCH-PENDING: the original keeps a compare that does nothing. Of the forms tried
             * only two calls, one in each arm, leave it: probably two constants, both 600. */
            if (e->u.s.life != 0)
            {
                sub_413090(&e->world, 600);
            }
            else
            {
                sub_413090(&e->world, 600);
            }
        }
        sub_44b8d0(e);
    }
}

/* burst of ten sparks whose velocities are steered to cancel out */
// FUNCTION: 0x0044c250
void sub_44c250(VECTOR *pos)
{
    effect_t *e;
    int i;
    s16 id;
    int avgX = 0, avgY = 0;
    int sumX = 0, sumY = 0;

    for (i = 0; i < 10; i++)
    {
        if (g_race.freeSpriteCount > 0)
        {
            e = sub_44b880();
            if (e != NULL)
            {
                e->x = pos->vx << 8;
                e->y = pos->vy << 8;
                e->z = pos->vz << 8;
                e->world.vz = e->z >> 8;
                e->world.vy = e->y >> 8;
                e->world.vx = e->x >> 8;
                e->velocity.vx = sub_409b00() / 4 + avgX - 0x1000;
                e->velocity.vy = sub_409b00() / 4 + avgY - 0x1000;
                e->velocity.vz = -(sub_409b00() / 8);
                sumX += e->velocity.vx;
                sumY += e->velocity.vy;
                avgX = sumX / (i - 10);
                avgY = sumY / (i - 10);
                e->unk_30 = 0;
                e->type = 4;
                e->unk_38 = 1;
                id = g_levelData.marks->unk_4;
                e->u.s.sprite = sub_408630(id, pos, g_4720f0, 15, 15, g_4720f8, 1, 1, 4);
                sub_408cc0(e->u.s.sprite, 0);
                e->u.s.life = sub_409b00() / 0x800 + 50;
            }
        }
    }
}

/* update: fade out */
// FUNCTION: 0x0044c3a0
void sub_44c3a0(effect_t *e)
{
    groundHit_t hit;
    color_t rgb;
    int c;

    if (g_race.unk_114 >= g_race.unk_104)
    {
        e->u.s.life -= 10;
    }
    sub_44b470(e, &hit, 0, 0);
    sub_408cc0(e->u.s.sprite, 0);
    if (e->u.s.life < 31)
    {
        if (e->u.s.life < 15)
        {
            sub_408cc0(e->u.s.sprite, 4);
        }
        c = e->u.s.life << 3;
        SET_RGB(rgb, c, c, c);
        sub_408e40(e->u.s.sprite, &rgb);
    }
    if (--e->u.s.life <= 0)
    {
        sub_44b8d0(e);
    }
}

/* builds random transforms for four directions; the result is not used */
// FUNCTION: 0x0044c430
void sub_44c430(VECTOR *pos)
{
    SVECTOR v = { 0, 0, -3500, 0 }, rot;
    s32 out[3];
    int a, step;
    int n;
    int angle;

    for (angle = 0; angle < 0x400; angle += 0x100)
    {
        n = Sin(angle) / 256;
        if (n > 0)
        {
            a = 0;
            step = 0x1000 / n;
            do
            {
                v.vz = sub_409b00() / 128 - 0xe2c;
                rot.vx = sub_409b00() / 128 + angle - 0x80;
                rot.vy = 0;
                rot.vz = 0;
                RotMatrix(&rot, &g_4cd230);
                rot.vx = 0;
                rot.vy = 0;
                rot.vz = sub_409b00() / 128 + a - 0x80;
                RotMatrix(&rot, &g_4cd200);
                MulMatrix0(&g_4cd200, &g_4cd230, &g_4cd200);
                SetTransMatrix(&g_4734f8);
                SetRotMatrix(&g_4cd200);
                sub_4491c0(&v, &g_5445a0, (VECTOR *)out);
                a += step;
            } while (--n != 0);
        }
    }
}

/* debris thrown up in proportion to speed */
// FUNCTION: 0x0044c560
void sub_44c560(VECTOR *pos, int speed)
{
    effect_t *e;
    int i;
    int n = speed * 10 / 4096;
    int vz;
    s16 id;

    for (i = 0; i < n; i++)
    {
        vz = sub_409b00() * speed / -0x6000;
        if (g_race.freeSpriteCount > 0 && vz < -500)
        {
            e = sub_44b880();
            if (e != NULL)
            {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
                e->velocity.vx = (sub_409b00() - 0x4000) * speed / 0x10000;
                e->velocity.vy = (sub_409b00() - 0x4000) * speed / 0x10000;
                e->velocity.vz = vz;
                e->unk_30 = 0;
                e->type = 0x11;
                e->unk_38 = 1;
                id = g_levelData.marks->unk_30;
                e->u.s.sprite = sub_408630(id, pos, g_472120, 15, 15, g_472128, 1, 1, 4);
                if (e->u.s.sprite != NULL)
                {
                    e->u.s.sprite->unk_96 = 100;
                }
            }
        }
    }
}

// FUNCTION: 0x0044c6a0
void sub_44c6a0(effect_t *e)
{
    groundHit_t hit;

    sub_44b470(e, &hit, 0, 0);
    if (e->unk_30 != 0)
    {
        if (hit.surface == 7)
        {
            sub_44d680(&e->world, -(s16)(e->velocity.vz / 4));
        }
        sub_44b8d0(e);
    }
}

/* spawn an animated puff (type 5) */
// FUNCTION: 0x0044c6f0
void sub_44c6f0(VECTOR *pos, int height, int angle, int unk)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->unk_30 = 0;
            e->type = 5;
            g_472130.vz = angle;
            g_472140 = g_levelData.marks->unk_4 + sub_409b00() / 0x199b + 2;
            g_472140 = g_levelData.marks->unk_4 + 3;
            e->u.s.sprite = sub_408630(g_472140, pos, &g_472130, 75, 75, g_472138, 1, 1, 3);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->unk_96 = height - 20;
                e->u.s.sprite->corners[0].texture |= 0x400;
            }
            e->u.s.life = 1;
            e->u.s.frame = 70;
            e->u.s.unk_50 = 1;
            e->u.s.unk_52 = unk;
        }
    }
}

// FUNCTION: 0x0044c7f0
void sub_44c7f0(effect_t *e)
{
    color_t rgb;
    int c;

    e->u.s.sprite->position.vz--;
    if (--e->u.s.life == 0)
    {
        sub_408e80(e->u.s.sprite, e->u.s.frame, e->u.s.frame);
        e->u.s.life = 1;
        e->u.s.frame += 2;
        if (e->u.s.frame >= 120)
        {
            sub_44b8d0(e);
            return;
        }
        if (e->u.s.frame > 80)
        {
            c = 120 - e->u.s.frame;
            SET_RGB(rgb, c * 2, c * 2, c * 2);
            sub_408e40(e->u.s.sprite, &rgb);
        }
    }
}

// FUNCTION: 0x0044c870
void sub_44c870(VECTOR *pos, int height, int angle, int unk)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->unk_30 = 0;
            e->type = 5;
            g_472148.vz = angle;
            g_472158 = g_levelData.marks->unk_4 + 32;
            e->u.s.sprite = sub_408630(g_472158, pos, &g_472148, 75, 75, g_472150, 1, 1, 4);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->unk_96 = height - 20;
                e->u.s.sprite->corners[0].texture |= 0x400;
            }
            e->u.s.life = 5;
            e->u.s.frame = 50;
            e->u.s.unk_50 = 0;
            e->u.s.unk_52 = unk;
        }
    }
}

// FUNCTION: 0x0044c950
void sub_44c950(effect_t *e)
{
    color_t rgb;
    int end;
    s16 c;

    e->u.s.sprite->position.vz--;
    end = e->u.s.unk_52;
    if (--e->u.s.life == 0)
    {
        sub_408e80(e->u.s.sprite, e->u.s.frame * 2, e->u.s.frame * 2);
        e->u.s.life = 1;
        e->u.s.frame += 2;
        if (e->u.s.frame >= end)
        {
            sub_44b8d0(e);
            return;
        }
        if (e->u.s.frame > end - 50)
        {
            c = (end - e->u.s.frame) * 8;
            if (c > 255)
            {
                c = 255;
            }
            SET_RGB(rgb, c, c, c);
            sub_408e40(e->u.s.sprite, &rgb);
        }
    }
}

// FUNCTION: 0x0044c9f0
void sub_44c9f0(VECTOR *pos, void *tex)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->unk_30 = 0;
            e->type = 11;
            g_47216c = g_levelData.marks->unk_4 + 2;
            e->u.s.sprite = sub_408630(g_47216c, pos, &g_472160, 80, 80, tex, 1, 1, 4);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->unk_96 = -20;
                e->u.s.sprite->corners[0].texture |= 0x400;
            }
            e->u.s.life = 2;
            e->u.s.frame = 80;
            e->u.s.unk_50 = 0;
        }
    }
}

// FUNCTION: 0x0044cab0
void sub_44cab0(effect_t *e)
{
    color_t rgb;
    int c;

    e->u.s.sprite->position.vz--;
    if (--e->u.s.life == 0)
    {
        e->u.s.life = 2;
        e->u.s.frame += (200 - e->u.s.frame) / 8;
        sub_408e80(e->u.s.sprite, e->u.s.frame, e->u.s.frame);
        if (e->u.s.frame >= 192)
        {
            sub_44b8d0(e);
        }
        if (e->u.s.frame > 142)
        {
            c = (192 - e->u.s.frame) * 2;
            SET_RGB(rgb, c, c, c);
            sub_408e40(e->u.s.sprite, &rgb);
        }
    }
}

/* spray from both sides of car i when it is fast enough */
// FUNCTION: 0x0044cb50
void sub_44cb50(int i)
{
    VECTOR local;
    VECTOR *pos;
    int speed;
    int angle;

    if (g_game->mode == 4 && g_netActive == 0)
    {
        speed = abs(g_543ae0[i].state.unk_3c);
        angle = g_543ae0[i].state.rotation.pad + 0x400;
        local.vx = g_543ae0[i].state.position.x;
        local.vy = g_543ae0[i].state.position.y;
        local.vz = g_543ae0[i].state.position.z;
        pos = &local;
    }
    else
    {
        if (g_cars[i].unk_a0 == 0)
        {
            return;
        }
        speed = abs(g_cars[i].groundSpeed);
        angle = ArcTan(g_cars[i].velocity.vx, g_cars[i].velocity.vy) + 0x400;
        pos = &g_cars[i].world;
    }
    if (speed > 500)
    {
        sub_44cc30(pos, angle, speed, 0);
        sub_44cc30(pos, angle, speed, 1);
    }
}

// FUNCTION: 0x0044cc30
void sub_44cc30(VECTOR *pos, int angle, int speed, int side)
{
    effect_t *e;
    int a;

    if (g_race.carCount <= 2)
    {
        speed /= 60;
    }
    else
    {
        speed /= g_race.carCount * 40;
    }
    if (speed >= 10 && g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            a = side ? angle + 0x800 : angle;
            e->x = Cos(a) * 3000 / 4096 + (pos->vx << 8);
            e->y = Sin(a) * 3000 / 4096 + (pos->vy << 8);
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->velocity.vx = Cos(a) / 4;
            e->velocity.vy = Sin(a) / 4;
            e->velocity.vz = 0;
            e->unk_30 = 0;
            e->type = 6;
            g_472180 = g_levelData.marks->unk_30 + 1;
            g_472170.vz = angle - 0x400;
            if (speed > 40)
            {
                speed = 40;
            }
            if (side)
            {
                g_472180 = -g_472180;
            }
            e->u.trail.sprite = sub_408630(g_472180, pos, &g_472170, speed, speed,
                g_472178, 0, 1, 4);
            if (e->u.trail.sprite != NULL)
            {
                e->u.trail.sprite->corners[0].texture |= 0x400;
            }
            e->u.trail.life = 5;
            e->u.trail.size = speed;
            e->u.trail.unk_50 = side;
        }
    }
}

// FUNCTION: 0x0044cde0
void sub_44cde0(effect_t *e)
{
    s16 c;
    s16 id;
    int r;

    e->x += e->velocity.vx;
    e->y += e->velocity.vy;
    e->z += e->velocity.vz;
    e->world.vx = e->x / 256;
    e->world.vy = e->y / 256;
    e->world.vz = e->z / 256;
    if (--e->u.trail.life == 0)
    {
        u16 width = e->u.trail.size;
        int height = e->u.trail.size;

        sub_408e80(e->u.trail.sprite, width, height);
        e->u.trail.life = 4;
        e->u.trail.size -= 4;
        if (e->u.trail.size < 50 && g_race.track > 10)
        {
            c = e->u.trail.size * 2 + 50;
            if (c < 0)
            {
                c = 0;
            }
            SET_RGB(g_4cd250, c, c, c);
            sub_408e40(e->u.trail.sprite, &g_4cd250);
        }
        r = sub_409b00();
        if (r < 0x1000)
        {
            id = g_levelData.marks->unk_30 + r / 0x800 + 2;
        }
        else
        {
            id = g_levelData.marks->unk_30 + 1;
        }
        if (e->u.trail.unk_50)
        {
            id = -id;
        }
        sub_408cd0(e->u.trail.sprite, id);
        e->u.trail.sprite->corners[0].texture |= 0x400;
        if (e->u.trail.size <= 10)
        {
            sub_44b8d0(e);
        }
    }
}

// FUNCTION: 0x0044cf10
effect_t *sub_44cf10(int i)
{
    effect_t *e;
    VECTOR local;
    VECTOR *pos;
    s16 angle, speed;
    int w;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            if (g_game->mode == 4 && g_netActive == 0)
            {
                angle = g_543ae0[i].state.unk_36 + 0x400;
                speed = abs(g_543ae0[i].state.unk_3a);
                local.vx = g_543ae0[i].state.position.x;
                local.vy = g_543ae0[i].state.position.y;
                local.vz = g_543ae0[i].state.position.z;
                pos = &local;
            }
            else
            {
                angle = g_cars[i].rotation.vz + 0x400;
                speed = abs(g_cars[i].speed);
                pos = &g_cars[i].world;
            }
            e->x = Cos(angle) * 30000 / 4096 + (pos->vx << 8);
            e->y = Sin(angle) * 30000 / 4096 + (pos->vy << 8);
            e->z = pos->vz << 8;
            e->world.vx = e->x / 256;
            e->world.vy = e->y / 256;
            e->world.vz = e->z / 256;
            e->unk_30 = 0;
            e->type = 0x1b;
            g_472198 = g_levelData.marks->unk_30 + 5;
            g_472188.vz = angle - 0x400;
            w = (s16)(speed / 50);
            e->u.skid.sprite = sub_408630(g_472198, &e->world, &g_472188, w, 40, g_472190, 0, 1, 4);
            if (e->u.skid.sprite != NULL)
            {
                e->u.skid.sprite->corners[0].texture |= 0x400;
            }
            e->u.skid.frame = 5;
            e->u.skid.life = 2;
            e->u.skid.width = w;
            e->u.skid.car = i;
            return e;
        }
    }
    return NULL;
}

// FUNCTION: 0x0044d110
void sub_44d110(effect_t *e)
{
    VECTOR local;
    VECTOR *pos;
    s16 angle, speed;
    sprite_t *spr;
    int size, off, r;

    if (g_game->mode == 4 && g_netActive == 0)
    {
        angle = g_543ae0[e->u.skid.car].state.unk_36 + 0x400;
        speed = g_543ae0[e->u.skid.car].state.unk_3a;
        local.vx = g_543ae0[e->u.skid.car].state.position.x;
        local.vy = g_543ae0[e->u.skid.car].state.position.y;
        local.vz = g_543ae0[e->u.skid.car].state.position.z;
        pos = &local;
    }
    else
    {
        angle = g_cars[e->u.skid.car].rotation.vz + 0x400;
        speed = g_cars[e->u.skid.car].speed;
        pos = &g_cars[e->u.skid.car].world;
    }
    e->u.skid.frame++;
    spr = e->u.skid.sprite;
    if (spr != NULL)
    {
        spr->rotation.vz = angle;
    }
    size = abs(speed) / 48;
    if (size > 10)
    {
        size += Sin(e->u.skid.frame * 700) >> 8;
    }
    else
    {
        size = 0;
    }
    off = speed < 0 ? -size : size;
    sub_408e80(spr, off, size / 3 + 30);
    r = (off << 8) / 2 + 10000;
    e->x = Cos(angle) * r / 4096 + (pos->vx << 8);
    e->y = Sin(angle) * r / 4096 + (pos->vy << 8);
    e->z = pos->vz << 8;
    e->world.vx = e->x / 256;
    e->world.vy = e->y / 256;
    e->world.vz = e->z / 256;
    if (--e->u.skid.life == 0)
    {
        sub_44b8d0(e);
        if (g_game->mode == 4 && g_netActive == 0)
        {
            g_543ae0[e->u.skid.car].skid = 0;
        }
        else
        {
            g_cars[e->u.skid.car].unk_10c = 0;
        }
    }
}

/* skid particles for car i */
// FUNCTION: 0x0044d320
void sub_44d320(int i)
{
    VECTOR local;
    VECTOR *pos;
    s16 angle, speed;

    if (g_game->mode == 4 && g_netActive == 0)
    {
        angle = g_543ae0[i].state.unk_36;
        speed = abs(g_543ae0[i].state.unk_3a);
        local.vx = g_543ae0[i].state.position.x;
        local.vy = g_543ae0[i].state.position.y;
        local.vz = g_543ae0[i].state.position.z;
        pos = &local;
    }
    else
    {
        angle = g_cars[i].rotation.vz;
        speed = abs(g_cars[i].speed);
        pos = &g_cars[i].world;
    }
    if (speed > 1000)
    {
        sub_44d3e0(pos, angle, angle + 0x400, speed);
        sub_44d3e0(pos, angle + 0x800, angle + 0x400, speed);
    }
}

// FUNCTION: 0x0044d3e0
void sub_44d3e0(VECTOR *pos, int heading, int side, int speed)
{
    effect_t *e;
    int r2, r1;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            r2 = speed / 2 + 5000;
            r1 = speed + 5000;
            e->x = Cos(heading) * r2 / 4096 + Cos(side) * r1 / 4096 + (pos->vx << 8);
            e->y = Sin(heading) * r2 / 4096 + Sin(side) * r1 / 4096 + (pos->vy << 8);
            e->z = pos->vz << 8;
            e->x += (sub_409b00() - 0x4000) >> 2;
            e->y += (sub_409b00() - 0x4000) >> 2;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->velocity.vx = 0;
            e->velocity.vy = 0;
            e->velocity.vz = 0;
            e->unk_30 = 0;
            e->type = 0x1a;
            g_4721ac = g_levelData.marks->unk_30 + 6;
            g_4721a0.vz = heading - 0x400;
            e->u.s.sprite = sub_408630(g_4721ac, pos, &g_4721a0, 0, 0, g_4721a8, 0, 1, 4);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->corners[0].texture |= 0x400;
            }
            e->u.s.life = 5;
            e->u.s.frame = speed / 128;
        }
    }
}

// FUNCTION: 0x0044d580
void sub_44d580(effect_t *e)
{
    s16 id;
    s16 c;

    e->x += e->velocity.vx;
    e->y += e->velocity.vy;
    e->z += e->velocity.vz;
    e->world.vx = e->x / 256;
    e->world.vy = e->y / 256;
    e->world.vz = e->z / 256;
    if (--e->u.trail.life == 0)
    {
        sub_408e80(e->u.trail.sprite, 30, 30);
        e->u.trail.life = 4;
        e->u.trail.size -= 4;
        if (e->u.trail.size < 50)
        {
            c = e->u.trail.size * 3;
            if (c < 0)
            {
                c = 0;
            }
            SET_RGB(g_4cd22c, c, c, c);
            sub_408e40(e->u.trail.sprite, &g_4cd22c);
        }
        id = g_levelData.marks->unk_30 + ((e->u.trail.size & 0x18) >> 3) + 6;
        sub_408cd0(e->u.trail.sprite, id);
        e->u.trail.sprite->corners[0].texture |= 0x400;
        if (e->u.trail.size <= 10)
        {
            sub_44b8d0(e);
        }
    }
}

/* NOT MATCHING: one register, for g_levelData.marks (131 bytes differ because the code moves by one).
 * The bytes come out right when an if that the compiler can decide itself stands between the two
 * stores to g_4721c0. Several are exact, like a clamp of the 3, and nothing shows which it was. */
// STUB: 0x0044d680
void sub_44d680(VECTOR *pos, int speed)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->unk_30 = 0;
            e->type = 7;
            g_4721c0 = 3;
            g_4721c0 = g_levelData.marks->unk_4 + 10;
            e->u.s.sprite = sub_408630(g_4721c0, pos, &g_4721b0, 70, 70, g_4721b8, 0, 1, 4);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->corners[0].texture |= 0x400;
                if (g_race.track == 11)
                {
                    e->u.s.sprite->unk_96 = 200;
                }
                else
                {
                    e->u.s.sprite->unk_96 = 100;
                }
            }
            e->u.s.life = 2;
            e->u.s.unk_50 = 70;
            e->u.s.frame = 0;
            e->u.s.unk_52 = abs(speed);
        }
    }
}

// FUNCTION: 0x0044d770
void sub_44d770(effect_t *e)
{
    s16 step;
    color_t rgb;
    s16 c;

    sub_408e80(e->u.s.sprite, e->u.s.unk_50, e->u.s.unk_50);
    if (e->u.s.unk_52 - e->u.s.unk_50 > 250)
    {
        step = (e->u.s.frame++ & 0xc) >> 2;
        sub_408cd0(e->u.s.sprite, g_levelData.marks->unk_4 + step + 7);
        e->u.s.sprite->corners[0].texture |= 0x400;
    }
    else
    {
        sub_408cd0(e->u.s.sprite, g_levelData.marks->unk_4 + 10);
        e->u.s.sprite->corners[0].texture |= 0x400;
    }
    e->u.s.unk_50 += 6;
    if (e->u.s.unk_52 - e->u.s.unk_50 < 150)
    {
        c = e->u.s.unk_52 - e->u.s.unk_50;
        if (c < 0)
        {
            c = 0;
        }
        SET_RGB(rgb, c, c, c);
        sub_408e40(e->u.s.sprite, &rgb);
    }
    if (e->u.s.unk_50 >= e->u.s.unk_52)
    {
        sub_44b8d0(e);
    }
}

// FUNCTION: 0x0044d840
void sub_44d840(car_t *car)
{
    int speed = abs(car->speed);

    if (speed > 500)
    {
        sub_44d890(&car->world, car->rotation.vz, speed);
        sub_44d890(&car->world, car->rotation.vz + 0x800, speed);
    }
}

// FUNCTION: 0x0044d890
void sub_44d890(VECTOR *pos, int angle, int speed)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->velocity.vx = Cos(angle) / 4;
            e->velocity.vy = Sin(angle) / 4;
            e->velocity.vz = -200 - speed / 4;
            e->u.trail.unk_50 = (pos->vz << 8) + e->velocity.vz + 100;
            e->unk_30 = 0;
            e->type = 8;
            e->unk_38 = 1;
            g_4721d8 = g_levelData.marks->unk_30 + 4;
            e->u.trail.sprite = sub_408630(g_4721d8, pos, &g_4721c8, 20, 20, g_4721d0, 1, 1, 0);
            if (e->u.trail.sprite != NULL)
            {
                e->u.trail.sprite->corners[0].texture |= 0x400;
            }
            e->u.trail.life = 5;
            e->u.trail.size = 20;
            e->shadow = sub_408630(g_4721d8, pos, &g_4721c8, 20, 20, g_4721d4, 0, 0, 0);
        }
    }
}

// FUNCTION: 0x0044d9c0
void sub_44d9c0(effect_t *e)
{
    groundHit_t hit;

    sub_44b470(e, &hit, 0, 0);
    sub_44fc10(e, &hit);
    if (e->z >= e->u.trail.unk_50)
    {
        sub_44b8d0(e);
    }
}

/* place a pickup of the given kind */
// FUNCTION: 0x0044da00
effect_t *sub_44da00(VECTOR *pos, int kind, sheet_t *sheet, int index)
{
    effect_t *e;
    SVECTOR v;

    e = sub_44b880();
    if (e != NULL)
    {
        v.vx = pos->vx;
        v.vy = pos->vy;
        v.vz = pos->vz;
        if (kind >= 12)
        {
            e->u.pickup.shadow = sub_41cb00(g_4721f0[g_race.track / 10], &g_4721e0, &v, sheet);
        }
        else
        {
            e->u.pickup.shadow = sub_41cb00(1, &g_4721e0, &v, sheet);
        }
        e->u.pickup.shadow->radius = 0;
        e->u.pickup.unk_6a = index;
        e->x = pos->vx << 8;
        e->y = pos->vy << 8;
        e->z = pos->vz << 8;
        e->world.vx = e->x / 256;
        e->world.vy = e->y / 256;
        e->world.vz = e->z / 256;
        e->velocity.vx = 0;
        e->velocity.vy = 0;
        e->velocity.vz = 0;
        e->unk_30 = 0;
        e->u.pickup.unk_5e = 0;
        e->u.pickup.unk_60 = kind;
        e->u.pickup.unk_64 = 0;
        e->u.pickup.unk_68 = -2000;
        e->type = 9;
        e->unk_38 = 0;
    }
    return e;
}

// FUNCTION: 0x0044db10
void sub_44db10(effect_t *e)
{
    pickupSpawn_t *obj = &g_4cd990[e->u.pickup.unk_6a];
    int s;
    s16 x, y, z;

    x = obj->position.vx;
    y = obj->position.vy;
    z = obj->position.vz;
    e->x = x << 8;
    e->y = y << 8;
    e->z = z << 8;
    e->world.vx = e->x / 256;
    e->world.vy = e->y / 256;
    e->world.vz = e->z / 256;
    e->u.pickup.shadow->sheet = obj->unk_c;
    if (e->u.pickup.shadow->unk_14 >= 0)
    {
        sub_41b800(e->u.pickup.shadow->unk_14);
        e->u.pickup.shadow->unk_14 = -1;
    }
    s = obj->unk_c->depthBias;
    if (obj->unk_c->unk_c0 != 0)
    {
        s -= 30;
    }
    e->u.pickup.shadow->depthBias = s;
}

/* update: pickup spin, bounce, collection and respawn */
// FUNCTION: 0x0044dbc0
void sub_44dbc0(effect_t *e)
{
    groundHit_t hit;

    e->u.pickup.rotation.vx = 0;
    e->u.pickup.rotation.vy = 0;
    e->u.pickup.rotation.vz += 70;
    if (e->u.pickup.unk_60 >= 12)
    {
        e->u.pickup.unk_64 += e->u.pickup.unk_68;
        e->u.pickup.unk_68 += 220;
        if (e->u.pickup.unk_64 >= 0)
        {
            e->u.pickup.unk_68 = -2000;
            e->u.pickup.unk_64 = 0;
        }
    }
    if (sub_44b470(e, &hit, 1, 1))
    {
        e->u.pickup.shadow->sheet = hit.sheet;
    }
    if (e->u.pickup.unk_5e != 0)
    {
        if (--e->u.pickup.unk_5e == 0)
        {
            if (e->u.pickup.unk_60 < 12)
            {
                sub_44c9f0(&e->world, g_4721f8);
                sub_41d070(0x28, 0, 0, 90, &e->world);
            }
            sub_44db10(e);
            e->u.pickup.shadow->unk_6c = 1;
            sub_41d070(0x30, 0, -12, 80, &e->world);
        }
        else if (e->u.pickup.unk_5e != 0)
        {
            if (g_544858 != 0)
            {
                e->u.pickup.shadow->unk_6c = !e->u.pickup.shadow->unk_6c;
            }
        }
        else if (e->u.pickup.unk_60 >= 12)
        {
            e->u.pickup.shadow->unk_6c = 0;
        }
        else
        {
            e->u.pickup.shadow->unk_6c = 1;
        }
    }
}

// FUNCTION: 0x0044dce0
void sub_44dce0(effect_t *e)
{
    object_t *shadow = e->u.pickup.shadow;

    if (shadow->unk_14 >= 0)
    {
        sub_41b800(shadow->unk_14);
        shadow->unk_14 = -1;
    }
    sub_41c9b0(shadow);
    sub_44b8d0(e);
}

// FUNCTION: 0x0044dd10
effect_t *sub_44dd10(VECTOR *pos, int unk, int height)
{
    effect_t *e;
    s16 id;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx;
            e->y = pos->vy;
            e->z = pos->vz;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->u.debris.unk_54 = unk;
            e->u.debris.rotation.vz = sub_409b00() / 8;
            e->u.debris.rotation.vy = sub_409b00() / 32;
            e->u.debris.rotation.vx = sub_409b00() / 32;
            e->velocity.vx = sub_409b00() / 512 - 32;
            e->velocity.vy = sub_409b00() / 4 - 0x1000;
            e->velocity.vz = -(sub_409b00() / 8);
            e->type = 10;
            id = g_levelData.marks->unk_48 + 1;
            e->u.debris.sprite = sub_408630(id, pos, &g_472200, 15, 15, g_472208, 1, 1, 0);
            if (e->u.debris.sprite != NULL)
            {
                e->u.debris.sprite->unk_96 = height - 30;
            }
            e->u.debris.life = sub_409b00() / 0x800 + 5000;
            return e;
        }
    }
    return NULL;
}

// FUNCTION: 0x0044de50
void sub_44de50(effect_t *e)
{
    SVECTOR v;
    MATRIX m;

    RotMatrix(&e->u.debris.rotation, &m);
    m.t[0] = e->x;
    m.t[1] = e->y;
    m.t[2] = e->z;
    v.vx = 0;
    v.vz = 0;
    v.vy = -e->u.debris.unk_54;
    SetTransMatrix(&m);
    SetRotMatrix(&m);
    sub_4491c0(&v, &g_5445a0, &e->world);
    e->u.debris.rotation.vz += 100;
    if (--e->u.debris.life <= 0)
    {
        sub_44b8d0(e);
    }
}

// FUNCTION: 0x0044dee0
void sub_44dee0(VECTOR *pos, int owner, int height, s16 angle, int life)
{
    effect_t *e;
    s16 id;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->unk_30 = 0;
            e->type = 12;
            id = g_levelData.marks->unk_4c;
            e->u.s.life = 0;
            g_472210.vz = angle - 0x800;
            e->u.s.sprite = sub_408630(id, pos, &g_472210, 100, 100, g_472218, 0, 1, 0);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->unk_96 = height;
            }
            e->u.s.frame = g_472220;
            g_472220++;
            if (g_472220 > 7)
            {
                g_472220 = 0;
            }
            e->u.s.unk_50 = life;
            e->u.s.unk_52 = owner;
        }
    }
}

// FUNCTION: 0x0044dfd0
void sub_44dfd0(effect_t *e)
{
    int frame;
    int i;

    frame = ((u16)e->u.s.life - e->u.s.unk_50) * 16 / e->u.s.unk_50 + 16;
    frame += sub_409b00() / 0x2001 - 2;
    if (frame > 15)
    {
        frame = 15;
    }
    sub_408cd0(e->u.s.sprite, g_levelData.marks->unk_4c + frame);
    if (e->u.s.life & 4)
    {
        sub_408e80(e->u.s.sprite, 100, -100);
    }
    else
    {
        sub_408e80(e->u.s.sprite, 100, 100);
    }
    if (g_game->mode != 4 || g_netActive != 0)
    {
        for (i = 0; i < g_race.carCount; i++)
        {
            if (e->u.s.unk_52 != i && g_cars[i].state == 0 && g_cars[i].unk_150 == 0
                && abs(g_cars[i].x - e->x) < 0x3200
                && abs(g_cars[i].y - e->y) < 0x3200
                && abs(g_cars[i].z - e->z) < 0x3200)
            {
                sub_43d250(&g_cars[i], 2, 0x13);
            }
        }
    }
    if ((u16)++e->u.s.life == e->u.s.unk_50)
    {
        sub_44b8d0(e);
    }
}

// FUNCTION: 0x0044e0f0
void sub_44e0f0(VECTOR *pos, car_t *car)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->velocity.vx = sub_409b00() / 8 - 0x800;
            e->velocity.vy = sub_409b00() / 8 - 0x800;
            e->velocity.vz = sub_409b00() / 8 - 0x800;
            e->velocity.vx += car->velocity.vx;
            e->velocity.vy += car->velocity.vy;
            e->velocity.vz += car->velocity.vz;
            e->unk_30 = 0;
            e->type = 0x10;
            g_472238 = g_levelData.marks->unk_4 + sub_409b00() / 0x199b + 12;
            e->u.s.sprite = sub_408630(g_472238, pos, &g_472228, 20, 20, g_472230, 1, 1, 0);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->unk_96 = car->sprite->unk_96;
            }
            e->u.s.life = 5;
            e->u.s.frame = 0;
            e->u.s.unk_50 = 50;
        }
    }
}

// FUNCTION: 0x0044e220
void sub_44e220(effect_t *e)
{
    e->x += e->velocity.vx;
    e->y += e->velocity.vy;
    e->z += e->velocity.vz;
    e->world.vx = e->x / 256;
    e->world.vy = e->y / 256;
    e->world.vz = e->z / 256;
    e->velocity.vx = (e->velocity.vx << 12) / 0x1068;
    e->velocity.vy = (e->velocity.vy << 12) / 0x1068;
    e->velocity.vz = (e->velocity.vz << 12) / 0x1068;
    e->velocity.vz += 100;
    if (--e->u.s.life == 0)
    {
        sub_408e80(e->u.s.sprite, 20, 20);
        e->u.s.life = 2;
        sub_408cd0(e->u.s.sprite, g_levelData.marks->unk_4 + (e->u.s.frame++ & 7) + 12);
    }
    if (++e->u.s.unk_50 >= 100)
    {
        sub_44b8d0(e);
    }
}

// FUNCTION: 0x0044e320
void sub_44e320(VECTOR *pos, car_t *car)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->x += sub_409b00() / 4 - 0x1000;
            e->y += sub_409b00() / 4 - 0x1000;
            e->z += sub_409b00() / 8 - 0x1000;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->velocity.vx = 0;
            e->velocity.vy = 0;
            e->velocity.vz = 0;
            e->velocity.vx += car->velocity.vx;
            e->velocity.vy += car->velocity.vy;
            e->velocity.vz += car->velocity.vz;
            e->unk_30 = 0;
            e->type = 0x1c;
            g_47224c = g_levelData.marks->unk_4 + 3;
            e->u.s.sprite = sub_408630(g_47224c, pos, &g_472240, 50, 50, g_472248, 0, 1, 4);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->unk_96 = car->sprite->unk_96;
            }
            e->u.s.life = 20;
        }
    }
}

// FUNCTION: 0x0044e460
void sub_44e460(effect_t *e)
{
    color_t rgb;
    int c;

    e->x += e->velocity.vx;
    e->y += e->velocity.vy;
    e->z += e->velocity.vz;
    e->world.vx = e->x / 256;
    e->world.vy = e->y / 256;
    e->world.vz = e->z / 256;
    e->velocity.vx = (e->velocity.vx << 12) / 0x11f8;
    e->velocity.vy = (e->velocity.vy << 12) / 0x11f8;
    e->velocity.vz = (e->velocity.vz << 12) / 0x11f8;
    e->velocity.vz = -500;
    e->u.s.sprite->rotation.vy += 500;
    if ((u16)e->u.s.life < 15)
    {
        c = (u16)e->u.s.life << 4;
        SET_RGB(rgb, c, c, c >> 1);
        sub_408e40(e->u.s.sprite, &rgb);
    }
    if (--e->u.s.life == 0)
    {
        sub_44b8d0(e);
    }
}

// FUNCTION: 0x0044e540
effect_t *sub_44e540(VECTOR *pos, int car)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        if ((e = sub_44b880()) != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = e->x >> 8;
            e->world.vy = e->y >> 8;
            e->world.vz = e->z >> 8;
            e->u.drop.ceiling = pos->vz;
            e->u.drop.floor = pos->vz + 800;
            e->velocity.vx = 0;
            e->velocity.vy = 0;
            e->velocity.vz = 100;
            e->unk_30 = 0;
            e->type = 0x14;
            g_472260 = g_levelData.marks->unk_4 + sub_409b00() % 5 + 12;
            e->u.drop.sprite = sub_408630(g_472260, pos, &g_472250, 40, 40, g_472258, 1, 1, 0);
            if (e->u.drop.sprite != NULL)
            {
                e->u.drop.sprite->unk_96 = 100;
            }
            e->u.drop.life = 5;
            e->u.drop.frame = 0;
            e->u.drop.unk_50 = 50;
            return e;
        }
    }
    return NULL;
}

// FUNCTION: 0x0044e630
void sub_44e630(effect_t *e)
{
    sprite_t *spr = e->u.drop.sprite;

    if (spr->visible != 0)
    {
        e->x += e->velocity.vx;
        e->y += e->velocity.vy;
        e->z += e->velocity.vz;
        if (e->z / 256 > e->u.drop.floor)
        {
            spr->visible = 0;
        }
    }
    e->world.vx = e->x / 256;
    e->world.vy = e->y / 256;
    e->world.vz = e->z / 256;
    e->velocity.vz += 220;
    if (--e->u.drop.life == 0)
    {
        e->u.drop.life = 2;
        sub_408cd0(e->u.drop.sprite, g_levelData.marks->unk_4 + (e->u.drop.frame++ & 7) + 12);
    }
    if (e->world.vz < e->u.drop.ceiling)
    {
        sub_44b8d0(e);
    }
}

// FUNCTION: 0x0044e710
void sub_44e710(VECTOR *pos)
{
    effect_t *e;

    if (g_race.freeSpriteCount > 0)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->x = pos->vx << 8;
            e->y = pos->vy << 8;
            e->z = pos->vz << 8;
            e->world.vx = pos->vx;
            e->world.vy = pos->vy;
            e->world.vz = pos->vz;
            e->unk_30 = 0;
            e->type = 0x18;
            g_472278 = g_levelData.marks->unk_38;
            e->u.s.sprite = sub_408630(g_472278, pos, &g_472268, 80, 80, g_472270, 1, 1, 4);
            if (e->u.s.sprite != NULL)
            {
                e->u.s.sprite->unk_96 = -20;
                e->u.s.sprite->corners[0].texture |= 0x400;
            }
            e->u.s.life = 16;
            e->u.s.unk_50 = 200;
            e->u.s.frame = 0;
        }
    }
}

// FUNCTION: 0x0044e7c0
void sub_44e7c0(effect_t *e)
{
    e->u.s.unk_50 += (200 - e->u.s.unk_50) / 8;
    sub_408e80(e->u.s.sprite, e->u.s.unk_50, e->u.s.unk_50);
    if (--e->u.s.life == 0)
    {
        sub_44b8d0(e);
    }
    if (!(e->u.s.life & 1) && e->u.s.frame < 7)
    {
        sub_408cd0(e->u.s.sprite, g_levelData.marks->unk_38 + e->u.s.frame++);
        e->u.s.sprite->corners[0].texture |= 0x400;
    }
}

/* aim the flyer at its next path point */
// FUNCTION: 0x0044e840
void sub_44e840(effect_t *e)
{
    SVECTOR rot;
    int dx, dy, dz;
    s16 a;

    e->u.flyer.current++;
    if (e->u.flyer.current > e->u.flyer.last)
    {
        e->u.flyer.current = e->u.flyer.first;
    }
    dy = g_515c68[e->u.flyer.current].vy - e->u.flyer.model->position.vy;
    dx = g_515c68[e->u.flyer.current].vx - e->u.flyer.model->position.vx;
    dz = g_515c68[e->u.flyer.current].vz - e->u.flyer.model->position.vz;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = e->u.flyer.unk_7e;
    RotMatrix(&rot, &e->u.flyer.matrix);
    e->u.flyer.unk_7e = ArcTan(-dy, dx);
    a = (ArcTan(-dy, dx) + 0xfff) % 0xfff;
    e->u.flyer.rotation.vz = a - e->u.flyer.model->rotation.vz;
    if (abs(e->u.flyer.rotation.vz) > 0x7ff)
    {
        e->u.flyer.rotation.vz = a - e->u.flyer.model->rotation.vz - 0xfff;
    }
    e->u.flyer.rotation.vz >>= 4;
    e->u.flyer.rotation.vy = 0;
    e->u.flyer.rotation.vx = 150;
    e->velocity.vx = dx * 8;
    e->velocity.vy = dy * 8;
    e->velocity.vz = dz * 8;
    e->x = e->u.flyer.model->position.vx << 8;
    e->y = e->u.flyer.model->position.vy << 8;
    e->z = e->u.flyer.model->position.vz << 8;
    e->world.vx = e->x >> 8;
    e->world.vy = e->y >> 8;
    e->world.vz = e->z >> 8;
    e->unk_30 = 0;
    e->u.flyer.timer = (sub_409b00() >> 8) + 120;
}

/* start a flyer on the path points first..last */
// FUNCTION: 0x0044e990
effect_t *sub_44e990(object_t *model, s16 first, s16 last, s16 unk)
{
    effect_t *e;

    if (model != NULL)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->u.flyer.first = first;
            e->u.flyer.current = first;
            e->u.flyer.last = last;
            e->u.flyer.model = model;
            e->u.flyer.unk_80 = unk;
            e->type = 0xf;
            sub_44e840(e);
        }
    }
    return e;
}

// FUNCTION: 0x0044ea00
void sub_44ea00(effect_t *e)
{
    SVECTOR v;
    s32 out[3];
    s16 t = e->u.flyer.timer;

    if (t == 0)
    {
        e->velocity.vx = 0;
        e->velocity.vy = 0;
        e->x = g_515c68[e->u.flyer.current].vx << 8;
        e->y = g_515c68[e->u.flyer.current].vy << 8;
        e->z = g_515c68[e->u.flyer.current].vz << 8;
    }
    if (t < 32)
    {
        if (t > 16)
        {
            e->u.flyer.model->rotation.vz += e->u.flyer.rotation.vz;
            if (t > 23)
            {
                e->u.flyer.rotation.vy -= e->u.flyer.rotation.vz * 5;
                e->u.flyer.rotation.vx -= 50;
            }
            else
            {
                e->u.flyer.rotation.vy += e->u.flyer.rotation.vz * 5;
            }
        }
        else
        {
            e->u.flyer.rotation.vy = 0;
            e->u.flyer.rotation.vx += 25;
        }
        e->x += e->velocity.vx;
        e->y += e->velocity.vy;
        e->z += e->velocity.vz;
        e->world.vx = e->x >> 8;
        e->world.vy = e->y >> 8;
        e->world.vz = e->z >> 8;
        e->u.flyer.model->position.vx = e->world.vx;
        e->u.flyer.model->position.vy = e->world.vy;
        e->u.flyer.model->position.vz = e->world.vz;
    }
    if (t > 29)
    {
        g_47227c += e->u.flyer.unk_80;
        if (g_47227c > 0x1000)
        {
            g_47227c -= 0x1000;
        }
        v.vx = Sin(g_47227c) * 6;
        v.vy = Cos(g_47227c) * 3;
        v.vz = 0;
        SetRotMatrix(&e->u.flyer.matrix);
        SetTransMatrix(&g_4734f8);
        sub_4491c0(&v, &g_5445a0, (VECTOR *)out);
        e->u.flyer.rotation.vx = (out[0] + 150) >> 7;
        e->u.flyer.rotation.vy = out[1] >> 6;
        e->world.vx = (e->x + out[0]) >> 8;
        e->world.vy = (e->y + out[1]) >> 8;
        e->world.vz = (e->z + out[1]) >> 8;
    }
    if (t == 0)
    {
        sub_44e840(e);
    }
    if (t > 0)
    {
        e->u.flyer.timer--;
    }
}

/* aim the swimmer at its next path point */
// FUNCTION: 0x0044ebd0
void sub_44ebd0(effect_t *e)
{
    SVECTOR rot;
    int dx, dy, dz;

    e->u.swimmer.current++;
    if (e->u.swimmer.current > e->u.swimmer.last)
    {
        e->u.swimmer.current = e->u.swimmer.first;
    }
    dy = g_515c68[e->u.swimmer.current].vy - e->u.swimmer.model->position.vy;
    dx = g_515c68[e->u.swimmer.current].vx - e->u.swimmer.model->position.vx;
    dz = g_515c68[e->u.swimmer.current].vz - e->u.swimmer.model->position.vz;
    e->u.swimmer.rotation.vz = ((ArcTan(-dy, dx) + 0xfff) % 0xfff
            - e->u.swimmer.model->rotation.vz - 0x800) / 32;
    e->u.swimmer.rotation.vy = 0;
    e->u.swimmer.rotation.vx = 150;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = ArcTan(-dy, dx);
    RotMatrix(&rot, &e->u.swimmer.matrix);
    e->u.swimmer.unk_74 = 0;
    e->velocity.vx = dx * 256 / 64;
    e->velocity.vy = dy * 256 / 64;
    e->velocity.vz = dz * 256 / 64;
    e->x = e->u.swimmer.model->position.vx << 8;
    e->y = e->u.swimmer.model->position.vy << 8;
    e->z = e->u.swimmer.model->position.vz << 8;
    e->world.vx = e->x / 256;
    e->world.vy = e->y / 256;
    e->world.vz = e->z / 256;
    e->unk_30 = 0;
    e->u.swimmer.timer = 128;
}

/* start a swimmer on the path points first..last */
// FUNCTION: 0x0044ed50
effect_t *sub_44ed50(object_t *model, s16 first, s16 last)
{
    effect_t *e;

    if (model != NULL)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->u.swimmer.first = first;
            e->u.swimmer.current = first;
            e->u.swimmer.last = last;
            e->u.swimmer.model = model;
            e->u.swimmer.unk_76 = sub_41d140(0, 0x32, 0, 0, 0, &e->world);
            e->type = 0xe;
            sub_44ebd0(e);
        }
    }
    return e;
}

// FUNCTION: 0x0044edd0
void sub_44edd0(effect_t *e)
{
    SVECTOR v;
    s32 out[3];
    s16 t = e->u.swimmer.timer;

    v.vx = Sin(e->u.swimmer.unk_74);
    v.vy = Cos(e->u.swimmer.unk_74) / 2;
    v.vz = 0;
    SetRotMatrix(&e->u.swimmer.matrix);
    SetTransMatrix(&g_4734f8);
    sub_4491c0(&v, &g_5445a0, (VECTOR *)out);
    e->u.swimmer.unk_74 += 64;
    if (e->u.swimmer.unk_74 > 0x1000)
    {
        e->u.swimmer.unk_74 %= 0x1000;
    }
    if (t > 64)
    {
        if (t > 96)
        {
            e->u.swimmer.model->rotation.vz += e->u.swimmer.rotation.vz;
            if (t > 112)
            {
                e->u.swimmer.rotation.vy += e->u.swimmer.rotation.vz / 2;
                e->u.swimmer.rotation.vx -= 40;
            }
            else
            {
                e->u.swimmer.rotation.vy -= e->u.swimmer.rotation.vz / 2;
            }
        }
        else
        {
            e->u.swimmer.rotation.vy = 0;
            e->u.swimmer.rotation.vx += 20;
        }
        e->x += e->velocity.vx;
        e->y += e->velocity.vy;
        e->z += e->velocity.vz;
        e->world.vx = (e->x + out[0] * 10) / 256;
        e->world.vy = (e->y + out[1] * 10) / 256;
        e->world.vz = (e->z + out[0]) / 256;
        e->u.swimmer.model->position.vx = e->world.vx;
        e->u.swimmer.model->position.vy = e->world.vy;
        e->u.swimmer.model->position.vz = e->world.vz;
    }
    if (t < 65)
    {
        e->world.vx = (e->x + out[0] * 10) / 256;
        e->world.vy = (e->y + out[1] * 10) / 256;
        e->world.vz = (e->z + out[0] * 5) / 256;
        e->u.swimmer.model->position.vx = e->world.vx;
        e->u.swimmer.model->position.vy = e->world.vy;
        e->u.swimmer.model->position.vz = e->world.vz;
        e->u.swimmer.rotation.vx = out[0] / 80 + 150;
        e->u.swimmer.rotation.vy = out[1] / 60;
    }
    if (t == 0)
    {
        sub_44ebd0(e);
    }
    if (t > 0)
    {
        e->u.swimmer.timer--;
    }
    sub_41d250(e->u.swimmer.unk_76, 0, &e->world, 0xf00);
}

// FUNCTION: 0x0044eff0
effect_t *sub_44eff0(object_t *model, s16 a, s16 b)
{
    effect_t *e;
    SVECTOR rot;

    if (model != NULL)
    {
        e = sub_44b880();
        if (e != NULL)
        {
            e->u.prop.model = model;
            e->u.prop.unk_70 = a;
            rot.vx = model->rotation.vx;
            rot.vy = model->rotation.vy;
            rot.vz = model->rotation.vz;
            RotMatrix(&rot, &e->u.prop.matrix);
            e->world.vx = model->position.vx;
            e->world.vy = model->position.vy;
            e->world.vz = model->position.vz;
            e->x = model->position.vx << 8;
            e->y = model->position.vy << 8;
            e->z = model->position.vz << 8;
            e->u.prop.unk_72 = b;
            e->type = 0x12;
        }
    }
    return e;
}

/* ground.c -- collision of cars and characters with the outlines of tracks and objects */

#include <stdlib.h>

#include "ground.h"
#include "carphys.h"
#include "trackcol.h"
#include "gamemath.h"
#include "game.h"
#include "sound.h"
#include "sndevent.h"
#include "weapon.h"
#include "winmain.h"
#include "carupdate.h"
#include "netname.h"
#include "netgame.h"
#include "squarefx.h"

// GLOBAL: 0x0046c030
s16 g_46c030 = 0;
// GLOBAL: 0x0046c038
u8 g_46c038[8][21] =
{
    { 70, 71, 73, 74, 75, 70, 76, 77, 80, 81, 82, 84, 85, 83, 72, 79, 86, 87, 88, 78, 70 },
    { 70, 72, 73, 74, 77, 80, 81, 82, 84, 85, 82, 84, 85, 83, 71, 76, 78, 79, 83, 75, 70 },
    { 70, 72, 73, 75, 77, 78, 79, 80, 82, 81, 74, 76, 81, 83, 70, 70, 70, 70, 70, 71, 70 },
    { 70, 73, 76, 72, 70, 79, 84, 71, 75, 85, 77, 80, 81, 74, 78, 70, 70, 70, 70, 70, 70 },
    { 70, 71, 73, 74, 75, 70, 76, 77, 80, 81, 82, 84, 85, 83, 70, 70, 70, 70, 70, 70, 70 },
    { 70, 84, 77, 79, 90, 76, 79, 89, 87, 89, 73, 82, 75, 72, 88, 78, 80, 74, 81, 82, 84 },
    { 70, 70, 76, 74, 83, 82, 79, 73, 72, 84, 80, 71, 85, 77, 81, 86, 70, 70, 70, 70, 70 },
    { 70, 76, 74, 70, 75, 81, 79, 80, 72, 71, 87, 84, 78, 83, 88, 70, 70, 70, 70, 70, 70 }
};
// GLOBAL: 0x0046c0e0
u8 g_46c0e0[8][21] =
{
    { 70, 70, 70, 70, 1, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 1, 70, 0, 70, 70, 70 },
    { 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 0, 70, 70, 0, 1, 0, 70, 70 },
    { 70, 0, 70, 70, 70, 70, 70, 70, 70, 70, 70, 0, 70, 70, 70, 70, 70, 70, 70, 70, 70 },
    { 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70 },
    { 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70 },
    { 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 0, 70, 70, 70, 70, 70 },
    { 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 0, 70, 70, 70, 70, 70 },
    { 70, 70, 70, 70, 70, 0, 70, 70, 70, 70, 0, 84, 70, 70, 0, 70, 70, 70, 70, 70, 70 }
};
// GLOBAL: 0x0046c188
s16 g_46c188[40] =
{
      1,   0,   5,   2,   3,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      4,   4,   4,   4,   4,   4,   4,   4,   6,   6,   6,   6,   6,   6,   6,   6,
    256, 512, 384,  16, 192, 512, 512,   0
};
// GLOBAL: 0x0046c1d8
s16 g_46c1d8[8] = { 120, 135, 165, 180, 110, 110, 135, 0 };
// GLOBAL: 0x0046c1e8
s16 g_46c1e8[8] = { 128, 32, 32, 128, 128, 128, 32, 0 };
// GLOBAL: 0x0046c1f8
s16 g_46c1f8[8] = { 1, 3, 3, 2, 1, 1, 3, 0 };
// GLOBAL: 0x0047b590
VECTOR g_47b590 = { 0, 0, 0 };
// GLOBAL: 0x0047b5a0
VECTOR g_47b5a0 = { 0, 0, 0 };
// GLOBAL: 0x0047b5b0
SVECTOR g_47b5b0 = { 0, 0, 0, 0 };
// GLOBAL: 0x0047b5b8
SVECTOR g_47b5b8 = { 0, 0, 0, 0 };

// GLOBAL: 0x0051687c
collisionTest_t g_51687c;
// GLOBAL: 0x005168ac
collisionPath_t g_5168ac;
// GLOBAL: 0x00516960
object_t *g_516960;
// GLOBAL: 0x00516964
MATRIX g_516964;
// GLOBAL: 0x00516984
MATRIX g_516984;
// GLOBAL: 0x005169a4
s32 g_5169a4;

#define CELL_SHIFT      13                      /* a cell is 0x2000 units of a line_t wide */
#define OBSTACLE_REACH  0x9600
#define MAX_REACH       250000
#define NOWHERE         0x7fff                  /* outside every wall */

/* A product of two 8-bit fractions that does not fit in 24 bits */
#define TOO_LARGE(n)    (((n) & 0xff800000) && ((n) & 0xff800000) != 0xff800000)

// FUNCTION: 0x00401000
void sub_401000(void)
{
    SVECTOR rotation;
    VECTOR scale;
    s32 size;

    g_51687c.map = &g_50ca30[0];
    g_51687c.ignoredBox = 0;
    size = g_50ca30[0].scale;
    g_5169a4 = size;
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &g_516984);
    scale.vz = scale.vy = scale.vx = 0x1000000 / size;
    ScaleMatrix(&g_516984, &scale);
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &g_516964);
    g_50ca30[0].drawnScale = size;
}

// FUNCTION: 0x00401090
void sub_401090(s32 collisionMap, MATRIX *toObject, MATRIX *toWorld)
{
    g_51687c.map = &g_50ca30[collisionMap];
    if (g_51687c.map->counts)
    {
        g_47b5b8.vz = 0;
        g_47b5b8.vx = g_5168ac.position.vx >> 4;
        g_47b5b8.vy = g_5168ac.position.vy >> 4;
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(toObject);
        sub_4491c0(&g_47b5b8, &g_5445a0, &g_47b5a0);
        g_5168ac.position.vx = (g_47b5a0.vx + g_51687c.map->centreX * 8) << 4;
        g_5168ac.position.vy = (g_47b5a0.vy + g_51687c.map->centreY * 8) << 4;
        sub_4491c0(&g_5168ac.velocity, &g_5445a0, &g_47b5a0);
        g_5168ac.velocity.vx = g_47b5a0.vx;
        g_5168ac.velocity.vy = g_47b5a0.vy;
        if (sub_401bd0())
        {
            g_5168ac.hasHitObject = g_5168ac.hasHitAny = 1;
        }
        g_47b5b8.vx = (g_5168ac.position.vx >> 4) - g_51687c.map->centreX * 8;
        g_47b5b8.vy = (g_5168ac.position.vy >> 4) - g_51687c.map->centreY * 8;
        if (g_5168ac.hasHitObject)
        {
            g_47b5b8.vx += g_5168ac.pushX >> 7;
            g_47b5b8.vy += g_5168ac.pushY >> 7;
        }
        SetRotMatrix(toWorld);
        sub_4491c0(&g_47b5b8, &g_5445a0, &g_47b5a0);
        g_5168ac.position.vx = ((g_47b5a0.vx * g_51687c.map->drawnScale) << 4) >> 12;
        g_5168ac.position.vy = ((g_47b5a0.vy * g_51687c.map->drawnScale) << 4) >> 12;
        sub_4491c0(&g_5168ac.velocity, &g_5445a0, &g_47b5a0);
        g_5168ac.velocity.vx = (g_47b5a0.vx * g_51687c.map->drawnScale) >> 12;
        g_5168ac.velocity.vy = (g_47b5a0.vy * g_51687c.map->drawnScale) >> 12;
    }
}

// FUNCTION: 0x00401280
void sub_401280(car_t *car)
{
    placedQuad_t *obstacle;
    s32 x, y;

    for (obstacle = g_516870; obstacle; obstacle = obstacle->next)
    {
        if (car->world.vz - obstacle->position.vz > -100)
        {
            g_5168ac.hasHitObject = 0;
            x = obstacle->position.vx << 8;
            g_5168ac.position.vx -= x;
            y = obstacle->position.vy << 8;
            g_5168ac.position.vy -= y;
            if (g_5168ac.position.vx > -OBSTACLE_REACH && g_5168ac.position.vx < OBSTACLE_REACH
                && g_5168ac.position.vy > -OBSTACLE_REACH && g_5168ac.position.vy < OBSTACLE_REACH)
            {
                sub_401090(0, &g_516984, &g_516964);
                if (g_5168ac.hasHitObject)
                {
                    g_5168ac.hitSpeed = (g_5168ac.speedInto * g_5169a4) >> 12;
                }
            }
            g_5168ac.position.vx += x;
            g_5168ac.position.vy += y;
        }
    }
}

// FUNCTION: 0x00401360
void sub_401360(car_t *car)
{
    object_t *object;
    s32 x, y, reach;

    g_5168ac.velocity.vx = car->velocity.vx;
    g_5168ac.velocity.vy = car->velocity.vy;
    g_5168ac.position.vx = car->x;
    g_5168ac.position.vy = car->y;
    g_5168ac.spin = 0;
    g_5168ac.hasHitAny = 0;
    g_51687c.isStuck = 0;
    g_5168ac.hitSurface = 0;
    if (car->unk_c8)
    {
        car->unk_c8--;
    }
    for (object = g_race.objects; object; object = object->next)
    {
        if (object->sheet == car->sheet && car->world.vz - object->position.vz > -object->unk_74
            && object->collides)
        {
            g_5168ac.hasHitObject = 0;
            x = object->position.vx << 8;
            g_5168ac.position.vx -= x;
            y = object->position.vy << 8;
            g_5168ac.position.vy -= y;
            if (object->radius << 8 <= MAX_REACH)
            {
                reach = object->radius << 8;
            }
            else
            {
                reach = MAX_REACH;
            }
            if (g_5168ac.position.vx > -reach && g_5168ac.position.vx < reach
                && g_5168ac.position.vy > -reach && g_5168ac.position.vy < reach)
            {
                sub_401090(object->model, &object->unk_24, &object->unk_44);
                if (g_5168ac.hasHitObject)
                {
                    g_516960 = object;
                    g_5168ac.hitSpeed = (object->unk_1c * g_5168ac.speedInto) >> 12;
                }
            }
            g_5168ac.position.vx += x;
            g_5168ac.position.vy += y;
        }
    }
    sub_401280(car);
    if (g_5168ac.hasHitAny)
    {
        car->x = g_5168ac.position.vx;
        car->y = g_5168ac.position.vy;
    }
    else
    {
        car->x += g_5168ac.velocity.vx;
        car->y += g_5168ac.velocity.vy;
    }
    if (g_5168ac.hasHitAny)
    {
        g_5168ac.spin = 0;
        car->unk_d6 = 0;
        if (car->unk_c8 == 0)
        {
            sub_401600(&car->world, 4096, car->index);
            car->unk_c8 = 20;
        }
        switch (g_5168ac.hitSurface)
        {
        case 31:
            if (g_race.track == 5 || (g_race.unk_158 == 1 && g_race.track != 7))
            {
                g_race.unk_438 = g_516960;
                sub_45dca0(car, 4);
            }
            break;
        }
        if (car->weapon == 6)
        {
            sub_42e400(car);
        }
        car->unk_c4 = g_5168ac.hitSurface;
        if (car->isComputer)
        {
            sub_445c50(car);
        }
    }
    car->unk_b8 = g_5168ac.hasHitAny;
    car->velocity.vx = g_5168ac.velocity.vx;
    car->velocity.vy = g_5168ac.velocity.vy;
    if (g_51687c.isStuck)
    {
        sub_43d250(car, 1, 40);
    }
}

// FUNCTION: 0x00401600
void sub_401600(VECTOR *position, s32 loudness, s32 player)
{
    s32 volume, sound, mode;
    soundEvent_t *message;

    if (g_5168ac.hitSpeed > 600)
    {
        volume = g_5168ac.hitSpeed / (s16)42 + 30;
    }
    else
    {
        volume = 0;
    }
    volume = volume * loudness / 4096;
    if (volume > 0)
    {
        mode = g_46c0e0[g_race.track / 10][g_5168ac.hitSurface];
        if (mode > 1)
        {
            sound = mode;
        }
        else if (mode == 1)
        {
            sound = 70;
        }
        else
        {
            g_46c030 = 0;
            sound = -1;
        }
        if (g_46c030 == 0)
        {
            sound = g_46c038[g_race.track / 10][g_5168ac.hitSurface];
        }
        if (g_46c030 == 0 && mode == 1)
        {
            g_46c030 = 5;
        }
        if (g_46c030)
        {
            g_46c030--;
        }
        if (sound != -1)
        {
            sub_41d070(sound, 0, 0, volume, position);
            if (loudness == 4096 && g_game->mode == 4 && g_netActive)
            {
                message = (soundEvent_t *)g_58fcd4;
                message->sound = sound;
                message->volume = volume;
                message->car = player;
                sub_43a3f0(9);
            }
        }
    }
}

// FUNCTION: 0x00401730
void sub_401730(effect_t *effect)
{
    object_t *object;
    placedQuad_t *obstacle;
    s32 x, y, reach;

    g_5168ac.velocity.vx = effect->velocity.vx;
    g_5168ac.velocity.vy = effect->velocity.vy;
    g_5168ac.position.vx = effect->x;
    g_5168ac.position.vy = effect->y;
    g_5168ac.spin = 0;
    g_5168ac.hasHitAny = 0;
    for (object = g_race.objects; object; object = object->next)
    {
        if (object->sheet == effect->sheet && effect->world.vz - object->position.vz > -160
            && object->collides)
        {
            g_5168ac.hasHitObject = 0;
            x = object->position.vx << 8;
            g_5168ac.position.vx -= x;
            y = object->position.vy << 8;
            g_5168ac.position.vy -= y;
            if (object->radius << 8 <= MAX_REACH)
            {
                reach = object->radius << 8;
            }
            else
            {
                reach = MAX_REACH;
            }
            if (g_5168ac.position.vx > -reach && g_5168ac.position.vx < reach
                && g_5168ac.position.vy > -reach && g_5168ac.position.vy < reach)
            {
                g_51687c.map = &g_50ca30[object->model];
                if (g_51687c.map->counts)
                {
                    g_47b5b0.vx = g_5168ac.position.vx >> 4;
                    g_47b5b0.vy = g_5168ac.position.vy >> 4;
                    SetTransMatrix(&g_4734f8);
                    SetRotMatrix(&object->unk_24);
                    sub_4491c0(&g_47b5b0, &g_5445a0, &g_47b590);
                    g_5168ac.position.vx = (g_47b590.vx + g_51687c.map->centreX * 8) << 4;
                    g_5168ac.position.vy = (g_47b590.vy + g_51687c.map->centreY * 8) << 4;
                    sub_4491c0(&g_5168ac.velocity, &g_5445a0, &g_47b590);
                    g_5168ac.velocity.vx = g_47b590.vx;
                    g_5168ac.velocity.vy = g_47b590.vy;
                    g_5168ac.spin = 0;
                    if (sub_401bd0())
                    {
                        g_5168ac.hasHitAny = 1;
                        g_5168ac.hasHitObject = 1;
                    }
                    g_5168ac.spin = (g_51687c.map->scale * g_5168ac.spin) >> 12;
                    g_47b5b0.vx = (g_5168ac.position.vx >> 4) - g_51687c.map->centreX * 8;
                    g_47b5b0.vy = (g_5168ac.position.vy >> 4) - g_51687c.map->centreY * 8;
                    if (g_5168ac.hasHitObject)
                    {
                        g_47b5b0.vx = g_47b5b0.vx * 4196 / 4096;
                        g_47b5b0.vy = g_47b5b0.vy * 4196 / 4096;
                    }
                    SetRotMatrix(&object->unk_44);
                    sub_4491c0(&g_47b5b0, &g_5445a0, &g_47b590);
                    g_5168ac.position.vx = ((g_47b590.vx * g_51687c.map->drawnScale) << 4) >> 12;
                    g_5168ac.position.vy = ((g_47b590.vy * g_51687c.map->drawnScale) << 4) >> 12;
                    sub_4491c0(&g_5168ac.velocity, &g_5445a0, &g_47b590);
                    g_5168ac.velocity.vx = (g_47b590.vx * g_51687c.map->drawnScale) >> 12;
                    g_5168ac.velocity.vy = (g_47b590.vy * g_51687c.map->drawnScale) >> 12;
                }
                if (g_5168ac.hasHitObject)
                {
                    g_516960 = object;
                    g_5168ac.hitSpeed = (object->unk_1c * g_5168ac.speedInto) >> 12;
                }
            }
            g_5168ac.position.vx += x;
            g_5168ac.position.vy += y;
        }
    }
    for (obstacle = g_516870; obstacle; obstacle = obstacle->next)
    {
        if (effect->world.vz - obstacle->position.vz > -100)
        {
            g_5168ac.hasHitObject = 0;
            x = obstacle->position.vx << 8;
            g_5168ac.position.vx -= x;
            y = obstacle->position.vy << 8;
            g_5168ac.position.vy -= y;
            if (g_5168ac.position.vx > -OBSTACLE_REACH && g_5168ac.position.vx < OBSTACLE_REACH
                && g_5168ac.position.vy > -OBSTACLE_REACH && g_5168ac.position.vy < OBSTACLE_REACH)
            {
                sub_401090(0, &g_516984, &g_516964);
                if (g_5168ac.hasHitObject)
                {
                    g_5168ac.hitSpeed = (g_5168ac.speedInto * g_5169a4) >> 12;
                }
            }
            g_5168ac.position.vx += x;
            g_5168ac.position.vy += y;
        }
    }
    if (g_5168ac.hasHitAny)
    {
        effect->x = g_5168ac.position.vx;
        effect->y = g_5168ac.position.vy;
    }
    else
    {
        effect->x += g_5168ac.velocity.vx;
        effect->y += g_5168ac.velocity.vy;
    }
    if (g_5168ac.hasHitAny)
    {
        sub_401600(&effect->world, 3072, 0);
        effect->velocity.vz = -1200;
    }
    effect->velocity.vx = g_5168ac.velocity.vx;
    effect->velocity.vy = g_5168ac.velocity.vy;
}

// FUNCTION: 0x00401bd0
s32 sub_401bd0(void)
{
    s32 hit;

    hit = 0;
    sub_401c80();
    g_51687c.escapes = 0;
    g_51687c.bounces = 0;
    do
    {
        sub_402210();
        if (g_51687c.isInside)
        {
            sub_402df0();
        }
    } while (g_51687c.isInside);
    g_51687c.unk_08 = 0;
    if (g_51687c.hasHit)
    {
        hit = 1;
        sub_401dc0();
        while (sub_401e00())
        {
            sub_401dc0();
        }
    }
    g_5168ac.position.vx = (g_5168ac.originX << 8) + g_5168ac.path.x1;
    g_5168ac.position.vy = (g_5168ac.originY << 8) + g_5168ac.path.y1;
    g_51687c.ignoredBox = 0;
    return hit;
}

// FUNCTION: 0x00401c80
void sub_401c80(void)
{
    if (g_5168ac.velocity.vy < 0)
    {
        g_5168ac.row = (g_5168ac.velocity.vy + g_5168ac.position.vy - 0x100) >> CELL_SHIFT;
    }
    else
    {
        g_5168ac.row = (g_5168ac.position.vy - 0x100) >> CELL_SHIFT;
    }
    g_5168ac.originY = g_5168ac.row << 5;
    g_5168ac.path.y0 = g_5168ac.position.vy - (g_5168ac.originY << 8);
    g_5168ac.path.y1 = g_5168ac.velocity.vy + g_5168ac.path.y0;
    if (g_5168ac.velocity.vx < 0)
    {
        g_5168ac.column = (g_5168ac.velocity.vx + g_5168ac.position.vx - 0x100) >> CELL_SHIFT;
    }
    else
    {
        g_5168ac.column = (g_5168ac.position.vx - 0x100) >> CELL_SHIFT;
    }
    g_5168ac.originX = g_5168ac.column << 5;
    g_5168ac.path.x0 = g_5168ac.position.vx - (g_5168ac.originX << 8);
    g_5168ac.path.x1 = g_5168ac.velocity.vx + g_5168ac.path.x0;
}

// FUNCTION: 0x00401d50
void sub_401d50(void)
{
    g_5168ac.path.y1 += 0x80;
    g_5168ac.path.x1 -= 0x80;
    g_5168ac.path.y0 += 0x80;
    g_5168ac.path.x0 -= 0x80;
    if (g_5168ac.path.y1 <= 0)
    {
        sub_4036b0(&g_5168ac.path.y1);
    }
    if (g_5168ac.path.x1 <= 0)
    {
        sub_403670(&g_5168ac.path.x1);
    }
}

// FUNCTION: 0x00401dc0
void sub_401dc0(void)
{
    sub_402790();
    g_51687c.ignoredBox = g_51687c.nearestBox;
    g_51687c.bounces++;
    if (g_51687c.bounces == 5)
    {
        sub_401d50();
        g_51687c.bounces = 0;
    }
    g_5168ac.unk_68++;
}

// FUNCTION: 0x00401e00
s32 sub_401e00(void)
{
    if (g_5168ac.path.y1 <= 0)
    {
        sub_4036b0(&g_5168ac.path.y1);
    }
    if (g_5168ac.path.x1 <= 0)
    {
        sub_403670(&g_5168ac.path.x1);
    }
    do
    {
        sub_402210();
        if (g_51687c.isInside)
        {
            sub_402df0();
        }
    } while (g_51687c.isInside);
    return g_51687c.hasHit;
}

// FUNCTION: 0x00401e50
s32 sub_401e50(void)
{
    if (g_5168ac.wallBounds.x1 > g_5168ac.path.x0 && g_5168ac.wallBounds.x0 < g_5168ac.path.x0
        && g_5168ac.wallBounds.y1 > g_5168ac.path.y0 && g_5168ac.wallBounds.y0 < g_5168ac.path.y0)
    {
        return sub_402bf0();
    }
    if (g_5168ac.pathBounds.x1 == g_5168ac.pathBounds.x0)
    {
        return sub_401f80();
    }
    if (g_5168ac.wallBounds.x0 == g_5168ac.wallBounds.x1)
    {
        return sub_401fc0();
    }
    g_5168ac.wallSteepness = abs(g_5168ac.wallSlope);
    sub_402560();
    return sub_401ee0();
}

// FUNCTION: 0x00401ee0
s32 sub_401ee0(void)
{
    if (g_5168ac.pathSteepness > 0xff)
    {
        if (g_5168ac.pathBounds.y0 > g_5168ac.crossingY
            || g_5168ac.pathBounds.y1 < g_5168ac.crossingY)
        {
            return 0;
        }
    }
    else
    {
        if (g_5168ac.pathBounds.x0 > g_5168ac.crossingX
            || g_5168ac.pathBounds.x1 < g_5168ac.crossingX)
        {
            return 0;
        }
    }
    if (g_5168ac.wallSteepness > 0xff)
    {
        if (g_5168ac.wallBounds.y0 > g_5168ac.crossingY
            || g_5168ac.wallBounds.y1 < g_5168ac.crossingY)
        {
            return 0;
        }
    }
    else
    {
        if (g_5168ac.wallBounds.x0 > g_5168ac.crossingX
            || g_5168ac.wallBounds.x1 < g_5168ac.crossingX)
        {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: 0x00401f80
s32 sub_401f80(void)
{
    g_5168ac.crossingX = g_5168ac.pathBounds.x0;
    sub_402b90(&g_5168ac.wall);
    if (g_5168ac.pathBounds.y0 <= g_5168ac.crossingY
        && g_5168ac.pathBounds.y1 >= g_5168ac.crossingY)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00401fc0
s32 sub_401fc0(void)
{
    g_5168ac.crossingX = g_5168ac.wallBounds.x0;
    sub_402b90(&g_5168ac.path);
    if (g_5168ac.wallBounds.y0 <= g_5168ac.crossingY
        && g_5168ac.wallBounds.y1 >= g_5168ac.crossingY)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00402000
void sub_402000(collisionLine_t *box)
{
    g_5168ac.wallBounds.x0 = g_5168ac.wall.x0 = box->bounds.x0 * 128 + g_5168ac.cellX;
    g_5168ac.wallBounds.x1 = g_5168ac.wall.x1 = box->bounds.x1 * 128 + g_5168ac.cellX;
    g_5168ac.solidSide = box->kind;
    if (g_5168ac.solidSide & KIND_FLIPPED)
    {
        g_5168ac.wallBounds.y1 = g_5168ac.wall.y0 = box->bounds.y1 * 128 + g_5168ac.cellY;
        g_5168ac.wallBounds.y0 = g_5168ac.wall.y1 = box->bounds.y0 * 128 + g_5168ac.cellY;
    }
    else
    {
        g_5168ac.wallBounds.y0 = g_5168ac.wall.y0 = box->bounds.y0 * 128 + g_5168ac.cellY;
        g_5168ac.wallBounds.y1 = g_5168ac.wall.y1 = box->bounds.y1 * 128 + g_5168ac.cellY;
    }
    g_5168ac.wallSlope = box->slope;
    g_5168ac.solidSide &= KIND_SIDE;
}

// FUNCTION: 0x004020c0
void sub_4020c0(void)
{
    collisionLine_t *box;
    s32 x0, y0, x1, y1, count;

    x0 = (g_5168ac.pathBounds.x0 - g_5168ac.cellX) >> 7;
    x1 = (g_5168ac.pathBounds.x1 - g_5168ac.cellX) >> 7;
    y0 = (g_5168ac.pathBounds.y0 - g_5168ac.cellY) >> 7;
    y1 = (g_5168ac.pathBounds.y1 - g_5168ac.cellY) >> 7;
    box = g_51687c.map->cells[g_51687c.cell];
    for (count = g_51687c.map->counts[g_51687c.cell]; count > 0; count--)
    {
        if (box->bounds.x0 <= x1 && box->bounds.x1 >= x0
            && box->bounds.y0 <= y1 && box->bounds.y1 >= y0)
        {
            g_51687c.box = box;
            if (box != g_51687c.ignoredBox)
            {
                sub_402000(box);
                if (sub_401e50() && g_5168ac.solidSide)
                {
                    sub_4026d0();
                }
            }
            if (g_51687c.isInside)
            {
                break;
            }
        }
        box++;
    }
}

// FUNCTION: 0x004021b0
void sub_4021b0(void)
{
    if (g_5168ac.path.x0 == g_5168ac.path.x1)
    {
        g_5168ac.pathSlope = NOWHERE;
    }
    else
    {
        g_5168ac.pathSlope = ((g_5168ac.path.y1 - g_5168ac.path.y0) << 8) / (g_5168ac.path.x1
            - g_5168ac.path.x0);
    }
    g_5168ac.pathSteepness = abs(g_5168ac.pathSlope);
}

// FUNCTION: 0x00402210
s32 sub_402210(void)
{
    s16 firstColumn, lastColumn;
    s16 firstRow, lastRow;
    s16 column, row;

    do
    {
        sub_4021b0();
        if (g_5168ac.path.x0 <= g_5168ac.path.x1)
        {
            g_5168ac.pathBounds.x1 = g_5168ac.path.x1;
            g_5168ac.pathBounds.x0 = g_5168ac.path.x0;
        }
        else
        {
            g_5168ac.pathBounds.x1 = g_5168ac.path.x0;
            g_5168ac.pathBounds.x0 = g_5168ac.path.x1;
        }
        if (g_5168ac.path.y1 >= g_5168ac.path.y0)
        {
            g_5168ac.pathBounds.y1 = g_5168ac.path.y1;
            g_5168ac.pathBounds.y0 = g_5168ac.path.y0;
        }
        else
        {
            g_5168ac.pathBounds.y1 = g_5168ac.path.y0;
            g_5168ac.pathBounds.y0 = g_5168ac.path.y1;
        }
        firstColumn = g_5168ac.column;
        if (firstColumn < 0)
        {
            firstColumn = 0;
        }
        if (firstColumn >= g_51687c.map->width)
        {
            return 0;
        }
        lastColumn = g_5168ac.column + g_5168ac.pathBounds.x1 / 0x2000;
        if (lastColumn >= g_51687c.map->width)
        {
            lastColumn = g_51687c.map->width - 1;
        }
        if (lastColumn < 0)
        {
            return 0;
        }
        firstRow = g_5168ac.row;
        if (firstRow < 0)
        {
            firstRow = 0;
        }
        if (firstRow >= g_51687c.map->height)
        {
            return 0;
        }
        lastRow = g_5168ac.row + g_5168ac.pathBounds.y1 / 0x2000;
        if (lastRow >= g_51687c.map->height)
        {
            lastRow = g_51687c.map->height - 1;
        }
        if (lastRow < 0)
        {
            return 0;
        }
        g_51687c.hasHit = 0;
        g_51687c.isInside = 0;
        g_5168ac.cellY = (firstRow - g_5168ac.row) << CELL_SHIFT;
        for (row = firstRow; row <= lastRow; row++)
        {
            g_5168ac.cellX = (firstColumn - g_5168ac.column) << CELL_SHIFT;
            for (column = firstColumn; column <= lastColumn; column++)
            {
                g_51687c.cell = g_51687c.map->width * row + column;
                sub_4020c0();
                if (g_51687c.isInside)
                {
                    return 0;
                }
                g_5168ac.cellX += 0x2000;
            }
            g_5168ac.cellY += 0x2000;
        }
        if (g_51687c.hasHit && g_5168ac.tiedBox)
        {
            sub_402450();
        }
    } while (g_51687c.hasHit && g_5168ac.tiedBox);
    /* BUG: no return value here, but nothing uses it */
}

// FUNCTION: 0x00402450
void sub_402450(void)
{
    s16 dx, dy, length, angle;

    /* BUG: an assignment where a comparison was meant */
    if ((g_5168ac.nearestX == g_5168ac.path.x0 && (g_5168ac.nearestY = g_5168ac.path.y0))
        || g_5168ac.turns)
    {
        g_5168ac.insideCell = g_5168ac.tiedCell;
        g_5168ac.insideBox = g_5168ac.tiedBox;
        g_5168ac.turns = 0;
        sub_402df0();
    }
    else
    {
        g_5168ac.turns++;
        dy = g_5168ac.path.y1 - g_5168ac.path.y0;
        dx = g_5168ac.path.x1 - g_5168ac.path.x0;
        length = sub_402b80(dx, dy);
        angle = ArcTan(dx, dy) + 64;
        if (angle >= 2048)
        {
            angle -= 4096;
        }
        g_5168ac.path.y1 = ((Sin(angle) * length) >> 12) + g_5168ac.path.y0;
        g_5168ac.path.x1 = ((Cos(angle) * length) >> 12) + g_5168ac.path.x0;
        if (g_5168ac.path.y1 <= 0)
        {
            sub_4036b0(&g_5168ac.path.y1);
        }
        if (g_5168ac.path.x1 <= 0)
        {
            sub_403670(&g_5168ac.path.x1);
        }
    }
}

// FUNCTION: 0x00402560
void sub_402560(void)
{
    s32 offset, slope, difference;

    if (g_5168ac.pathSteepness > g_5168ac.wallSteepness)
    {
        slope = g_5168ac.wallSlope;
        offset = (g_5168ac.path.x0 - g_5168ac.wall.x0) * slope;
        if (TOO_LARGE(offset))
        {
            sub_4026c0();
            return;
        }
        offset = (offset >> 8) - g_5168ac.path.y0 + g_5168ac.wall.y0;
        difference = g_5168ac.pathSlope - slope;
        if (difference == 0)
        {
            sub_4026c0();
            return;
        }
        g_5168ac.crossingX = g_5168ac.path.x0 + (offset << 8) / difference;
        offset = (g_5168ac.crossingX - g_5168ac.wall.x0) * slope;
        if (TOO_LARGE(offset))
        {
            sub_4026c0();
            return;
        }
        g_5168ac.crossingY = (offset >> 8) + g_5168ac.wall.y0;
    }
    else
    {
        slope = g_5168ac.pathSlope;
        offset = (g_5168ac.wall.x0 - g_5168ac.path.x0) * slope;
        if (TOO_LARGE(offset))
        {
            sub_4026c0();
            return;
        }
        offset = (offset >> 8) - g_5168ac.wall.y0 + g_5168ac.path.y0;
        difference = g_5168ac.wallSlope - slope;
        if (difference == 0)
        {
            sub_4026c0();
            return;
        }
        g_5168ac.crossingX = g_5168ac.wall.x0 + (offset << 8) / difference;
        offset = (g_5168ac.crossingX - g_5168ac.path.x0) * slope;
        if (TOO_LARGE(offset))
        {
            sub_4026c0();
            return;
        }
        g_5168ac.crossingY = (offset >> 8) + g_5168ac.path.y0;
    }
}

// FUNCTION: 0x004026c0
void sub_4026c0(void)
{
    g_5168ac.crossingY = g_5168ac.crossingX = NOWHERE;
}

// FUNCTION: 0x004026d0
void sub_4026d0(void)
{
    s32 distance, nearest;

    if (g_51687c.hasHit == 0)
    {
        g_51687c.hasHit = 1;
    }
    else
    {
        if (g_5168ac.pathSteepness < 256)
        {
            distance = abs(g_5168ac.crossingX - g_5168ac.path.x0);
            nearest = abs(g_5168ac.nearestX - g_5168ac.path.x0);
        }
        else
        {
            distance = abs(g_5168ac.crossingY - g_5168ac.path.y0);
            nearest = abs(g_5168ac.nearestY - g_5168ac.path.y0);
        }
        if (nearest == distance)
        {
            g_5168ac.tiedBox = g_51687c.box;
            g_5168ac.tiedCell = g_51687c.cell;
            return;
        }
        if (nearest < distance)
        {
            return;
        }
    }
    g_5168ac.nearestX = g_5168ac.crossingX;
    g_5168ac.nearestY = g_5168ac.crossingY;
    g_51687c.nearestBox = g_51687c.box;
    g_51687c.nearestCell = g_51687c.cell;
    g_5168ac.tiedBox = 0;
}

// FUNCTION: 0x00402790
void sub_402790(void)
{
    g_5168ac.surface = g_51687c.nearestBox->kind & KIND_SURFACE;
    g_5168ac.material = g_46c188[g_5168ac.surface];
    g_5168ac.wallAngle = g_51687c.nearestBox->angle & 0x7ff;
    g_5168ac.heading = ArcTan(g_5168ac.velocity.vx, g_5168ac.velocity.vy);
    if (g_5168ac.surface)
    {
        g_5168ac.hitSurface = g_5168ac.surface;
    }
    g_5168ac.turnAngle = ((g_5168ac.wallAngle - g_5168ac.heading) & 0x7ff) * 2;
    if (g_5168ac.turnAngle > 0x7ff)
    {
        g_5168ac.turnAngle -= 4096;
    }
    g_5168ac.speed = sub_402b80(g_5168ac.velocity.vx, g_5168ac.velocity.vy);
    sub_402ae0((g_5168ac.wallAngle - g_5168ac.heading) & 0x7ff);
    sub_402b30((g_5168ac.wallAngle - g_5168ac.heading) & 0x7ff);
    g_5168ac.unk_94 = g_5168ac.isBackward ^ g_5168ac.isBehind;
    if (g_5168ac.unk_94)
    {
        g_5168ac.speedAcross = g_5168ac.speedAlong;
    }
    else
    {
        g_5168ac.speedAcross = -g_5168ac.speedAlong;
    }
    sub_4028b0();
}

// FUNCTION: 0x004028b0
void sub_4028b0(void)
{
    s16 angle;
    s32 dy, dx, push;
    s16 sine, cosine;

    cosine = Cos(g_5168ac.turnAngle) >> 4;
    sine = Sin(g_5168ac.turnAngle) >> 4;
    dx = g_5168ac.path.x1 - g_5168ac.nearestX;
    dy = g_5168ac.path.y1 - g_5168ac.nearestY;
    g_5168ac.path.x1 = ((dx * cosine) >> 8) - ((dy * sine) >> 8) + g_5168ac.nearestX;
    g_5168ac.path.y1 = ((dy * cosine) >> 8) + ((dx * sine) >> 8) + g_5168ac.nearestY;
    g_5168ac.path.x0 = g_5168ac.nearestX;
    g_5168ac.path.y0 = g_5168ac.nearestY;
    sub_402a80();
    angle = g_5168ac.wallAngle;
    if (g_5168ac.isBackward)
    {
        angle ^= 0xf800;
    }
    g_5168ac.velocity.vx = (Cos(angle) * g_5168ac.speedAlong) >> 12;
    g_5168ac.velocity.vy = (Sin(angle) * g_5168ac.speedAlong) >> 12;
    push = (g_46c1d8[g_5168ac.material] * g_5168ac.speedInto) >> 8;
    angle = g_5168ac.wallAngle & 0x7ff;
    if (angle != 1024)
    {
        if (angle & 1024)
        {
            angle = -angle;
        }
        angle &= 1023;
    }
    if (g_5168ac.isBehind)
    {
        g_5168ac.pushX = Sin(angle);
    }
    else
    {
        g_5168ac.pushX = -Sin(angle);
    }
    g_5168ac.velocity.vx += (g_5168ac.pushX * push) >> 12;
    angle = (g_5168ac.wallAngle + 1024) & 0x7ff;
    if (angle != 1024)
    {
        if (angle & 1024)
        {
            angle = -angle;
        }
        angle &= 1023;
    }
    if (g_5168ac.isBehind << 10 != (g_5168ac.wallAngle & 1024))
    {
        g_5168ac.pushY = -Sin(angle);
    }
    else
    {
        g_5168ac.pushY = Sin(angle);
    }
    g_5168ac.velocity.vy += (g_5168ac.pushY * push) >> 12;
}

// FUNCTION: 0x00402a80
void sub_402a80(void)
{
    s32 change;

    change = ((g_5168ac.speedAcross - g_5168ac.spin) * g_46c1e8[g_5168ac.material]) >> 8;
    g_5168ac.spin += change;
    change >>= g_46c1f8[g_5168ac.material];
    if (g_5168ac.unk_94)
    {
        g_5168ac.speedAlong -= change;
    }
    else
    {
        g_5168ac.speedAlong += change;
    }
}

// FUNCTION: 0x00402ae0
void sub_402ae0(s32 angle)
{
    g_5168ac.speedInto = (Sin(angle) * g_5168ac.speed) >> 12;
    if ((g_5168ac.wallAngle - g_5168ac.heading) & 0x800)
    {
        g_5168ac.isBehind = 1;
    }
    else
    {
        g_5168ac.isBehind = 0;
    }
}

// FUNCTION: 0x00402b30
void sub_402b30(s32 angle)
{
    g_5168ac.speedAlong = (abs(Cos(angle)) * g_5168ac.speed) >> 12;
    if ((g_5168ac.wallAngle - g_5168ac.heading + 1024) & 0x800)
    {
        g_5168ac.isBackward = 1;
    }
    else
    {
        g_5168ac.isBackward = 0;
    }
}

// FUNCTION: 0x00402b80
s32 sub_402b80(s32 x, s32 y)
{
    return SquareRoot((x * x + y * y) >> 8);
}

// FUNCTION: 0x00402b90
void sub_402b90(line_t *line)
{
    s32 dx, offset, slope;

    slope = line->y1 - line->y0;
    dx = line->x1 - line->x0;
    if (dx)
    {
        slope = (slope << 8) / dx;
        offset = slope * (g_5168ac.crossingX - line->x0);
        if (TOO_LARGE(offset))
        {
            g_5168ac.crossingY = NOWHERE;
        }
        else
        {
            g_5168ac.crossingY = (offset >> 8) + line->y0;
        }
    }
    else
    {
        g_5168ac.crossingY = NOWHERE;
    }
}

// FUNCTION: 0x00402bf0
s32 sub_402bf0(void)
{
    s32 offset, slope;

    if (g_5168ac.solidSide == 0)
    {
        return sub_402dc0();
    }
    if (g_5168ac.pathBounds.x1 == g_5168ac.pathBounds.x0)
    {
        return sub_4036f0();
    }
    if (g_5168ac.wallBounds.x0 == g_5168ac.wallBounds.x1)
    {
        return sub_401fc0();
    }
    if (g_5168ac.wallBounds.y1 == g_5168ac.wallBounds.y0)
    {
        g_5168ac.wallSteepness = abs(g_5168ac.wallSlope);
        sub_402560();
        return sub_401ee0();
    }
    slope = g_5168ac.wallSlope;
    g_5168ac.wallSteepness = abs(slope);
    offset = (g_5168ac.path.x0 - g_5168ac.wall.x0) * slope;
    if (TOO_LARGE(offset))
    {
        return sub_402da0();
    }
    offset = (offset >> 8) + g_5168ac.wall.y0;
    if (g_5168ac.solidSide == 0x40)
    {
        if (g_5168ac.path.y0 < offset)
        {
            return sub_402dc0();
        }
    }
    else if (g_5168ac.path.y0 > offset)
    {
        return sub_402dc0();
    }
    if (g_5168ac.pathSlope == g_5168ac.wallSlope)
    {
        return sub_402da0();
    }
    g_5168ac.crossingX = g_5168ac.path.x0
        + ((offset - g_5168ac.path.y0) << 8) / (g_5168ac.pathSlope - slope);
    if (g_5168ac.pathSlope > g_5168ac.wallSlope)
    {
        offset = (g_5168ac.crossingX - g_5168ac.wall.x0) * slope;
        if (TOO_LARGE(offset))
        {
            return sub_402da0();
        }
        g_5168ac.crossingY = (offset >> 8) + g_5168ac.wall.y0;
    }
    else
    {
        offset = (g_5168ac.crossingX - g_5168ac.path.x0) * g_5168ac.pathSlope;
        if (TOO_LARGE(offset))
        {
            return sub_402da0();
        }
        g_5168ac.crossingY = (offset >> 8) + g_5168ac.path.y0;
    }
    return sub_401ee0();
}

// FUNCTION: 0x00402da0
s32 sub_402da0(void)
{
    g_5168ac.crossingY = g_5168ac.crossingX = NOWHERE;
    return sub_401ee0();
}

// FUNCTION: 0x00402dc0
s32 sub_402dc0(void)
{
    g_5168ac.insideBox = g_51687c.box;
    g_5168ac.insideCell = g_51687c.cell;
    g_51687c.isInside = 1;
    return 0;
}

// FUNCTION: 0x00402df0
void sub_402df0(void)
{
    s32 step;

    g_51687c.escapes++;
    if (g_51687c.escapes >= 20)
    {
        sub_403650();
        return;
    }
    if (!sub_402eb0())
    {
        sub_403650();
        return;
    }
    step = Sin(g_5168ac.turnAngle) >> 4;
    g_5168ac.path.y0 += step;
    if (g_5168ac.path.y0 <= 0)
    {
        sub_4036b0(&g_5168ac.path.y0);
    }
    g_5168ac.path.y1 += step;
    if (g_5168ac.path.y1 <= 0)
    {
        sub_4036b0(&g_5168ac.path.y1);
    }
    step = Cos(g_5168ac.turnAngle) >> 4;
    g_5168ac.path.x0 += step;
    if (g_5168ac.path.x0 <= 0)
    {
        sub_403670(&g_5168ac.path.x0);
    }
    g_5168ac.path.x1 += step;
    if (g_5168ac.path.x1 <= 0)
    {
        sub_403670(&g_5168ac.path.x1);
    }
}

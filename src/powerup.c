/* powerup.c -- power-ups that cars carry */

#include <stdlib.h>

#include "powerup.h"
#include "car.h"
#include "carphys.h"
#include "game.h"
#include "gamemath.h"
#include "geometry.h"
#include "hud.h"
#include "loader.h"
#include "option.h"
#include "race.h"
#include "racehud.h"
#include "sndevent.h"
#include "sound.h"
#include "weapon.h"

// FUNCTION: 0x0042cbf0
void sub_42cbf0(car_t *car)
{
    switch (car->weapon)
    {
    case 1:
        sub_42d2f0(car);
        break;
    case 2:
        sub_42db00(car);
        break;
    case 5:
        sub_42e090(car);
        break;
    case 6:
        sub_42e2d0(car);
        break;
    case 7:
        sub_42e420(car);
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        break;
    }
}

// FUNCTION: 0x0042cc50
void sub_42cc50(car_t *car)
{
    switch (car->weapon)
    {
    case 1:
        sub_42d630(car);
        break;
    case 2:
        sub_42dc10(car);
        break;
    case 5:
        sub_42e130(car);
        break;
    case 6:
        sub_42e2e0(car);
        break;
    case 7:
        sub_42e6a0(car);
        break;
    case 8:
        sub_42ea50(car);
        break;
    case 9:
        sub_42ef80(car);
        break;
    case 10:
        break;
    case 11:
        sub_42f360(car);
        break;
    case 12:
        sub_42f5d0(car);
        break;
    default:
        if (car->model == 14)
            sub_42ea50(car);
        else
            sub_42f750(car);
        break;
    }
}

// FUNCTION: 0x0042cce0
void sub_42cce0(car_t *car)
{
    if (g_race.unk_108)
    {
        g_race.unk_10c = 1;
        return;
    }
    if (car->unk_94 && !car->unk_150 && !car->unk_a8 && !car->finished)
    {
        switch (car->weapon)
        {
        case 1:
            sub_42d7f0(car);
            break;
        case 2:
            sub_42de80(car);
            break;
        case 7:
            sub_42e820(car);
            break;
        case 8:
            sub_42ea70(car);
            break;
        case 10:
            sub_42f0b0(car);
            break;
        case 11:
            sub_42f3d0(car);
            break;
        case 5:
        case 6:
        case 9:
        case 12:
            break;
        default:
            if (car->model == 14 && g_race.unk_e8 == 0)
                sub_42ec20(car);
            else if (car->model == 24)
                car->unk_262 = sub_41d140(1, 1, car->index, 0, 0x80, &car->world);
            else
                car->unk_262 =
                    sub_41d140(1, (car->index & 3) + 1, car->index, 0, 0x80, &car->world);
            break;
        }
    }
}

// FUNCTION: 0x0042ce30
void sub_42ce30(car_t *car)
{
    if (car->unk_94 && !car->finished)
    {
        switch (car->weapon)
        {
        case 1:
            sub_42da20(car);
            break;
        case 2:
            sub_42dfb0(car);
            break;
        case 7:
            sub_42e920(car);
            break;
        case 8:
            sub_42edd0(car, 300);
            break;
        case 10:
            sub_42f260(car);
            break;
        case 11:
            sub_42f4c0(car);
            break;
        case 5:
        case 6:
        case 9:
        case 12:
            break;
        default:
            if (car->model == 14)
                sub_42edd0(car, 440);
            break;
        }
    }
}

// FUNCTION: 0x0042ced0
void sub_42ced0(car_t *car)
{
    switch (car->weapon)
    {
    case 1:
    case 2:
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    default:
        sub_42f720(car);
        break;
    }
}

// FUNCTION: 0x0042cf10
void sub_42cf10(car_t *car)
{
    s32 type = car->weapon;

    switch (type)
    {
    case 1:
        sub_42d4b0(car);
        break;
    case 2:
        sub_42de60(car);
        break;
    case 5:
        sub_42e2a0(car);
        break;
    case 6:
        sub_42e3e0(car);
        break;
    case 7:
        sub_42e590(car);
        break;
    case 8:
        sub_42ea40(car);
        break;
    case 9:
        sub_42ef70(car);
        break;
    case 10:
        sub_42f0a0(car);
        break;
    case 11:
        sub_42f3c0(car);
        break;
    case 12:
        sub_42f660(car);
        break;
    default:
        sub_42f720(car);
        break;
    }
    if (car->model == 14 && type != 0)
        car->weaponState.hammer.length = 0;
    sub_40d430(car);
    sub_4207f0(car);
    if (type >= 5 && type <= 6)
        sub_42f820(car);
}

// FUNCTION: 0x0042d000
void sub_42d000(car_t *car)
{
    do
        sub_42cf10(car);
    while (car->weapon != 0);
}

// FUNCTION: 0x0042d020
void sub_42d020(car_t *car)
{
    car->unk_288 = 0;
    switch (car->weapon)
    {
    case 1:
        car->weaponState.hammer.head->visible = 0;
        car->weaponState.hammer.handle->visible = 0;
        break;
    case 2:
        car->weaponState.bubble.sprite->visible = 0;
        break;
    case 5:
        car->weaponState.bubble.sprite->visible = 0;
        break;
    case 7:
        sub_41c670(car->weaponState.hammer.length, 0);
        break;
    case 9:
        break;
    case 8:
    case 10:
    case 11:
        break;
    }
    if (car->unk_268 > -1)
        sub_41d250(car->unk_268, car->index, &car->world, car->unk_288);
}

// FUNCTION: 0x0042d0e0
void sub_42d0e0(car_t *car)
{
    switch (car->weapon)
    {
    case 1:
        car->weaponState.hammer.head->visible = 1;
        car->weaponState.hammer.handle->visible = 1;
        break;
    case 2:
        car->unk_288 = 0x1e00;
        car->weaponState.bubble.sprite->visible = 1;
        break;
    case 5:
        car->unk_288 = 0x3f80;
        car->weaponState.bubble.sprite->visible = 1;
        break;
    case 6:
        car->unk_288 = 0x1068;
        break;
    case 7:
        sub_41c670(car->weaponState.hammer.length, 1);
        break;
    case 9:
        car->unk_288 = 0x3f80;
        break;
    case 8:
    case 10:
    case 11:
        break;
    }
}

// FUNCTION: 0x0042d1a0
void sub_42d1a0(car_t *car)
{
    switch (car->weapon)
    {
    case 1:
        sub_420a80(car, car->weaponState.hammer.swings);
        break;
    case 2:
        sub_420a80(car, (car->weaponState.bubble.limit - 70) / 10);
        break;
    case 5:
        sub_420a80(car, (s16)(car->weaponState.hammer.swings / 18));
        break;
    case 6:
        sub_420a80(car, (s16)(car->weaponState.hammer.swings / 25));
        break;
    case 7:
        sub_420a80(car, car->weaponState.hammer.swings);
        break;
    case 8:
        sub_420a80(car, car->weaponState.hammer.swings);
        break;
    case 9:
        sub_420a80(car, (s16)(car->weaponState.hammer.swings / 11));
        break;
    case 10:
        sub_420a80(car, car->weaponState.hammer.swings);
        break;
    case 11:
        sub_420a80(car, car->weaponState.hammer.swings);
        break;
    case 12:
        sub_420a80(car, (s16)(car->weaponState.hammer.swings / 5));
        break;
    }
}

// FUNCTION: 0x0042d2c0
void sub_42d2c0(car_t *car)
{
    if (car->unk_268 != -1)
    {
        sub_41d350(car->unk_268, car->index);
        car->unk_268 = -1;
    }
}

/* Place the hammer's two models. */
// FUNCTION: 0x0042d2f0
void sub_42d2f0(car_t *car)
{
    hammer_t *hammer = &car->weaponState.hammer;
    sprite_t *sprite = hammer->head;
    SVECTOR angle;
    SVECTOR offset;
    VECTOR pos;
    MATRIX m;
    s16 length = hammer->length;
    s32 height;

    angle.vx = car->rotation.vx;
    angle.vy = car->rotation.vy;
    angle.vz = car->rotation.vz;
    RotMatrix(&angle, &m);
    m.t[0] = car->world.vx;
    m.t[1] = car->world.vy;
    m.t[2] = car->world.vz;
    offset.vx = 0;
    offset.vy = -(length / 2);
    offset.vz = 0;
    SetTransMatrix(&m);
    SetRotMatrix(&m);
    sub_4491c0(&offset, &g_5445a0, &pos);
    sprite->position.vx = pos.vx;
    sprite->position.vy = pos.vy;
    sprite->position.vz = pos.vz;
    height = 45 - (s16)(hammer->length / 9);
    sub_408e80(sprite, hammer->length - 10, height);
    sprite->rotation.vz = car->rotation.vz + 0x400;
    sprite->rotation.vy = car->rotation.vy;
    sprite->rotation.vx = car->rotation.vx;
    sprite->unk_96 = car->sprite->unk_96;

    sprite = car->weaponState.hammer.handle;
    sub_408cd0(sprite, g_levelData.marks->unk_4 + hammer->length * (0.6 / 55) + 29.0);
    sprite->position.vx = hammer->headX;
    sprite->position.vy = hammer->headY;
    sprite->position.vz = hammer->headZ;
    sprite->rotation.vz = car->rotation.vz - 0x400;
    sprite->rotation.vy = car->rotation.vy;
    sprite->rotation.vx = car->rotation.vx;
    sprite->unk_96 = car->sprite->unk_96 - 5;
}

// FUNCTION: 0x0042d4b0
void sub_42d4b0(car_t *car)
{
    car->weapon = 0;
    sub_408f00(car->weaponState.hammer.head);
    sub_408f00(car->weaponState.hammer.handle);
}

/* Give the car a hammer. */
// FUNCTION: 0x0042d4e0
void sub_42d4e0(car_t *car)
{
    VECTOR pos = {0, 0, 0};
    hammer_t *hammer = &car->weaponState.hammer;
    s16 id;

    sub_42d000(car);
    car->unk_28c = 1;
    car->weapon = 1;
    hammer->length = 50;
    hammer->speed = 0;
    hammer->victim = -1;
    hammer->swings = 5;
    id = g_levelData.marks->unk_4 + 28;
    hammer->head = sub_408630(id, &pos, &g_470010, 20, 20, &g_470018, 0, 1, 0);
    id = g_levelData.marks->unk_4 + 29;
    hammer->handle = sub_408630(id, &pos, &g_470010, 60, 60, &g_47001c, 0, 1, 0);
    sub_4207f0(car);
}

// FUNCTION: 0x0042d590
void sub_42d590(void)
{
    s32 i;
    car_t *car;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (!car->unk_150 && !car->finished)
        {
            sub_41d070(0x31, car->index, 0, 0x80, &car->world);
            sub_42d4e0(car);
        }
    }
}

// FUNCTION: 0x0042d600
void sub_42d600(car_t *car)
{
    hammer_t *hammer = &car->weaponState.hammer;

    hammer->length = 50;
    hammer->speed = 0;
    hammer->victim = -1;
}

// FUNCTION: 0x0042d630
void sub_42d630(car_t *car)
{
    hammer_t *hammer = &car->weaponState.hammer;

    car->weaponState.hammer.length += hammer->speed;
    if (car->weaponState.hammer.length > 250)
    {
        car->weaponState.hammer.speed = -car->weaponState.hammer.speed;
        sub_41d070(0x25, car->index, 0, 0x80, &car->world);
        if (g_game->mode == 4 && g_netActive)
        {
            soundEvent_t *msg = (soundEvent_t *)g_58fcd4;

            msg->car = car->index;
            msg->sound = 0x25;
            msg->volume = 0x80;
            sub_43a3f0(9);
        }
    }
    if (car->weaponState.hammer.length < 50)
    {
        car->weaponState.hammer.length = 50;
        car->weaponState.hammer.speed = 0;
        car->weaponState.hammer.victim = -1;
    }
    sub_42d730(car);
    if (car->weaponState.hammer.speed > 0 && car->weaponState.hammer.victim < 0)
        sub_42d890(car);
    if (car->weaponState.hammer.victim >= 0)
        sub_42d930(car);
    if (car->weaponState.hammer.swings == 0 && car->weaponState.hammer.speed == 0)
        sub_42cf10(car);
}

/* Find where the head of the hammer is. */
// FUNCTION: 0x0042d730
void sub_42d730(car_t *car)
{
    s16 length = car->weaponState.hammer.length;
    SVECTOR angle;
    SVECTOR offset;
    VECTOR pos;
    MATRIX m;

    angle.vx = car->rotation.vx;
    angle.vy = car->rotation.vy;
    angle.vz = car->rotation.vz;
    RotMatrix(&angle, &m);
    m.t[0] = car->world.vx;
    m.t[1] = car->world.vy;
    m.t[2] = car->world.vz;
    SetTransMatrix(&m);
    SetRotMatrix(&m);
    offset.vx = 0;
    offset.vy = -length;
    offset.vz = 0;
    sub_4491c0(&offset, &g_5445a0, &pos);
    car->weaponState.hammer.headX = pos.vx;
    car->weaponState.hammer.headY = pos.vy;
    car->weaponState.hammer.headZ = pos.vz;
}

/* Swing the hammer. */
// FUNCTION: 0x0042d7f0
void sub_42d7f0(car_t *car)
{
    if (car->weaponState.hammer.length < 250)
    {
        car->weaponState.hammer.speed = 20;
        if (car->weaponState.hammer.swings > 0)
        {
            car->weaponState.hammer.swings--;
            sub_420a80(car, car->weaponState.hammer.swings);
            sub_41d070(0x24, car->index, 0, 0x80, &car->world);
            if (g_game->mode == 4 && g_netActive)
            {
                soundEvent_t *msg = (soundEvent_t *)g_58fcd4;

                msg->car = car->index;
                msg->sound = 0x24;
                msg->volume = 0x80;
                sub_43a3f0(9);
            }
        }
        else
            sub_42cf10(car);
    }
}

// STUB: 0x0042d890
void sub_42d890(car_t *car)
{
    hammer_t *hammer = &car->weaponState.hammer;
    s32 x = hammer->headX;
    s32 y = hammer->headY;
    s32 z = hammer->headZ;
    s32 i;

    for (i = 0; i < g_race.carCount; i++)
    {
        if (&g_cars[i] != car && abs(z - g_cars[i].world.vz) < 30)
        {
            s32 dx = x - g_cars[i].world.vx;
            s32 dy = y - g_cars[i].world.vy;

            if (SumOfSquares(dx, dy) < 1500)
                car->weaponState.hammer.victim = i;
        }
    }
}

/* Carry the car that was hit on the end of the hammer. */
// FUNCTION: 0x0042d930
void sub_42d930(car_t *car)
{
    hammer_t *hammer = &car->weaponState.hammer;
    s16 victim = hammer->victim;

    g_cars[victim].x = hammer->headX << 8;
    g_cars[victim].y = hammer->headY << 8;
    g_cars[victim].velocity.vx = car->velocity.vx + Sin(car->rotation.vz) * -1706 / 4096;
    g_cars[victim].velocity.vy = car->velocity.vy + Cos(car->rotation.vz) * 1706 / 4096;
    if (hammer->length < 100 && hammer->speed < 0 && car->velocity.vz > -100)
    {
        g_cars[victim].velocity.vz = -1000;
        g_cars[victim].z -= 5000;
    }
}

/* Swing at any car just ahead. */
// FUNCTION: 0x0042da20
void sub_42da20(car_t *car)
{
    s32 i;
    s32 index = car->index;
    s32 distance;
    s32 angle;

    for (i = 0; i < g_race.carCount; i++)
    {
        if (index != i)
        {
            if (index > i)
                distance = g_50d0c0[i][index];
            else
                distance = g_50d0c0[index][i];
            if (distance < 200 && car->weaponState.hammer.speed == 0)
            {
                s32 dx = g_cars[i].world.vx - car->world.vx;
                s32 dy = g_cars[i].world.vy - car->world.vy;

                angle = ArcTan(dx, dy);
                angle = (angle - car->rotation.vz + 0x400) & 0xfff;
                if (angle < 0xe3 || angle > 0xf1d)
                    sub_42d7f0(car);
            }
        }
    }
}

// FUNCTION: 0x0042db00
void sub_42db00(car_t *car)
{
    bubble_t *bubble = &car->weaponState.bubble;
    sprite_t *sprite = bubble->sprite;
    color_t colour;

    sprite->position.vx = car->world.vx;
    sprite->position.vy = car->world.vy;
    sprite->position.vz = car->world.vz;
    sub_408e80(sprite, car->weaponState.bubble.size, car->weaponState.bubble.size);
    colour.r = bubble->shade;
    colour.g = bubble->shade;
    colour.b = bubble->shade;
    sub_408e40(sprite, &colour);
    if (bubble->growth != 0 && bubble->isNew == 0)
    {
        sub_408cc0(sprite, 0);
        bubble->shade = 250;
    }
    else
    {
        bubble->shade = 100;
        sub_408cc0(sprite, 1);
    }
    sub_408cd0(sprite, bubble->frame / 4 + g_levelData.marks->unk_4 + 20);
    sprite->rotation.vz = 0;
    if (bubble->growth)
        bubble->frame += 4;
    else
        bubble->frame++;
    if (bubble->frame >= 32)
        bubble->frame = 0;
    sprite->rotation.vy = car->rotation.vy;
    sprite->rotation.vx = car->rotation.vx;
    sprite->unk_96 = car->sprite->unk_96;
}

// FUNCTION: 0x0042dc10
void sub_42dc10(car_t *car)
{
    bubble_t *bubble = &car->weaponState.bubble;

    bubble->size += bubble->growth;
    if (bubble->size > bubble->maxSize)
        bubble->growth = -bubble->growth;
    if (bubble->size < bubble->limit && bubble->isNew == 0)
    {
        bubble->size = bubble->limit;
        bubble->growth = 0;
        car->weaponState.bubble.limit -= 10;
        sub_420a80(car, (bubble->limit - 70) / 10);
        if (car->weaponState.bubble.limit <= 70)
            sub_42cf10(car);
    }
    if (bubble->size > bubble->limit && bubble->isNew)
    {
        bubble->size = bubble->limit;
        bubble->growth = 0;
        bubble->isNew = 0;
    }
    sub_41d250(car->unk_268, car->index, &car->world, car->unk_288);
}

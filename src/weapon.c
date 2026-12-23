/* weapon.c -- what each weapon does when a car gets it, holds it, fires it and loses it */

#include <stdlib.h>
#include <string.h>
#include "carphys.h"
#include "carupdate.h"
#include "loader.h"
#include "netgame.h"
#include "powerup.h"
#include "shot.h"
#include "weapon.h"

// GLOBAL: 0x00470020
SVECTOR g_470020 = { 0, 0, 0, 0 };
// GLOBAL: 0x00470028
color_t g_470028 = { 100, 100, 100, 0 };
// GLOBAL: 0x00470030
SVECTOR g_470030 = { 0, 0, 0, 0 };
// GLOBAL: 0x00470038
color_t g_470038 = { 200, 200, 200, 0 };
// GLOBAL: 0x00470040
SVECTOR g_470040 = { 0, 0, 0, 0 };

// GLOBAL: 0x00539c90
savedWeapon_t g_539c90[MAX_SAVED_WEAPONS];

#define SET_TRANSLATION(matrix, v) \
    ((matrix).t[0] = (v).vx, (matrix).t[1] = (v).vy, (matrix).t[2] = (v).vz)

// FUNCTION: 0x0042dcd0
void sub_42dcd0(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    s16 image;

    if (car->weapon != WEAPON_PULSE)
    {
        sub_42d000(car);
        car->unk_28c = 1;
        car->weapon = WEAPON_PULSE;
        weapon->pulse.size = 0;
        weapon->pulse.power = 100;
        weapon->pulse.delay = 30;
        weapon->pulse.unk_e = 0;
        image = g_levelData.marks->unk_4 + 20;
        weapon->pulse.sprite = sub_408630(image, &car->world, &g_470020, 20, 20, &g_470028,
                                            0, 1, 1);
        weapon->pulse.frame = 0;
        sub_4207f0(car);
        car->unk_268 = sub_41d140(0, 38, car->index, 0, 128, &car->world);
        car->unk_288 = 0x1e00;
    }
    else
    {
        weapon->pulse.power += 40;
        if (weapon->pulse.power > 180)
        {
            weapon->pulse.power = 180;
        }
        sub_420a80(car, (weapon->pulse.power - 70) / 10);
        if (weapon->pulse.delay <= 0)
        {
            weapon->pulse.delay = 5;
        }
    }
    weapon->pulse.radius = weapon->pulse.power * 2;
    weapon->pulse.isNew = 1;
}

// FUNCTION: 0x0042ddf0
void sub_42ddf0(void)
{
    s32 i;
    car_t *car;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (car->unk_150 == 0 && car->finished == 0)
        {
            sub_41d070(49, car->index, 0, 128, &car->world);
            sub_42dcd0(car);
        }
    }
}

// FUNCTION: 0x0042de60
void sub_42de60(car_t *car)
{
    car->weapon = WEAPON_NONE;
    sub_408f00(car->weaponState.pulse.sprite);
    sub_42d2c0(car);
}

// FUNCTION: 0x0042de80
void sub_42de80(car_t *car)
{
    s32 i;
    s32 dx;
    s32 dy;
    s32 distance;
    s32 force;
    s32 angle;

    for (i = 0; i < g_race.carCount; i++)
    {
        if (&g_cars[i] != car)
        {
            dx = car->world.vx - g_cars[i].world.vx;
            dy = car->world.vy - g_cars[i].world.vy;
            distance = SumOfSquares(dx, dy) / 600;
            if (distance == 0)
            {
                force = 1000;
            }
            else
            {
                force = car->weaponState.pulse.power * 100 / distance;
            }
            if (force > 1000)
            {
                force = 1000;
            }
            angle = ArcTan(dx, dy);
            g_cars[i].velocity.vx -= Cos(angle) * force * 8 / 4096;
            g_cars[i].velocity.vy -= Sin(angle) * force * 8 / 4096;
        }
    }
    car->weaponState.pulse.shade = 0;
    car->weaponState.pulse.delay = car->weaponState.pulse.power * 4 / 10;
    car->weaponState.pulse.radius = car->weaponState.pulse.power * 2;
}

// FUNCTION: 0x0042dfb0
void sub_42dfb0(car_t *car)
{
    s32 i;
    s32 id;
    s32 distance;
    s32 dx;
    s32 dy;
    s32 angle;

    id = car->index;
    for (i = 0; i < g_race.carCount; i++)
    {
        if (id != i)
        {
            distance = id > i ? g_50d0c0[i][id] : g_50d0c0[id][i];
            if (distance < 100 && car->weaponState.pulse.delay == 0)
            {
                dx = g_cars[i].world.vx - car->world.vx;
                dy = g_cars[i].world.vy - car->world.vy;
                angle = (ArcTan(dx, dy) - car->rotation.vz + 0x400) & 0xfff;
                if ((angle > 0x31c) & (angle < 0xce3))
                {
                    sub_42de80(car);
                }
            }
        }
    }
}

// FUNCTION: 0x0042e090
void sub_42e090(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    sprite_t *sprite = weapon->shield.sprite;

    sprite->position.vx = car->world.vx;
    sprite->position.vy = car->world.vy;
    sprite->position.vz = car->world.vz;
    sprite->rotation.vz = weapon->shield.timer * 100;
    if (car->unk_148 != 0)
    {
        weapon->shield.frame++;
        if (weapon->shield.frame == 16)
        {
            weapon->shield.frame = 0;
        }
    }
    sub_408cd0(sprite, g_levelData.marks->unk_4 + weapon->shield.frame / 2 + 12);
    sprite->unk_96 = car->sprite->unk_96 - 15;
}

// FUNCTION: 0x0042e130
void sub_42e130(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;

    weapon->shield.frame++;
    if (weapon->shield.frame == 16)
    {
        weapon->shield.frame = 0;
    }
    if (car->unk_d0 == 0)
    {
        sub_44c6f0(&car->world, car->sprite->unk_96, car->unk_d2, 120);
        car->unk_d2 += 700;
        car->unk_d0 = 4;
    }
    weapon->shield.timer--;
    sub_420a80(car, (s16)(weapon->shield.timer / 18));
    sub_41d250(car->unk_268, car->index, &car->world, car->unk_288);
    if (weapon->shield.timer == 0)
    {
        sub_42cf10(car);
    }
}

// FUNCTION: 0x0042e1e0
void sub_42e1e0(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    s16 image;

    sub_42d000(car);
    car->weapon = WEAPON_SHIELD;
    car->unk_28c = 1;
    image = g_levelData.marks->unk_4 + 12;
    weapon->shield.sprite = sub_408630(image, &car->world, &g_470030, 100, 100, &g_470038, 1, 0, 0);
    weapon->shield.frame = 0;
    car->unk_284 = 1;
    car->unk_9c = 0;
    weapon->shield.sprite->visible = 1;
    weapon->shield.timer = 300;
    sub_4207f0(car);
    car->unk_268 = sub_41d140(0, 32, car->index, 0, 128, &car->world);
    car->unk_288 = 0x3f80;
}

// FUNCTION: 0x0042e2a0
void sub_42e2a0(car_t *car)
{
    car->unk_284 = 0;
    car->weaponState.shield.sprite->visible = 0;
    car->weapon = WEAPON_NONE;
    sub_408f00(car->weaponState.shield.sprite);
    sub_42d2c0(car);
}

// FUNCTION: 0x0042e2d0
void sub_42e2d0(car_t *car)
{
}

// FUNCTION: 0x0042e2e0
void sub_42e2e0(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    s32 flicker;

    if (weapon->cloak.flicker != 0)
    {
        flicker = weapon->cloak.flicker--;
        car->unk_284 = 0;
        if ((flicker & 2) == 0)
        {
            car->unk_284 = 1;
        }
    }
    weapon->cloak.timer--;
    sub_420a80(car, (s16)(weapon->cloak.timer / 25));
    if (weapon->cloak.timer == 0)
    {
        sub_42cf10(car);
    }
    if (weapon->cloak.timer == 30)
    {
        weapon->cloak.flicker = 30;
    }
    sub_41d250(car->unk_268, car->index, &car->world, car->unk_288);
}

// FUNCTION: 0x0042e370
void sub_42e370(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;

    sub_42d000(car);
    car->unk_28c = 1;
    car->unk_284 = 1;
    car->weapon = WEAPON_CLOAK;
    weapon->cloak.timer = 400;
    weapon->cloak.flicker = 30;
    sub_4207f0(car);
    car->unk_268 = sub_41d140(0, 42, car->index, 0, 30, &car->world);
    car->unk_288 = 0x2300;
}

// FUNCTION: 0x0042e3e0
void sub_42e3e0(car_t *car)
{
    car->weapon = WEAPON_NONE;
    car->unk_284 = 0;
    sub_42d2c0(car);
}

// FUNCTION: 0x0042e400
void sub_42e400(car_t *car)
{
    if (car->weaponState.cloak.flicker == 0)
    {
        car->weaponState.cloak.flicker = 14;
    }
}

// FUNCTION: 0x0042e420
void sub_42e420(car_t *car)
{
    s32 model = car->weaponState.hammer.model;
    SVECTOR rotation;
    SVECTOR offset;
    SVECTOR carRotation;
    VECTOR position;
    MATRIX carMatrix;
    MATRIX hammerMatrix;

    setVector(&rotation, car->weaponState.hammer.angle, 0, 0);
    RotMatrix(&rotation, &hammerMatrix);
    copyVector(&rotation, &car->rotation);
    RotMatrix(&rotation, &carMatrix);
    MulMatrix(&carMatrix, &car->matrix);
    MulMatrix(&carMatrix, &hammerMatrix);
    setVector(&offset, 0, -80, 0);
    SET_TRANSLATION(carMatrix, car->world);
    SetTransMatrix(&carMatrix);
    SetRotMatrix(&carMatrix);
    sub_4491c0(&offset, &g_5445a0, &position);
    copyVector(&offset, &position);
    copyVector(&carRotation, &car->rotation);
    sub_41c850(model, &offset, &carRotation);
    sub_41c8f0(model, &car->matrix);
    sub_41c8f0(model, &hammerMatrix);
    g_4cdcb0[model].unk_54 = car->sprite->unk_96;
    sub_41c910(model, car->sheet);
}

// FUNCTION: 0x0042e590
void sub_42e590(car_t *car)
{
    car->weapon = WEAPON_NONE;
    sub_41b800(car->weaponState.hammer.model);
}

// FUNCTION: 0x0042e5b0
void sub_42e5b0(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    SVECTOR position;

    sub_42d000(car);
    car->unk_28c = 1;
    car->weapon = WEAPON_HAMMER;
    weapon->hammer.angle = 600;
    weapon->hammer.speed = 0;
    weapon->hammer.ammo = 5;
    copyVector(&position, &car->world);
    weapon->hammer.model = sub_41c380(0, &position, &g_470040, 0, 0, 1);
    sub_4207f0(car);
}

// FUNCTION: 0x0042e630
void sub_42e630(void)
{
    s32 i;
    car_t *car;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (car->unk_150 == 0 && car->finished == 0)
        {
            sub_41d070(49, car->index, 0, 128, &car->world);
            sub_42e5b0(car);
        }
    }
}

// FUNCTION: 0x0042e6a0
void sub_42e6a0(car_t *car)
{
    car->weaponState.hammer.angle -= car->weaponState.hammer.speed;
    if (car->weaponState.hammer.angle < 40)
    {
        if (g_game->mode == MODE_NETWORK && g_netActive != 0)
        {
            g_58fcd4->car = car->index;
            sub_43a3f0(8);
        }
        sub_41d070(35, car->index, 0, 128, &car->world);
        car->weaponState.hammer.speed = -car->weaponState.hammer.speed;
        sub_41cdc0(1800);
        sub_42e860(car);
    }
    if (car->weaponState.hammer.angle > 600)
    {
        car->weaponState.hammer.angle = 600;
        car->weaponState.hammer.speed = 0;
        if (car->weaponState.hammer.ammo == 0)
        {
            sub_42cf10(car);
        }
    }
}

// FUNCTION: 0x0042e760
void sub_42e760(car_t *car)
{
    SVECTOR rotation;
    SVECTOR offset;
    VECTOR position;
    MATRIX matrix;

    copyVector(&rotation, &car->rotation);
    RotMatrix(&rotation, &matrix);
    SET_TRANSLATION(matrix, car->world);
    SetTransMatrix(&matrix);
    SetRotMatrix(&matrix);
    setVector(&offset, 0, -210, 0);
    sub_4491c0(&offset, &g_5445a0, &position);
    copyVector(&car->weaponState.hammer.head, &position);
}

// FUNCTION: 0x0042e820
void sub_42e820(car_t *car)
{
    if (car->weaponState.hammer.angle > 40 && car->weaponState.hammer.ammo > 0)
    {
        car->weaponState.hammer.speed = 120;
        car->weaponState.hammer.ammo--;
        sub_420a80(car, car->weaponState.hammer.ammo);
    }
}

// FUNCTION: 0x0042e860
void sub_42e860(car_t *car)
{
    weaponState_t *weapon;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 i;

    sub_42e760(car);
    weapon = &car->weaponState;
    x = weapon->hammer.head.vx;
    y = weapon->hammer.head.vy;
    z = weapon->hammer.head.vz;
    for (i = 0; i < g_race.carCount; i++)
    {
        if (&g_cars[i] != car && abs(z - g_cars[i].world.vz) < 30)
        {
            dx = x - g_cars[i].world.vx;
            dy = y - g_cars[i].world.vy;
            if (SumOfSquares(dx, dy) < 6000 && g_cars[i].state == 0)
            {
                sub_43d250(&g_cars[i], 2, 19);
            }
        }
    }
}

// FUNCTION: 0x0042e920
void sub_42e920(car_t *car)
{
    s32 i;
    s32 id;
    s32 distance;
    s32 dx;
    s32 dy;
    s32 angle;

    id = car->index;
    for (i = 0; i < g_race.carCount; i++)
    {
        if (id != i)
        {
            distance = id > i ? g_50d0c0[i][id] : g_50d0c0[id][i];
            if (distance < 200 && car->weaponState.hammer.speed == 0)
            {
                dx = g_cars[i].world.vx - car->world.vx;
                dy = g_cars[i].world.vy - car->world.vy;
                angle = (ArcTan(dx, dy) - car->rotation.vz + 0x400) & 0xfff;
                if (angle < 0xe3 || angle > 0xf1d)
                {
                    sub_42e820(car);
                }
            }
        }
    }
}

/* The original's frames show that the weapons that shoot or leave a trail each set up four bytes they
   never use. A colour is a guess: the hammer's rotation at 0x00470040 is followed by an unused one,
   100, 100, 100, like the colours that the weapons with a sprite do use. */

// FUNCTION: 0x0042ea00
void sub_42ea00(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    color_t color = { 100, 100, 100 };  /* never used */

    sub_42d000(car);
    car->unk_28c = 1;
    car->weapon = WEAPON_8;
    weapon->gun.ammo = 10;
    sub_4207f0(car);
}

// FUNCTION: 0x0042ea40
void sub_42ea40(car_t *car)
{
    car->weapon = WEAPON_NONE;
}

// FUNCTION: 0x0042ea50
void sub_42ea50(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;

    if (weapon->gun.reload != 0)
    {
        weapon->gun.reload--;
    }
}

// FUNCTION: 0x0042ea70
void sub_42ea70(car_t *car)
{
    weaponState_t *weapon;
    shotEvent_t *message;
    SVECTOR rotation;
    SVECTOR offset;
    SVECTOR velocity;
    VECTOR position;
    VECTOR out;
    MATRIX matrix;

    copyVector(&rotation, &car->rotation);
    RotMatrix(&rotation, &matrix);
    SET_TRANSLATION(matrix, car->velocity);
    SetTransMatrix(&matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    if (car->isComputer == 0 && (car->buttons & 8))
    {
        offset.vy = 1750;
    }
    else
    {
        offset.vy = -1750;
    }
    offset.vz = -4375;
    sub_4491c0(&offset, &g_5445a0, &out);
    copyVector(&velocity, &out);
    copyVector(&position, &car->world);
    weapon = &car->weaponState;
    if (weapon->gun.ammo > 0)
    {
        if (g_game->mode == MODE_NETWORK && g_netActive != 0)
        {
            message = (shotEvent_t *)g_58fcd4;
            message->position = position;
            memcpy(&message->velocity, &velocity, sizeof(message->velocity));
            message->car = car->index;
            sub_43a3f0(5);
        }
        sub_44bf90(&position, &velocity);
        weapon->gun.ammo--;
        sub_420a80(car, weapon->gun.ammo);
        weapon->gun.aiDelay = 60;
        sub_41d070(44, car->index, 0, 128, &car->world);
    }
    if (weapon->gun.ammo == 0)
    {
        sub_42cf10(car);
    }
}

// FUNCTION: 0x0042ec20
void sub_42ec20(car_t *car)
{
    weaponState_t *weapon;
    shotEvent_t *message;
    SVECTOR rotation;
    SVECTOR offset;
    SVECTOR velocity;
    VECTOR position;
    VECTOR out;
    MATRIX matrix;
    effect_t *effect;

    copyVector(&rotation, &car->rotation);
    RotMatrix(&rotation, &matrix);
    SET_TRANSLATION(matrix, car->velocity);
    SetTransMatrix(&matrix);
    SetRotMatrix(&matrix);
    setVector(&offset, 0, -2666, -3200);
    sub_4491c0(&offset, &g_5445a0, &out);
    copyVector(&velocity, &out);
    copyVector(&position, &car->world);
    weapon = &car->weaponState;
    if (weapon->gun.reload == 0)
    {
        if (g_game->mode == MODE_NETWORK && g_netActive != 0)
        {
            message = (shotEvent_t *)g_58fcd4;
            message->position = position;
            memcpy(&message->velocity, &velocity, sizeof(message->velocity));
            message->car = car->index;
            sub_43a3f0(6);
        }
        effect = sub_44c090(&position, &velocity);
        if (effect->u.s.sprite != NULL)
        {
            effect->u.s.sprite->unk_96 = car->sprite->unk_96;
        }
        effect->shadow->unk_96 = car->sprite->unk_96;
        weapon->gun.aiDelay = 60;
        weapon->gun.reload = 60;
        sub_41d070(44, car->index, 0, 128, &car->world);
    }
}

// FUNCTION: 0x0042edd0
void sub_42edd0(car_t *car, s32 range)
{
    s32 i;
    s32 id;
    s32 distance;
    s32 dx;
    s32 dy;
    s32 angle;

    id = car->index;
    if (car->weaponState.gun.aiDelay != 0)
    {
        car->weaponState.gun.aiDelay--;
    }
    for (i = 0; i < g_race.carCount; i++)
    {
        if (id != i)
        {
            distance = id > i ? g_50d0c0[i][id] : g_50d0c0[id][i];
            if (range - 100 < distance && range + 100 > distance
                && car->weaponState.gun.aiDelay == 0)
            {
                dx = g_cars[i].world.vx - car->world.vx;
                dy = g_cars[i].world.vy - car->world.vy;
                angle = (ArcTan(dx, dy) - car->rotation.vz + 0x400) & 0xfff;
                if (angle < 0xe3 || angle > 0xf1d)
                {
                    if (car->weapon == WEAPON_8)
                    {
                        sub_42ea70(car);
                        car->weaponState.gun.aiDelay = 10;
                    }
                    else
                    {
                        sub_42ec20(car);
                        car->weaponState.gun.aiDelay = 30;
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0042ef00
void sub_42ef00(car_t *car)
{
    weaponState_t *weapon;
    color_t color = { 100, 100, 100 };  /* never used */

    sub_42d000(car);
    car->unk_28c = 1;
    car->weapon = WEAPON_TRAIL;
    weapon = &car->weaponState;
    weapon->trail.timer = 180;
    weapon->trail.distance = 0;
    sub_4207f0(car);
    car->unk_268 = sub_41d140(0, 33, car->index, 0, 128, &car->world);
    car->unk_288 = 0x3f80;
}

// FUNCTION: 0x0042ef70
void sub_42ef70(car_t *car)
{
    car->weapon = WEAPON_NONE;
    sub_42d2c0(car);
}

// FUNCTION: 0x0042ef80
void sub_42ef80(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    VECTOR position;

    if (--weapon->trail.timer == 0)
    {
        sub_42cf10(car);
    }
    else
    {
        sub_420a80(car, (s16)(weapon->trail.timer / 11));
        if (weapon->trail.timer > 30)
        {
            weapon->trail.distance += car->groundSpeed;
            if (weapon->trail.distance > 8000)
            {
                weapon->trail.distance = 0;
                copyVector(&position, &car->world);
                sub_44dee0(&position, car->index, car->sprite->unk_96, car->velocityAngle,
                            weapon->trail.timer > 100 ? 20 : weapon->trail.timer / 5);
            }
        }
    }
    sub_41d250(car->unk_268, car->index, &car->world, car->unk_288);
}

// FUNCTION: 0x0042f060
void sub_42f060(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    color_t color = { 100, 100, 100 };  /* never used */

    sub_42d000(car);
    car->unk_28c = 1;
    car->weapon = WEAPON_10;
    weapon->gun.ammo = 3;
    sub_4207f0(car);
}

// FUNCTION: 0x0042f0a0
void sub_42f0a0(car_t *car)
{
    car->weapon = WEAPON_NONE;
}

// FUNCTION: 0x0042f0b0
void sub_42f0b0(car_t *car)
{
    weaponState_t *weapon;
    shotEvent_t *message;
    SVECTOR rotation;
    SVECTOR offset;
    SVECTOR velocity;
    VECTOR position;
    VECTOR out;
    MATRIX matrix;

    copyVector(&rotation, &car->rotation);
    RotMatrix(&rotation, &matrix);
    SET_TRANSLATION(matrix, car->velocity);
    SetTransMatrix(&matrix);
    SetRotMatrix(&matrix);
    setVector(&offset, 0, -3600, 0);
    sub_4491c0(&offset, &g_5445a0, &out);
    copyVector(&velocity, &out);
    copyVector(&position, &car->world);
    weapon = &car->weaponState;
    if (weapon->gun.ammo > 0)
    {
        sub_44b9e0(&position, &velocity, car->index, car->sprite->unk_96);
        if (g_game->mode == MODE_NETWORK && g_netActive != 0)
        {
            message = (shotEvent_t *)g_58fcd4;
            message->position = position;
            memcpy(&message->velocity, &velocity, sizeof(message->velocity));
            message->car = car->index;
            sub_43a3f0(1);
        }
        sub_44c870(&position, 0, 0, 120);
        weapon->gun.ammo--;
        sub_420a80(car, weapon->gun.ammo);
        sub_41d070(44, car->index, 0, 128, &car->world);
    }
    if (weapon->gun.ammo == 0)
    {
        sub_42cf10(car);
    }
}

// FUNCTION: 0x0042f260
void sub_42f260(car_t *car)
{
    s32 i;
    s32 id;
    s32 distance;
    s32 dx;
    s32 dy;
    s32 angle;

    id = car->index;
    if (car->weaponState.gun.reload != 0)
    {
        car->weaponState.gun.reload--;
    }
    for (i = 0; i < g_race.carCount; i++)
    {
        if (i != id)
        {
            distance = id > i ? g_50d0c0[i][id] : g_50d0c0[id][i];
            if (distance < 700 && car->weaponState.gun.reload == 0)
            {
                dx = g_cars[i].world.vx - car->world.vx;
                dy = g_cars[i].world.vy - car->world.vy;
                angle = (ArcTan(dx, dy) - car->rotation.vz + 0x400) & 0xfff;
                if (angle < 0xe3 || angle > 0xf1d)
                {
                    car->weaponState.gun.reload = 30;
                    sub_42f0b0(car);
                }
            }
        }
    }
}

// FUNCTION: 0x0042f360
void sub_42f360(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;

    if (weapon->gun.ammo == 0)
    {
        weapon->gun.reload--;
        if (weapon->gun.reload == 0)
        {
            sub_42cf10(car);
        }
    }
}

// FUNCTION: 0x0042f380
void sub_42f380(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;
    color_t color = { 100, 100, 100 };  /* never used */

    sub_42d000(car);
    car->unk_28c = 1;
    car->weapon = WEAPON_11;
    weapon->gun.ammo = 3;
    sub_4207f0(car);
}

// FUNCTION: 0x0042f3c0
void sub_42f3c0(car_t *car)
{
    car->weapon = WEAPON_NONE;
}

// FUNCTION: 0x0042f3d0
void sub_42f3d0(car_t *car)
{
    weaponState_t *weapon;
    dropEvent_t *message;
    VECTOR position;

    copyVector(&position, &car->world);
    weapon = &car->weaponState;
    if (weapon->gun.ammo > 0 && g_race.unk_980 < 50)
    {
        sub_44bce0(&position, car->index, car->sprite->unk_96 - 16);
        if (g_game->mode == MODE_NETWORK && g_netActive != 0)
        {
            message = (dropEvent_t *)g_58fcd4;
            message->position = position;
            message->car = car->index;
            sub_43a3f0(3);
        }
        weapon->gun.ammo--;
        g_race.unk_980++;
        sub_420a80(car, weapon->gun.ammo);
        sub_41d070(43, car->index, 0, 128, &car->world);
        weapon->gun.reload = 30;
    }
}

// FUNCTION: 0x0042f4c0
void sub_42f4c0(car_t *car)
{
    s32 i;
    s32 id;
    s32 distance;
    s32 dx;
    s32 dy;
    s32 angle;

    id = car->index;
    if (car->weaponState.gun.aiDelay != 0)
    {
        car->weaponState.gun.aiDelay--;
    }
    for (i = 0; i < g_race.carCount; i++)
    {
        if (id != i)
        {
            distance = id > i ? g_50d0c0[i][id] : g_50d0c0[id][i];
            if (distance < 700 && car->weaponState.gun.aiDelay == 0)
            {
                dx = car->world.vx - g_cars[i].world.vx;
                dy = car->world.vy - g_cars[i].world.vy;
                angle = (g_cars[i].rotation.vz - ArcTan(dx, dy) - 0x400) & 0xfff;
                if (angle < 0xe3 || angle > 0xf1d)
                {
                    car->weaponState.gun.aiDelay = 30;
                    sub_42f3d0(car);
                }
            }
        }
    }
}

// FUNCTION: 0x0042f5d0
void sub_42f5d0(car_t *car)
{
    weaponState_t *weapon = &car->weaponState;

    weapon->trail.timer--;
    if (weapon->trail.timer == 0)
    {
        sub_42cf10(car);
    }
    else
    {
        sub_420a80(car, (s16)(weapon->trail.timer / 5));
    }
}

// FUNCTION: 0x0042f600
void sub_42f600(car_t *car)
{
    sub_42d000(car);
    car->unk_28c = 1;
    car->weapon = WEAPON_12;
    car->weaponState.trail.timer = 90;
    if (g_race.track == 3)
    {
        car->model = 37;
    }
    else
    {
        car->model = 36;
    }
    sub_40e470(car);
    g_race.unk_1b4 = 1;
    sub_4207f0(car);
}

// FUNCTION: 0x0042f660
void sub_42f660(car_t *car)
{
    car->speed = car->topSpeed;
    car->weapon = WEAPON_NONE;
    car->model = g_539d80[car->team];
    sub_40e0d0(car);
    sub_4456c0(car, &car->velocity, car->topSpeed, 15000);
}

// FUNCTION: 0x0042f6b0
void sub_42f6b0(void)
{
    s32 i;
    car_t *car;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (car->unk_150 == 0 && car->finished == 0)
        {
            sub_41d070(49, car->index, 0, 128, &car->world);
            sub_42f600(car);
        }
    }
}

// FUNCTION: 0x0042f720
void sub_42f720(car_t *car)
{
    if (car->unk_262 != -1)
    {
        sub_41d350(car->unk_262, car->index);
        car->unk_262 = -1;
    }
}

// FUNCTION: 0x0042f750
void sub_42f750(car_t *car)
{
    s32 pitch;

    if (car->unk_262 != -1)
    {
        pitch = ((car->index & 4) + 216) * 32 - (car->velocity.vz >> 7);
        sub_41d230(car->unk_262, 0, pitch);
        car->unk_264 = pitch;
    }
}

// FUNCTION: 0x0042f7a0
void sub_42f7a0(void)
{
    s32 i;

    for (i = 0; i < MAX_SAVED_WEAPONS - 1; i++)
    {
        g_539c90[i].next = &g_539c90[i + 1];
    }
    g_race.freeSavedWeapons = g_539c90;
    g_539c90[MAX_SAVED_WEAPONS - 1].next = NULL;
    g_race.savedWeapons = NULL;
}

// FUNCTION: 0x0042f7d0
void sub_42f7d0(car_t *car)
{
    savedWeapon_t *saved;

    saved = g_race.freeSavedWeapons;
    if (saved != NULL)
    {
        g_race.freeSavedWeapons = saved->next;
        saved->type = car->weapon;
        saved->ammo = car->weaponState.ammo;
        saved->car = car->index;
        saved->next = g_race.savedWeapons;
        g_race.savedWeapons = saved;
        sub_40d5b0(car);
    }
}

// FUNCTION: 0x0042f820
void sub_42f820(car_t *car)
{
    savedWeapon_t *saved;
    savedWeapon_t *prev;

    for (saved = g_race.savedWeapons; saved != NULL; saved = saved->next)
    {
        if (saved->car == car->index)
        {
            switch (saved->type)
            {
            case WEAPON_1:
                sub_42d4e0(car);
                break;
            case WEAPON_PULSE:
                sub_42dcd0(car);
                break;
            case WEAPON_SHIELD:
                sub_42e1e0(car);
                break;
            case WEAPON_CLOAK:
                sub_42e370(car);
                break;
            case WEAPON_HAMMER:
                sub_42e5b0(car);
                break;
            case WEAPON_8:
                sub_42ea00(car);
                break;
            case WEAPON_TRAIL:
                sub_42ef00(car);
                break;
            case WEAPON_10:
                sub_42f060(car);
                break;
            case WEAPON_11:
                sub_42f380(car);
                break;
            }
            car->weaponState.ammo = saved->ammo;
            sub_42d1a0(car);
            if (g_race.savedWeapons == saved)
            {
                g_race.savedWeapons = saved->next;
            }
            else
            {
                for (prev = g_race.savedWeapons; prev->next != saved; prev = prev->next)
                {
                }
                prev->next = saved->next;
            }
            saved->next = g_race.freeSavedWeapons;
            g_race.freeSavedWeapons = saved;
            sub_40d5e0(car);
            return;
        }
    }
}

// FUNCTION: 0x0042f940
void sub_42f940(void)
{
    s8 i;
    s8 j;

    for (i = 0; i < g_game->unk_9c; i++)
    {
        g_game->characters[i].unk_36c = 0;
        for (j = 0; j < CAR_COUNT; j++)
        {
            if (g_game->characters[i].carStats[j].unk_1 != 0)
            {
                g_game->characters[i].unk_36c++;
            }
        }
    }
}

/* shot.c -- effects in use, and the shots fired by weapons */

#include <stdlib.h>

#include "shot.h"
#include "car.h"
#include "carctrl.h"
#include "carfx.h"
#include "carphys.h"
#include "effect.h"
#include "game.h"
#include "gamemath.h"
#include "geometry.h"
#include "ground.h"
#include "loader.h"
#include "option.h"
#include "race.h"
#include "sheet.h"
#include "sndevent.h"
#include "sound.h"
#include "trackobj.h"

// GLOBAL: 0x004720a8
SVECTOR g_4720a8 = { 0, 0, 0, 0 };
// GLOBAL: 0x004720b0
color_t g_4720b0 = { 100, 100, 100, 0 };
// GLOBAL: 0x004720b4
color_t g_4720b4 = { 1, 1, 1, 0 };
// GLOBAL: 0x004720b8
SVECTOR g_4720b8 = { 0, 0, 0, 0 };
// GLOBAL: 0x004720c0
color_t g_4720c0 = { 100, 100, 100, 0 };
// GLOBAL: 0x004720c8
SVECTOR g_4720c8 = { 0, 0, 0, 0 };
// GLOBAL: 0x004720d0
color_t g_4720d0 = { 100, 100, 100, 0 };
// GLOBAL: 0x004720d4
color_t g_4720d4 = { 1, 1, 1, 0 };

// GLOBAL: 0x00515c60
effect_t *g_515c60;
// GLOBAL: 0x00515c64
effect_t *g_515c64;

// GLOBAL: 0x0050db78
effect_t g_50db78[MAX_EFFECTS];

// FUNCTION: 0x0044b060
void sub_44b060(void)
{
    effect_t *shot;

    for (shot = g_515c64; shot; shot = shot->next)
        sub_44b080(shot);
}

// FUNCTION: 0x0044b080
void sub_44b080(effect_t *shot)
{
    SVECTOR pos;

    switch (shot->type)
    {
    case 1:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 2:
    case 4:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 3:
        sub_408ca0(shot->u.three.sprite, &shot->world);
        break;
    case 6:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 8:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 9:
        pos.vx = shot->world.vx;
        pos.vy = shot->world.vy;
        pos.vz = (shot->u.pickup.unk_64 >> 8) + shot->world.vz;
        sub_41cc40(shot->u.pickup.shadow, &pos, &shot->u.pickup.rotation);
        break;
    case 10:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 13:
        pos.vx = shot->world.vx;
        pos.vy = shot->world.vy;
        pos.vz = shot->world.vz;
        sub_41c850(shot->u.prop.model->unk_14, &pos, &shot->u.prop.model->rotation);
        break;
    case 14:
        sub_429b10(shot);
        break;
    case 15:
        sub_429a90(shot);
        break;
    case 16:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 17:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 18:
        sub_429b90(shot);
        break;
    case 19:
        sub_429b90(shot);
        break;
    case 20:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 21:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 22:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 24:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 26:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 27:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    case 28:
        sub_408ca0(shot->u.s.sprite, &shot->world);
        break;
    }
}

// FUNCTION: 0x0044b290
void sub_44b290(void)
{
    s32 i;
    effect_t *effects = g_50db78;

    for (i = 0; i < MAX_EFFECTS - 1; i++)
        effects[i].next = &effects[i + 1];
    effects[MAX_EFFECTS - 1].next = 0;
    g_515c60 = effects;
    g_515c64 = 0;
}

// FUNCTION: 0x0044b2d0
effect_t *sub_44b2d0(s16 id)
{
    effect_t *shot;

    for (shot = g_515c64; shot; shot = shot->next)
    {
        if (shot->unk_42 == id)
            return shot;
    }
    return 0;
}

// FUNCTION: 0x0044b2f0
void sub_44b2f0(void)
{
    effect_t *shot;
    effect_t *next;

    for (shot = g_515c64; shot; shot = next)
    {
        next = shot->next;
        switch (shot->type)
        {
        case 1:
            sub_44bb10(shot);
            break;
        case 2:
        case 3:
            sub_44c190(shot);
            break;
        case 4:
            sub_44c3a0(shot);
            break;
        case 5:
            if (!shot->u.s.unk_50)
                sub_44c950(shot);
            else
                sub_44c7f0(shot);
            break;
        case 6:
            sub_44cde0(shot);
            break;
        case 7:
            sub_44d770(shot);
            break;
        case 8:
            sub_44d9c0(shot);
            break;
        case 9:
            sub_44dbc0(shot);
            break;
        case 10:
            sub_44de50(shot);
            break;
        case 11:
            sub_44cab0(shot);
            break;
        case 12:
            sub_44dfd0(shot);
            break;
        case 14:
            sub_44edd0(shot);
            break;
        case 15:
            sub_44ea00(shot);
            break;
        case 16:
            sub_44e220(shot);
            break;
        case 17:
            sub_44c6a0(shot);
            break;
        case 18:
            sub_44f0a0(shot);
            break;
        case 19:
            sub_44f280(shot);
            break;
        case 20:
            sub_44e630(shot);
            break;
        case 21:
            sub_44fa30(shot);
            break;
        case 22:
            sub_44bdc0(shot);
            break;
        case 24:
            sub_44e7c0(shot);
            break;
        case 25:
            sub_44f790(shot);
            break;
        case 26:
            sub_44d580(shot);
            break;
        case 27:
            sub_44d110(shot);
            break;
        case 28:
            sub_44e460(shot);
            break;
        }
    }
}

// FUNCTION: 0x0044b470
s32 sub_44b470(effect_t *shot, groundHit_t *ground, s32 bounce, s32 stop)
{
    SVECTOR normal;
    s32 height;
    s32 z;
    s32 hit = 0;

    if (!shot->unk_38)
        return 0;
    if (shot->bounces == 1)
        setVector(&shot->last, shot->x, shot->y, shot->z);
    if (bounce && (shot->velocity.vx || shot->velocity.vy))
    {
        sub_401730(shot);
    }
    else
    {
        shot->x += shot->velocity.vx;
        shot->y += shot->velocity.vy;
    }
    shot->world.vx = shot->x >> 8;
    shot->world.vy = shot->y >> 8;
    if (shot->bounces == 1)
        sub_44b5a0(shot);
    height = sub_4118e0(&shot->world, ground) << 8;
    if (!ground->sheet)
        return 0;
    shot->sheet = ground->sheet;
    z = shot->z + shot->velocity.vz;
    if (height < z)
    {
        shot->z = height;
        hit = sub_40ee30(&shot->velocity, &normal, &shot->unk_30, ground, &shot->world);
        if (!hit)
        {
            if (stop)
                shot->unk_38 = 0;
            if (!shot->velocity.vx && !shot->velocity.vy)
                shot->unk_38 = 0;
        }
    }
    else
    {
        shot->z = z;
        shot->unk_30 = 0;
        shot->velocity.vz += 0xdc;
    }
    shot->world.vz = shot->z >> 8;
    return hit;
}

// FUNCTION: 0x0044b5a0
void sub_44b5a0(effect_t *shot)
{
    groundHit_t ground;

    sub_4118e0(&shot->world, &ground);
    if (ground.surface == 1)
        sub_44b5d0(shot, &ground);
}

// FUNCTION: 0x0044b5d0
void sub_44b5d0(effect_t *shot, groundHit_t *ground)
{
    s32 hitX;
    s32 hitY;
    s16 angle = (ground->sheet->rotation.vz + 0x200) & 0xc00;

    if (!ground->sheet)
    {
        hitY = 1;
        hitX = 1;
    }
    else
    {
        if (shot->velocity.vx > 0)
            hitX = sub_44b700(ground, Cos(angle + 0x800) >> 12, -Sin(angle) >> 12);
        else
            hitX = sub_44b700(ground, Cos(angle) >> 12, Sin(angle) >> 12);
        if (shot->velocity.vy > 0)
            hitY = sub_44b700(ground, Sin(angle) >> 12, Cos(angle + 0x800) >> 12);
        else
            hitY = sub_44b700(ground, -Sin(angle) >> 12, Cos(angle) >> 12);
    }
    if (hitX && !hitY)
    {
        shot->velocity.vy = -shot->velocity.vy;
        shot->y = shot->last.vy;
    }
    else if (hitY && !hitX)
    {
        shot->velocity.vx = -shot->velocity.vx;
        shot->x = shot->last.vx;
    }
    else
    {
        shot->velocity.vx = -shot->velocity.vx;
        shot->velocity.vy = -shot->velocity.vy;
        shot->x = shot->last.vx;
        shot->y = shot->last.vy;
    }
    shot->z = shot->last.vz;
    shot->world.vx = shot->x >> 8;
    shot->world.vy = shot->y >> 8;
}

// FUNCTION: 0x0044b700
s32 sub_44b700(groundHit_t *ground, s32 across, s32 down)
{
    sheet_t     *sheet = ground->sheet;
    s32          x, y, column, row;
    s32          surfaceMap;
    s16          surface;

    column = ground->x / sheet->tileWidth;
    row = ground->y / sheet->tileHeight;
    surfaceMap = ground->road->surfaceMap;
    x = ground->tileX * 8 / sheet->tileWidth + across;
    if (x < 0)
    {
        if (column == 0)
        {
            return 0;
        }
        column--;
        surfaceMap = sheet->road[column * sheet->rows + row].surfaceMap;
        x = 7;
    }
    else if (x >= 8)
    {
        if (sheet->columns - column == 1)
        {
            return 0;
        }
        column++;
        surfaceMap = sheet->road[column * sheet->rows + row].surfaceMap;
        x = 0;
    }
    y = ground->tileY * 8 / sheet->tileHeight + down;
    if (y < 0)
    {
        if (row == 0)
        {
            return 0;
        }
        row--;
        surfaceMap = sheet->road[column * sheet->rows + row].surfaceMap;
        y = 7;
    }
    else if (y >= 8)
    {
        if (sheet->rows - row == 1)
        {
            return 0;
        }
        row++;
        surfaceMap = sheet->road[column * sheet->rows + row].surfaceMap;
        y = 0;
    }
    surface = g_surfaceMaps[surfaceMap][x][y];
    if (surface == 1 || surface == 32)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0044b880
effect_t *sub_44b880(void)
{
    effect_t *shot;

    for (shot = g_515c60; shot; shot = shot->next)
        ;
    shot = g_515c60;
    if (shot)
    {
        g_515c60 = shot->next;
        shot->next = g_515c64;
        g_515c64 = shot;
        shot->type = 0;
        shot->bounces = 0;
        shot->unk_42 = 0;
    }
    return shot;
}

// FUNCTION: 0x0044b8d0
void sub_44b8d0(effect_t *shot)
{
    effect_t *prev;

    if (!shot)
        return;
    switch (shot->type)
    {
    case 1:
        sub_408f00(shot->u.s.sprite);
        sub_408f00(shot->shadow);
        break;
    case 2:
        sub_408f00(shot->u.s.sprite);
        sub_408f00(shot->shadow);
        break;
    case 3:
        sub_408f00(shot->u.three.sprite);
        break;
    case 4:
        sub_408f00(shot->u.s.sprite);
        break;
    case 5:
        sub_408f00(shot->u.s.sprite);
        break;
    case 6:
        sub_408f00(shot->u.s.sprite);
        break;
    case 7:
        sub_408f00(shot->u.s.sprite);
        break;
    case 8:
        sub_408f00(shot->u.s.sprite);
        sub_408f00(shot->shadow);
        break;
    case 10:
        sub_408f00(shot->u.s.sprite);
        break;
    case 11:
        sub_408f00(shot->u.s.sprite);
        break;
    case 12:
        sub_408f00(shot->u.s.sprite);
        break;
    case 16:
        sub_408f00(shot->u.s.sprite);
        break;
    case 17:
        sub_408f00(shot->u.s.sprite);
        break;
    case 20:
        sub_408f00(shot->u.s.sprite);
        break;
    case 22:
        sub_408f00(shot->u.s.sprite);
        break;
    case 24:
        sub_408f00(shot->u.s.sprite);
        break;
    case 25:
        sub_408f00(shot->u.s.sprite);
        break;
    case 26:
        sub_408f00(shot->u.s.sprite);
        break;
    case 27:
        sub_408f00(shot->u.s.sprite);
        break;
    case 28:
        sub_408f00(shot->u.s.sprite);
        break;
    }
    prev = g_515c64;
    if (shot == prev)
    {
        g_515c64 = prev->next;
    }
    else
    {
        for (; prev->next != shot && prev; prev = prev->next)
            ;
        if (prev)
            prev->next = shot->next;
    }
    shot->next = g_515c60;
    g_515c60 = shot;
}

// FUNCTION: 0x0044b9e0
effect_t *sub_44b9e0(VECTOR *pos, SVECTOR *vel, s32 owner, s32 unk_96)
{
    effect_t *shot;
    s16 id;

    if (g_race.freeSpriteCount > 0)
    {
        shot = sub_44b880();
        if (shot)
        {
            shot->unk_42 = g_58f8c2;
            g_4720a8.vz = ArcTan(vel->vx, vel->vy) + 0x400;
            id = g_levelData.marks->unk_3c + 3;
            shot->u.shot.sprite = sub_408630(id, pos, &g_4720a8, 75, 75, &g_4720b0, 0, 1, 0);
            if (shot->u.shot.sprite)
                shot->u.shot.sprite->unk_96 = unk_96;
            shot->x = pos->vx << 8;
            shot->y = pos->vy << 8;
            shot->z = pos->vz << 8;
            shot->world.vz = shot->z >> 8;
            shot->world.vy = shot->y >> 8;
            shot->world.vx = shot->x >> 8;
            shot->velocity.vx = vel->vx;
            shot->velocity.vy = vel->vy;
            shot->velocity.vz = vel->vz;
            shot->unk_30 = 0;
            shot->bounces = 1;
            id = g_levelData.marks->unk_4;
            shot->shadow = sub_408630(id, pos, &g_4720a8, 20, 20, &g_4720b4, 0, 0, 1);
            shot->u.shot.life = 100;
            shot->unk_38 = 1;
            shot->u.shot.isArmed = 0;
            shot->u.shot.owner = owner;
            shot->type = 1;
            return shot;
        }
    }
    return 0;
}

// FUNCTION: 0x0044bb10
void sub_44bb10(effect_t *shot)
{
    groundHit_t ground;
    s16 id;
    s32 victim;
    s32 i;
    s32 hit;

    sub_44b470(shot, &ground, 1, 0);
    shot->u.shot.sprite->rotation.vz = ArcTan(shot->velocity.vx, shot->velocity.vy) + 0x400;
    sub_44fc10(shot, &ground);
    shot->u.shot.life--;
    id = g_levelData.marks->unk_3c + ((shot->u.shot.life & 2) >> 1) + 3;
    sub_408cd0(shot->u.shot.sprite, id);
    if (g_game->mode != 4 || g_netActive)
    {
        hit = 0;
        for (i = 0; i < g_race.carCount; i++)
        {
            car_t *car = &g_cars[i];

            if (hit)
                break;
            if (!car->unk_150 && !car->unk_154)
            {
                hit = 0;
                if (abs(car->x - shot->x) < 0x3200 && abs(car->y - shot->y) < 0x3200 &&
                    abs(car->z - shot->z) < 0x1400)
                {
                    hit = 1;
                    victim = i;
                }
                if (shot->u.shot.owner == i)
                {
                    if (!hit)
                        shot->u.shot.isArmed = 1;
                    else if (!shot->u.shot.isArmed)
                        hit = 0;
                }
            }
        }
        if (hit)
        {
            sub_44c250(&shot->world);
            if (!g_cars[victim].unk_d8)
                g_cars[victim].spinVoice = sub_41d140(0, 0x2e, victim, 0, 0x7f, &shot->world);
            g_cars[victim].unk_d8 = 0x40;
            if (g_game->mode == 4 && g_netActive)
            {
                g_58fcd4->car = shot->unk_42;
                sub_43a3f0(2);
            }
            sub_44b8d0(shot);
            return;
        }
    }
    if (--shot->u.shot.life == 0)
    {
        sub_44c250(&shot->world);
        sub_44b8d0(shot);
    }
}

// FUNCTION: 0x0044bce0
effect_t *sub_44bce0(VECTOR *pos, s32 owner, s32 unk_96)
{
    effect_t *shot;
    s16 id;

    if (g_race.freeSpriteCount > 0)
    {
        shot = sub_44b880();
        if (shot)
        {
            shot->unk_42 = g_58f8c2;
            id = g_levelData.marks->unk_3c;
            shot->u.mine.sprite = sub_408630(id, pos, &g_4720b8, 50, 50, &g_4720c0, 0, 1, 0);
            if (shot->u.mine.sprite)
                shot->u.mine.sprite->unk_96 = unk_96;
            shot->x = pos->vx << 8;
            shot->y = pos->vy << 8;
            shot->z = pos->vz << 8;
            shot->world.vx = shot->x >> 8;
            shot->world.vy = shot->y >> 8;
            shot->world.vz = shot->z >> 8;
            shot->velocity.vx = 0;
            shot->velocity.vy = 0;
            shot->velocity.vz = 0;
            shot->unk_30 = 0;
            shot->u.mine.isArmed = 0;
            shot->u.mine.owner = owner;
            shot->u.mine.frame = 0;
            shot->unk_38 = 1;
            shot->type = 22;
            return shot;
        }
    }
    return 0;
}

// FUNCTION: 0x0044bdc0
void sub_44bdc0(effect_t *shot)
{
    s32 i;
    s32 victim;
    s32 hit;
    s16 id;
    groundHit_t ground;
    car_t *cars = g_cars;

    sub_44b470(shot, &ground, 1, 1);
    shot->u.mine.frame++;
    id = g_levelData.marks->unk_3c + ((shot->u.mine.frame & 2) >> 1);
    sub_408cd0(shot->u.mine.sprite, id);
    if (g_game->mode != 4 || g_netActive)
    {
        hit = 0;
        for (i = 0; i < g_race.carCount; i++)
        {
            car_t *car = &cars[i];

            if (hit)
                break;
            if (!car->unk_150 && !car->unk_154)
            {
                hit = 0;
                if (!car->state && abs(car->x - shot->x) < 0x3200 &&
                    abs(car->y - shot->y) < 0x3200 && abs(car->z - shot->z) < 0x1400)
                {
                    hit = 1;
                    victim = i;
                }
                if (shot->u.mine.owner == i)
                {
                    if (!hit)
                        shot->u.mine.isArmed = 1;
                    else if (!shot->u.mine.isArmed)
                        hit = 0;
                }
            }
            if (hit)
            {
                sub_41d070(0x13, 0, 0, 0x80, &shot->world);
                sub_44e710(&shot->world);
                sub_44c250(&shot->world);
                sub_43d250(&cars[victim], 1, 0x13);
                sub_4131b0(&shot->world);
                if (g_game->mode == 4 && g_netActive)
                {
                    g_58fcd4->car = shot->unk_42;
                    sub_43a3f0(4);
                }
                sub_44b8d0(shot);
                g_race.unk_980--;
            }
        }
    }
}

// FUNCTION: 0x0044bf90
effect_t *sub_44bf90(VECTOR *pos, SVECTOR *vel)
{
    effect_t *shot;
    s16 id;

    if (g_race.freeSpriteCount > 0)
    {
        shot = sub_44b880();
        if (shot)
        {
            shot->unk_42 = g_58f8c2;
            id = g_levelData.marks->unk_4 + 0x21;
            shot->u.s.sprite = sub_408630(id, pos, &g_4720c8, 50, 50, &g_4720d0, 1, 1, 0);
            shot->x = pos->vx << 8;
            shot->y = pos->vy << 8;
            shot->z = pos->vz << 8;
            shot->world.vx = shot->x >> 8;
            shot->world.vy = shot->y >> 8;
            shot->world.vz = shot->z >> 8;
            shot->velocity.vx = vel->vx;
            shot->velocity.vy = vel->vy;
            shot->velocity.vz = vel->vz;
            shot->unk_30 = 0;
            shot->bounces = 1;
            id = g_levelData.marks->unk_c + 0x17;
            shot->shadow = sub_408630(id, pos, &g_4720c8, 20, 20, &g_4720d4, 0, 0, 1);
            shot->u.s.life = 1;
            shot->unk_38 = 1;
            shot->type = 2;
            return shot;
        }
    }
    return 0;
}

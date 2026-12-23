/* carfx.c -- per-car sinking and burst effects */

#include <stdlib.h>
#include <string.h>

#include "loader.h"
#include "carfx.h"
#include "carctrl.h"
#include "carphys.h"
#include "carupdate.h"
#include "draw2d.h"
#include "effect.h"
#include "carstate.h"
#include "game.h"
#include "hud.h"
#include "netgame.h"
#include "option.h"
#include "powerup.h"
#include "racecamera.h"
#include "shot.h"
#include "sndevent.h"
#include "sound.h"
#include "spritesize.h"

// GLOBAL: 0x0046de58
s32 g_46de58[32] =
{
    5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760,
    5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760, 5760
};
// GLOBAL: 0x00470a60
s32 g_470a60 = 0;
// GLOBAL: 0x00470a68
s32 g_470a68 = 0xc8c8c8;
// GLOBAL: 0x00470a6c
s32 g_470a6c = 0x646464;
// GLOBAL: 0x00473518
s16 g_473518[8] = { -40, 40, -80, 0, 80, -80, 0, 80 };
// GLOBAL: 0x00473528
s16 g_473528[8] = { 0, 0, 80, 80, 80, 160, 160, 160 };

// GLOBAL: 0x0047bdc0
s32 g_47bdc0;

/* Run the current effect for one frame. */
// FUNCTION: 0x0043cd20
void sub_43cd20(car_t *car)
{
    switch (car->state)
    {
    case 1:
        sub_43d820(car);
        break;
    case 3:
        sub_43e1d0(car);
        break;
    case 6:
        sub_43da20(car);
        break;
    case 7:
        sub_43dba0(car);
        break;
    case 8:
        sub_43dd50(car);
        break;
    case 9:
        sub_43e630(car);
        break;
    }
}

/* Advance the sinking effect and restart the car when it ends. */
// FUNCTION: 0x0043cd80
void sub_43cd80(car_t *car)
{
    if (--car->effect.sink.timer > 2)
    {
        car->effect.sink.size += (150 - car->effect.sink.size) / 10;
        car->effect.sink.sprite->position.vz -= 8;
        sub_408e80(car->effect.sink.sprite, car->effect.sink.size, car->effect.sink.size);
    }
    else if (car->effect.sink.timer == 2)
    {
        sub_408f00(car->effect.sink.sprite);
    }
    else if (car->effect.sink.timer == 1)
    {
        if (car->index == g_race.unk_e0)
        {
            car->rotation.vz++;
        }
        if (!sub_43d130(car) && g_race.unk_e4 == 1)
        {
            car->effect.sink.timer = 2;
            g_race.unk_3c0 = 1;
        }
        else
        {
            car->unk_160 = 0;
            if (g_race.unk_3c0)
            {
                sub_43cf70();
                g_race.unk_1b4 = 1;
                g_race.unk_3c0 = 0;
            }
            else
            {
                sub_412340(car);
                if (g_race.unk_e0 == car->index)
                {
                    g_race.camera.unk_5c = 1;
                    g_race.camera.preset = 1000;
                    sub_4118e0(&car->world, &car->ground);
                    g_race.camera.started = 0;
                    sub_457be0(&g_race.camera, car->x / 256, car->y / 256, car->z / 256);
                }
                else if (car->index < g_race.unk_158)
                {
                    if (g_game->mode != 4 || g_game->unk_6e != 1)
                    {
                        g_race.unk_1b4 = 1;
                    }
                }
            }
        }
    }
    if (car->effect.sink.timer <= 0)
    {
        if (!car->unk_150)
        {
            sub_426ae0(2, sub_43d4c0, car->index);
        }
        else
        {
            car->unk_148 = 1;
            car->unk_a8 = 0;
        }
        car->state = CARFX_NONE;
    }
}

/* Put every car still in play back next to the one sub_425420 picks. */
// FUNCTION: 0x0043cf70
void sub_43cf70(void)
{
    s16 unused, leader;
    s32 first = 1;
    s32 lead, active;
    s32 i, slot;
    car_t *car;

    sub_425420(&leader, &unused, 0);
    g_race.unk_364++;
    lead = -1;
    active = 0;
    for (i = 0; i < g_race.carCount; i++)
    {
        if (!g_cars[i].unk_150)
        {
            active++;
        }
    }
    slot = 0;
    for (i = 0; g_race.carCount > i; i++)
    {
        car = &g_cars[i];
        if (!car->unk_150)
        {
            sub_412850(car, &g_cars[leader].lastTile,
                       g_473518[(g_race.unk_364 + slot) % active & 7],
                       g_473528[(g_race.unk_364 + slot) % active & 7]);
            sub_444d40(car);
            if (lead == -1)
            {
                lead = car->surface;
            }
            sub_412300(car, lead);
            if (first)
            {
                first = 0;
                car->effect.sink.timer = 0;
            }
            else
            {
                car->effect.sink.timer = 1;
            }
            car->lastTile = g_cars[leader].lastTile;
            car->progress = car->lastTile.road->progress;
            car->lap = g_cars[leader].lap;
            slot++;
            car->checkpoint = -1;
            car->unk_160 = 0;
        }
    }
    g_race.unk_1b4 = 1;
    g_race.unk_1b8 = 1;
    g_race.unk_e0 = -1;
}

/* Returns 0 once every car still in play has asked; 1 while waiting. */
// FUNCTION: 0x0043d130
s32 sub_43d130(car_t *car)
{
    car_t *other;
    s32 i;
    s32 all = 1;
    s32 last;

    if (!car->unk_160)
    {
        car->unk_160 = 1;
        g_47bdc0 = 0;
    }
    if (g_47bdc0)
    {
        return 1;
    }
    for (i = 0; i < g_race.unk_158; i++)
    {
        other = &g_cars[i];
        if (!other->unk_150 && !other->unk_154 && !other->falling
            && other->state != CARFX_SINK)
        {
            all = 0;
        }
    }
    if (!all)
    {
        g_race.unk_3c0 = 0;
        return 1;
    }
    /* the same flag again, now for "every car has asked"; two variables do not match */
    all = 1;
    for (i = 0; i < g_race.unk_158; i++)
    {
        other = &g_cars[i];
        if (!other->unk_150 && !other->unk_154)
        {
            if (!other->unk_160)
            {
                all = 0;
            }
            last = other->index;
        }
    }
    /* BUG: last is unset when no car is still in play */
    if (all && car->index == last)
    {
        g_47bdc0 = 1;
    }
    return 0;
}

/* Start the sinking effect. */
// FUNCTION: 0x0043d250
void sub_43d250(car_t *car, s16 kind, s16 sound)
{
    s32 msgKind;
    s16 frame;
    netMsg_t *msg;

    if (sound == 0x2f)
    {
        sub_41d070(0x2f, car->index, 6, 100, 0);
    }
    else if (sound)
    {
        sub_41d070(sound, car->index, 0, 100, 0);
    }

    if (!car->unk_a8 && !car->unk_148 && g_race.unk_358)
    {
        if (car->state)
        {
            sub_43cd20(car);
        }
        sub_42ced0(car);
        if (car->weapon == 1)
        {
            sub_42d600(car);
        }
        car->unk_a8 = 1;
        car->effect.sink.sprite = 0;
        car->state = CARFX_SINK;
        car->engineVolume = 0;
        car->unk_224 = 0;
        car->effect.sink.timer = 1;
        car->effect.sink.size = 40;
        if (car->surface == 6)
        {
            sub_44c560(&car->world, (s16)(car->velocity.vz / 2) + 1800);
            msgKind = 1;
            sub_44d680(&car->world, 500);
            if (g_race.track / 10 == 3)
            {
                sub_41d070(0x34, 0, 0, 0x80, &car->world);
            }
            else if (abs(car->velocity.vz) > 2000)
            {
                sub_41d070(0x38, 0, 0, 100, &car->world);
            }
            else
            {
                sub_41d070(0x37, 0, 0, 100, &car->world);
            }
        }
        else
        {
            /* BUG: msgKind stays unset for a kind other than 1 or 2, and is sent below */
            switch (kind)
            {
            case 1:
                sub_44c430(&car->world);
                msgKind = 2;
                break;
            case 2:
                sub_44c250(&car->world);
                msgKind = 3;
                break;
            }
        }
        if (g_game->mode == 4 && g_netActive)
        {
            msg = g_58fcd4;
            msg->car = car->index;
            msg->kind = msgKind;
            msg->unk_8 = car->velocity.vz;
            msg->sound = sound;
            sub_43a3f0(7);
        }
        sub_40da20(car);
        frame = g_levelData.marks->unk_4 + 2;
        car->effect.sink.sprite = sub_408630(frame, &car->world, &g_470a60,
                                          car->effect.sink.size, car->effect.sink.size,
                                          &g_470a68, 1, 1, 4);
        car->effect.sink.sprite->corners[0].texture |= 0x400;
        car->effect.sink.sprite->unk_96 = car->sprite->unk_96;
        car->effect.sink.timer = 30;
    }
}

/* Delayed callback: burst the car with this index. */
// FUNCTION: 0x0043d4c0
void sub_43d4c0(s32 car)
{
    sub_43d6e0(&g_cars[car]);
}

/* Advance the burst effect. */
// FUNCTION: 0x0043d4e0
void sub_43d4e0(car_t *car)
{
    s32 i;
    s16 n;
    s32 size, height;

    if (car->unk_150)
    {
        for (i = 0; i < car->unk_1ec; i++)
        {
            if (car->effect.parts[i])
            {
                sub_44b8d0(car->effect.parts[i]);
                car->effect.parts[i] = 0;
            }
        }
        car->state = CARFX_NONE;
        car->unk_a8 = 0;
        car->speed = 0;
        sub_40da20(car);
        return;
    }
    n = car->unk_1ec;
    if (n < EFFECT_PARTS && !car->unk_94)
    {
        if (++car->unk_1e8 == 1)
        {
            height = car->sheet->depthBias;
            if (car->sheet->unk_c0 || car->unk_ac)
            {
                height -= 30;
            }
            car->effect.parts[n] = sub_44dd10(&car->world, car->unk_1f4, height);
            car->unk_1e8 = 0;
            car->unk_1ec++;
        }
    }
    if (++car->unk_1ea == 53)
    {
        car->engineVolume = g_46de58[car->model];
        car->unk_a8 = 0;
        car->state = CARFX_NONE;
        car->speed = 0;
        car->velocity.vx = 0;
        car->velocity.vy = 0;
        car->velocity.vz = 0;
    }
    else if (car->unk_1ea == 43)
    {
        car->unk_1f0 = 20;
        car->unk_1f2 = 100;
    }
    else if (car->unk_1ea == 48)
    {
        sub_44c9f0(&car->world, &g_470a6c);
        sub_40da10(car);
        for (i = 0; i < car->unk_1ec; i++)
        {
            if (car->effect.parts[i])
            {
                sub_44b8d0(car->effect.parts[i]);
                car->effect.parts[i] = 0;
            }
        }
        car->unk_1ec = 0;
    }
    else if (car->unk_1ea > 10)
    {
        size = car->unk_1f4 -= 6;
        if (size < 30)
        {
            size = 30;
        }
        for (i = 0; i < car->unk_1ec; i++)
        {
            effect_t *part = car->effect.parts[i];
            if (part)
            {
                part->u.debris.unk_54 = size;
            }
        }
    }
}

/* Start the burst effect. */
// FUNCTION: 0x0043d6e0
void sub_43d6e0(car_t *car)
{
    car->state = CARFX_BURST;
    car->unk_1ec = 0;
    car->unk_1ea = 0;
    car->unk_1e8 = 0;
    car->unk_1f4 = 200;
    memset(car->effect.parts, 0, sizeof(car->effect.parts));
    sub_41d070(0x29, car->index, 0, 0x80, &car->world);
}

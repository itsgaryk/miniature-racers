/* netplayer.c -- the events that take a car out of the race for a while, and its return */

#include "netplayer.h"
#include "carfx.h"
#include "carphys.h"
#include "carstate.h"
#include "comm.h"
#include "game.h"
#include "music.h"
#include "netgame.h"
#include "powerup.h"
#include "race.h"
#include "racecamera.h"
#include "racesetup.h"
#include "sndevent.h"
#include "sound.h"
#include "sprite.h"
#include "weapon.h"
#include "spritesize.h"

// GLOBAL: 0x004f7210
playerEvent_t g_4f7210[MAX_CARS];

// FUNCTION: 0x0045d970
void sub_45d970(void)
{
    s32 i;
    s32 time;

    for (i = 0; i < 8; i++)
    {
        playerEvent_t *p = &g_4f7210[i];

        p->busy = 0;
    }
    g_race.unk_42c = 0;
    g_race.unk_430 = 0;
    g_race.unk_440 = 0;
    g_race.unk_418 = -1;
    if (g_race.track == 24 || g_race.track == 35)
        time = 6;
    else
        time = 12;
    if (g_race.unk_e4 == 1 && g_race.humanCount > 3)
        g_race.unk_434 = time * 3 / g_race.humanCount;
    else
        g_race.unk_434 = time;
}

// FUNCTION: 0x0045d9f0
void sub_45d9f0(void)
{
    s16 i;
    s32 finished;

    if (g_race.unk_e4 == 1)
    {
        switch (g_race.unk_440)
        {
        case 1:
            finished = 0;
            for (i = 0; i < g_race.carCount; i++)
            {
                car_t *v = &g_cars[i];

                if (v->unk_150 == 0 && v->unk_154 == 0)
                    finished++;
            }
            if (finished == g_race.unk_430)
            {
                if (g_race.unk_430 == 1)
                {
                    sub_425690();
                    g_race.unk_440 = 0;
                    g_race.unk_430 = 0;
                }
                else
                {
                    g_race.unk_440 = 2;
                    g_race.unk_420 = 0;
                    sub_45e3b0(g_race.unk_428);
                }
            }
            else
            {
                g_race.unk_424++;
                if (g_race.unk_424 == 60)
                    sub_426810();
                if (g_race.unk_424 == 120)
                {
                    if (g_race.unk_428 == 4 && g_race.track != 5)
                    {
                        g_race.unk_440 = 2;
                        g_race.unk_420 = 0;
                        sub_45e3b0(g_race.unk_428);
                    }
                    else
                    {
                        sub_45eda0();
                    }
                }
            }
            break;
        case 2:
            sub_45e3f0();
            break;
        case 3:
            for (i = 0; i < g_race.carCount; i++)
            {
                if (g_4f7210[i].time == g_race.unk_420 && g_4f7210[i].busy)
                {
                    sub_45dfe0(&g_cars[i], g_4f7210[i].event);
                    g_4f7210[i].busy = 0;
                    g_race.unk_42c--;
                    if (g_race.unk_42c == 0)
                    {
                        g_race.unk_440 = 0;
                        g_race.unk_430 = 0;
                    }
                }
            }
            g_race.unk_420++;
            break;
        }
    }
    else
    {
        for (i = 0; i < g_race.carCount; i++)
        {
            if (g_4f7210[i].busy)
            {
                if (g_4f7210[i].time == 0)
                {
                    if (g_4f7210[i].done)
                    {
                        sub_45e9e0(i, g_4f7210[i].event);
                        if (g_race.unk_e0 == i)
                            sub_45e3b0(g_4f7210[i].event);
                    }
                }
                else if (g_4f7210[i].busy)
                {
                    g_4f7210[i].time--;
                    if (g_4f7210[i].time == 0)
                    {
                        sub_45dfe0(&g_cars[i], g_4f7210[i].event);
                        g_4f7210[i].busy = 0;
                        g_cars[i].velocity.vx = g_4f7210[i].velocity[0];
                        g_cars[i].velocity.vy = g_4f7210[i].velocity[1];
                        g_cars[i].velocity.vz = g_4f7210[i].velocity[2];
                    }
                }
            }
        }
        if (g_race.unk_418 >= 0)
            sub_45e3f0();
    }
}

// FUNCTION: 0x0045dca0
void sub_45dca0(car_t *car, s32 event)
{
    s32 i = car->index;

    sub_42f720(car);
    if (g_race.unk_e4 == 1)
    {
        if (g_race.unk_440 > 1 || (g_race.unk_440 == 1 && event != g_race.unk_428))
        {
            sub_43d250(car, 1, 0);
            return;
        }
        if (g_race.unk_42c++ == 0)
        {
            g_race.unk_424 = 0;
            g_race.unk_428 = event;
            g_race.unk_440 = 1;
            g_race.unk_420 = 0;
        }
        g_4f7210[i].busy = 1;
        g_4f7210[i].time = g_race.unk_420;
        g_4f7210[i].event = event;
        g_4f7210[i].object = g_race.unk_438;
        g_race.unk_420 += g_race.unk_434;
    }
    else
    {
        if (event == 9 || event == 10)
            event += 2;
        if (event == 5)
            event += 10;
        i = car->index;
        g_4f7210[i].busy = 1;
        g_4f7210[i].event = event;
        g_4f7210[i].object = g_race.unk_438;
        g_4f7210[i].time = 0;
    }

    switch (event)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        car->unk_148 = 1;
        car->unk_94 = 0;
        car->speed = 0;
        sub_427670(car);
        g_race.unk_430++;
        g_4f7210[i].done = 1;
        break;
    case 4:
        car->unk_148 = 1;
        car->unk_94 = 0;
        car->speed = 0;
        sub_427670(car);
        sub_41d070(0x35, car->index, 0, 0x80, &car->world);
        g_race.unk_430++;
        g_4f7210[i].done = 1;
        break;
    case 5:
    case 15:
        car->unk_148 = 1;
        car->unk_94 = 1;
        car->speed = 0;
        g_4f7210[i].done = 0;
        sub_43da60(car);
        break;
    case 6:
        car->unk_148 = 1;
        car->unk_94 = 1;
        car->speed = 0;
        g_4f7210[i].done = 0;
        sub_42d020(car);
        car->unk_28c = 0;
        sub_43d840(car);
        break;
    case 7:
        car->unk_148 = 1;
        car->unk_94 = 0;
        car->speed = 0;
        g_race.unk_430++;
        g_4f7210[i].done = 1;
        break;
    case 8:
        car->unk_148 = 1;
        car->unk_94 = 1;
        car->speed = 0;
        g_4f7210[i].done = 0;
        sub_43dc50(car);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
        car->unk_148 = 1;
        car->unk_94 = 0;
        car->speed = 0;
        g_race.unk_430++;
        g_4f7210[i].done = 1;
        break;
    case 13:
        car->unk_148 = 1;
        car->unk_94 = 0;
        car->speed = 0;
        sub_427670(car);
        g_race.unk_430++;
        g_4f7210[i].done = 1;
        break;
    case 14:
        car->unk_148 = 1;
        car->unk_94 = 0;
        car->speed = 0;
        sub_427670(car);
        g_race.unk_430++;
        g_4f7210[i].done = 1;
        break;
    }
    sub_410b40(car);
    sub_410b70(car);
    if (g_race.unk_e4 == 1 || car->index == g_race.unk_e0)
        g_race.unk_1b4 = 1;
}

// FUNCTION: 0x0045dfa0
void sub_45dfa0(car_t *car)
{
    if (g_race.unk_440 == 1 || g_race.unk_e4 != 1)
    {
        g_4f7210[car->index].done = 1;
        g_race.unk_430++;
    }
}

// FUNCTION: 0x0045dfe0
void sub_45dfe0(car_t *car, s32 event)
{
    s32 size;

    car->unk_148 = 0;
    car->unk_94 = 1;
    car->onGround = 0;
    switch (event)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 14:
        sub_41d070(7, car->index, 0, 0x3c, &car->world);
        car->engineVolume = g_46de58[car->model];
        car->unk_92 = -50;
        break;
    case 4:
        if (g_race.unk_e8 == 0 || car->index <= 0)
        {
            sub_42f7d0(car);
            sub_42cf10(car);
            sub_42e1e0(car);
            car->weaponState.shield.unk_8 = 0;
            car->weaponState.ammo = 65;
        }
        sub_41cdc0(1800);
        car->engineVolume = g_46de58[car->model];
        break;
    case 5:
    case 15:
        if (g_race.unk_e8 == 0 || car->index <= 0)
        {
            sub_42f7d0(car);
            sub_42cf10(car);
            sub_42e1e0(car);
            car->weaponState.shield.unk_8 = 0;
            car->weaponState.ammo = 50;
        }
        car->engineVolume = g_46de58[car->model];
        break;
    case 7:
        car->scale = g_race.unk_368;
        if (car->model == 26 || car->model == 12)
            size = car->scale * 110 / 4096;
        else
            size = car->scale * 75 / 4096;
        sub_408e80(car->sprite, size, size);
        car->sprite->visible = 0;
        car->unk_254 = 1;
        car->unk_28c = 1;
        sub_410aa0(car, -1);
        if (g_race.unk_e8 == 0)
        {
            s16 column = car->index & 3;
            s16 row = car->index / 4;

            car->x += row * 0x4000 + column * 0x3000;
            car->y += row * 0x4000 - column * 0x3000;
        }
        car->world.vx = car->x >> 8;
        car->world.vy = car->y >> 8;
        if (g_race.unk_e4 == 1 || (g_game->mode != MODE_NETWORK && car->index == 0) ||
            (g_game->mode == MODE_NETWORK && car->index == g_592df8))
        {
            g_race.unk_1bc = 1;
            sub_4577a0(&g_race.camera, 0);
        }
        break;
    case 8:
        if (car->model == 26 || car->model == 12)
            size = car->scale * 110 / 4096;
        else
            size = car->scale * 75 / 4096;
        sub_408e80(car->sprite, size, size);
        car->unk_254 = 0;
        sub_410aa0(car, 0);
        sub_427430(car);
        if (g_race.unk_e4 == 1 || (g_game->mode != MODE_NETWORK && car->index == 0) ||
            (g_game->mode == MODE_NETWORK && car->index == g_592df8))
        {
            g_race.unk_1bc = 0;
            sub_4577a0(&g_race.camera, 0);
        }
        break;
    case 13:
        sub_41d070(7, car->index, 0, 0x3c, &car->world);
        car->engineVolume = g_46de58[car->model];
        break;
    }
    if (g_game->mode == MODE_NETWORK && g_netActive)
    {
        netMsg_t *message = g_58fcd4;

        message->car = car->index;
        message->kind = event;
        sub_43a3f0(14);
    }
}

// FUNCTION: 0x0045e370
void sub_45e370(s32 player)
{
    s32 *busy = &g_4f7210[player].busy;

    if (*busy)
    {
        *busy = 0;
        g_race.unk_42c--;
        if (g_race.unk_42c == 0)
        {
            g_race.unk_440 = 0;
            g_race.unk_430 = 0;
        }
    }
}

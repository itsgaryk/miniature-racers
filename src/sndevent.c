/* sndevent.c -- network events for weapons, and the sounds they make */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carupdate.h"
#include "music.h"
#include "netgame.h"
#include "netmsg.h"
#include "overlay.h"
#include "racesetup.h"
#include "shot.h"
#include "sndevent.h"
#include "winner.h"

// FUNCTION: 0x0043a3f0
void sub_43a3f0(s32 type)
{
    if (g_game->mode == MODE_NETWORK && type > 0 && type < NET_EVENT_TYPES)
    {
        g_58fcd4->type = type;
        g_58fcd4->sequence = g_58f8c2;
        g_58f8c2++;
        g_58f8c4++;
        g_58fcd4 = (netMsg_t *)((u8 *)g_58fcd4 + g_470928[type]);
    }
}

// FUNCTION: 0x0043a450
s32 sub_43a450(netMsg_t *event)
{
    netMsg_t *received;
    s32 i;
    s32 previous;
    s32 type;

    type = -1;
    received = g_58f8d0;
    for (i = 0; i < g_58f888; i++)
    {
        previous = type;
        type = received->type;
        if (type <= 0 || type >= NET_EVENT_TYPES)
        {
            sprintf(g_58f890, "bogus event ,%d,%d,%d\n", i, previous, type);
            return 0;
        }
        if (event->sequence == received->sequence)
        {
            return 1;
        }
        received = (netMsg_t *)((u8 *)received + g_470928[type]);
    }
    return 0;
}

// FUNCTION: 0x0043a4c0
void sub_43a4c0(s16 arg1)
{
    s16 car = arg1 >> 8;
    s16 id = arg1 & 0xff;
    pickup_t *pickup;
    VECTOR pos;

    for (pickup = g_race.unk_990; pickup != NULL; pickup = pickup->next)
    {
        if (pickup->obj != NULL && pickup->obj->u.pickup.unk_6a == id)
        {
            break;
        }
    }
    if (pickup != NULL)
    {
        pickup->car = car;
        pickup->obj->u.pickup.shadow->unk_6c = 0;
        pickup->obj->type = -1;
        if (pickup->type >= 12)
        {
            pickup->obj->u.pickup.unk_5e = 600;
        }
        else
        {
            pickup->obj->u.pickup.unk_5e = 300;
        }
        pos.vx = g_543ae0[car].state.position.x;
        pos.vy = g_543ae0[car].state.position.y;
        pos.vz = g_543ae0[car].state.position.z;
        sub_41d070(30, g_543ae0[car].car, 0, 128, &pos);
    }
}

// FUNCTION: 0x0043a580
void sub_43a580(overlay_t *car)
{
    pickup_t *pickup;
    effect_t *object;
    VECTOR pos;
    s32 i;

    pos.vx = car->state.position.x;
    pos.vy = car->state.position.y;
    pos.vz = car->state.position.z;
    i = 0;
    for (pickup = g_race.unk_990; pickup != NULL; pickup = pickup->next)
    {
        if (car->car == pickup->car)
        {
            object = pickup->obj;
            object->type = 9;
            pickup->obj->u.pickup.shadow->unk_6c = 1;
            object->u.pickup.shadow->depthBias = car->sprite->unk_96;
            object->u.pickup.shadow->sheet = car->ground.sheet;
            if (object->u.pickup.shadow->unk_14 >= 0)
            {
                sub_41b800(object->u.pickup.shadow->unk_14);
                object->u.pickup.shadow->unk_14 = -1;
            }
            pickup->lastCar = pickup->car;
            pickup->car = -1;
            object->x = pos.vx << 8;
            object->y = pos.vy << 8;
            object->z = (pos.vz - 10) << 8;
            object->world.vx = object->x / 256;
            object->world.vy = object->y / 256;
            object->world.vz = object->z / 256;
            object->velocity.vx = g_470970[i] * 2;
            object->velocity.vy = g_470998[i] * 2;
            object->velocity.vz = -4000;
            object->unk_38 = 1;
            i++;
            sub_41d070(31, car->car, 0, 128, &pos);
        }
    }
}

/* Carry out the events that came with a frame of the race. */
// FUNCTION: 0x0043a6d0
void sub_43a6d0(netMsg_t *event)
{
    netMsg_t *first = event;
    soundEvent_t *soundEvent;
    shotEvent_t *shot;
    dropEvent_t *drop;
    effect_t *effect;
    VECTOR pos;
    s32 type;
    s32 sequence;
    s32 i;

    if (g_592630.view.eventCount == 0)
    {
        return;
    }
    for (i = 0; i < g_592630.view.eventCount; i++)
    {
        sequence = event->sequence;
        type = event->type;
        if (type <= 0 || type >= NET_EVENT_TYPES)
        {
            break;
        }
        /* BUG: this does not step over the known event, so the ones after it are lost */
        if (sub_43a450(event))
        {
            continue;
        }
        g_58f8c2 = sequence;
        switch (type)
        {
        case 1:
            shot = (shotEvent_t *)event;
            sub_44c870(&shot->position, 0, 0, 120);
            sub_44b9e0(&shot->position, (SVECTOR *)&shot->velocity, shot->car,
                       g_543ae0[shot->car].unk_88);
            sub_41d070(44, shot->car, 0, 128, &shot->position);
            break;
        case 2:
            effect = sub_44b2d0(event->car);
            if (effect != NULL)
            {
                sub_44c250(&effect->world);
                sub_44b8d0(effect);
            }
            break;
        case 3:
            drop = (dropEvent_t *)event;
            sub_44bce0(&drop->position, drop->car, g_543ae0[drop->car].unk_88);
            sub_41d070(43, drop->car, 0, 128, &drop->position);
            break;
        case 4:
            effect = sub_44b2d0(event->car);
            if (effect != NULL)
            {
                sub_44c250(&effect->world);
                sub_44b8d0(effect);
            }
            break;
        case 5:
            shot = (shotEvent_t *)event;
            sub_44bf90(&shot->position, (SVECTOR *)&shot->velocity);
            sub_41d070(44, shot->car, 0, 128, &shot->position);
            break;
        case 6:
            shot = (shotEvent_t *)event;
            effect = sub_44c090(&shot->position, (SVECTOR *)&shot->velocity);
            if (effect->u.s.sprite != NULL)
            {
                effect->u.s.sprite->unk_96 = g_543ae0[shot->car].unk_88;
            }
            effect->shadow->unk_96 = effect->u.s.sprite->unk_96 + 15;
            sub_41d070(44, shot->car, 0, 128, &shot->position);
            break;
        case 7:
            if (event->sound == 47)
            {
                sub_41d070(47, event->car, 6, 100, 0);
            }
            else if (event->sound)
            {
                sub_41d070(event->sound, event->car, 0, 100, 0);
            }
            pos.vx = g_543ae0[event->car].state.position.x;
            pos.vy = g_543ae0[event->car].state.position.y;
            pos.vz = g_543ae0[event->car].state.position.z;
            switch (event->kind)
            {
            case 1:
                if (g_race.track / 10 == 3)
                {
                    sub_41d070(52, 0, 0, 128, &pos);
                }
                else if (abs(event->unk_8) > 2000)
                {
                    sub_41d070(56, 0, 0, 100, &pos);
                }
                else
                {
                    sub_41d070(55, 0, 0, 100, &pos);
                }
                sub_44c560(&pos, (s16)(event->unk_8 / 2) + 1800);
                sub_44d680(&pos, 500);
                break;
            case 2:
                sub_44c430(&pos);
                break;
            case 3:
                sub_44c250(&pos);
                break;
            }
            break;
        case 8:
            sub_41cdc0(1800);
            pos.vx = g_543ae0[event->car].state.position.x;
            pos.vy = g_543ae0[event->car].state.position.y;
            pos.vz = g_543ae0[event->car].state.position.z;
            sub_41d070(35, event->car, 0, 128, &pos);
            break;
        case 9:
            soundEvent = (soundEvent_t *)event;
            if (soundEvent->car == 0xff)
            {
                sub_41d070(soundEvent->sound, 0, 0, soundEvent->volume, 0);
            }
            else
            {
                pos.vx = g_543ae0[soundEvent->car].state.position.x;
                pos.vy = g_543ae0[soundEvent->car].state.position.y;
                pos.vz = g_543ae0[soundEvent->car].state.position.z;
                if (soundEvent->sound >= 10 && soundEvent->sound <= 15)
                {
                    sub_41d070(soundEvent->sound, soundEvent->car, sub_409b00() % 3,
                               soundEvent->volume, &pos);
                }
                else
                {
                    sub_41d070(soundEvent->sound, soundEvent->car, 0, soundEvent->volume, &pos);
                }
            }
            sprintf(g_58f890, "Playing sample %d,%d\n", soundEvent->sound, soundEvent->volume);
            break;
        case 10:
            soundEvent = (soundEvent_t *)event;
            pos.vx = g_543ae0[event->car].state.position.x;
            pos.vy = g_543ae0[event->car].state.position.y;
            pos.vz = g_543ae0[event->car].state.position.z;
            sub_41d070(55, soundEvent->car, 0, 128, &pos);
            if (g_race.carCount > 2)
            {
                sub_44d680(&pos, 500);
            }
            else
            {
                sub_44d680(&pos, (10 - g_race.carCount) * 50);
            }
            break;
        case 11:
            sub_446a20(&g_4735b8[event->car]);
            break;
        case 12:
            sub_43a4c0(event->car);
            break;
        case 13:
            sub_43a580(&g_543ae0[event->car]);
            break;
        case 14:
            pos.vx = g_543ae0[event->car].state.position.x;
            pos.vy = g_543ae0[event->car].state.position.y;
            pos.vz = g_543ae0[event->car].state.position.z;
            if (event->car == g_592df8)
            {
                while (g_race.unk_418 >= 0)
                {
                    sub_45f4d0();
                }
            }
            switch (event->kind)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 14:
                sub_41d070(7, event->car, 0, 60, &pos);
                break;
            case 7:
                if (event->car == g_592df8)
                {
                    g_race.unk_1bc = 1;
                    sub_4577a0(&g_race.camera, 0);
                }
                break;
            case 8:
                if (event->car == g_592df8)
                {
                    g_race.unk_1bc = 0;
                    sub_4577a0(&g_race.camera, 0);
                }
                break;
            case 13:
                sub_41d070(7, event->car, 0, 60, &pos);
                break;
            }
            break;
        case 15:
            sub_42b2f0();
            break;
        case 16:
            sub_45ce60(112);
            break;
        }
        event = (netMsg_t *)((u8 *)event + g_470928[type]);
    }
    g_58f888 = g_592630.view.eventCount;
    memcpy(g_58f8d0, first, (u8 *)event - (u8 *)first);
}

// FUNCTION: 0x0043ada0
void sub_43ada0(void)
{
    s32 i;

    sub_424690(0, 0, 12);
    sub_41d380(75);
    g_5171b0 = 15;
    g_4734f0 = 3;
    g_46cdf0 = 1;
    sub_408f90();
    for (i = 0; i < 8; i++)
    {
        g_game->players[i].unk_9 = i;
    }
}

// FUNCTION: 0x0043bcc0
void sub_43bcc0(s32 command)
{
    if (command == 'V')
    {
        sub_424660((s32)g_5171a0, 203, 48);
        sub_424690(128, 0, 6);
        g_5171b0 = 4;
        if (g_game->unk_9c == 0)
        {
            g_game->unk_74 = 1;
        }
    }
    else
    {
        sub_424660((s32)g_5171a0, 203, 48);
        if (g_539d90[g_5171b4 - 1].command == 'A' && g_5191cc == 0)
        {
            sub_43ada0();
        }
        else
        {
            sub_424690(128, 0, 6);
            sub_41d370(37);
            if (g_5171b0 != 15)
            {
                g_5171b0 = 12;
            }
        }
        sub_43c700(0, 0);
    }
}

// FUNCTION: 0x0043bd80
s32 sub_43bd80(void)
{
    sub_43c700(0, 0);
    sub_409400(0);
    sub_41d040();
    sub_450ce0();
    if (g_game->unk_64 != 0 || g_game->gameType == 7 || sub_450ed0(0) < g_game->playerCount)
    {
        g_game->unk_b7 = 1;
    }
    sub_42f940();
    if (g_game->unk_74 != 0)
    {
        g_game->unk_b7 = 1;
        g_4d5340[sub_445cc0(98)].mood = 2;
    }
    return 1;
}

// FUNCTION: 0x0043be20
void sub_43be20(void)
{
    sub_41d390();
    sub_41d3b0(3, 0);
    sub_41d3b0(4, 0);
    sub_450020();
    if (g_game->unk_b7 != 0)
    {
        sub_45c1b0(98);
    }
    g_5200c8 = 128;
}

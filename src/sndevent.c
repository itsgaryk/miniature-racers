/* sndevent.c -- network events for weapons, and the sounds they make */

#include <stdio.h>
#include "netgame.h"
#include "sndevent.h"

// FUNCTION: 0x0043a3f0
void sub_43a3f0(s32 type)
{
    if (g_game->mode == MODE_NETWORK && type > 0 && type < NET_EVENT_TYPES)
    {
        g_58fcd4->type = type;
        g_58fcd4->sequence = g_58f8c2;
        g_58f8c2++;
        g_58f8c4++;
        g_58fcd4 = (netEvent_t *)((u8 *)g_58fcd4 + g_470928[type]);
    }
}

// FUNCTION: 0x0043a450
s32 sub_43a450(netEvent_t *event)
{
    netEvent_t *received;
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
        received = (netEvent_t *)((u8 *)received + g_470928[type]);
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

    for (pickup = g_50db54; pickup != NULL; pickup = pickup->next)
    {
        if (pickup->object != NULL && pickup->object->id == id)
        {
            break;
        }
    }
    if (pickup != NULL)
    {
        pickup->carrier = car;
        pickup->object->model->unk_6c = 0;
        pickup->object->unk_40 = -1;
        if (pickup->kind >= 12)
        {
            pickup->object->timer = 600;
        }
        else
        {
            pickup->object->timer = 300;
        }
        pos.vx = g_543ae0[car].pos.vx;
        pos.vy = g_543ae0[car].pos.vy;
        pos.vz = g_543ae0[car].pos.vz;
        sub_41d070(30, g_543ae0[car].number, 0, 128, &pos);
    }
}

// FUNCTION: 0x0043a580
void sub_43a580(netCar_t *car)
{
    pickup_t *pickup;
    loose_t *object;
    VECTOR pos;
    s32 i;

    pos.vx = car->pos.vx;
    pos.vy = car->pos.vy;
    pos.vz = car->pos.vz;
    i = 0;
    for (pickup = g_50db54; pickup != NULL; pickup = pickup->next)
    {
        if (car->number == pickup->carrier)
        {
            object = pickup->object;
            object->unk_40 = 9;
            pickup->object->model->unk_6c = 1;
            object->model->depthBias = car->sprite->unk_96;
            object->model->sheet = car->sheet;
            if (object->model->unk_14 >= 0)
            {
                sub_41b800(object->model->unk_14);
                object->model->unk_14 = -1;
            }
            pickup->lastCarrier = pickup->carrier;
            pickup->carrier = -1;
            object->finePos.vx = pos.vx << 8;
            object->finePos.vy = pos.vy << 8;
            object->finePos.vz = (pos.vz - 10) << 8;
            object->pos.vx = object->finePos.vx / 256;
            object->pos.vy = object->finePos.vy / 256;
            object->pos.vz = object->finePos.vz / 256;
            object->speedX = g_470970[i] * 2;
            object->speedY = g_470998[i] * 2;
            object->speedZ = -4000;
            object->unk_38 = 1;
            i++;
            sub_41d070(31, car->number, 0, 128, &pos);
        }
    }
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
    if (g_game->unk_64[0] != 0 || g_game->gameType == 7 || sub_450ed0(0) < g_game->playerCount)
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

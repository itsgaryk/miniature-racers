/* sndevent.c -- network events for weapons, and the sounds they make */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "caranim.h"
#include "carupdate.h"
#include "cheat.h"
#include "menumodel.h"
#include "gamemode.h"
#include "ctrlsel.h"
#include "music.h"
#include "netgame.h"
#include "netmsg.h"
#include "overlay.h"
#include "racesetup.h"
#include "shot.h"
#include "playercount.h"
#include "sndevent.h"
#include "trackobj.h"
#include "tween.h"
#include "winner.h"

// GLOBAL: 0x00470928
s32 g_470928[NET_EVENT_TYPES] = { 0, 24, 6, 20, 6, 24, 24, 12, 6, 8, 6, 6, 6, 6, 8, 4, 4 };
// GLOBAL: 0x00470970
s32 g_470970[10] = { 0, -512, 512, -512, 512, 0, 0, -600, 600, 0 };
// GLOBAL: 0x00470998
s32 g_470998[9] = { 0, -512, 512, 512, -512, -600, 600, 0, 0 };
// GLOBAL: 0x004709ec
u16 g_4709ec = 0;

// GLOBAL: 0x0047bda8
s16 g_47bda8;
// GLOBAL: 0x0047bdac
s16 g_47bdac;
// GLOBAL: 0x0047bdb0
u8 g_47bdb0;
// GLOBAL: 0x0047bdb4
s32 g_47bdb4;
// GLOBAL: 0x0047bdb8
u8 g_47bdb8;
// GLOBAL: 0x0047bdbc
u16 g_47bdbc;
// GLOBAL: 0x005171b0
s32 g_5171b0;
// GLOBAL: 0x005171b4
u16 g_5171b4;
// GLOBAL: 0x005171b8
s32 g_5171b8;
// GLOBAL: 0x005200c8
s16 g_5200c8;
// GLOBAL: 0x00539d90
struct mapRace_s g_539d90[10];
// GLOBAL: 0x0058f888
s16 g_58f888;
// GLOBAL: 0x0058f890
char g_58f890[50];
// GLOBAL: 0x0058f8c4
s16 g_58f8c4;
// GLOBAL: 0x0058f8d0
netMsg_t g_58f8d0[85];
// GLOBAL: 0x0058fcd4
netMsg_t *g_58fcd4;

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

    if (g_592630.race.eventCount == 0)
    {
        return;
    }
    for (i = 0; i < g_592630.race.eventCount; i++)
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
    g_58f888 = g_592630.race.eventCount;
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

/* Run the tournament map for a frame. Return the letter of the screen to go to, or -1. */
// FUNCTION: 0x0043ae00
s32 sub_43ae00(void)
{
    u16 pressed = sub_409bb0(sub_450eb0(), 3);
    s16 changed = 0;
    u16 i;

    if (g_4709ec == 999)
    {
        g_4709ec = 0;
        sub_43ada0();
    }
    if ((pressed & 0x7fff) == 0 && g_5171b0 == MAP_CHOOSE && g_4709ec == 1)
    {
        if (g_58f864 > g_58f884)
        {
            g_race.unk_190 = sub_448c40();
            if (g_race.unk_190 != 0)
            {
                g_game->gameType = 0;
                g_game->mode = 0;
                g_game->playerCount = 1;
                g_game->unk_64 = 1;
                sub_43ada0();
            }
            else
            {
                g_58f884 = g_58f864 + 30000;
            }
        }
    }
    else
    {
        g_58f884 = g_58f864 + 30000;
    }
    switch (g_5171b0)
    {
    case MAP_ENTER:
        sub_458210(&g_47bdb0, 1, 12, 0, 360, 0, 1);
        sub_458210(&g_47bdb8, 0, 12, 0, 6, 64, 1);
        sub_424660((s32)g_5171a0, 203, 0);
        sub_424690(128, 0, 12);
        g_5171b0 = MAP_FADE_IN;
        g_4d12a0[0].state = 9;
        /* fall through */
    case MAP_FADE_IN:
        g_4d12a0[0].unk_44 = sub_458060(g_47bdb8) & 15;
        g_4d12a0[0].sprite = &g_5171a0[g_4d12a0[0].character * 20
                                       + g_levelData.groups->first[14] + g_4d12a0[0].unk_44];
        g_4d12a0[0].unk_18 = sub_458060(g_47bdb0);
        if (sub_4246c0((s32)g_5171a0, 203) && !sub_458010(g_47bdb0) && !sub_458010(g_47bdb8))
        {
            g_5171b0 = MAP_START;
            g_4d12a0[0].state = 0;
        }
        break;
    case MAP_CHECK:
        for (i = 0; i < g_game->unk_9c; i++)
        {
            if (g_game->characters[i].unk_b != 0)
            {
                changed++;
            }
        }
        if (changed > 0)
        {
            sub_424660((s32)g_5171a0, 203, 0);
            sub_424690(48, 0, 6);
            g_5171b0 = MAP_LEAVE;
        }
        else
        {
            sub_424660((s32)g_5171a0, 203, 0);
            sub_424690(128, 0, 12);
            g_5171b0 = MAP_START;
        }
        break;
    case MAP_LEAVE:
        if (sub_4246c0((s32)g_5171a0, 203))
        {
            return 'V';
        }
        break;
    case MAP_START:
        if (sub_4246c0((s32)g_5171a0, 203))
        {
            g_5171b4 = g_game->unk_b7 ? 2 : 0;
            sub_445db0(g_4d12a0[0].column, g_4d12a0[0].row, &g_539d90[g_5171b4]);
            if (sub_446620(&g_539d90[g_5171b4]) == 1)
            {
                g_5171b0 = MAP_TO_FORK;
            }
            else
            {
                sub_45c1b0(g_539d90[g_5171b4].track);
                g_5171b0 = MAP_TO_RACE;
            }
            sub_4220c0(&g_539d90[g_5171b4], 0, 1);
        }
        break;
    case MAP_TO_FORK:
        if (sub_421c10())
        {
            s16 kind = sub_446620(&g_539d90[g_5171b4]);

            if (kind != 8 && kind != 2)
            {
                g_5171b0 = MAP_CHOOSE;
                g_4709ec = sub_445cc0(g_539d90[g_5171b4].track) - 28;
                g_47bdac = sub_409b00() % 125 + 125;
                g_47bda8 = sub_409b00() % 2 + g_game->playerCount;
                g_47bdb4 = sub_409b00() & 1;
                sub_4460d0(g_539d90[g_5171b4].unk_0[2], g_539d90[g_5171b4].unk_0[3]);
                sub_45c720(g_game->unk_b9[g_4709ec]);
            }
            else
            {
                sub_424660((s32)g_5171a0, 203, 0);
                sub_424690(48, 0, 6);
                sub_41d380(37);
                g_5171b0 = MAP_FADE_OUT;
            }
            if (g_539d90[g_5171b4].track == '1')
            {
                g_5171b4 = 3;
                g_game->unk_b7 = 0;
            }
            else
            {
                g_5171b4++;
            }
        }
        break;
    case MAP_BACK_TO_FORK:
        if (sub_421c10())
        {
            sub_45c200(g_539d90[g_5171b4].track);
            if (g_539d90[g_5171b4].track == 'T')
            {
                g_game->unk_89 = 0;
                g_game->mode = 0;
                for (i = 0; i < g_game->unk_9c; i++)
                {
                    sub_409340(&g_game->characters[i]);
                }
                g_game->unk_9c = 0;
            }
            else if (g_539d90[g_5171b4].track == 'U')
            {
                g_game->unk_89 = 0;
            }
            g_5171b0 = MAP_CHOOSE;
            g_4709ec = sub_445cc0(g_539d90[g_5171b4 - 1].track) - 28;
            g_47bdac = sub_409b00() % 125 + 125;
            g_47bda8 = sub_409b00() % 2 + g_game->playerCount;
            g_47bdb4 = sub_409b00() & 1;
            sub_4460d0(g_539d90[g_5171b4].unk_0[0], g_539d90[g_5171b4].unk_0[1]);
            sub_45c720(g_game->unk_b9[g_4709ec]);
        }
        break;
    case MAP_CHOOSE:
        if (g_47bdac > 0)
        {
            g_47bdac--;
        }
        else
        {
            sub_41d3b0(g_47bdb4 ? 1 : 5, 0);
            if (g_47bda8 > 0)
            {
                g_47bdac = sub_409b00() % 6 + 3;
                g_47bda8--;
            }
            else
            {
                g_47bdac = sub_409b00() % 125 + 125;
                g_47bda8 = sub_409b00() % 2 + g_game->playerCount;
                g_47bdb4 = sub_409b00() & 1;
            }
        }
        sub_420f00();
        if ((pressed & 5) && g_game->unk_b9[g_4709ec] > 0)
        {
            sub_41d3b0(0, 0);
            g_game->unk_b9[g_4709ec]--;
            sub_45c250(g_game->unk_b9[g_4709ec]);
        }
        if ((pressed & 10) && g_game->unk_b9[g_4709ec] < g_519b08 - 1)
        {
            sub_41d3b0(0, 0);
            g_game->unk_b9[g_4709ec]++;
            sub_45c250(g_game->unk_b9[g_4709ec]);
        }
        if (pressed & 0x140)
        {
            mapRace_t *race;

            sub_41d3b0(6, 0);
            race = &g_539d90[g_5171b4];
            *race = g_519248[g_game->unk_b9[g_4709ec]];
            sub_4220c0(&g_539d90[g_5171b4], g_5171b4, 1);
            g_5171b0 = MAP_TO_RACE;
            for (i = 0; i < g_519b08; i++)
            {
                if (g_game->unk_b9[g_4709ec] != i)
                {
                    sub_45c7d0(i);
                }
            }
        }
        if ((pressed & 0x80) && g_5171b4 > 3)
        {
            sub_41d3b0(7, 0);
            for (i = 0; i < g_519b08; i++)
            {
                sub_45c7d0(i);
            }
            g_5171b4--;
            if (sub_446620(&g_539d90[g_5171b4 - 1]) == 1)
            {
                g_5171b0 = MAP_BACK_TO_FORK;
            }
            else
            {
                sub_45c200(g_519248[g_game->unk_b9[g_4709ec]].track);
                sub_45c1b0(g_539d90[g_5171b4 - 1].track);
                g_5171b0 = MAP_BACK_TO_RACE;
            }
            sub_4220c0(&g_539d90[g_5171b4], g_5171b4, 0);
        }
        break;
    case MAP_TO_RACE:
        if (sub_421c10())
        {
            if (sub_446620(&g_539d90[g_5171b4]) == 4)
            {
                g_5171b0 = MAP_NEXT;
            }
            else
            {
                sub_45c200(g_539d90[g_5171b4].track);
                sub_424660((s32)g_5171a0, 203, 128);
                sub_424690(48, 0, 6);
                sub_41d380(37);
                g_47bdbc = 10;
                g_5171b0 = MAP_FADE_OUT;
            }
            g_5171b4++;
        }
        break;
    case MAP_BACK_TO_RACE:
        if (sub_421c10())
        {
            if (sub_446620(&g_539d90[g_5171b4]) != 1)
            {
                sub_45c200(g_539d90[g_5171b4].track);
            }
            g_5171b4--;
            if (sub_446620(&g_539d90[g_5171b4 - 1]) == 1)
            {
                g_5171b0 = MAP_BACK_TO_FORK;
            }
            else
            {
                sub_45c1b0(g_539d90[g_5171b4 - 1].track);
            }
            sub_4220c0(&g_539d90[g_5171b4], g_5171b4, 0);
        }
        break;
    case MAP_FADE_OUT:
        if (g_539d90[g_5171b4 - 1].track == '+')
        {
            if (g_4709ec == 0)
            {
                sub_420f00();
                if (g_47bdbc > 0)
                {
                    g_47bdbc--;
                }
                else if (sub_4246c0((s32)g_5171a0, 203))
                {
                    g_5171b0 = MAP_DONE;
                    g_47bdbc = 10;
                    if (g_game->mode == MODE_NETWORK)
                    {
                        if (g_game->gameType == 6 && g_game->unk_89 != 0)
                        {
                            g_4709ec = 999;
                            return 'X';
                        }
                        g_4709ec = 0;
                        sub_43ada0();
                    }
                    else
                    {
                        switch (g_game->gameType)
                        {
                        case 0:
                        case 1:
                        case 2:
                            g_4709ec = 999;
                            return 'W';
                        case 4:
                        case 6:
                            g_4709ec = 999;
                            return 'X';
                        default:
                            g_4709ec = 0;
                            sub_43ada0();
                            break;
                        }
                    }
                }
            }
            else
            {
                g_4709ec = 0;
                sub_43ada0();
            }
        }
        else
        {
            sub_420f00();
            if (g_47bdbc > 0)
            {
                g_47bdbc--;
            }
            else if (sub_4246c0((s32)g_5171a0, 203))
            {
                g_5171b0 = MAP_DONE;
                g_47bdbc = 10;
            }
        }
        break;
    case MAP_DONE:
        return g_539d90[g_5171b4 - 1].track;
    case MAP_RETURN:
        if (sub_4246c0((s32)g_5171a0, 203))
        {
            if (g_5191cc)
            {
                sub_45c1b0(g_539d90[g_5171b4 - 1].track);
                g_5171b4--;
                g_5171b0 = MAP_BACK_TO_FORK;
                sub_4220c0(&g_539d90[g_5171b4], g_5171b4, 0);
            }
            else
            {
                g_5171b0 = MAP_NEXT;
            }
        }
        break;
    case MAP_NEXT:
        sub_45c780(sub_445cc0(g_539d90[g_5171b4 - 1].track));
        sub_445db0(g_4d12a0[0].column, g_4d12a0[0].row, &g_539d90[g_5171b4]);
        if (sub_446620(&g_539d90[g_5171b4]) == 1)
        {
            g_5171b0 = MAP_TO_FORK;
        }
        else
        {
            if (g_539d90[g_5171b4].track != 'd')
            {
                sub_45c660(sub_445cc0(g_539d90[g_5171b4].track), 0, 1);
            }
            sub_45c1b0(g_539d90[g_5171b4].track);
            g_5171b0 = MAP_TO_RACE;
        }
        sub_4220c0(&g_539d90[g_5171b4], g_5171b4, 1);
        break;
    case MAP_QUIT:
        if (sub_4246c0((s32)g_5171a0, 203))
        {
            g_5171b8 = 1;
        }
        break;
    }
    sub_433bb0();
    if (g_5171b0 != MAP_DONE)
    {
        sub_45c610();
        if (g_5171b0 != MAP_FADE_OUT && g_5171b0 != MAP_DONE && g_5171b0 != MAP_RETURN)
        {
            sub_422590();
        }
    }
    return -1;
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
        if (g_539d90[g_5171b4 - 1].track == 'A' && g_5191cc == 0)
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

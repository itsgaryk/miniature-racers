/* netmsg.c -- the messages of a network game: building the host's and acting on the ones received */

#include <stdlib.h>
#include <string.h>

#include "comm_local.h"
#include "chalresult.h"
#include "course.h"
#include "frontend.h"
#include "gamemath.h"
#include "menustate.h"
#include "race.h"
#include "scene.h"
#include "sndevent.h"
#include "sound.h"
#include "table.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"
#include "winner.h"
#include "netlobby.h"
#include "netmsg.h"
#include "netplayer.h"
#include "racerecord.h"

// GLOBAL: 0x00592630
hostMsg_t g_592630;

static __inline void UnpackSettings(u32 settings)
{
    g_game->unk_70 = settings;
    g_game->unk_2974 = settings >> 8;
    g_game->unk_6e = (settings & 0x10000) != 0;
    g_game->unk_75 = (settings & 0x20000) != 0;
    g_game->gameType = ((settings & 0x40000) != 0) + 5;
}

// FUNCTION: 0x00407920
s32 sub_407920(void)
{
    return g_menuState.netlobby.unk_b68();
}

// FUNCTION: 0x00407930
void sub_407930(void)
{
}

// FUNCTION: 0x00407940
s32 sub_407940(void)
{
    s32 settings = (g_game->unk_2974 << 8) | g_game->unk_70;

    if (g_game->unk_6e == 1)
        settings |= 0x10000;
    if (g_game->unk_75)
        settings |= 0x20000;
    if (g_game->gameType == 6)
        settings |= 0x40000;
    return settings;
}

// FUNCTION: 0x00407990
void sub_407990(void)
{
    msgSetup_t *msg = &g_592630.setup;
    s32 i;

    msg->header.type = 5;
    msg->header.unk_2 = g_46e65c;
    msg->unk_18 = g_game->unk_72;
    msg->unk_19 = g_51b610;
    msg->unk_1a = g_game->unk_71;
    for (i = 0; i < g_592af0.playerCount; i++)
    {
        if (g_game->gameType == 6)
            msg->unk_8[i] = g_592a40[i].wins;
        else
            msg->unk_8[i] = g_592af0.players[i].rank;
    }
}

// FUNCTION: 0x00407a20
void sub_407a20(void)
{
    msgStart_t *msg = &g_592630.start;
    s32 i;

    msg->header.type = 5;
    msg->header.unk_2 = g_46e65c;
    for (i = 0; i < g_race.carCount; i++)
    {
        preview_t *car = &g_menuState.frontend.unk_3ac[i];

        msg->cars[i].tileX = car->tileX;
        msg->cars[i].tileY = car->tileY;
        msg->cars[i].heading = car->heading;
        msg->cars[i].height = car->height;
        msg->cars[i].state = car->state;
        msg->cars[i].scale = car->scale;
        msg->cars[i].unk_10 = 0;
        if (g_game->gameType == 6)
            msg->unk_8[i] = g_592a40[i].wins;
        else
            msg->unk_8[i] = g_592af0.players[i].rank;
    }
}

// FUNCTION: 0x00407ae0
void sub_407ae0(void)
{
    msgRace_t *msg = &g_592630.race;
    race_t *race = &g_race;
    s32 flags;
    s32 j;
    s32 i;
    s32 speed;

    msg->header.type = 5;
    msg->header.unk_2 = g_46e65c;
    msg->eventCount = g_58f8c4;
    g_46e660 = (u8 *)g_58fcd4 - (u8 *)&g_592630;
    msg->view = race->unk_c4;
    msg->offsetX = race->unk_1e4;
    msg->offsetY = race->unk_1e6;
    sub_45bee0(msg->unk_24);
    for (i = 0; i < race->carCount; i++)
    {
        flags = g_cars[i].surface & 0xf;
        msg->cars[i].position.x = g_cars[i].world.vx;
        msg->cars[i].position.y = g_cars[i].world.vy;
        msg->cars[i].position.z = g_cars[i].world.vz;
        memcpy(&msg->cars[i].rotation, &g_cars[i].rotation, sizeof(shortVec_t));
        memcpy(msg->cars[i].matrix, g_cars[i].matrix.m, sizeof(msg->cars[i].matrix));
        msg->cars[i].depth = g_cars[i].unk_92;
        msg->cars[i].unk_18 = g_cars[i].sprite->unk_96;
        msg->cars[i].height = g_cars[i].unk_28;
        msg->cars[i].enginePitch = g_cars[i].enginePitch;
        msg->cars[i].unk_36 = g_cars[i].rotation.vz;
        msg->cars[i].size = g_cars[i].scale;
        if (g_cars[i].unk_262 != -1)
        {
            flags |= 0x100;
            msg->cars[i].unk_20 = g_cars[i].unk_264;
        }
        msg->cars[i].unk_3a = g_cars[i].speed;
        msg->cars[i].unk_3c = g_cars[i].groundSpeed;
        if (g_4f7210[i].busy)
        {
            flags |= 0x4000;
            msg->cars[i].unk_a = g_4f7210[i].event;
            msg->cars[i].rotation.pad = g_4f7210[i].time;
        }
        else
            msg->cars[i].rotation.pad = ArcTan(g_cars[i].velocity.vx, g_cars[i].velocity.vy);
        speed = g_cars[i].engineVolume * g_cars[i].scale / 4096;
        if (g_cars[i].topSpeed / 2 > abs(g_cars[i].speed))
            speed = speed * abs(g_cars[i].speed) / g_cars[i].topSpeed + speed / 2;
        msg->cars[i].engineVolume = speed;
        if (g_game->unk_6e == 1)
            msg->cars[i].rank = race->unk_61c[i];
        else
            msg->cars[i].rank = race->unk_5fc[i];
        msg->cars[i].energy = (race->unk_96c[i] << 7) | (race->unk_94c[i] & 0x7f);
        msg->cars[i].unk_41 = g_cars[i].weapon;
        msg->cars[i].lapsLeft = race->unk_100 - g_cars[i].lap;
        switch (g_cars[i].state)
        {
        case 1:
            msg->cars[i].weapon = 1;
            break;
        case 2:
            msg->cars[i].weapon = 2;
            break;
        case 5:
            msg->cars[i].weapon = 3;
            break;
        case 6:
            msg->cars[i].weapon = 10;
            break;
        case 9:
            msg->cars[i].weapon = 11;
            msg->cars[i].unk_22 = g_cars[i].effect.drop.z;
            break;
        default:
            msg->cars[i].weapon = 0;
            break;
        }
        if (msg->cars[i].weapon == 0)
        {
            switch (g_cars[i].weapon)
            {
            case 1:
                msg->cars[i].weapon = 8;
                msg->cars[i].unk_22 = g_cars[i].weaponState.mallet.length;
                break;
            case 2:
                msg->cars[i].weapon = 5;
                msg->cars[i].unk_22 = g_cars[i].weaponState.pulse.size;
                break;
            case 5:
                msg->cars[i].weapon = 6;
                break;
            case 6:
                msg->cars[i].weapon = 9;
                break;
            case 7:
                msg->cars[i].weapon = 4;
                msg->cars[i].unk_22 = g_cars[i].weaponState.hammer.angle;
                break;
            case 9:
                msg->cars[i].weapon = 7;
                msg->cars[i].unk_22 = g_cars[i].velocityAngle;
                break;
            }
        }
        if (g_game->unk_6e == 0)
        {
            if (g_cars[i].unk_a0 && g_cars[i].unk_94)
            {
                flags |= 0x20;
                if (g_4cdcb0[g_cars[i].unk_90].unk_58)
                    flags |= 0x40;
            }
        }
        else if (g_cars[i].unk_94)
            flags |= 0x20;
        if (g_cars[i].unk_284)
            flags &= ~0x20;
        if (g_cars[i].falling)
            flags |= 0x2000;
        if (g_cars[i].unk_ac)
            flags |= 0x1000;
        if (g_cars[i].unk_a8)
            flags |= 0x400;
        if (g_cars[i].skidPlaying)
            flags |= 0x8000;
        if (g_cars[i].unk_28c)
            flags |= 0x80;
        msg->cars[i].flags = flags;
        msg->cars[i].sheet = 0xff;
        if (g_cars[i].sheet)
        {
            for (j = 0; j < MAX_SHEETS; j++)
            {
                if (g_cars[i].sheet == &g_sheetPool[j])
                {
                    msg->cars[i].sheet = j;
                    break;
                }
            }
        }
    }
}

// FUNCTION: 0x00407f00
void sub_407f00(void)
{
    msgResults_t *msg = &g_592630.results;
    s32 i;

    msg->header.type = 5;
    msg->header.unk_2 = g_46e65c;
    for (i = 0; i < g_race.carCount; i++)
        g_game->characters[i].wins = g_592a40[g_game->players[i].character].wins;
    sub_43caa0();
    for (i = 0; i < g_race.carCount; i++)
        msg->finished[i] = g_game->players[i].character;
    sub_43ca40();
    for (i = 0; i < g_race.carCount; i++)
    {
        msg->order[i] = g_game->players[i].character;
        msg->wins[i] = g_592a40[g_game->players[i].character].wins;
    }
    sub_43cb00();
    for (i = 0; i < g_race.carCount; i++)
        msg->places[i] = g_game->players[i].unk_8;
}

// FUNCTION: 0x00408020
void sub_408020(s32 message)
{
    switch (message)
    {
    case 0:
        sub_423030(0, sizeof(Session));
        g_46c940[5] = sub_4082d0;
        break;
    case 1:
        g_46c940[5] = sub_4083c0;
        sub_423030(sub_407990, sizeof(msgSetup_t));
        break;
    case 2:
        sub_423030(sub_407a20, sizeof(msgStart_t));
        g_46c940[5] = sub_408450;
        break;
    case 3:
        sub_423030(sub_407ae0, g_592af0.playerCount * sizeof(overlayState_t) + RACE_HEADER_SIZE);
        g_46c940[5] = sub_408480;
        break;
    case 4:
        g_46c940[5] = sub_4084c0;
        sub_423030(sub_407f00, sizeof(msgResults_t));
        break;
    }
}

// FUNCTION: 0x004080e0
void sub_4080e0(void)
{
    if (g_menuState.netlobby.unk_b70 == 4)
        g_race.unk_dc = 1;
    g_menuState.netlobby.unk_b70 = 0x11;
    sub_458210(&g_menuState.netlobby.unk_707, 3, 12, 0, 0, 0x140, 1);
    sub_458210(&g_menuState.netlobby.unk_704, 3, 12, 0, 0, 0x140, 1);
    sub_4557c0(6, 3);
    g_race.unk_e8 = 0;
    if (!g_game->unk_6e)
        g_race.unk_e4 = 1;
    else
        g_race.unk_e4 = 0;
    g_game->unk_2975 = 0;
    sub_450cc0();
    g_473050 = 0;
}

// FUNCTION: 0x00408190
s32 sub_408190(s32 id)
{
    AddChatLine(g_590e30.chat.text, id);
    return 0;
}

// FUNCTION: 0x00408220
s32 sub_408220(void)
{
    UnpackSettings(g_590e30.sessionDesc.dpDesc.dwUser2);
    return 0;
}

// FUNCTION: 0x00408280
s32 sub_408280(void)
{
    KeysMsg *message = &g_590e30.keys;

    if (g_592a40[message->player].state < 2)
        memcpy(&g_592a40[message->player].input, &message->keys, sizeof(playerInput_t));
    g_592a40[message->player].time = g_592e04;
    return 0;
}

// FUNCTION: 0x004082d0
s32 sub_4082d0(void)
{
    s32 i;

    if (g_590e30.header.frame != g_8c0ac8)
    {
        g_8c0ac8 = g_590e30.header.frame;
        if (g_590e30.header.frame == 5)
        {
            sub_4080e0();
            return 0;
        }
    }
    else
    {
        if (g_590e30.header.frame != 7)
            return 0;
        if (!g_590e30.session.hostId)
            return 0;
        memcpy(&g_592af0, &g_590e30, sizeof(Session));
        UnpackSettings(g_592af0.user2);
        for (i = 0; i < g_592af0.playerCount; i++)
        {
            if (g_592af0.players[i].id == g_592df0)
            {
                g_592df8 = i;
                break;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x004083c0
s32 sub_4083c0(void)
{
    if (g_590e30.header.frame > 250)
        return 0;
    {
        g_592630.setup = g_590e30.host.setup;
        g_game->unk_72 = g_590e30.host.setup.unk_18;
        g_game->unk_71 = g_590e30.host.setup.unk_1a;
        g_race.track = g_46c5b0[g_game->unk_72];
        g_51b610 = g_590e30.host.setup.unk_19;
        if (g_590e30.header.frame != g_8c0ac8)
        {
            g_8c0ac8 = g_590e30.header.frame;
            sub_4391b0(g_8c0ac8);
        }
    }
    return 0;
}

// FUNCTION: 0x00408450
s32 sub_408450(void)
{
    if (g_590e30.header.frame != 500)
        return 0;
    g_592630.start = g_590e30.host.start;
    return 0;
}

// FUNCTION: 0x00408480
s32 sub_408480(void)
{
    memcpy(&g_592630, &g_590e30, RACE_HEADER_SIZE);
    sub_454090(g_590e30.host.race.cars);
    sub_43a6d0((netMsg_t *)&g_590e30.host.race.cars[g_592af0.playerCount]);
    return 0;
}

// FUNCTION: 0x004084c0
s32 sub_4084c0(void)
{
    g_592630.results = g_590e30.host.results;
    if (g_8c0ac8 != g_590e30.header.frame)
    {
        g_8c0ac8 = g_590e30.header.frame;
        sub_41eaa0(g_8c0ac8);
    }
    return 0;
}

// FUNCTION: 0x00408500
s32 sub_408500(s32 value)
{
    if (g_8c08c0[g_590e30.command.value])
    {
        sub_423120(value, 0);
        return 0;
    }
    g_8c08c0[g_590e30.command.value] = value;
    sub_423120(value, 1);
    return 0;
}

// FUNCTION: 0x00408530
s32 sub_408530(void)
{
    g_8c0ad0 = g_590e30.command.value;
    return 0;
}

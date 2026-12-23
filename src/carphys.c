/* carphys.c -- car movement, collisions and lap counting */

#include "carphys.h"
#include "carctrl.h"
#include "carupdate.h"
#include "draw2d.h"
#include "effect.h"
#include "gamemath.h"
#include "ground.h"
#include "hud.h"
#include "music.h"
#include "netgame.h"
#include "nethost.h"
#include "option.h"
#include "raceflow.h"
#include "racesetup.h"
#include "results.h"
#include "scene.h"
#include "sndevent.h"
#include "sound.h"
#include "stats.h"
#include "trackcol.h"
#include "trackobj.h"
#include "view.h"
#include "weapon.h"
#include "racehud.h"
#include "inputrec.h"
#include "powerup.h"
#include "comment.h"
#include "carstate.h"

// GLOBAL: 0x0046cfb0
SVECTOR g_46cfb0 = { 0, 0, 0, 0 };
// GLOBAL: 0x0046cfc8
s8 g_46cfc8[8] = { 3, 0, 4, 1, 2, 6, 5, 7 };
// GLOBAL: 0x0046cfd0
s32 g_46cfd0[32] =
{
    -12, -14, -14, -14, -16, -10, -12, -14, -16,  -6, -10, -17, -14, -12, -10,  -6,
    -12,  -6, -12, -12, -12,  -6, -14, -14, -14, -16,   0, -14, -14, -12, -12,   0
};

// GLOBAL: 0x0047b658
VECTOR g_47b658;
// GLOBAL: 0x0047b668
MATRIX g_47b668;
// GLOBAL: 0x0047b6a8
SVECTOR g_47b6a8;
// GLOBAL: 0x0047b6b0
SVECTOR g_47b6b0;
// GLOBAL: 0x0047b6c0
SVECTOR g_47b6c0;
// GLOBAL: 0x0047b720
VECTOR g_47b720;
// GLOBAL: 0x0047b750
MATRIX g_47b750;
// GLOBAL: 0x0047b7e0
MATRIX g_47b7e0;
// GLOBAL: 0x0047b800
VECTOR g_47b800;
// GLOBAL: 0x0050d0c0
s32 g_50d0c0[8][8];
// GLOBAL: 0x00522b60
car_t g_cars[MAX_CARS];

// GLOBAL: 0x0047b798
SVECTOR g_47b798;

#define MIN(a, b)   ((a) < (b) ? (a) : (b))

/* Set up the cars for a race. */
// FUNCTION: 0x0040e860
void sub_40e860(void)
{
    s32 i, team, zoom, controller;
    car_t *car;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        memset(car, 0, sizeof(car_t));
        car->index = i;
        if (g_race.unk_e8)
        {
            team = g_game->players[0].team;
        }
        else
        {
            team = g_game->players[i].team;
        }
        car->model = g_539d80[team];
        car->team = team;
        if (g_race.unk_108)
        {
            car->character = 0;
            car->isComputer = 0;
        }
        else if (i < g_race.humanCount)
        {
            car->isComputer = 0;
            car->character = g_game->players[i].character;
        }
        else if (!g_race.unk_e8)
        {
            car->isComputer = 1;
        }
        else
        {
            car->isComputer = 0;
        }
        car->rotation.vx = 0;
        car->rotation.vy = 0;
        car->rotation.vz = 0;
        car->world.vx = 0;
        car->world.vy = 0;
        car->world.vz = -5;
        car->unk_e0.vx = 0;
        car->unk_e0.vy = 0;
        car->unk_e0.vz = 0;
        if (g_race.unk_e8)
        {
            sub_412850(car, &g_race.start, g_473518[0], g_473528[0]);
        }
        else if (g_race.unk_e4 == 1)
        {
            sub_412850(car, &g_race.start, g_473518[i & 7], g_473528[i & 7]);
        }
        else
        {
            sub_412850(car, &g_race.start, g_473518[g_46cfc8[i & 7]], g_473528[g_46cfc8[i & 7]]);
        }
        car->world.vx = car->x / 256;
        car->world.vy = car->y / 256;
        car->world.vz = car->z / 256;
        car->lastTile.sheet = car->ground.sheet;
        car->lastTile.column = car->ground.x / car->ground.sheet->tileWidth;
        car->lastTile.row = car->ground.y / car->ground.sheet->tileHeight;
        car->lastTile.road = car->ground.road;
        car->unk_174 = car->surface;
        car->respawnLap = car->lap;
        controller = g_race.unk_e8 && car > g_cars ? 8 : g_game->players[i].controller;
        car->unk_164 = controller;
        if (g_race.track != 15)
        {
            car->unk_8e = sub_41c380(car->index * 2 + 0x80, &g_46cfb0, &g_46cfb0, 0, 0, 1);
            car->unk_90 = sub_41c380(car->index * 2 + 0x81, &g_46cfb0, &g_46cfb0, 0, 0, 1);
            sub_41c670(car->unk_90, 0);
        }
        else
        {
            car->unk_8e = sub_41c380(car->index * 4 + 0x80, &g_46cfb0, &g_46cfb0, 0, 0, 1);
            car->unk_90 = sub_41c380(car->index * 4 + 0x81, &g_46cfb0, &g_46cfb0, 0, 0, 1);
            sub_41c670(car->unk_90, 0);
        }
        sub_44a7c0(&g_4734f8, &car->matrix);
        car->onGround = 1;
        car->unk_94 = 1;
        if (car->model == 26 || car->model == 12)
        {
            car->sprite = sub_4088b0(team, 110, 110);
        }
        else
        {
            car->sprite = sub_4088b0(team, 75, 75);
        }
        car->sprite->visible = 0;
        car->unk_108 = sub_420cd0(g_levelData.marks->unk_4 + 11, (screenPoint_t *)&g_46cfb0, 0);
        car->checkpoint = 0;
        car->lap = 0;
        car->progress = 0;
        car->checkpoint = -1;
        car->unk_192 = 0;
        car->unk_194 = 0;
        car->state = 0;
        car->unk_de = 1000;
        car->unk_142 = 0;
        car->unk_144 = 0;
        car->unk_140 = 0x1000;
        sub_40e0d0(car);
        car->maxFall = 110000;
        car->idleSpeed = 0;
        car->unk_224 = 0;
        car->scale = g_race.unk_368;
        car->oldScale = g_race.unk_368;
        car->unk_92 = 0;
        car->gripSquared = car->unk_1fc * car->unk_1fc;
        car->weapon = 0;
        car->unk_284 = 0;
        car->unk_27c = 0;
        car->unk_10c = 0;
        car->unk_9c = 0;
        car->unk_148 = 0;
        car->unk_14c = 0;
        car->finished = 0;
        car->unk_150 = 0;
        car->unk_154 = 0;
        car->unk_a8 = 0;
        car->unk_b0 = 0;
        car->falling = 0;
        car->unk_b4 = 0;
        car->unk_d6 = 0;
        car->unk_d8 = 0;
        car->unk_160 = 0;
        car->unk_c6 = 0;
        car->unk_ca = 0;
        car->engineSound = -1;
        car->engineWobble = 0;
        car->engineWobbleSign = 1;
        car->unk_262 = -1;
        car->spinVoice = -1;
        car->unk_254 = 0;
        car->unk_268 = -1;
        car->engineVoice = -1;
        car->lapStart = 0;
        car->bestLap = NO_TIME;
        car->finishTime = NO_TIME;
        car->sheet = g_race.sheets;
    }
    sub_42f7a0();
    g_race.unk_3c0 = 0;
    g_race.unk_35c = 0;
    g_race.unk_358 = 1;
    if (g_game->mode == 4)
    {
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_e0 = -1;
        }
        else
        {
            g_race.unk_e0 = g_592df8;
        }
    }
    else if (g_race.unk_e4 == 1)
    {
        g_race.unk_e0 = -1;
    }
    else
    {
        g_race.unk_e0 = 0;
    }
    if (g_race.unk_3d4 < 400)
    {
        zoom = 400;
    }
    else
    {
        zoom = g_race.unk_3d4;
    }
    g_race.unk_350 = Sin(g_race.unk_3d0) * 12 / Tan(zoom);
    g_race.unk_354 = -(Cos(g_race.unk_3d0) * 12 / Tan(zoom));
    g_race.unk_360 = 0;
    g_race.unk_364 = 0;
    g_race.unk_36c = -1;
}

/* Turn the car's speed into the plane of the ground it has landed on.
 * Returns 1 if it hit the ground hard enough to bounce. */
// FUNCTION: 0x0040ee30
s32 sub_40ee30(SVECTOR *velocity, SVECTOR *slope, s16 *onGround, groundHit_t *contact,
               VECTOR *position)
{
    s32 bounced = 0;
    VECTOR local;
    SVECTOR angle;
    sheet_t *sheet;

    if (contact->sheet->uneven)
    {
        angle.vx = -contact->slopeX;
        angle.vy = 0;
        angle.vz = 0;
        RotMatrix(&angle, &g_47b750);
        angle.vx = 0;
        angle.vy = -contact->slopeY;
        angle.vz = 0;
        RotMatrix(&angle, &g_47b7e0);
        MulMatrix2(&g_47b7e0, &g_47b750);
        angle.vx = contact->slopeX;
        angle.vy = contact->slopeY;
        angle.vz = 0;
        RotMatrix(&angle, &g_47b668);
        slope->vy = contact->slopeY;
        slope->vx = contact->slopeX;
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(&g_47b750);
        sub_4491c0(velocity, &g_5445a0, &local);
        if (abs(local.vz) < 6000)
        {
            *onGround = 1;
            local.vz = 100;
        }
        else
        {
            *onGround = 1;
            bounced = 1;
            local.vz = -(local.vz / 4);
        }
        SetRotMatrix(&g_47b668);
        angle.vx = local.vx;
        angle.vy = local.vy;
        angle.vz = local.vz;
        sub_4491c0(&angle, &g_5445a0, &local);
        velocity->vx = local.vx;
        velocity->vy = local.vy;
        velocity->vz = local.vz;
    }
    else
    {
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(&contact->sheet->unk_38);
        sub_4491c0(velocity, &g_5445a0, &local);
        if (abs(local.vz) < 600)
        {
            *onGround = 1;
            local.vz = 3;
        }
        else
        {
            *onGround = 1;
            bounced = 1;
            local.vz = local.vz / -3;
        }
        sheet = contact->sheet;
        slope->vy = -sheet->rotation.vy;
        slope->vx = -sheet->rotation.vx;
        SetRotMatrix(&contact->sheet->matrix);
        angle.vx = local.vx;
        angle.vy = local.vy;
        angle.vz = local.vz;
        sub_4491c0(&angle, &g_5445a0, &local);
        velocity->vx = local.vx;
        velocity->vy = local.vy;
        velocity->vz = local.vz;
    }
    return bounced;
}

/* Move all the cars. */
// FUNCTION: 0x0040f040
void sub_40f040(void)
{
    s32 j, i;
    car_t *car;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (!car->state)
        {
            if (!car->unk_148)
            {
                sub_40f320(car);
                sub_40fbb0(car);
                sub_40fd00(car);
                sub_410040(car, &car->ground);
                sub_412940(car);
                sub_42cc50(car);
            }
        }
        else
        {
            switch (car->state)
            {
            case 1:
                sub_43d7b0(car);
                break;
            case 2:
                sub_43cd80(car);
                break;
            case 3:
                sub_43dec0(car);
                sub_4118e0(&car->world, &car->ground);
                sub_410040(car, &car->ground);
                sub_42cc50(car);
                break;
            case 5:
                sub_43d4e0(car);
                break;
            case 6:
                sub_43d8f0(car);
                break;
            case 7:
                sub_43dad0(car);
                break;
            case 8:
                sub_43dcb0(car);
                break;
            case 9:
                sub_43e3b0(car);
                sub_42cc50(car);
                break;
            }
            sub_410b40(car);
            sub_410b70(car);
        }
        sub_410920(car);
        sub_4108a0(car);
    }
    for (i = 0; i < g_race.carCount; i++)
    {
        g_cars[i].newVelocity.vx = g_cars[i].velocity.vx;
        g_cars[i].newVelocity.vy = g_cars[i].velocity.vy;
        g_cars[i].newVelocity.vz = g_cars[i].velocity.vz;
        g_cars[i].newX = g_cars[i].x;
        g_cars[i].newY = g_cars[i].y;
        g_cars[i].newZ = g_cars[i].z;
        g_cars[i].collided = 0;
    }
    for (i = 0; g_race.carCount > i; i++)
    {
        sub_40d190(&g_cars[i]);
        if (!g_race.unk_e8)
        {
            for (j = i; j < g_race.carCount; j++)
            {
                if (j != i)
                {
                    g_50d0c0[i][j] = sub_411f20(&g_cars[i], &g_cars[j]);
                }
            }
        }
    }
    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        car->velocity.vx = car->newVelocity.vx;
        car->velocity.vy = car->newVelocity.vy;
        car->velocity.vz = car->newVelocity.vz;
        car->x = car->newX;
        car->y = car->newY;
        car->z = car->newZ;
        if (car->collided)
        {
            car->world.vx = car->x >> 8;
            car->world.vy = car->y >> 8;
            car->world.vz = car->z >> 8;
            sub_4118e0(&car->world, &car->ground);
            if (car->ground.surface == 1)
            {
                sub_4458f0(car);
            }
        }
    }
}

/* Move a car that is driving normally. */
// FUNCTION: 0x0040f320
void sub_40f320(car_t *car)
{
    s32 angle, bump, drop, ground;
    s16 volume;
    groundHit_t *contact;
    s32 bounced;
    soundEvent_t *event;

    if (car->model == 3 && car->speed > 500 && sub_409b00() < 109)
    {
        /* Backfire */
        car->speed += 1000;
        sub_44c6f0(&car->world, car->sprite->unk_96, car->unk_d2, 120);
        sub_41d070(19, car->index, 0, 128, &car->world);
    }
    if (car->sheet)
    {
        if (car->sheet->unk_b4)
        {
            car->idleSpeed = 0;
        }
        else
        {
            angle = sub_456320(car->sheet, car->rotation.vz - 0x400);
            if (!angle)
            {
                car->idleSpeed = 0;
            }
            else
            {
                car->idleSpeed += angle / 100;
            }
        }
    }
    if (car->unk_d0)
    {
        car->unk_d0--;
    }
    if (car->onGround && !car->unk_9c)
    {
        sub_4105d0(car);
    }
    else
    {
        sub_410b40(car);
        car->velocity.vz += 220;
    }
    sub_410ba0(car->speed, car);
    if (!g_race.unk_358)
    {
        car->velocity.vx = 0;
        car->velocity.vy = 0;
        car->velocity.vz = 0;
    }
    car->lastX = car->x;
    car->lastY = car->y;
    car->lastZ = car->z;
    if (!g_race.unk_15c)
    {
        sub_401360(car);
    }
    else
    {
        car->x += car->velocity.vx;
        car->y += car->velocity.vy;
        car->z += car->velocity.vz;
    }
    car->world.vx = car->x / 256;
    car->world.vy = car->y / 256;
    sub_444b70(car);
    sub_40f950(car);
    contact = &car->ground;
    ground = sub_4118e0(&car->world, contact) << 8;
    car->groundGap = ground - car->z;
    if (!contact->sheet)
    {
        sub_43d250(car, 1, 19);
        return;
    }
    if (ground + 100 < car->z && car->sheet != contact->sheet && !contact->sheet->rotation.vx
        && !contact->sheet->rotation.vy)
    {
        car->velocity.vz = car->groundSpeed;
    }
    car->sheet = contact->sheet;
    car->sheetAngle = contact->sheet->rotation.vz;
    if (car->velocity.vz + car->z > ground)
    {
        drop = ground - car->fallZ;
        car->z = ground;
        if (drop > car->maxFall && car->groundKind != 3 && car->groundKind != 13)
        {
            sub_43d250(car, 1, 19);
        }
        bounced = 0;
        car->onGround = 1;
        car->unk_92 = 0;
        sub_444d40(car);
        sub_40fa40(car, ground);
        car->lastGroundX = contact->x;
        car->lastGroundY = contact->y;
        car->lastGroundSheet = contact->sheet;
        car->falling = 0;
        if (car->unk_b4
            || sub_40ee30(&car->velocity, &car->unk_e0, (s16 *)&car->onGround, contact,
                &car->world))
        {
            bounced = 1;
        }
        if (bounced)
        {
            if (car->surface == 6)
            {
                if ((g_race.track == 13 || g_race.track == 15 || g_race.track == 16
                    || g_race.track == 17)
                    && (car->model == 5 || car->model == 6 || car->model == 17
                        || car->model == 10)
                    && car->onGround && (!g_race.unk_e8 || car->index <= 0))
                {
                    if (car->unk_a0)
                    {
                        sub_41d070(55, car->index, 0, 128, &car->world);
                        if (g_race.carCount > 2)
                        {
                            sub_44d680(&car->world, 500);
                        }
                        else
                        {
                            sub_44d680(&car->world, (10 - g_race.carCount) * 50);
                        }
                    }
                    if (g_game->mode == 4 && g_netActive)
                    {
                        g_58fcd4->car = car->index;
                        sub_43a3f0(10);
                    }
                }
            }
            else
            {
                bump = -((s16)(car->velocity.vz / 4) * car->scale / ONE);
                if (abs(bump) > 600)
                {
                    sub_41d070(17, car->index, 0, 128, &car->world);
                    if (g_game->mode == 4 && g_netActive)
                    {
                        event = (soundEvent_t *)g_58fcd4;
                        event->car = car->index;
                        event->sound = 17;
                        event->volume = 128;
                        sub_43a3f0(9);
                    }
                }
                else
                {
                    bump = abs(bump / 10) + 90;
                    volume = bump;
                    sub_41d070(18, car->index, 0, volume, &car->world);
                    if (g_game->mode == 4 && g_netActive)
                    {
                        event = (soundEvent_t *)g_58fcd4;
                        event->car = car->index;
                        event->sound = 18;
                        event->volume = (u8)volume;
                        sub_43a3f0(9);
                    }
                }
            }
        }
    }
    else
    {
        ground -= car->fallZ;
        if (ground > car->maxFall && car->groundKind != 3 && car->groundKind != 13
            && ((car->groundKind != 6 && car->groundKind != 2)
                || g_race.unk_370 + car->maxFall > car->groundGap)
            && g_race.unk_358)
        {
            if (!car->falling)
            {
                car->falling = 1;
                if (ground > 70000)
                {
                    car->unk_92 = sub_40f980(car);
                }
            }
            car->unk_15c = 0;
        }
        else
        {
            car->falling = 0;
            car->unk_15c = 1;
            switch (sub_444be0(car))
            {
            case 7:
            case 10:
                if (car->model != 5 && car->model != 6 && car->model != 10)
                {
                    car->unk_15c = 0;
                }
                break;
            case 26:
                car->unk_15c = 0;
                break;
            default:
                if (car->model == 6 || car->model == 10)
                {
                    car->unk_15c = 0;
                }
                break;
            }
        }
        car->onGround = 0;
        car->z += car->velocity.vz;
        sub_444d40(car);
    }
    car->world.vz = car->z / 256;
    if (!car->state && g_race.unk_358 && !car->unk_a8)
    {
        sub_446960(car);
    }
    if (car->isComputer)
    {
        sub_445ca0(car);
    }
}

// FUNCTION: 0x0040f950
void sub_40f950(car_t *car)
{
    car->groundSpeed = sub_445740(car->velocity.vx, car->velocity.vy);
    car->velocityAngle = ArcTan(car->velocity.vx, car->velocity.vy);
}

/* A car has left the sheet. Which way should it tumble? */
// FUNCTION: 0x0040f980
s32 sub_40f980(car_t *car)
{
    sheet_t *sheet = car->lastGroundSheet;
    s32 x = car->lastGroundX;
    s32 width = sheet->corners[1].vx;
    s32 height = sheet->corners[3].vy;
    s32 y = car->lastGroundY;
    s32 right, bottom, side, direction, fromX;

    if (x > width / 2)
    {
        fromX = width - x;
        right = 1;
    }
    else
    {
        fromX = x;
        right = 0;
    }
    if (height / 2 < y)
    {
        y = height - y;
        bottom = 1;
    }
    else
    {
        bottom = 0;
    }
    side = bottom * 2;
    if (y > fromX)
    {
        side = 3 - right * 2;
    }
    direction = (((sheet->rotation.vz - g_race.camera.angle.vz) >> 10) + 2) & 3;
    if (side == direction || ((direction + 1) & 3) == side)
    {
        return -150;
    }
    return 150;
}

// FUNCTION: 0x0040fa20
void sub_40fa20(car_t *car, s32 height)
{
    car->fallZ = height;
    car->surfaceMap = car->ground.road->progress;
    car->groundKind = car->ground.road->ground;
}

/* The car is on the ground: deal with water and holes. */
// FUNCTION: 0x0040fa40
void sub_40fa40(car_t *car, s32 height)
{
    car->slipSlowdown = car->unk_230;
    car->unk_15c = 0;
    car->unk_176 = car->ground.road->progress;
    if (car->surface != 6)
    {
        if (car->model != 6 && car->model != 10)
        {
            if (car->unk_192 != 26)
            {
                sub_40fa20(car, height);
                car->unk_15c = 1;
            }
            return;
        }
        car->unk_c6++;
        if (car->unk_c6 == 120)
        {
            sub_43d250(car, 2, 40);
        }
        if (car->surface == 5)
        {
            s32 n = 10;
            car->unk_22c /= n;
            car->slipSlowdown = n;
            car->gripSquared = 0;
            return;
        }
        car->gripSquared = 90000;
        car->unk_22c = 250;
        car->slipSlowdown = 60;
        return;
    }
    if (g_race.track != 13 && g_race.track != 15 && g_race.track != 16 && g_race.track != 17)
    {
        sub_43d250(car, 1, 0);
        return;
    }
    if (car->model == 5 || car->model == 6 || car->model == 17
        || car->model == 10)
    {
        sub_40fa20(car, height);
        car->unk_15c = 1;
        car->unk_c6 = 0;
    }
    else if (!car->unk_a8)
    {
        sub_43d250(car, 1, 0);
    }
}

/* Turn the car's pitch and roll towards the slope it is on. */
// FUNCTION: 0x0040fbb0
void sub_40fbb0(car_t *car)
{
    s32 targetX, targetY, angle;
    s16 current;

    sub_40ded0(car);
    if (car->falling && g_race.unk_358)
    {
        car->rotation.vx += 80;
        car->rotation.vy += 80;
        return;
    }
    targetX = car->unk_e0.vx + car->unk_34;
    targetY = car->unk_e0.vy + car->unk_38;
    angle = car->rotation.vx & 0xfff;
    if (angle > 0x7ff)
    {
        angle -= 0x1000;
    }
    if (abs(angle) > 1000)
    {
        car->rotation.vx = -1000;
        if (angle >= 0)
        {
            car->rotation.vx = 1000;
        }
    }
    current = car->rotation.vx;
    if (abs(targetX - current) < 30)
    {
        car->rotation.vx = targetX;
    }
    else if (targetX < current)
    {
        car->rotation.vx = current - 30;
    }
    else
    {
        car->rotation.vx = current + 30;
    }

    angle = car->rotation.vx & 0xfff;
    /* BUG: should be vy */
    if (angle > 0x7ff)
    {
        angle -= 0x1000;
    }
    if (abs(angle) > 1000)
    {
        car->rotation.vy = -1000;
        if (angle >= 0)
        {
            car->rotation.vy = 1000;
        }
    }
    current = car->rotation.vy;
    if (abs(targetY - current) < 30)
    {
        car->rotation.vy = targetY;
    }
    else if (targetY < current)
    {
        car->rotation.vy = current - 30;
    }
    else
    {
        car->rotation.vy = current + 30;
    }
}

/* Lean the car's picture into its turn, and raise a boat's bow with its speed. */
// FUNCTION: 0x0040fd00
void sub_40fd00(car_t *car)
{
    s32 roll, lean, difference;
    VECTOR scale;

    if (!g_race.unk_358)
    {
        return;
    }
    if (car->model == 17)
    {
        if (car->surface == 6 && car->onGround)
        {
            sub_4456c0(car, &car->velocity, car->topSpeed * 2048 / ONE, 1000);
            if (car->groundSpeed > 3500)
            {
                car->lean.vx = (car->groundSpeed - 3500) / 20 + 100;
                if (car->lean.vx > 400)
                {
                    car->lean.vx = 400;
                }
                car->unk_28 = (car->lean.vx * 5 - 1000) * 2;
            }
            else
            {
                car->lean.vx = 100;
                car->unk_28 = -1000;
            }
            lean = car->unk_d8 ? 0 : -(car->turn * 5);
            difference = car->lean.vy - lean;
            if (abs(difference) < 50)
            {
                car->lean.vy = lean;
            }
            else if (difference < 0)
            {
                car->lean.vy += 50;
            }
            else
            {
                car->lean.vy -= 50;
            }
            RotMatrix(&car->lean, &car->matrix);
        }
        else
        {
            lean = car->unk_d8 ? 0 : car->turn * car->groundSpeed / 200;
            roll = car->unk_218 * lean / ONE;
            difference = car->lean.vy - roll;
            if (abs(difference) < 20)
            {
                car->lean.vy = roll;
            }
            else if (difference < 0)
            {
                car->lean.vy += 20;
            }
            else
            {
                car->lean.vy -= 20;
            }
            car->lean.vx = 0;
            RotMatrix(&car->lean, &car->matrix);
            car->unk_28 = 0;
        }
    }
    else if (car->model == 6)
    {
        if (car->groundSpeed > 3500)
        {
            car->lean.vx = (car->groundSpeed - 3500) / 5;
            if (car->lean.vx > 300)
            {
                car->lean.vx = 300;
            }
            car->unk_28 = (car->lean.vx * 5 + 500) * 2;
        }
        else
        {
            car->lean.vx = 0;
            car->unk_28 = 1000;
        }
        lean = car->unk_d8 ? 0 : -(car->turn * 5);
        difference = car->lean.vy - lean;
        if (abs(difference) < 50)
        {
            car->lean.vy = lean;
        }
        else if (difference < 0)
        {
            car->lean.vy += 50;
        }
        else
        {
            car->lean.vy -= 50;
        }
        RotMatrix(&car->lean, &car->matrix);
        if (car->topSpeed * 4600 / 5000 < car->groundSpeed && car->onGround && car->surface == 6)
        {
            car->velocity.vz = -1100;
            car->speed = car->topSpeed * 3900 / 5000;
        }
    }
    else
    {
        lean = car->unk_d8 ? 0 : car->turn * car->groundSpeed / 200;
        roll = car->unk_218 * lean / ONE;
        difference = car->lean.vy - roll;
        if (abs(difference) < 20)
        {
            car->lean.vy = roll;
        }
        else if (difference < 0)
        {
            car->lean.vy += 20;
        }
        else
        {
            car->lean.vy -= 20;
        }
        car->lean.vx = 0;
        RotMatrix(&car->lean, &car->matrix);
    }
    scale.vx = car->scale;
    scale.vy = car->scale;
    scale.vz = car->scale;
    ScaleMatrix(&car->matrix, &scale);
}

/* Place the car's picture on the ground.
 * The original called sub_408e80 without a prototype, so its sizes are passed as ints. */
// FUNCTION: 0x00410040
void sub_410040(car_t *car, groundHit_t *contact)
{
    sheet_t *sheet;
    s32 height, size;

    if (car->unk_94 && !car->unk_284)
    {
        sheet = contact->sheet;
        height = car->world.vz - car->unk_28 / 256 - contact->z;
        if (car->weapon == 2 && car->onGround && (!g_race.unk_e8 || car->index <= 0))
        {
            car->sprite->visible = 0;
            return;
        }
        g_47b6c0.vx = contact->x + sheet->unk_90 * height / ONE;
        g_47b6c0.vy = contact->y + sheet->unk_94 * height / ONE;
        g_47b6c0.vz = contact->unk_8;
        if (g_47b6c0.vx > 0 && g_47b6c0.vy > 0 && g_47b6c0.vx < sheet->corners[1].vx
            && g_47b6c0.vy < sheet->corners[2].vy)
        {
            SetTransMatrix(&sheet->matrix);
            SetRotMatrix(&sheet->matrix);
            sub_4491c0(&g_47b6c0, &g_5445a0, &g_47b800);
            g_47b800.vx += g_race.unk_350;
            g_47b800.vy += g_race.unk_354;
            car->sprite->position.vx = g_47b800.vx;
            car->sprite->position.vy = g_47b800.vy;
            car->sprite->position.vz = g_47b800.vz;
            car->sprite->rotation.vz = car->rotation.vz;
            if (sheet->uneven)
            {
                car->sprite->rotation.vy = contact->slopeY;
                car->sprite->rotation.vx = contact->slopeX;
            }
            else
            {
                car->sprite->rotation.vy = -sheet->rotation.vy;
                car->sprite->rotation.vx = -sheet->rotation.vx;
            }
            if (car->model == 6)
            {
                sub_408e80(car->sprite, 75, Cos(car->lean.vx * 3 >> 1) * 75 >> 12);
            }
            if (car->oldScale != car->scale)
            {
                if (car->model == 26 || car->model == 12)
                {
                    size = car->scale * 110 / ONE;
                }
                else
                {
                    size = car->scale * 75 / ONE;
                }
                sub_408e80(car->sprite, size, size);
                car->oldScale = car->scale;
            }
            car->sprite->visible = 1;
        }
        else
        {
            car->sprite->visible = 0;
        }
    }
    else
    {
        car->sprite->visible = 0;
    }
}

/* Aim the view at one car, or at the middle of the players' cars. */
// FUNCTION: 0x004102e0
void sub_4102e0(camera_t *view)
{
    s32 minX = 1000000;
    s32 minY = 1000000;
    s32 maxX = -1000000;
    s32 maxY = -1000000;
    VECTOR position;
    s32 i;
    car_t *car;
    car_t *leader;
    s32 found, ground;
    s32 x, y;
    u16 tilt;

    position.vz = 100000;

    if (view->moving)
    {
        sub_457f40(view);
        sub_40da40(view);
        return;
    }
    if (g_race.unk_e0 == -1)
    {
        if (g_race.unk_440 == 2)
        {
            return;
        }
        found = 0;
        for (i = 0; i < g_race.unk_158; i++)
        {
            car = &g_cars[i];
            if (!car->unk_150)
            {
                found = 1;
                if (car->world.vx < minX)
                {
                    minX = car->world.vx;
                }
                if (car->world.vy < minY)
                {
                    minY = car->world.vy;
                }
                if (car->world.vx > maxX)
                {
                    maxX = car->world.vx;
                }
                if (car->world.vy > maxY)
                {
                    maxY = car->world.vy;
                }
                if (car->world.vz < position.vz)
                {
                    position.vz = car->world.vz;
                }
            }
        }
        ground = 0;
        if (!found)
        {
            return;
        }
        x = (minX + maxX) / 2;
        y = (minY + maxY) / 2;
        sub_457be0(view, x, y, position.vz);
        leader = sub_4104e0();
        if (!leader)
        {
            tilt = 0;
        }
        else
        {
            ground = leader->ground.road->ground;
            tilt = leader->ground.road->unk_7;
        }
        if ((ground < 9 || ground > 11) && tilt < 50)
        {
            sub_4577a0(view, 19);
        }
        else
        {
            sub_4577a0(view, tilt);
        }
        sub_40da40(view);
    }
    else
    {
        if (!g_cars[g_race.unk_e0].state && !g_cars[g_race.unk_e0].unk_148)
        {
            x = g_cars[g_race.unk_e0].world.vx;
            y = g_cars[g_race.unk_e0].world.vy;
            if (view->started)
            {
                position.vz = (g_cars[g_race.unk_e0].world.vz - view->targetZ) / 10 + view->targetZ;
            }
            else
            {
                position.vz = g_cars[g_race.unk_e0].world.vz;
                view->started = 1;
            }
            sub_457be0(view, x, y, position.vz);
            sub_4577a0(view, g_cars[g_race.unk_e0].ground.road->unk_7);
        }
        sub_40da40(view);
    }
}

/* Find the player who is furthest ahead, counting a car in trouble a thousand laps back. */
// FUNCTION: 0x004104e0
car_t *sub_4104e0(void)
{
    s32 bestLap = -10000;
    s32 bestProgress = -10000;
    s32 leader = -1;
    s32 lap, progress, i;
    car_t *car;

    for (i = 0; i < g_race.unk_158; i++)
    {
        car = &g_cars[i];
        if (!car->unk_150 && !car->unk_154)
        {
            if (!car->falling && !car->unk_a8
                && (g_race.unk_440 != 1 || !g_4f7210[car->index].busy))
            {
                lap = car->lap;
            }
            else
            {
                lap = car->lap - 1000;
            }
            if (lap > bestLap)
            {
                bestProgress = car->progress;
                bestLap = lap;
                leader = i;
            }
            else if (lap == bestLap)
            {
                progress = car->progress;
                if (progress > bestProgress)
                {
                    bestLap = lap;
                    bestProgress = progress;
                    leader = i;
                }
            }
        }
    }
    if (bestLap < -100)
    {
        return 0;
    }
    return &g_cars[leader];
}

/* Drive on the ground: pull the velocity towards the speed and heading as far as the tyres grip. */
// FUNCTION: 0x004105d0
void sub_4105d0(car_t *car)
{
    sheet_t *sheet = car->sheet;
    s32 angle;
    s16 x, y, slipX, slipY;
    s32 slip;

    angle = (0x800 - car->rotation.vz - sheet->rotation.vz) % 4096;
    if (g_race.unk_358 && !car->unk_c6)
    {
        x = Sin(angle) * car->speed / ONE + (sheet->movement.vx << 8);
        y = Cos(angle) * car->speed / ONE + (car->sheet->movement.vy << 8);
    }
    else
    {
        x = sheet->movement.vx << 8;
        y = sheet->movement.vy << 8;
    }
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(&car->sheet->unk_38);
    sub_4491c0(&car->velocity, &g_5445a0, &g_47b658);
    slipX = x - g_47b658.vx;
    slipY = y - g_47b658.vy;
    sub_410bd0(car);
    if (car->unk_de < 30)
    {
        car->unk_de++;
    }
    slip = slipX * slipX + slipY * slipY;
    if (slip < car->gripSquared)
    {
        sub_410b40(car);
        g_47b658.vx = x;
        g_47b658.vy = y;
    }
    else
    {
        sub_410f50(car, slip - car->gripSquared);
        angle = (s16)ArcTan(slipX, slipY);
        g_47b658.vx += Cos(angle) * car->unk_22c / ONE;
        g_47b658.vy += Sin(angle) * car->unk_22c / ONE;
        if (car->surface != 5 && car->unk_de >= 30)
        {
            if (abs(car->speed) >= car->slipSlowdown)
            {
                if (car->speed > 0)
                {
                    car->speed -= car->slipSlowdown;
                }
                if (car->speed < 0)
                {
                    car->speed += car->slipSlowdown;
                }
            }
            else
            {
                car->speed = 0;
            }
        }
    }
    g_47b658.vz += 220;
    SetRotMatrix(&car->sheet->matrix);
    g_47b6b0.vx = g_47b658.vx;
    g_47b6b0.vy = g_47b658.vy;
    g_47b6b0.vz = g_47b658.vz;
    sub_4491c0(&g_47b6b0, &g_5445a0, &g_47b658);
    if (!(g_47b6b0.vx | g_47b6b0.vy))
    {
        g_47b658.vx = 0;
        g_47b658.vy = 0;
    }
    car->velocity.vx = g_47b658.vx;
    car->velocity.vy = g_47b658.vy;
    car->velocity.vz = g_47b658.vz;
}

// FUNCTION: 0x00410870
void sub_410870(car_t *car)
{
    if (car->surfaceSound)
    {
        car->surfaceSound = 0;
        sub_41d350(car->surfaceVoice, car->index);
    }
}

// FUNCTION: 0x004108a0
void sub_4108a0(car_t *car)
{
    if (abs(car->velocity.vz) > 900 && !car->state)
    {
        sub_410870(car);
    }
    if (!car->onGround && g_race.unk_358)
    {
        car->unk_248 += 100;
        if (car->unk_248 > 3000)
        {
            car->unk_248 = 3000;
        }
    }
    else
    {
        car->unk_248 -= 1000;
        if (car->unk_248 < 0)
        {
            car->unk_248 = 0;
        }
    }
}

/* Set the pitch and volume of the engine sound. */
// FUNCTION: 0x00410920
void sub_410920(car_t *car)
{
    s32 speed, pitch, volume;

    if (car->engineVoice == -1)
    {
        if (g_race.unk_e8 && car->index > 0)
        {
            return;
        }
        sub_410aa0(car, 0);
    }
    car->engineWobble += (car->index + 4) * car->engineWobbleSign * 3;
    if (car->engineWobble < -40)
    {
        car->engineWobble = -40;
        car->engineWobbleSign = 1;
    }
    else if (car->engineWobble > 40)
    {
        car->engineWobble = 40;
        car->engineWobbleSign = -1;
    }
    speed = abs(car->speed);
    pitch = car->engineWobble + (car->unk_248 + speed) * 1920 / car->unk_234 + 0x1b00;
    pitch = (pitch << 12) / ((car->scale + 0x2000) / 3);
    volume = car->engineVolume * car->scale / ONE;
    if (car->topSpeed / 2 > speed)
    {
        volume = speed * volume / car->topSpeed + volume / 2;
    }
    pitch += g_46cfd0[car->model] << 7;
    car->enginePitch = pitch;
    if (car->engineSound >= 0)
    {
        sub_41d230(car->engineVoice, car->index, pitch);
        sub_41d250(car->engineVoice, car->index, &car->world, volume);
    }
}

// FUNCTION: 0x00410aa0
void sub_410aa0(car_t *car, s32 sound)
{
    if (car->engineSound >= 0)
    {
        sub_41d350(car->engineVoice, car->index);
    }
    if (sound >= 0)
    {
        car->engineVoice = sub_41d140(1, 0, car->index, 0, 0, &car->world);
        if (g_race.unk_108)
        {
            car->engineVolume = g_46de58[car->model] / 2;
        }
        else
        {
            car->engineVolume = g_46de58[car->model];
        }
    }
    car->engineSound = sound;
}

// FUNCTION: 0x00410b40
void sub_410b40(car_t *car)
{
    if (car->skidPlaying)
    {
        car->skidPlaying = 0;
        sub_41d350(car->skidVoice, car->index);
    }
}

// FUNCTION: 0x00410b70
void sub_410b70(car_t *car)
{
    if (car->unk_d8)
    {
        car->unk_d8 = 0;
        sub_41d350(car->spinVoice, car->index);
    }
}

// FUNCTION: 0x00410ba0
void sub_410ba0(s32 speed, car_t *car)
{
    if (g_race.unk_358)
    {
        car->unk_dc = (car->unk_dc + (speed >> 3)) & 0x3ff;
    }
}

// FUNCTION: 0x00410bc0
void sub_410bc0(void)
{
}

/* Dust, splashes and sounds of the surface under the car. */
// FUNCTION: 0x00410bd0
void sub_410bd0(car_t *car)
{
    s32 volume;

    switch (car->surface)
    {
    case 1:
        volume = car->groundSpeed / 187;
        if (car->unk_10c)
        {
            car->unk_10c->u.s.life = 2;
        }
        else if (car->unk_a0 && car->onGround && (!g_race.unk_e8 || car->index <= 0))
        {
            car->unk_10c = sub_44cf10(car->index);
        }
        if (!car->unk_d0)
        {
            if (car->onGround && (!g_race.unk_e8 || car->index <= 0))
            {
                sub_44d320(car->index);
                car->unk_d0 = 4;
            }
            if (car->surfaceSound != 1)
            {
                sub_410870(car);
                car->surfaceSound = 1;
                car->surfaceVoice = sub_41d140(0, 52, car->index, 0, volume, &car->world);
            }
            else
            {
                if (volume > 64)
                {
                    volume = 64;
                }
                sub_41d250(car->surfaceVoice, car->index, &car->world, volume << 7);
            }
        }
        break;
    case 3:
        if (!car->unk_d0 && car->onGround && (!g_race.unk_e8 || car->index <= 0))
        {
            sub_44d840(car);
            car->unk_d0 = 4;
        }
        volume = car->groundSpeed / 27;
        if (car->surfaceSound != 2)
        {
            sub_410870(car);
            car->surfaceSound = 2;
            car->surfaceVoice = sub_41d140(0, 50, car->index, 0, volume, &car->world);
        }
        else
        {
            sub_41d250(car->surfaceVoice, car->index, &car->world, volume << 7);
        }
        break;
    case 6:
        if ((car->model == 5 || car->model == 6 || car->model == 17 || car->model == 10)
            && car->onGround && (!g_race.unk_e8 || car->index <= 0) && !car->unk_d0)
        {
            sub_44cb50(car->index);
            car->unk_d0 = 4;
        }
        break;
    case 8:
        volume = car->groundSpeed / 32;
        if (volume > 127)
        {
            volume = 127;
        }
        if (car->surfaceSound != 4)
        {
            sub_410870(car);
            car->surfaceSound = 4;
            car->surfaceVoice = sub_41d140(0, 54, car->index, 0, volume, &car->world);
        }
        else
        {
            sub_41d250(car->surfaceVoice, car->index, &car->world, volume << 7);
        }
        break;
    case 10:
        if (!car->unk_d0 && car->groundSpeed > 1000 && car->onGround
            && (!g_race.unk_e8 || car->index <= 0) && car->unk_a0)
        {
            volume = car->groundSpeed / 40;
            if (volume > 100)
            {
                volume = 100;
            }
            sub_44c870(&car->world, car->sprite->unk_96, car->unk_d2, volume);
            car->unk_d2 += 700;
            car->unk_d0 = 4;
        }
        break;
    default:
        sub_410870(car);
        break;
    }
}

// FUNCTION: 0x00410f50
void sub_410f50(car_t *car, s32 excess)
{
    switch (car->surface)
    {
    case 0:
        if (!car->unk_254 && car->model != 5 && (!g_race.unk_e8 || car->index <= 0)
            && !car->unk_d0 && car->weapon != 5 && excess > 5000000)
        {
            if (car->unk_a0)
            {
                sub_44c870(&car->world, car->sprite->unk_96, car->unk_d2, 75);
                car->unk_d2 += 700;
                car->unk_d0 = 6;
                if (!car->skidPlaying)
                {
                    car->skidPlaying = 1;
                    car->skidVoice = sub_41d140(0, sub_409b00() % 6 + 24, car->index,
                                                sub_409b00() % 5, 30, &car->world);
                }
            }
            else if (g_game->mode == 4 && g_game->unk_6e == 1)
            {
                car->skidPlaying = 1;
            }
        }
        break;
    case 10:
        if (!car->unk_254 && car->model != 5 && (!g_race.unk_e8 || car->index <= 0))
        {
            if (car->unk_a0)
            {
                if (!car->skidPlaying)
                {
                    car->skidPlaying = 1;
                    car->skidVoice = sub_41d140(0, sub_409b00() % 6 + 24, car->index,
                                                sub_409b00() % 5, 40, &car->world);
                }
            }
            else if (g_game->mode == 4 && g_game->unk_6e == 1)
            {
                car->skidPlaying = 1;
            }
        }
        break;
    }
}

/* Move the cars, then the view. */
// FUNCTION: 0x00411140
void sub_411140(void)
{
    car_t *car;
    s32 i;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (!car->unk_14c && !car->state && !car->unk_148)
        {
            if (car->isComputer)
            {
                if (!g_race.unk_e8)
                {
                    sub_4447d0(car);
                }
            }
            else
            {
                sub_4112f0(car);
            }
        }
        else
        {
            car->speed = 0;
        }
    }
    if (g_race.unk_108)
    {
        car = &g_cars[0];
        g_race.unk_318.unk_0 = car->unk_192;
        g_race.unk_318.unk_2 = car->unk_196;
        g_race.unk_318.x = car->world.vx;
        g_race.unk_318.y = car->world.vy;
        g_race.unk_318.z = car->world.vz;
        g_race.unk_318.rotation.vx = car->rotation.vx;
        g_race.unk_318.rotation.vy = car->rotation.vy;
        g_race.unk_318.rotation.vz = car->rotation.vz;
        g_race.unk_318.speed = car->speed;
        g_race.unk_318.velocity.vx = car->velocity.vx;
        g_race.unk_318.velocity.vy = car->velocity.vy;
        g_race.unk_318.velocity.vz = car->velocity.vz;
        g_race.unk_318.unk_24 = car->unk_c4;
        g_race.unk_318.unk_28 = car->unk_b8;
        g_race.unk_318.unk_2c = sub_451180(car->index);
        g_race.unk_318.car = &g_cars[0];
        sub_4585e0(&g_race.unk_318);
        g_race.unk_36c = g_race.unk_318.unk_30;
    }
    if (g_race.unk_e4 != 1 || g_race.humanCount == g_race.unk_158)
    {
        sub_40e270();
    }
}

// FUNCTION: 0x004112c0
void sub_4112c0(void)
{
    sub_412850(&g_cars[0], &g_race.start, g_473518[0], g_473528[0]);
}

// FUNCTION: 0x004112e0
void sub_4112e0(void)
{
    g_race.unk_10c = 1;
}

/* Drive a player's car: read the buttons, then set its speed and heading. */
// FUNCTION: 0x004112f0
void sub_4112f0(car_t *car)
{
    s32 buttons, oldButtons, pressed;
    s32 ratio, idle, fire, oldFire, heading;
    s32 nearest, angle, distance;

    if (g_game->mode == 4)
    {
        if (car->index == g_592df8)
        {
            buttons = sub_451180(0);
        }
        else if (g_592a40[car->index].state >= 2)
        {
            buttons = 0;
        }
        else
        {
            buttons = g_592a40[car->index].input.buttons;
        }
    }
    else
    {
        buttons = sub_451180(car->index);
    }
    if (g_race.unk_108)
    {
        buttons &= g_race.unk_36c;
    }
    if (g_race.unk_e8)
    {
        if (!car->index)
        {
            sub_41dc80(buttons);
        }
        else
        {
            buttons = sub_41dd30();
        }
    }
    oldButtons = car->buttons;
    car->buttons = buttons;
    pressed = ~oldButtons & buttons;
    if (car->finished)
    {
        car->speed -= car->braking;
        if (car->speed < 0)
        {
            car->speed = 0;
        }
    }
    else if (buttons & 0x30)
    {
        if ((buttons & 0x10) && car->speed <= car->topSpeed)
        {
            /* The nearer to its top speed, the less the car accelerates. */
            ratio = (car->speed << 12) / car->topSpeed;
            ratio = ONE - ratio * ratio / ONE * ratio / ONE * ratio / ONE;
            car->speed += car->acceleration * ratio / ONE + 1;
            if (car->speed > car->topSpeed)
            {
                car->speed = car->topSpeed;
            }
        }
        if (buttons & 0x20)
        {
            car->speed -= car->braking;
            if (car->speed < car->minSpeed)
            {
                car->speed = car->minSpeed;
            }
        }
        car->idleSpeed = 0;
    }
    else
    {
        idle = car->idleSpeed;
        if (idle > car->topSpeed / 2)
        {
            idle = car->topSpeed / 2;
        }
        if (idle < car->minSpeed / 2)
        {
            idle = car->minSpeed / 2;
        }
        car->idleSpeed = idle;
        if (idle < car->speed)
        {
            if (idle + 16 > car->speed)
            {
                car->speed = idle;
            }
            else
            {
                car->speed -= 16;
            }
        }
        if (idle > car->speed)
        {
            if (idle - 32 < car->speed)
            {
                car->speed = idle;
            }
            else
            {
                car->speed += 32;
            }
        }
    }
    if (g_race.unk_358)
    {
        fire = (buttons & 0x40) >> 6;
        oldFire = (oldButtons & 0x40) >> 6;
        if (fire & ~oldFire)
        {
            sub_42cce0(car);
        }
        if ((oldFire ^ fire) & !fire)
        {
            sub_42ced0(car);
        }
        if ((pressed & 0x80) && car->onGround)
        {
            sub_411720(car);
        }
        if (car->speed > car->topSpeed)
        {
            car->speed -= 16;
        }
        if (!car->unk_d8)
        {
            heading = 0;
            if (buttons & 1)
            {
                heading = -car->turnRate;
            }
            else if (buttons & 2)
            {
                heading = car->turnRate;
            }
            car->turn = heading;
            heading += car->rotation.vz;
            if (!(buttons & 3))
            {
                /* Help the car to go straight along or across the sheet. */
                angle = heading + car->sheetAngle;
                nearest = (angle + 255) / 512 << 9;
                distance = abs(angle - nearest);
                if (distance < 130)
                {
                    if (distance < 64)
                    {
                        angle = nearest;
                    }
                    else if (angle < nearest)
                    {
                        angle += 64;
                    }
                    else if (angle > nearest)
                    {
                        angle -= 64;
                    }
                    heading = angle - car->sheetAngle;
                }
            }
            else if (abs(car->speed) < 400 && (!(buttons & 0x30) || car->finished))
            {
                car->speed = 400;
            }
        }
        else
        {
            car->turn = 0x100;
            car->rotation.vz += 0x100;
            heading = car->rotation.vz;
            sub_41d250(car->spinVoice, car->index, &car->world, 0x2300);
            if (!--car->unk_d8)
            {
                sub_41d350(car->spinVoice, car->index);
            }
        }
        heading += (s16)(car->unk_d6 / 64);
        car->unk_d6 = car->unk_d6 * 64 / 70;
        heading &= 0xfff;
        car->rotation.vz = heading;
        car->sprite->rotation.vz = heading;
    }
}

/* Jump */
// FUNCTION: 0x00411720
void sub_411720(car_t *car)
{
    soundEvent_t *event;

    if (g_race.unk_168)
    {
        car->velocity.vz -= 5200;
    }
    else
    {
        car->velocity.vz -= 2600;
    }
    sub_41d070(6, car->index, 0, 90, &car->world);
    if (g_game->mode == 4 && g_netActive)
    {
        event = (soundEvent_t *)g_58fcd4;
        event->car = car->index;
        event->sound = 6;
        event->volume = 90;
        sub_43a3f0(9);
    }
}

// FUNCTION: 0x00411790
void sub_411790(s32 car)
{
    sub_40e470(&g_cars[car]);
}

/* Give the players who had their engines at the right speed a quick start. */
// FUNCTION: 0x004117b0
void sub_4117b0(void)
{
    s32 i, low, high, speed;
    car_t *car;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (!car->isComputer)
        {
            low = car->acceleration * 42;
            high = car->acceleration * 48;
            if (car->speed >= low && car->speed <= high)
            {
                if (g_race.track == 7 || (g_race.track >= 14 && g_race.track <= 15))
                {
                    car->speed = car->topSpeed * 2;
                }
                else
                {
                    car->speed = car->topSpeed * 4 / 3;
                }
                sub_41d070(4, car->index, -3, 128, &car->world);
                if (!g_race.unk_e4 && (!g_race.unk_e8 || !car->index))
                {
                    sub_427790(car);
                }
            }
            else if (car->speed > high)
            {
                car->unk_1fc = 0;
                car->unk_1fe = 15;
                sub_426ae0(50, sub_411790, car->index);
            }
        }
        else
        {
            speed = car->acceleration * 42;
            if (speed > car->unk_234)
            {
                speed = car->unk_234;
            }
            car->speed = speed;
        }
    }
}

/* Find the highest ground below a point. The z axis points down. */
// FUNCTION: 0x004118e0
s32 sub_4118e0(VECTOR *position, groundHit_t *contact)
{
    sheet_t *sheet;
    tile_t *tile;
    roadTile_t *road;
    s32 best = 1000000;
    s32 height, column, row, index;
    s16 surface;
    u16 reach;

    contact->surface = 1;
    contact->sheet = 0;
    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
    {
        if (!sheet->hasRoad)
        {
            continue;
        }
        if (!sheet->rotation.vx && !sheet->rotation.vy)
        {
            height = sheet->position.vz;
            if (sheet->uneven)
            {
                reach = g_race.unk_3bc;
            }
            else
            {
                reach = g_race.unk_374;
            }
            if (position->vz - reach < height && height < best)
            {
                g_47b798.vx = position->vx - sheet->position.vx;
                g_47b798.vy = position->vy - sheet->position.vy;
                g_47b798.vz = position->vz - sheet->position.vz;
                SetTransMatrix(&g_4734f8);
                SetRotMatrix(&sheet->unk_38);
                sub_4491c0(&g_47b798, &g_5445a0, &g_47b720);
                if (g_47b720.vx >= 0 && g_47b720.vy >= 0)
                {
                    column = g_47b720.vx / sheet->tileWidth;
                    row = g_47b720.vy / sheet->tileHeight;
                    if (column < sheet->visibleColumns && row < sheet->visibleRows)
                    {
                        index = column * sheet->rows + row;
                        tile = &sheet->tiles[index];
                        road = &sheet->road[index];
                        g_47b6a8.vx = g_47b720.vx - column * sheet->tileWidth;
                        g_47b6a8.vy = g_47b720.vy - row * sheet->tileHeight;
                        surface = g_surfaceMaps[road->surfaceMap]
                            [g_47b6a8.vx * 8 / sheet->tileWidth]
                            [g_47b6a8.vy * 8 / sheet->tileHeight];
                        if (surface != 8)
                        {
                            best = height;
                            contact->x = g_47b720.vx;
                            contact->y = g_47b720.vy;
                            contact->tileX = g_47b6a8.vx;
                            contact->tileY = g_47b6a8.vy;
                            contact->z = height;
                            contact->sheet = sheet;
                            contact->tile = tile;
                            contact->surface = surface;
                            contact->road = road;
                            if (sheet->uneven)
                            {
                                sub_411d40(contact, column, row);
                            }
                            else
                            {
                                contact->unk_8 = 0;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            sub_456320(sheet, position->vz + 0x400);
            g_47b798.vx = position->vx - sheet->position.vx;
            g_47b798.vy = position->vy - sheet->position.vy;
            height = sheet->position.vz
                + (sheet->unk_8c * g_47b798.vy / ONE - sheet->unk_88 * g_47b798.vx / ONE);
            if (position->vz - g_race.unk_374 < height && height < best)
            {
                g_47b798.vz = height - sheet->position.vz;
                SetTransMatrix(&g_4734f8);
                SetRotMatrix(&sheet->unk_38);
                sub_4491c0(&g_47b798, &g_5445a0, &g_47b720);
                if (g_47b720.vx >= 0 && g_47b720.vy >= 0)
                {
                    column = g_47b720.vx / sheet->tileWidth;
                    row = g_47b720.vy / sheet->tileHeight;
                    if (column < sheet->visibleColumns && row < sheet->visibleRows)
                    {
                        index = column * sheet->rows + row;
                        tile = &sheet->tiles[index];
                        road = &sheet->road[index];
                        g_47b6a8.vx = g_47b720.vx - column * sheet->tileWidth;
                        g_47b6a8.vy = g_47b720.vy - row * sheet->tileHeight;
                        surface = g_surfaceMaps[road->surfaceMap]
                            [g_47b6a8.vx * 8 / sheet->tileWidth]
                            [g_47b6a8.vy * 8 / sheet->tileHeight];
                        if (surface != 8)
                        {
                            best = height;
                            contact->z = height;
                            contact->x = g_47b720.vx;
                            contact->y = g_47b720.vy;
                            contact->unk_8 = 0;
                            contact->tileX = g_47b6a8.vx;
                            contact->tileY = g_47b6a8.vy;
                            contact->sheet = sheet;
                            contact->surface = surface;
                            contact->tile = tile;
                            contact->road = road;
                        }
                    }
                }
            }
        }
    }
    return contact->z;
}

/* Add the shape of a tile with corners of different heights. */
// FUNCTION: 0x00411d40
void sub_411d40(groundHit_t *contact, s32 column, s32 row)
{
    sheet_t *sheet = contact->sheet;
    s32 x = contact->tileX;
    tile_t *tile = contact->tile;
    s32 angle = sheet->rotation.vz;
    s32 width = sheet->tileWidth;
    s32 height, base;

    if (contact->tileY + x < width)
    {
        height = tile->height + Tan(-tile->angleX0) * x / ONE;
        height += Tan(tile->angleY0) * contact->tileY / ONE;
        contact->slopeX = (Cos(angle) * tile->angleY0 - Sin(angle) * tile->angleX0) / ONE;
        contact->slopeY = (Cos(angle) * tile->angleX0 - Sin(angle) * tile->angleY0) / ONE;
        contact->triangle = 1;
    }
    else
    {
        base = sheet->tiles[(column + 1) * sheet->rows + row + 1].height;
        height = Tan(-tile->angleX1) * (x - width) / ONE + base;
        height += Tan(tile->angleY1) * (contact->tileY - sheet->tileHeight) / ONE;
        contact->slopeX = (Cos(angle) * tile->angleY1 - Sin(angle) * tile->angleX1) / ONE;
        contact->slopeY = (Cos(angle) * tile->angleX1 - Sin(angle) * tile->angleY1) / ONE;
        contact->triangle = 0;
    }
    contact->unk_8 = height;
    contact->z += height;
}

// FUNCTION: 0x00411f20
s32 sub_411f20(car_t *car, car_t *other)
{
    s32 x, y, distance;

    if (other->sheet != car->sheet)
    {
        return 0x80000000;
    }
    if (car->state || other->state || car->unk_150 || other->unk_150)
    {
        return 0x80000000;
    }
    if (car->unk_148 || other->unk_148)
    {
        return 0x80000000;
    }
    if (abs(other->z - car->z) > 5000)
    {
        return 0x80000000;
    }
    x = (other->x - car->x) >> 8;
    y = (other->y - car->y) >> 8;
    distance = sub_40dfe0(x, y, 0);
    if (distance < 60)
    {
        if (other->weapon == 5 && car->weapon != 5)
        {
            sub_43d250(car, 2, 19);
            return distance;
        }
        if (car->weapon == 5 && other->weapon != 5)
        {
            sub_43d250(other, 2, 19);
            return distance;
        }
        sub_4120c0(car, other, ArcTan(x, y), 62 - distance);
        car->collided = 1;
        other->collided = 1;
        if (car->weapon == 6)
        {
            sub_42e400(car);
        }
        if (other->weapon == 6)
        {
            sub_42e400(other);
        }
    }
    return distance;
}

/* Two cars have hit each other: swap some of their speed and push them apart. */
// FUNCTION: 0x004120c0
void sub_4120c0(car_t *car, car_t *other, s32 angle, s32 overlap)
{
    s32 speedX = abs(other->velocity.vx - car->velocity.vx);
    s32 speedY = abs(other->velocity.vy - car->velocity.vy);
    s16 sound;
    s32 volume;
    soundEvent_t *event;

    car->newVelocity.vx -= (Cos(angle) >> 6) * speedX >> 6;
    car->newVelocity.vy -= (Sin(angle) >> 6) * speedY >> 6;
    other->newVelocity.vx += (Cos(angle) >> 6) * speedX >> 6;
    other->newVelocity.vy += (Sin(angle) >> 6) * speedY >> 6;
    car->newX -= Cos(angle) * overlap * 150 >> 12;
    car->newY -= Sin(angle) * overlap * 150 >> 12;
    other->newX += Cos(angle) * overlap * 150 >> 12;
    other->newY += Sin(angle) * overlap * 150 >> 12;
    volume = ((speedX + speedY) >> 5) + 20;
    sound = sub_409b00() % 6 + 10;
    sub_41d070(sound, car->index, sub_409b00() % 3, volume, &car->world);
    if (g_game->mode == 4 && g_netActive)
    {
        event = (soundEvent_t *)g_58fcd4;
        event->car = car->index;
        event->sound = sound;
        event->volume = volume;
        sub_43a3f0(9);
    }
    car->unk_de = 0;
    other->unk_de = 0;
}

/* Is this progress value too far ahead? Taking too short a cut costs the car a respawn. */
// FUNCTION: 0x00412270
s32 sub_412270(car_t *car, u16 progress)
{
    s32 cheated = 0;
    s32 next;
    progressRange_t *checkpoint;

    if (car->state)
    {
        return 0;
    }
    next = car->checkpoint;
    if (next < 0)
    {
        car->checkpoint = sub_412900(progress);
        return 0;
    }
    checkpoint = &g_5207e0[next];
    if (checkpoint->first <= progress)
    {
        if (checkpoint->last >= progress)
        {
            car->checkpoint++;
        }
        else
        {
            cheated = 1;
            car->checkpoint = -1;
            sub_43d250(car, 2, 40);
        }
    }
    return cheated;
}

/* Change between the boat and the car when the ground asks for it. */
// FUNCTION: 0x00412300
void sub_412300(car_t *car, s32 surface)
{
    if (car->model == 5 || car->model == 17)
    {
        return;
    }
    if (surface != 6)
    {
        if (car->model == 6 || car->model == 10)
        {
            sub_4132b0(car);
        }
    }
    else if (car->model != 6 && car->model != 10)
    {
        sub_4132b0(car);
    }
}

/* Put the car back on the track. */
// FUNCTION: 0x00412340
void sub_412340(car_t *car)
{
    sub_412850(car, &car->lastTile, 0, 0);
    if (car->lap != car->respawnLap)
    {
        car->lap = car->respawnLap;
        if (g_game->mode == 4)
        {
            if (car->index == g_592df8)
            {
                sub_41fcd0(car->lap);
            }
        }
        else if (!car->isComputer)
        {
            sub_41fcd0(car->lap);
        }
    }
    sub_444d40(car);
    sub_412300(car, car->surface);
    car->progress = car->lastTile.road->progress;
}

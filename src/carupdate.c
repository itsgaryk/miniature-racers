/* carupdate.c -- surfaces, bumps and magnets that act on a car, and paths over the map */

#include <stdlib.h>
#include <string.h>
#include "carphys.h"
#include "carupdate.h"
#include "draw2d.h"
#include "game.h"
#include "gamemath.h"
#include "netname.h"
#include "racesetup.h"
#include "sndevent.h"
#include "sound.h"
#include "stats.h"
#include "weapon.h"
#include "netgame.h"
#include "powerup.h"

// GLOBAL: 0x00471d68
u8 g_471d68[5][16] =
{
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
    { 4, 3, 2, 1, 0, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5 },
    { 8, 7, 6, 5, 4, 3, 2, 1, 0, 15, 14, 13, 12, 11, 10, 9 },
    { 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 15, 14, 13 },
    { 0, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 }
};
// GLOBAL: 0x004735b8
magnet_t g_4735b8[5] =
{
    { { 4276, 1081, 0 }, 3584, 0, 31 },
    { { 2156, 7389, 0 }, 3072, 1, 32 },
    { { 3314, 6827, 0 }, 1024, 2, 32 },
    { { 4396, 7373, 0 }, 3072, 3, 32 },
    { { 5855, 7421, 0 }, 3584, 4, 32 }
};

// GLOBAL: 0x00519248
mapRace_t g_519248[10];

// FUNCTION: 0x00444720
void sub_444720(void)
{
    g_race.roadTilesUsed = 0;
}

// FUNCTION: 0x00444730
roadTile_t *sub_444730(s32 columns, s32 rows)
{
    roadTile_t *road;
    s32         column, row;

    road = &g_roadTiles[g_race.roadTilesUsed];
    g_race.roadTilesUsed += rows * columns;
    if (g_race.roadTilesUsed > SHEET_TILES)
    {
        exit(1);
    }
    for (row = 0; row < rows; row++)
    {
        for (column = 0; column < columns; column++)
        {
            road[column * rows + row].directionMap = 0;
            road[column * rows + row].ground = 0;
            road[column * rows + row].unk_7 = 0;
            road[column * rows + row].rotation = 0;
            road[column * rows + row].surfaceMap = 0;
            road[column * rows + row].progress = 0;
            road[column * rows + row].respawn = 0;
        }
    }
    return road;
}

// FUNCTION: 0x004447d0
void sub_4447d0(car_t *car)
{
    groundHit_t *ground;
    s32          heading, rotation, turn, speed, grip;

    if (g_race.unk_358)
    {
        ground = &car->ground;
        heading = (u16)car->unk_196;
        if (car->unk_192 == 26)
        {
            if (g_516838)
            {
                if (g_race.track == 13)
                {
                    heading = 8;
                }
            }
            else
            {
                car->speed -= car->braking;
                speed = car->topSpeed / 4;
                if (car->speed < speed)
                {
                    car->speed = speed;
                }
                car->speed = speed;         /* BUG: makes the test above pointless */
            }
        }
        if (car->unk_d8 == 0)
        {
            rotation = car->rotation.vz & 4095;
            heading = (heading << 8) - car->sheet->rotation.vz;
            turn = ((rotation - heading + 2048) & 4095) - 2048;
            if (abs(turn) < car->turnRate)
            {
                car->turn = -turn;
                rotation = heading;
            }
            else if (turn > 0)
            {
                rotation -= car->turnRate;
                car->turn = -car->turnRate;
            }
            else if (turn < 0)
            {
                rotation += car->turn;    /* BUG: the turn of the previous frame */
                car->turn = car->turnRate;
            }
            rotation += (s16)(car->unk_d6 / 64);
            car->unk_d6 = car->unk_d6 * 64 / 70;
            rotation &= 4095;
            car->rotation.vz = rotation;
        }
        else
        {
            car->rotation.vz += 256;
            car->turn = 256;
            sub_41d250(car->spinVoice, car->index, &car->world, 8960);
            car->unk_d8--;
            if (car->unk_d8 == 0)
            {
                sub_41d350(car->spinVoice, car->index);
            }
        }
        if (car->finished)
        {
            car->speed -= car->braking;
            if (car->speed < 0)
            {
                car->speed = 0;
            }
        }
        else
        {
            switch (ground->road->ground)
            {
            default:
                car->speed += car->acceleration;
                if (car->speed > car->topSpeed)
                {
                    car->speed = car->topSpeed;
                }
                break;
            case 1:
            case 11:
                if (car->unk_1fc > 250)
                {
                    grip = car->unk_1fc;
                }
                else
                {
                    grip = 250;
                }
                speed = grip * 7 * 512 / (Sin((s16)(car->turnRate / 2)) * 2);
                if (speed < car->topSpeed && car->speed > speed)
                {
                    car->speed = speed;
                }
                else
                {
                    car->speed += car->acceleration;
                    if (car->speed > car->topSpeed)
                    {
                        car->speed = car->topSpeed;
                    }
                }
                break;
            case 2:
                car->speed += car->unk_238;
                if (car->speed > car->unk_234)
                {
                    car->speed = car->unk_234;
                }
                break;
            case 4:
            case 10:
            case 12:
                speed = car->turnRate * 60;
                if (car->unk_1fc > 250)
                {
                    grip = car->unk_1fc;
                }
                else
                {
                    grip = 250;
                }
                turn = grip * 7 * 512 / (Sin((s16)(car->turnRate / 2)) * 2);
                if (speed > turn)
                {
                    speed = turn;
                }
                if (speed < car->topSpeed && car->speed > speed)
                {
                    car->speed = speed;
                }
                else
                {
                    car->speed += car->acceleration;
                    if (car->speed > car->topSpeed)
                    {
                        car->speed = car->topSpeed;
                    }
                }
                break;
            }
        }
        sub_42ce30(car);
    }
}

// FUNCTION: 0x00444b70
void sub_444b70(car_t *car)
{
    groundHit_t *ground = &car->ground;
    sheet_t     *sheet = ground->sheet;
    roadTile_t  *road = ground->road;
    s32          x, y;

    x = ground->tileX * 8 / sheet->tileWidth;
    y = ground->tileY * 8 / sheet->tileHeight;
    car->unk_196 = g_471d68[road->rotation][g_directionMaps[road->directionMap][x][y]];
}

// FUNCTION: 0x00444be0
u16 sub_444be0(car_t *car)
{
    return car->unk_192 = car->ground.surface;
}

// FUNCTION: 0x00444bf0
void sub_444bf0(void)
{
    sheet_t *sheet;
    s32      column, row, i;
    u16      progress;

    g_race.unk_1ac = 0;
    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
    {
        if (sheet->hasRoad)
        {
            for (row = 0; row < sheet->rows; row++)
            {
                for (column = 0; column < sheet->columns; column++)
                {
                    progress = sheet->road[column * sheet->rows + row].progress;
                    if (sheet->road[column * sheet->rows + row].ground != 8 && progress == 1)
                    {
                        g_race.start.sheet = sheet;
                        g_race.start.column = column;
                        g_race.start.row = row;
                        g_race.start.road = &sheet->road[column * sheet->rows + row];
                        for (i = 0; i < g_race.carCount; i++)
                        {
                            g_cars[i].ground.road = g_race.start.road;
                        }
                    }
                    if (g_race.unk_1ac < progress)
                    {
                        g_race.unk_1ac = progress;
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00444cf0
void sub_444cf0(car_t *car, s32 force)
{
    s32 speed;

    speed = car->groundSpeed;
    if (speed > 1000)
    {
        car->unk_b4 = 1;
        car->velocity.vz += force * speed / (-2560 - speed);
        sub_41d070(7, car->index, 0, 60, &car->world);
    }
}

// FUNCTION: 0x00444d40
void sub_444d40(car_t *car)
{
    u16 surface;
    s32 grip, unk_1fe, speed, angle;

    car->unk_194 = car->unk_192;
    surface = sub_444be0(car);
    if (car->unk_ca)
    {
        car->unk_ca--;
    }
    car->unk_9c = 0;
    car->unk_ac = 0;
    car->unk_b4 = 0;
    grip = car->unk_1fc * car->unk_1fc;
    car->gripSquared = grip;
    unk_1fe = car->unk_1fe;
    car->unk_22c = unk_1fe;
    car->surface = car->sheet->unk_c8;
    if (car->onGround)
    {
        car->maxFall = 110000;
    }
    switch (surface)
    {
    case 1:
        sub_4458f0(car);
        break;
    case 2:
        if (car->onGround)
        {
            car->surface = 1;
            car->gripSquared = grip / 8;
            car->unk_22c = unk_1fe / 4;
        }
        break;
    case 3:
    case 17:
        if (car->onGround)
        {
            if (car->unk_194 != surface)
            {
                sub_41d070(5, car->index, 0, 128, &car->world);
            }
            car->surface = 2;
            sub_4456c0(car, &car->velocity, 600, 1000);
            if (car->speed > 600)
            {
                car->speed = 600;
            }
        }
        break;
    case 4:
        if (car->onGround)
        {
            car->surface = 3;
            sub_4456c0(car, &car->velocity, 3000, 1000);
        }
        break;
    case 5:
        if (car->onGround)
        {
            car->surface = 4;
        }
        break;
    case 6:
        if (car->onGround)
        {
            sub_4456c0(car, &car->velocity, 2000, 90);
            car->surface = 8;
        }
        break;
    case 7:
        if (car->onGround)
        {
            car->surface = 6;
        }
        break;
    case 9:
        car->unk_ac = 1;
        if (car->onGround)
        {
            car->surface = 5;
        }
        break;
    case 10:
        if (car->onGround)
        {
            car->surface = 6;
        }
        sub_4456c0(car, &car->velocity, 1000, 400);
        break;
    case 11:
        speed = car->groundSpeed;
        if (speed > 2000)
        {
            if (car->unk_194 != 11)
            {
                sub_41d070(4, car->index, 0, 128, &car->world);
            }
            speed += 700;
            if (speed > 15000)
            {
                speed = 15000;
            }
            angle = car->velocityAngle;
            car->velocity.vx = Cos(angle) * speed / 4096;
            car->velocity.vy = Sin(angle) * speed / 4096;
            if (speed > car->topSpeed)
            {
                car->speed = car->topSpeed;
            }
            else
            {
                car->speed = speed;
            }
        }
        break;
    case 12:
        car->unk_ac = 1;
        car->surface = car->sheet->unk_c8;
        break;
    case 13:
        if (car->onGround)
        {
            car->surface = 7;
        }
        break;
    case 14:
        if (car->onGround && !car->unk_154 && car->state == 0)
        {
            if (g_race.track / 10 == 2)
            {
                sub_43d250(car, 1, 50);
            }
            else
            {
                sub_43d250(car, 1, 0);
            }
        }
        break;
    case 15:
        car->unk_ac = 1;
        if (car->onGround)
        {
            car->maxFall = 25000;
            car->surface = 9;
        }
        break;
    case 16:
        if (car->state == 0)
        {
            speed = car->groundSpeed;
            if (speed > 5)
            {
                speed += 300;
                if (speed > 5000)
                {
                    speed = 5000;
                }
                angle = car->velocityAngle;
                car->velocity.vx = Cos(angle) * speed / 4096;
                car->velocity.vy = Sin(angle) * speed / 4096;
                if (speed > car->topSpeed)
                {
                    car->speed = car->topSpeed;
                }
                else
                {
                    car->speed = speed;
                }
            }
            if (!car->unk_b0)
            {
                sub_426f30(car);
            }
        }
        break;
    case 18:
        if (car->onGround)
        {
            car->surface = 4;
        }
        break;
    case 19:
        if (car->onGround && (!g_race.unk_e8 || car->index <= 0))
        {
            if (car->weapon != 5)
            {
                sub_42f7d0(car);
                sub_42cf10(car);
                sub_42e1e0(car);
                car->weaponState.shield.unk_8 = 0;
                car->weaponState.ammo = 90;
            }
            car->surface = 1;
        }
        break;
    case 20:
        if (car->onGround && (!g_race.unk_e8 || car->index <= 0))
        {
            if (car->weapon != 6)
            {
                sub_42f7d0(car);
                sub_42cf10(car);
                sub_42e370(car);
                car->weaponState.ammo = 240;
            }
            car->surface = 1;
        }
        break;
    case 22:
        if (car->onGround)
        {
            sub_444cf0(car, 4000);
        }
        break;
    case 23:
        if (car->onGround)
        {
            sub_4456c0(car, &car->velocity, 2000, 1000);
        }
        break;
    case 24:
        if (!car->onGround && car->world.vz < -100 && car->scale > 2400 && !car->unk_a8
            && car->state == 0 && g_race.unk_358 && !car->unk_154)
        {
            sub_45dca0(car, 6);
        }
        break;
    case 25:
        if (!car->unk_154 && car->state == 0)
        {
            sub_45dca0(car, 5);
        }
        break;
    case 26:
        car->unk_ac = 1;
        if (car->onGround)
        {
            car->velocity.vz = 0;
        }
        break;
    case 27:
        if (car->onGround && !car->unk_154)
        {
            sub_45dca0(car, 7);
        }
        break;
    case 28:
    case 29:
        sub_445620(car, 100);
        car->gripSquared = car->gripSquared / 8;
        car->unk_22c = car->unk_22c / 4;
        sub_4456c0(car, &car->velocity, 2000, 1000);
        break;
    case 30:
        if (car->onGround && !car->unk_154 && g_race.unk_358)
        {
            sub_45dca0(car, 8);
        }
        break;
    case 31:
        if (!car->unk_154)
        {
            sub_45dca0(car, 9);
        }
        break;
    case 32:
        sub_445ae0(car);
        break;
    case 33:
        if (!car->unk_154)
        {
            sub_45dca0(car, 10);
        }
        break;
    case 34:
        car->unk_ac = 1;
        car->surface = 6;
        break;
    case 35:
        if (car->onGround)
        {
            car->surface = 10;
        }
        break;
    case 36:
        if (car->onGround)
        {
            sub_444cf0(car, 8000);
        }
        break;
    case 37:
        if (car->onGround && !car->unk_154)
        {
            sub_45dca0(car, 13);
        }
        break;
    case 38:
        if (car->onGround)
        {
            sub_444cf0(car, 7200);
        }
        break;
    case 39:
        car->surface = 6;
        break;
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
        if (car->onGround && !car->unk_a8 && !car->unk_154)
        {
            if (surface == 44)
            {
                sub_45dca0(car, 14);
            }
            else
            {
                sub_45dca0(car, surface - 40);
            }
        }
        break;
    case 45:
        if (car->onGround)
        {
            car->surface = 4;  /* BUG: replaced below */
        }
        car->unk_ac = 1;
        car->surface = car->sheet->unk_c8;
        break;
    case 46:
        if (car->isComputer && car->onGround)
        {
            sub_411720(car);
            car->unk_b4 = 1;
        }
        break;
    }
    switch (car->ground.road->ground)
    {
    case 7:
        if (!car->unk_154 && car->state == 0)
        {
            sub_43d250(car, 1, 0);
        }
        break;
    }
}

// FUNCTION: 0x00445620
void sub_445620(car_t *car, s32 distance)
{
    s32 angle;

    angle = ((u16)car->unk_196 << 8) - car->sheet->rotation.vz;
    if (car->speed > 400)
    {
        car->speed -= 10;
    }
    car->velocity.vx += Sin(angle) * distance / 4096;
    car->velocity.vy -= Cos(angle) * distance / 4096;
    car->x += Sin(angle) * distance >> 10;
    car->y -= Cos(angle) * distance >> 10;
}

// FUNCTION: 0x004456c0
void sub_4456c0(car_t *car, SVECTOR *velocity, s32 maxSpeed, s32 slowdown)
{
    s32 speed, angle;

    speed = car->groundSpeed;
    if (speed > maxSpeed)
    {
        speed -= slowdown;
        if (speed < maxSpeed)
        {
            speed = maxSpeed;
        }
        angle = 1024 - car->velocityAngle;
        velocity->vx = Sin(angle) * speed / 4296;
        velocity->vy = Cos(angle) * speed / 4296;
    }
    else
    {
        speed = maxSpeed;
    }
    if (car->speed > speed)
    {
        car->speed = speed;
    }
}

// FUNCTION: 0x00445740
s32 sub_445740(s32 x, s32 y)
{
    return SquareRoot(x * x / 256 + y * y / 256);
}

// FUNCTION: 0x00445770
s32 sub_445770(car_t *car, s32 across, s32 down)
{
    groundHit_t *ground = &car->ground;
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

// FUNCTION: 0x004458f0
void sub_4458f0(car_t *car)
{
    groundHit_t hit;
    s32         across, down;
    s16         angle;

    angle = (car->sheet->rotation.vz + 512) & 3072;
    if (car->velocity.vx > 0)
    {
        across = sub_445770(car, Cos(angle + 2048) >> 12, -Sin(angle) >> 12);
    }
    else
    {
        across = sub_445770(car, Cos(angle) >> 12, Sin(angle) >> 12);
    }
    if (car->velocity.vy > 0)
    {
        down = sub_445770(car, Sin(angle) >> 12, Cos(angle + 2048) >> 12);
    }
    else
    {
        down = sub_445770(car, -Sin(angle) >> 12, Cos(angle) >> 12);
    }
    if (across && !down)
    {
        car->velocity.vy = -(car->velocity.vy * 3200) / 4096;
        car->y = car->lastY;
    }
    else if (down && !across)
    {
        car->velocity.vx = -(car->velocity.vx * 3200) / 4096;
        car->x = car->lastX;
    }
    else
    {
        car->velocity.vx = -(car->velocity.vx * 3200) / 4096;
        car->velocity.vy = -(car->velocity.vy * 3200) / 4096;
        car->x = car->lastX;
        car->y = car->lastY;
    }
    car->world.vx = car->x >> 8;
    car->world.vy = car->y >> 8;
    car->world.vz = car->z >> 8;
    sub_4118e0(&car->world, &car->ground);
    if (hit.surface == 1)               /* BUG: hit is never set. It means car->ground. */
    {
        car->unk_ca += 2;
        if (car->unk_ca > 20)
        {
            sub_43d250(car, 1, 40);
        }
    }
    if (car->isComputer)
    {
        sub_445c50(car);
    }
    if (car->unk_c8 == 0)
    {
        sub_41d070(70, car->index, 0, car->groundSpeed / 16, &car->world);
        car->unk_c8 = 20;
    }
}

// FUNCTION: 0x00445ae0
void sub_445ae0(car_t *car)
{
    s32 angle, across, down;

    if (g_race.unk_358)
    {
        sub_444b70(car);
        angle = (((u16)car->unk_196 - 4) << 8) - car->sheet->rotation.vz;
        car->x += Cos(angle) >> 4;
        car->y += Sin(angle) >> 4;
        angle = (car->velocityAngle - angle) & 4095;
        if (angle > 1024 && angle < 3072)
        {
            if (car->velocity.vx > 0)
            {
                across = sub_445770(car, -1, 0);
            }
            else
            {
                across = sub_445770(car, 1, 0);
            }
            if (car->velocity.vy > 0)
            {
                down = sub_445770(car, 0, -1);
            }
            else
            {
                down = sub_445770(car, 0, 1);
            }
            if (across && !down)
            {
                car->velocity.vy = -car->velocity.vy;
            }
            else if (down && !across)
            {
                car->velocity.vx = -car->velocity.vx;
            }
            else
            {
                car->velocity.vx = -car->velocity.vx;
                car->velocity.vy = -car->velocity.vy;
            }
            car->x = car->lastX;
            car->y = car->lastY;
            car->z = car->lastZ;
            car->unk_ca += 2;
            if (car->unk_ca > 20)
            {
                sub_43d250(car, 1, 40);
            }
            if (car->isComputer)
            {
                sub_445c50(car);
            }
            if (car->unk_c8 == 0)
            {
                sub_41d070(70, car->index, 0, car->groundSpeed / 16, &car->world);
                car->unk_c8 = 20;
            }
        }
    }
}

// FUNCTION: 0x00445c50
void sub_445c50(car_t *car)
{
    if (car->unk_142)
    {
        car->unk_144++;
        if (car->unk_144 == 16)
        {
            sub_43d250(car, 1, 40);
        }
    }
    else
    {
        car->unk_144 = 0;
    }
    car->unk_142 = 20;
}

// FUNCTION: 0x00445ca0
void sub_445ca0(car_t *car)
{
    if (car->unk_142)
    {
        car->unk_142--;
    }
}

// FUNCTION: 0x00445cc0
s16 sub_445cc0(u8 square)
{
    if (square == '+')
    {
        return 0;
    }
    if (square >= 'A' && square <= 'Z')
    {
        return square - 'A' + 1;
    }
    if (square >= 'a' && square <= 'z')
    {
        return square - 'a' + 22;
    }
    if (square >= '0' && square <= '9')
    {
        return square - '0' + 28;
    }
    return -1;
}

// FUNCTION: 0x00445d20
void sub_445d20(s32 *column, s32 *row, u16 heading, s32 forward)
{
    switch (heading & MAP_HEADING)
    {
    case MAP_UP:
        *row += forward ? -1 : 1;
        break;
    case MAP_DOWN:
        *row += forward ? 1 : -1;
        break;
    case MAP_RIGHT:
        *column += forward ? 1 : -1;
        break;
    case MAP_LEFT:
        *column += forward ? -1 : 1;
        break;
    }
}

// FUNCTION: 0x00445db0
void sub_445db0(s32 column, s32 row, mapRace_t *race)
{
    u16 *path = race->path;
    u16  heading = MAP_UP;

    race->unk_0[0] = column;
    race->unk_0[1] = row;
    race->squares = 0;
    while (1)
    {
        heading = sub_445e80(column, row, heading);
        if (race->squares != 0 && (heading & 15))
        {
            if (!g_game->unk_b7 || g_472438[row * MAP_COLUMNS + column] == '1')
            {
                break;
            }
            heading &= MAP_HEADING;
        }
        *path++ = heading;
        race->squares++;
        sub_445d20(&column, &row, heading, 1);
    }
    *path = heading;
    race->unk_0[2] = column;
    race->unk_0[3] = row;
    race->track = g_472438[row * MAP_COLUMNS + column];
}

// FUNCTION: 0x00445e80
u16 sub_445e80(s32 column, s32 row, u16 heading)
{
    heading &= MAP_HEADING;
    switch (g_472438[row * MAP_COLUMNS + column])
    {
    default:
        return heading;
    case '!':
        return MAP_DOWN;
    case '#':
    case '*':
    case '^':
    case '~':
        return MAP_UP;
    case '+':
        return 8;
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
        return MAP_UP | 1;
    case '<':
        return MAP_LEFT;
    case '>':
        return MAP_RIGHT;
    case 'A':
    case 'B':
    case 'C':
    case 'D':
    case 'E':
    case 'F':
    case 'G':
    case 'H':
    case 'I':
    case 'J':
    case 'K':
    case 'L':
    case 'M':
    case 'N':
    case 'O':
    case 'P':
    case 'Q':
    case 'R':
    case 'S':
    case 'T':
    case 'U':
    case 'V':
    case 'W':
    case 'X':
    case 'Y':
    case 'Z':
        return MAP_UP | 2;
    case 'a':
        return MAP_LEFT | 4;
    case 'b':
    case 'c':
    case 'd':
    case 'e':
    case 'f':
        return MAP_UP | 4;
    case 0xb4:                              /* the lines of the DOS character set */
        return heading == MAP_UP ? MAP_UP : MAP_DOWN;
    case 0xbf:
        return heading == MAP_RIGHT ? MAP_DOWN : MAP_LEFT;
    case 0xc0:
        return heading == MAP_LEFT ? MAP_UP : MAP_RIGHT;
    case 0xd7:
        return (heading == MAP_RIGHT ? MAP_RIGHT : MAP_LEFT) | 16;
    case 0xd8:
        return (heading == MAP_UP ? MAP_UP : MAP_DOWN) | 16;
    case 0xd9:
        return heading == MAP_RIGHT ? MAP_UP : MAP_LEFT;
    case 0xda:
        return heading == MAP_LEFT ? MAP_DOWN : MAP_RIGHT;
    }
}

// FUNCTION: 0x004460d0
void sub_4460d0(s32 column, s32 row)
{
    g_519b08 = 1;
    g_519248[0].squares = 0;
    g_519248[0].unk_0[0] = column;
    g_519248[0].unk_0[1] = row;
    sub_446100(column, row, MAP_UP, g_519248);
}

// FUNCTION: 0x00446100
void sub_446100(s32 column, s32 row, u16 heading, mapRace_t *race)
{
    u16        square, squares, branches;
    mapRace_t *branch;

    square = sub_446390(column, row, heading);
    squares = race->squares;
    if (squares != 0 && (square & 15))
    {
        race->path[race->squares] = square;
        race->unk_0[2] = column;
        race->unk_0[3] = row;
        race->track = g_472438[row * MAP_COLUMNS + column];
        return;
    }
    branches = 0;
    if (square & MAP_LEFT)
    {
        memcpy(&g_519248[g_519b08], race, sizeof(mapRace_t));
        if (branches++)
        {
            branch = &g_519248[g_519b08++];
        }
        else
        {
            branch = race;
        }
        branch->squares = squares;
        branch->path[branch->squares++] = (square & 0xfff) | MAP_LEFT;
        sub_446100(column - 1, row, MAP_LEFT, branch);
    }
    if (square & MAP_UP)
    {
        memcpy(&g_519248[g_519b08], race, sizeof(mapRace_t));
        if (branches++)
        {
            branch = &g_519248[g_519b08++];
        }
        else
        {
            branch = race;
        }
        branch->squares = squares;
        branch->path[branch->squares++] = (square & 0xfff) | MAP_UP;
        sub_446100(column, row - 1, MAP_UP, branch);
    }
    if (square & MAP_RIGHT)
    {
        memcpy(&g_519248[g_519b08], race, sizeof(mapRace_t));
        if (branches++)
        {
            branch = &g_519248[g_519b08++];
        }
        else
        {
            branch = race;
        }
        branch->squares = squares;
        branch->path[branch->squares++] = (square & 0xfff) | MAP_RIGHT;
        sub_446100(column + 1, row, MAP_RIGHT, branch);
    }
    if (square & MAP_DOWN)
    {
        memcpy(&g_519248[g_519b08], race, sizeof(mapRace_t));
        if (branches)
        {
            race = &g_519248[g_519b08++];
        }
        race->squares = squares;
        race->path[race->squares++] = (square & 0xfff) | MAP_DOWN;
        sub_446100(column, row + 1, MAP_DOWN, race);
    }
}

// FUNCTION: 0x00446390
u16 sub_446390(s32 column, s32 row, u16 heading)
{
    switch (g_472438[row * MAP_COLUMNS + column])
    {
    default:
        return heading;
    case '!':
        return MAP_DOWN;
    case '#':
    case '*':
    case '^':
    case '~':
        return MAP_UP;
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
        return MAP_UP | 1;
    case '<':
        return MAP_LEFT;
    case '>':
        return MAP_RIGHT;
    case 'A':
    case 'B':
    case 'C':
    case 'D':
    case 'E':
    case 'F':
    case 'G':
    case 'H':
    case 'I':
    case 'J':
    case 'K':
    case 'L':
    case 'M':
    case 'N':
    case 'O':
    case 'P':
    case 'Q':
    case 'R':
    case 'S':
    case 'T':
    case 'U':
    case 'V':
    case 'W':
    case 'X':
    case 'Y':
    case 'Z':
        return MAP_UP | 2;
    case 'a':
    case 'b':
    case 'c':
    case 'd':
    case 'e':
    case 'f':
        return MAP_UP | 4;
    case 0xb4:                              /* the lines of the DOS character set */
        return heading == MAP_RIGHT ? MAP_UP : MAP_LEFT | MAP_UP;
    case 0xbf:
        return heading == MAP_RIGHT ? MAP_DOWN : MAP_LEFT;
    case 0xc0:
        return heading == MAP_LEFT ? MAP_UP : MAP_RIGHT;
    case 0xc1:
        return heading | MAP_UP;
    case 0xc2:
        return MAP_LEFT | MAP_RIGHT;
    case 0xc3:
        return heading == MAP_LEFT ? MAP_UP : MAP_RIGHT | MAP_UP;
    case 0xc5:
        return MAP_LEFT | MAP_RIGHT | MAP_UP;
    case 0xd7:
        return (heading == MAP_RIGHT ? MAP_RIGHT : MAP_LEFT) | 16;
    case 0xd8:
        return (heading == MAP_UP ? MAP_UP : MAP_DOWN) | 16;
    case 0xd9:
        return heading == MAP_RIGHT ? MAP_UP : MAP_LEFT;
    case 0xda:
        return heading == MAP_LEFT ? MAP_DOWN : MAP_RIGHT;
    }
}

// FUNCTION: 0x00446620
s16 sub_446620(mapRace_t *race)
{
    u16 number;

    number = sub_445cc0(race->track);
    if (number == 0)
    {
        return 8;
    }
    if (number >= 1 && number <= 21)
    {
        return 2;
    }
    if (number >= 22 && number <= 27)
    {
        return 4;
    }
    if (number >= 28 && number <= 35)
    {
        return 1;
    }
    return -1;
}

// FUNCTION: 0x00446670
void sub_446670(car_t *car, magnet_t *magnet)
{
    soundEvent_t *event;
    s32      angle, turn, distance, pull;

    angle = ArcTan(car->world.vx - magnet->position.vx, car->world.vy - magnet->position.vy);
    turn = (magnet->angle - angle) & 4095;
    if (turn > 512 && turn < 3584 && car->unk_224 == 0)
    {
        return;
    }
    distance = SquareRoot12(SumOfSquares(car->world.vx - magnet->position.vx,
        car->world.vy - magnet->position.vy));
    if (distance > 800 || car->world.vz < -800 || car->world.vz > 800)
    {
        return;
    }
    if (car->isComputer)
    {
        pull = (distance / -10 + 2048) / 4;
    }
    else
    {
        pull = distance / -10 + 2048;
    }
    sub_446a20(magnet);
    if (distance < 300)
    {
        if (car->z > -5000)
        {
            car->z -= 1000;
        }
        if (distance < 130 && !car->unk_14c)
        {
            car->x = (magnet->position.vx + Cos(angle) * 130 / 4096) << 8;
            car->y = (magnet->position.vy + Sin(angle) * 130 / 4096) << 8;
            car->unk_14c = 1;
            car->velocity.vx = 0;
            car->velocity.vy = 0;
            car->velocity.vz = 0;
            car->unk_224 = 40;
            sub_41d070(79, car->index, -10, 128, &car->world);
            sub_41d070(70, car->index, 0, 128, &car->world);
            if (g_game->mode == 4 && g_netActive)
            {
                event = (soundEvent_t *)g_58fcd4;
                event->sound = 79;
                event->volume = 128;
                event->car = (u8)car->index;
                sub_43a3f0(9);
            }
        }
        else if (car->unk_14c)
        {
            car->z = -9000;
            car->velocity.vx = 0;
            car->velocity.vy = 0;
            car->velocity.vz = 0;
            car->unk_224--;
            if (car->unk_224 == 0)
            {
                sub_43d250(car, 1, 40);
                car->unk_14c = 0;
            }
        }
        else
        {
            if (distance < 240)
            {
                pull *= 3;
            }
            car->x -= Cos(angle) * pull / 4096;
            car->y -= Sin(angle) * pull / 4096;
        }
    }
    else
    {
        car->x -= Cos(angle) * pull / 4096;
        car->y -= Sin(angle) * pull / 4096;
    }
}

// FUNCTION: 0x00446960
void sub_446960(car_t *car)
{
    s32 first[10] = {0, 1, 9, 9, 9, 9, 9, 9, 9, 9};     /* by track, from BREAKY1 */
    s32 last[10] = {0, 5, 9, 9, 9, 9, 9, 9, 9, 9};
    s32 i, end;

    if (g_race.track >= 31 && g_race.track <= 39)
    {
        end = last[g_race.track - 31];
        for (i = first[g_race.track - 31]; i <= end; i++)
        {
            if (g_4735b8[i].track == g_race.track)
            {
                sub_446670(car, &g_4735b8[i]);
            }
        }
    }
}

// FUNCTION: 0x00446a20
void sub_446a20(magnet_t *magnet)
{
    if (g_516850[magnet->number])
    {
        sub_41d250(g_516850[magnet->number]->u.magnet.handle, 0, &magnet->position, 11520);
        g_516850[magnet->number]->u.magnet.life = 10;
    }
    else
    {
        g_516850[magnet->number] = sub_4274e0(magnet);
        g_516850[magnet->number]->u.magnet.handle = sub_41d140(0, 55, 0, 0, 0, &magnet->position);
    }
    if (g_game->mode == 4 && g_netActive)
    {
        g_58fcd4->car = magnet->number;
        sub_43a3f0(11);
    }
}

// FUNCTION: 0x00446ac0
void sub_446ac0(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        g_516850[i] = 0;
    }
}

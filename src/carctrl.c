/* carctrl.c -- car placement, laps and finishing */

#include "gamemath.h"
#include "carctrl.h"
#include "carphys.h"
#include "carupdate.h"
#include "draw2d.h"
#include "hud.h"
#include "netgame.h"
#include "raceflow.h"
#include "racesetup.h"
#include "results.h"
#include "scene.h"
#include "sound.h"
#include "stats.h"
#include "trackcol.h"
#include "view.h"
#include "racehud.h"
#include "powerup.h"

// GLOBAL: 0x0046d050
u8 g_46d050[5][16] =
{
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
    { 4, 3, 2, 1, 0, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5 },
    { 8, 7, 6, 5, 4, 3, 2, 1, 0, 15, 14, 13, 12, 11, 10, 9 },
    { 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 15, 14, 13 },
    { 0, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 }
};
// GLOBAL: 0x0046d0a0
SVECTOR g_46d0a0 = { 0, 0, 0, 0 };

// GLOBAL: 0x0047b638
MATRIX g_47b638;
// GLOBAL: 0x0047b6b8
SVECTOR g_47b6b8;
// GLOBAL: 0x0047b6d0
VECTOR g_47b6d0;
// GLOBAL: 0x0047b6e0
VECTOR g_47b6e0;
// GLOBAL: 0x0047b770
SVECTOR g_47b770;

// GLOBAL: 0x0047b730
VECTOR g_47b730;

#define MIN(a, b)   ((a) < (b) ? (a) : (b))

/* Put a car on a road tile, facing the way to drive. Returns the height of the ground there. */
// FUNCTION: 0x004123c0
s32 sub_4123c0(car_t *car, tileRef_t *place, s32 x, s32 y)
{
    sheet_t *sheet;
    s32 mapX, mapY;
    roadTile_t *road;
    s32 offsetX, offsetY, facing, height;
    SVECTOR angle, offset;

    x += 12;
    sheet = place->sheet;
    road = place->road;
    mapX = road->respawn >> 4;
    mapY = road->respawn & 15;
    facing = g_46d050[road->rotation][g_directionMaps[road->directionMap][mapX][mapY]];
    car->unk_196 = facing;
    car->rotation.vz = (facing << 8) - sheet->rotation.vz;
    car->rotation.vx = 0;
    car->rotation.vy = 0;
    car->falling = 0;
    car->onGround = 1;
    /* BUG: picks squares 5 and 6. The middle squares of the 8 by 8 map are 3 and 4. */
    if (((mapX - 1) & 0xfffe) == 4)
    {
        offsetX = sheet->tileWidth / 2;
    }
    else
    {
        offsetX = (mapX * 2 + 1) * sheet->tileWidth / 16;
    }
    if (((mapY - 1) & 0xfffe) == 4)
    {
        offsetY = sheet->tileHeight / 2;
    }
    else
    {
        offsetY = (mapY * 2 + 1) * sheet->tileHeight / 16;
    }
    offset.vx = x;
    offset.vy = y;
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = facing << 8;
    RotMatrix(&angle, &g_47b638);
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(&g_47b638);
    sub_4491c0(&offset, &g_5445a0, &g_47b730);
    g_47b770.vx = place->column * sheet->tileWidth + offsetX + g_47b730.vx;
    g_47b770.vy = place->row * sheet->tileHeight + offsetY + g_47b730.vy;
    g_47b770.vz = 0;
    SetTransMatrix(&sheet->matrix);
    SetRotMatrix(&sheet->matrix);
    sub_4491c0(&g_47b770, &g_5445a0, &g_47b6e0);
    car->world.vx = g_47b6e0.vx;
    car->world.vy = g_47b6e0.vy;
    car->world.vz = g_47b6e0.vz;
    car->x = g_47b6e0.vx << 8;
    car->y = g_47b6e0.vy << 8;
    car->z = g_47b6e0.vz << 8;
    car->velocity.vx = 0;
    car->velocity.vy = 0;
    car->velocity.vz = 0;
    car->speed = 0;
    car->unk_148 = 0;
    car->scale = g_race.unk_368;
    car->fallZ = car->z;
    sub_42cbf0(car);
    height = sub_4118e0(&car->world, &car->ground);
    if (car->ground.surface == 7 && car->model != 5 && car->model != 6 && car->model != 17
        && car->model != 10)
    {
        height = 10000;
    }
    return height;
}

/* Find the first road tile a little further round the lap than the car. Returns its progress. */
// FUNCTION: 0x00412660
s32 sub_412660(car_t *car)
{
    s32 progress = car->progress;
    s32 best = 0x7fffffff;
    s32 bestProgress = 0;
    s32 columns, rows, i, j, tileProgress, distance;
    sheet_t *sheet;

    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
    {
        if (sheet->hasRoad)
        {
            columns = sheet->columns; rows = sheet->rows;

            SetTransMatrix(&sheet->matrix);
            SetRotMatrix(&sheet->matrix);
            for (j = 0; rows > j; j++)
            {
                for (i = 0; columns > i; i++)
                {
                    tileProgress = sheet->road[i * rows + j].progress;
                    if (tileProgress > 0 && progress != tileProgress
                        && progress - 10 < tileProgress && progress + 15 > tileProgress)
                    {
                        g_47b6b8.vx = i * sheet->tileWidth + sheet->tileWidth / 2;
                        g_47b6b8.vy = j * sheet->tileHeight + sheet->tileHeight / 2;
                        g_47b6b8.vz = 0;
                        sub_4491c0(&g_47b6b8, &g_5445a0, &g_47b6d0);
                        distance = sub_40dfe0(car->world.vx - g_47b6d0.vx,
                                              car->world.vy - g_47b6d0.vy,
                                              car->world.vz - g_47b6d0.vz);
                        if (distance < best)
                        {
                            bestProgress = tileProgress;
                            best = distance;
                        }
                    }
                }
            }
        }
    }
    return bestProgress;
}

/* Is this car behind the other one? */
// FUNCTION: 0x00412830
s32 sub_412830(car_t *car, car_t *other)
{
    s32 distance = sub_412660(car);

    return sub_412660(other) < distance;
}

// FUNCTION: 0x00412850
void sub_412850(car_t *car, tileRef_t *place, s32 x, s32 y)
{
    if (abs(sub_4123c0(car, place, x, y) - car->world.vz) > 100
        && abs(sub_4123c0(car, place, x, -y) - car->world.vz) > 100
        && abs(sub_4123c0(car, place, -x, y) - car->world.vz) > 100)
    {
        sub_4123c0(car, place, 0, 0);
    }
    car->unk_30 = 3;
    car->lean.vx = 0;
    car->unk_34 = 0;
    car->lean.vy = 0;
    car->unk_38 = 0;
    car->unk_e0.vx = 0;
    car->unk_28 = 0;
    car->unk_e0.vy = 0;
    car->unk_e0.vz = 0;
    car->unk_2c = 0;
}

/* Find the first checkpoint that ends at or after this progress value. */
// FUNCTION: 0x00412900
s16 sub_412900(s32 progress)
{
    u16 i = 0;

    while (g_5207e0[i].last < progress)
    {
        i++;
    }
    return i;
}

// FUNCTION: 0x00412930
void sub_412930(s32 unused)
{
    sub_412e70();
    g_race.unk_10c = 1;
}

/* Follow the car round the lap: count laps, finish the race and move the respawn point. */
// FUNCTION: 0x00412940
void sub_412940(car_t *car)
{
    s16 oldProgress = car->progress;
    roadTile_t *road = car->ground.road;
    s16 progress;
    s32 step, places, next;

    if (road->ground == 14 && !car->onGround)
    {
        progress = 0;
    }
    else
    {
        progress = road->progress;
    }
    if (!progress || car->state || !car->unk_15c || !g_race.unk_358)
    {
        return;
    }
    if (oldProgress == 0)
    {
        if (g_race.unk_1ac / 2 < progress)
        {
            car->lap--;
        }
    }
    else if (oldProgress != progress)
    {
        if (oldProgress < progress)
        {
            step = progress - oldProgress;
            if (g_race.unk_1ac / 2 < step)
            {
                if (g_race.unk_1ac - 10 <= step)
                {
                    /* Backwards over the finish line */
                    car->checkpoint = sub_412900(progress);
                    car->lap--;
                    if (g_game->mode == 4)
                    {
                        if (car->index == g_592df8)
                        {
                            sub_41fcd0(car->lap);
                        }
                    }
                    else if (car->index < g_race.unk_158)
                    {
                        sub_41fcd0(car->lap);
                    }
                }
                else
                {
                    progress = 0x7fff;
                }
            }
        }
        else
        {
            step = oldProgress - progress;
            if (step > g_race.unk_1ac / 2)
            {
                next = car->checkpoint;
                if (next >= 0 && g_5207e0[next].first == 0xffff)
                {
                    s16 checkpoint = sub_412900(progress);

                    car->checkpoint = 0;
                    if (checkpoint == 0)
                    {
                        car->lap++;
                        sub_41d070(3, car->index, 0, 128, &car->world);
                        if (car->index < g_race.unk_158)
                        {
                            sub_413390(car);
                            if (g_race.unk_100 <= car->lap)
                            {
                                if (g_race.unk_e4 == 1)
                                {
                                    sub_412f30(car);
                                }
                                else if (!car->finished)
                                {
                                    if (g_game->mode != 4 || car->index == g_592df8)
                                    {
                                        sub_41fcd0(car->lap);
                                    }
                                    sub_4268e0();
                                    g_race.unk_458 = 0;
                                    car->finished = 1;
                                    sub_42ced0(car);
                                    car->place = sub_412d80(car);
                                    if (car->place == 1)
                                    {
                                        if (!g_race.unk_e8)
                                        {
                                            sub_426080(car->index);
                                        }
                                        if (!car->onGround)
                                        {
                                            sub_427060(car);
                                            sub_41d070(4, car->index, 0, 128, &car->world);
                                        }
                                    }
                                    if (g_game->mode == 4 && g_game->unk_6e == 1)
                                    {
                                        sub_412e70();
                                    }
                                    sub_426350(0);
                                    sub_426ae0(350, sub_412930, 999);
                                    sub_4578d0(&g_race.camera, 400, 400, 512, 120);
                                    sub_4133c0(car);
                                }
                            }
                            else
                            {
                                if (g_game->mode != 4 || car->index == g_592df8)
                                {
                                    sub_41fcd0(car->lap);
                                }
                                sub_4268e0();
                            }
                        }
                        else
                        {
                            sub_413390(car);
                            if (car->lap >= g_race.unk_100 && !car->finished)
                            {
                                car->finished = 1;
                                sub_42ced0(car);
                                sub_4133c0(car);
                                if (g_race.carCount < 2)
                                {
                                    places = g_race.carCount;
                                }
                                else
                                {
                                    places = 2;
                                }
                                car->place = sub_412d80(car);
                                if (car->place == places)
                                {
                                    sub_412e70();
                                    sub_426ae0(320, sub_412930, 999);
                                }
                            }
                        }
                    }
                }
                else
                {
                    progress = 0x7fff;
                }
            }
        }
    }
    if (sub_412270(car, progress))
    {
        return;
    }
    car->progress = progress;
    road = car->ground.road;
    switch (road->ground)
    {
    case 2:
        break;
    case 5:
        break;
    case 8:
        break;
    case 12:
    case 13:
    case 14:
        break;
    case 16:
        break;
    default:
        car->lastTile.sheet = car->sheet;
        car->lastTile.column = car->ground.x / car->lastTile.sheet->tileWidth;
        car->lastTile.row = car->ground.y / car->lastTile.sheet->tileHeight;
        car->lastTile.road = car->ground.road;
        car->unk_174 = car->surface;
        car->respawnLap = car->lap;
        break;
    }
}

/* Put a car that finishes, or drops out, in the finishing order. Returns its place. */
// FUNCTION: 0x00412d80
s32 sub_412d80(car_t *car)
{
    s32 i = 0;
    s32 place;
    s16 *slot;

    while (g_race.unk_61c[i] != car->index)
    {
        i++;
    }
    place = g_race.carCount - i;
    g_race.unk_360++;
    if (g_race.unk_360 != place)
    {
        if (g_race.unk_360 > place)
        {
            for (; g_race.unk_360 > place; place++)
            {
                slot = &g_race.unk_61c[g_race.carCount - place];
                *slot = g_race.unk_61c[g_race.carCount - place - 1];
            }
        }
        else
        {
            for (; g_race.unk_360 < place; place--)
            {
                slot = &g_race.unk_61c[g_race.carCount - place];
                *slot = g_race.unk_61c[g_race.carCount - place + 1];
            }
        }
        g_race.unk_61c[g_race.carCount - g_race.unk_360] = car->index;
    }
    if (!g_race.unk_e8)
    {
        car->unk_108->u.gfx = &g_levelData.images[g_levelData.marks->unk_34 + g_race.unk_360 - 1];
        car->unk_108->flags = ICON_VISIBLE;
    }
    return g_race.unk_360;
}

/* Give the cars that have not finished their places. */
// FUNCTION: 0x00412e70
void sub_412e70(void)
{
    s32 i, j;
    car_t *car;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (!car->finished)
        {
            for (j = 0; j < g_race.carCount; j++)
            {
                if (g_race.unk_61c[j] == i)
                {
                    car->unk_108->u.gfx = g_levelData.images + g_levelData.marks->unk_34 - j + g_race.carCount - 1;
                    car->unk_108->flags = ICON_VISIBLE;
                    g_race.unk_360++;
                    car->finished = 1;
                    car->place = g_race.carCount - j;
                }
            }
        }
    }
}

// FUNCTION: 0x00412f30
void sub_412f30(car_t *car)
{
    s32 i, best;
    car_t *other;

    if (g_game->mode != 4 || car->index == g_592df8)
    {
        sub_41fcd0(g_race.unk_100);
    }
    if (g_race.unk_444 != 2)
    {
        return;
    }
    if (g_race.unk_5fc[1] == g_race.unk_5fc[0])
    {
        if (car->lap == g_race.unk_100 && !g_race.unk_35c)
        {
            sub_4265a0();
            g_race.unk_35c = 1;
        }
        return;
    }
    g_race.unk_458 = 0;
    if (g_race.unk_5fc[0] > g_race.unk_5fc[1])
    {
        best = g_race.unk_5fc[0];
    }
    else
    {
        best = g_race.unk_5fc[1];
    }
    if (g_cars[0].finished)
    {
        return;
    }
    for (i = 0; i < g_race.unk_158; i++)
    {
        other = &g_cars[i];
        if (best == g_race.unk_5fc[g_race.unk_134 ? i / 2 : i])
        {
            g_race.unk_e0 = i;
            other->unk_94 = 1;
            other->unk_150 = 0;
            other->unk_148 = 0;
        }
        else if (!other->unk_150 && !other->unk_154)
        {
            sub_425a80(i);
        }
        g_cars[i].finished = 1;
    }
    g_race.unk_1b4 = 1;
    sub_426080(g_race.unk_e0);
    sub_426350(0);
}

/* Push every car away from an explosion. */
// FUNCTION: 0x00413090
void sub_413090(VECTOR *centre, s32 range)
{
    s32 i, x, y, distance, force, angle;

    for (i = 0; i < g_race.carCount; i++)
    {
        if (!g_cars[i].unk_150 && !g_cars[i].unk_154)
        {
            x = centre->vx - g_cars[i].world.vx;
            y = centre->vy - g_cars[i].world.vy;
            distance = SumOfSquares(x, y) / range;
            if (distance == 0)
            {
                force = 1000;
            }
            else
            {
                force = 10000 / distance;
            }
            if (force >= 1000)
            {
                sub_43d250(&g_cars[i], 1, 0);
            }
            else
            {
                if (force > 600)
                {
                    force = 600;
                }
                angle = ArcTan(x, y);
                g_cars[i].velocity.vx -= Cos(angle) * force * 8 / ONE;
                g_cars[i].velocity.vy -= Sin(angle) * force * 8 / ONE;
            }
        }
    }
}

// FUNCTION: 0x004131b0
void sub_4131b0(VECTOR *centre)
{
    s32 i, x, y, distance, force, angle;

    for (i = 0; i < g_race.carCount; i++)
    {
        if (!g_cars[i].unk_150 && !g_cars[i].unk_154)
        {
            x = centre->vx - g_cars[i].world.vx;
            y = centre->vy - g_cars[i].world.vy;
            distance = SumOfSquares(x, y) / 600;
            if (distance == 0)
            {
                force = 1000;
            }
            else
            {
                force = 4000 / distance;
            }
            if (force > 400)
            {
                force = 400;
            }
            angle = ArcTan(x, y);
            g_cars[i].velocity.vx -= Cos(angle) * force * 8 / ONE;
            g_cars[i].velocity.vy -= Sin(angle) * force * 8 / ONE;
        }
    }
}

/* Change the car to the other vehicle of its pair. */
// FUNCTION: 0x004132b0
void sub_4132b0(car_t *car)
{
    s16 vehicle = car->team ^ 1;

    sub_41b800(car->unk_8e);
    sub_41b800(car->unk_90);
    car->unk_90 = sub_41c380((car->index * 2 + vehicle) * 2 + 0x81, &g_46d0a0, &g_46d0a0, 0, 0, 1);
    sub_41c670(car->unk_90, 0);
    car->unk_8e = sub_41c380((car->index * 2 + vehicle + 0x40) * 2, &g_46d0a0, &g_46d0a0, 0, 0, 1);
    sub_408f00(car->sprite);
    car->sprite = sub_4088b0(vehicle, 75, 75);
    car->team = vehicle;
    car->model = g_539d80[vehicle];
    sub_40e0d0(car);
    car->unk_c6 = 0;
}

/* Record the time of a lap. */
// FUNCTION: 0x00413390
void sub_413390(car_t *car)
{
    s32 time = g_race.unk_464 - car->lapStart;

    car->lapStart = g_race.unk_464;
    if (car->bestLap > time)
    {
        car->bestLap = time;
    }
}

// FUNCTION: 0x004133c0
void sub_4133c0(car_t *car)
{
    car->finishTime = g_race.unk_464;
}

// FUNCTION: 0x004133d0
level_t *sub_4133d0(void)
{
    return &g_levelData;
}

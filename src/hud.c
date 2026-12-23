/* Track pickups, chase camera and car handling values (0x40cf90-0x40e85e). */

#include "netgame.h"
#include "hud.h"
#include "racecamera.h"
#include "menumodel.h"
#include "racesetup.h"
#include "carupdate.h"
#include <stdlib.h>

/* forget where the pickups of the last track were */
// FUNCTION: 0x0040cf90
void sub_40cf90(void)
{
    g_race.unk_994 = 0;
}

/* note a place where a pickup appears; the pickups are made later, by sub_40cff0 */
// FUNCTION: 0x0040cfa0
void sub_40cfa0(u16 type, SVECTOR *position, sheet_t *sheet)
{
    pickupSpawn_t *spawn;

    spawn = &g_4cd990[g_race.unk_994];
    g_race.unk_994++;
    spawn->type = type;
    spawn->unk_2 = 1;
    spawn->unk_c = sheet;
    spawn->position.vx = position->vx;
    spawn->position.vy = position->vy;
    spawn->position.vz = position->vz;
}

/* reset the pickup lists and spawn the pickups of the track */
// FUNCTION: 0x0040cff0
void sub_40cff0(void)
{
    int i;

    for (i = 0; i < 49; i++)
    {
        g_543180[i].next = &g_543180[i + 1];
    }
    g_543180[49].next = 0;
    g_race.unk_990 = 0;
    g_race.unk_98c = g_543180;
    if (g_race.unk_e8 == 0 && g_game->unk_75 != 0)
    {
        for (i = 0; i < g_race.unk_994; i++)
        {
            VECTOR pos;
            int type;

            pos.vx = g_4cd990[i].position.vx;
            pos.vy = g_4cd990[i].position.vy;
            pos.vz = g_4cd990[i].position.vz;
            type = g_4cd990[i].type;
            sprintf(g_4d3700, "    %d pt\n", type);
            if (g_race.unk_e4 != 1 && type >= 12)
            {
                switch (type)
                {
                case 12: type = 1; break;
                case 13: type = 2; break;
                case 14: type = 7; break;
                case 15: type = -1; break;
                }
            }
            if (type == 15)
            {
                type = -1;
            }
            if (type >= 0)
            {
                sub_40d140(type, &pos, g_4cd990[i].unk_c, i);
            }
        }
    }
    g_race.unk_980 = 0;
}

/* move a pickup from the free list to the live list */
// FUNCTION: 0x0040d110
pickup_t *sub_40d110(void)
{
    pickup_t *p;

    p = g_race.unk_98c;
    if (p)
    {
        g_race.unk_98c = p->next;
        p->next = g_race.unk_990;
        g_race.unk_990 = p;
        p->obj = 0;
    }
    return p;
}

// FUNCTION: 0x0040d140
void sub_40d140(unsigned short type, VECTOR *pos, sheet_t *sheet, int index)
{
    pickup_t *p;

    p = sub_40d110();
    if (p)
    {
        p->obj = sub_44da00(pos, type, sheet, index);
        p->type = type;
        p->car = -1;
        p->lastCar = -1;
        p->obj->unk_38 = 0;
    }
}

/* let a car collect any pickup it touches */
// FUNCTION: 0x0040d190
void sub_40d190(car_t *car)
{
    pickup_t *p, *next;
    int reach;

    if (car->finished != 0 || car->state != 0 || car->unk_150 != 0)
    {
        return;
    }
    p = g_race.unk_990;
    if (car->groundGap > 15000)
    {
        reach = 64000;
    }
    else
    {
        reach = 0x3200;
    }
    while (p)
    {
        next = p->next;
        if (p->car < 0)
        {
            if (abs(car->x - p->obj->x) < 0x3200
                    && abs(car->y - p->obj->y) < 0x3200
                    && abs(car->z - p->obj->z) < reach
                    && ((car->index != p->lastCar && p->type < 12) || p->obj->u.pickup.unk_5e == 0))
            {
                sub_40d280(car, p);
            }
        }
        p = next;
    }
}

// FUNCTION: 0x0040d260
void sub_40d260(void)
{
    pickup_t *p;

    for (p = g_race.unk_990; p; p = p->next)
    {
        sub_44dce0(p->obj);
    }
}

/* apply a collected pickup to a car that holds none */
// FUNCTION: 0x0040d280
void sub_40d280(car_t *car, pickup_t *pickup)
{
    int holding;
    pickup_t *p;

    holding = 0;
    for (p = g_race.unk_990; p != NULL; p = p->next)
    {
        if (car->index == p->car)
        {
            holding = 1;
        }
    }
    if (holding)
    {
        return;
    }
    switch (pickup->type)
    {
    case 1: sub_42d4e0(car); break;
    case 2: sub_42dcd0(car); break;
    case 3: sub_42ea00(car); break;
    case 5: sub_42e1e0(car); car->weaponState.shield.unk_8 = 1; break;
    case 6: sub_42e370(car); break;
    case 7: sub_42e5b0(car); break;
    case 8: sub_42ea00(car); break;
    case 9: sub_42ef00(car); break;
    case 10: sub_42f060(car); break;
    case 11: sub_42f380(car); break;
    case 12: sub_42d590(); sub_4270c0(); break;
    case 13: sub_42ddf0(); sub_4270c0(); break;
    case 14: sub_42e630(); sub_4270c0(); break;
    case 15: sub_42f6b0(); sub_4270c0(); break;
    default: exit(1); break;
    }
    if (pickup->obj)
    {
        pickup->car = car->index;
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
    }
    sub_41d070(30, car->index, 0, 0x80, &car->world);
    if (g_game->mode == 4 && g_netActive != 0)
    {
        g_58fcd4->car = (pickup->obj->u.pickup.unk_6a & 0xff) | (car->index << 8);
        sub_43a3f0(12);
    }
}

/* throw the pickups a car holds back onto the track */
// FUNCTION: 0x0040d430
void sub_40d430(car_t *car)
{
    int n;
    pickup_t *p;
    effect_t *obj;

    if (car->finished != 0)
    {
        return;
    }
    n = 0;
    for (p = g_race.unk_990; p; p = p->next)
    {
        if (car->index == p->car)
        {
            obj = p->obj;
            obj->type = 9;
            p->obj->u.pickup.shadow->unk_6c = 1;
            obj->u.pickup.shadow->depthBias = car->sprite->unk_96;
            obj->u.pickup.shadow->sheet = car->sheet;
            if (obj->u.pickup.shadow->unk_14 >= 0)
            {
                sub_41b800(obj->u.pickup.shadow->unk_14);
                obj->u.pickup.shadow->unk_14 = -1;
            }
            p->lastCar = p->car;
            p->car = -1;
            obj->x = car->world.vx << 8;
            obj->y = car->world.vy << 8;
            obj->z = (car->world.vz - 10) << 8;
            obj->world.vx = obj->x / 256;
            obj->world.vy = obj->y / 256;
            obj->world.vz = obj->z / 256;
            obj->velocity.vx = g_46ce08[n] * 2;
            obj->velocity.vy = g_46ce30[n] * 2;
            obj->velocity.vz = -4000;
            obj->unk_38 = 1;
            n++;
            sub_41d070(31, car->index, 0, 0x80, &car->world);
        }
    }
    if (g_game->mode == 4 && g_netActive != 0)
    {
        g_58fcd4->car = car->index;
        sub_43a3f0(13);
    }
}

/* mark the car's held pickup as in use (holder + 100) */
// FUNCTION: 0x0040d5b0
void sub_40d5b0(car_t *car)
{
    pickup_t *p;

    for (p = g_race.unk_990; p; p = p->next)
    {
        if (car->index == p->car)
        {
            p->car += 100;
        }
    }
}

// FUNCTION: 0x0040d5e0
void sub_40d5e0(car_t *car)
{
    pickup_t *p;
    s16 held;

    held = car->index + 100;
    for (p = g_race.unk_990; p; p = p->next)
    {
        if (p->car == held)
        {
            p->car -= 100;
        }
    }
}

/* project every car for this camera */
// FUNCTION: 0x0040d610
void sub_40d610(MATRIX *camera)
{
    int i;
    car_t *car;

    g_race.unk_378 = 0;
    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (car->unk_94 != 0)
        {
            g_race.unk_378++;
        }
    }
    for (i = 0; i < g_race.carCount; i++)
    {
        sub_40d670(i, camera);
    }
}

static __inline int InRange(int v, int lo, int hi)
{
    if (v < lo || v > hi)
    {
        return 0;
    }
    return 1;
}

/* project one car; update its sprite when on screen */
// FUNCTION: 0x0040d670
void sub_40d670(int index, MATRIX *camera)
{
    int margin;
    car_t *car;
    screenPoint_t mark;
    union
    {
        SVECTOR eye;            /* camera position */
        screenPoint_t screen;      /* then the car's screen position */
    } u;
    SVECTOR rel;
    MATRIX m;
    int z;
    int depth;

    car = &g_cars[index];
    u.eye.vx = camera->t[0];
    u.eye.vy = camera->t[1];
    u.eye.vz = camera->t[2];
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(camera);
    sub_4491c0(&u.eye, &g_5445a0, (VECTOR *)m.t);
    SetTransMatrix(&m);
    rel.vx = car->world.vx;
    rel.vy = car->world.vy;
    rel.vz = car->world.vz - car->unk_28 / 256;
    depth = RotTransPers(&rel, &g_5445a0, &u.screen, &z);
    if (depth == 0)
    {
        depth = 1;
    }
    margin = g_4734e8 / 4 * 50 / depth;
    if (depth >= 0 && depth <= g_race.unk_218 / 4
            && InRange(u.screen.x, -margin, margin + g_4734d8)
            && InRange(u.screen.y, -margin, margin + g_4734d8)
            && car->unk_94 != 0)
    {
        sub_40d800(car, depth, &rel);
        car->unk_a0 = 1;
        mark.x = u.screen.x - 5;
        mark.y = u.screen.y - 45;
        sub_420e30(car->unk_108, &mark);
    }
    else
    {
        sub_40d9e0(car);
        car->unk_a0 = 0;
        mark.x = 1000;
        sub_420e30(car->unk_108, &mark);
    }
}

/* choose the height and slot of an on-screen car's sprite */
// FUNCTION: 0x0040d800
void sub_40d800(car_t *car, int depth, SVECTOR *pos)
{
    int height;
    int surface;
    int slot;

    height = car->sheet->depthBias;
    if (car->groundGap > 100000)
    {
        if (car->falling != 0)
        {
            height += 100;
            surface = car->ground.road->ground;
            if (surface >= 15 && surface <= 16)
            {
                car->unk_92 = 0;
            }
        }
        else
        {
            switch (car->ground.road->ground)
            {
            case 15:
            case 16:
                car->unk_92 = 0;
                height = 200;
                break;
            default:
                height = 0;
                break;
            }
        }
    }
    else if (car->sheet->unk_c0 != 0 || car->unk_ac != 0)
    {
        height -= g_race.unk_3b4;
    }
    if (car->state == 3 || car->state == 9)
    {
        height -= 100;
    }
    car->sprite->unk_96 = height + 15;
    if (car->unk_92 != 0)
    {
        height = car->unk_92;
    }
    if (car->unk_284 == 0)
    {
        if (g_4734c8 == 0 && g_race.unk_368 * 130 / 4096 < depth && g_race.unk_378 > 1)
        {
            sub_41c670(car->unk_90, 1);
            sub_41c670(car->unk_8e, 0);
            slot = car->unk_90;
        }
        else
        {
            sub_41c670(car->unk_90, 0);
            sub_41c670(car->unk_8e, 1);
            slot = car->unk_8e;
        }
        g_4cdcb0[slot].owner = car->sheet;
        sub_41c850(slot, pos, &car->rotation);
        MulMatrix0(&g_4cdcb0[slot].local, &car->matrix, &g_4cdcb0[slot].local);
        g_4cdcb0[slot].unk_54 = height;
    }
    else
    {
        sub_41c670(car->unk_90, 0);
        sub_41c670(car->unk_8e, 0);
    }
    if (car->unk_28c != 0)
    {
        sub_42d0e0(car);
    }
    if (car->weapon != 0)
    {
        sub_42cbf0(car);
    }
}

// FUNCTION: 0x0040d9e0
void sub_40d9e0(car_t *car)
{
    sub_42d020(car);
    sub_41c670(car->unk_90, 0);
    sub_41c670(car->unk_8e, 0);
}

// FUNCTION: 0x0040da10
void sub_40da10(car_t *car)
{
    car->unk_94 = 1;
    sub_42d0e0(car);
}

// FUNCTION: 0x0040da20
void sub_40da20(car_t *car)
{
    car->unk_94 = 0;
    car->sprite->visible = 0;
    sub_42d020(car);
}

/* aim the chase camera so that all the cars still racing stay on screen */
/* NOT MATCHING: one compare with its operands swapped (2 bytes). This source was exact with the
   headers of commit 72ad6e9, so only the declarations before it decide this. */
// STUB: 0x0040da40
void sub_40da40(camera_t *camera)
{
    SVECTOR shift;
    int tries;
    VECTOR offset;
    viewPoint_t view;
    SVECTOR v;
    SVECTOR p;
    car_t *car;
    int i;
    int minX, minY, maxX, maxY;
    int nearest, low, high;
    int sum;
    s16 count;
    int depth;
    int average;
    int y, x;
    int dx, dy;
    int step;
    s32 z;

    shift.vx = 0;
    shift.vy = 0;
    tries = 0;
    shift.vz = 0;
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    sub_4576c0(camera, &view);
    v.vx = 0;
    v.vy = 0;
    v.vz = -view.angle.vz;
    RotMatrix(&v, &g_47b6f0);
    RotMatrix(&view.angle, &g_47b778);
    TransMatrix(&g_47b778, &view.pos);
    if (g_race.unk_e0 == -1 && camera->moving == 0)
    {
        SetGeomOffset(g_4734e0 * 2, g_4734e4 * 2);
        SetGeomScreen(g_4734e8 * 2);
        do
        {
            v.vx = offset.vx + g_47b778.t[0];
            v.vy = offset.vy + g_47b778.t[1];
            v.vz = g_47b778.t[2];
            SetTransMatrix(&g_4734f8);
            SetRotMatrix(&g_47b778);
            sub_4491c0(&v, &g_5445a0, (VECTOR *)g_47b688.t);
            SetTransMatrix(&g_47b688);
            minX = 1000000;
            minY = 1000000;
            nearest = 1000000;
            maxX = -1000000;
            maxY = -1000000;
            low = 1000000;
            high = -1000000;
            sum = 0;
            count = 0;
            for (i = 0; i < g_race.unk_158; i++)
            {
                car = &g_cars[i];
                if (car->unk_150 == 0 && car->world.vz < nearest)
                {
                    nearest = car->world.vz;
                }
            }
            for (i = 0; i < g_race.unk_158; i++)
            {
                car = &g_cars[i];
                if (car->unk_150 == 0)
                {
                    p.vx = car->world.vx;
                    p.vy = car->world.vy;
                    p.vz = nearest;
                    depth = RotTransPers(&p, &g_5445a0, (screenPoint_t *)&car->screenX, &z);
                    if (car->screenX < minX)
                    {
                        minX = car->screenX;
                    }
                    if (car->screenY < minY)
                    {
                        minY = car->screenY;
                    }
                    if (car->screenX > maxX)
                    {
                        maxX = car->screenX;
                    }
                    if (car->screenY > maxY)
                    {
                        maxY = car->screenY;
                    }
                    if (car->onGround && car->world.vz < low)
                    {
                        low = car->world.vz;
                    }
                    if (car->onGround && car->world.vz > high)
                    {
                        high = car->world.vz;
                    }
                    count++;
                    sum += depth;
                }
            }
            if (count == 0)
            {
                return;
            }
            average = sum * 2 / count;
            x = (maxX + minX) / 2 - g_4734e0 * 2;
            y = (maxY + minY) / 2 - g_4734e4 * 2;
            shift.vy -= y * average / g_4734e8;
            shift.vx -= x * average / g_4734e8;
            SetTransMatrix(&g_4734f8);
            SetRotMatrix(&g_47b6f0);
            sub_4491c0(&shift, &g_5445a0, (VECTOR *)&offset);
            tries++;
        } while ((abs(x) > 2 || abs(y) > 2) && tries < 8);
        if (g_4734cc != 0)
        {
            SetGeomOffset(320, 240);
        }
        else
        {
            SetGeomOffset((s16)(g_race.unk_1dc / 2), (s16)(g_race.unk_1de / 2));
        }
        SetGeomScreen(g_4734e8);
        if (tries < 8)
        {
            g_46ce68 = 0;
        }
        else
        {
            g_46ce68++;
        }
        if (!(minY >= 60 && maxY <= g_4734d8 * 2 - 60 && minX >= 60 && maxX <= g_4734d8 * 2 - 60
                && high - low <= g_race.unk_3b8))
        {
            if ((tries < 8 || g_46ce68 > 2) && g_race.unk_e4 == 1)
            {
                sub_425690();
            }
        }
    }
    else
    {
        offset.vx = 0;
        offset.vy = 0;
    }
    if (g_race.unk_e0 == -1)
    {
        step = 5;
    }
    else
    {
        step = 15;
    }
    dx = g_race.unk_1e4 - offset.vx;
    dy = g_race.unk_1e6 - offset.vy;
    if (abs(dx) < step)
    {
        g_race.unk_1e4 = offset.vx;
    }
    else if (dx < 0)
    {
        g_race.unk_1e4 += step;
    }
    else
    {
        g_race.unk_1e4 -= step;
    }
    if (abs(dy) < step)
    {
        g_race.unk_1e6 = offset.vy;
    }
    else if (dy < 0)
    {
        g_race.unk_1e6 += step;
    }
    else
    {
        g_race.unk_1e6 -= step;
    }
}

/* car height on screen, with a bounce while landing */
// FUNCTION: 0x0040ded0
int sub_40ded0(car_t *car)
{
    int speed;
    int target;

    if (car->unk_30 == 0)
    {
        car->unk_30 = 3;
        if ((car->surface == 4 || car->surface == 8) && g_race.unk_358 != 0)
        {
            speed = abs(car->groundSpeed);
            if (speed > 6000)
            {
                speed = 6000;
            }
            target = sub_409b00() * speed / 30000;
            car->unk_34 = (sub_409b00() - 0x4000) * speed / 30000;
            car->unk_38 = (sub_409b00() - 0x4000) * speed / 30000;
            sub_4456c0(car, &car->velocity, car->topSpeed * 3500 / 4096, 600);
        }
        else
        {
            target = 0;
            car->unk_34 = 0;
            car->unk_38 = 0;
        }
        car->unk_2c = (target - car->unk_28) / car->unk_30;
    }
    car->unk_28 += car->unk_2c;
    car->unk_30--;
    return car->world.vz - car->unk_28 / 256;
}

/* length of a vector */
// FUNCTION: 0x0040dfe0
int sub_40dfe0(int x, int y, int z)
{
    return SquareRoot12(x * x + y * y + z * z);
}

/* base handling scale from the car's race position */
// FUNCTION: 0x0040e000
int sub_40e000(car_t *car)
{
    int position;
    int score;
    int i;
    int row;
    int col;

    position = 0;
    score = g_46ce70[sub_409870(car->index)];
    for (i = g_race.humanCount; i < g_race.carCount; i++)
    {
        if (g_46ce70[sub_409870(i)] <= score)
        {
            position++;
        }
    }
    position--;
    if (g_race.unk_24c != 0)
    {
        position = g_race.unk_24c - 1;
    }
    if (g_race.unk_130 == 0)
    {
        row = g_game->unk_2974;
        col = g_game->unk_2975;
        if (g_race.unk_e4 == 1)
        {
            return g_46cf70[row][col];
        }
        return g_46ce80[position][row][col];
    }
    return (position * 4 + 0x90) * 25;
}

/* load a car's handling values */
// FUNCTION: 0x0040e0d0
void sub_40e0d0(car_t *car)
{
    carStats_t *t;
    handling_t *h;

    if (g_game->gameType != 11 && g_game->gameType != 7)
    {
        car->unk_13e = sub_40e000(car);
        sub_40e470(car);
        if (car->isComputer != 0)
        {
            sub_40e610(car, car->unk_13e);
        }
        car->unk_22c = car->unk_1fe;
        return;
    }
    if (g_race.unk_e8 != 0 && car->index == 1)
    {
        t = &g_game->characters[g_cars[0].character].carStats[g_cars[0].model];
        h = &g_474270[g_cars[0].model];
    }
    else
    {
        t = &g_game->characters[car->character].carStats[car->model];
        h = &g_474270[car->model];
    }
    car->acceleration = t->unk_1;
    car->topSpeed = t->unk_2 * 100;
    car->unk_1fc = t->unk_3 * 10;
    car->unk_1fe = t->unk_4 << 2;
    car->turnRate = t->unk_5;
    car->braking = t->unk_6 << 2;
    car->slipSlowdown = t->unk_7;
    car->unk_218 = t->unk_8 * 30;
    car->minSpeed = h->unk_08 * g_race.unk_368 / 4096;
    car->unk_230 = car->slipSlowdown;
    car->unk_22c = car->unk_1fe;
    car->unk_234 = car->topSpeed;
    car->unk_238 = car->acceleration;
}

/* rubber-banding: nudge one trailing or leading computer car per frame */
// FUNCTION: 0x0040e270
void sub_40e270(void)
{
    int lead;
    int gap;
    int slow;
    int factor;
    int fast;
    int own;
    int base;
    int n;
    car_t *car;

    if (g_cars[0].isComputer == 0)
    {
        g_46cfac++;
        if (g_46cfac >= g_race.carCount * 10)
        {
            g_46cfac = 0;
        }
        n = g_46cfac / 10;
        car = &g_cars[n];
        if (g_46cfac % 10 == 0 && car->isComputer != 0)
        {
            lead = g_cars[0].lap * (g_race.unk_1ac - 1) + g_cars[0].progress;
            own = car->lap * (g_race.unk_1ac - 1) + car->progress;
            sub_40e470(car);
            base = car->unk_140;
            slow = g_race.unk_388 * base / 4096;
            fast = g_race.unk_384 * base / 4096;
            if (own < lead)
            {
                gap = lead - own;
                if (gap > g_race.unk_380)
                {
                    factor = slow;
                }
                else
                {
                    factor = base + (slow - base) * gap / g_race.unk_380;
                }
                if (factor > 0x1000)
                {
                    car->unk_140 -= g_race.unk_38c;
                }
                sub_40e610(car, car->unk_13e * factor / 4096);
            }
            else
            {
                gap = own - lead;
                if (gap > g_race.unk_37c)
                {
                    factor = fast;
                }
                else
                {
                    factor = base + (fast - base) * gap / g_race.unk_37c;
                }
                if (factor < 0x1000)
                {
                    car->unk_140 += g_race.unk_38c;
                }
                sub_40e610(car, car->unk_13e * factor / 4096);
            }
        }
    }
}

// FUNCTION: 0x0040e430
void sub_40e430(void)
{
    car_t *car;
    int i;

    for (i = 0; i < g_race.carCount; i++)
    {
        car = &g_cars[i];
        if (car->isComputer != 0)
        {
            sub_40e610(car, car->unk_13e);
        }
    }
}

/* derive a car's handling values from its class and the game speed */
// FUNCTION: 0x0040e470
void sub_40e470(car_t *car)
{
    handling_t *s;
    int speed;

    if (g_race.unk_134 != 0 && car->weapon != 12)
    {
        s = &g_474270[g_cars[0].model];
    }
    else if (g_race.unk_108 != 0)
    {
        s = &g_4741a8[g_race.track];
    }
    else
    {
        s = &g_474270[car->model];
    }
    speed = g_race.unk_368 * 60 / 50;
    if (car->weapon == 12 || (car->team != 0 && g_race.unk_134 == 0)
            || !sub_40e760(car, speed))
    {
        car->unk_1fc = s->unk_00 * speed / 4096;
        car->unk_1fe = s->unk_02 * speed / 4096;
        car->slipSlowdown = s->unk_0c * speed / 4096;
        car->topSpeed = s->unk_06 * speed / 4096;
        car->acceleration = s->unk_0e * speed / 4096;
        car->turnRate = s->unk_0a;
        car->unk_230 = car->slipSlowdown;
    }
    car->turnRate = car->turnRate * speed / 4096;
    car->braking = s->unk_04 * speed / 4096;
    car->minSpeed = s->unk_08 * speed / 4096;
    car->unk_218 = (s->unk_10 << 12) / speed;
    car->unk_234 = car->topSpeed;
    car->unk_238 = car->acceleration;
}

/* scale a car's handling values (scale is 4.12) */
// FUNCTION: 0x0040e610
void sub_40e610(car_t *car, int scale)
{
    if (g_race.unk_164 != 0)
    {
        scale = scale * 3 / 4;
    }
    car->minSpeed = car->minSpeed * scale / 4096;
    car->topSpeed = car->topSpeed * scale / 4096;
    car->unk_1fc = car->unk_1fc * scale / 4096;
    car->acceleration = car->acceleration * scale / 4096;
    if (scale > 0x1000)
    {
        car->turnRate = car->turnRate * scale / 4096;
    }
    if (scale < 2800)
    {
        car->unk_1fe = car->unk_1fe * 2800 / 4096;
        car->braking = car->braking * 2800 / 4096;
    }
    else
    {
        car->unk_1fe = car->unk_1fe * scale / 4096;
        car->braking = car->braking * scale / 4096;
    }
    if (g_game->gameType != 1)
    {
        car->unk_1fc += 25;
        car->unk_1fe += 35;
    }
}

/* use the bought upgrade's values instead of the class defaults */
// FUNCTION: 0x0040e760
int sub_40e760(car_t *car, int scale)
{
    int i;                      /* the track, then the upgrade that belongs to it */
    upgrade_t *u;

    i = g_race.track;
    if (i <= 0)
    {
        i = g_race.unk_250;
    }
    i = g_474580[i];
    u = &g_4745d8[i];
    if (u->unk_00 == 0)
    {
        return 0;
    }
    car->acceleration = u->unk_00 * scale / 4096;
    car->topSpeed = u->unk_01 * scale * 100 / 4096;
    car->unk_1fc = u->unk_02 * scale * 10 / 4096;
    car->unk_1fe = u->unk_03 * scale * 4 / 4096;
    car->turnRate = u->unk_04;
    car->unk_230 = u->unk_05 * scale / 4096;
    car->slipSlowdown = u->unk_05 * scale / 4096;
    return 1;
}

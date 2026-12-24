/* netgame.c -- tasks: small jobs run once a frame during a race

   The countdown at the start, the banners that slide across the screen, blinking score sprites
   and the view of the finish. (The unit's name is from an early guess: no network code so far.) */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <dplay.h>
#include <stdio.h>

#include "carctrl.h"
#include "carphys.h"
#include "carupdate.h"
#include "ctrlsel.h"
#include "music.h"
#include "netgame.h"
#include "results.h"
#include "racecamera.h"
#include "racesetup.h"
#include "tween.h"
#include "carstate.h"

// GLOBAL: 0x00516830
task_t *g_freeTasks;
// GLOBAL: 0x00516834
task_t *g_tasks;
// GLOBAL: 0x00516838
s32 g_516838;
// GLOBAL: 0x0051683c
s32 g_51683c;
// GLOBAL: 0x00516844
s32 g_516844;
// GLOBAL: 0x00516848
s32 g_freeTaskCount;
// GLOBAL: 0x0051684c
s32 g_51684c;
// GLOBAL: 0x005200d0
task_t g_taskPool[MAX_TASKS];

// GLOBAL: 0x00519b0a
u8 g_519b0a;
// GLOBAL: 0x00519b0b
u8 g_519b0b;

/* The message goes nowhere: the call that showed it is not in the release version. */
// FUNCTION: 0x004241b0
void sub_4241b0(s32 result, char *file, s32 line)
{
    char text[256];
    char message[1024];

    switch (result)
    {
    case DPERR_ALREADYINITIALIZED:
        sprintf(text, "DPERR_ALREADYINITIALIZED");
        break;
    case DPERR_ACCESSDENIED:
        sprintf(text, "DPERR_ACCESSDENIED");
        break;
    case DPERR_ACTIVEPLAYERS:
        sprintf(text, "DPERR_ACTIVEPLAYERS");
        break;
    case DPERR_BUFFERTOOSMALL:
        sprintf(text, "DPERR_BUFFERTOOSMALL");
        break;
    case DPERR_CANTADDPLAYER:
        sprintf(text, "DPERR_CANTADDPLAYER");
        break;
    case DPERR_CANTCREATEGROUP:
        sprintf(text, "DPERR_CANTCREATEGROUP");
        break;
    case DPERR_CANTCREATEPLAYER:
        sprintf(text, "DPERR_CANTCREATEPLAYER");
        break;
    case DPERR_CANTCREATESESSION:
        sprintf(text, "DPERR_CANTCREATESESSION");
        break;
    case DPERR_CAPSNOTAVAILABLEYET:
        sprintf(text, "DPERR_CAPSNOTAVAILABLEYET");
        break;
    case DPERR_EXCEPTION:
        sprintf(text, "DPERR_EXCEPTION");
        break;
    case DPERR_GENERIC:
        sprintf(text, "DPERR_GENERIC");
        break;
    case DPERR_INVALIDFLAGS:
        sprintf(text, "DPERR_INVALIDFLAGS");
        break;
    case DPERR_INVALIDOBJECT:
        sprintf(text, "DPERR_INVALIDOBJECT");
        break;
    case DPERR_INVALIDPARAMS:
        sprintf(text, "DPERR_INVALIDPARAMS");
        break;
    case DPERR_INVALIDPLAYER:
        sprintf(text, "DPERR_INVALIDPLAYER");
        break;
    case DPERR_INVALIDGROUP:
        sprintf(text, "DPERR_INVALIDGROUP");
        break;
    case DPERR_NOCAPS:
        sprintf(text, "DPERR_NOCAPS");
        break;
    case DPERR_NOCONNECTION:
        sprintf(text, "DPERR_NOCONNECTION");
        break;
    case DPERR_OUTOFMEMORY:
        sprintf(text, "DPERR_OUTOFMEMORY");
        break;
    case DPERR_NOMESSAGES:
        sprintf(text, "DPERR_NOMESSAGES");
        break;
    case DPERR_NONAMESERVERFOUND:
        sprintf(text, "DPERR_NONAMESERVERFOUND");
        break;
    case DPERR_NOPLAYERS:
        sprintf(text, "DPERR_NOPLAYERS");
        break;
    case DPERR_NOSESSIONS:
        sprintf(text, "DPERR_NOSESSIONS");
        break;
    case DPERR_SENDTOOBIG:
        sprintf(text, "DPERR_SENDTOOBIG");
        break;
    case DPERR_TIMEOUT:
        sprintf(text, "DPERR_TIMEOUT");
        break;
    case DPERR_UNAVAILABLE:
        sprintf(text, "DPERR_UNAVAILABLE");
        break;
    case DPERR_UNSUPPORTED:
        sprintf(text, "DPERR_UNSUPPORTED");
        break;
    case DPERR_BUSY:
        sprintf(text, "DPERR_BUSY");
        break;
    case DPERR_USERCANCEL:
        sprintf(text, "DPERR_USERCANCEL");
        break;
    case DPERR_NOINTERFACE:
        sprintf(text, "DPERR_NOINTERFACE");
        break;
    case DPERR_CANNOTCREATESERVER:
        sprintf(text, "DPERR_CANNOTCREATESERVER");
        break;
    case DPERR_PLAYERLOST:
        sprintf(text, "DPERR_PLAYERLOST");
        break;
    case DPERR_SESSIONLOST:
        sprintf(text, "DPERR_SESSIONLOST");
        break;
    case DPERR_UNINITIALIZED:
        sprintf(text, "DPERR_UNINITIALIZED");
        break;
    case DPERR_NONEWPLAYERS:
        sprintf(text, "DPERR_NONEWPLAYERS");
        break;
    case DPERR_INVALIDPASSWORD:
        sprintf(text, "DPERR_INVALIDPASSWORD");
        break;
    case DPERR_CONNECTING:
        sprintf(text, "DPERR_CONNECTING");
        break;
    case DPERR_BUFFERTOOLARGE:
        sprintf(text, "DPERR_BUFFERTOOLARGE");
        break;
    case DPERR_CANTCREATEPROCESS:
        sprintf(text, "DPERR_CANTCREATEPROCESS");
        break;
    case DPERR_APPNOTSTARTED:
        sprintf(text, "DPERR_APPNOTSTARTED");
        break;
    case DPERR_INVALIDINTERFACE:
        sprintf(text, "DPERR_INVALIDINTERFACE");
        break;
    case DPERR_NOSERVICEPROVIDER:
        sprintf(text, "DPERR_NOSERVICEPROVIDER");
        break;
    case DPERR_UNKNOWNAPPLICATION:
        sprintf(text, "DPERR_UNKNOWNAPPLICATION");
        break;
    case DPERR_NOTLOBBIED:
        sprintf(text, "DPERR_NOTLOBBIED");
        break;
    case DPERR_SERVICEPROVIDERLOADED:
        sprintf(text, "DPERR_SERVICEPROVIDERLOADED");
        break;
    case DPERR_ALREADYREGISTERED:
        sprintf(text, "DPERR_ALREADYREGISTERED");
        break;
    case DPERR_NOTREGISTERED:
        sprintf(text, "DPERR_NOTREGISTERED");
        break;
    default:
        sprintf(text, "%X", result);
        break;
    }
    sprintf(message, "DirectPlay Error %s in file %s at line %d\n", text, file, line);
}

// FUNCTION: 0x00424660
void sub_424660(s32 a1, s32 a2, u8 a3)
{
    g_519b0a = a3;
    sub_424680();
}

// FUNCTION: 0x00424680
void sub_424680(void)
{
}

// FUNCTION: 0x00424690
void sub_424690(u8 a1, s32 a2, s32 a3)
{
    sub_458210(&g_519b0b, 0, a3, a2, g_519b0a, a1, 1);
}

// FUNCTION: 0x004246c0
s32 sub_4246c0(s32 a1, u8 a2)
{
    sub_424660(a1, a2, sub_458060(g_519b0b));
    return sub_458010(g_519b0b) == 0;
}

// FUNCTION: 0x00424700
void sub_424700(void)
{
    s32 i;

    for (i = 0; i < MAX_TASKS - 1; i++)
    {
        g_taskPool[i].next = &g_taskPool[i + 1];
    }
    g_freeTasks = g_taskPool;
    g_freeTaskCount = MAX_TASKS;
    g_tasks = g_taskPool[MAX_TASKS - 1].next = 0;
    g_516844 = 0;
}

// FUNCTION: 0x00424740
task_t *sub_424740(void)
{
    task_t *task;

    task = g_freeTasks;
    if (task)
    {
        g_freeTasks = task->next;
        task->next = g_tasks;
        g_tasks = task;
        task->id = 0;
        g_freeTaskCount--;
    }
    else
    {
        exit(1);
    }
    return task;
}

// FUNCTION: 0x00424790
void sub_424790(task_t *task)
{
    task_t *prev;

    prev = g_tasks;
    if (task == prev)
    {
        g_tasks = prev->next;
    }
    else
    {
        while (prev->next != task && prev)
        {
            prev = prev->next;
        }
        if (prev)
        {
            prev->next = task->next;
        }
    }
    task->next = g_freeTasks;
    g_freeTasks = task;
    g_freeTaskCount++;
}

// FUNCTION: 0x004247e0
void sub_4247e0(void)
{
    task_t *task;
    task_t *next;

    g_516844++;
    for (task = g_tasks; task; task = next)
    {
        next = task->next;
        task->run(task);
    }
}

// FUNCTION: 0x00424810
task_t *sub_424810(s32 id)
{
    task_t *task;

    for (task = g_tasks; task; task = task->next)
    {
        if (task->id == id)
        {
            return task;
        }
    }
    return 0;
}

// FUNCTION: 0x00424830
void sub_424830(task_t *task)
{
    s32 i;
    s32 timer;
    s32 last;
    car_t *car;
    soundEvent_t *message;

    timer = ++task->u.count.timer;
    if (timer == 1)
    {
        if (g_game->mode == 4)
        {
            sub_423000(0);
            while (!sub_423cb0(10000))
            {
                sub_423040();
                Sleep(40);
                g_58f864 = timeGetTime();
                sub_423270();
            }
            sub_423c20();
            sub_423000(1);
        }
        if (g_4734c8)
        {
            if (g_race.track > 0 && g_race.track < 10)
            {
                sub_442340(168, 56, 0);
            }
            else if (g_race.track > 50 && g_race.track < 60)
            {
                sub_442340(217, 202, 170);
            }
            else if (g_race.track > 70 && g_race.track < 80)
            {
                sub_442340(180, 180, 180);
            }
            else
            {
                sub_442340(0, 0, 0);
            }
        }
        else
        {
            if (g_race.track > 0 && g_race.track < 10)
            {
                g_590e24 = sub_40c8d0(168, 56, 0);
            }
            else if (g_race.track > 50 && g_race.track < 60)
            {
                g_590e24 = sub_40c8d0(217, 202, 170);
            }
            else if (g_race.track > 70 && g_race.track < 80)
            {
                g_590e24 = sub_40c8d0(180, 180, 180);
            }
            else
            {
                g_590e24 = 0;
            }
        }
    }
    if (timer == 184)
    {
        if (!g_race.unk_108)
        {
            g_race.unk_45c = g_race.unk_458 = 1;
        }
        g_race.unk_358 = 1;
        sub_4117b0();
        g_race.unk_35c = 0;
        g_race.camera.preset = 1000;
        sub_424790(task);
        sub_423000(2);
    }
    if (timer < 3)
    {
        sub_457bc0(&g_race.camera.distanceEase, 500);
        if (g_race.track == 2)
        {
            sub_457bc0(&g_race.camera.heightEase, 500);
        }
        else
        {
            sub_457bc0(&g_race.camera.heightEase, 300);
        }
        sub_457bc0(&g_race.camera.headingEase, 2048);
        sub_457b00(&g_race.camera);
    }
    if (timer == 3)
    {
        if (g_race.track / 10 == 2)
        {
            sub_4578d0(&g_race.camera, 300, 300, 1400, 70);
        }
        else
        {
            sub_4578d0(&g_race.camera, 300, 250, 1400, 70);
        }
        g_471de0 = 1;
    }
    if (timer == 80)
    {
        sub_4578d0(&g_race.camera, 0, 800, 0, 70);
    }
    if (timer > 128)
    {
        for (i = 0; i < g_race.humanCount; i++)
        {
            car = &g_cars[i];
            if (timer & 8)
            {
                car->unk_284 = 0;
            }
            else
            {
                car->unk_284 = 1;
            }
        }
    }
    if (timer >= 103 && !g_race.unk_108 && (timer - 104) % 40 == 0)
    {
        last = (timer - 104) / 40 >= 2;
        if (g_game->mode == 4 && g_netActive)
        {
            message = (soundEvent_t *)g_58fcd4;
            message->sound = last;
            message->volume = 0x80;
            message->car = 0xff;
            sub_43a3f0(9);
        }
        sub_41d070(last, 0, 0, 128, 0);
    }
}

// FUNCTION: 0x00424b70
void sub_424b70(task_t *task)
{
    s32 timer;

    timer = ++task->u.count.timer;
    if (timer == 1)
    {
        if (g_4734c8)
        {
            if (g_race.track > 0 && g_race.track < 10)
            {
                sub_442340(168, 56, 0);
            }
            else if (g_race.track > 50 && g_race.track < 60)
            {
                sub_442340(217, 202, 170);
            }
            else if (g_race.track > 70 && g_race.track < 80)
            {
                sub_442340(180, 180, 180);
            }
            else
            {
                sub_442340(0, 0, 0);
            }
        }
        else
        {
            if (g_race.track > 0 && g_race.track < 10)
            {
                g_590e24 = sub_40c8d0(168, 56, 0);
            }
            else if (g_race.track > 50 && g_race.track < 60)
            {
                g_590e24 = sub_40c8d0(217, 202, 170);
            }
            else if (g_race.track > 70 && g_race.track < 80)
            {
                g_590e24 = sub_40c8d0(180, 180, 180);
            }
            else
            {
                g_590e24 = 0;
            }
        }
    }
    if (timer == 184)
    {
        if (!g_race.unk_108)
        {
            g_race.unk_45c = g_race.unk_458 = 1;
        }
        g_race.unk_358 = 1;
        g_race.unk_35c = 0;
        g_race.camera.preset = 1000;
        sub_424790(task);
        sub_423000(2);
    }
    if (timer < 3)
    {
        sub_457bc0(&g_race.camera.distanceEase, 500);
        if (g_race.track == 2)
        {
            sub_457bc0(&g_race.camera.heightEase, 500);
        }
        else
        {
            sub_457bc0(&g_race.camera.heightEase, 300);
        }
        sub_457bc0(&g_race.camera.headingEase, 2048);
        sub_457b00(&g_race.camera);
    }
    if (timer == 3)
    {
        if (g_race.track / 10 == 2)
        {
            sub_4578d0(&g_race.camera, 300, 300, 1400, 70);
        }
        else
        {
            sub_4578d0(&g_race.camera, 300, 250, 1400, 70);
        }
    }
    if (timer == 80)
    {
        sub_4578d0(&g_race.camera, 0, 800, 0, 70);
    }
}

// FUNCTION: 0x00424d80
void sub_424d80(void)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_START;
    if (g_game->mode == 4 && !g_netActive)
    {
        task->run = sub_424b70;
    }
    else
    {
        task->run = sub_424830;
    }
    g_race.unk_358 = 0;
    task->u.count.timer = 0;
}

// FUNCTION: 0x00424dc0
void sub_424dc0(tileRef_t *ref, s16 id)
{
    s32 column;
    u16 progress;
    s32 i;
    roadTile_t *road;
    s32 row;
    sheet_t *sheet;

    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
    {
        if (sheet->hasRoad)
        {
            for (row = 0; row < sheet->rows; row++)
            {
                for (column = 0; column < sheet->columns; column++)
                {
                    road = &sheet->road[column * sheet->rows + row];
                    progress = road->progress;
                    if (road->ground != 8 && id == progress)
                    {
                        ref->sheet = sheet;
                        ref->column = column;
                        ref->row = row;
                        ref->road = &sheet->road[column * sheet->rows + row];
                        for (i = 0; i < g_race.carCount; i++)
                        {
                            g_cars[i].ground.road = ref->road;
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00424ea0
void sub_424ea0(task_t *task)
{
    s32 busy;
    s32 alive;
    s32 i;
    s16 progress;
    s16 lap;
    car_t *car;
    tileRef_t tile;
    VECTOR scale;
    soundEvent_t *message;

    car = &g_cars[g_race.unk_e0];
    if (!car->state && !task->u.point.unk_14)
    {
        sub_457e00(0, 60);
        sub_457be0(&g_race.camera, car->x / 256, car->y / 256, car->z / 256);
        sub_42d000(car);
        car->scale = g_race.unk_368;
        task->u.point.unk_14 = 1;
        sub_40da10(car);
    }
    if (--task->u.point.timer == 190)
    {
        if (g_cars[g_race.unk_e0].state)
        {
            task->u.point.timer = 191;
        }
        else
        {
            sub_43dd80(&g_cars[g_race.unk_e0]);
        }
    }
    if (task->u.point.timer == 100)
    {
        busy = 0;
        for (i = 0; i < g_race.carCount; i++)
        {
            car = &g_cars[i];
            if (!car->unk_154 && (car->state || car->unk_a8))
            {
                busy = 1;
            }
        }
        if (busy)
        {
            task->u.point.timer = 101;
        }
        else
        {
            for (i = 0; i < g_race.carCount; i++)
            {
                car = &g_cars[i];
                if (!car->unk_154)
                {
                    sub_43d740(car);
                    sub_41d070(40, car->index, 0, 128, &car->world);
                    if (g_game->mode == 4 && g_netActive)
                    {
                        message = (soundEvent_t *)g_58fcd4;
                        message->sound = 40;
                        message->volume = 0x80;
                        message->car = car->index;
                        sub_43a3f0(9);
                    }
                }
            }
            sub_44c430(&g_cars[g_race.unk_e0].world);
        }
    }
    if (task->u.point.timer == 30)
    {
        g_race.unk_364++;
        alive = 0;
        for (i = 0; i < g_race.carCount; i++)
        {
            if (!g_cars[i].unk_154 && i < g_race.unk_158)
            {
                alive++;
            }
        }
        if (g_race.track == 13 && g_4cdcb0[g_516840].pos.vy > 2747 && !g_516838)
        {
            sub_424dc0(&tile, 117);
            progress = 117;
            lap = task->u.point.car->lap;
            /* BUG: this loses the task that is running, so the timer tests below read another
               member of the mover's task. */
            task = sub_424810(TASK_10);
            task->u.mover.moving = 0;
        }
        else
        {
            tile = task->u.point.car->lastTile;
            progress = tile.road->progress;
            lap = task->u.point.car->respawnLap;
        }
        for (i = 0; i < g_race.carCount; i++)
        {
            car = &g_cars[i];
            if (!car->unk_154)
            {
                sub_412850(car, &tile, g_473518[(g_race.unk_364 + i) % alive & 7],
                           g_473528[(g_race.unk_364 + i) % alive & 7]);
                sub_444d40(car);
                sub_412300(car, car->surface);
                sub_40da10(car);
                car->scale = g_race.unk_368;
                scale.vx = car->scale;
                scale.vy = car->scale;
                scale.vz = car->scale;
                sub_44a7c0(&g_4734f8, &car->matrix);
                ScaleMatrix(&car->matrix, &scale);
                car->unk_92 = 0;
                car->unk_14c = 0;
                car->unk_224 = 0;
                car->unk_150 = 0;
                car->engineVolume = g_46de58[car->model];
                car->lastTile = tile;
                car->progress = progress;
                car->unk_176 = progress;
                car->lap = lap;
                car->checkpoint = -1;
            }
        }
        if (g_game->mode != 4 || car->index == g_592df8)
        {
            sub_41fcd0(lap);
        }
        if (sub_40dfe0(g_race.camera.targetX - g_cars[0].world.vx,
                       g_race.camera.targetY - g_cars[0].world.vy,
                       g_race.camera.targetZ - g_cars[0].world.vz) < 100000)
        {
            g_race.unk_1b4 = 1;
            sub_457e00(1, 30);
        }
        else
        {
            g_race.camera.unk_5c = 1;
            g_race.camera.preset = 1000;
            sub_4579a0(&g_race.camera, g_4d1040[START_VIEW].distance, g_4d1040[START_VIEW].height, g_4d1040[START_VIEW].heading);
        }
        g_race.unk_e0 = -1;
        g_race.unk_150 = alive;
        g_race.unk_154 = alive;
        if (g_race.unk_134)
        {
            g_race.unk_610 = -(alive / 4);
        }
        else
        {
            g_race.unk_610 = -(alive / 2);
        }
    }
    if (task->u.point.timer == 0)
    {
        g_race.unk_35c = 0;
        g_race.unk_358 = 1;
        sub_424790(task);
        for (i = 0; i < g_race.unk_158; i++)
        {
            car = &g_cars[i];
            if (!car->unk_150 && !car->unk_154)
            {
                car->speed = 0;
                car->groundSpeed = 0;
                car->velocity.vx = 0;
                car->velocity.vy = 0;
                car->velocity.vz = 0;
            }
        }
    }
}

/* Finds the first and the last of the cars at the edges of the view. */
/* Complete. Seven bytes of operand order in four comparisons differ since the shared headers
   grew; it was exact with the smaller ones. */
// FUNCTION: 0x00425420
s32 sub_425420(s16 *leader, s16 *loser, s32 a3)
{
    car_t *car;
    s32 y, i, x, highest, left, highestTie, bottom, right, top, lowest, progress, lowestTie;

    lowest = 10000;
    lowestTie = 10000;
    highest = -10000;
    highestTie = -10000;
    left = 1000000;
    top = 1000000;
    right = -1000000;
    bottom = -1000000;
    for (i = 0; i < g_race.unk_158; i++)
    {
        car = &g_cars[i];
        if (!car->unk_150)
        {
            x = car->screenX;
            if (left > x)
            {
                left = x;
            }
            y = car->screenY;
            if (top > y)
            {
                top = y;
            }
            if (right < x)
            {
                right = x;
            }
            if (bottom < y)
            {
                bottom = y;
            }
        }
    }
    for (i = 0; i < g_race.unk_158; i++)
    {
        car = &g_cars[i];
        if (!car->unk_150)
        {
            if (left == car->screenX ||
                right == car->screenX ||
                top == car->screenY ||
                bottom == car->screenY)
            {
                car->unk_c0 = 1;
            }
            else
            {
                car->unk_c0 = 0;
            }
        }
    }
    *leader = -1;
    *loser = -1;
    for (i = 0; i < g_race.unk_158; i++)
    {
        car = &g_cars[i];
        if (!car->unk_150 && !car->unk_154 && car->unk_c0)
        {
            if ((car->falling || car->unk_a8) && a3)
            {
                progress = car->lap - 1000;
            }
            else if (g_race.unk_440 == 1 && g_4f7210[car->index].busy)
            {
                progress = car->lap + 1000;
            }
            else
            {
                progress = car->lap;
            }
            if (progress < lowest)
            {
                lowest = progress;
                lowestTie = car->progress;
                *loser = i;
            }
            else if (progress == lowest &&
                     (lowestTie > car->progress ||
                      (lowestTie == car->progress && !sub_412830(car, &g_cars[*loser]))))
            {
                lowest = progress;
                lowestTie = car->progress;
                *loser = i;
            }
            if (progress > highest)
            {
                highest = progress;
                highestTie = car->progress;
                *leader = i;
            }
            else if (progress == highest &&
                     (highestTie < car->progress ||
                      (highestTie == car->progress && sub_412830(car, &g_cars[*leader]))))
            {
                highest = progress;
                highestTie = car->progress;
                *leader = i;
            }
        }
    }
    return highest >= -100;
}

// FUNCTION: 0x00425690
void sub_425690(void)
{
    s16 i;
    s16 team;
    s16 leader;
    car_t *car;
    VECTOR scale;
    s16 loser;
    task_t *task;
    soundEvent_t *message;
    s32 sameTeam;

    do
    {
        if (!g_race.unk_358 || !sub_425420(&leader, &loser, 1))
        {
            return;
        }
        if (g_race.unk_150 > 2)
        {
            sub_425a40(loser);
        }
        else
        {
            sub_45e370(loser);
            sub_45e370(leader);
            if (loser != leader)
            {
                sub_425a80(loser);
                if (g_race.unk_444 > 2)
                {
                    sub_4259b0(loser);
                }
            }
            g_race.unk_358 = 0;
            g_race.unk_e0 = leader;
            if (sub_4259b0(leader) < g_race.unk_60c && !g_race.unk_35c)
            {
                task = sub_424740();
                task->id = TASK_2;
                task->run = sub_424ea0;
                task->u.point.car = &g_cars[leader];
                task->u.point.timer = 250;
                if (g_race.unk_170)
                {
                    task->u.point.timer = 101;
                }
                task->u.point.unk_14 = 0;
                sub_425c70(leader);
            }
            else
            {
                sub_426080(leader);
                sub_426350(1);
                g_race.unk_35c = 0;
            }
            for (i = 0; i < g_race.unk_158; i++)
            {
                car = &g_cars[i];
                if (!car->unk_150 && !car->unk_154)
                {
                    car->lean.vx = 0;
                    car->lean.vy = 0;
                    RotMatrix(&car->lean, &car->matrix);
                    scale.vx = car->scale;
                    scale.vy = car->scale;
                    scale.vz = car->scale;
                    ScaleMatrix(&car->matrix, &scale);
                    car->engineVolume = 0;
                    sub_42f720(car);
                    sub_410870(car);
                    car->speed = 0;
                    car->groundSpeed = 0;
                    car->velocity.vx = 0;
                    car->velocity.vy = 0;
                    car->velocity.vz = 0;
                    car->falling = 0;
                    car->unk_92 = 0;
                }
            }
            sub_41d070(2, 0, 0, 128, 0);
            if (g_game->mode == 4 && g_netActive)
            {
                message = (soundEvent_t *)g_58fcd4;
                message->sound = 2;
                message->volume = 0x80;
                message->car = 0xff;
                sub_43a3f0(9);
            }
        }
        if (g_race.unk_150 != 2 || !g_race.unk_134)
        {
            return;
        }
        team = -1;
        sameTeam = 0;
        for (i = 0; i < g_race.unk_158; i++)
        {
            car = &g_cars[i];
            if (!car->unk_150 && !car->unk_154)
            {
                if (team < 0)
                {
                    team = i >> 1;
                }
                else if (i >> 1 == team)
                {
                    sameTeam = 1;
                }
            }
        }
    } while (sameTeam);
}

// FUNCTION: 0x00425940
s32 sub_425940(s32 player)
{
    return g_cars[player ^ 1].unk_150 != 0;
}

// FUNCTION: 0x00425960
s32 sub_425960(s32 player)
{
    s32 i;
    s32 found;
    car_t *car;

    found = 0;
    for (i = 0; i < g_race.unk_158; i++)
    {
        if ((i ^ player) & 0xfe)
        {
            car = &g_cars[i];
            if (!car->unk_150)
            {
                found = 1;
            }
        }
    }
    return found == 0;
}

// FUNCTION: 0x004259b0
s32 sub_4259b0(s32 player)
{
    s32 result;
    s32 *place;

    result = 0;
    if (g_race.unk_134)
    {
        if (sub_425940(player) || (sub_425960(player) && g_race.unk_444 == 2))
        {
            place = &g_race.unk_610;
            result = sub_420010(player, *place);
            if (++*place == 0 && !(g_race.unk_444 & 1))
            {
                (*place)++;
            }
        }
    }
    else
    {
        place = &g_race.unk_610;
        result = sub_420010(player, *place);
        if (++*place == 0 && !(g_race.unk_154 & 1))
        {
            (*place)++;
        }
    }
    return result;
}

// FUNCTION: 0x00425a40
s32 sub_425a40(s32 player)
{
    sub_425a80(player);
    if (g_race.unk_444 != 2)
    {
        sub_4259b0(player);
    }
    sub_45e370(player);
    g_race.unk_1b4 = 1;
    return --g_race.unk_150;
}

// FUNCTION: 0x00425a80
void sub_425a80(s32 player)
{
    car_t *car;

    car = &g_cars[player];
    sub_43d250(car, 2, 0x2f);
    g_cars[player].unk_14c = 1;
    g_cars[player].unk_150 = 1;
    g_cars[player].engineVolume = 0;
    sub_42f720(car);
    sub_410870(car);
    sub_42d000(car);
}

// FUNCTION: 0x00425ae0
void sub_425ae0(task_t *task)
{
    screenPoint_t pos;
    s32 timer;
    s32 y;

    if (g_4734cc)
    {
        pos.x = task->u.banner.pos.x + 160;
        pos.y = task->u.banner.pos.y + 120;
        sub_420e30(task->u.banner.sprite, &pos);
    }
    else
    {
        sub_420e30(task->u.banner.sprite, &task->u.banner.pos);
    }
    timer = ++task->u.banner.timer;
    if (g_51684c != 1 && timer < 160)
    {
        timer = task->u.banner.timer = 160;
    }
    if (timer < 27)
    {
        task->u.banner.pos.x += task->u.banner.velX / 256;
    }
    else if (timer < 160)
    {
        task->u.banner.velX += (114 - task->u.banner.pos.x) * (timer - 9) * 8;
        task->u.banner.velX = task->u.banner.velX * 5 / 6;
        task->u.banner.pos.x += (task->u.banner.velX + 128) / 256;
        y = 184;
        if (g_4734cc)
        {
            y = 368;
        }
        if (timer == 50)
        {
            if (g_race.unk_134)
            {
                sub_420bd0(g_473588[task->u.banner.player >> 1], y, task->u.banner.player);
            }
            else
            {
                sub_420bd0(sub_4097e0(task->u.banner.player), y, task->u.banner.player);
            }
        }
    }
    else if (timer == 160)
    {
        task->u.banner.velX = -2;
        sub_420c50();
    }
    else if (timer > 160)
    {
        task->u.banner.pos.x += task->u.banner.velX;
        task->u.banner.velX -= 2;
    }
    if (task->u.banner.pos.x < -200)
    {
        sub_420eb0(task->u.banner.sprite);
        sub_424790(task);
        g_race.unk_12c = 0;
        sub_423000(2);
        g_51684c = 0;
    }
}

// FUNCTION: 0x00425c70
void sub_425c70(s32 player)
{
    screenPoint_t pos = { 320, 152 };
    task_t *task;
    s16 frame;

    task = sub_424740();
    task->id = TASK_OUT;
    task->run = sub_425ae0;
    frame = g_levelData.marks->unk_1c + 1;
    task->u.banner.pos.x = pos.x;
    task->u.banner.pos.y = pos.y;
    task->u.banner.sprite = sub_420cd0(frame, &pos, ICON_VISIBLE);
    if (g_4734cc)
    {
        pos.x = task->u.banner.pos.x * 2;
        pos.y = task->u.banner.pos.y * 2;
        sub_420e30(task->u.banner.sprite, &pos);
    }
    task->u.banner.velX = -0x800;
    task->u.banner.timer = 0;
    task->u.banner.player = player;
    g_51684c = 1;
    g_race.unk_12c = 1;
    sub_423000(3);
}

// FUNCTION: 0x00425d30
void sub_425d30(task_t *task)
{
    screenPoint_t pos;
    s32 timer;
    s32 y;

    if (g_4734cc)
    {
        pos.x = task->u.banner.pos.x + 160;
        pos.y = task->u.banner.pos.y + 120;
        sub_420e30(task->u.banner.sprite, &pos);
    }
    else
    {
        sub_420e30(task->u.banner.sprite, &task->u.banner.pos);
    }
    timer = ++task->u.banner.timer;
    if (g_51684c != 2 && timer < 160)
    {
        timer = task->u.banner.timer = 160;
    }
    if (timer == 50)
    {
        y = 184;
        if (g_4734cc)
        {
            y = 368;
        }
        if (g_race.unk_134)
        {
            sub_420bd0(g_473588[task->u.banner.player >> 1], y, task->u.banner.player);
        }
        else
        {
            sub_420bd0(sub_4097e0(task->u.banner.player), y, task->u.banner.player);
        }
    }
    if (timer < 27)
    {
        task->u.banner.pos.y += task->u.banner.velY / 256;
    }
    else if (timer < 160)
    {
        task->u.banner.velY += (142 - task->u.banner.pos.y) * (timer - 9) * 8;
        task->u.banner.velY = task->u.banner.velY * 5 / 6;
        task->u.banner.pos.y += (task->u.banner.velY + 128) / 256;
        if (timer & 8)
        {
            task->u.banner.sprite->flags = ICON_VISIBLE;
        }
        else
        {
            task->u.banner.sprite->flags = 0;
        }
    }
    else if (timer == 160)
    {
        task->u.banner.sprite->flags = ICON_VISIBLE;
        task->u.banner.velY = -2;
        sub_420c50();
    }
    else if (timer > 160)
    {
        task->u.banner.pos.y += task->u.banner.velY;
        task->u.banner.velY -= 2;
    }
    if (task->u.banner.pos.y < -200)
    {
        task->u.banner.pos.y = -200;
    }
    if (timer >= 398)
    {
        sub_423000(7);
    }
    if (timer == 400)
    {
        sub_420eb0(task->u.banner.sprite);
        sub_424790(task);
        g_race.unk_10c = 1;
        sub_425f00();
        g_51684c = 0;
    }
}

// FUNCTION: 0x00425f00
void sub_425f00(void)
{
    s16 score[8];
    s16 order[8];
    s16 i;
    s16 place;
    s16 last;
    s16 current;
    s32 side;
    s16 swap;
    s32 swapped;

    for (i = 0; i < g_race.unk_444; i++)
    {
        score[i] = g_race.unk_5fc[i];
        order[i] = i;
    }
    do
    {
        swapped = 0;
        for (i = 0; i < g_race.unk_444 - 1; i++)
        {
            if (score[i + 1] > score[i])
            {
                swap = score[i];
                score[i] = score[i + 1];
                score[i + 1] = swap;
                swap = order[i];
                order[i] = order[i + 1];
                order[i + 1] = swap;
                swapped = 1;
            }
        }
    } while (swapped == 1);

    if (g_race.unk_134)
    {
        place = 0;
        last = -1;
        for (i = 0; i < g_race.unk_444; i++)
        {
            current = score[i];
            if (current != last)
            {
                place++;
            }
            side = order[i];
            g_game->players[side * 2].unk_8 = place;
            g_game->players[side * 2 + 1].unk_8 = place;
            g_cars[side * 2].place = place;
            g_cars[side * 2 + 1].place = place;
            last = current;
        }
    }
    else
    {
        place = 0;
        last = -1;
        for (i = 0; i < g_race.unk_158; i++)
        {
            current = score[i];
            if (current != last)
            {
                place++;
            }
            side = order[i];
            g_game->players[side].unk_8 = place;
            g_cars[side].place = place;
            last = current;
        }
    }
}

// FUNCTION: 0x00426080
void sub_426080(s32 player)
{
    screenPoint_t pos = { 104, -70 };
    task_t *task;
    s16 frame;

    task = sub_424810(TASK_BANNER_7);
    if (task)
    {
        task->u.banner.timer = 199;
    }
    task = sub_424740();
    task->id = TASK_WIN;
    task->run = sub_425d30;
    frame = g_levelData.marks->unk_1c + 2;
    task->u.banner.pos.x = pos.x;
    task->u.banner.pos.y = pos.y;
    task->u.banner.sprite = sub_420cd0(frame, &pos, ICON_VISIBLE);
    if (g_4734cc)
    {
        pos.x = task->u.banner.pos.x * 2;
        pos.y = task->u.banner.pos.y * 2;
        sub_420e30(task->u.banner.sprite, &pos);
    }
    task->u.banner.velY = 0x800;
    task->u.banner.timer = 0;
    task->u.banner.player = player;
    g_51684c = 2;
    sub_423000(4);
}

// FUNCTION: 0x00426150
void sub_426150(task_t *task)
{
    car_t *car;
    s32 i;

    if (g_game->mode == 4 && !g_netActive)
    {
        task->u.finish.timer--;
    }
    else
    {
        car = &g_cars[g_race.unk_e0];
        if (!car->state && !task->u.finish.followed && task->u.finish.follow == 1)
        {
            sub_457e00(0, 60);
            sub_457be0(&g_race.camera, car->x / 256, car->y / 256, car->z / 256);
            sub_42d000(car);
            car->scale = g_race.unk_368;
            task->u.finish.followed = 1;
            sub_40da10(car);
        }
        if (--task->u.finish.timer == 190)
        {
            if (g_cars[g_race.unk_e0].state)
            {
                task->u.finish.timer = 191;
            }
            else if (g_game->mode == 4 && g_game->unk_6e == 1)
            {
                for (i = 0; i < g_race.carCount; i++)
                {
                    if (g_cars[i].place == 1)
                    {
                        sub_43e270(&g_cars[i]);
                        break;
                    }
                }
            }
            else if (((g_cars[g_race.unk_e0].place == 1 || g_race.unk_e4 == 1) && !g_race.unk_e8) ||
                       (g_race.unk_e8 && sub_43cc70() > g_cars[0].finishTime))
            {
                sub_43e270(&g_cars[g_race.unk_e0]);
                sub_427930();
                sub_45f300(0);
                sub_45f020();
                sub_45ce60(112);
                if (g_game->mode == 4 && g_netActive)
                {
                    sub_43a3f0(16);
                }
            }
        }
    }
    g_race.camera.heading -= 20;
    if (task->u.finish.timer == -1000)
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x00426350
void sub_426350(s32 follow)
{
    task_t *task;
    car_t *car;

    task = sub_424740();
    task->id = TASK_FINISH;
    task->run = sub_426150;
    task->u.finish.timer = 250;
    task->u.finish.followed = 0;
    task->u.finish.follow = follow;
    sub_4578d0(&g_race.camera, 400, 400, 512, 70);
    g_race.camera.unk_60 = 1;
    if (g_game->mode != 4 || g_netActive)
    {
        car = &g_cars[g_race.unk_e0];
        car->unk_28 = 0;
        sub_42d000(car);
        sub_40da10(car);
    }
    g_race.unk_128 = 1;
}

// FUNCTION: 0x004263f0
void sub_4263f0(task_t *task)
{
    screenPoint_t pos;
    s32 timer;

    if (g_4734cc)
    {
        pos.x = task->u.banner.pos.x + 160;
        pos.y = task->u.banner.pos.y + 120;
        sub_420e30(task->u.banner.sprite, &pos);
    }
    else
    {
        sub_420e30(task->u.banner.sprite, &task->u.banner.pos);
    }
    timer = ++task->u.banner.timer;
    if (g_game->mode == 4 && !g_netActive)
    {
        if ((g_592e00 != 6 || g_51684c != 3) && timer < 160)
        {
            timer = task->u.banner.timer = 160;
        }
    }
    else if ((!g_race.unk_35c || g_51684c != 3) && timer < 160)
    {
        timer = task->u.banner.timer = 160;
    }
    if (timer < 27)
    {
        task->u.banner.pos.y += task->u.banner.velY / 256;
    }
    else if (timer < 160)
    {
        task->u.banner.velY += (142 - task->u.banner.pos.y) * (timer - 9) * 8;
        task->u.banner.velY = task->u.banner.velY * 5 / 6;
        task->u.banner.pos.y += (task->u.banner.velY + 128) / 256;
        if (timer & 8)
        {
            task->u.banner.sprite->flags = ICON_VISIBLE;
        }
        else
        {
            task->u.banner.sprite->flags = 0;
        }
    }
    else if (timer == 160)
    {
        task->u.banner.sprite->flags = ICON_VISIBLE;
        task->u.banner.velY = -2;
        if (g_592e00 == 6)
        {
            sub_423000(2);
        }
    }
    else if (timer > 160)
    {
        task->u.banner.pos.y += task->u.banner.velY;
        task->u.banner.velY -= 2;
    }
    if (task->u.banner.pos.y < -200)
    {
        task->u.banner.pos.y = -200;
    }
    if (timer == 200)
    {
        sub_420eb0(task->u.banner.sprite);
        sub_424790(task);
        g_51684c = 0;
    }
}

// FUNCTION: 0x004265a0
void sub_4265a0(void)
{
    screenPoint_t pos = { 104, -70 };
    task_t *task;
    s16 frame;

    task = sub_424740();
    task->id = TASK_BANNER_7;
    task->run = sub_4263f0;
    frame = g_levelData.marks->unk_1c;
    task->u.banner.pos.x = pos.x;
    task->u.banner.pos.y = pos.y;
    task->u.banner.sprite = sub_420cd0(frame, &pos, ICON_VISIBLE);
    if (g_4734cc)
    {
        pos.x = task->u.banner.pos.x * 2;
        pos.y = task->u.banner.pos.y * 2;
        sub_420e30(task->u.banner.sprite, &pos);
    }
    task->u.banner.velY = 0x800;
    task->u.banner.timer = 0;
    g_51684c = 3;
    sub_423000(6);
}

// FUNCTION: 0x00426650
void sub_426650(task_t *task)
{
    screenPoint_t pos;
    s32 timer;

    if (g_4734cc)
    {
        pos.x = task->u.banner.pos.x + 160;
        pos.y = task->u.banner.pos.y + 120;
        sub_420e30(task->u.banner.sprite, &pos);
    }
    else
    {
        sub_420e30(task->u.banner.sprite, &task->u.banner.pos);
    }
    timer = ++task->u.banner.timer;
    if (g_game->mode == 4 && !g_netActive)
    {
        if ((g_592e00 != 5 || g_51684c != 4) && timer < 120)
        {
            timer = task->u.banner.timer = 120;
        }
    }
    else if ((g_race.unk_440 > 1 || g_51684c != 4) && timer < 120)
    {
        timer = task->u.banner.timer = 120;
    }
    if (timer < 27)
    {
        task->u.banner.pos.y += task->u.banner.velY / 256;
    }
    else if (timer < 120)
    {
        task->u.banner.velY += (142 - task->u.banner.pos.y) * (timer - 9) * 8;
        task->u.banner.velY = task->u.banner.velY * 5 / 6;
        task->u.banner.pos.y += (task->u.banner.velY + 128) / 256;
        if (timer & 8)
        {
            if (!(timer & 7))
            {
                sub_41d070(48, 0, 0, 128, 0);
            }
            task->u.banner.sprite->flags = ICON_VISIBLE;
        }
        else
        {
            task->u.banner.sprite->flags = 0;
        }
    }
    else if (timer == 120)
    {
        if (g_592e00 == 5)
        {
            sub_423000(2);
        }
        task->u.banner.sprite->flags = ICON_VISIBLE;
        task->u.banner.velY = -2;
    }
    else if (timer > 120)
    {
        task->u.banner.pos.y += task->u.banner.velY;
        task->u.banner.velY -= 2;
    }
    if (task->u.banner.pos.y < -200)
    {
        task->u.banner.pos.y = -200;
    }
    if (timer == 160)
    {
        sub_420eb0(task->u.banner.sprite);
        sub_424790(task);
        g_51684c = 0;
    }
}

// FUNCTION: 0x00426810
void sub_426810(void)
{
    screenPoint_t pos = { 104, -70 };
    task_t *task;

    task = sub_424740();
    task->id = TASK_BANNER_24;
    task->run = sub_426650;
    task->u.banner.sprite = sub_420cd0(g_levelData.marks->unk_1c + 3, &pos, ICON_VISIBLE);
    task->u.banner.pos.x = pos.x;
    task->u.banner.pos.y = pos.y;
    if (g_4734cc)
    {
        pos.x = task->u.banner.pos.x * 2;
        pos.y = task->u.banner.pos.y * 2;
        sub_420e30(task->u.banner.sprite, &pos);
    }
    task->u.banner.velY = 0x800;
    task->u.banner.timer = 0;
    g_51684c = 4;
    sub_423000(5);
}

// FUNCTION: 0x004268c0
void sub_4268c0(task_t *task)
{
    if (--task->u.count.timer == 0)
    {
        sub_41fdf0();
        sub_424790(task);
    }
}

// FUNCTION: 0x004268e0
void sub_4268e0(void)
{
    task_t *task;

    if (g_race.unk_e4 != 1 && g_game->mode != 4)
    {
        task = sub_424810(TASK_4);
        if (!task)
        {
            task = sub_424740();
            task->id = TASK_4;
            task->run = sub_4268c0;
        }
        task->u.count.timer = 180;
        sub_41fd20();
    }
}

// FUNCTION: 0x00426930
void sub_426930(task_t *task)
{
    s32 timer;

    timer = --task->u.blink.timer;
    if (timer == 0)
    {
        task->u.blink.sprite->u.gfx =
            &g_levelData.images[(u16)(g_levelData.marks->unk_54 + task->u.blink.frame + 8)];
        sub_424790(task);
    }
    else if (timer & 8)
    {
        task->u.blink.sprite->u.gfx =
            &g_levelData.images[(u16)(g_levelData.marks->unk_54 + task->u.blink.frame + 8)];
    }
    else
    {
        task->u.blink.sprite->u.gfx =
            &g_levelData.images[(u16)(g_levelData.marks->unk_54 + task->u.blink.altFrame + 8)];
    }
}

// FUNCTION: 0x004269c0
void sub_4269c0(s32 frame, s32 altFrame, icon_t *sprite, s32 a4)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_BLINK_SPRITE;
    task->run = sub_426930;
    task->u.blink.timer = 120;
    task->u.blink.sprite = sprite;
    task->u.blink.unk_18 = a4;
    task->u.blink.frame = frame;
    task->u.blink.altFrame = altFrame;
}

// FUNCTION: 0x00426a00
void sub_426a00(task_t *task)
{
    if (--task->u.tile.timer == 0)
    {
        sub_420410(task->u.tile.x, task->u.tile.y, task->u.tile.state);
        sub_424790(task);
    }
    else if (g_516844 & 8)
    {
        sub_420410(task->u.tile.x, task->u.tile.y, 0);
    }
    else
    {
        sub_420410(task->u.tile.x, task->u.tile.y, 1);
    }
}

// FUNCTION: 0x00426a60
void sub_426a60(s32 x, s32 y, s32 state)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_BLINK_TILE;
    task->run = sub_426a00;
    task->u.tile.timer = 120;
    task->u.tile.x = x;
    task->u.tile.y = y;
    task->u.tile.state = state;
}

// FUNCTION: 0x00426aa0
void sub_426aa0(task_t *task)
{
    if (task->u.delayed.timer < 3 && task->u.delayed.arg == 999)
    {
        sub_423000(7);
    }
    if (--task->u.delayed.timer == 0)
    {
        sub_424790(task);
        task->u.delayed.call(task->u.delayed.arg);
    }
}

// FUNCTION: 0x00426ae0
void sub_426ae0(s32 timer, void (*call)(s32 arg), s32 arg)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_CALL;
    task->run = sub_426aa0;
    task->u.delayed.timer = timer;
    task->u.delayed.call = call;
    task->u.delayed.arg = arg;
}

// FUNCTION: 0x00426b10
void sub_426b10(task_t *task)
{
    s32 angle;
    sheet_t *sheet;
    s32 onSheet;
    s32 offSheet;
    s32 inRange;
    car_t *car;
    sheet_t *carSheet;
    s32 i;

    if (g_game->mode == 4 && !g_netActive)
    {
        return;
    }
    sheet = task->u.mover.sheet;
    inRange = 0;
    onSheet = 0;
    offSheet = 0;
    for (i = 0; i < g_race.unk_158; i++)
    {
        if (g_cars[i].unk_150 == 0)
        {
            car = &g_cars[i];
            angle = car->unk_176;
            carSheet = car->sheet;
            if (carSheet == sheet)
            {
                onSheet = 1;
            }
            if (carSheet != sheet)
            {
                offSheet = 1;
            }
            if (angle <= 114 && angle > 10)
            {
                inRange = 1;
            }
        }
    }
    if ((!task->u.mover.unk_34 && inRange && !onSheet) || g_51683c)
    {
        sub_426c90(task);
        g_51683c = 0;
    }
    if (!offSheet && task->u.mover.steps > task->u.mover.step)
    {
        task->u.mover.moving = 1;
        task->u.mover.unk_34 = 0;
    }
    if (task->u.mover.moving && g_race.unk_358)
    {
        g_4cdcb0[task->u.mover.object].pos.vy += 3;
        sheet->movement.vx = 0;
        sheet->movement.vy = 3;
        sheet->movement.vz = 0;
        if (++task->u.mover.step == task->u.mover.steps)
        {
            sheet->movement.vx = 0;
            sheet->movement.vy = 0;
            sheet->movement.vz = 0;
            task->u.mover.moving = 0;
        }
    }
    else
    {
        sheet->movement.vx = 0;
        sheet->movement.vy = 0;
        sheet->movement.vz = 0;
    }
    if (!task->u.mover.moving && !task->u.mover.unk_34)
    {
        g_516838 = 1;
    }
    else
    {
        g_516838 = 0;
    }
}

// FUNCTION: 0x00426c90
void sub_426c90(task_t *task)
{
    sheet_t *sheet;

    if (g_game->mode == 4 && !g_netActive)
    {
        return;
    }
    sheet = task->u.mover.sheet;
    sheet->position.vx = task->u.mover.start.vx;
    sheet->position.vy = task->u.mover.start.vy;
    sheet->position.vz = task->u.mover.start.vz;
    g_4cdcb0[task->u.mover.object].pos.vx = task->u.mover.objectStart.vx;
    g_4cdcb0[task->u.mover.object].pos.vy = task->u.mover.objectStart.vy;
    g_4cdcb0[task->u.mover.object].pos.vz = task->u.mover.objectStart.vz;
    task->u.mover.moving = 0;
    task->u.mover.step = 0;
    task->u.mover.unk_34 = 1;
    sheet->movement.vx = 0;
    sheet->movement.vy = 0;
    sheet->movement.vz = 0;
    g_516838 = 0;
    g_51683c = 0;
}

// FUNCTION: 0x00426d40
void sub_426d40(sheet_t *sheet, s16 x, s16 y, s16 z, s16 steps,
                s32 objectX, s32 objectY, s32 objectZ)
{
    SVECTOR rotation = { 0, 0, -330 };
    SVECTOR start = { 7463, 1658, 250 };
    SVECTOR objectPos;
    task_t *task;

    task = sub_424740();
    task->id = TASK_10;
    task->run = sub_426b10;
    task->u.mover.sheet = sheet;
    task->u.mover.unk_10.vx = x;
    task->u.mover.unk_10.vy = y;
    task->u.mover.unk_10.vz = z;
    task->u.mover.steps = steps;
    sheet->position.vx = start.vx;
    sheet->position.vy = start.vy;
    sheet->position.vz = start.vz;
    task->u.mover.start.vx = start.vx;
    task->u.mover.start.vy = start.vy;
    task->u.mover.start.vz = start.vz;
    objectPos.vx = objectX;
    objectPos.vy = objectY;
    objectPos.vz = objectZ;
    task->u.mover.objectStart.vx = objectPos.vx;
    task->u.mover.objectStart.vy = objectPos.vy;
    task->u.mover.objectStart.vz = objectPos.vz;
    task->u.mover.object = sub_41c380(36, &objectPos, &rotation, 0, 0, 0);
    g_516840 = task->u.mover.object;
    g_4cdcb0[g_516840].unk_54 = 30;
    sub_426c90(task);
}

// FUNCTION: 0x00426e60
void sub_426e60(task_t *task)
{
    car_t *car;
    sprite_t *sprite;
    s32 timer;
    imageBases_t *bases;

    timer = task->u.spin.timer++;
    car = task->u.spin.car;
    if (car->unk_a0)
    {
        sub_44e0f0(&car->world, car);
        sub_44e0f0(&car->world, car);
        sub_44e0f0(&car->world, car);
        sub_44e0f0(&car->world, car);
    }
    if (timer == 15)
    {
        sub_4132b0(car);
    }
    sprite = task->u.spin.sprite;
    sprite->position.vx = car->world.vx;
    sprite->position.vy = car->world.vy;
    sprite->position.vz = car->world.vz;
    if (++task->u.spin.frame == 16)
    {
        task->u.spin.frame = 0;
    }
    bases = g_levelData.marks;
    sub_408cd0(sprite, task->u.spin.frame / 2 + bases->unk_4 + 12);
    if (timer == 30)
    {
        sub_424790(task);
        sub_408f00(sprite);
        car->unk_b0 = 0;
    }
}

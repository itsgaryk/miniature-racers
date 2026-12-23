/* racesetup.c -- the start grid, messages, effects and per-track settings */
#include "racesetup.h"

// FUNCTION: 0x00427110
void sub_427110(gridTask_t *task)
{
    int i;

    if (task->delay == 0)
    {
        i = task->index;
        while (g_4f7214[i].active == 0)
        {
            if (++i == g_50d2b4)
            {
                sub_424790(task);
                return;
            }
        }
        g_4f7214[i].object = sub_44e540(&task->unk_c, i);
        i++;
        if (i == g_50d2b4 || g_50d2a8 != 1)
        {
            for (; i < g_50d2b4; i++)
            {
                g_4f7214[i].object = 0;
            }
            sub_424790(task);
            return;
        }
        task->delay = 0;
        task->index = i;
    }
    if (++task->delay == 10)
    {
        task->delay = 0;
    }
}

// FUNCTION: 0x004271d0
void sub_4271d0(s32 a, s32 b, s32 c)
{
    gridTask_t *task;

    task = sub_424740();
    task->task.type = 14;
    task->task.update = sub_427110;
    task->delay = 0;
    task->unk_c = a;
    task->unk_10 = b;
    task->unk_14 = c;
    task->index = 0;
}

// FUNCTION: 0x00427210
void sub_427210(gridTask_t *task)
{
    int i;

    if (task->delay == 0)
    {
        i = task->index;
        while (g_4f7214[i].active == 0)
        {
            if (++i == g_50d2b4)
            {
                sub_424790(task);
                return;
            }
        }
        if (g_4f7214[i].object)
        {
            g_4f7214[i].object->unk_28 = -12000;
            g_4f7214[i].object->quad->unk_6e = 1;
            i++;
        }
        if (i == g_50d2b4 || g_50d2a8 != 1)
        {
            sub_424790(task);
        }
        task->delay = 0;
        task->index = i;
    }
    if (++task->delay == 10)
    {
        task->delay = 0;
    }
}

// FUNCTION: 0x004272b0
void sub_4272b0(void)
{
    gridTask_t *task;

    task = sub_424740();
    task->task.type = 15;
    task->task.update = sub_427210;
    task->delay = 0;
    task->index = 0;
}

// FUNCTION: 0x004272d0
void sub_4272d0(goTask_t *task)
{
    task->time += 32;
    if (g_50d1d8 < 12000)
    {
        if (g_50d600)
        {
            sub_45e3e0();
            g_50d380 = 0;
        }
    }
    else if (!g_50d600)
    {
        sub_45e3d0();
        sub_427a30();
        g_50d380 = 1;
        sub_4577a0(&g_50d1c4, 0);
    }
}

// FUNCTION: 0x00427330
void sub_427330(void)
{
    goTask_t *task;

    task = sub_424740();
    task->task.type = 16;
    task->task.update = sub_4272d0;
    task->time = 0;
}

// FUNCTION: 0x00427350
void sub_427350(fadeTask_t *task)
{
    if (task->frames > task->frame++)
    {
        task->level += task->step;
        if (task->level < 0)
        {
            task->level = 0;
        }
        if (task->level > 255)
        {
            task->level = 255;
        }
        sub_41d360(127 - task->level / 2, 129 - task->level);
    }
    else
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x004273f0
void sub_4273f0(pushTask_t *task)
{
    car_t *car;

    car = task->car;
    car->unk_94 = 1;
    car->unk_21c += 100;
    if (g_50d52c < car->unk_21c)
    {
        car->unk_21c = g_50d52c;
        sub_424790(task);
    }
}

// FUNCTION: 0x00427430
void sub_427430(car_t *car)
{
    pushTask_t *task;

    task = sub_424740();
    task->task.type = 18;
    task->task.update = sub_4273f0;
    task->car = car;
}

// FUNCTION: 0x00427450
void sub_427450(smokeTask_t *task)
{
    sub_408cd0(task->quads[0], g_5940f8->unk_2c + (task->frame >> 2));
    sub_408cd0(task->quads[1], g_5940f8->unk_2c + (task->frame >> 2));
    if (++task->frame >= 16)
    {
        task->frame = 0;
    }
    if (--task->life == 0)
    {
        sub_408f00(task->quads[0]);
        sub_408f00(task->quads[1]);
        sub_41d350(task->channel, 0);
        sub_424790(task);
        g_516850[task->slot] = 0;
    }
}

// FUNCTION: 0x004274e0
smokeTask_t *sub_4274e0(spawn_t *spawn)
{
    smokeTask_t *task;
    s16 tile;
    vec3_t pos;

    task = sub_424740();
    task->task.type = 20;
    task->task.update = sub_427450;
    task->life = 20;
    task->frame = 0;
    tile = g_5940f8->unk_2c;
    g_46eb80.vz = spawn->angle - 0x400;
    pos.vx = spawn->x + sub_4295b0(spawn->angle + 0xf0) * 190 / 4096;
    pos.vy = spawn->y + sub_429550(spawn->angle + 0xf0) * 190 / 4096;
    pos.vz = -50;
    task->quads[0] = sub_408630(tile, &pos, &g_46eb80, 100, 100, &g_46eb88, 0, 1, 0);
    pos.vx = spawn->x + sub_4295b0(spawn->angle - 0xf0) * 190 / 4096;
    pos.vy = spawn->y + sub_429550(spawn->angle - 0xf0) * 190 / 4096;
    pos.vz = -50;
    task->quads[1] = sub_408630(tile, &pos, &g_46eb80, 100, 100, &g_46eb88, 0, 1, 0);
    task->slot = spawn->slot;
    return task;
}

// FUNCTION: 0x00427640
void sub_427640(dropTask_t *task)
{
    int value;

    task->value -= 90;
    value = task->value;
    if (value < 0)
    {
        value = 0;
    }
    task->car->unk_24a = value;
    if (task->value <= 0)
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x00427670
void sub_427670(car_t *car)
{
    dropTask_t *task;

    task = sub_424740();
    task->task.type = 21;
    task->task.update = sub_427640;
    task->value = car->unk_24a;
    task->car = car;
}

// FUNCTION: 0x004276a0
void sub_4276a0(countTask_t *task)
{
    int frames;

    frames = --task->frames;
    if ((frames & 15) == 15)
    {
        sub_420bd0("COME FIRST", g_4734dc / 3 - 16, -1);
        sub_420bd0("TO WIN GROUP", g_4734dc / 3, -1);
    }
    if ((frames & 15) == 7)
    {
        sub_420c50();
    }
    if (frames <= 0)
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x00427710
void sub_427710(void)
{
    countTask_t *task;

    task = sub_424740();
    task->task.type = 28;
    task->task.update = sub_4276a0;
    task->frames = 160;
}

// FUNCTION: 0x00427730
void sub_427730(countTask_t *task)
{
    int frames;

    frames = --task->frames;
    if ((frames & 7) == 7)
    {
        sub_420bd0("TURBO START!!!", g_4734dc * 2 / 3, -1);
    }
    if ((frames & 7) == 3)
    {
        sub_420c50();
    }
    if (frames <= 0)
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x00427790
void sub_427790(void)
{
    countTask_t *task;

    task = sub_424740();
    task->task.type = 28;
    task->task.update = sub_427730;
    task->frames = 64;
}

// FUNCTION: 0x004277b0
void sub_4277b0(soundTask_t *task)
{
    if (task->channel == -1)
    {
        task->channel = sub_41d140(0, task->sample, task->pitch, 0, task->volume, &task->pos);
    }
    else
    {
        sub_41d250(task->channel, 0, &task->pos, task->volume);
    }
}

// FUNCTION: 0x004277f0
void sub_4277f0(s16 sample, s16 pitch, s16 volume, vec3_t *pos)
{
    soundTask_t *task;

    task = sub_424740();
    task->task.type = 22;
    task->task.update = sub_4277b0;
    task->volume = volume;
    task->channel = -1;
    task->sample = sample;
    task->pitch = pitch;
    task->pos.vx = pos->vx;
    task->pos.vy = pos->vy;
    task->pos.vz = pos->vz;
}

// FUNCTION: 0x004278b0
void sub_4278b0(void)
{
    task_t *task;

    task = sub_424740();
    task->type = 27;
    task->update = sub_427840;
}

// FUNCTION: 0x004278d0
void sub_4278d0(soundTask_t *task)
{
    sub_41d2d0(&task->pos, task->volume, task->volume / 16);
}

// FUNCTION: 0x004278f0
void sub_4278f0(s16 volume, vec3_t *pos)
{
    soundTask_t *task;

    task = sub_424740();
    task->task.type = 22;
    task->task.update = sub_4278d0;
    task->volume = volume;
    task->pos.vx = pos->vx;
    task->pos.vy = pos->vy;
    task->pos.vz = pos->vz;
}

// FUNCTION: 0x00427930
void sub_427930(void)
{
    void *task;

    task = sub_424810(22);
    if (task)
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x00427950
void sub_427950(sirenTask_t *task)
{
    siren_t *siren;
    int period;

    siren = &task->siren;
    if (siren->volume <= 0)
    {
        siren->pitch = (sub_409b00() - 0x4000) / 32 + 0x1c00;
        siren->volumeStep = sub_409b00() / 500 + 50;
        siren->volumeMax = sub_409b00() / 4 + 1000;
        period = siren->volumeMax * 2 / siren->volumeStep;
        siren->pitchStep = (sub_409b00() - 0x4000) / 16 / period;
        siren->volume = 0;
    }
    sub_41d250(siren->channel, 0, 0, siren->volume);
    sub_41d230(siren->channel, 0, siren->pitch);
    siren->volume += siren->volumeStep;
    if (siren->volume > siren->volumeMax)
    {
        siren->volumeStep = -siren->volumeStep;
    }
    siren->pitch += siren->pitchStep;
    if (g_50d1d8 < 12000)
    {
        sub_427a80();
    }
}

// FUNCTION: 0x00427a30
void sub_427a30(void)
{
    sirenTask_t *task;

    task = sub_424740();
    task->task.type = 23;
    task->task.update = sub_427950;
    task->siren.volume = 0;
    task->siren.channel = sub_41d140(0, 55, 0, 24, 0, 0);
    task->siren.channel2 = sub_41d140(0, 56, 0, -14, 90, 0);
}

// FUNCTION: 0x00427a80
void sub_427a80(void)
{
    sirenTask_t *task;

    task = sub_424810(23);
    if (task)
    {
        sub_41d350(task->siren.channel2, 0);
        sub_41d350(task->siren.channel, 0);
        sub_424790(task);
    }
}

// FUNCTION: 0x00427ab0
void sub_427ab0(void)
{
    sub_4297e0();
}

// FUNCTION: 0x00427ac0
void sub_427ac0(void)
{
    task_t *task;

    task = sub_424740();
    task->type = 13;
    task->update = sub_427ab0;
}

// FUNCTION: 0x00427c00
void sub_427c00(s32 unused)
{
    scrollTask_t *task;

    task = sub_424740();
    task->task.update = sub_427ae0;
    task->unk_10 = unused;
    task->count = 0;
    g_590e28 = g_5940f8->unk_0;
    g_590e20 = 0;
}

// FUNCTION: 0x00427c30
void sub_427c30(void)
{
    if (++g_46eb8c > 28)
    {
        g_46eb8c = 0;
    }
}

// FUNCTION: 0x00427c50
void sub_427c50(void)
{
    task_t *task;

    task = sub_424740();
    task->update = sub_427c30;
}

// FUNCTION: 0x00427c60
void sub_427c60(s16 x, s16 y, int z)
{
    g_50d5ac.r = x;
    g_50d5ac.g = y;
    g_50d5ac.b = z;
}

// FUNCTION: 0x00427c80
void sub_427c80(s16 x, s16 y, int z)
{
    g_50d5b2.r = x;
    g_50d5b2.g = y;
    g_50d5b2.b = z;
}

// FUNCTION: 0x00427ca0
void sub_427ca0(s16 x, s16 y, int z)
{
    g_50d5b8.r = x;
    g_50d5b8.g = y;
    g_50d5b8.b = z;
}

// FUNCTION: 0x00427cc0
void sub_427cc0(s16 x, s16 y, int z)
{
    g_50d5be.r = x;
    g_50d5be.g = y;
    g_50d5be.b = z;
}

// FUNCTION: 0x00427ce0
void sub_427ce0(int x, int y, int z)
{
    x += 32;
    x *= 32;
    x += y;
    x *= 32;
    x += z;
    g_50d5c8 = x;
}

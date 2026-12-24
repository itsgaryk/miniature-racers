/* racesetup.c -- the start of a race: tasks for the grid, messages and sounds, lights, and what is
   special about each track */

#include "racecamera.h"
#include "racesetup.h"
#include "gamemath.h"
#include "loader.h"
#include "music.h"
#include "overlay.h"
#include "trackcol.h"

// GLOBAL: 0x0046eb50
SVECTOR g_46eb50 = { 0, 0, 0, 0 };
// GLOBAL: 0x0046eb58
color_t g_46eb58 = { 200, 200, 200, 0 };
// GLOBAL: 0x0046eb60
SVECTOR g_46eb60 = { 0, 0, 0, 0 };
// GLOBAL: 0x0046eb68
color_t g_46eb68 = { 200, 200, 200, 0 };
// GLOBAL: 0x0046eb80
SVECTOR g_46eb80 = { 0, 0, 0, 0 };
// GLOBAL: 0x0046eb88
color_t g_46eb88 = { 200, 200, 200, 0 };
// GLOBAL: 0x0046eb8c
s8 g_46eb8c = 0;

// GLOBAL: 0x0050d1c4
race_t g_race;
// GLOBAL: 0x00516850
task_t *g_516850[8];
// GLOBAL: 0x00590e20
s32 g_590e20;
// GLOBAL: 0x00590e28
s32 g_590e28;

// FUNCTION: 0x00426f30
void sub_426f30(car_t *car)
{
    task_t *task;
    s16 image;

    task = sub_424740();
    task->id = TASK_SPIN;
    task->run = sub_426e60;
    task->u.spin.timer = 0;
    task->u.spin.car = car;
    task->u.spin.frame = 0;
    image = g_levelData.marks->unk_4 + 12;
    task->u.spin.sprite = sub_408630(image, &car->world, &g_46eb50, 100, 100, &g_46eb58, 1, 1, 0);
    car->unk_b0 = 1;
    sub_41d070(57, car->index, 0, 128, &car->world);
}

// FUNCTION: 0x00426fb0
void sub_426fb0(task_t *task)
{
    car_t *car;
    sprite_t *sprite;
    s32 timer;
    s32 level;
    color_t color;

    timer = task->u.spin.timer++;
    car = task->u.spin.car;
    if (car->unk_a0)
    {
        sub_44e320(&car->world, car);
    }
    sprite = task->u.spin.sprite;
    sprite->position.vx = car->world.vx;
    sprite->position.vy = car->world.vy;
    sprite->position.vz = car->world.vz;
    if (timer < 15)
    {
        level = timer * 12;
    }
    else
    {
        level = (30 - timer) * 12;
    }
    SET_RGB(color, level, level >> 1, level >> 1);
    sub_408e40(sprite, &color);
    sprite->rotation.vz += 200;
    sprite->unk_96 = -50;
    if (timer == 30)
    {
        sub_424790(task);
        sub_408f00(sprite);
    }
}

// FUNCTION: 0x00427060
void sub_427060(car_t *car)
{
    task_t *task;
    s16 image;

    task = sub_424740();
    task->id = TASK_FLASH;
    task->run = sub_426fb0;
    task->u.spin.timer = 0;
    task->u.spin.car = car;
    image = g_levelData.marks->unk_4 + 2;
    task->u.spin.sprite = sub_408630(image, &car->world, &g_46eb60, 100, 100, &g_46eb68, 1, 1, 4);
}

// FUNCTION: 0x004270c0
void sub_4270c0(void)
{
    int i;
    car_t *car;

    if (g_freeTaskCount > 10)
    {
        for (i = 0; i < g_race.carCount; i++)
        {
            car = &g_cars[i];
            if (!car->unk_150 && !car->finished)
            {
                sub_427060(car);
            }
        }
    }
}

// FUNCTION: 0x00427110
void sub_427110(task_t *task)
{
    int i;

    if (task->u.drop.timer == 0)
    {
        i = task->u.drop.car;
        while (g_4f7210[i].busy == 0)
        {
            if (++i == g_race.carCount)
            {
                sub_424790(task);
                return;
            }
        }
        g_4f7210[i].effect = sub_44e540(&task->u.drop.pos, i);
        i++;
        if (i == g_race.carCount || g_race.unk_e4 != 1)
        {
            for (; i < g_race.carCount; i++)
            {
                g_4f7210[i].effect = 0;
            }
            sub_424790(task);
            return;
        }
        task->u.drop.timer = 0;
        task->u.drop.car = i;
    }
    if (++task->u.drop.timer == 10)
    {
        task->u.drop.timer = 0;
    }
}

// FUNCTION: 0x004271d0
void sub_4271d0(s32 x, s32 y, s32 z)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_DROP;
    task->run = sub_427110;
    task->u.drop.timer = 0;
    task->u.drop.pos.vx = x;
    task->u.drop.pos.vy = y;
    task->u.drop.pos.vz = z;
    task->u.drop.car = 0;
}

// FUNCTION: 0x00427210
void sub_427210(task_t *task)
{
    int i;

    if (task->u.drop.timer == 0)
    {
        i = task->u.drop.car;
        while (g_4f7210[i].busy == 0)
        {
            if (++i == g_race.carCount)
            {
                sub_424790(task);
                return;
            }
        }
        if (g_4f7210[i].effect)
        {
            g_4f7210[i].effect->velocity.vz = -12000;
            g_4f7210[i].effect->u.drop.sprite->visible = 1;
            i++;
        }
        if (i == g_race.carCount || g_race.unk_e4 != 1)
        {
            sub_424790(task);
        }
        task->u.drop.timer = 0;
        task->u.drop.car = i;
    }
    if (++task->u.drop.timer == 10)
    {
        task->u.drop.timer = 0;
    }
}

// FUNCTION: 0x004272b0
void sub_4272b0(void)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_PUSH_DOWN;
    task->run = sub_427210;
    task->u.drop.timer = 0;
    task->u.drop.car = 0;
}

// FUNCTION: 0x004272d0
void sub_4272d0(task_t *task)
{
    task->u.clock.time += 32;
    if (g_race.camera.targetX < 12000)
    {
        if (g_race.unk_43c)
        {
            sub_45e3e0();
            g_race.unk_1bc = 0;
        }
    }
    else if (!g_race.unk_43c)
    {
        sub_45e3d0();
        sub_427a30();
        g_race.unk_1bc = 1;
        sub_4577a0(&g_race.camera, 0);
    }
}

// FUNCTION: 0x00427330
void sub_427330(void)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_16;
    task->run = sub_4272d0;
    task->u.clock.time = 0;
}

// FUNCTION: 0x00427350
void sub_427350(task_t *task)
{
    if (task->u.fade.frames > task->u.fade.frame++)
    {
        task->u.fade.level += task->u.fade.step;
        if (task->u.fade.level < 0)
        {
            task->u.fade.level = 0;
        }
        if (task->u.fade.level > 255)
        {
            task->u.fade.level = 255;
        }
        sub_41d360(127 - task->u.fade.level / 2, 129 - task->u.fade.level);
    }
    else
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x004273b0
void sub_4273b0(s32 step, s32 frames)
{
    task_t *task;
    u16 level;

    task = sub_424740();
    task->id = TASK_FADE;
    task->run = sub_427350;
    task->u.fade.step = step;
    task->u.fade.frame = 0;
    task->u.fade.frames = frames;
    if (step >= 0)
    {
        level = 0;
    }
    else
    {
        level = 255;
    }
    task->u.fade.level = level;
}

// FUNCTION: 0x004273f0
void sub_4273f0(task_t *task)
{
    car_t *car;

    car = task->u.speedUp.car;
    car->unk_94 = 1;
    car->scale += 100;
    if (g_race.unk_368 < car->scale)
    {
        car->scale = g_race.unk_368;
        sub_424790(task);
    }
}

// FUNCTION: 0x00427430
void sub_427430(car_t *car)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_18;
    task->run = sub_4273f0;
    task->u.speedUp.car = car;
}

// FUNCTION: 0x00427450
void sub_427450(task_t *task)
{
    sub_408cd0(task->u.magnet.sprites[0], g_levelData.marks->unk_2c + (task->u.magnet.frame >> 2));
    sub_408cd0(task->u.magnet.sprites[1], g_levelData.marks->unk_2c + (task->u.magnet.frame >> 2));
    if (++task->u.magnet.frame >= 16)
    {
        task->u.magnet.frame = 0;
    }
    if (--task->u.magnet.life == 0)
    {
        sub_408f00(task->u.magnet.sprites[0]);
        sub_408f00(task->u.magnet.sprites[1]);
        sub_41d350(task->u.magnet.handle, 0);
        sub_424790(task);
        g_516850[task->u.magnet.slot] = 0;
    }
}

// FUNCTION: 0x004274e0
task_t *sub_4274e0(magnet_t *magnet)
{
    task_t *task;
    s16 tile;
    VECTOR pos;

    task = sub_424740();
    task->id = TASK_MAGNET;
    task->run = sub_427450;
    task->u.magnet.life = 20;
    task->u.magnet.frame = 0;
    tile = g_levelData.marks->unk_2c;
    g_46eb80.vz = magnet->angle - 0x400;
    pos.vx = magnet->position.vx + Cos(magnet->angle + 0xf0) * 190 / 4096;
    pos.vy = magnet->position.vy + Sin(magnet->angle + 0xf0) * 190 / 4096;
    pos.vz = -50;
    task->u.magnet.sprites[0] = sub_408630(tile, &pos, &g_46eb80, 100, 100, &g_46eb88, 0, 1, 0);
    pos.vx = magnet->position.vx + Cos(magnet->angle - 0xf0) * 190 / 4096;
    pos.vy = magnet->position.vy + Sin(magnet->angle - 0xf0) * 190 / 4096;
    pos.vz = -50;
    task->u.magnet.sprites[1] = sub_408630(tile, &pos, &g_46eb80, 100, 100, &g_46eb88, 0, 1, 0);
    task->u.magnet.slot = magnet->number;
    return task;
}

// FUNCTION: 0x00427640
void sub_427640(task_t *task)
{
    int value;

    task->u.sink.value -= 90;
    value = task->u.sink.value;
    if (value < 0)
    {
        value = 0;
    }
    task->u.sink.car->engineVolume = value;
    if (task->u.sink.value <= 0)
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x00427670
void sub_427670(car_t *car)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_21;
    task->run = sub_427640;
    task->u.sink.value = car->engineVolume;
    task->u.sink.car = car;
}

// FUNCTION: 0x004276a0
void sub_4276a0(task_t *task)
{
    int frames;

    frames = --task->u.count.timer;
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
    task_t *task;

    task = sub_424740();
    task->id = TASK_MESSAGE;
    task->run = sub_4276a0;
    task->u.count.timer = 160;
}

// FUNCTION: 0x00427730
void sub_427730(task_t *task)
{
    int frames;

    frames = --task->u.count.timer;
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
    task_t *task;

    task = sub_424740();
    task->id = TASK_MESSAGE;
    task->run = sub_427730;
    task->u.count.timer = 64;
}

// FUNCTION: 0x004277b0
void sub_4277b0(task_t *task)
{
    if (task->u.sound.handle == -1)
    {
        task->u.sound.handle = sub_41d140(0, task->u.sound.sample, task->u.sound.pitch, 0,
                                          task->u.sound.volume, &task->u.sound.pos);
    }
    else
    {
        sub_41d250(task->u.sound.handle, 0, &task->u.sound.pos, task->u.sound.volume);
    }
}

// FUNCTION: 0x004277f0
void sub_4277f0(s16 sample, s16 pitch, s16 volume, VECTOR *pos)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_SOUND;
    task->run = sub_4277b0;
    task->u.sound.volume = volume;
    task->u.sound.handle = -1;
    task->u.sound.sample = sample;
    task->u.sound.pitch = pitch;
    task->u.sound.pos.vx = pos->vx;
    task->u.sound.pos.vy = pos->vy;
    task->u.sound.pos.vz = pos->vz;
}

// FUNCTION: 0x00427840
void sub_427840(task_t *task)
{
    u16 show;
    int first;

    show = g_race.camera.z - g_race.camera.targetZ >= 0;
    first = g_race.track == 2 ? 2 : 6;
    g_sheetPool[first++].unk_ac = show;
    g_sheetPool[first++].unk_ac = show;
    g_sheetPool[first++].unk_ac = show;
    g_sheetPool[first].unk_ac = show;
}

// FUNCTION: 0x004278b0
void sub_4278b0(void)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_27;
    task->run = sub_427840;
}

// FUNCTION: 0x004278d0
void sub_4278d0(task_t *task)
{
    sub_41d2d0(&task->u.sound.pos, task->u.sound.volume, task->u.sound.volume / 16);
}

// FUNCTION: 0x004278f0
void sub_4278f0(s16 volume, VECTOR *pos)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_SOUND;
    task->run = sub_4278d0;
    task->u.sound.volume = volume;
    task->u.sound.pos.vx = pos->vx;
    task->u.sound.pos.vy = pos->vy;
    task->u.sound.pos.vz = pos->vz;
}

// FUNCTION: 0x00427930
void sub_427930(void)
{
    task_t *task;

    task = sub_424810(TASK_SOUND);
    if (task)
    {
        sub_424790(task);
    }
}

// FUNCTION: 0x00427950
void sub_427950(task_t *task)
{
    wind_t *wind;
    int period;

    wind = &task->u.wind;
    if (wind->volume <= 0)
    {
        wind->pitch = (sub_409b00() - 0x4000) / 32 + 0x1c00;
        wind->volumeStep = sub_409b00() / 500 + 50;
        wind->volumeMax = sub_409b00() / 4 + 1000;
        period = wind->volumeMax * 2 / wind->volumeStep;
        wind->pitchStep = (sub_409b00() - 0x4000) / 16 / period;
        wind->volume = 0;
    }
    sub_41d250(wind->handle, 0, 0, wind->volume);
    sub_41d230(wind->handle, 0, wind->pitch);
    wind->volume += wind->volumeStep;
    if (wind->volume > wind->volumeMax)
    {
        wind->volumeStep = -wind->volumeStep;
    }
    wind->pitch += wind->pitchStep;
    if (g_race.camera.targetX < 12000)
    {
        sub_427a80();
    }
}

// FUNCTION: 0x00427a30
void sub_427a30(void)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_WIND;
    task->run = sub_427950;
    task->u.wind.volume = 0;
    task->u.wind.handle = sub_41d140(0, 55, 0, 24, 0, 0);
    task->u.wind.steadyHandle = sub_41d140(0, 56, 0, -14, 90, 0);
}

// FUNCTION: 0x00427a80
void sub_427a80(void)
{
    task_t *task;

    task = sub_424810(TASK_WIND);
    if (task)
    {
        sub_41d350(task->u.wind.steadyHandle, 0);
        sub_41d350(task->u.wind.handle, 0);
        sub_424790(task);
    }
}

// FUNCTION: 0x00427ab0
void sub_427ab0(task_t *task)
{
    sub_4297e0();
}

// FUNCTION: 0x00427ac0
void sub_427ac0(void)
{
    task_t *task;

    task = sub_424740();
    task->id = TASK_13;
    task->run = sub_427ab0;
}

// FUNCTION: 0x00427ae0
void sub_427ae0(task_t *task)
{
    image_t *from;
    image_t *to;
    model_t *model;
    poly_t *poly;
    s32 *uv;                /* u and v of a corner */
    s32 dv;
    s32 du;
    int i;
    int j;

    if (g_levelData.models[29] && (task->u.animate.frame & 1))
    {
        if (g_590e20 > 14)
        {
            g_590e20 = 0;
        }
        else
        {
            g_590e20++;
        }
        from = &g_levelData.images[g_590e28];
        g_590e28 = g_levelData.marks->unk_54 + g_590e20 + 16;
        poly = g_levelData.models[29]->polygons;
        to = &g_levelData.images[g_590e28];
        du = (to->u - from->u) << 16;
        dv = (to->v - from->v) << 16;
        model = g_levelData.models[29];
        for (i = 0; i < model->polygonCount; i++)
        {
            if (poly->corners[0].texture & 0x1000)
            {
                poly->corners[0].texture =
                    (poly->corners[0].texture & 0xff00) | (to->flags.all & 0xff);
                uv = &poly->corners[0].u;
                for (j = 0; j < poly->cornerCount + 1; j++)
                {
                    uv[0] += du;
                    uv[1] += dv;
                    uv += sizeof(corner_t) / sizeof(*uv);
                }
            }
            poly = (poly_t *)((u8 *)poly + poly->size);
        }
    }
    task->u.animate.frame++;
}

// FUNCTION: 0x00427c00
void sub_427c00(s32 unk)
{
    task_t *task;

    task = sub_424740();
    task->run = sub_427ae0;
    task->u.animate.unk_10 = unk;
    task->u.animate.frame = 0;
    g_590e28 = g_levelData.marks->unk_0;
    g_590e20 = 0;
}

// FUNCTION: 0x00427c30
void sub_427c30(task_t *task)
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
    task->run = sub_427c30;
}

// FUNCTION: 0x00427c60
void sub_427c60(s16 r, s16 g, s32 b)
{
    g_race.unk_3e8[0][0] = r;
    g_race.unk_3e8[0][1] = g;
    g_race.unk_3e8[0][2] = b;
}

// FUNCTION: 0x00427c80
void sub_427c80(s16 r, s16 g, s32 b)
{
    g_race.unk_3e8[1][0] = r;
    g_race.unk_3e8[1][1] = g;
    g_race.unk_3e8[1][2] = b;
}

// FUNCTION: 0x00427ca0
void sub_427ca0(s16 r, s16 g, s32 b)
{
    g_race.unk_3e8[2][0] = r;
    g_race.unk_3e8[2][1] = g;
    g_race.unk_3e8[2][2] = b;
}

// FUNCTION: 0x00427cc0
void sub_427cc0(s16 r, s16 g, s32 b)
{
    g_race.unk_3fa.vx = r;
    g_race.unk_3fa.vy = g;
    g_race.unk_3fa.vz = b;
}

// FUNCTION: 0x00427ce0
void sub_427ce0(s32 r, s32 g, s32 b)
{
    r += 32;
    r *= 32;
    r += g;
    r *= 32;
    r += b;
    g_race.unk_404 = r;
}

/* The next three functions list tracks with nothing to set. Where several follow each other, the
   compiler folds every other one into the default, which shows in the jump tables that the original
   listed the tracks between them as well. */

// FUNCTION: 0x00427d00
void sub_427d00(s32 track)
{
    g_race.unk_234 = 1;
    g_race.unk_294 = 0;
    g_race.unk_43c = 0;
    sub_427c60(2500, 2500, 2500);
    sub_427c80(0, 0, 0);
    sub_427ca0(0, 0, 0);
    g_race.unk_3d0 = -1;
    g_race.unk_3d4 = -1;
    sub_427cc0(100, 100, 100);
    g_516878 = 0;
    g_race.unk_370 = 200000;
    g_race.unk_374 = 50;
    g_race.unk_3bc = 200;
    g_race.unk_20c = 10;
    g_race.unk_3b8 = 100000;
    g_race.unk_3b4 = 30;
    g_race.unk_384 = 3000;
    g_race.unk_388 = 5000;
    g_race.unk_38c = 8;
    g_race.unk_2b0 = 1350;
    g_race.unk_2b4 = 1350;
    g_race.unk_37c = 20;
    g_race.unk_380 = 20;
    switch (track)
    {
    case 1:
        g_race.unk_3d0 = 2500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1200, 1200, 1200);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(150, 150, 150);
        sub_427ce0(7, 7, 7);
        g_race.unk_218 = 6000;
        break;
    case 2:
        g_race.unk_3d0 = 2500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1800, 1800, 1800);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(100, 100, 100);
        sub_427ce0(5, 5, 2);
        g_race.unk_3b8 = 1000;
        g_race.unk_2b0 = 1000;
        g_race.unk_218 = 6000;
        g_race.unk_2b4 = 1000;
        break;
    case 3:
        g_race.unk_3d0 = 2500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1200, 1200, 1200);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(150, 150, 150);
        sub_427ce0(10, 10, 10);
        g_race.unk_218 = 5000;
        break;
    case 4:
        g_race.unk_3d0 = 2500;
        g_race.unk_3d4 = 500;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(3570, 3066, 1848);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(100, 80, 100);
        sub_427ce0(5, 0, 5);
        g_race.unk_218 = 5000;
        break;
    case 5:
        g_race.unk_3b8 = 1000;
        /* fall through */
    case 6:
        g_race.unk_3d0 = 2500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2500;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1785, 1785, 1470);
        sub_427c80(1255, 1255, 1050);
        sub_427ca0(0, 0, 0);
        sub_427cc0(80, 80, 100);
        sub_427ce0(0, 0, 0);
        g_race.unk_218 = 5000;
        break;
    case 7:
        g_race.unk_3d0 = 2500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1800, 1800, 1800);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(100, 100, 100);
        sub_427ce0(5, 5, 2);
        g_race.unk_2b0 = 2000;
        g_race.unk_2b4 = 2000;
        g_race.unk_218 = 7000;
        g_race.unk_3b8 = 1000;
        break;
    case 8:
        break;
    case 9:
        break;
    case 10:
        break;
    case 11:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(3670, 3166, 1848);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(120, 90, 120);
        sub_427ce0(5, 0, 5);
        break;
    case 12:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(3166, 3166, 3166);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(120, 90, 120);
        sub_427ce0(5, 0, 5);
        break;
    case 13:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1600, 1600, 1600);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(120, 120, 120);
        sub_427ce0(3, 3, 3);
        g_race.unk_3b4 = 60;
        break;
    case 14:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 300;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(3570, 2877, 1700);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(110, 80, 100);
        sub_427ce0(3, 0, 3);
        g_race.unk_234 = 0;
        g_race.unk_294 = 1;
        break;
    case 15:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1300, 1300, 1800);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(50, 50, 70);
        sub_427ce0(0, 0, 0);
        break;
    case 16:
    case 17:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 600;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(3570, 3570, 3440);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(80, 80, 80);
        sub_427ce0(0, 0, 0);
        break;
    case 18:
        break;
    case 19:
        break;
    case 20:
        break;
    case 21:
    case 22:
    case 23:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 1300;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1300, 1000, 600);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(180, 160, 120);
        sub_427ce0(5, 5, 5);
        g_race.unk_218 = 5000;
        g_516878 = 1;
        g_race.unk_374 = 30;
        break;
    case 24:
    case 25:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(1800, 1800, 1800);
        sub_427c80(1800, 400, 1800);
        sub_427ca0(0, 0, 0);
        sub_427cc0(80, 80, 80);
        sub_427ce0(2, 2, 2);
        g_race.unk_218 = 5000;
        g_516878 = 1;
        g_race.unk_374 = 30;
        break;
    case 31:
        g_race.unk_3d0 = 2350;
        g_race.unk_3d4 = 600;
        g_race.unk_3d8 = 2700;
        g_race.unk_3dc = 800;
        g_race.unk_3e0 = 3100;
        g_race.unk_3e4 = 600;
        sub_427c60(0, 2000, 0);
        sub_427c80(0, 0, 2000);
        sub_427ca0(2000, 0, 0);
        sub_427cc0(100, 50, 50);
        sub_427ce0(2, 2, 2);
        g_race.unk_218 = 6000;
        break;
    case 32:
        g_race.unk_3d0 = 2350;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 400;
        g_race.unk_3dc = 10;
        g_race.unk_3e0 = 3100;
        g_race.unk_3e4 = 600;
        sub_427c60(3000, 3000, 3000);
        sub_427c80(1000, 1000, 2500);
        sub_427ca0(0, 0, 0);
        sub_427cc0(0, 0, 0);
        sub_427ce0(0, 0, 0);
        g_race.unk_218 = 8000;
        break;
    case 33:
        g_race.unk_3d0 = 2350;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 800;
        g_race.unk_3dc = -300;
        g_race.unk_3e0 = 3700;
        g_race.unk_3e4 = -300;
        sub_427c60(1900, 1900, 1900);
        sub_427c80(500, 500, 1700);
        sub_427ca0(2550, 1800, 0);
        g_race.unk_370 = 540000;
        sub_427cc0(70, 90, 70);
        sub_427ce0(0, 0, 0);
        g_race.unk_218 = 6000;
        break;
    case 34:
        g_race.unk_3d0 = 2350;
        g_race.unk_3d4 = 900;
        g_race.unk_3d8 = 1100;
        g_race.unk_3dc = -600;
        g_race.unk_3e0 = 2350;
        g_race.unk_3e4 = 300;
        sub_427c60(2800, 2800, 1900);
        sub_427c80(0, 0, 2800);
        sub_427ca0(1150, 1900, 1900);
        sub_427cc0(70, 45, 20);
        sub_427ce0(0, 0, 0);
        g_race.unk_370 = 25000;
        g_race.unk_218 = 6000;
        g_race.unk_374 = 30;
        break;
    case 35:
        g_race.unk_3d0 = 2350;
        g_race.unk_3d4 = 450;
        g_race.unk_3d8 = 3000;
        g_race.unk_3dc = 700;
        g_race.unk_3e0 = 2350;
        g_race.unk_3e4 = 800;
        sub_427c60(3000, 0, 0);
        sub_427c80(0, 1500, 1500);
        sub_427ca0(0, 1500, 1500);
        sub_427cc0(40, 40, 40);
        sub_427ce0(0, 0, 0);
        g_race.unk_370 = 540000;
        g_race.unk_218 = 6000;
        break;
    case 36:
        g_race.unk_3d0 = 2350;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 1500;
        g_race.unk_3dc = 700;
        g_race.unk_3e0 = 3000;
        g_race.unk_3e4 = -800;
        sub_427c60(0, 4000, 0);
        sub_427c80(3000, 0, 3000);
        sub_427ca0(3000, 1500, 0);
        sub_427cc0(0, 0, 0);
        sub_427ce0(0, 0, 0);
        g_race.unk_218 = 6000;
        g_race.unk_37c = 15;
        g_race.unk_380 = 20;
        g_race.unk_384 = 2500;
        g_race.unk_388 = 4300;
        g_race.unk_38c = 1;
        break;
    case 37:
        g_race.unk_3d0 = 2350;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 400;
        g_race.unk_3dc = 700;
        g_race.unk_3e0 = 3000;
        g_race.unk_3e4 = 400;
        sub_427c60(600, 2000, 2000);
        sub_427c80(2000, 1600, 2500);
        sub_427ca0(2000, 1000, 500);
        sub_427cc0(0, 0, 0);
        sub_427ce0(2, 2, 2);
        g_race.unk_218 = 6000;
        break;
    case 38:
        g_race.unk_218 = 6000;
        break;
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
        g_race.unk_3d0 = 2700;
        g_race.unk_3d4 = 600;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 700;
        g_race.unk_3e0 = 3000;
        g_race.unk_3e4 = -800;
        sub_427c60(2085, 1785, 1470);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(180, 160, 120);
        sub_427ce0(0, 0, 0);
        break;
    case 51:
        g_race.unk_3d0 = 1400;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 700;
        g_race.unk_3e0 = 3000;
        g_race.unk_3e4 = -800;
        sub_427c60(2500, 2500, 2500);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(100, 100, 100);
        sub_427ce0(2, 1, 6);
        g_race.unk_370 = 8000;
        break;
    case 52:
    case 53:
    case 54:
    case 55:
        g_race.unk_3d0 = 1400;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 700;
        g_race.unk_3e0 = 3000;
        g_race.unk_3e4 = -800;
        sub_427c60(2500, 2500, 2500);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(100, 100, 100);
        sub_427ce0(5, 5, 9);
        g_race.unk_370 = 8000;
        break;
    case 56:
        g_race.unk_3d0 = 1400;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = 700;
        g_race.unk_3e0 = 3000;
        g_race.unk_3e4 = -800;
        sub_427c60(2500, 2500, 2500);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(100, 100, 100);
        sub_427ce0(4, 4, 4);
        /* fall through */
    case 57:
    case 58:
        g_race.unk_370 = 8000;
        break;
    case 61:
        g_race.unk_3d0 = 1500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = -1200;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = -500;
        sub_427c60(1500, 1000, 300);
        sub_427c80(1800, 1200, 1200);
        sub_427ca0(0, 0, 0);
        sub_427cc0(80, 80, 80);
        sub_427ce0(4, 2, 4);
        g_race.unk_218 = 6000;
        break;
    case 62:
        g_race.unk_3d0 = 1500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = -1200;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = -500;
        sub_427c60(2200, 2200, 2200);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(100, 100, 100);
        sub_427ce0(5, 5, 5);
        g_race.unk_218 = 6000;
        g_race.unk_3bc = 50;
        break;
    case 63:
        g_race.unk_3d0 = 1500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2200;
        g_race.unk_3dc = -1200;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = -500;
        sub_427c60(2500, 1400, 700);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(60, 60, 60);
        sub_427ce0(3, 4, 3);
        g_race.unk_218 = 6000;
        break;
    case 64:
        g_race.unk_3d0 = 1700;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2000;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 1400;
        g_race.unk_3e4 = 500;
        sub_427c60(0, 2000, 2000);
        sub_427c80(1500, 0, 0);
        sub_427ca0(1500, 0, 0);
        sub_427cc0(50, 50, 50);
        sub_427ce0(3, 3, 3);
        g_race.unk_218 = 6000;
        break;
    case 65:
        g_race.unk_3d0 = 1700;
        g_race.unk_3d4 = 500;
        g_race.unk_3d8 = 2000;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(2000, 2000, 0);
        sub_427c80(0, 0, 2000);
        sub_427ca0(0, 0, 0);
        sub_427cc0(62, 62, 62);
        sub_427ce0(5, 2, 5);
        g_race.unk_218 = 6000;
        break;
    case 66:
    case 67:
    case 68:
    case 69:
        g_race.unk_218 = 6000;
        break;
    case 76:
        g_race.unk_374 = 15;
        g_race.unk_20c = 20;
        /* fall through */
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 77:
    case 78:
    case 79:
        g_race.unk_3d0 = 500;
        g_race.unk_3d4 = 700;
        g_race.unk_3d8 = 2000;
        g_race.unk_3dc = 500;
        g_race.unk_3e0 = 500;
        g_race.unk_3e4 = 500;
        sub_427c60(2500, 2500, 2500);
        sub_427c80(0, 0, 0);
        sub_427ca0(0, 0, 0);
        sub_427cc0(130, 130, 130);
        sub_427ce0(5, 5, 5);
        g_race.unk_218 = 5000;
        break;
    }
}

// FUNCTION: 0x00429010
void sub_429010(s32 track)
{
    g_4d1040[START_VIEW].heading = g_race.unk_1d0;
    g_race.unk_1c4 = 0;
    g_516840 = -1;
    switch (track)
    {
    case 2:
        sub_4278b0();
        g_4d1040[START_VIEW].heading = 300;
        g_4d1040[START_VIEW].height = 800;
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d1040[START_VIEW].heading;
        }
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        sub_4278b0();
        break;
    case 7:
        g_4d1040[START_VIEW].distance = 600;
        g_4d1040[START_VIEW].height = 1000;
        g_4d1040[START_VIEW].heading = 0;
        break;
    case 13:
        sub_426d40(&g_sheetPool[8], 0, 2, 0, 550, 7743, 1922, 264);
        g_4d1040[START_VIEW].heading = -1640;
        /* fall through */
    case 11:
    case 12:
    case 14:
    case 15:
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d1040[START_VIEW].heading;
        }
        break;
    case 21:
        g_4d1040[START_VIEW].heading = 1500;
        break;
    case 22:
        g_4d1040[START_VIEW].heading = 1500;
        break;
    case 23:
        g_4d1040[START_VIEW].heading = 1500;
        break;
    case 24:
        g_4d1040[START_VIEW].heading = 1500;
        break;
    case 25:
        g_4d1040[START_VIEW].heading = 1500;
        break;
    case 31:
        sub_427c00(0);
        break;
    case 32:
        sub_45ee40();
        break;
    case 33:
        sub_427330();
        sub_427c50();
        sub_427c00(0);
        g_4d1040[START_VIEW].heading = 300;
        break;
    case 34:
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d1040[START_VIEW].heading;
        }
        break;
    case 35:
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d1040[START_VIEW].heading;
        }
        sub_45ee40();
        sub_427c00(0);
        break;
    case 41:
        break;
    case 42:
        break;
    case 43:
        break;
    case 44:
        break;
    case 45:
        break;
    case 51:
        g_4d1040[START_VIEW].distance = 600;
        g_4d1040[START_VIEW].height = 700;
        break;
    case 52:
    case 53:
    case 54:
        g_4d1040[START_VIEW].distance = 600;
        g_4d1040[START_VIEW].height = 870;
        break;
    case 55:
    case 56:
    case 57:
    case 58:
        g_4d1040[START_VIEW].distance = 600;
        g_4d1040[START_VIEW].height = 750;
        break;
    case 61:
        g_4d1040[START_VIEW].height = 900;
        break;
    case 62:
        break;
    case 63:
        break;
    case 64:
        g_4d1040[START_VIEW].height = 800;
        g_4d1040[START_VIEW].heading = 1500;
        break;
    case 65:
        break;
    case 66:
        break;
    case 67:
        break;
    case 68:
        break;
    case 71:
        break;
    case 72:
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d1040[START_VIEW].heading;
        }
        break;
    case 73:
        g_4d1040[START_VIEW].heading = -400;
        g_4d1040[START_VIEW].distance = 500;
        g_4d1040[START_VIEW].height = 900;
        break;
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
        g_4d1040[START_VIEW].height = 800;
        break;
    }
}

// FUNCTION: 0x00429300
void sub_429300(s32 track)
{
    VECTOR pos;

    switch (track)
    {
    case 4:
        pos.vx = 1183;
        pos.vy = 148;
        pos.vz = 0;
        sub_4278f0(0x3200, &pos);
        break;
    case 5:
        pos.vx = 2549;
        pos.vy = 2578;
        pos.vz = 0;
        sub_4278f0(0x3200, &pos);
        break;
    case 11:
        break;
    case 12:
        break;
    case 13:
        break;
    case 14:
        break;
    case 15:
        break;
    case 21:
        break;
    case 22:
        break;
    case 23:
        break;
    case 24:
        break;
    case 25:
        break;
    case 31:
        pos.vx = 4008;
        pos.vy = 4050;
        pos.vz = 0;
        sub_4277f0(56, 0, 0x1e00, &pos);
        break;
    case 32:
        break;
    case 33:
        pos.vx = 4008;
        pos.vy = 4050;
        pos.vz = 0;
        sub_4277f0(56, 0, 0x1e00, &pos);
        pos.vx = 3372;
        pos.vy = 7866;
        pos.vz = -280;
        sub_4277f0(59, 0, 0x2300, &pos);
        break;
    case 34:
        pos.vx = 3363;
        pos.vy = 547;
        pos.vz = 0;
        sub_4277f0(56, 0, 0x1e00, &pos);
        break;
    case 35:
        pos.vx = 2740;
        pos.vy = 4428;
        pos.vz = 0;
        sub_4277f0(56, 0, 0x1e00, &pos);
        pos.vx = 5638;
        pos.vy = 4457;
        pos.vz = 0;
        sub_4277f0(56, 1, 0x1e00, &pos);
        break;
    case 51:
        break;
    case 52:
        break;
    case 53:
        break;
    case 54:
        break;
    case 55:
        break;
    case 56:
        break;
    case 57:
        break;
    case 58:
        break;
    case 61:
        break;
    case 62:
        break;
    case 63:
        break;
    case 64:
        break;
    case 65:
        break;
    case 66:
        break;
    case 67:
        break;
    case 68:
        break;
    case 71:
        break;
    case 72:
        break;
    case 73:
        break;
    case 74:
        break;
    case 75:
        break;
    case 76:
        break;
    case 77:
        break;
    case 78:
        break;
    case 79:
        break;
    }
}

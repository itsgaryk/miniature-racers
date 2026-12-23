/* racesetup.c -- the start of a race: tasks for the grid, messages and sounds, lights, and what is
   special about each track */

#include "racesetup.h"
#include "gamemath.h"
#include "loader.h"
#include "music.h"
#include "overlay.h"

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
    image = g_5940f8->unk_4 + 12;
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
    sprite->unk_58.vx = car->world.vx;
    sprite->unk_58.vy = car->world.vy;
    sprite->unk_58.vz = car->world.vz;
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
    sprite->unk_60.vz += 200;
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
    image = g_5940f8->unk_4 + 2;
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
            if (!car->unk_150 && !car->unk_158)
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
        while (g_4f7210[i].active == 0)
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
        while (g_4f7210[i].active == 0)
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
            g_4f7210[i].effect->u.drop.sprite->unk_6e = 1;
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
    if (g_race.unk_0.targetX < 12000)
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
        sub_4577a0(&g_race.unk_0, 0);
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
    car->unk_21c += 100;
    if (g_race.unk_368 < car->unk_21c)
    {
        car->unk_21c = g_race.unk_368;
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
    sub_408cd0(task->u.smoke.sprites[0], g_5940f8->unk_2c + (task->u.smoke.frame >> 2));
    sub_408cd0(task->u.smoke.sprites[1], g_5940f8->unk_2c + (task->u.smoke.frame >> 2));
    if (++task->u.smoke.frame >= 16)
    {
        task->u.smoke.frame = 0;
    }
    if (--task->u.smoke.life == 0)
    {
        sub_408f00(task->u.smoke.sprites[0]);
        sub_408f00(task->u.smoke.sprites[1]);
        sub_41d350(task->u.smoke.handle, 0);
        sub_424790(task);
        g_516850[task->u.smoke.slot] = 0;
    }
}

// FUNCTION: 0x004274e0
task_t *sub_4274e0(smokeSpawn_t *spawn)
{
    task_t *task;
    s16 tile;
    VECTOR pos;

    task = sub_424740();
    task->id = TASK_SMOKE;
    task->run = sub_427450;
    task->u.smoke.life = 20;
    task->u.smoke.frame = 0;
    tile = g_5940f8->unk_2c;
    g_46eb80.vz = spawn->angle - 0x400;
    pos.vx = spawn->pos.vx + sub_4295b0(spawn->angle + 0xf0) * 190 / 4096;
    pos.vy = spawn->pos.vy + sub_429550(spawn->angle + 0xf0) * 190 / 4096;
    pos.vz = -50;
    task->u.smoke.sprites[0] = sub_408630(tile, &pos, &g_46eb80, 100, 100, &g_46eb88, 0, 1, 0);
    pos.vx = spawn->pos.vx + sub_4295b0(spawn->angle - 0xf0) * 190 / 4096;
    pos.vy = spawn->pos.vy + sub_429550(spawn->angle - 0xf0) * 190 / 4096;
    pos.vz = -50;
    task->u.smoke.sprites[1] = sub_408630(tile, &pos, &g_46eb80, 100, 100, &g_46eb88, 0, 1, 0);
    task->u.smoke.slot = spawn->slot;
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
    task->u.sink.car->unk_24a = value;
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
    task->u.sink.value = car->unk_24a;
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
        task->u.sound.handle = sub_41d140(0, task->u.sound.sample, task->u.sound.pitch, 0, task->u.sound.volume, &task->u.sound.pos);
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

    show = g_race.unk_0.z - g_race.unk_0.targetZ >= 0;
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
    if (g_race.unk_0.targetX < 12000)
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

    if (g_5934e8[29] && (task->u.animate.frame & 1))
    {
        if (g_590e20 > 14)
        {
            g_590e20 = 0;
        }
        else
        {
            g_590e20++;
        }
        from = &g_5934e4[g_590e28];
        g_590e28 = g_5940f8->unk_54 + g_590e20 + 16;
        poly = g_5934e8[29]->polygons;
        to = &g_5934e4[g_590e28];
        du = (to->u - from->u) << 16;
        dv = (to->v - from->v) << 16;
        model = g_5934e8[29];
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
    g_590e28 = g_5940f8->unk_0;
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

// STUB: 0x00429010
void sub_429010(s32 track)
{
    g_4d10b2 = g_race.unk_1d0;
    g_race.unk_1c4 = 0;
    g_516840 = -1;
    switch (track)
    {
    case 2:
        sub_4278b0();
        g_4d10b2 = 300;
        g_4d10b6 = 800;
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d10b2;
        }
        break;
    case 4:
        break;
    case 5:
        sub_4278b0();
        break;
    case 7:
        g_4d10b4 = 600;
        g_4d10b6 = 1000;
        g_4d10b2 = 0;
        break;
    case 13:
        sub_426d40(&g_sheetPool[8], 0, 2, 0, 550, 7743, 1922, 264);
        g_4d10b2 = -1640;
    case 11:
    case 12:
    case 14:
    case 15:
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d10b2;
        }
        break;
    case 21:
        g_4d10b2 = 1500;
        break;
    case 22:
        g_4d10b2 = 1500;
        break;
    case 23:
        g_4d10b2 = 1500;
        break;
    case 24:
        g_4d10b2 = 1500;
        break;
    case 25:
        g_4d10b2 = 1500;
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
        g_4d10b2 = 300;
        break;
    case 34:
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d10b2;
        }
        break;
    case 35:
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d10b2;
        }
        sub_45ee40();
        sub_427c00(0);
        break;
    case 42:
        break;
    case 44:
        break;
    case 51:
        g_4d10b4 = 600;
        g_4d10b6 = 700;
        break;
    case 52:
    case 53:
    case 54:
        g_4d10b4 = 600;
        g_4d10b6 = 870;
        break;
    case 55:
    case 56:
    case 57:
    case 58:
        g_4d10b4 = 600;
        g_4d10b6 = 750;
        break;
    case 61:
        g_4d10b6 = 900;
        break;
    case 63:
        break;
    case 64:
        g_4d10b6 = 800;
        g_4d10b2 = 1500;
        break;
    case 66:
        break;
    case 68:
        break;
    case 72:
        if (g_race.unk_e4 == 1)
        {
            g_race.unk_1c4 = 1;
            g_race.unk_1c8 = g_4d10b2;
        }
        break;
    case 73:
        g_4d10b2 = -400;
        g_4d10b4 = 500;
        g_4d10b6 = 900;
        break;
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
        g_4d10b6 = 800;
        break;
    }
}

// STUB: 0x00429300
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
    case 12:
        break;
    case 14:
        break;
    case 21:
        break;
    case 23:
        break;
    case 25:
        break;
    case 31:
        pos.vx = 4008;
        pos.vy = 4050;
        pos.vz = 0;
        sub_4277f0(56, 0, 0x1e00, &pos);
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
    case 52:
        break;
    case 54:
        break;
    case 56:
        break;
    case 58:
        break;
    case 62:
        break;
    case 64:
        break;
    case 66:
        break;
    case 68:
        break;
    case 72:
        break;
    case 74:
        break;
    case 76:
        break;
    case 78:
        break;
    }
}

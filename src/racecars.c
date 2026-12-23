/* racecars.c -- the cars shown on the race screens */

#include <string.h>

#include "racecars.h"
#include "carfx.h"
#include "effect.h"
#include "game.h"
#include "gamemath.h"
#include "geometry.h"
#include "loader.h"
#include "menumodel.h"
#include "option.h"
#include "race.h"
#include "racehud.h"
#include "scene.h"
#include "sound.h"
#include "spritesize.h"

// GLOBAL: 0x00473170
SVECTOR g_473170 = { 0, 0, 0, 0 };

// FUNCTION: 0x004529a0
void sub_4529a0(void)
{
    s32 i;
    s32 distance;

    memset(g_543ae0, 0, sizeof(g_543ae0));
    for (i = 0; i < g_race.carCount; i++)
    {
        overlay_t *car = &g_543ae0[i];
        s32 colour;

        car->car = i;
        colour = g_game->players[i].team;
        car->model = g_539d80[colour];
        car->icon = 0;
        car->slot = sub_41c380(car->car * 2 + 0x80, &g_473170, &g_473170, 0, 0, 1);
        car->frontSlot = sub_41c380(car->car * 2 + 0x81, &g_473170, &g_473170, 0, 0, 1);
        if (car->model == 0x1a || car->model == 0xc)
            car->sprite = sub_4088b0(colour, 110, 110);
        else
            car->sprite = sub_4088b0(colour, 75, 75);
        car->sprite->visible = 0;
        car->unk_70 = sub_420cd0(g_levelData.marks->unk_4 + 11, (screenPoint_t *)&g_473170, 0);
        car->hornVoice = -1;
        car->spinVoice = -1;
        car->engineVoice = -1;
        car->sound = -1;
        car->engineSound = g_46de58[car->model];
        car->surfaceVoice = -1;
        car->surfaceSound = 0;
        car->lastSize = g_race.unk_368;
    }
    if (g_game->mode == 4)
    {
        if (g_race.unk_e4 == 1)
            g_race.unk_e0 = -1;
        else
            g_race.unk_e0 = g_592df8;
    }
    if (g_race.unk_3d4 < 400)
        distance = 400;
    else
        distance = g_race.unk_3d4;
    g_race.unk_350 = Sin(g_race.unk_3d0) * 12 / Tan(distance);
    g_race.unk_354 = -(Cos(g_race.unk_3d0) * 12 / Tan(distance));
    g_race.unk_360 = 0;
    g_race.unk_364 = 0;
    g_race.unk_36c = -1;
}

// FUNCTION: 0x00452bb0
void sub_452bb0(overlay_t *car)
{
    s32 shadow = car->unk_f2;
    MATRIX body;
    MATRIX turn;
    VECTOR moved;
    SVECTOR angles;
    SVECTOR rot;
    SVECTOR offset;

    rot.vx = car->state.unk_22;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &turn);
    rot.vx = car->state.rotation.vx;
    rot.vy = car->state.rotation.vy;
    rot.vz = car->state.rotation.vz;
    RotMatrix(&rot, &body);
    MulMatrix(&body, (MATRIX *)car->state.matrix);
    MulMatrix(&body, &turn);
    body.t[0] = car->state.position.x;
    body.t[1] = car->state.position.y;
    body.t[2] = car->state.position.z;
    offset.vx = 0;
    offset.vy = -80;
    offset.vz = 0;
    SetTransMatrix(&body);
    SetRotMatrix(&body);
    sub_4491c0(&offset, &g_5445a0, &moved);
    offset.vx = moved.vx;
    offset.vy = moved.vy;
    offset.vz = moved.vz;
    angles.vx = car->state.rotation.vx;
    angles.vy = car->state.rotation.vy;
    angles.vz = car->state.rotation.vz;
    sub_41c850(shadow, &offset, &angles);
    sub_41c8f0(shadow, (MATRIX *)car->state.matrix);
    sub_41c8f0(shadow, &turn);
    g_4cdcb0[shadow].unk_54 = car->sprite->unk_96;
    sub_41c910(shadow, car->ground.sheet);
    g_4cdcb0[shadow].unk_58 = car->state.flags & 0x80;
}

// FUNCTION: 0x00452d10
void sub_452d10(overlay_t *car)
{
    sprite_t *object = car->u.sprite;

    object->position.vx = car->state.position.x;
    object->position.vy = car->state.position.y;
    object->position.vz = car->state.position.z;
    sub_408e80(object, car->state.unk_22, car->state.unk_22);
    sub_408cd0(object, g_levelData.marks->unk_4 + car->unk_104 / 4 + 20);
    if (++car->unk_104 >= 32)
        car->unk_104 = 0;
    object->rotation.vy = car->state.rotation.vy;
    object->rotation.vx = car->state.rotation.vx;
    object->rotation.vz = 0;
    object->unk_96 = car->sprite->unk_96;
    object->visible = car->state.flags & 0x80;
}

// FUNCTION: 0x00452dc0
void sub_452dc0(overlay_t *car)
{
    s16 size = car->state.unk_22;
    sprite_t *object = car->u.sprite;
    MATRIX body;
    VECTOR moved;
    SVECTOR rot;
    SVECTOR offset;
    s32 height;

    rot.vx = car->state.rotation.vx;
    rot.vy = car->state.rotation.vy;
    rot.vz = car->state.rotation.vz;
    RotMatrix(&rot, &body);
    body.t[0] = car->state.position.x;
    body.t[1] = car->state.position.y;
    body.t[2] = car->state.position.z;
    offset.vx = 0;
    offset.vy = -(size / 2);
    offset.vz = 0;
    SetTransMatrix(&body);
    SetRotMatrix(&body);
    sub_4491c0(&offset, &g_5445a0, &moved);
    object->position.vx = moved.vx;
    object->position.vy = moved.vy;
    object->position.vz = moved.vz;
    height = 45 - size / 9;
    sub_408e80(object, size - 10, height);
    object->rotation.vz = car->state.rotation.vz + 0x400;
    object->rotation.vy = car->state.rotation.vy;
    object->rotation.vx = car->state.rotation.vx;
    object->unk_96 = car->sprite->unk_96;
    object->visible = car->state.flags & 0x80;
    object = car->unk_f8;
    sub_408cd0(object, size * (0.6 / 55) + g_levelData.marks->unk_4 + 29.0);
    offset.vx = 0;
    offset.vy = -size;
    offset.vz = 0;
    sub_4491c0(&offset, &g_5445a0, &moved);
    object->position.vx = moved.vx;
    object->position.vy = moved.vy;
    object->position.vz = moved.vz;
    object->rotation.vz = car->state.rotation.vz - 0x400;
    object->rotation.vy = car->state.rotation.vy;
    object->rotation.vx = car->state.rotation.vx;
    object->unk_96 = car->sprite->unk_96 - 5;
    object->visible = car->state.flags & 0x80;
}

// FUNCTION: 0x00452f90
void sub_452f90(overlay_t *car)
{
    VECTOR position;
    s32 value;

    position.vx = car->state.position.x;
    position.vy = car->state.position.y;
    position.vz = car->state.position.z;
    if (car->state.flags & 0x8000)
    {
        if (car->spinVoice == -1)
            car->spinVoice =
                sub_41d140(0, sub_409b00() % 6 + 24, car->car, sub_409b00() % 5, 30, &position);
        if (!car->unk_84 && !(car->state.flags & 0xf))
        {
            sub_44c870(&position, car->sprite->unk_96, car->unk_86, 75);
            car->unk_86 += 700;
            car->unk_84 = 6;
        }
        sub_41d250(car->spinVoice, car->car, &position, 0xf00);
    }
    else if (car->spinVoice != -1)
    {
        sub_41d350(car->spinVoice, car->car);
        car->spinVoice = -1;
    }
    if (car->state.flags & 0x100)
    {
        if (car->hornVoice == -1)
        {
            car->hornVoice = sub_41d140(1, (car->car & 3) + 1, car->car, 0, 100, &position);
        }
        else
        {
            sub_41d250(car->hornVoice, car->car, &position, 0x3200);
            sub_41d230(car->hornVoice, 0, car->state.unk_20);
        }
    }
    else if (car->hornVoice != -1)
    {
        sub_41d350(car->hornVoice, car->car);
        car->hornVoice = -1;
    }
    switch (car->state.flags & 0xf)
    {
    case 1:
        value = (s16)(car->state.unk_3c / 187);
        if (car->skid)
            car->skid->u.s.life = 2;
        else
            car->skid = sub_44cf10(car->car);
        if (car->surfaceSound != 1)
        {
            sub_41d350(car->surfaceVoice, car->car);
            car->surfaceSound = 1;
            car->surfaceVoice = sub_41d140(0, 0x34, car->car, 0, value, &position);
        }
        else
        {
            if (value > 0x40)
                value = 0x40;
            sub_41d250(car->surfaceVoice, car->car, &position, value << 7);
        }
        if (!car->unk_84)
        {
            sub_44d320(car->car);
            car->unk_84 = 4;
        }
        break;
    case 3:
        value = (s16)(car->state.unk_3c / 27);
        if (car->surfaceSound != 2)
        {
            sub_41d350(car->surfaceVoice, car->car);
            car->surfaceSound = 2;
            car->surfaceVoice = sub_41d140(0, 0x32, car->car, 0, value, &position);
        }
        else
        {
            sub_41d250(car->surfaceVoice, car->car, &position, value << 7);
        }
        break;
    case 6:
        if ((car->model == 5 || car->model == 6 || car->model == 17 || car->model == 10) &&
            !car->unk_84)
        {
            sub_44cb50(car->car);
            car->unk_84 = 4;
        }
        break;
    case 8:
        value = (s16)(car->state.unk_3c / 32);
        if (value > 0x7f)
            value = 0x7f;
        if (car->surfaceSound != 4)
        {
            sub_41d350(car->surfaceVoice, car->car);
            car->surfaceSound = 4;
            car->surfaceVoice = sub_41d140(0, 0x36, car->car, 0, value, &position);
        }
        else
        {
            sub_41d250(car->surfaceVoice, car->car, &position, value << 7);
        }
        break;
    case 10:
        if (!car->unk_84 && car->state.unk_3c > 1000)
        {
            value = (s16)(car->state.unk_3c / 40);
            if (value > 100)
                value = 100;
            sub_44c870(&position, car->sprite->unk_96, car->unk_86, value);
            car->unk_86 += 700;
            car->unk_84 = 4;
        }
        break;
    default:
        if (car->surfaceSound)
        {
            sub_41d350(car->surfaceVoice, car->car);
            car->surfaceVoice = -1;
            car->surfaceSound = 0;
        }
        break;
    }
    if (car->engineVoice == -1)
    {
        car->engineVoice = sub_41d140(1, 0, car->car, 0, 0, &position);
        car->engineSound = g_46de58[car->model];
    }
    else
    {
        sub_41d230(car->engineVoice, car->car, car->state.enginePitch);
        sub_41d250(car->engineVoice, car->car, &position, car->state.engineVolume);
    }
}

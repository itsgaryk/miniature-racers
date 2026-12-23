/* Car power-ups: dispatch by type, the hammer and the second power-up. */
#include <stdlib.h>
#include "frontend.h"
#include "powerups.h"

void sub_42CBF0(Car *car)
{
    switch (car->powerUp) {
    case 1:
        sub_42D2F0(car);
        break;
    case 2:
        sub_42DB00(car);
        break;
    case 5:
        sub_42E090(car);
        break;
    case 6:
        sub_42E2D0(car);
        break;
    case 7:
        sub_42E420(car);
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        break;
    }
}

void sub_42CC50(Car *car)
{
    switch (car->powerUp) {
    case 1:
        sub_42D630(car);
        break;
    case 2:
        sub_42DC10(car);
        break;
    case 5:
        sub_42E130(car);
        break;
    case 6:
        sub_42E2E0(car);
        break;
    case 7:
        sub_42E6A0(car);
        break;
    case 8:
        sub_42EA50(car);
        break;
    case 9:
        sub_42EF80(car);
        break;
    case 10:
        break;
    case 11:
        sub_42F360(car);
        break;
    case 12:
        sub_42F5D0(car);
        break;
    default:
        if (car->field_138 == 14)
            sub_42EA50(car);
        else
            sub_42F750(car);
        break;
    }
}

void sub_42CCE0(Car *car)
{
    if (g_50D2CC) {
        g_50D2D0 = 1;
        return;
    }
    if (car->field_94 && !car->field_150 && !car->field_A8 && !car->field_158) {
        switch (car->powerUp) {
        case 1:
            sub_42D7F0(car);
            break;
        case 2:
            sub_42DE80(car);
            break;
        case 7:
            sub_42E820(car);
            break;
        case 8:
            sub_42EA70(car);
            break;
        case 10:
            sub_42F0B0(car);
            break;
        case 11:
            sub_42F3D0(car);
            break;
        case 5:
        case 6:
        case 9:
        case 12:
            break;
        default:
            if (car->field_138 == 14 && g_50D2AC == 0)
                sub_42EC20(car);
            else if (car->field_138 == 24)
                car->field_262 = sub_41D140(1, 1, car->index, 0, 0x80, &car->pos);
            else
                car->field_262 = sub_41D140(1, (car->index & 3) + 1, car->index, 0, 0x80, &car->pos);
            break;
        }
    }
}

void sub_42CE30(Car *car)
{
    if (car->field_94 && !car->field_158) {
        switch (car->powerUp) {
        case 1:
            sub_42DA20(car);
            break;
        case 2:
            sub_42DFB0(car);
            break;
        case 7:
            sub_42E920(car);
            break;
        case 8:
            sub_42EDD0(car, 300);
            break;
        case 10:
            sub_42F260(car);
            break;
        case 11:
            sub_42F4C0(car);
            break;
        case 5:
        case 6:
        case 9:
        case 12:
            break;
        default:
            if (car->field_138 == 14)
                sub_42EDD0(car, 440);
            break;
        }
    }
}

void sub_42CED0(Car *car)
{
    switch (car->powerUp) {
    case 1:
    case 2:
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    default:
        sub_42F720(car);
        break;
    }
}

void sub_42CF10(Car *car)
{
    int type = car->powerUp;

    switch (type) {
    case 1:
        sub_42D4B0(car);
        break;
    case 2:
        sub_42DE60(car);
        break;
    case 5:
        sub_42E2A0(car);
        break;
    case 6:
        sub_42E3E0(car);
        break;
    case 7:
        sub_42E590(car);
        break;
    case 8:
        sub_42EA40(car);
        break;
    case 9:
        sub_42EF70(car);
        break;
    case 10:
        sub_42F0A0(car);
        break;
    case 11:
        sub_42F3C0(car);
        break;
    case 12:
        sub_42F660(car);
        break;
    default:
        sub_42F720(car);
        break;
    }
    if (car->field_138 == 14 && type != 0)
        car->u.hammer.length = 0;
    sub_40D430(car);
    sub_4207F0(car);
    if (type >= 5 && type <= 6)
        sub_42F820(car);
}

void sub_42D000(Car *car)
{
    do
        sub_42CF10(car);
    while (car->powerUp != 0);
}

void sub_42D020(Car *car)
{
    car->field_288 = 0;
    switch (car->powerUp) {
    case 1:
        car->u.hammer.head->visible = 0;
        car->u.hammer.handle->visible = 0;
        break;
    case 2:
        car->u.balloon.model->visible = 0;
        break;
    case 5:
        car->u.balloon.model->visible = 0;
        break;
    case 7:
        sub_41C670(car->u.hammer.length, 0);
        break;
    case 9:
        break;
    case 8:
    case 10:
    case 11:
        break;
    }
    if (car->sound > -1)
        sub_41D250(car->sound, car->index, &car->pos, car->field_288);
}

void sub_42D0E0(Car *car)
{
    switch (car->powerUp) {
    case 1:
        car->u.hammer.head->visible = 1;
        car->u.hammer.handle->visible = 1;
        break;
    case 2:
        car->field_288 = 0x1E00;
        car->u.balloon.model->visible = 1;
        break;
    case 5:
        car->field_288 = 0x3F80;
        car->u.balloon.model->visible = 1;
        break;
    case 6:
        car->field_288 = 0x1068;
        break;
    case 7:
        sub_41C670(car->u.hammer.length, 1);
        break;
    case 9:
        car->field_288 = 0x3F80;
        break;
    case 8:
    case 10:
    case 11:
        break;
    }
}

void sub_42D1A0(Car *car)
{
    switch (car->powerUp) {
    case 1:
        sub_420A80(car, car->u.hammer.swings);
        break;
    case 2:
        sub_420A80(car, (car->u.balloon.limit - 70) / 10);
        break;
    case 5:
        sub_420A80(car, (s16)(car->u.hammer.swings / 18));
        break;
    case 6:
        sub_420A80(car, (s16)(car->u.hammer.swings / 25));
        break;
    case 7:
        sub_420A80(car, car->u.hammer.swings);
        break;
    case 8:
        sub_420A80(car, car->u.hammer.swings);
        break;
    case 9:
        sub_420A80(car, (s16)(car->u.hammer.swings / 11));
        break;
    case 10:
        sub_420A80(car, car->u.hammer.swings);
        break;
    case 11:
        sub_420A80(car, car->u.hammer.swings);
        break;
    case 12:
        sub_420A80(car, (s16)(car->u.hammer.swings / 5));
        break;
    }
}

void sub_42D2C0(Car *car)
{
    if (car->sound != -1) {
        sub_41D350(car->sound, car->index);
        car->sound = -1;
    }
}

/* Place the hammer's two models. */
void sub_42D2F0(Car *car)
{
    Hammer *hammer = &car->u.hammer;
    Model *model = hammer->head;
    SVec angle;
    SVec offset;
    Vec pos;
    Matrix m;
    s16 length = hammer->length;
    int height;

    angle.x = car->angle.x;
    angle.y = car->angle.y;
    angle.z = car->angle.z;
    sub_4495B0(&angle, &m);
    m.t[0] = car->pos.x;
    m.t[1] = car->pos.y;
    m.t[2] = car->pos.z;
    offset.x = 0;
    offset.y = -(length / 2);
    offset.z = 0;
    sub_448FE0(&m);
    sub_448FA0(&m);
    sub_4491C0(&offset, &g_5445A0, &pos);
    model->x = pos.x;
    model->y = pos.y;
    model->z = pos.z;
    height = 45 - (s16)(hammer->length / 9);
    sub_408E80(model, hammer->length - 10, height);
    model->angle.z = car->angle.z + 0x400;
    model->angle.y = car->angle.y;
    model->angle.x = car->angle.x;
    model->field_96 = car->model->field_96;

    model = car->u.hammer.handle;
    sub_408CD0(model, g_5940F8->frames + hammer->length * (0.6 / 55) + 29.0);
    model->x = hammer->headX;
    model->y = hammer->headY;
    model->z = hammer->headZ;
    model->angle.z = car->angle.z - 0x400;
    model->angle.y = car->angle.y;
    model->angle.x = car->angle.x;
    model->field_96 = car->model->field_96 - 5;
}

void sub_42D4B0(Car *car)
{
    car->powerUp = 0;
    sub_408F00(car->u.hammer.head);
    sub_408F00(car->u.hammer.handle);
}

/* Give the car a hammer. */
/* NONMATCHING: the zero register and the hammer pointer are swapped, and g_5940F8 is loaded later for both calls. */
void sub_42D4E0(Car *car)
{
    Hammer *hammer = &car->u.hammer;
    Vec pos = { 0, 0, 0 };

    sub_42D000(car);
    car->field_28C = 1;
    car->powerUp = 1;
    hammer->length = 50;
    hammer->speed = 0;
    hammer->victim = -1;
    hammer->swings = 5;
    hammer->head = sub_408630(g_5940F8->frames + 28, &pos, g_470010, 20, 20, g_470018, 0, 1, 0);
    hammer->handle = sub_408630(g_5940F8->frames + 29, &pos, g_470010, 60, 60, g_47001C, 0, 1, 0);
    sub_4207F0(car);
}

void sub_42D590(void)
{
    int i;
    Car *car;

    for (i = 0; i < g_50D2B4; i++) {
        car = &g_522B60[i];
        if (!car->field_150 && !car->field_158) {
            sub_41D070(0x31, car->index, 0, 0x80, &car->pos);
            sub_42D4E0(car);
        }
    }
}

void sub_42D600(Car *car)
{
    Hammer *hammer = &car->u.hammer;

    hammer->length = 50;
    hammer->speed = 0;
    hammer->victim = -1;
}

void sub_42D630(Car *car)
{
    Hammer *hammer = &car->u.hammer;

    car->u.hammer.length += hammer->speed;
    if (car->u.hammer.length > 250) {
        car->u.hammer.speed = -car->u.hammer.speed;
        sub_41D070(0x25, car->index, 0, 0x80, &car->pos);
        if (g_473580->field_6D == 4 && g_46E658) {
            NetMessage *msg = g_58FCD4;

            msg->car = car->index;
            msg->field_5 = 0x25;
            msg->field_6 = 0x80;
            sub_43A3F0(9);
        }
    }
    if (car->u.hammer.length < 50) {
        car->u.hammer.length = 50;
        car->u.hammer.speed = 0;
        car->u.hammer.victim = -1;
    }
    sub_42D730(car);
    if (car->u.hammer.speed > 0 && car->u.hammer.victim < 0)
        sub_42D890(car);
    if (car->u.hammer.victim >= 0)
        sub_42D930(car);
    if (car->u.hammer.swings == 0 && car->u.hammer.speed == 0)
        sub_42CF10(car);
}

/* Find where the head of the hammer is. */
void sub_42D730(Car *car)
{
    s16 length = car->u.hammer.length;
    SVec angle;
    SVec offset;
    Vec pos;
    Matrix m;

    angle.x = car->angle.x;
    angle.y = car->angle.y;
    angle.z = car->angle.z;
    sub_4495B0(&angle, &m);
    m.t[0] = car->pos.x;
    m.t[1] = car->pos.y;
    m.t[2] = car->pos.z;
    sub_448FE0(&m);
    sub_448FA0(&m);
    offset.x = 0;
    offset.y = -length;
    offset.z = 0;
    sub_4491C0(&offset, &g_5445A0, &pos);
    car->u.hammer.headX = pos.x;
    car->u.hammer.headY = pos.y;
    car->u.hammer.headZ = pos.z;
}

/* Swing the hammer. */
void sub_42D7F0(Car *car)
{
    if (car->u.hammer.length < 250) {
        car->u.hammer.speed = 20;
        if (car->u.hammer.swings > 0) {
            car->u.hammer.swings--;
            sub_420A80(car, car->u.hammer.swings);
            sub_41D070(0x24, car->index, 0, 0x80, &car->pos);
            if (g_473580->field_6D == 4 && g_46E658) {
            NetMessage *msg = g_58FCD4;

                msg->car = car->index;
                msg->field_5 = 0x24;
                msg->field_6 = 0x80;
                sub_43A3F0(9);
            }
        } else
            sub_42CF10(car);
    }
}

/* NONMATCHING: register allocation; the loop counter and z swap places and the distance call evaluates its
   arguments in the other order. */
void sub_42D890(Car *car)
{
    Hammer *hammer = &car->u.hammer;
    int x = hammer->headX;
    int y = hammer->headY;
    int z = hammer->headZ;
    int i;

    for (i = 0; i < g_50D2B4; i++) {
        if (&g_522B60[i] != car && abs(z - g_522B60[i].pos.z) < 30) {
            if (sub_429760(x - g_522B60[i].pos.x, y - g_522B60[i].pos.y) < 1500)
                car->u.hammer.victim = i;
        }
    }
}

/* Carry the car that was hit on the end of the hammer. */
void sub_42D930(Car *car)
{
    Hammer *hammer = &car->u.hammer;
    s16 victim = hammer->victim;

    g_522B60[victim].fine.x = hammer->headX << 8;
    g_522B60[victim].fine.y = hammer->headY << 8;
    g_522B60[victim].velX = car->velX + sub_429550(car->angle.z) * -1706 / 4096;
    g_522B60[victim].velY = car->velY + sub_4295B0(car->angle.z) * 1706 / 4096;
    if (hammer->length < 100 && hammer->speed < 0 && car->velZ > -100) {
        g_522B60[victim].velZ = -1000;
        g_522B60[victim].fine.z -= 5000;
    }
}

/* Swing at any car just ahead. */
/* NONMATCHING: the car and the loop counter are in other registers, and the two distance table pointers
   are set up in the other order. */
void sub_42DA20(Car *car)
{
    int i;
    int index = car->index;
    int distance;
    int angle;

    for (i = 0; i < g_50D2B4; i++) {
        if (index != i) {
            if (index > i)
                distance = g_50D0C0[i][index];
            else
                distance = g_50D0C0[index][i];
            if (distance < 200 && car->u.hammer.speed == 0) {
                angle = sub_429670(g_522B60[i].pos.x - car->pos.x, g_522B60[i].pos.y - car->pos.y);
                angle = (angle - car->angle.z + 0x400) & 0xFFF;
                if (angle < 0xE3 || angle > 0xF1D)
                    sub_42D7F0(car);
            }
        }
    }
}

void sub_42DB00(Car *car)
{
    Balloon *balloon = &car->u.balloon;
    Model *model = balloon->model;
    u8 colour[3];

    model->x = car->pos.x;
    model->y = car->pos.y;
    model->z = car->pos.z;
    sub_408E80(model, car->u.balloon.size, car->u.balloon.size);
    colour[0] = balloon->shade;
    colour[1] = balloon->shade;
    colour[2] = balloon->shade;
    sub_408E40(model, colour);
    if (balloon->grow != 0 && balloon->held == 0) {
        sub_408CC0(model, 0);
        balloon->shade = 250;
    } else {
        balloon->shade = 100;
        sub_408CC0(model, 1);
    }
    sub_408CD0(model, balloon->frame / 4 + g_5940F8->frames + 20);
    model->angle.z = 0;
    if (balloon->grow)
        balloon->frame += 4;
    else
        balloon->frame++;
    if (balloon->frame >= 32)
        balloon->frame = 0;
    model->angle.y = car->angle.y;
    model->angle.x = car->angle.x;
    model->field_96 = car->model->field_96;
}

void sub_42DC10(Car *car)
{
    Balloon *balloon = &car->u.balloon;

    balloon->size += balloon->grow;
    if (balloon->size > balloon->maxSize)
        balloon->grow = -balloon->grow;
    if (balloon->size < balloon->limit && balloon->held == 0) {
        balloon->size = balloon->limit;
        balloon->grow = 0;
        car->u.balloon.limit -= 10;
        sub_420A80(car, (balloon->limit - 70) / 10);
        if (car->u.balloon.limit <= 70)
            sub_42CF10(car);
    }
    if (balloon->size > balloon->limit && balloon->held) {
        balloon->size = balloon->limit;
        balloon->grow = 0;
        balloon->held = 0;
    }
    sub_41D250(car->sound, car->index, &car->pos, car->field_288);
}

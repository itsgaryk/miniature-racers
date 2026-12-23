/* The cars' models, shadows and sounds during a race. */
#include <string.h>
#include "race_cars.h"
#include "camera_menu.h"

/* NONMATCHING: the 400 minimum and the loop test are ordered differently (64 bytes). */
void sub_4529A0(void)
{
    int i;
    int distance;

    memset(g_543AE0, 0, sizeof(g_543AE0));
    for (i = 0; i < g_50D2B4; i++) {
        Car *car = &g_543AE0[i];
        int colour;

        car->index = i;
        colour = g_473580->slots[i].field_C;
        car->vehicle = g_539D80[colour];
        car->field_74 = 0;
        car->field_80 = sub_41C380(car->index * 2 + 0x80, "", "", 0, 0, 1);
        car->field_82 = sub_41C380(car->index * 2 + 0x81, "", "", 0, 0, 1);
        if (car->vehicle == 0x1A || car->vehicle == 0xC)
            car->model = sub_4088B0(colour, 110, 110);
        else
            car->model = sub_4088B0(colour, 75, 75);
        car->model->field_6E = 0;
        car->field_70 = sub_420CD0(g_5940F8->field_4 + 11, "", 0);
        car->hornSound = -1;
        car->skidSound = -1;
        car->engineSound = -1;
        car->field_108 = -1;
        car->engineId = g_46DE58[car->vehicle];
        car->extraSound = -1;
        car->extraSoundKind = 0;
        car->field_7C = g_50D52C;
    }
    if (g_473580->field_6D == 4) {
        if (g_50D2A8 == 1)
            g_50D2A4 = -1;
        else
            g_50D2A4 = g_592DF8;
    }
    distance = 400;
    if (g_50D598 >= 400)
        distance = g_50D598;
    g_50D514 = sub_429550(g_50D594) * 12 / sub_429610(distance);
    g_50D518 = -(sub_4295B0(g_50D594) * 12 / sub_429610(distance));
    g_50D524 = 0;
    g_50D528 = 0;
    g_50D530 = -1;
}

void sub_452BB0(Car *car)
{
    int shadow = car->field_F2;
    Matrix body;
    Matrix turn;
    Vector moved;
    SVector angles;
    SVector rot;
    SVector offset;

    rot.x = car->heading;
    rot.y = 0;
    rot.z = 0;
    sub_4495B0(&rot, &turn);
    rot.x = car->rot.x;
    rot.y = car->rot.y;
    rot.z = car->rot.z;
    sub_4495B0(&rot, &body);
    sub_449940(&body, car->field_24);
    sub_449940(&body, &turn);
    body.t.x = car->x;
    body.t.y = car->y;
    body.t.z = car->z;
    offset.x = 0;
    offset.y = -80;
    offset.z = 0;
    sub_448FE0(&body);
    sub_448FA0(&body);
    sub_4491C0(&offset, g_5445A0, &moved);
    offset.x = moved.x;
    offset.y = moved.y;
    offset.z = moved.z;
    angles.x = car->rot.x;
    angles.y = car->rot.y;
    angles.z = car->rot.z;
    sub_41C850(shadow, &offset, &angles);
    sub_41C8F0(shadow, car->field_24);
    sub_41C8F0(shadow, &turn);
    g_4CDD04[shadow].field_0 = car->model->field_96;
    sub_41C910(shadow, car->field_58);
    g_4CDD04[shadow].field_4 = car->flags & 0x80;
}

void sub_452D10(Car *car)
{
    SceneObject *object = car->field_F4;

    object->x = car->x;
    object->y = car->y;
    object->z = car->z;
    sub_408E80(object, car->heading, car->heading);
    sub_408CD0(object, g_5940F8->field_4 + car->frame / 4 + 20);
    if (++car->frame >= 32)
        car->frame = 0;
    object->rotY = car->rot.y;
    object->rotX = car->rot.x;
    object->rotZ = 0;
    object->field_96 = car->model->field_96;
    object->field_6E = car->flags & 0x80;
}

/* NONMATCHING: the car and object pointers swap esi and edi (65 bytes). */
void sub_452DC0(Car *car)
{
    s16 size = car->heading;
    SceneObject *object = car->field_F4;
    Matrix body;
    Vector moved;
    SVector rot;
    SVector offset;
    int height;

    rot.x = car->rot.x;
    rot.y = car->rot.y;
    rot.z = car->rot.z;
    sub_4495B0(&rot, &body);
    body.t.x = car->x;
    body.t.y = car->y;
    body.t.z = car->z;
    offset.x = 0;
    offset.y = -(size / 2);
    offset.z = 0;
    sub_448FE0(&body);
    sub_448FA0(&body);
    sub_4491C0(&offset, g_5445A0, &moved);
    object->x = moved.x;
    object->y = moved.y;
    object->z = moved.z;
    height = 45 - size / 9;
    sub_408E80(object, size - 10, height);
    object->rotZ = car->rot.z + 0x400;
    object->rotY = car->rot.y;
    object->rotX = car->rot.x;
    object->field_96 = car->model->field_96;
    object->field_6E = car->flags & 0x80;
    object = car->field_F8;
    sub_408CD0(object, size * 0.25 + g_5940F8->field_4 + 20.0);
    offset.x = 0;
    offset.y = -size;
    offset.z = 0;
    sub_4491C0(&offset, g_5445A0, &moved);
    object->x = moved.x;
    object->y = moved.y;
    object->z = moved.z;
    object->rotZ = car->rot.z - 0x400;
    object->rotY = car->rot.y;
    object->rotX = car->rot.x;
    object->field_96 = car->model->field_96 - 5;
    object->field_6E = car->flags & 0x80;
}

void sub_452F90(Car *car)
{
    Vector position;
    int value;

    position.x = car->x;
    position.y = car->y;
    position.z = car->z;
    if (car->flags & 0x8000) {
        if (car->skidSound == -1)
            car->skidSound = sub_41D140(0, sub_409B00() % 6 + 24, car->index, sub_409B00() % 5, 30, &position);
        if (!car->effectTimer && !(car->flags & 0xF)) {
            sub_44C870(&position, car->model->field_96, car->effectAngle, 75);
            car->effectAngle += 700;
            car->effectTimer = 6;
        }
        sub_41D250(car->skidSound, car->index, &position, 0xF00);
    } else if (car->skidSound != -1) {
        sub_41D350(car->skidSound, car->index);
        car->skidSound = -1;
    }
    if (car->flags & 0x100) {
        if (car->hornSound == -1) {
            car->hornSound = sub_41D140(1, (car->index & 3) + 1, car->index, 0, 100, &position);
        } else {
            sub_41D250(car->hornSound, car->index, &position, 0x3200);
            sub_41D230(car->hornSound, 0, car->field_20);
        }
    } else if (car->hornSound != -1) {
        sub_41D350(car->hornSound, car->index);
        car->hornSound = -1;
    }
    switch (car->flags & 0xF) {
    case 1:
        value = (s16)(car->speed / 187);
        if (car->field_78)
            car->field_78->field_4C = 2;
        else
            car->field_78 = sub_44CF10(car->index);
        if (car->extraSoundKind != 1) {
            sub_41D350(car->extraSound, car->index);
            car->extraSoundKind = 1;
            car->extraSound = sub_41D140(0, 0x34, car->index, 0, value, &position);
        } else {
            if (value > 0x40)
                value = 0x40;
            sub_41D250(car->extraSound, car->index, &position, value << 7);
        }
        if (!car->effectTimer) {
            sub_44D320(car->index);
            car->effectTimer = 4;
        }
        break;
    case 3:
        value = (s16)(car->speed / 27);
        if (car->extraSoundKind != 2) {
            sub_41D350(car->extraSound, car->index);
            car->extraSoundKind = 2;
            car->extraSound = sub_41D140(0, 0x32, car->index, 0, value, &position);
        } else {
            sub_41D250(car->extraSound, car->index, &position, value << 7);
        }
        break;
    case 6:
        if ((car->vehicle == 5 || car->vehicle == 6 || car->vehicle == 17 || car->vehicle == 10) &&
            !car->effectTimer) {
            sub_44CB50(car->index);
            car->effectTimer = 4;
        }
        break;
    case 8:
        value = (s16)(car->speed / 32);
        if (value > 0x7F)
            value = 0x7F;
        if (car->extraSoundKind != 4) {
            sub_41D350(car->extraSound, car->index);
            car->extraSoundKind = 4;
            car->extraSound = sub_41D140(0, 0x36, car->index, 0, value, &position);
        } else {
            sub_41D250(car->extraSound, car->index, &position, value << 7);
        }
        break;
    case 10:
        if (!car->effectTimer && car->speed > 1000) {
            value = (s16)(car->speed / 40);
            if (value > 100)
                value = 100;
            sub_44C870(&position, car->model->field_96, car->effectAngle, value);
            car->effectAngle += 700;
            car->effectTimer = 4;
        }
        break;
    default:
        if (car->extraSoundKind) {
            sub_41D350(car->extraSound, car->index);
            car->extraSound = -1;
            car->extraSoundKind = 0;
        }
        break;
    }
    if (car->engineSound == -1) {
        car->engineSound = sub_41D140(1, 0, car->index, 0, 0, &position);
        car->engineId = g_46DE58[car->vehicle];
    } else {
        sub_41D230(car->engineSound, car->index, car->field_1A);
        sub_41D250(car->engineSound, car->index, &position, car->field_1C);
    }
}

/* The race camera. */
#include "race_camera.h"

/* NONMATCHING: order of the first zero stores (61 bytes differ). */
void sub_4574D0(Camera *camera)
{
    camera->field_0 = camera->field_8 = camera->field_C = 0;
    camera->field_10 = 1000;
    camera->field_2 = camera->field_14 = 0;
    camera->field_4 = camera->field_18 = 0;
    camera->field_1C = -1000;
    camera->field_64 = camera->field_68 = 0;
    camera->field_54 = 0;
    camera->field_60 = 0;
    camera->field_58 = 1;
    camera->field_5C = 1;
    camera->field_6C = 1000;
    sub_457BC0(&camera->field_78, 0);
    sub_457BC0(&camera->field_8C, 1000);
    sub_457BC0(&camera->field_A0, 0);
    g_50D378 = 0;
    g_50D37C = 0;
    g_50D384 = 1;
    if (g_50D2A8 != 1)
        g_50D384 = 0;
    g_50D388 = 0;
    g_50D390 = 0;
    g_50D380 = 0;
    camera->field_B8 = camera->field_8 - camera->field_14;
    camera->field_BC = camera->field_C - camera->field_18;
    camera->field_C0 = camera->field_10 - camera->field_1C;
    sub_457B00(camera);
}

void sub_4575B0(Camera *camera)
{
    int angle;
    int distance;

    if (g_50D388) {
        if (((g_50D38C + 0x400) & 0xFFF) < 0x800)
            g_50D390 = (camera->field_14 - g_50D3FC) * abs(g_50D38C) * 2 / (g_50D400 - g_50D3FC);
        else
            g_50D390 = (g_50D400 - camera->field_14) * (0x800 - abs(g_50D38C)) * 2 / (g_50D400 - g_50D3FC);
    }
    sub_457740(camera);
    distance = camera->field_68;
    angle = camera->field_64;
    if (g_50D388)
        angle = g_50D390 - angle;
    camera->field_4 = -angle;
    camera->field_0 = sub_449510(camera->field_10, distance) - 0x400;
    if (g_50D454 && !g_50D2E0) {
        camera->field_4 += (sub_409B00() - 0x8000) / ((g_50D448 * 5 + 50) * 40);
        camera->field_0 += (sub_409B00() - 0x8000) / ((g_50D448 * 5 + 50) * 40);
    }
}

void sub_4576C0(Camera *camera, CameraView *view)
{
    if (abs(camera->field_0) > 2000) {
        if (camera->field_0 < 0)
            view->field_0 = -2000;
        else
            view->field_0 = 2000;
    } else
        view->field_0 = camera->field_0;
    view->field_2 = camera->field_2;
    view->field_4 = camera->field_4;
    camera->field_B8 = view->field_8 = camera->field_8 - camera->field_14;
    camera->field_BC = view->field_C = camera->field_C - camera->field_18;
    camera->field_C0 = view->field_10 = camera->field_10 - camera->field_1C;
}

void sub_457740(Camera *camera)
{
    int angle = camera->field_64;

    if (g_50D388)
        angle = g_50D390 - angle;
    angle = (-0x800 - angle) & 0xFFF;
    camera->field_8 = sub_429550(angle) * camera->field_68 / 4096;
    camera->field_C = sub_4295B0(angle) * camera->field_68 / 4096;
}

void sub_4577A0(Camera *camera, u16 preset)
{
    if (preset >= 50 && !g_50D2A8)
        preset -= 50;
    if (camera->field_6C == preset)
        return;
    if (camera->field_60)
        return;
    camera->field_6C = preset;
    if (g_50D380) {
        sub_457A20(g_4D1040[0].distance, &camera->field_78, 70);
        sub_457A20(g_4D1040[0].height, &camera->field_8C, 70);
        sub_4579F0(g_4D1040[0].angle, &camera->field_A0, 70);
    } else if (camera->field_5C) {
        sub_457A20(g_4D1040[preset].distance, &camera->field_78, 70);
        sub_457A20(g_4D1040[preset].height, &camera->field_8C, 70);
        sub_4579F0(g_4D1040[preset].angle, &camera->field_A0, 70);
        camera->field_5C = 0;
    } else {
        sub_457A20(g_4D1040[preset].distance, &camera->field_78, 70);
        sub_457A20(g_4D1040[preset].height, &camera->field_8C, 70);
        sub_4579F0(g_4D1040[preset].angle, &camera->field_A0, 70);
    }
    camera->field_B4 = 0;
}

void sub_4578D0(Camera *camera, s16 distance, s16 height, s16 angle, s16 frames)
{
    if (g_50D380) {
        sub_457A20(g_4D1040[0].distance, &camera->field_78, 70);
        sub_457A20(g_4D1040[0].height, &camera->field_8C, 70);
        sub_457A20(g_4D1040[0].angle, &camera->field_A0, 70);
    } else {
        sub_457A20(distance, &camera->field_78, frames);
        sub_457A20(height, &camera->field_8C, frames);
        while (angle - 0x800 > (camera->field_A0.value >> 8))
            angle -= 0x1000;
        while (angle + 0x800 < (camera->field_A0.value >> 8))
            angle += 0x1000;
        sub_457A20(angle, &camera->field_A0, frames);
    }
    camera->field_B4 = 0;
}

void sub_4579A0(Camera *camera, s16 distance, s16 height, s16 angle)
{
    camera->field_68 = sub_457BC0(&camera->field_78, distance);
    camera->field_10 = sub_457BC0(&camera->field_8C, height);
    camera->field_64 = sub_457BC0(&camera->field_A0, angle);
    sub_457B00(camera);
}

void sub_4579F0(int angle, Ease *ease, s16 frames)
{
    int current = ease->value >> 8;

    angle = (angle - current) & 0xFFF;
    if (angle >= 0x800)
        angle -= 0xFFF;
    sub_457A20(angle + current, ease, frames);
}

/* NONMATCHING: same instructions and size, registers differ (frame count held in esi, not ebx). */
void sub_457A20(int target, Ease *ease, s16 frames)
{
    int gap = (target - ease->value / 256) * 2;
    int speed = ease->speed / 256;
    int drift = speed * frames;
    int root = sub_429710(sub_429750(drift - gap) + sub_429750(drift));
    int remaining = gap - drift;
    int a = ((remaining - root) << 8) / (frames * frames);
    int b = ((remaining + root) << 8) / (frames * frames);

    if (abs(b) >= abs(a))
        a = b;
    ease->accel = a;
    if (a)
        ease->turnFrame = frames / 2 - (speed << 8) / (a * 2);
    else
        ease->turnFrame = 1000;
    ease->active = 1;
    ease->endFrame = frames;
}

void sub_457B00(Camera *camera)
{
    camera->field_B4++;
    if (camera->field_78.active)
        camera->field_68 = sub_457B60(&camera->field_78, camera);
    if (camera->field_8C.active)
        camera->field_10 = sub_457B60(&camera->field_8C, camera);
    if (camera->field_A0.active)
        camera->field_64 = sub_457B60(&camera->field_A0, camera);
}

int sub_457B60(Ease *ease, Camera *camera)
{
    ease->value += ease->speed;
    ease->speed += ease->accel;
    if (ease->turnFrame == camera->field_B4)
        ease->accel = -ease->accel;
    if (ease->endFrame == camera->field_B4) {
        ease->speed = 0;
        ease->accel = 0;
        ease->active = 0;
    }
    return ease->value / 256;
}

int sub_457BC0(Ease *ease, int value)
{
    ease->value = value << 8;
    ease->speed = 0;
    ease->accel = 0;
    ease->active = 0;
    return value;
}

void sub_457BE0(Camera *camera, int x, int y, int z)
{
    if (g_50D374) {
        sub_457E20(x, y, z, g_50D398, g_50D39C);
    } else if (g_50D378) {
        sub_457C70(camera, x, y, z);
    } else {
        camera->field_2C = x;
        camera->field_30 = y;
        camera->field_34 = z;
        camera->field_14 = x;
        camera->field_18 = y;
        if (g_50D380)
            camera->field_1C = 0;
        else
            camera->field_1C = z;
    }
}

void sub_457C70(Camera *camera, int x, int y, int z)
{
    int dx, dy, dz;
    int angle;
    int distance;

    camera->field_2C = x;
    camera->field_30 = y;
    camera->field_34 = z;
    dx = camera->field_14 - x;
    dy = camera->field_18 - y;
    dz = abs(camera->field_1C - z);
    if (g_50D37C && dz > 200) {
        g_50D37C = 0;
        camera->field_5C = 1;
        camera->field_6C = 1000;
        g_50D378 = 0;
        camera->field_14 = x;
        camera->field_18 = y;
        camera->field_1C = z;
        return;
    }
    distance = sub_448F40(sub_429760(dx, dy));
    if (g_50D3D0 > distance) {
        camera->field_14 = x;
        camera->field_18 = y;
        if (g_50D3D0 > dz) {
            g_50D378 = 0;
            g_50D37C = 0;
        }
    } else {
        distance = (distance - g_50D3D0) / 16 + g_50D3D0;
        angle = sub_429670(dx, dy);
        camera->field_14 -= sub_4295B0(angle) * distance / 4096;
        camera->field_18 -= sub_429550(angle) * distance / 4096;
    }
    if (g_50D3D0 > dz)
        camera->field_1C = z;
    else if (z > camera->field_1C)
        camera->field_1C = g_50D3D0 + (dz - g_50D3D0) / 8 + camera->field_1C;
    else
        camera->field_1C = (g_50D3D0 - dz) / 8 - g_50D3D0 + camera->field_1C;
}

void sub_457E00(int mode, int frames)
{
    g_50D398 = mode;
    g_50D39C = frames;
    g_50D374 = 1;
}

void sub_457E20(int x, int y, int z, int mode, int frames)
{
    g_50D1D8.targetX = x;
    g_50D1D8.targetY = y;
    g_50D1D8.targetZ = z;
    g_50D1D8.frames = frames;
    g_50D1D8.active = 1;
    g_50D1D8.posX = g_50D1D8.x << 8;
    g_50D1D8.posY = g_50D1D8.y << 8;
    g_50D1D8.posZ = g_50D1D8.z << 8;
    g_50D1D8.mode = mode;
    if (!mode) {
        g_50D1D8.speedX = ((x - g_50D1D8.x) << 8) / frames;
        g_50D1D8.speedY = ((y - g_50D1D8.y) << 8) / frames;
        g_50D1D8.speedZ = ((z - g_50D1D8.z) << 8) / frames;
    } else {
        g_50D1D8.speedX = 0;
        g_50D1D8.speedY = 0;
        g_50D1D8.speedZ = 0;
        g_50D1D8.accelX = ((x - g_50D1D8.x) << 10) / (frames * frames);
        g_50D1D8.accelY = ((y - g_50D1D8.y) << 10) / (frames * frames);
        g_50D1D8.accelZ = ((z - g_50D1D8.z) << 10) / (frames * frames);
        g_50D1D8.turnFrame = frames / 2;
    }
    g_50D374 = 0;
}

void sub_457F40(MovingObject *object)
{
    object->move.frames--;
    if (!object->move.frames)
        object->move.active = 0;
    object->move.posX += object->move.speedX;
    object->move.posY += object->move.speedY;
    object->move.posZ += object->move.speedZ;
    if (object->move.mode == 1) {
        object->move.speedX += object->move.accelX;
        object->move.speedY += object->move.accelY;
        object->move.speedZ += object->move.accelZ;
        if (object->move.turnFrame == object->move.frames) {
            object->move.accelX = -object->move.accelX;
            object->move.accelY = -object->move.accelY;
            object->move.accelZ = -object->move.accelZ;
        }
    }
    object->move.x = object->move.posX / 256;
    object->move.y = object->move.posY / 256;
    object->move.z = object->move.posZ / 256;
}

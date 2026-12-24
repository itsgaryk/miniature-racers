/* racecamera.c -- the camera that follows the race */

#include <stdlib.h>

#include "gamemath.h"
#include "geometry.h"
#include "option.h"
#include "race.h"
#include "racecamera.h"

// GLOBAL: 0x004d1040
cameraPreset_t g_4d1040[MAX_VIEWS];

// FUNCTION: 0x004574d0
void sub_4574d0(camera_t *camera)
{
    camera->x = 0;
    camera->y = 0;
    camera->z = 1000;
    camera->targetX = 0;
    camera->targetY = 0;
    camera->angle.vx = 0;
    camera->angle.vy = 0;
    camera->angle.vz = 0;
    camera->targetZ = -1000;
    camera->heading = camera->distance = 0;
    camera->moving = 0;
    camera->unk_60 = 0;
    camera->started = 1;
    camera->unk_5c = 1;
    camera->preset = 1000;
    sub_457bc0(&camera->distanceEase, 0);
    sub_457bc0(&camera->heightEase, 1000);
    sub_457bc0(&camera->headingEase, 0);
    g_race.unk_1b4 = 0;
    g_race.unk_1b8 = 0;
    if (g_race.unk_e4 == 1)
        g_race.unk_1c0 = 1;
    else
        g_race.unk_1c0 = 0;
    g_race.unk_1c4 = 0;
    g_race.unk_1cc = 0;
    g_race.unk_1bc = 0;
    camera->view.vx = camera->x - camera->targetX;
    camera->view.vy = camera->y - camera->targetY;
    camera->view.vz = camera->z - camera->targetZ;
    sub_457b00(camera);
}

// FUNCTION: 0x004575b0
void sub_4575b0(camera_t *camera)
{
    s32 angle;
    s32 distance;

    if (g_race.unk_1c4)
    {
        if (((g_race.unk_1c8 + 0x400) & 0xfff) < 0x800)
            g_race.unk_1cc = (camera->targetX - g_race.minX) * abs(g_race.unk_1c8) * 2 /
                             (g_race.maxX - g_race.minX);
        else
            g_race.unk_1cc = (g_race.maxX - camera->targetX) * (0x800 - abs(g_race.unk_1c8)) *
                             2 / (g_race.maxX - g_race.minX);
    }
    sub_457740(camera);
    distance = camera->distance;
    angle = camera->heading;
    if (g_race.unk_1c4)
        angle = g_race.unk_1cc - angle;
    camera->angle.vz = -angle;
    camera->angle.vx = ratan2(camera->z, distance) - 0x400;
    if (g_race.shake.active && !g_race.unk_11c)
    {
        camera->angle.vz += (sub_409b00() - 0x8000) / ((g_race.shake.time * 5 + 50) * 40);
        camera->angle.vx += (sub_409b00() - 0x8000) / ((g_race.shake.time * 5 + 50) * 40);
    }
}

// FUNCTION: 0x004576c0
void sub_4576c0(camera_t *camera, viewPoint_t *view)
{
    if (abs(camera->angle.vx) > 2000)
    {
        if (camera->angle.vx < 0)
            view->angle.vx = -2000;
        else
            view->angle.vx = 2000;
    }
    else
        view->angle.vx = camera->angle.vx;
    view->angle.vy = camera->angle.vy;
    view->angle.vz = camera->angle.vz;
    camera->view.vx = view->pos.vx = camera->x - camera->targetX;
    camera->view.vy = view->pos.vy = camera->y - camera->targetY;
    camera->view.vz = view->pos.vz = camera->z - camera->targetZ;
}

// FUNCTION: 0x00457740
void sub_457740(camera_t *camera)
{
    s32 angle = camera->heading;

    if (g_race.unk_1c4)
        angle = g_race.unk_1cc - angle;
    angle = (-0x800 - angle) & 0xfff;
    camera->x = Sin(angle) * camera->distance / 4096;
    camera->y = Cos(angle) * camera->distance / 4096;
}

// FUNCTION: 0x004577a0
void sub_4577a0(camera_t *camera, u16 preset)
{
    if (preset >= 50 && !g_race.unk_e4)
        preset -= 50;
    if (camera->preset == preset)
        return;
    if (camera->unk_60)
        return;
    camera->preset = preset;
    if (g_race.unk_1bc)
    {
        sub_457a20(g_4d1040[0].distance, &camera->distanceEase, 70);
        sub_457a20(g_4d1040[0].height, &camera->heightEase, 70);
        sub_4579f0(g_4d1040[0].heading, &camera->headingEase, 70);
    }
    else if (camera->unk_5c)
    {
        sub_457a20(g_4d1040[preset].distance, &camera->distanceEase, 70);
        sub_457a20(g_4d1040[preset].height, &camera->heightEase, 70);
        sub_4579f0(g_4d1040[preset].heading, &camera->headingEase, 70);
        camera->unk_5c = 0;
    }
    else
    {
        sub_457a20(g_4d1040[preset].distance, &camera->distanceEase, 70);
        sub_457a20(g_4d1040[preset].height, &camera->heightEase, 70);
        sub_4579f0(g_4d1040[preset].heading, &camera->headingEase, 70);
    }
    camera->easeFrame = 0;
}

// FUNCTION: 0x004578d0
void sub_4578d0(camera_t *camera, s16 distance, s16 height, s16 angle, s16 frames)
{
    if (g_race.unk_1bc)
    {
        sub_457a20(g_4d1040[0].distance, &camera->distanceEase, 70);
        sub_457a20(g_4d1040[0].height, &camera->heightEase, 70);
        sub_457a20(g_4d1040[0].heading, &camera->headingEase, 70);
    }
    else
    {
        sub_457a20(distance, &camera->distanceEase, frames);
        sub_457a20(height, &camera->heightEase, frames);
        while (angle - 0x800 > (camera->headingEase.value >> 8))
            angle -= 0x1000;
        while (angle + 0x800 < (camera->headingEase.value >> 8))
            angle += 0x1000;
        sub_457a20(angle, &camera->headingEase, frames);
    }
    camera->easeFrame = 0;
}

// FUNCTION: 0x004579a0
void sub_4579a0(camera_t *camera, s16 distance, s16 height, s16 angle)
{
    camera->distance = sub_457bc0(&camera->distanceEase, distance);
    camera->z = sub_457bc0(&camera->heightEase, height);
    camera->heading = sub_457bc0(&camera->headingEase, angle);
    sub_457b00(camera);
}

// FUNCTION: 0x004579f0
void sub_4579f0(s32 angle, ease_t *ease, s16 frames)
{
    s32 current = ease->value >> 8;

    angle = (angle - current) & 0xfff;
    if (angle >= 0x800)
        angle -= 0xfff;
    sub_457a20(angle + current, ease, frames);
}

// FUNCTION: 0x00457a20
void sub_457a20(s32 target, ease_t *ease, s16 frames)
{
    s32 gap = target - ease->value / 256;
    s32 speed = ease->speed / 256;
    s32 drift = speed * frames;
    s32 root = SquareRoot(sub_429750(drift - gap * 2) + sub_429750(drift));
    s32 remaining = gap * 2 - drift;
    s32 a = ((remaining - root) << 8) / (frames * frames);
    s32 b = ((remaining + root) << 8) / (frames * frames);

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

// FUNCTION: 0x00457b00
void sub_457b00(camera_t *camera)
{
    camera->easeFrame++;
    if (camera->distanceEase.active)
        camera->distance = sub_457b60(&camera->distanceEase, camera);
    if (camera->heightEase.active)
        camera->z = sub_457b60(&camera->heightEase, camera);
    if (camera->headingEase.active)
        camera->heading = sub_457b60(&camera->headingEase, camera);
}

// FUNCTION: 0x00457b60
s32 sub_457b60(ease_t *ease, camera_t *camera)
{
    ease->value += ease->speed;
    ease->speed += ease->accel;
    if (ease->turnFrame == camera->easeFrame)
        ease->accel = -ease->accel;
    if (ease->endFrame == camera->easeFrame)
    {
        ease->speed = 0;
        ease->accel = 0;
        ease->active = 0;
    }
    return ease->value / 256;
}

// FUNCTION: 0x00457bc0
s32 sub_457bc0(ease_t *ease, s32 value)
{
    ease->value = value << 8;
    ease->speed = 0;
    ease->accel = 0;
    ease->active = 0;
    return value;
}

// FUNCTION: 0x00457be0
void sub_457be0(camera_t *camera, s32 x, s32 y, s32 z)
{
    if (g_race.unk_1b0)
    {
        sub_457e20(x, y, z, g_race.unk_1d4, g_race.unk_1d8);
    }
    else if (g_race.unk_1b4)
    {
        sub_457c70(camera, x, y, z);
    }
    else
    {
        camera->followX = x;
        camera->followY = y;
        camera->followZ = z;
        camera->targetX = x;
        camera->targetY = y;
        if (g_race.unk_1bc)
            camera->targetZ = 0;
        else
            camera->targetZ = z;
    }
}

// FUNCTION: 0x00457c70
void sub_457c70(camera_t *camera, s32 x, s32 y, s32 z)
{
    s32 dx, dy, dz;
    s32 angle;
    s32 distance;

    camera->followX = x;
    camera->followY = y;
    camera->followZ = z;
    dx = camera->targetX - x;
    dy = camera->targetY - y;
    dz = abs(camera->targetZ - z);
    if (g_race.unk_1b8 && dz > 200)
    {
        g_race.unk_1b8 = 0;
        camera->unk_5c = 1;
        camera->preset = 1000;
        g_race.unk_1b4 = 0;
        camera->targetX = x;
        camera->targetY = y;
        camera->targetZ = z;
        return;
    }
    distance = SquareRoot12(SumOfSquares(dx, dy));
    if (g_race.unk_20c > distance)
    {
        camera->targetX = x;
        camera->targetY = y;
        if (g_race.unk_20c > dz)
        {
            g_race.unk_1b4 = 0;
            g_race.unk_1b8 = 0;
        }
    }
    else
    {
        distance = (distance - g_race.unk_20c) / 16 + g_race.unk_20c;
        angle = ArcTan(dx, dy);
        camera->targetX -= Cos(angle) * distance / 4096;
        camera->targetY -= Sin(angle) * distance / 4096;
    }
    if (g_race.unk_20c > dz)
        camera->targetZ = z;
    else if (z > camera->targetZ)
        camera->targetZ = g_race.unk_20c + (dz - g_race.unk_20c) / 8 + camera->targetZ;
    else
        camera->targetZ = (g_race.unk_20c - dz) / 8 - g_race.unk_20c + camera->targetZ;
}

// FUNCTION: 0x00457e00
void sub_457e00(s32 mode, s32 frames)
{
    g_race.unk_1d4 = mode;
    g_race.unk_1d8 = frames;
    g_race.unk_1b0 = 1;
}

// FUNCTION: 0x00457e20
void sub_457e20(s32 x, s32 y, s32 z, s32 mode, s32 frames)
{
    g_race.camera.followX = x;
    g_race.camera.followY = y;
    g_race.camera.followZ = z;
    g_race.camera.moveFrames = frames;
    g_race.camera.moving = 1;
    g_race.camera.moveX = g_race.camera.targetX << 8;
    g_race.camera.moveY = g_race.camera.targetY << 8;
    g_race.camera.moveZ = g_race.camera.targetZ << 8;
    g_race.camera.moveMode = mode;
    if (!mode)
    {
        g_race.camera.speedX = ((x - g_race.camera.targetX) << 8) / frames;
        g_race.camera.speedY = ((y - g_race.camera.targetY) << 8) / frames;
        g_race.camera.speedZ = ((z - g_race.camera.targetZ) << 8) / frames;
    }
    else
    {
        g_race.camera.speedX = 0;
        g_race.camera.speedY = 0;
        g_race.camera.speedZ = 0;
        g_race.camera.accelX = ((x - g_race.camera.targetX) << 10) / (frames * frames);
        g_race.camera.accelY = ((y - g_race.camera.targetY) << 10) / (frames * frames);
        g_race.camera.accelZ = ((z - g_race.camera.targetZ) << 10) / (frames * frames);
        g_race.camera.moveTurn = frames / 2;
    }
    g_race.unk_1b0 = 0;
}

// FUNCTION: 0x00457f40
void sub_457f40(camera_t *camera)
{
    camera->moveFrames--;
    if (!camera->moveFrames)
        camera->moving = 0;
    camera->moveX += camera->speedX;
    camera->moveY += camera->speedY;
    camera->moveZ += camera->speedZ;
    if (camera->moveMode == 1)
    {
        camera->speedX += camera->accelX;
        camera->speedY += camera->accelY;
        camera->speedZ += camera->accelZ;
        if (camera->moveTurn == camera->moveFrames)
        {
            camera->accelX = -camera->accelX;
            camera->accelY = -camera->accelY;
            camera->accelZ = -camera->accelZ;
        }
    }
    camera->targetX = camera->moveX / 256;
    camera->targetY = camera->moveY / 256;
    camera->targetZ = camera->moveZ / 256;
}

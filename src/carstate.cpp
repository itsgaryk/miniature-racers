/*
 * What cars do in each state: the handlers that sub_43cd20 and the frame loop call for
 * car_t.unk_190.
 */
#include <stdlib.h>

#include "carstate.h"
#include "carfx.h"
#include "carphys.h"
#include "comm.h"
#include "draw2d.h"
#include "effect.h"
#include "game.h"
#include "gamemath.h"
#include "hud.h"
#include "netgame.h"
#include "netplayer.h"
#include "option.h"
#include "race.h"
#include "racecamera.h"
#include "racesetup.h"
#include "sndevent.h"
#include "sound.h"
#include "carupdate.h"

/* tells the other players about a car's sound effect (name is a guess) */
static __inline void SendCarSound(car_t *car, int sound)
{
    netSoundMsg_t *message;

    if (g_game->mode == 4 && g_netActive)
    {
        message = (netSoundMsg_t *)g_58fcd4;
        message->sound = sound;
        message->volume = 0x80;
        message->car = car->index;
        sub_43a3f0(9);
    }
}

/* starts state 1 and creates its sprite */
// FUNCTION: 0x0043d740
void sub_43d740(car_t *car)
{
    static SVECTOR offset = {0, 0, 0, 0};
    static unsigned char colour[4] = {200, 200, 200};
    short id;

    car->unk_190 = 1;
    car->effect.sink.sprite = 0;
    car->effect.sink.timer = 1;
    car->effect.sink.size = 40;
    sub_40da20(car);
    id = g_5940f8->unk_4 + 2;
    car->effect.sink.sprite =
        sub_408630(id, &car->world, &offset, car->effect.sink.size, car->effect.sink.size, colour, 1, 1, 4);
    car->effect.sink.timer = 60;
}

/* state 1: the sprite grows until the timer runs out */
// FUNCTION: 0x0043d7b0
void sub_43d7b0(car_t *car)
{
    car->effect.sink.size += (150 - car->effect.sink.size) / 10;
    car->effect.sink.sprite->unk_58.vz -= 4;
    sub_408e80(car->effect.sink.sprite, car->effect.sink.size, car->effect.sink.size);
    if (--car->effect.sink.timer == 0)
        sub_43cd20(car);
}

/* leaves state 1 */
// FUNCTION: 0x0043d820
void sub_43d820(car_t *car)
{
    sub_408f00(car->effect.sink.sprite);
    car->unk_190 = 0;
}

/* starts state 6 */
// FUNCTION: 0x0043d840
void sub_43d840(car_t *car)
{
    static SVECTOR offset = {0, 0, 0, 0};
    static unsigned char colour[4] = {200, 200, 200};
    short id;

    car->unk_190 = 6;
    car->effect.spin.scale = g_race.unk_368;
    car->effect.spin.sound = sub_41d140(0, 60, car->index, 0, 0x80, &car->world);
    id = g_5940f8->unk_44;
    car->effect.spin.spriteSize = 100;
    car->effect.spin.sprite = sub_408630(id, &car->world, &offset, car->effect.spin.spriteSize,
                                      car->effect.spin.spriteSize, colour, 1, 1, 4);
    car->effect.spin.sprite->unk_96 = -100;
    car->effect.spin.spin = 0;
    car->effect.spin.timer = 60;
    car->effect.spin.frameDelay = 0;
    car->effect.spin.frame = 0;
}

/* state 6: the car shrinks away inside an animated sprite */
// FUNCTION: 0x0043d8f0
void sub_43d8f0(car_t *car)
{
    VECTOR scale;
    short frame;
    int angle;

    frame = car->effect.spin.frame;
    if (++car->effect.spin.frameDelay == 2)
    {
        car->effect.spin.frameDelay = 0;
        if (++frame == 8)
            frame = 0;
    }
    car->effect.spin.frame = frame;
    sub_408cd0(car->effect.spin.sprite, g_5940f8->unk_44 + frame);
    angle = car->effect.spin.timer * 34;
    car->effect.spin.spriteSize = sub_429550(angle) / -40 + 170;
    sub_408e80(car->effect.spin.sprite, car->effect.spin.spriteSize, car->effect.spin.spriteSize);
    car->effect.spin.sprite->unk_60.vz = car->effect.spin.spin;
    car->effect.spin.spin += 200;
    car->effect.spin.scale -= 60;
    car->unk_21c = car->effect.spin.scale;
    scale.vx = car->unk_21c;
    scale.vy = car->unk_21c;
    scale.vz = car->unk_21c;
    sub_44a7c0(&g_4734f8, &car->matrix);
    sub_449870(&car->matrix, &scale);
    sub_408e80(car->sprite, car->unk_21c * 75 / 4096, car->unk_21c * 75 / 4096);
    if (--car->effect.spin.timer == 0)
        sub_43cd20(car);
}

/* leaves state 6 */
// FUNCTION: 0x0043da20
void sub_43da20(car_t *car)
{
    sub_41d350(car->effect.spin.sound, car->index);
    sub_408f00(car->effect.spin.sprite);
    car->unk_190 = 0;
    sub_45dfa0(car);
}

/* starts state 7: fly to a fixed point */
// FUNCTION: 0x0043da60
void sub_43da60(car_t *car)
{
    car->effect.fly.targetZ = -215;
    car->unk_190 = 7;
    car->effect.fly.speed = 10;
    car->effect.fly.phase = 0;
    car->effect.fly.angle = 0;
    car->effect.fly.velocity[0] = 3738 - car->world.vx;
    car->effect.fly.velocity[1] = 7270 - car->world.vy;
    car->effect.fly.velocity[2] = -215 - car->world.vz;
    car->effect.fly.timer = 0;
}

/* state 7 */
// FUNCTION: 0x0043dad0
void sub_43dad0(car_t *car)
{
    sub_43dbd0(car, car->effect.fly.speed);
    if (car->effect.fly.phase == 0)
    {
        car->world.vz += sub_429550(car->effect.fly.angle) / 512;
        car->effect.fly.angle += 800;
        if (++car->effect.fly.timer == 50)
        {
            car->effect.fly.phase = 1;
            sub_427670(car);
        }
        if (car->effect.fly.timer == 40)
            sub_41d070(0x35, car->index, 0, 0x80, &car->world);
    }
    else
    {
        car->effect.fly.speed += 32;
        if (car->world.vz < car->effect.fly.targetZ)
            sub_43cd20(car);
    }
    sub_410040(car, &car->ground);
}

/* leaves state 7 */
// FUNCTION: 0x0043dba0
void sub_43dba0(car_t *car)
{
    car->unk_190 = 0;
    sub_40da20(car);
    car->velocity.vx = 0;
    car->velocity.vy = 0;
    car->velocity.vz = 0;
    sub_45dfa0(car);
}

/* moves the car along its flight velocity */
// FUNCTION: 0x0043dbd0
void sub_43dbd0(car_t *car, s32 speed)
{
    car->x += car->effect.fly.velocity[0] * speed / 16;
    car->y += car->effect.fly.velocity[1] * speed / 16;
    car->z += car->effect.fly.velocity[2] * speed / 16;
    car->world.vx = car->x >> 8;
    car->world.vy = car->y >> 8;
    car->world.vz = car->z >> 8;
}

/* starts state 8: fly straight up (or down) to a fixed height */
// FUNCTION: 0x0043dc50
void sub_43dc50(car_t *car)
{
    car->effect.fly.targetZ = -1000;
    car->unk_190 = 8;
    car->effect.fly.speed = 10;
    car->effect.fly.phase = 0;
    car->effect.fly.angle = 0;
    car->effect.fly.velocity[0] = 0;
    car->effect.fly.velocity[1] = 0;
    car->effect.fly.velocity[2] = -1000 - car->world.vz;
    car->effect.fly.timer = 0;
}

/* state 8 */
// FUNCTION: 0x0043dcb0
void sub_43dcb0(car_t *car)
{
    sub_43dbd0(car, car->effect.fly.speed);
    if (car->effect.fly.phase == 0)
    {
        car->unk_28 += sub_429550(car->effect.fly.angle) / 512;
        car->effect.fly.angle += 800;
        if (++car->effect.fly.timer == 50)
            car->effect.fly.phase = 1;
    }
    else
    {
        car->effect.fly.speed += 32;
        car->unk_28 -= 100;
        if (car->unk_28 < car->effect.fly.targetZ)
            sub_43cd20(car);
    }
    sub_410040(car, &car->ground);
}

/* leaves state 8 */
// FUNCTION: 0x0043dd50
void sub_43dd50(car_t *car)
{
    car->unk_190 = 0;
    sub_40da20(car);
    car->velocity.vx = 0;
    car->velocity.vy = 0;
    car->velocity.vz = 0;
    sub_45dfa0(car);
}

/* NON-MATCHING: same size and operations, the compiler orders the initial stores differently */
/* starts state 3: the car bounces and sinks */
// STUB: 0x0043dd80
void sub_43dd80(car_t *car)
{
    car->effect.bounce.time = 0;
    car->effect.bounce.step = 0;
    car->effect.bounce.z = car->z;
    car->effect.bounce.sinkSpeed = 156;
    car->unk_190 = 3;
    car->effect.bounce.count = 0;
    car->unk_94 = 1;
    car->effect.bounce.height = 0;
    car->unk_284 = 0;
    car->effect.bounce.velocity = 0;
    g_race.unk_3c4 = car->rotation.vz;
    car->rotation.vx = 0;
    car->rotation.vy = 0;
    g_race.unk_3c6 = 0;
    sub_41d070(6, car->index, 0, 0x80, &car->world);
    SendCarSound(car, 6);
    if (car->index < g_race.unk_158)
    {
        if (g_race.unk_1c4 && -500 - g_race.unk_238 < g_race.unk_b8)
            sub_4578d0(&g_race.unk_0, 450, 400, 400, 70);
        else
            sub_4578d0(&g_race.unk_0, 250, 200, 200, 70);
    }
}

/* NON-MATCHING: one store of the table initialiser is scheduled differently */
/* state 3 */
// STUB: 0x0043dec0
void sub_43dec0(car_t *car)
{
    /* pairs of acceleration and duration; -1 sets the velocity, -2 starts again */
    short table[10] = {0, -1, 200, 8, -800, 4, 200, 8, 0, -2};
    static short sign = 1;
    bounceEffect_t *bounce = &car->effect.bounce;
    short d;
    short step;
    short count;

    g_race.unk_0.unk_54 = 0;
    bounce->z -= bounce->sinkSpeed * 4;
    if (bounce->time < 7)
    {
        bounce->sinkSpeed += 260;
    }
    else
    {
        bounce->sinkSpeed -= 156;
        if (bounce->sinkSpeed < 0)
            bounce->sinkSpeed = 0;
    }
    d = g_race.unk_3c4 - 2200;
    if (d < 0)
    {
        if (d > -48)
            g_race.unk_3c4 = 2200;
        else
            g_race.unk_3c4 += 48;
    }
    else
    {
        if (d < 48)
            g_race.unk_3c4 = 2200;
        else
            g_race.unk_3c4 -= 48;
    }
    if (bounce->count == 0)
    {
        step = bounce->step;
        while ((count = table[step + 1]) < 0)
        {
            if (count == -1)
            {
                bounce->velocity = table[step];
                step += 2;
            }
            else
            {
                step = 0;
                sign = -sign;
                sub_41d070(100, car->index, 0, 0x80, &car->world);
                SendCarSound(car, 100);
            }
        }
        bounce->count = count;
        bounce->accel = table[step];
        if (step == 4)
        {
            sub_41d070(101, car->index, 0, 0x80, &car->world);
            SendCarSound(car, 101);
        }
        step += 2;
        bounce->step = step;
    }
    bounce->height += bounce->velocity;
    car->z = bounce->height + bounce->z;
    bounce->velocity += bounce->accel;
    bounce->count--;
    car->world.vz = car->z / 256;
    g_race.unk_0.targetZ = bounce->z / 256;
    car->rotation.vx = -(sub_429550(car->effect.bounce.time * 205 + 2048) / 16);
    car->rotation.vz = g_race.unk_3c4 + bounce->height * sign / 12;
    car->rotation.vz = g_race.unk_3c4 + sub_429550(car->effect.bounce.time * 103) / 8;
    car->rotation.vy = sub_429550(car->effect.bounce.time * 103) / 12;
    if (++car->effect.bounce.time == 90)
        sub_43cd20(car);
}

/* leaves state 3 */
// FUNCTION: 0x0043e1d0
void sub_43e1d0(car_t *car)
{
    g_race.unk_0.unk_6c = 1000;
    car->unk_190 = 0;
}

/* builds the matrix for a placement and passes it on */
// FUNCTION: 0x0043e1f0
void sub_43e1f0(s32 unused, placement_t *placement, SVECTOR *point, VECTOR *out)
{
    SVECTOR rotation;
    MATRIX matrix;

    rotation.vx = placement->rotation.vx;
    rotation.vy = placement->rotation.vy;
    rotation.vz = placement->rotation.vz;
    sub_4495b0(&rotation, &matrix);
    matrix.t[0] = placement->position.vx;
    matrix.t[1] = placement->position.vy;
    matrix.t[2] = placement->position.vz;
    SetTransMatrix(&matrix);
    SetRotMatrix(&matrix);
    sub_4491c0(point, &g_5445a0, out);
}

/* starts state 9 */
// FUNCTION: 0x0043e270
void sub_43e270(car_t *car)
{
    car->effect.drop.time = 0;
    car->effect.drop.height = 0;
    car->unk_190 = 9;
    car->effect.drop.z = car->z;
    if (car->velocity.vz < -500)
        car->effect.drop.speed = car->velocity.vz * 3 / 2 - 5000;
    else
        car->effect.drop.speed = -5000;
    car->effect.drop.impact = car->effect.drop.speed;
    if (car->effect.drop.impact < -6000)
    {
        sub_4578d0(&g_race.unk_0, 800, 800, 512, 70);
        sub_427060(car);
        sub_41d070(4, car->index, 0, 0x80, &car->world);
    }
    sub_41d070(8, car->index, 0, 0x80, &car->world);
    SendCarSound(car, 8);
    car->effect.drop.unk_10 = 1;
    if (car->groundGap)
        car->effect.drop.unk_10 = 0;
    car->rotation.vx = 0;
    car->unk_284 = 0;
    car->unk_94 = 1;
    car->rotation.vy = 0;
    sub_40da10(car);
}

/* NON-MATCHING: 9 bytes short: the original reloads z, unk_10 and impact where ours keeps them in
   registers */
/* state 9: the car falls and bounces until it comes to rest */
// STUB: 0x0043e3b0
void sub_43e3b0(car_t *car)
{
    g_race.unk_0.unk_54 = 0;
    car->effect.drop.height += car->effect.drop.speed * 60 / 50;
    if (car->effect.drop.height <= 0)
    {
        car->onGround = 0;
    }
    else
    {
        car->effect.drop.height = 0;
        car->effect.drop.speed = car->effect.drop.impact;
        sub_41d070(8, car->index, (car->effect.drop.impact + 5000) / 800, 0x80, &car->world);
        SendCarSound(car, 8);
        if (car->effect.drop.impact < -6000)
        {
            sub_427060(car);
            sub_41d070(4, car->index, 0, 0x80, &car->world);
        }
        car->onGround = car->effect.drop.unk_10;
        sub_444d40(car);
        if (car->unk_1f8 == 6 && car->onGround && (!g_race.unk_e8 || car->index <= 0) &&
            (g_race.track == 13 || g_race.track == 16 || g_race.track == 17) &&
            (car->model == 6 || car->model == 10))
        {
            sub_41d070(0x37, car->index, 0, 0x80, &car->world);
            sub_44d680(&car->world, 500);
        }
    }
    car->z = car->effect.drop.height + car->effect.drop.z;
    car->effect.drop.speed += 360;
    if (car->unk_28)
    {
        if (abs(car->unk_28) < 512)
            car->unk_28 = 0;
        else if (car->unk_28 < 0)
            car->unk_28 += 512;
        else
            car->unk_28 -= 512;
    }
    car->world.vz = car->z / 256;
    if (g_game->mode != 4 || g_game->unk_6e != 1 || car->index == g_592df8)
        g_race.unk_0.targetZ = car->effect.drop.z / 256;
    car->rotation.vz += (-2500 - car->effect.drop.impact) / 25;
    car->sprite->unk_60.vz = car->rotation.vz;
    sub_410040(car, &car->ground);
    if (++car->effect.drop.time == 9000)
        sub_43cd20(car);
}

/* leaves state 9 */
// FUNCTION: 0x0043e630
void sub_43e630(car_t *car)
{
    g_race.unk_0.unk_6c = 1000;
    car->unk_190 = 0;
}

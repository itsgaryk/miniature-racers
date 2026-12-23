/* Weapons: what each one does when a car collects, holds, fires and loses it. */
#include "weapons.h"


/* FUNCTION: 0x0042dcd0 */
void sub_42dcd0(Car *car)
{
    Weapon *weapon = &car->weapon;
    s16 frame;

    if (car->weaponType != WEAPON_PULSE) {
        sub_42d000(car);
        car->unk28C = 1;
        car->weaponType = WEAPON_PULSE;
        weapon->pulse.unk8 = 0;
        weapon->pulse.power = 100;
        weapon->pulse.delay = 30;
        weapon->pulse.unkE = 0;
        frame = g_5940f8->unk4 + 20;
        weapon->pulse.sprite = sub_408630(frame, &car->position, &g_470020, 20, 20, &g_470028, 0, 1, 1);
        weapon->pulse.unk14 = 0;
        sub_4207f0(car);
        car->weaponSound = sub_41d140(0, 38, car->id, 0, 128, &car->position);
        car->weaponVolume = 0x1E00;
    } else {
        weapon->pulse.power += 40;
        if (weapon->pulse.power > 180) {
            weapon->pulse.power = 180;
        }
        sub_420a80(car, (weapon->pulse.power - 70) / 10);
        if (weapon->pulse.delay <= 0) {
            weapon->pulse.delay = 5;
        }
    }
    weapon->pulse.radius = weapon->pulse.power * 2;
    weapon->pulse.unk10 = 1;
}

/* FUNCTION: 0x0042ddf0 */
void sub_42ddf0(void)
{
    s32 i;
    Car *car;

    for (i = 0; i < g_50d2b4; i++) {
        car = &g_522b60[i];
        if (car->unk150 == 0 && car->unk158 == 0) {
            sub_41d070(49, car->id, 0, 128, &car->position);
            sub_42dcd0(car);
        }
    }
}

/* FUNCTION: 0x0042de60 */
void sub_42de60(Car *car)
{
    car->weaponType = WEAPON_NONE;
    sub_408f00(car->weapon.pulse.sprite);
    sub_42d2c0(car);
}

/* FUNCTION: 0x0042de80 */
void sub_42de80(Car *car)
{
    s32 i;
    s32 dx;
    s32 dy;
    s32 distance;
    s32 force;
    s32 angle;

    for (i = 0; i < g_50d2b4; i++) {
        if (&g_522b60[i] != car) {
            dx = car->position.x - g_522b60[i].position.x;
            dy = car->position.y - g_522b60[i].position.y;
            distance = sub_429760(dx, dy) / 600;
            if (distance == 0) {
                force = 1000;
            } else {
                force = car->weapon.pulse.power * 100 / distance;
            }
            if (force > 1000) {
                force = 1000;
            }
            angle = sub_429670(dx, dy);
            g_522b60[i].velocity.x -= sub_4295b0(angle) * force * 8 / 4096;
            g_522b60[i].velocity.y -= sub_429550(angle) * force * 8 / 4096;
        }
    }
    car->weapon.pulse.unk16 = 0;
    car->weapon.pulse.delay = car->weapon.pulse.power * 4 / 10;
    car->weapon.pulse.radius = car->weapon.pulse.power * 2;
}

/* FUNCTION: 0x0042e090 */
void sub_42e090(Car *car)
{
    Weapon *weapon = &car->weapon;
    Sprite *sprite = weapon->shield.sprite;

    sprite->x = car->position.x;
    sprite->y = car->position.y;
    sprite->z = car->position.z;
    sprite->unk64 = weapon->shield.timer * 100;
    if (car->unk148 != 0) {
        weapon->shield.frame++;
        if (weapon->shield.frame == 16) {
            weapon->shield.frame = 0;
        }
    }
    sub_408cd0(sprite, g_5940f8->unk4 + weapon->shield.frame / 2 + 12);
    sprite->depth = car->sprite->depth - 15;
}

/* FUNCTION: 0x0042e1e0 */
void sub_42e1e0(Car *car)
{
    Weapon *weapon = &car->weapon;
    s16 frame;

    sub_42d000(car);
    car->weaponType = WEAPON_5;
    car->unk28C = 1;
    frame = g_5940f8->unk4 + 12;
    weapon->shield.sprite = sub_408630(frame, &car->position, &g_470030, 100, 100, &g_470038, 1, 0, 0);
    weapon->shield.frame = 0;
    car->unk284 = 1;
    car->unk9C = 0;
    weapon->shield.sprite->unk6E = 1;
    weapon->shield.timer = 300;
    sub_4207f0(car);
    car->weaponSound = sub_41d140(0, 32, car->id, 0, 128, &car->position);
    car->weaponVolume = 0x3F80;
}

/* FUNCTION: 0x0042e2e0 */
void sub_42e2e0(Car *car)
{
    Weapon *weapon = &car->weapon;
    s32 flicker;

    if (weapon->cloak.flicker != 0) {
        flicker = weapon->cloak.flicker--;
        car->unk284 = 0;
        if ((flicker & 2) == 0) {
            car->unk284 = 1;
        }
    }
    weapon->cloak.timer--;
    sub_420a80(car, (s16)(weapon->cloak.timer / 25));
    if (weapon->cloak.timer == 0) {
        sub_42cf10(car);
    }
    if (weapon->cloak.timer == 30) {
        weapon->cloak.flicker = 30;
    }
    sub_41d250(car->weaponSound, car->id, &car->position, car->weaponVolume);
}

/* FUNCTION: 0x0042e370 */
void sub_42e370(Car *car)
{
    Weapon *weapon = &car->weapon;

    sub_42d000(car);
    car->unk28C = 1;
    car->unk284 = 1;
    car->weaponType = WEAPON_CLOAK;
    weapon->cloak.timer = 400;
    weapon->cloak.flicker = 30;
    sub_4207f0(car);
    car->weaponSound = sub_41d140(0, 42, car->id, 0, 30, &car->position);
    car->weaponVolume = 0x2300;
}

/* FUNCTION: 0x0042e3e0 */
void sub_42e3e0(Car *car)
{
    car->weaponType = WEAPON_NONE;
    car->unk284 = 0;
    sub_42d2c0(car);
}

/* FUNCTION: 0x0042e400 */
void sub_42e400(Car *car)
{
    if (car->weapon.cloak.flicker == 0) {
        car->weapon.cloak.flicker = 14;
    }
}

/* FUNCTION: 0x0042e420 */
void sub_42e420(Car *car)
{
    s32 model = car->weapon.hammer.model;
    SVec3 rotation;
    SVec3 offset;
    SVec3 carRotation;
    Vec3 position;
    Matrix carMatrix;
    Matrix hammerMatrix;

    SET_VECTOR(rotation, car->weapon.hammer.angle, 0, 0);
    sub_4495b0(&rotation, &hammerMatrix);
    COPY_VECTOR(rotation, car->rotation);
    sub_4495b0(&rotation, &carMatrix);
    sub_449940(&carMatrix, &car->unk58);
    sub_449940(&carMatrix, &hammerMatrix);
    SET_VECTOR(offset, 0, -80, 0);
    SET_TRANSLATION(carMatrix, car->position);
    sub_448fe0(&carMatrix);
    sub_448fa0(&carMatrix);
    sub_4491c0(&offset, &g_5445a0, &position);
    COPY_VECTOR(offset, position);
    COPY_VECTOR(carRotation, car->rotation);
    sub_41c850(model, &offset, &carRotation);
    sub_41c8f0(model, &car->unk58);
    sub_41c8f0(model, &hammerMatrix);
    g_4cdca0[model].depth = car->sprite->depth;
    sub_41c910(model, car->unk168);
}

/* FUNCTION: 0x0042e590 */
void sub_42e590(Car *car)
{
    car->weaponType = WEAPON_NONE;
    sub_41b800(car->weapon.hammer.model);
}

/* FUNCTION: 0x0042e5b0 */
void sub_42e5b0(Car *car)
{
    Weapon *weapon = &car->weapon;
    SVec3 position;

    sub_42d000(car);
    car->unk28C = 1;
    car->weaponType = WEAPON_HAMMER;
    weapon->hammer.angle = 600;
    weapon->hammer.speed = 0;
    weapon->hammer.ammo = 5;
    COPY_VECTOR(position, car->position);
    weapon->hammer.model = sub_41c380(0, &position, &g_470040, 0, 0, 1);
    sub_4207f0(car);
}

/* FUNCTION: 0x0042e6a0 */
void sub_42e6a0(Car *car)
{
    car->weapon.hammer.angle -= car->weapon.hammer.speed;
    if (car->weapon.hammer.angle < 40) {
        if (g_473580->unk6D == 4 && g_46e658 != 0) {
            g_58fcd4->car.carId = car->id;
            sub_43a3f0(8);
        }
        sub_41d070(35, car->id, 0, 128, &car->position);
        car->weapon.hammer.speed = -car->weapon.hammer.speed;
        sub_41cdc0(1800);
        sub_42e860(car);
    }
    if (car->weapon.hammer.angle > 600) {
        car->weapon.hammer.angle = 600;
        car->weapon.hammer.speed = 0;
        if (car->weapon.hammer.ammo == 0) {
            sub_42cf10(car);
        }
    }
}

/* FUNCTION: 0x0042e760 */
void sub_42e760(Car *car)
{
    SVec3 rotation;
    SVec3 offset;
    Vec3 position;
    Matrix matrix;

    COPY_VECTOR(rotation, car->rotation);
    sub_4495b0(&rotation, &matrix);
    SET_TRANSLATION(matrix, car->position);
    sub_448fe0(&matrix);
    sub_448fa0(&matrix);
    SET_VECTOR(offset, 0, -210, 0);
    sub_4491c0(&offset, &g_5445a0, &position);
    COPY_VECTOR(car->weapon.hammer.head, position);
}

/* FUNCTION: 0x0042e820 */
void sub_42e820(Car *car)
{
    if (car->weapon.hammer.angle > 40 && car->weapon.hammer.ammo > 0) {
        car->weapon.hammer.speed = 120;
        car->weapon.hammer.ammo--;
        sub_420a80(car, car->weapon.hammer.ammo);
    }
}

/* FUNCTION: 0x0042ea40 */
void sub_42ea40(Car *car)
{
    car->weaponType = WEAPON_NONE;
}

/* FUNCTION: 0x0042ea50 */
void sub_42ea50(Car *car)
{
    Weapon *weapon = &car->weapon;

    if (weapon->gun.reload != 0) {
        weapon->gun.reload--;
    }
}

/* FUNCTION: 0x0042ea70 */
void sub_42ea70(Car *car)
{
    Weapon *weapon;
    ShotMessage *message;
    SVec3 rotation;
    SVec3 offset;
    SVec3 velocity;
    Vec3 position;
    Vec3 out;
    Matrix matrix;

    COPY_VECTOR(rotation, car->rotation);
    sub_4495b0(&rotation, &matrix);
    SET_TRANSLATION(matrix, car->velocity);
    sub_448fe0(&matrix);
    sub_448fa0(&matrix);
    offset.x = 0;
    if (car->unk13C == 0 && (car->unk240 & 8)) {
        offset.y = 1750;
    } else {
        offset.y = -1750;
    }
    offset.z = -4375;
    sub_4491c0(&offset, &g_5445a0, &out);
    COPY_VECTOR(velocity, out);
    COPY_VECTOR(position, car->position);
    weapon = &car->weapon;
    if (weapon->gun.ammo > 0) {
        if (g_473580->unk6D == 4 && g_46e658 != 0) {
            message = &g_58fcd4->shot;
            message->position = position;
            message->velocity = velocity;
            message->carId = car->id;
            sub_43a3f0(5);
        }
        sub_44bf90(&position, &velocity);
        weapon->gun.ammo--;
        sub_420a80(car, weapon->gun.ammo);
        weapon->gun.aiDelay = 60;
        sub_41d070(44, car->id, 0, 128, &car->position);
    }
    if (weapon->gun.ammo == 0) {
        sub_42cf10(car);
    }
}

/* FUNCTION: 0x0042ec20 */
void sub_42ec20(Car *car)
{
    Weapon *weapon;
    ShotMessage *message;
    SVec3 rotation;
    SVec3 offset;
    SVec3 velocity;
    Vec3 position;
    Vec3 out;
    Matrix matrix;
    Effect *effect;

    COPY_VECTOR(rotation, car->rotation);
    sub_4495b0(&rotation, &matrix);
    SET_TRANSLATION(matrix, car->velocity);
    sub_448fe0(&matrix);
    sub_448fa0(&matrix);
    SET_VECTOR(offset, 0, -2666, -3200);
    sub_4491c0(&offset, &g_5445a0, &out);
    COPY_VECTOR(velocity, out);
    COPY_VECTOR(position, car->position);
    weapon = &car->weapon;
    if (weapon->gun.reload == 0) {
        if (g_473580->unk6D == 4 && g_46e658 != 0) {
            message = &g_58fcd4->shot;
            message->position = position;
            message->velocity = velocity;
            message->carId = car->id;
            sub_43a3f0(6);
        }
        effect = sub_44c090(&position, &velocity);
        if (effect->sprite48 != 0) {
            effect->sprite48->depth = car->sprite->depth;
        }
        effect->sprite2C->depth = car->sprite->depth;
        weapon->gun.aiDelay = 60;
        weapon->gun.reload = 60;
        sub_41d070(44, car->id, 0, 128, &car->position);
    }
}

/* FUNCTION: 0x0042edd0 */
void sub_42edd0(Car *car, s32 range)
{
    s32 i;
    s32 id;
    s32 distance;
    s32 dx;
    s32 dy;
    s32 angle;

    id = car->id;
    if (car->weapon.gun.aiDelay != 0) {
        car->weapon.gun.aiDelay--;
    }
    for (i = 0; i < g_50d2b4; i++) {
        if (id != i) {
            distance = id > i ? g_50d0c0[i][id] : g_50d0c0[id][i];
            if (range - 100 < distance && range + 100 > distance && car->weapon.gun.aiDelay == 0) {
                dx = g_522b60[i].position.x - car->position.x;
                dy = g_522b60[i].position.y - car->position.y;
                angle = (sub_429670(dx, dy) - car->rotation.z + 0x400) & 0xFFF;
                if (angle < 0xE3 || angle > 0xF1D) {
                    if (car->weaponType == WEAPON_8) {
                        sub_42ea70(car);
                        car->weapon.gun.aiDelay = 10;
                    } else {
                        sub_42ec20(car);
                        car->weapon.gun.aiDelay = 30;
                    }
                }
            }
        }
    }
}

/* FUNCTION: 0x0042ef70 */
void sub_42ef70(Car *car)
{
    car->weaponType = WEAPON_NONE;
    sub_42d2c0(car);
}

/* FUNCTION: 0x0042ef80 */
void sub_42ef80(Car *car)
{
    Weapon *weapon = &car->weapon;
    Vec3 position;

    if (--weapon->trail.timer == 0) {
        sub_42cf10(car);
    } else {
        sub_420a80(car, (s16)(weapon->trail.timer / 11));
        if (weapon->trail.timer > 30) {
            weapon->trail.distance += car->speed;
            if (weapon->trail.distance > 8000) {
                weapon->trail.distance = 0;
                COPY_VECTOR(position, car->position);
                sub_44dee0(&position, car->id, car->sprite->depth, car->unk8C, weapon->trail.timer > 100 ? 20 : weapon->trail.timer / 5);
            }
        }
    }
    sub_41d250(car->weaponSound, car->id, &car->position, car->weaponVolume);
}

/* FUNCTION: 0x0042f0a0 */
void sub_42f0a0(Car *car)
{
    car->weaponType = WEAPON_NONE;
}

/* FUNCTION: 0x0042f360 */
void sub_42f360(Car *car)
{
    Weapon *weapon = &car->weapon;

    if (weapon->gun.ammo == 0) {
        weapon->gun.reload--;
        if (weapon->gun.reload == 0) {
            sub_42cf10(car);
        }
    }
}

/* FUNCTION: 0x0042f3c0 */
void sub_42f3c0(Car *car)
{
    car->weaponType = WEAPON_NONE;
}

/* FUNCTION: 0x0042f3d0 */
void sub_42f3d0(Car *car)
{
    Weapon *weapon;
    DropMessage *message;
    Vec3 position;

    COPY_VECTOR(position, car->position);
    weapon = &car->weapon;
    if (weapon->gun.ammo > 0 && g_50db44 < 50) {
        sub_44bce0(&position, car->id, car->sprite->depth - 16);
        if (g_473580->unk6D == 4 && g_46e658 != 0) {
            message = &g_58fcd4->drop;
            message->position = position;
            message->carId = car->id;
            sub_43a3f0(3);
        }
        weapon->gun.ammo--;
        g_50db44++;
        sub_420a80(car, weapon->gun.ammo);
        sub_41d070(43, car->id, 0, 128, &car->position);
        weapon->gun.reload = 30;
    }
}

/* FUNCTION: 0x0042f4c0 */
void sub_42f4c0(Car *car)
{
    s32 i;
    s32 id;
    s32 distance;
    s32 dx;
    s32 dy;
    s32 angle;

    id = car->id;
    if (car->weapon.gun.aiDelay != 0) {
        car->weapon.gun.aiDelay--;
    }
    for (i = 0; i < g_50d2b4; i++) {
        if (id != i) {
            distance = id > i ? g_50d0c0[i][id] : g_50d0c0[id][i];
            if (distance < 700 && car->weapon.gun.aiDelay == 0) {
                dx = car->position.x - g_522b60[i].position.x;
                dy = car->position.y - g_522b60[i].position.y;
                angle = (g_522b60[i].rotation.z - sub_429670(dx, dy) - 0x400) & 0xFFF;
                if (angle < 0xE3 || angle > 0xF1D) {
                    car->weapon.gun.aiDelay = 30;
                    sub_42f3d0(car);
                }
            }
        }
    }
}

/* FUNCTION: 0x0042f5d0 */
void sub_42f5d0(Car *car)
{
    Weapon *weapon = &car->weapon;

    weapon->trail.timer--;
    if (weapon->trail.timer == 0) {
        sub_42cf10(car);
    } else {
        sub_420a80(car, (s16)(weapon->trail.timer / 5));
    }
}

/* FUNCTION: 0x0042f600 */
void sub_42f600(Car *car)
{
    sub_42d000(car);
    car->unk28C = 1;
    car->weaponType = WEAPON_12;
    car->weapon.trail.timer = 90;
    if (g_50d2b8 == 3) {
        car->unk138 = 37;
    } else {
        car->unk138 = 36;
    }
    sub_40e470(car);
    g_50d378 = 1;
    sub_4207f0(car);
}

/* FUNCTION: 0x0042f660 */
void sub_42f660(Car *car)
{
    car->unk80 = car->unk204;
    car->weaponType = WEAPON_NONE;
    car->unk138 = g_539d80[car->unk13A];
    sub_40e0d0(car);
    sub_4456c0(car, &car->velocity, car->unk204, 15000);
}

/* FUNCTION: 0x0042f720 */
void sub_42f720(Car *car)
{
    if (car->unk262 != -1) {
        sub_41d350(car->unk262, car->id);
        car->unk262 = -1;
    }
}

/* FUNCTION: 0x0042f750 */
void sub_42f750(Car *car)
{
    s32 pitch;

    if (car->unk262 != -1) {
        pitch = ((car->id & 4) + 216) * 32 - (car->velocity.z >> 7);
        sub_41d230(car->unk262, 0, pitch);
        car->unk264 = pitch;
    }
}

/* FUNCTION: 0x0042f7a0 */
void sub_42f7a0(void)
{
    s32 i;

    for (i = 0; i < 19; i++) {
        g_539c90[i].next = &g_539c90[i + 1];
    }
    g_50db48 = g_539c90;
    g_539c90[19].next = 0;
    g_50db4c = 0;
}


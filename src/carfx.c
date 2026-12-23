/* Car death / finish effects (0x43cd20 - 0x43d73f). The unit probably goes on
 * to the sub_43d820.. handlers. */
#include <stdlib.h>
#include <string.h>
#include "carfx.h"

/* Run the current effect for one frame. */
void sub_43cd20(Car *car)
{
    switch (car->state) {
    case 1:
        sub_43d820(car);
        break;
    case 3:
        sub_43e1d0(car);
        break;
    case 6:
        sub_43da20(car);
        break;
    case 7:
        sub_43dba0(car);
        break;
    case 8:
        sub_43dd50(car);
        break;
    case 9:
        sub_43e630(car);
        break;
    }
}

/* Advance the sinking effect and restart the car when it ends. */
void sub_43cd80(Car *car)
{
    if (--car->effect.sink.timer > 2) {
        car->effect.sink.size += (150 - car->effect.sink.size) / 10;
        car->effect.sink.obj->unk_5c -= 8;
        sub_408e80(car->effect.sink.obj, car->effect.sink.size, car->effect.sink.size);
    } else if (car->effect.sink.timer == 2) {
        sub_408f00(car->effect.sink.obj);
    } else if (car->effect.sink.timer == 1) {
        if (car->index == g_50d2a4)
            car->unk_ec++;
        if (!sub_43d130(car) && g_50d2a8 == 1) {
            car->effect.sink.timer = 2;
            g_50d584 = 1;
        } else {
            car->unk_160 = 0;
            if (g_50d584) {
                sub_43cf70();
                g_50d378 = 1;
                g_50d584 = 0;
            } else {
                sub_412340(car);
                if (g_50d2a4 == car->index) {
                    g_50d220 = 1;
                    g_50d230 = 1000;
                    sub_4118e0(&car->unk_f0, &car->unk_110);
                    g_50d21c = 0;
                    sub_457be0(&g_50d1c4, car->x / 256, car->y / 256, car->z / 256);
                } else if (car->index < g_50d31c) {
                    if (g_473580->unk_6d != 4 || g_473580->unk_6e != 1)
                        g_50d378 = 1;
                }
            }
        }
    }
    if (car->effect.sink.timer <= 0) {
        if (!car->unk_150) {
            sub_426ae0(2, sub_43d4c0, car->index);
        } else {
            car->unk_148 = 1;
            car->unk_a8 = 0;
        }
        car->state = CARFX_NONE;
    }
}

/* Put every car still in play back next to the one sub_425420 picks. */
void sub_43cf70(void)
{
    short unused, leader;
    int first = 1;
    int lead, active;
    int i, slot;
    Car *car;

    sub_425420(&leader, &unused, 0);
    g_50d528++;
    lead = -1;
    active = 0;
    for (i = 0; i < g_50d2b4; i++) {
        if (!g_522b60[i].unk_150)
            active++;
    }
    slot = 0;
    for (i = 0; g_50d2b4 > i; i++) {
        car = &g_522b60[i];
        if (!car->unk_150) {
            sub_412850(car, &g_522b60[leader].unk_178,
                       g_473518[(g_50d528 + slot) % active & 7],
                       g_473528[(g_50d528 + slot) % active & 7]);
            sub_444d40(car);
            if (lead == -1)
                lead = car->unk_1f8;
            sub_412300(car, lead);
            if (first) {
                first = 0;
                car->effect.sink.timer = 0;
            } else {
                car->effect.sink.timer = 1;
            }
            car->unk_178 = g_522b60[leader].unk_178;
            car->unk_172 = car->unk_178.unk_8->unk_4;
            car->unk_16e = g_522b60[leader].unk_16e;
            slot++;
            car->unk_16c = -1;
            car->unk_160 = 0;
        }
    }
    g_50d378 = 1;
    g_50d37c = 1;
    g_50d2a4 = -1;
}

/* Returns 0 once every car still in play has asked; 1 while waiting. */
/* NOT MATCHING: the first loop's flag and counter swap registers and the flag is not
 * used for the store to unk_160 (80.2%) */
int sub_43d130(Car *car)
{
    Car *other;
    int i;
    int all;
    int last;

    if (!car->unk_160) {
        car->unk_160 = 1;
        g_47bdc0 = 0;
    }
    if (g_47bdc0)
        return 1;
    all = 1;
    for (i = 0; i < g_50d31c; i++) {
        other = &g_522b60[i];
        if (!other->unk_150 && !other->unk_154 && !other->unk_a4
            && other->state != CARFX_SINK)
            all = 0;
    }
    if (!all) {
        g_50d584 = 0;
        return 1;
    }
    all = 1;
    for (i = 0; i < g_50d31c; i++) {
        other = &g_522b60[i];
        if (!other->unk_150 && !other->unk_154) {
            if (!other->unk_160)
                all = 0;
            last = other->index;
        }
    }
    if (all && car->index == last)
        g_47bdc0 = 1;
    return 0;
}

/* Start the sinking effect. */
void sub_43d250(Car *car, short kind, short sound)
{
    int msg_kind;
    short frame;
    NetMsg *msg;

    if (sound == 0x2f)
        sub_41d070(0x2f, car->index, 6, 100, 0);
    else if (sound)
        sub_41d070(sound, car->index, 0, 100, 0);

    if (!car->unk_a8 && !car->unk_148 && g_50d51c) {
        if (car->state)
            sub_43cd20(car);
        sub_42ced0(car);
        if (car->unk_280 == 1)
            sub_42d600(car);
        car->unk_a8 = 1;
        car->effect.sink.obj = 0;
        car->state = CARFX_SINK;
        car->unk_24a = 0;
        car->unk_224 = 0;
        car->effect.sink.timer = 1;
        car->effect.sink.size = 40;
        if (car->unk_1f8 == 6) {
            sub_44c560(&car->unk_f0, (short)(car->unk_40 / 2) + 1800);
            msg_kind = 1;
            sub_44d680(&car->unk_f0, 500);
            if (g_50d2b8 / 10 == 3)
                sub_41d070(0x34, 0, 0, 0x80, &car->unk_f0);
            else if (abs(car->unk_40) > 2000)
                sub_41d070(0x38, 0, 0, 100, &car->unk_f0);
            else
                sub_41d070(0x37, 0, 0, 100, &car->unk_f0);
        } else {
            switch (kind) {
            case 1:
                sub_44c430(&car->unk_f0);
                msg_kind = 2;
                break;
            case 2:
                sub_44c250(&car->unk_f0);
                msg_kind = 3;
                break;
            }
        }
        if (g_473580->unk_6d == 4 && g_46e658) {
            msg = g_58fcd4;
            msg->car = car->index;
            msg->kind = msg_kind;
            msg->unk_8 = car->unk_40;
            msg->sound = sound;
            sub_43a3f0(7);
        }
        sub_40da20(car);
        frame = g_5940f8->unk_4 + 2;
        car->effect.sink.obj = sub_408630(frame, &car->unk_f0, &g_470a60,
                                          car->effect.sink.size, car->effect.sink.size,
                                          &g_470a68, 1, 1, 4);
        car->effect.sink.obj->unk_6 |= 0x400;
        car->effect.sink.obj->unk_96 = car->unk_f0.unk_14->unk_96;
        car->effect.sink.timer = 30;
    }
}

/* Delayed callback: burst the car with this index. */
void sub_43d4c0(int car)
{
    sub_43d6e0(&g_522b60[car]);
}

/* Advance the burst effect. */
/* NOT MATCHING: register choice in the three loops over the parts (89.1%) */
void sub_43d4e0(Car *car)
{
    short n;
    int size, i, height;

    if (car->unk_150) {
        for (i = 0; i < car->effect_count; i++) {
            if (car->effect.parts[i]) {
                sub_44b8d0(car->effect.parts[i]);
                car->effect.parts[i] = 0;
            }
        }
        car->state = CARFX_NONE;
        car->unk_a8 = 0;
        car->unk_80 = 0;
        sub_40da20(car);
        return;
    }
    n = car->effect_count;
    if (n < EFFECT_PARTS && !car->unk_94) {
        if (++car->effect_delay == 1) {
            height = car->unk_168->unk_c2;
            if (car->unk_168->unk_c0 || car->unk_ac)
                height -= 30;
            car->effect.parts[n] = sub_44dd10(&car->unk_f0, car->effect_size, height);
            car->effect_delay = 0;
            car->effect_count++;
        }
    }
    if (++car->effect_time == 53) {
        car->unk_24a = g_46de58[car->unk_138];
        car->unk_a8 = 0;
        car->state = CARFX_NONE;
        car->unk_80 = 0;
        car->unk_3c = 0;
        car->unk_3e = 0;
        car->unk_40 = 0;
    } else if (car->effect_time == 43) {
        car->unk_1f0 = 20;
        car->unk_1f2 = 100;
    } else if (car->effect_time == 48) {
        sub_44c9f0(&car->unk_f0, &g_470a6c);
        sub_40da10(car);
        for (i = 0; i < car->effect_count; i++) {
            if (car->effect.parts[i]) {
                sub_44b8d0(car->effect.parts[i]);
                car->effect.parts[i] = 0;
            }
        }
        car->effect_count = 0;
    } else if (car->effect_time > 10) {
        size = car->effect_size -= 6;
        if (size < 30)
            size = 30;
        for (i = 0; i < car->effect_count; i++) {
            Obj *part = car->effect.parts[i];
            if (part)
                part->unk_54 = size;
        }
    }
}

/* Start the burst effect. */
void sub_43d6e0(Car *car)
{
    car->state = CARFX_BURST;
    car->effect_count = 0;
    car->effect_time = 0;
    car->effect_delay = 0;
    car->effect_size = 200;
    memset(car->effect.parts, 0, sizeof(car->effect.parts));
    sub_41d070(0x29, car->index, 0, 0x80, &car->unk_f0);
}

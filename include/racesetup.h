/* racesetup.h */

#ifndef RACESETUP_H
#define RACESETUP_H

#include "netgame.h"
#include "car.h"
#include "carupdate.h"
#include "types.h"

void sub_427cc0(s32 r, s32 g, s32 b);

void sub_427d00(s32 track);

void sub_426f30(car_t *car);
void sub_427060(car_t *car);
magnetTask_t *sub_4274e0(magnet_t *magnet);
void sub_427790(car_t *car);
void sub_427ac0(void);
void sub_427c60(s16 a, s16 b, s16 c);
void sub_427c80(s16 a, s16 b, s16 c);
void sub_427ca0(s16 a, s16 b, s16 c);
void sub_427cc0(s16 a, s16 b, s16 c);
void sub_429010(s32 track);
void sub_429300(s32 track);
void sub_427670(car_t *car);

#endif

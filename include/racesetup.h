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

#endif

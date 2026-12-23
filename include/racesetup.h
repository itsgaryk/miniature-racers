/* racesetup.h -- provisional: only what other units use so far */

#ifndef RACESETUP_H
#define RACESETUP_H

#include "types.h"
#include "car.h"
#include "carupdate.h"

void sub_426f30(car_t *car);
void sub_427060(car_t *car);
magnetTask_t *sub_4274e0(magnet_t *magnet);
void sub_427790(car_t *car);
void sub_427ac0(void);

extern s32 g_516838;

#endif

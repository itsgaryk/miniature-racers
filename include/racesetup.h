/* racesetup.h -- race setup unit (0x00426f30) */

#ifndef RACESETUP_H
#define RACESETUP_H

#include "types.h"

void sub_427c60(s16 a, s16 b, s16 c);
void sub_427c80(s16 a, s16 b, s16 c);
void sub_427ca0(s16 a, s16 b, s16 c);
void sub_427cc0(s16 a, s16 b, s16 c);
void sub_429010(s32 track);
void sub_429300(s32 track);
#include "car.h"

void sub_427060(car_t *car);
void sub_427670(car_t *car);

#endif

/* carphys.h -- car physics unit */

#ifndef CARPHYS_H
#define CARPHYS_H

#include "car.h"

void sub_410040(car_t *car, groundHit_t *ground);
void sub_4118e0(VECTOR *pos, groundHit_t *ground);
void sub_412300(car_t *car, s32 a);
void sub_412340(car_t *car);

#endif

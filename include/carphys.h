/* carphys.h -- car physics unit */

#ifndef CARPHYS_H
#define CARPHYS_H

#include "car.h"
#include "race.h"

void sub_40e860(void);
void sub_40f040(void);
void sub_4102e0(camera_t *camera);
void sub_411140(void);
void sub_410040(car_t *car, groundHit_t *ground);
void sub_4118e0(VECTOR *pos, groundHit_t *ground);
void sub_412300(car_t *car, s32 a);
void sub_412340(car_t *car);

#endif

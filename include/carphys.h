/* carphys.h -- car physics unit */

#ifndef CARPHYS_H
#define CARPHYS_H

#include "car.h"

extern s32 g_50d0c0[8][8];          /* distances between cars */

void sub_4112c0(void);
void sub_4112e0(void);
void sub_4118e0(VECTOR *pos, groundHit_t *ground);
void sub_412300(car_t *car, s32 a);
void sub_412340(car_t *car);

#endif

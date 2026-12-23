/* carctrl.h -- car control unit */

#ifndef CARCTRL_H
#define CARCTRL_H

#include "car.h"
#include "loader.h"

void sub_412850(car_t *car, tileRef_t *pos, s32 dx, s32 dy);
void sub_413090(VECTOR *pos, s32 range);
level_t *sub_4133d0(void);

#endif

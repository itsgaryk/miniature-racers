/* carstate.h -- what cars do in each state */

#ifndef CARSTATE_H
#define CARSTATE_H

#include "car.h"
#include "geometry.h"

/* Where something is and which way it faces */
typedef struct
{
    SVECTOR     rotation;           /* 0x0 */
    SVECTOR     position;           /* 0x8 */
} placement_t;                      /* 0x10 */

void sub_43d740(car_t *car);
void sub_43d7b0(car_t *car);
void sub_43d820(car_t *car);
void sub_43d840(car_t *car);
void sub_43d8f0(car_t *car);
void sub_43da20(car_t *car);
void sub_43da60(car_t *car);
void sub_43dad0(car_t *car);
void sub_43dba0(car_t *car);
void sub_43dbd0(car_t *car, s32 speed);
void sub_43dc50(car_t *car);
void sub_43dcb0(car_t *car);
void sub_43dd50(car_t *car);
void sub_43dd80(car_t *car);
void sub_43dec0(car_t *car);
void sub_43e1d0(car_t *car);
void sub_43e1f0(car_t *car, placement_t *placement, SVECTOR *point, VECTOR *out);
void sub_43e270(car_t *car);
void sub_43e3b0(car_t *car);
void sub_43e630(car_t *car);

#endif

/* carctrl.h -- car placement, laps and finishing */

#ifndef CARCTRL_H
#define CARCTRL_H

#include "gamemath.h"
#include "trackcol.h"
#include "car.h"

s32 sub_4123c0(car_t *car, tileRef_t *place, s32 x, s32 y);
s32 sub_412660(car_t *car);
s32 sub_412830(car_t *car, car_t *other);
void sub_412850(car_t *car, tileRef_t *place, s32 x, s32 y);
s16 sub_412900(s32 progress);
void sub_412930(s32 unused);
void sub_412940(car_t *car);
s32 sub_412d80(car_t *car);
void sub_412e70(void);
void sub_412f30(car_t *car);
void sub_413090(VECTOR *centre, s32 range);
void sub_4131b0(VECTOR *centre);
void sub_4132b0(car_t *car);
void sub_413390(car_t *car);
void sub_4133c0(car_t *car);
void *sub_4133d0(void);

extern u8 g_46d050[5][16];
extern SVECTOR g_46d0a0;
extern MATRIX g_47b638;
extern SVECTOR g_47b6b8;
extern VECTOR g_47b6d0;
extern VECTOR g_47b6e0;
extern VECTOR g_47b730;
extern SVECTOR g_47b770;

#endif

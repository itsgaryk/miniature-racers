/* carfx.h -- per-car sinking and burst effects */

#ifndef CARFX_H
#define CARFX_H

#include "types.h"
#include "car.h"
#include "game.h"
#include "globals.h"

/* Values of car_t.unk_190 that this unit sets; sub_43cd20 dispatches 1, 3 and 6 to 9. */
#define CARFX_NONE   0
#define CARFX_SINK   2          /* shrinking sprite, set by sub_43d250 */
#define CARFX_BURST  5          /* particle parts, set by sub_43d6e0 */

extern s32 g_46de58[];
extern s32 g_470a60;
extern s32 g_470a68;
extern s32 g_470a6c;
extern s16 g_473518[8];         /* restart offsets, x */
extern s16 g_473528[8];         /* restart offsets, y */
extern s32 g_47bdc0;

void sub_43cd20(car_t *car);
void sub_43cd80(car_t *car);
void sub_43cf70(void);
s32 sub_43d130(car_t *car);
void sub_43d250(car_t *car, s16 kind, s16 sound);
void sub_43d4c0(s32 car);
void sub_43d4e0(car_t *car);
void sub_43d6e0(car_t *car);

/* Effect handlers. They sit in the range config/units.csv gives to winmain, but take a car. */
void sub_43d820(car_t *car);
void sub_43da20(car_t *car);
void sub_43dba0(car_t *car);
void sub_43dd50(car_t *car);
void sub_43e1d0(car_t *car);
void sub_43e630(car_t *car);

#endif

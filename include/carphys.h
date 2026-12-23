/* carphys.h -- car movement, collisions and lap counting */

#ifndef CARPHYS_H
#define CARPHYS_H

#include "racehud.h"
#include "carfx.h"
#include "geometry.h"
#include "overlay.h"
#include "loader.h"
#include "types.h"
#include "car.h"

camera_t;

void sub_40e860(void);
s32 sub_40ee30(SVECTOR *velocity, SVECTOR *slope, s16 *onGround, groundHit_t *contact,
               VECTOR *position);
void sub_40f040(void);
void sub_40f320(car_t *car);
void sub_40f950(car_t *car);
s32 sub_40f980(car_t *car);
void sub_40fa20(car_t *car, s32 height);
void sub_40fa40(car_t *car, s32 height);
void sub_40fbb0(car_t *car);
void sub_40fd00(car_t *car);
void sub_410040(car_t *car, groundHit_t *contact);
void sub_4102e0(camera_t *view);
car_t *sub_4104e0(void);
void sub_4105d0(car_t *car);
void sub_410870(car_t *car);
void sub_4108a0(car_t *car);
void sub_410920(car_t *car);
void sub_410aa0(car_t *car, s32 sound);
void sub_410b40(car_t *car);
void sub_410b70(car_t *car);
void sub_410ba0(s32 speed, car_t *car);
void sub_410bc0(void);
void sub_410bd0(car_t *car);
void sub_410f50(car_t *car, s32 excess);
void sub_411140(void);
void sub_4112c0(void);
void sub_4112e0(void);
void sub_4112f0(car_t *car);
void sub_411720(car_t *car);
void sub_411790(s32 car);
void sub_4117b0(void);
s32 sub_4118e0(VECTOR *position, groundHit_t *contact);
s32 sub_411f20(car_t *car, car_t *other);
void sub_4120c0(car_t *car, car_t *other, s32 angle, s32 overlap);
s32 sub_412270(car_t *car, u16 progress);
void sub_412300(car_t *car, s32 surface);
void sub_412340(car_t *car);

extern SVECTOR g_46cfb0;
extern s8 g_46cfc8[8];              /* starting places in a team race */
extern s32 g_46cfd0[];              /* engine pitch of each kind of vehicle */
extern VECTOR g_47b658;
extern MATRIX g_47b668;
extern SVECTOR g_47b6a8;
extern SVECTOR g_47b6b0;
extern SVECTOR g_47b6c0;
extern VECTOR g_47b720;
extern MATRIX g_47b750;
extern SVECTOR g_47b798;
extern MATRIX g_47b7e0;
extern VECTOR g_47b800;
extern s32 g_50d0c0[8][8];          /* distances between cars */

#endif

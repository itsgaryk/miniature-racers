/* weapon.h -- what each weapon does when a car gets it, holds it, fires it and loses it */

#ifndef WEAPON_H
#define WEAPON_H

#include "car.h"
#include "geometry.h"
#include "option.h"

/* Values of car_t.weapon. The names are guesses from what the code does. */
#define WEAPON_NONE         0
#define WEAPON_1            1
#define WEAPON_PULSE        2       /* pushes the other cars away */
#define WEAPON_SHIELD       5
#define WEAPON_CLOAK        6       /* the car is not drawn */
#define WEAPON_HAMMER       7
#define WEAPON_8            8
#define WEAPON_TRAIL        9
#define WEAPON_10           10
#define WEAPON_11           11
#define WEAPON_12           12

#define MAX_SAVED_WEAPONS   20

/* A weapon that a car gets back when the shield or cloak it has now runs out */
typedef struct savedWeapon_s
{
    u16         type;               /* 0x0 */
    s16         ammo;               /* 0x2 */
    u16         car;                /* 0x4 */
    struct savedWeapon_s *next;     /* 0x8 */
} savedWeapon_t;                    /* 0xc */

/* Network events, see netMsg_t */
typedef struct
{
    s16         type;               /* 0x00 */
    u16         sequence;           /* 0x02 */
    VECTOR      position;           /* 0x04 */
    s16         car;                /* 0x10 */
} dropEvent_t;                      /* 0x14 */

typedef struct
{
    s16         type;               /* 0x00 */
    u16         sequence;           /* 0x02 */
    VECTOR      position;           /* 0x04 */
    shortVec_t  velocity;           /* 0x10 */
    s16         car;                /* 0x16 */
} shotEvent_t;                      /* 0x18 */

extern SVECTOR g_470020;
extern color_t g_470028;
extern SVECTOR g_470030;
extern color_t g_470038;
extern SVECTOR g_470040;
extern savedWeapon_t g_539c90[MAX_SAVED_WEAPONS];

void sub_42dcd0(car_t *car);
void sub_42ddf0(void);
void sub_42de60(car_t *car);
void sub_42de80(car_t *car);
void sub_42dfb0(car_t *car);
void sub_42e090(car_t *car);
void sub_42e130(car_t *car);
void sub_42e1e0(car_t *car);
void sub_42e2a0(car_t *car);
void sub_42e2d0(car_t *car);          /* empty; called for the cloak */
void sub_42e2e0(car_t *car);
void sub_42e370(car_t *car);
void sub_42e3e0(car_t *car);
void sub_42e400(car_t *car);
void sub_42e420(car_t *car);
void sub_42e590(car_t *car);
void sub_42e5b0(car_t *car);
void sub_42e630(void);
void sub_42e6a0(car_t *car);
void sub_42e760(car_t *car);
void sub_42e820(car_t *car);
void sub_42e860(car_t *car);
void sub_42e920(car_t *car);
void sub_42ea00(car_t *car);
void sub_42ea40(car_t *car);
void sub_42ea50(car_t *car);
void sub_42ea70(car_t *car);
void sub_42ec20(car_t *car);
void sub_42edd0(car_t *car, s32 range);
void sub_42ef00(car_t *car);
void sub_42ef70(car_t *car);
void sub_42ef80(car_t *car);
void sub_42f060(car_t *car);
void sub_42f0a0(car_t *car);
void sub_42f0b0(car_t *car);
void sub_42f260(car_t *car);
void sub_42f360(car_t *car);
void sub_42f380(car_t *car);
void sub_42f3c0(car_t *car);
void sub_42f3d0(car_t *car);
void sub_42f4c0(car_t *car);
void sub_42f5d0(car_t *car);
void sub_42f600(car_t *car);
void sub_42f660(car_t *car);
void sub_42f6b0(void);
void sub_42f720(car_t *car);
void sub_42f750(car_t *car);
void sub_42f7a0(void);
void sub_42f7d0(car_t *car);
void sub_42f820(car_t *car);
void sub_42f940(void);

#endif

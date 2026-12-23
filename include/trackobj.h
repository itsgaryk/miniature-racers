/* trackobj.h -- track objects unit */

#ifndef TRACKOBJ_H
#define TRACKOBJ_H

#include "effect.h"

#define MAX_JOYSTICKS   16
#define NUM_CONTROLS    16

typedef struct
{
    s32 count;
    u32 state[MAX_JOYSTICKS];   /* JOY_ bits, see directx_local.h */
} joystickState_t;

void sub_44fc10(effect_t *e, groundHit_t *hit);
void sub_44ffb0(void);
u8 *sub_450bc0(void);                           /* the state of the keyboard */
joystickState_t *sub_450bd0(void);
s32 (*sub_450be0(void))[NUM_CONTROLS];          /* the control settings */
u16 sub_450eb0(void);                           /* buttons pressed */
void sub_450fd0(int a);
u16 sub_451180(int a);

#endif

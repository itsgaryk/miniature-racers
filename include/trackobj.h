/* trackobj.h -- track objects unit */

#ifndef TRACKOBJ_H
#define TRACKOBJ_H

#include "effect.h"
#include "menu.h"

#define MAX_JOYSTICKS   16
#define NUM_CONTROLS    16

typedef struct
{
    s32 count;
    u32 state[MAX_JOYSTICKS];   /* JOY_ bits, see directx_local.h */
} joystickState_t;

void sub_44fc10(effect_t *e, groundHit_t *hit);
void sub_44fe00(s32 arg);
s32 sub_44fed0(s32 arg);
void sub_44fef0(s32 arg);
void sub_44ffb0(void);
void sub_450230(void);
void sub_450af0(void);
u8 *sub_450bc0(void);                           /* the state of the keyboard */
joystickState_t *sub_450bd0(void);
s32 (*sub_450be0(void))[NUM_CONTROLS];          /* the control settings */
void sub_450ce0(void);
u16 sub_450eb0(void);                           /* buttons pressed */
void sub_450fd0(int a);
u16 sub_451180(int a);

void sub_44fd70(textBox_t *box, s32 highlighted);
void sub_44fde0(s32 arg);
void sub_44ffd0(void);
void sub_450f60(void *buttons);
s32 sub_450f80(s32 buttons);
u16 sub_450fa0(void *map);
u16 sub_451180(s32 pad);
void sub_450bf0(s32 key);                   /* a character typed */
void sub_450ca0(s32 key);                   /* a key released */

#endif

/* trackobj.h -- track objects unit */

#ifndef TRACKOBJ_H
#define TRACKOBJ_H

#include "effect.h"
#include "menu.h"
#include "gametype.h"

void sub_44fc10(effect_t *e, groundHit_t *hit);
void sub_44ffb0(void);
u16 sub_450eb0(void);           /* buttons pressed */

void sub_44fd70(textBox_t *box, s32 highlighted);
void sub_44fde0(s32 arg);
void sub_44ffd0(void);
void sub_450f60(void *buttons);
s32 sub_450f80(s32 buttons);
u16 sub_450fa0(void *map);
u16 sub_451180(s32 pad);

void sub_4512f0(menuModel_t *object);

#endif

/* shot.h -- shots fired by weapons */

#ifndef SHOT_H
#define SHOT_H

#include "effect.h"

int sub_44b470(effect_t *e, groundHit_t *hit, int a, int b);
effect_t *sub_44b880(void);                             /* take a free effect */
void sub_44b8d0(effect_t *e);                           /* free an effect */

#endif

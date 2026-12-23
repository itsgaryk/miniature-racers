/* shot.h -- shots fired by weapons */

#ifndef SHOT_H
#define SHOT_H

#include "effect.h"

void sub_44b060(void);
void sub_44b290(void);
void sub_44b2f0(void);
effect_t *sub_44b2d0(s16 id);                           /* the effect with that number, or NULL */
int sub_44b470(effect_t *e, groundHit_t *hit, int a, int b);
effect_t *sub_44b880(void);                             /* take a free effect */
void sub_44b8d0(effect_t *e);                           /* free an effect */
effect_t *sub_44b9e0(VECTOR *pos, SVECTOR *velocity, int owner, int height);
effect_t *sub_44bce0(VECTOR *pos, int owner, int height);
effect_t *sub_44bf90(VECTOR *pos, SVECTOR *velocity);

#endif

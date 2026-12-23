/* character.h -- prototypes of the character unit (0x0044a800) */

#ifndef CHARACTER_H
#define CHARACTER_H

#include "effect.h"

int sub_44b470(effect_t *e, groundHit_t *hit, int a, int b);    // 0x0044b470
effect_t *sub_44b880(void);                             // 0x0044b880 take a free effect
void sub_44b8d0(effect_t *e);                           // 0x0044b8d0 free an effect

#endif

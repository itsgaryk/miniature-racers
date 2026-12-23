/* freelist.h -- a pool of fixed-size items, each in either the free or the used list */

#ifndef FREELIST_H
#define FREELIST_H

#include "types.h"

/* What every item starts with */
typedef struct poolItem_s
{
    struct poolItem_s *next;
} poolItem_t;

typedef struct
{
    poolItem_t  *free;              /* 0x0 */
    poolItem_t  *used;              /* 0x4 */
} pool_t;                           /* 0x8 */

void *sub_408540(pool_t *pool);                 // 0x00408540 take a free item, NULL if none
void sub_408560(pool_t *pool, void *item);
void sub_4085a0(pool_t *pool, void (*update)(void *item));
void sub_4085c0(pool_t *pool, void *items, s32 count, s32 size);

#endif

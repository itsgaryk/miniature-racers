/* freelist.c -- linked lists of free and used nodes */

#include "freelist.h"

/* Move a free node to the used ones. */
// FUNCTION: 0x00408540
void *sub_408540(pool_t *pool)
{
    poolItem_t *node = pool->free;

    if (node)
    {
        pool->free = node->next;
        node->next = pool->used;
        pool->used = node;
    }
    return node;
}

/* Move a used node back to the free ones. */
// FUNCTION: 0x00408560
void sub_408560(pool_t *pool, void *item)
{
    poolItem_t *node = item;
    poolItem_t *prev = pool->used;

    if (!prev)
        return;
    if (prev == node)
    {
        pool->used = prev->next;
        prev->next = pool->free;
        pool->free = prev;
        return;
    }
    for (; prev->next; prev = prev->next)
    {
        if (prev->next == node)
        {
            node = prev->next;
            prev->next = node->next;
            node->next = pool->free;
            pool->free = node;
            return;
        }
    }
}

/* Call a function for every used node. */
// FUNCTION: 0x004085a0
void sub_4085a0(pool_t *pool, void (*visit)(void *item))
{
    poolItem_t *node = pool->used;
    poolItem_t *next;

    while (node)
    {
        next = node->next;
        visit(node);
        node = next;
    }
}

/* Make every node of an array free. */
// FUNCTION: 0x004085c0
void sub_4085c0(pool_t *pool, void *items, s32 count, s32 size)
{
    poolItem_t *node = items;
    s32 i;

    pool->free = node;
    pool->used = 0;
    for (i = count - 1; i > 0; i--)
    {
        node->next = (poolItem_t *)((u8 *)node + size);
        node = node->next;
    }
    node->next = 0;
}

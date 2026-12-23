/* freelist.c -- linked lists of free and used nodes */

#include "freelist.h"

/* Move a free node to the used ones. */
// FUNCTION: 0x00408540
node_t *sub_408540(nodeList_t *list)
{
    node_t *node = list->free;

    if (node)
    {
        list->free = node->next;
        node->next = list->used;
        list->used = node;
    }
    return node;
}

/* Move a used node back to the free ones. */
// FUNCTION: 0x00408560
void sub_408560(nodeList_t *list, node_t *node)
{
    node_t *prev = list->used;

    if (!prev)
        return;
    if (prev == node)
    {
        list->used = prev->next;
        prev->next = list->free;
        list->free = prev;
        return;
    }
    for (; prev->next; prev = prev->next)
    {
        if (prev->next == node)
        {
            node = prev->next;
            prev->next = node->next;
            node->next = list->free;
            list->free = node;
            return;
        }
    }
}

/* Call a function for every used node. */
// FUNCTION: 0x004085a0
void sub_4085a0(nodeList_t *list, void (*visit)(node_t *node))
{
    node_t *node = list->used;
    node_t *next;

    while (node)
    {
        next = node->next;
        visit(node);
        node = next;
    }
}

/* Make every node of an array free. */
// FUNCTION: 0x004085c0
void sub_4085c0(nodeList_t *list, node_t *node, s32 count, s32 size)
{
    s32 i;

    list->free = node;
    list->used = 0;
    for (i = count - 1; i > 0; i--)
    {
        node->next = (node_t *)((u8 *)node + size);
        node = node->next;
    }
    node->next = 0;
}

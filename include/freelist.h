/* freelist.h -- linked lists of free and used nodes */

#ifndef FREELIST_H
#define FREELIST_H

#include "types.h"

/* The start of anything that is kept in a nodeList_t */
typedef struct node_s
{
    struct node_s *next;
} node_t;

typedef struct
{
    node_t *free;
    node_t *used;
} nodeList_t;

node_t *sub_408540(nodeList_t *list);
void sub_408560(nodeList_t *list, node_t *node);
void sub_4085a0(nodeList_t *list, void (*visit)(node_t *node));
void sub_4085c0(nodeList_t *list, node_t *node, s32 count, s32 size);

#endif

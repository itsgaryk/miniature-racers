/* Pool of moving objects and the grid cells they use. */
#include <stdlib.h>
#include "object_pool.h"

void sub_4558D0(void)
{
    int i;

    for (i = 0; i < MAX_OBJECTS - 1; i++)
        g_520970[i].next = &g_520970[i + 1];
    g_520970[MAX_OBJECTS - 2].next = 0;
    g_50D3E4 = g_520970;
    g_50D3E8 = 0;
    g_50D3E0 = 0;
    g_50D3DC = 3000;
    sub_444720();
    g_50D3FC = 1000000;
    g_50D400 = -1000000;
    g_50D404 = 1000000;
    g_50D408 = -1000000;
}

Cell *sub_455940(int width, int height)
{
    Cell *cells = &g_4D5D50[g_50D3E0];
    int i, j;

    g_50D3E0 += width * height;
    if (g_50D3E0 > MAX_CELLS)
        exit(1);
    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            cells[i * height + j].field_0 = 0;
            cells[i * height + j].field_2 = 0;
        }
    }
    return cells;
}

Object *sub_4559D0(void)
{
    Object *object = g_50D3E4;

    g_50D3E4 = object->next;
    object->next = g_50D3E8;
    g_50D3E8 = object;
    object->field_10 = 0;
    object->field_12 = 0;
    object->field_14 = 0;
    return object;
}

void sub_455A10(void)
{
    Object *object;

    for (object = g_50D3E8; object; object = object->next)
        sub_455A30(object);
}

/* Pool of moving objects. */
#ifndef OBJECT_POOL_H
#define OBJECT_POOL_H

#include "vehicle.h"

/* Moving objects ---------------------------------------------------------- */

typedef struct Object {
    u8 field_0[0x10];
    s16 field_10;
    s16 field_12;
    s16 field_14;
    u8 field_16[0xD6];
    struct Object *next;
    u8 field_F0[8];
} Object; /* 0xF8 */

typedef struct Cell {
    s16 field_0;
    s16 field_2;
    u8 field_4[0x10];
} Cell; /* 0x14 */

#define MAX_OBJECTS 36
#define MAX_CELLS 6000

extern Object g_520970[MAX_OBJECTS];
extern Cell g_4D5D50[MAX_CELLS];
extern int g_50D3DC;
extern int g_50D3E0;         /* cells in use */
extern Object *g_50D3E4;     /* free objects */
extern Object *g_50D3E8;     /* objects in use */
extern int g_50D404;
extern int g_50D408;

void sub_444720(void);
void sub_4558D0(void);
Cell *sub_455940(int width, int height);
Object *sub_4559D0(void);
void sub_455A10(void);
void sub_455A30(Object *object);

#endif

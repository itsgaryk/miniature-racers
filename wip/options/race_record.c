/* The log of race events that is kept for playing a race back. */
#include <string.h>
#include "options.h"

typedef struct RecordEntry {
    u8 field_0[0x44];
} RecordEntry; /* 0x44 */

extern RecordEntry g_59265C[];
extern s16 g_592B3E;
extern u8 *g_58F8C8;   /* start of the current log */
extern u8 *g_58FCD0;   /* start of this frame's events */
extern u8 *g_58FCD4;   /* end of the log */
extern s16 g_58F888;
extern s16 g_58F8C2;
extern s16 g_58F8C4;

void sub_43A350(void)
{
    g_58F8C8 = (u8 *)&g_59265C[g_592B3E];
    g_58FCD0 = g_58F8C8;
    g_58FCD4 = g_58F8C8;
    g_58F888 = 0;
    g_58F8C4 = 0;
    g_58F8C2 = 0;
}

/* NONMATCHING: the length is kept in another register and the loads are scheduled differently */
void sub_43A390(void)
{
    int size;

    g_58F888 = g_58F8C4 - g_58F888;
    size = g_58FCD4 - g_58FCD0;
    memcpy(g_58F8C8, g_58FCD0, size);
    g_58F8C4 = g_58F888;
    g_58FCD0 = g_58F8C8 + size;
    g_58FCD4 = g_58F8C8 + size;
}

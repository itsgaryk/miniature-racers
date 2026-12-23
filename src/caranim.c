/* caranim.c - per-car animation. */
#include "caranim.h"

/* Advance every car's animation by one frame. */
// FUNCTION: 0x00420f00
void sub_420f00(void)
{
    unsigned short i;

    for (i = 0; i < g_game->playerCount; i++)
        sub_420f50(&g_4d12a0[i], i);
}

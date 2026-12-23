/* racerecord.c -- the events that go out at the end of the host's race message */

#include <string.h>

#include "comm_local.h"
#include "racerecord.h"
#include "effect.h"
#include "netmsg.h"
#include "sndevent.h"
#include "winner.h"

// GLOBAL: 0x0058f8c8
u8 *g_58f8c8;
// GLOBAL: 0x0058fcd0
u8 *g_58fcd0;

// FUNCTION: 0x0043a350
void sub_43a350(void)
{
    g_58f8c8 = (u8 *)&g_592630.race.cars[g_592af0.playerCount];
    g_58fcd0 = g_58f8c8;
    g_58fcd4 = (netMsg_t *)g_58f8c8;
    g_58f888 = 0;
    g_58f8c4 = 0;
    g_58f8c2 = 0;
}

// FUNCTION: 0x0043a390
void sub_43a390(void)
{
    s16 count = g_58f8c4 - g_58f888;
    u32 size = (u8 *)g_58fcd4 - g_58fcd0;

    g_58f888 = count;
    memcpy(g_58f8c8, g_58fcd0, size);
    g_58fcd0 = g_58f8c8 + size;
    g_58fcd4 = (netMsg_t *)g_58fcd0;
    g_58f8c4 = count;
}

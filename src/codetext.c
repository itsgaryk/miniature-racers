/* codetext.c -- encoding numbers as text */

#include <string.h>

#include "codetext.h"
#include "vehicle.h"

// GLOBAL: 0x004cd2b8
char g_4cd2b8[50];
// GLOBAL: 0x004cd2f0
u8 g_4cd2f0[16];

#define CODE_END 99

/* Turn a block of data into letters that a player can write down. */
// FUNCTION: 0x00452800
void sub_452800(u8 *data, u16 length, char *out)
{
    s32 i;
    s32 j;
    s32 sum = 0;
    s32 read = 0;
    s32 written;
    s32 count;
    s32 remaining;
    u8 high;
    u8 low;

    for (i = 0; i < length; i++)
        sum += data[i];
    for (i = 0; i < length; i++)
        data[i] ^= 0x55;
    sub_4527e0(sum, &high, &low);
    written = 0;
    g_4cd2b8[written++] = high;
    g_4cd2b8[written++] = low;
        remaining = length;
    while (remaining > 0)
    {
        count = 0;
        if (remaining > 7)
            count = 8;
        if (remaining < 8)
            count = remaining;
        remaining -= 8;
        for (j = 1; count >= j; j++)
            g_4cd2f0[j] = data[read++];
        for (j = 1; count >= j; j++)
        {
            sub_4527e0(g_4cd2f0[j], &high, &low);
            g_4cd2b8[written++] = high;
            g_4cd2b8[written++] = low;
        }
    }
    g_4cd2b8[written] = CODE_END;
    for (i = 0; i <= 49; i++)
    {
        if (g_4cd2b8[i] == CODE_END)
        {
            g_4cd2b8[i] = 0;
        }
        else
        {
            g_4cd2b8[i] += 'A';
            if (i % 2)
                g_4cd2b8[i] += 10;
        }
    }
    strcpy(out, g_4cd2b8);
}

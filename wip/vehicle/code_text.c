/* Turns a block of data into a code of letters that a player can write down. */
#include <string.h>
#include "code_text.h"

#define CODE_END 99

/* NONMATCHING: one byte store is scheduled two instructions early (10 bytes). */
void sub_452800(u8 *data, u16 length, char *out)
{
    int sum = 0;
    int written;
    int count;
    u8 high;
    int remaining;
    u8 low;
    int j;
    int i;
    int read = 0;

    for (i = 0; i < length; i++)
        sum += data[i];
    for (i = 0; i < length; i++)
        data[i] ^= 0x55;
    sub_4527E0(sum, &high, &low);
    written = 2;
    g_4CD2B8[0] = high;
    g_4CD2B8[1] = low;
    remaining = length;
    while (remaining > 0) {
        count = 0;
        if (remaining > 7)
            count = 8;
        if (remaining < 8)
            count = remaining;
        remaining -= 8;
        for (j = 1; count >= j; j++)
            g_4CD2F0[j] = data[read++];
        for (j = 1; count >= j; j++) {
            sub_4527E0(g_4CD2F0[j], &high, &low);
            g_4CD2B8[written++] = high;
            g_4CD2B8[written++] = low;
        }
    }
    g_4CD2B8[written] = CODE_END;
    for (i = 0; i <= 49; i++) {
        if (g_4CD2B8[i] == CODE_END) {
            g_4CD2B8[i] = 0;
        } else {
            g_4CD2B8[i] += 'A';
            if (i % 2)
                g_4CD2B8[i] += 10;
        }
    }
    strcpy(out, g_4CD2B8);
}

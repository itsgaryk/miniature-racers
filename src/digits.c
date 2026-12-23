/* digits.c -- counters with rolling digits */

#include "digits.h"
#include "globals.h"

// FUNCTION: 0x0041f170
void sub_41f170(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        g_50d63c[0][i] = 0;
        g_50d63c[1][i] = 0;
        g_50d63c[2][i] = 0;
    }
    for (i = 3; i < 8; i++)
    {
        g_50d63c[0][i] = '0';
        g_50d63c[1][i] = '0';
        g_50d63c[2][i] = '0';
    }
    g_50d628 = 0;
    g_50d62c = 0;
}

// FUNCTION: 0x0041f1c0
void sub_41f1c0(void)
{
    sub_41f170();
    g_50d61c = 0;
    g_50d620 = 0;
}

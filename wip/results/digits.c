/* The rolling digit counters. */
#include "frontend.h"

extern int g_50D61C;
extern int g_50D620;
extern int g_50D628;
extern int g_50D62C;
extern char g_50D63C[3][8];     /* shown, next and last digits */

void sub_41F170(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        g_50D63C[0][i] = 0;
        g_50D63C[1][i] = 0;
        g_50D63C[2][i] = 0;
    }
    for (i = 3; i < 8; i++) {
        g_50D63C[0][i] = '0';
        g_50D63C[1][i] = '0';
        g_50D63C[2][i] = '0';
    }
    g_50D628 = 0;
    g_50D62C = 0;
}

void sub_41F1C0(void)
{
    sub_41F170();
    g_50D61C = 0;
    g_50D620 = 0;
}

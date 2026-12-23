/* digits.c -- counters with rolling digits */

#include "digits.h"
#include "race.h"

// FUNCTION: 0x0041f170
void sub_41f170(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        g_race.unk_478[i] = 0;
        g_race.unk_480[i] = 0;
        g_race.unk_488[i] = 0;
    }
    for (i = 3; i < 8; i++)
    {
        g_race.unk_478[i] = '0';
        g_race.unk_480[i] = '0';
        g_race.unk_488[i] = '0';
    }
    g_race.unk_464 = 0;
    g_race.unk_468 = 0;
}

// FUNCTION: 0x0041f1c0
void sub_41f1c0(void)
{
    sub_41f170();
    g_race.unk_458 = 0;
    g_race.unk_45c = 0;
}

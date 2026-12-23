/* The result screens shown after a single race of each kind. */
#include "challenge.h"

extern char *g_473A28;               /* "1ST" */
extern u8 g_51A234;                  /* tween id */
extern u16 g_51B608;                 /* frames on the lives screen */
extern TextBox g_519D8C;
extern TextBox g_519DB0;

/* A life lost. */
void sub_41A220(int screen, s16 x, s16 y)
{
    s16 shift = g_51B60D != 8 ? x : 0;
    s16 slide = sub_458060(g_51A234);
    int ready;

    sub_414E60(&ready);
    if (g_51B608 < 38) {
        g_51B608++;
        if (g_51B608 == 25)
            sub_458210(&g_51A234, TWEEN_SLOW_IN, 12, 0, 0, 320, 1);
    } else if (g_51B608 == 38) {
        g_51B608++;
        g_473580->field_2976--;
        sub_458210(&g_51A234, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    } else if (g_51B608 < 50) {
        g_51B608++;
    }
    sub_418680(screen, shift);
    if (sub_458010(g_51B5E6))
        sub_40CCA0(&g_519DB0, y, 0);
    else
        sub_40CCA0(&g_519DB0, 0, slide);
    if (g_51B608 >= 25 && g_51B608 <= 38 && g_473580->field_2976 == 1)
        sub_40CCA0(&g_519D8C, 0, slide);
    else
        sub_40CCA0(&g_519D8C, y, 0);
    if (g_51B608 >= 38 && g_473580->field_2976 == 0) {
        sub_43C1B0(&g_5934E4[13 + g_5940FC->field_18], 0xF3, slide, 0);
    } else if (g_51B608 >= 50 && g_473580->field_2976 == 0) {
        sub_43C1B0(&g_5934E4[13 + g_5940FC->field_18], 0xF3, y, 0);
    } else {
        sprintf(g_519BD2, "%d", g_473580->field_2976);
        sub_40CDA0("LIVES\nREMAINING:", &g_519D8C, 0xF4);
        sub_40CDA0(g_519BD2, &g_519DB0, 0xF4);
    }
    sub_40CDA0("NUMBER OF LIVES", &g_519DF8, 0xF4);
    if (sub_4192E0(0)) {
        if (g_473580->field_2976 == 0)
            sub_417350(11, 1, 1);
        else
            sub_417350(12, 1, 1);
        sub_458210(&g_51A234, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    }
}

/* Head to head. */
void sub_41A480(int screen, s16 x, s16 y)
{
    int result;

    if (screen == 3) {
        sub_40CDA0("RACE RESULTS", &g_519DF8, 0xF4);
        sub_418680(screen, x);
        if (sub_414CA0()) {
            sprintf(g_519BD2, "%s %s", g_473A28, sub_4097E0(0));
            sub_40CDA0(g_519BD2, &g_519E64[8], 0xF4);
        }
        sub_40CDA0("LOSER:", &g_519E64[9], 0xF4);
        sub_40CDA0(sub_4097E0(1), &g_519E64[17], 0xF4);
        if (sub_414CA0())
            sub_40CDA0("WINNER", &g_519DD4, 0xF4);
        if (sub_4192E0(0)) {
            if (sub_414E60(&result))
                sub_41A570();
            else
                sub_41A5E0();
        }
    }
}

void sub_41A570(void)
{
    if (sub_45C840(g_473580->field_2974) - 1 <= g_473580->field_2975) {
        if (g_473580->field_6C == 6 || g_473580->field_6C == 4)
            sub_417350(5, 1, 1);
        else
            sub_417350(6, 1, 1);
    } else {
        sub_417350(6, 1, 1);
    }
}

void sub_41A5E0(void)
{
    sub_417350(8, 1, 1);
}

/* Time trial. */
/* NONMATCHING: the original loads and tests g_50D33C on entry and does nothing with it (7 bytes). */
void sub_41A600(int screen, s16 x, s16 y)
{
    int target;
    int time;
    int result;

    sub_416030(&time, &target);
    sub_418680(screen, x);
    sub_43CBF0(target, g_519BD2);
    sub_40CDA0("TARGET TIME:", &g_519E64[8], 0xF4);
    sub_40CDA0(g_519BD2, &g_519E64[16], 0xF4);
    sub_43CBF0(time, g_519BD2);
    sub_40CDA0("YOUR TIME:", &g_519E64[9], 0xF4);
    if (time >= target || sub_414CA0())
        sub_40CDA0(g_519BD2, &g_519E64[17], 0xF4);
    if (time < target && time < 0x7FFFFFFF) {
        if (sub_414CA0())
            sub_40CDA0("A NEW RECORD!", &g_519DD4, 0xF4);
    } else {
        sub_40CDA0("BAD LUCK!", &g_519DD4, 0xF4);
    }
    if (sub_4192E0(0)) {
        switch (g_473580->field_6C) {
        case 2:
            if (sub_414E60(&result))
                sub_41A570();
            else
                sub_41A5E0();
            break;
        case 3:
        case 11:
            sub_417350(11, 1, 1);
            break;
        }
    }
}

/* Knockout. */
void sub_41A760(int screen, s16 x, s16 y)
{
    int i;

    sub_418680(screen, x);
    sub_40CDA0("KNOCKOUT\nCHAMPION", &g_519DF8, 0xF4);
    sub_40CDA0(g_473580->players[g_473580->field_299E].name, &g_519E40, 0xF4);
    if (sub_4192E0(0)) {
        sub_417560();
        if (g_473580->field_6A > 4) {
            g_473580->field_29A1 = 0;
            for (i = 0; i < 4; i++)
                g_473580->field_2998[i] = 0x80;
        } else {
            g_473580->field_29A1 = 1;
        }
        g_473580->field_29A2 = 0;
        g_473580->field_299E = 0x80;
        for (i = 0; i < 2; i++)
            (&g_473580->field_299C)[i] = 0x80;
    }
}

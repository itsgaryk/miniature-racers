#include <stdio.h>
#include <stdlib.h>
#include "panels.h"

extern u8 g_470480;                /* blink timer */
extern Fill g_470488;
char *sub_45C990(int row);         /* row label */
int sub_45C840(int row);           /* icons in the row */
int sub_45C9C0(Player *player, int row, int column);

/* NONMATCHING: the original keeps the row counter on the stack and y in ebp (ours the other
   way round); calls and structure agree. */
int sub_432950(void)
{
    int i, j, result;
    s16 slide, spin, y;
    u8 frame;
    Player *player;
    Sprite *icons;

    player = &g_473580->players[g_473580->slots[g_5191A0].field_A];
    slide = sub_458060(g_5179ED);
    spin = sub_458060(g_5179EE);
    if (g_470480++ > 16)
        g_470480 = 0;
    sub_4323C0(&g_5179AC, 0, slide);
    sub_40CCA0((TextBox *)&g_5176B8, slide, 0);
    for (i = 0; i < 6; i++) {
        sub_40CCA0(&g_5176DC[i], slide, 0);
        sub_4323C0(&g_5177EC[i], slide, 0);
    }
    sub_4328F0(&g_5179AC, g_5179EC == 2, 0x1800);
    if (g_520088 == 0)
        sub_432560("OK", &g_5179AC, 1);

    switch (g_473580->field_6C) {
    case 0:
        icons = &g_5934E4[g_5940FC[16] + 10];
        break;
    case 1:
    case 2:
        icons = &g_5934E4[g_5940FC[16] + 5];
        break;
    }
    result = sub_4551E0();

    y = g_520088 == 0 ? -40 : -32;
    for (i = 0; i < 6; i++) {
        if (i < g_5179F0) {
            if (g_520088) {
                sub_4323C0(&g_5177EC[i], slide, 0);
                sub_4328F0(&g_5177EC[i], g_473580->field_2974 == i, 0x1800);
                sub_432560(sub_45C990(i), &g_5177EC[i], 0);
            } else {
                sub_40CBE0(&g_5176DC[i], 0x80, 0x80, 0x80, 0, 0x1000);
                sub_40CCA0(&g_5176DC[i], slide, 0);
                sub_40CDA0(sub_45C990(i), &g_5176DC[i], 1);
            }
            for (j = 0; j < sub_45C840(i); j++) {
                int type = sub_45C9C0(player, i, j);

                if (g_520088 == 0) {
                    frame = 2;
                } else if (g_473580->field_2974 == i) {
                    if (j == g_473580->field_2975 || g_473580->field_2975 == 0)
                        frame = abs((g_470480 >> 1) - 4);
                    else
                        frame = (j <= g_473580->field_2975) + 1;
                } else {
                    frame = 1;
                }
                if (type != 3)
                    sub_43C1B0(&icons[type * 5 + frame], 1, spin - 8 + j * 32, y);
                else
                    sub_43C1B0(&g_5934E4[g_5940FC[16] + frame], 1, spin - 8 + j * 32, y);
            }
        }
        sub_43C3B0(&g_470488, 12, spin - 144, y);
        sub_43C3B0(&g_470488, 12, spin, y);
        y += 20;
    }
    sub_40CDA0(g_473580->players[g_473580->slots[g_5191A0].field_A].name, (TextBox *)&g_5176B8, 1);
    return result;
}

void sub_432CF0(void)
{
    int i;
    

    sub_43C700(160, 120);
    sub_4557C0(5, 3);
    for (i = 0; i < 7; i++) {
        sub_4323F0(&g_5177EC[i], g_51763C, -80, i * 20 - 24, 128, 16);
        sub_40CD30(&g_5176DC[i], g_51763C, 0, 1, -124, i * 20 - 40, 128, 12);
    }
    sub_40CD30((TextBox *)&g_5176B8, g_51763C, 2, 0, -160, -70, 304, 12);
    sub_4323F0(&g_5179AC, g_51763C, 96, 88, 40, 24);
    g_5179F0 = sub_45CBE0(&g_473580->players[g_473580->slots[g_5191A0].field_A]);
    g_473580->field_2974 = 0;
    g_5179EC = 0;
    sub_458210(&g_5179EE, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_458210(&g_5179ED, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_41D3B0(9, 0);
    switch (g_473580->field_6C) {
    case 0:
        sub_455190("CHALLENGE", 17, 0);
        break;
    case 1:
        sub_455190("HEAD TO\nHEAD", 18, 0);
        break;
    case 2:
        sub_455190("TIME TRIAL\nCHALLENGE", 23, 0);
        break;
    }
}

int sub_432E90(void)
{
    int done = sub_432950();
    u16 buttons;

    switch (g_5179EC) {
    case 0:
        if (!sub_458010(g_5179ED) && done) {
            g_5179EC = 2;
            return 0;
        }
        break;
    case 1:
        if (!sub_458010(g_5179ED) && done) {
            if (g_52008C == 0) {
                if (g_5191CC == 0)
                    sub_45CC50();
                return 1;
            }
            g_517690 = 6;
            sub_44FDE0(6);
            return 0;
        }
        break;
    case 2:
        buttons = sub_409BB0(sub_451180(0), 5);
        if (g_520088) {
            if ((buttons & 4) && g_473580->field_2974 != 0) {
                sub_41D3B0(0, 0);
                g_473580->field_2974--;
            }
            if ((buttons & 8) && g_473580->field_2974 < g_5179F0 - 1) {
                sub_41D3B0(0, 0);
                g_473580->field_2974++;
            }
        }
        if (buttons & 0x80) {
            sub_44FFB0();
            g_5179EC = 1;
            sub_458210(&g_5179EE, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_458210(&g_5179ED, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
            return 0;
        }
        if (buttons & 0x140) {
            sub_41D3B0(6, 0);
            g_5179EC = 1;
            sub_458210(&g_5179EE, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_458210(&g_5179ED, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
        }
        break;
    }
    return 0;
}

void sub_433080(void)
{
    int i;
    int icon;
    char buf[40];

    sub_43C700(160, 120);
    sub_43C710(25, 320, 240);
    sub_448F80(320, 240);
    sub_448DF0(50, 50, 50);
    sub_448CD0(g_517720);
    sub_448D10(g_517720, 318, 225);
    sub_448DA0(g_517720, 200, 200, 200);
    sub_448CF0(g_517720);
    sub_448CD0(g_51773C);
    sub_448D10(g_51773C, 195, 161);
    sub_448DA0(g_51773C, 50, 50, 50);
    sub_448CF0(g_51773C);
    sub_448CD0(g_517758);
    sub_448D10(g_517758, 278, 171);
    sub_448DA0(g_517758, 40, 40, 40);
    sub_448CF0(g_517758);
    sub_448E50(0);
    sub_433390();
    sub_40CD30(&g_517694, g_51763C, 2, 1, -160, -70, 304, 12);
    sub_4323F0(&g_5176B8, g_51763C, 0, 88, 192, 24);
    g_517786 = 0;
    g_517787 = 0;
    sub_458210(&g_517788, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    sub_458210(&g_51778A, TWEEN_LINEAR, 1, 0, 0, 0, 1);
    sub_458210(&g_517789, TWEEN_LINEAR, 1, 0, 0, 0, 1);
    sub_4557C0(5, 3);
    sub_41D3B0(9, 0);
    sub_422550(g_473580->field_6A);
    for (i = 0; i < g_473580->field_6A; i++)
        sub_422710(i, i / 2);
    sub_450F60(g_517774);

    if (g_473580->field_6D == 2) {
        sub_455190("TEAMS", 32, 0);
        return;
    }
    switch (g_473580->field_6C) {
    case 3:
        sub_455190("TIME TRIAL\nSINGLE RACE", 24, 0);
        break;
    case 4:
        sub_455190("TIME TRIAL\nTOURNAMENT", 25, 0);
        break;
    case 9:
        sprintf(buf, "%d PLAYER\nSHARE", g_473580->field_6A);
        switch (g_473580->field_6A) {
        case 4:
            icon = 26;
            break;
        case 6:
            icon = 27;
            break;
        case 8:
            icon = 28;
            break;
        }
        sub_455190(buf, icon, 0);
        break;
    case 10:
        sub_455190("DRIVING\nSCHOOL", 29, 0);
        break;
    default:
        sub_455190("KNOCKOUT", 20, 0);
        break;
    }
}

/* NONMATCHING: the original reserves 8 bytes of stack and stores the angles before loading
   the position constant. */
void sub_433390(void)
{
    SVector angle;

    angle.x = 0;
    angle.y = 0;
    angle.z = 0;
    g_5176F8.field_10 = angle.x;
    g_5176F8.field_12 = angle.y;
    g_5176F8.field_4 = 0x3000;
    g_5176F8.field_14 = angle.z;
    g_5176F8.field_8 = 0x3000;
    g_5176F8.field_C = 0x3000;
    g_5176F8.field_18 = 0;
    g_5176F8.field_1C = 0;
    g_5176F8.field_20 = 1000;
    g_5176F8.field_0 = 3;
    g_5176F8.field_24 = 0;
}

int sub_4333F0(void)
{
    int done = sub_433860();
    int i;

    switch (g_517786) {
    case 0:
        if (!sub_458010(g_517788) && done) {
            g_517786 = 1;
            sub_458210(&g_51778A, TWEEN_SLOW_IN, 12, 0, 0, 0x3000, 1);
        }
        sub_41D3B0(9, 0);
        break;
    case 1:
        if (!sub_458010(g_51778A)) {
            g_517786 = 2;
            return 0;
        }
        break;
    case 2:
        if (sub_450EB0() & 0x80) {
            sub_44FFB0();
            g_517786 = 4;
            sub_4557C0(6, 3);
            sub_458210(&g_517788, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            if (g_473580->field_6C == 9)
                sub_458210(&g_517789, TWEEN_SLOW_OUT, 12, 0, 0, 1000, 1);
            else
                sub_458210(&g_51778A, TWEEN_SLOW_IN, 12, 0, 0x3000, 0, 1);
            sub_41D3B0(10, 0);
        }
        if (sub_4336E0()) {
            if ((g_473580->field_6C == 8 && g_517787 != 0) || g_473580->field_6C == 3 ||
                g_473580->field_6C == 4 ||
                (g_473580->field_6C == 9 && g_473580->field_6A - 2 <= g_517787) ||
                g_473580->field_6A - 1 <= g_517787) {
                g_517786 = 4;
                sub_4557C0(6, 3);
            } else {
                g_517786 = 3;
            }
            sub_458210(&g_517788, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_41D3B0(10, 0);
            sub_458210(&g_51778A, TWEEN_SLOW_IN, 12, 0, 0x3000, 0, 1);
            return 0;
        }
        break;
    case 3:
        if (!sub_458010(g_51778A)) {
            if (g_473580->field_6C == 9)
                g_517787 += 2;
            else
                g_517787++;
            g_517786 = 1;
            sub_458210(&g_517788, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_458210(&g_51778A, TWEEN_SLOW_IN, 12, 0, 0, 0x3000, 1);
            sub_41D3B0(9, 0);
            return 0;
        }
        break;
    case 4:
        if (!sub_458010(g_517788) && done) {
            if (g_51771C)
                free(g_51771C);
            for (i = 0; i < 18; i++)
                g_473580->field_8A[i] = g_517774[i];
            if ((g_473580->field_6C == 8 || g_473580->field_6C == 3 ||
                 g_473580->field_6C == 4) && g_5191CC == 0) {
                g_517690 = 0;
                sub_44FDE0(0);
                return 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}

/* NONMATCHING: the two-player loop uses eax for the counter where the original uses ecx. */
int sub_4336E0(void)
{
    int pad, i;

    if (sub_409BB0(sub_450EB0(), -1) & 0x40) {
        sub_41D3B0(6, 0);
        pad = sub_450F80(0x40);
        if (g_473580->field_6D == 2) {
            for (i = 0; i < g_517787; i++)
                if (i == g_517774[pad])
                    return 0;
            g_517774[pad] = g_517787;
            return 1;
        }
        switch (g_473580->field_6C) {
        case 3:
        case 4:
        case 10:
            sub_450F60(g_517774);
            g_517774[pad] = 0;
            return 1;
        case 9:
            for (i = 0; i < g_517787; i += 2)
                if (g_473580->field_2988[i / 2] == pad)
                    return 0;
            g_473580->field_2988[g_517787 >> 1] = pad;
            return 1;
        }
        for (i = 0; i < g_517787; i++)
            if ((&g_473580->field_299F)[i] == pad)
                return 0;
        (&g_473580->field_299F)[g_517787] = pad;
        return 1;
    }
    return 0;
}

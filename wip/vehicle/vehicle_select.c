/* The vehicle selection screen. */
#include <stdio.h>
#include "vehicle_select.h"

void sub_451430(void)
{
    sub_43C710(25, 320, 240);
    g_517FC0 = &g_5934E4[g_5940FC->field_44];
    g_517FC4 = &g_5934E4[g_5940FC->field_44] + 1;
    sub_40CD30(&g_517D2C, g_51763C, 1, 1, -32, -88, 128, 12);
    sub_40CD30(&g_517D50, g_517650, 1, 0, 32, -56, 112, 80);
    sub_40CD30(&g_517D74, g_51763C, 0, 2, 28, -56, 112, 80);
    sub_40CD30(&g_517D98, g_51763C, 2, 2, 32, -56, 124, 80);
    sub_40CD30(&g_517DBC, g_517650, 1, 1, -160, -120, 320, 240);
    sub_4323F0(&g_517DE0, g_51763C, 60, 88, 24, 24);
    sub_4323F0(&g_517E20, g_51763C, 96, 88, 40, 24);
    sub_4323F0(&g_517E60, g_51763C, 132, 88, 24, 24);
    sub_4323F0(&g_517EA0, g_51763C, 0, 88, 56, 24);
    if (g_52008C)
        sub_455190("VEHICLE\nCOLLECTION", 0x22, 0);
    else if (g_473580->field_6C == 7)
        sub_455190("SELECT\nVEHICLE", 0x13, 0);
    else
        sub_455190("SELECT\nVEHICLE", 0x1E, 0);
    sub_4515B0();
    sub_448F80(220, 270);
}

/* NONMATCHING: the original reloads the choosing player inside the first loop where this
   keeps the address of the slot; the rest of the function matches (380 bytes). */
void sub_4515B0(void)
{
    int i;

    sub_448DF0(50, 50, 50);
    sub_448CD0(&g_517CD8);
    sub_448D10(&g_517CD8, 318, 225);
    sub_448DA0(&g_517CD8, 50, 50, 50);
    sub_448CF0(&g_517CD8);
    sub_448CD0(&g_517CF4);
    sub_448D10(&g_517CF4, 195, 161);
    sub_448DA0(&g_517CF4, 50, 50, 50);
    sub_448CF0(&g_517CF4);
    sub_448CD0(&g_517D10);
    sub_448D10(&g_517D10, 278, 171);
    sub_448DA0(&g_517D10, 40, 40, 40);
    sub_448CF0(&g_517D10);
    sub_448E50(0);
    sub_4557C0(5, 3);
    g_517FC9 = 0;
    g_517FCB = 0;
    g_517FC8 = 11;
    for (i = 0; i < MAX_VEHICLES; i++) {
        if (VEHICLE_STATS(g_473580->slots[g_5191A0].field_A)[i].acceleration)
            g_517F80[g_517FCB++] = i;
    }
    g_count_517694 = g_517FCB;
    for (i = 0; i < MAX_MODELS; i++) {
        g_517698[i].slot = 0;
        g_517698[i].data = 0;
        g_517698[i].field_10 = -0x300;
        g_517698[i].field_12 = 0;
        g_517698[i].field_14 = 0;
        g_517698[i].scaleX = 0x2000;
        g_517698[i].scaleY = 0x2000;
        g_517698[i].scaleZ = 0x2000;
        g_517698[i].angle = i * 0x340;
        g_517698[i].field_1C = 400;
        g_517698[i].field_20 = -3500;
    }
    sub_427C60(1200, 1200, 1200);
    sub_427C80(400, 400, 400);
    sub_427CA0(340, 340, 340);
    g_50D598 = 1500;
    g_50D594 = 0x400;
    g_50D5A0 = 0x300;
    g_50D59C = 0x1000;
    g_50D5A8 = 171;
    g_50D5A4 = 278;
    g_50D5BE = 150;
    g_50D5C0 = 150;
    g_50D5C2 = 150;
    sub_41C470();
    sub_4142A0();
    for (i = 0; i < 4; i++) {
        if (i < g_517FCB) {
            sub_414420(g_517F80[i], i, sub_409870(g_5191A0));
            g_517698[i].slot = 0x80 + i * 2;
        }
    }
    if (g_4734C8)
        sub_443530();
    g_5443E0 = 0;
    sub_458210(&g_517FCC, 2, 12, 0, 320, 0, 1);
    sub_458210(&g_517FCD, 2, 12, 0, 200, 0, 1);
    sub_458210(&g_517FCE, 2, 12, 0, 320, 0, 1);
    sub_458210(&g_517FCF, 2, 6, 0, 0x500, 0, 1);
    sub_458210(&g_517FD0, 0, 8, 0, 3500, 1000, 0);
    sub_458210(&g_517FD1, 0, 8, 0, 400, 50, 0);
    sub_41D3B0(10, 0);
}

int sub_451900(void)
{
    int done = sub_452370();
    u16 buttons = sub_409BB0(sub_451180(g_52008C || g_473580->field_6C == 11 ? 0 : g_5191A0), 5);
    int i;

    if ((buttons & 0x80) && (g_517FC8 == 0 || g_517FC8 == 2 || g_517FC8 == 1)) {
        sub_44FFB0();
        sub_458210(&g_517FCF, 3, 6, 0, 0, 0x500, 1);
        sub_458210(&g_517FCE, 3, 8, 0, 0, 320, 0);
        g_517FC8 = 8;
        sub_458210(&g_517FD0, 0, 8, 0, 1000, 3500, 0);
        sub_458210(&g_517FD1, 0, 8, 0, 50, 400, 0);
    }
    switch (g_517FC8) {
    case 0:
        if ((buttons & 0x140) && g_517FC9 != 0) {
            sub_41D3B0(6, 0);
            g_517FC8 = 3;
            sub_458210(&g_517FCC, 0, 8, 0, 0, 0x1A0, 0);
            sub_458210(&g_517FCE, 3, 8, 0, 0, 320, 0);
            sub_458210(&g_517FD0, 0, 8, 0, 1000, 3500, 0);
            sub_458210(&g_517FD1, 0, 8, 0, 50, 400, 0);
        } else if (buttons & 2) {
            sub_41D3B0(0, 0);
            g_517FC8 = 1;
        }
        break;
    case 1:
        if (buttons & 0x140) {
            sub_41D3B0(6, 0);
            if (!g_52008C) {
                if (g_473580->field_6C == 11 && !g_52008C)
                    g_473580->field_76[0] = g_517F80[g_517FC9];
                else if (g_473580->field_6C == 7 && !g_52008C)
                    g_473580->field_76[g_5191A0] = g_517F80[g_517FC9];
                else if (!g_517FCB)
                    sub_44FFB0();
            }
            sub_458210(&g_517FCF, 3, 6, 0, 0, 0x500, 1);
            sub_458210(&g_517FCE, 3, 8, 0, 0, 320, 0);
            sub_458210(&g_517FD0, 0, 8, 0, 1000, 3500, 0);
            sub_458210(&g_517FD1, 0, 8, 0, 50, 400, 0);
            g_517FC8 = 8;
        } else if (buttons & 1) {
            sub_41D3B0(0, 0);
            g_517FC8 = 0;
        } else if (buttons & 2) {
            sub_41D3B0(0, 0);
            g_517FC8 = 2;
        }
        break;
    case 2:
        if ((buttons & 0x140) && g_517FC9 < g_count_517694 - 1U && g_count_517694 != 0) {
            sub_41D3B0(6, 0);
            g_517FC8 = 5;
            sub_458210(&g_517FCC, 0, 8, 0, 0, -0x1A0, 0);
            sub_458210(&g_517FCE, 3, 8, 0, 0, 320, 0);
            sub_458210(&g_517FD0, 0, 8, 0, 1000, 3500, 0);
            sub_458210(&g_517FD1, 0, 8, 0, 50, 400, 0);
        } else if (buttons & 1) {
            sub_41D3B0(0, 0);
            g_517FC8 = 1;
        }
        break;
    case 3:
        if (!sub_458010(g_517FCC)) {
            sub_458210(&g_517FCC, 0, 8, 0, -0x1A0, 0, 1);
            sub_458210(&g_517FCE, 2, 8, 0, 320, 0, 1);
            sub_458210(&g_517FD0, 0, 8, 0, 3500, 1000, 0);
            sub_458210(&g_517FD1, 0, 8, 0, 400, 50, 0);
            g_517FC9--;
            g_517FC8 = 4;
            g_5443E0--;
            g_5443E0 &= 7;
        }
        break;
    case 4:
        if (!sub_458010(g_517FCC)) {
            int cursor = g_517FC9;

            g_517FC8 = 0;
            if (cursor + 4 < g_count_517694) {
                g_517698[cursor + 4].slot = 0;
                if (g_517698[cursor + 4].data) {
                    free(g_517698[cursor + 4].data);
                    g_517698[cursor + 4].data = 0;
                }
            }
            if (cursor - 2 >= 0) {
                sub_414420(g_517F80[cursor - 2], (g_5443E0 - 2) & 7, sub_409870(g_5191A0));
                g_517698[cursor - 2].slot = ((g_5443E0 - 2) & 7) * 2 + 0x80;
            }
            if (g_4734C8) {
                sub_443170(0x80);
                sub_443170(0x81);
                sub_443170(0x82);
            }
        }
        break;
    case 5:
        if (!sub_458010(g_517FCC)) {
            sub_458210(&g_517FCC, 0, 8, 0, 0x1A0, 0, 1);
            sub_458210(&g_517FCE, 2, 8, 0, 320, 0, 1);
            sub_458210(&g_517FD0, 0, 8, 0, 3500, 1000, 0);
            sub_458210(&g_517FD1, 0, 8, 0, 400, 50, 0);
            g_517FC9++;
            g_517FC8 = 6;
            g_5443E0++;
            g_5443E0 &= 7;
        }
        break;
    case 6:
        if (!sub_458010(g_517FCC)) {
            int cursor;

            g_517FC8 = 2;
            cursor = g_517FC9;
            if (cursor - 3 >= 0) {
                g_517698[cursor - 3].slot = 0;
                if (g_517698[cursor - 3].data) {
                    free(g_517698[cursor - 3].data);
                    g_517698[cursor - 3].data = 0;
                }
            }
            if (cursor + 3 < g_count_517694) {
                sub_414420(g_517F80[cursor + 3], (g_5443E0 + 3) & 7, sub_409870(g_5191A0));
                g_517698[cursor + 3].slot = ((g_5443E0 + 3) & 7) * 2 + 0x80;
            }
            if (g_4734C8) {
                sub_443170(0x80);
                sub_443170(0x81);
                sub_443170(0x82);
            }
        }
        break;
    case 7:
        if (!sub_458010(g_517FCF) || !g_517FCB)
            g_517FC8 = 1;
        break;
    case 8:
        if (!sub_458010(g_517FCF) || !g_517FCB) {
            g_517FC8 = 12;
            sub_4557C0(6, 3);
            sub_458210(&g_517FCC, 3, 12, 0, 0, 320, 1);
            sub_458210(&g_517FCD, 3, 12, 0, 0, 200, 1);
            sub_458210(&g_517FCE, 3, 12, 0, 0, 320, 1);
            sub_41D3B0(10, 0);
        }
        break;
    case 9:
        if (!sub_458010(g_517FCE) && done && (buttons & 0x140)) {
            sub_458210(&g_517FCE, 3, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            g_517FC8 = 10;
        }
        break;
    case 10:
        if (!sub_458010(g_517FCE) && done) {
            g_5191A0 = 0;
            sub_4515B0();
        }
        break;
    case 11:
        if (done && !sub_458010(g_517FCC)) {
            sub_458210(&g_517FCF, 2, 6, 0, 0x500, 0, 1);
            sub_458210(&g_517FCE, 2, 8, 0, 320, 0, 1);
            g_517FC8 = 7;
        }
        break;
    case 12:
        if (done && !sub_458010(g_517FCC)) {
            sub_414980();
            for (i = 0; i < MAX_MODELS; i++) {
                if (g_517698[i].data) {
                    free(g_517698[i].data);
                    g_517698[i].data = 0;
                }
                if (g_5938E8[g_517698[i].slot]) {
                    free(g_5938E8[g_517698[i].slot]);
                    g_5938E8[g_517698[i].slot] = 0;
                }
            }
            if (g_5191CC)
                return 1;
            if (g_52008C) {
                g_517690 = 6;
                sub_44FDE0(6);
            } else if (g_473580->field_6C == 7) {
                if (g_5191A0 < g_473580->field_6A - 1) {
                    g_5191A0++;
                    sub_4515B0();
                } else if (sub_4522F0()) {
                    return 1;
                } else {
                    g_517FC8 = 9;
                    sub_458210(&g_517FCE, 2, 12, 0, 320, 0, 1);
                    sub_4557C0(5, 3);
                }
            } else if (g_473580->field_6C == 11) {
                g_517690 = 12;
                sub_44FDE0(12);
            } else {
                return 1;
            }
        }
        break;
    }
    return 0;
}

int sub_4522F0(void)
{
    int first = 0;
    int second = 0;
    int i;

    for (i = 0; i < g_473580->field_6A; i++) {
        switch ((s8)g_473580->field_76[i]) {
        case 5:
            break;
        case 6:
            first++;
            break;
        case 10:
            first++;
            break;
        case 17:
            break;
        default:
            second++;
        }
    }
    if (first && second)
        return 0;
    return 1;
}

/* NONMATCHING: one slide value is spilled where the original keeps it in a register
   (frame 0x10 against 0xC), so most of the registers differ (about 470 bytes). */
int sub_452370(void)
{
    int a = sub_458060(g_517FCC);
    int slide = sub_458060(g_517FCE);
    int c = sub_458060(g_517FCF);
    int d = sub_458060(g_517FCD);
    int e = sub_458060(g_517FD0);
    int f = sub_458060(g_517FD1);
    int i;

    if (g_517FC8 == 9 || g_517FC8 == 10) {
        sub_40CCA0(&g_517DBC, slide, 0);
        sub_4323C0(&g_517EA0, 0, slide);
        sub_40CDA0("YOU CANNOT RACE\nCARS AGAINST BOATS.\n\nPLEASE CHOOSE AGAIN!", &g_517DBC, 0xFB);
        sub_4328F0(&g_517EA0, 1, 0x1800);
        sub_432560("OK", &g_517EA0, 0xFD);
    } else {
        if (g_517FC8 == 11 || g_517FC8 == 12) {
            sub_4323C0(&g_517DE0, 0, slide);
            sub_4323C0(&g_517E20, 0, slide);
            sub_4323C0(&g_517E60, 0, slide);
            sub_40CCA0(&g_517D2C, -slide, 0);
        } else {
            sub_40CCA0(&g_517D50, slide, 0);
            sub_40CCA0(&g_517D74, slide, 0);
            sub_40CCA0(&g_517D98, slide, 0);
        }
        if (g_517FC8 != 11 && g_517FC8 != 12) {
            sub_442A20();
            for (i = 0; i < g_count_517694; i++) {
                if (g_517698[i].slot) {
                    g_517698[i].angle = (i - g_517FC9) * 0x340 + c + a;
                    if (g_517FC8 == 7 || g_517FC8 == 8 || g_517FC8 == 6 || g_517FC8 == 4 ||
                        g_517FC8 == 5 || g_517FC8 == 3) {
                        g_517698[i].field_20 = e;
                        if (g_517FC9 != i)
                            g_517698[i].field_20 = 3500;
                        g_517698[i].field_1C = f;
                        if (g_517FC9 != i)
                            g_517698[i].field_1C = 400;
                    } else {
                        g_517698[i].field_20 = g_517FC9 == i ? 1000 : 3500;
                        g_517698[i].field_1C = g_517FC9 == i ? 50 : 400;
                    }
                    g_517698[i].field_14 += 0x22;
                    g_517698[i].field_20 -= 300;
                    sub_4512F0(&g_517698[i]);
                }
            }
        }
        sub_40CDA0(g_473580->players[g_473580->slots[g_5191A0].field_A].name, &g_517D2C, 0xFB);
        if (g_517FC8 != 11 && g_517FC8 != 12)
            sub_4526F0(g_517F80[g_517FC9]);
        if (g_517FC8 != 12 || sub_458010(g_517FCD)) {
            sub_43C1B0(g_517FC0, 0, -168, d - 60);
            sub_43C1B0(g_517FC4, 0, -44, d - 38);
        }
        sub_4328F0(&g_517DE0, g_517FC8 == 0, 0x1000);
        sub_4328F0(&g_517E20, g_517FC8 == 1, 0x1000);
        sub_4328F0(&g_517E60, g_517FC8 == 2, 0x1000);
        sub_432560("<", &g_517DE0, 0xFD);
        sub_432560("OK", &g_517E20, 0xFD);
        sub_432560(">", &g_517E60, 0xFD);
    }
    return sub_4551E0();
}

void sub_4526F0(int vehicle)
{
    VehicleStats *stats = &VEHICLE_STATS(g_473580->slots[g_5191A0].field_A)[vehicle];

    if (g_517FCB) {
        sub_40CDA0(sub_409AF0(vehicle), &g_517D50, 0xFB);
        sprintf(g_517EE0, "%s\n%s\n%s\n%s\n%s", "LEVEL", "TOP SPEED", "ACCELERATION", "GRIP", "HANDLING");
        sub_40CDA0(g_517EE0, &g_517D74, 0xFB);
        sprintf(g_517EE0, "%d\n%d\n%d\n%d\n%d", stats->level, stats->topSpeed, stats->acceleration,
                stats->grip, stats->handling);
        sub_40CDA0(g_517EE0, &g_517D98, 0xFB);
    } else {
        sub_40CDA0("NO VEHICLES", &g_517D50, 0xFB);
    }
}

void sub_4527E0(u8 value, u8 *high, u8 *low)
{
    *low = value & 0xF;
    *high = value >> 4;
}

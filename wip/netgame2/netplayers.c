/* Bookkeeping for the players of a network race. */
#include "netgame2.h"

void sub_45D970(void)
{
    int i;
    int time;

    for (i = 0; i < 8; i++) {
        NetPlayer *p = &g_4F7210[i];

        p->busy = 0;
    }
    g_50D5F0 = 0;
    g_50D5F4 = 0;
    g_50D604 = 0;
    g_50D5DC = -1;
    if (g_50D2B8 == 24 || g_50D2B8 == 35)
        time = 6;
    else
        time = 12;
    if (g_50D2A8 == 1 && g_50D2B0 > 3)
        g_50D5F8 = time * 3 / g_50D2B0;
    else
        g_50D5F8 = time;
}

void sub_45D9F0(void)
{
    s16 i;
    int finished;

    if (g_50D2A8 == 1) {
        switch (g_50D604) {
        case 1:
            finished = 0;
            for (i = 0; i < g_50D2B4; i++) {
                Vehicle *v = &g_522B60[i];

                if (v->field_150 == 0 && v->field_154 == 0)
                    finished++;
            }
            if (finished == g_50D5F4) {
                if (g_50D5F4 == 1) {
                    sub_425690();
                    g_50D604 = 0;
                    g_50D5F4 = 0;
                } else {
                    g_50D604 = 2;
                    g_50D5E4 = 0;
                    sub_45E3B0(g_50D5EC);
                }
            } else {
                g_50D5E8++;
                if (g_50D5E8 == 60)
                    sub_426810();
                if (g_50D5E8 == 120) {
                    if (g_50D5EC == 4 && g_50D2B8 != 5) {
                        g_50D604 = 2;
                        g_50D5E4 = 0;
                        sub_45E3B0(g_50D5EC);
                    } else {
                        sub_45EDA0();
                    }
                }
            }
            break;
        case 2:
            sub_45E3F0();
            break;
        case 3:
            for (i = 0; i < g_50D2B4; i++) {
                if (g_4F7210[i].time == g_50D5E4 && g_4F7210[i].busy) {
                    sub_45DFE0(&g_522B60[i], g_4F7210[i].event);
                    g_4F7210[i].busy = 0;
                    g_50D5F0--;
                    if (g_50D5F0 == 0) {
                        g_50D604 = 0;
                        g_50D5F4 = 0;
                    }
                }
            }
            g_50D5E4++;
            break;
        }
    } else {
        for (i = 0; i < g_50D2B4; i++) {
            if (g_4F7210[i].busy) {
                if (g_4F7210[i].time == 0) {
                    if (g_4F7210[i].done) {
                        sub_45E9E0(i, g_4F7210[i].event);
                        if (g_50D2A4 == i)
                            sub_45E3B0(g_4F7210[i].event);
                    }
                } else if (g_4F7210[i].busy) {
                    g_4F7210[i].time--;
                    if (g_4F7210[i].time == 0) {
                        sub_45DFE0(&g_522B60[i], g_4F7210[i].event);
                        g_4F7210[i].busy = 0;
                        g_522B60[i].field_3C[0] = g_4F7210[i].field_E[0];
                        g_522B60[i].field_3C[1] = g_4F7210[i].field_E[1];
                        g_522B60[i].field_3C[2] = g_4F7210[i].field_E[2];
                    }
                }
            }
        }
        if (g_50D5DC >= 0)
            sub_45E3F0();
    }
}

/* NONMATCHING: the compiler merges more of the switch cases than the original did */
void sub_45DCA0(Vehicle *vehicle, int event)
{
    int i = vehicle->field_23E;

    sub_42F720(vehicle);
    if (g_50D2A8 == 1) {
        if (g_50D604 > 1 || (g_50D604 == 1 && event != g_50D5EC)) {
            sub_43D250(vehicle, 1, 0);
            return;
        }
        if (g_50D5F0++ == 0) {
            g_50D5E8 = 0;
            g_50D5EC = event;
            g_50D604 = 1;
            g_50D5E4 = 0;
        }
        g_4F7210[i].busy = 1;
        g_4F7210[i].time = g_50D5E4;
        g_4F7210[i].event = event;
        g_4F7210[i].field_1C = g_50D5FC;
        g_50D5E4 += g_50D5F8;
    } else {
        if (event == 9 || event == 10)
            event += 2;
        if (event == 5)
            event += 10;
        i = vehicle->field_23E;
        g_4F7210[i].busy = 1;
        g_4F7210[i].event = event;
        g_4F7210[i].field_1C = g_50D5FC;
        g_4F7210[i].time = 0;
    }

    switch (event) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 13:
    case 14:
        vehicle->field_148 = 1;
        vehicle->field_94 = 0;
        vehicle->field_80 = 0;
        sub_427670(vehicle);
        g_50D5F4++;
        g_4F7210[i].done = 1;
        break;
    case 4:
        vehicle->field_94 = 0;
        vehicle->field_80 = 0;
        vehicle->field_148 = 1;
        sub_427670(vehicle);
        sub_41D070(0x35, vehicle->field_23E, 0, 0x80, &vehicle->field_F0);
        g_50D5F4++;
        g_4F7210[i].done = 1;
        break;
    case 5:
    case 15:
        vehicle->field_148 = 1;
        vehicle->field_94 = 1;
        vehicle->field_80 = 0;
        g_4F7210[i].done = 0;
        sub_43DA60(vehicle);
        break;
    case 6:
        vehicle->field_148 = 1;
        vehicle->field_94 = 1;
        vehicle->field_80 = 0;
        g_4F7210[i].done = 0;
        sub_42D020(vehicle);
        vehicle->field_28C = 0;
        sub_43D840(vehicle);
        break;
    case 7:
        vehicle->field_148 = 1;
        vehicle->field_94 = 0;
        vehicle->field_80 = 0;
        g_4F7210[i].done = 1;
        g_50D5F4++;
        break;
    case 8:
        vehicle->field_148 = 1;
        vehicle->field_94 = 1;
        vehicle->field_80 = 0;
        g_4F7210[i].done = 0;
        sub_43DC50(vehicle);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
        vehicle->field_148 = 1;
        vehicle->field_94 = 0;
        vehicle->field_80 = 0;
        g_4F7210[i].done = 1;
        g_50D5F4++;
        break;
    }
    sub_410B40(vehicle);
    sub_410B70(vehicle);
    if (g_50D2A8 == 1 || vehicle->field_23E == g_50D2A4)
        g_50D378 = 1;
}

void sub_45DFA0(Vehicle *vehicle)
{
    if (g_50D604 == 1 || g_50D2A8 != 1) {
        g_4F7210[vehicle->field_23E].done = 1;
        g_50D5F4++;
    }
}

/* NONMATCHING: one push scheduled later and ecx/edx swapped in the start grid offsets */
void sub_45DFE0(Vehicle *vehicle, int event)
{
    int size;

    vehicle->field_148 = 0;
    vehicle->field_98 = 0;
    vehicle->field_94 = 1;
    switch (event) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 14:
        sub_41D070(7, vehicle->field_23E, 0, 0x3C, &vehicle->field_F0);
        vehicle->field_24A = g_46DE58[vehicle->field_138];
        vehicle->field_92 = -50;
        break;
    case 4:
        if (g_50D2AC == 0 || vehicle->field_23E <= 0) {
            sub_42F7D0(vehicle);
            sub_42CF10(vehicle);
            sub_42E1E0(vehicle);
            vehicle->field_298 = 0;
            vehicle->field_290 = 65;
        }
        sub_41CDC0(1800);
        vehicle->field_24A = g_46DE58[vehicle->field_138];
        break;
    case 5:
    case 15:
        if (g_50D2AC == 0 || vehicle->field_23E <= 0) {
            sub_42F7D0(vehicle);
            sub_42CF10(vehicle);
            sub_42E1E0(vehicle);
            vehicle->field_298 = 0;
            vehicle->field_290 = 50;
        }
        vehicle->field_24A = g_46DE58[vehicle->field_138];
        break;
    case 7:
        vehicle->field_21C = g_50D52C;
        if (vehicle->field_138 == 26 || vehicle->field_138 == 12)
            size = vehicle->field_21C * 110 / 4096;
        else
            size = vehicle->field_21C * 75 / 4096;
        sub_408E80(vehicle->field_104, size, size);
        vehicle->field_104->field_6E = 0;
        vehicle->field_254 = 1;
        vehicle->field_28C = 1;
        sub_410AA0(vehicle, -1);
        if (g_50D2AC == 0) {
            int column = (vehicle->field_23E & 3) * 0x3000;
            int row = (s16)(vehicle->field_23E / 4) * 0x4000;

            vehicle->x += row + column;
            vehicle->y += row - column;
        }
        vehicle->field_F0 = vehicle->x >> 8;
        vehicle->field_F4 = vehicle->y >> 8;
        if (g_50D2A8 == 1
            || (g_473580->field_6D != 4 && vehicle->field_23E == 0)
            || (g_473580->field_6D == 4 && vehicle->field_23E == g_592DF8)) {
            g_50D380 = 1;
            sub_4577A0(&g_50D1C4, 0);
        }
        break;
    case 8:
        if (vehicle->field_138 == 26 || vehicle->field_138 == 12)
            size = vehicle->field_21C * 110 / 4096;
        else
            size = vehicle->field_21C * 75 / 4096;
        sub_408E80(vehicle->field_104, size, size);
        vehicle->field_254 = 0;
        sub_410AA0(vehicle, 0);
        sub_427430(vehicle);
        if (g_50D2A8 == 1
            || (g_473580->field_6D != 4 && vehicle->field_23E == 0)
            || (g_473580->field_6D == 4 && vehicle->field_23E == g_592DF8)) {
            g_50D380 = 0;
            sub_4577A0(&g_50D1C4, 0);
        }
        break;
    case 13:
        sub_41D070(7, vehicle->field_23E, 0, 0x3C, &vehicle->field_F0);
        vehicle->field_24A = g_46DE58[vehicle->field_138];
        break;
    }
    if (g_473580->field_6D == 4 && g_46E658) {
        Packet *packet = g_58FCD4;

        packet->field_4 = vehicle->field_23E;
        packet->field_6 = event;
        sub_43A3F0(14);
    }
}

void sub_45E370(int player)
{
    int *busy = &g_4F7210[player].busy;

    if (*busy) {
        *busy = 0;
        g_50D5F0--;
        if (g_50D5F0 == 0) {
            g_50D604 = 0;
            g_50D5F4 = 0;
        }
    }
}

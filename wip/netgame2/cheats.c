#include <stdio.h>
#include <string.h>
#include "netgame2.h"

void sub_422590(void)
{
    int i;

    if (g_46E61C > 0) {
        g_46E61C--;
        return;
    }
    if (g_46E614 == 0) {
        for (i = 0; i < g_473580->field_6A; i++) {
            if (g_4D12A0[i].field_38 == 0 && g_4D12A0[i].field_24 == 0x1000) {
                g_4D1500[g_46E618].field_0 = g_4D12A0[i].field_0;
                g_4D1500[g_46E618].field_4 = g_4D12A0[i].field_4;
                g_4D1500[g_46E618].field_8 = -26;
                g_4D1500[g_46E618].field_C = -14;
                g_4D1500[g_46E618].field_10 = 0;
                g_4D1500[g_46E618].field_11 = 0;
                g_46E618 = (g_46E618 + 1) % MAX_PARTICLES;
            }
        }
    }
    g_46E61C = 3;
    g_46E610 = (g_46E610 + 1) % 2;
    g_46E614 = (g_46E614 + 1) % 4;
    for (i = 0; i < MAX_PARTICLES; i++) {
        if (g_4D1500[i].field_11 != 0xFF) {
            g_4D1500[i].field_4 += (sub_409B00() & 1) * 0x100 + 0x200;
            g_4D1500[i].field_C += ((sub_409B00() & 3) + g_4D1500[i].field_10) / 8;
            g_4D1500[i].field_10++;
            if (g_46E610 == 0)
                g_4D1500[i].field_11++;
            if (g_4D1500[i].field_10 >= 16)
                g_4D1500[i].field_11 = 0xFF;
        }
    }
}

void sub_422700(void)
{
}

void sub_422710(int car, s16 value)
{
    Car *c = &g_4D12A0[car];

    c->field_46 = value;
    g_473580->slots[car].field_B = value;
}

void sub_422730(u8 which, char *src, u16 count, char *dst)
{
    char key[12];

    sub_422820(key, which);
    sub_4227B0(0, key, src, count, dst);
}

void sub_422770(u8 which, char *src, u16 count, char *dst)
{
    char key[12];

    sub_422820(key, which);
    sub_4227B0(1, key, src, count, dst);
}

/* NONMATCHING: register choice for the two indices and one compare operand order */
void sub_4227B0(u8 subtract, char *key, char *src, u16 count, char *dst)
{
    int i;
    int j;
    int n = count;
    int len = strlen(key);

    j = 0;
    for (i = 0; i < n; i++) {
        if (!subtract)
            dst[i] = src[i] + key[j];
        else
            dst[i] = src[i] - key[j];
        if (len - 1 < ++j)
            j = 0;
    }
}

void sub_422820(char *out, u8 which)
{
    char number[8];

    switch (which) {
    case 0:
        strcpy(out, "IAIN");
        break;
    case 1:
        strcpy(out, "PATRICK");
        break;
    case 2:
        strcpy(out, "SATRIANI");
        break;
    case 3:
        strcpy(out, "WHATEVER");
        break;
    case 4:
        strcpy(out, "SILLY");
        break;
    default:
        sprintf(number, "%d", which);
        sub_4227B0(0, number, "MICRO3", 6, out);
        break;
    }
}

#include <stdio.h>
#include <string.h>
#include "panels.h"

int sub_432020(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (strcmp(g_519188, g_470420[i].on) == 0) {
            (&g_473580->field_65)[g_470420[i].flag] = 1;
            g_5200CC = 1;
        } else if (strcmp(g_519188, g_470420[i].off) == 0) {
            (&g_473580->field_65)[g_470420[i].flag] = 0;
            g_5200CC = 1;
        }
        if (g_5200CC) {
            g_519197 = 0;
            g_519188[0] = 0;
            sub_41D3B0(11, 0);
            return 1;
        }
    }
    return 0;
}

void sub_432100(int selected)
{
    int i;
    s16 x;
    char buf[32];

    x = sub_458060(g_51919B);
    g_47045C = (g_47045C + 1) % 12;
    buf[1] = 0;
    for (i = 0; i < 40; i++) {
        buf[0] = g_474248[i];
        if (i == selected && g_47045C < 8)
            sub_40CCA0(&g_518BA0[i], x, -1000);
        else
            sub_40CCA0(&g_518BA0[i], x, 0);
        sub_44FD70(&g_518BA0[i], i == selected);
        sub_40CDA0(buf, &g_518BA0[i], 0xfb);
    }
    sprintf(buf, ">%s", g_519188);
    if (g_47045C < 8)
        sub_43C1B0(&g_5934E4[g_5940FC[2] + 63], 1, (sub_40CB40(g_51763C, buf) >> 1) + x - 111, 82);
    if (g_517690 == 0 && g_51919A == 2)
        sub_40CCA0(&g_517694, x, 0);
    sub_40CCA0(&g_519140, x, 0);
    sub_40CCA0(&g_519164, x, 0);
    sub_40CDA0("ENTER NEW NAME...", &g_519140, 0xfb);
    sub_40CDA0(buf, &g_519164, 0xfb);
    if (g_519197 == 0) {
        if (g_517690 == 14)
            sprintf(buf, ">%s", g_473580->field_7A);
        else
            sprintf(buf, ">%s", g_473580->players[g_473580->field_9C - 1].name);
        sub_40CDA0(buf, &g_519164, 0xfb);
    }
}

void sub_4322D0(void)
{
    if (g_517690 == 0) {
        g_51919A = 2;
        sub_458210(&g_51919B, TWEEN_SLOW_OUT, 6, 0, 0, -160, 1);
    } else {
        g_51919A = 2;
        sub_458210(&g_51919B, TWEEN_SLOW_OUT, 12, 0, 80, -160, 1);
    }
}

void sub_432320(Panel *panel, u8 brightness)
{
    panel->field_A = brightness;
    if (brightness < 0x80)
        panel->field_18 = 0x4c;
    else
        panel->field_18 = 0x12;
}

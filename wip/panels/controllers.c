#include <stdio.h>
#include <string.h>
#include "panels.h"

int sub_433860(void)
{
    s16 slide;
    int spin;
    u8 team, number;
    char buf[40];

    slide = sub_458060(g_517788);
    spin = sub_458060(g_51778A);
    team = g_517787 >> 1;
    number = g_517787 + 1;
    sub_40CCA0(&g_517694, slide, 0);
    sub_4323C0(&g_5176B8, 0, slide);
    g_5176F8.field_4 = g_5176F8.field_8 = g_5176F8.field_C = spin;
    g_5176F8.field_18 = 0;
    if (spin == 0x3000)
        g_5176F8.field_12 += 45;
    sub_4512F0(&g_5176F8);
    if (g_473580->field_6D == 2) {
        sprintf(buf, "%s PLAYER %d PRESS FIRE", g_473588[team], (g_517787 & 1) + 1);
    } else {
        switch (g_473580->field_6C) {
        case 3:
        case 4:
        case 10:
            strcpy(buf, "PRESS FIRE");
            break;
        case 9:
            sprintf(buf, "%s PRESS FIRE", g_473588[team]);
            break;
        default:
            sprintf(buf, "PLAYER %d PRESS FIRE", number);
            break;
        }
    }
    sub_4328F0(&g_5176B8, g_517786 == 2, 0x1800);
    sub_432560(buf, &g_5176B8, 1);
    sub_40CDA0("SELECT CONTROLLER", &g_517694, 1);
    return sub_4551E0();
}

void sub_433A10(int *x, int *y)
{
    *x = g_5191D4.x >> 8;
    *y = g_5191D4.y >> 8;
}

void sub_433A30(int x, int y)
{
    g_5191D4.x = x << 8;
    g_5191D4.targetX = x << 8;
    g_5191D4.y = y << 8;
    g_5191D4.targetY = y << 8;
    g_5191D4.speedY = 0;
    g_5191D4.speedX = 0;
    g_5191D4.accelY = 0;
    g_5191D4.accelX = 0;
    g_5191D4.steps = 0;
    g_5191D4.pending = 0;
}

void sub_433A70(int column, int row)
{
    sub_433A30((column - 15) * 0x5000, (row - 25) * 0x5000);
}

void sub_433A90(int minY, int maxY, int minX, int maxX)
{
    g_519204 = minY << 8;
    g_519208 = minX << 8;
    g_519210 = maxY << 8;
    g_51920C = maxX << 8;
}

void sub_433AC0(int column, int row)
{
        g_5191D4.targetX = g_519214[row * 30 + column].x << 8;
    g_5191D4.targetY = g_519214[row * 30 + column].y << 8;
    if (g_5191D4.x != g_5191D4.targetX || g_5191D4.y != g_5191D4.targetY) {
        g_5191D4.steps = 8;
        g_5191D4.pending = 1;
        g_5191D4.topX = (g_5191D4.targetX - g_5191D4.x) * 2 / 24 - g_5191D4.speedX / 3;
        g_5191D4.topY = (g_5191D4.targetY - g_5191D4.y) * 2 / 24 - g_5191D4.speedY / 3;
        g_5191D4.accelX = (g_5191D4.topX - g_5191D4.speedX) / 8;
        g_5191D4.accelY = (g_5191D4.topY - g_5191D4.speedY) / 8;
    }
}

/* NONMATCHING: the two bounds checks compare with the operands the other way round. */
void sub_433BB0(void)
{
    if (g_5191D4.steps == 0) {
        if (g_5191D4.pending) {
            g_5191D4.pending = 0;
            g_5191D4.steps = 16;
            g_5191D4.accelX = -(g_5191D4.topX / 16);
            g_5191D4.accelY = -(g_5191D4.topY / 16);
        } else {
            g_5191D4.speedY = 0;
            g_5191D4.speedX = 0;
            g_5191D4.accelY = 0;
            g_5191D4.accelX = 0;
        }
    }
    if (g_5191D4.steps > 0) {
        g_5191D4.speedX += g_5191D4.accelX;
        g_5191D4.speedY += g_5191D4.accelY;
        g_5191D4.x += g_5191D4.speedX;
        g_5191D4.y += g_5191D4.speedY;
        g_5191D4.steps--;
    }
    if (g_519210 < g_5191D4.y)
        g_5191D4.y = g_519210;
    if (g_519204 > g_5191D4.y)
        g_5191D4.y = g_519204;
}

int sub_433CA0(int refresh)
{
    int forced;

    if (g_50D2F4 == 0 &&
        (((g_473580->field_6C == 3 || g_473580->field_6C == 4) && g_473580->field_29A3 == 0 &&
          g_473580->field_29A2 == 0) ||
         g_473580->field_6C == 11 || g_473580->field_6C == 5 || g_473580->field_6C == 9 ||
         g_473580->field_6C == 7 ||
         (g_473580->field_6C == 8 && g_473580->field_6A <= 4 && g_473580->field_29A1 == 1 &&
          g_473580->field_29A2 == 0) ||
         (g_473580->field_6C == 8 && g_473580->field_6A > 4 && g_473580->field_29A1 == 0 &&
          g_473580->field_29A2 == 0)))
        forced = 1;
    else
        forced = 0;

    if (g_473580->field_6D != 4 || g_46E658 != 0) {
        if (refresh)
            sub_433E50();
        if (g_50D2F4)
            g_473580->field_72 = sub_404D20(g_470598[sub_409B00() % 10]);
        else if (g_473580->field_6C == 0 || g_473580->field_6C == 2 || g_473580->field_6C == 1 ||
                 g_473580->field_6C == 6 || g_473580->field_6C == 4)
            g_473580->field_72 = sub_45C8B0();
        else
            g_473580->field_72 = sub_433E20(g_519B1E, g_519B1F[g_519B1E]);
        if (g_473580->field_6C != 10)
            g_50D2B8 = g_46C5B0[g_473580->field_72];
    }
    if (!forced && g_51B610 == g_50D2B8 && g_473580->field_6C != 10)
        return 0;
    return 1;
}

/* NONMATCHING: the sum and the loop counter are in each other's registers. */
u8 sub_433E20(int group, int index)
{
    int i, sum;

    sum = 0;
    for (i = 0; i < group; i++)
        sum += g_519B2A[i];
    return sub_404D20(g_519B32[sum + index]);
}

/* NONMATCHING: the on-mask pointer is not kept in a register and the byte locals get
   different stack slots. */
void sub_433E50(void)
{
    u8 *on, *off;
    u8 mask[8];
    int i, j, bit, matching;
    int count = 0;
    int base;

    if (g_473580->field_6D == 4) {
        if (g_473580->field_6E == 1) {
            off = g_470590;
            on = g_470580;
        } else {
            off = g_470578;
            on = g_470570;
        }
    } else {
        switch (g_473580->field_6C) {
        case 3:
        case 4:
            off = g_470560;
            on = g_470558;
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            off = g_470578;
            on = g_470570;
            break;
        case 7:
            off = g_470588;
            on = g_470580;
            break;
        case 11:
            off = g_470568;
            on = g_470558;
            break;
        default:
            return;
        }
    }
    if (g_473580->field_67)
        on = g_470550;

    base = 0;
    for (i = 0; i < 8; i++) {
        mask[i] = on[i];
        g_519B2A[i] = 0;
        for (j = 0; j < g_473580->field_9C; j++)
            mask[i] |= g_473580->players[j].field_372[0x20 + i];
        switch (sub_4340F0()) {
        case 0:
            mask[i] &= g_470548[i];
            break;
        case 1:
            mask[i] &= ~g_470548[i];
            break;
        }
        if (i == 1) {
            s8 mode = g_473580->field_6C;

            if (mode == 7) {
                s8 players = g_473580->field_6A;

                matching = 0;
                for (j = 0; j < players; j++)
                    if (g_473580->field_76[j] == 5 || g_473580->field_76[j] == 17)
                        matching++;
                if (players > matching)
                    mask[1] &= 0xfb;
            }
            if (g_473580->field_66 && g_50D2AC == 0 && g_473580->field_6D != 0 && mode != 7)
                mask[1] &= 0x8f;
        }
        mask[i] &= ~off[i];
        for (bit = 0; bit < 8; bit++) {
            if (mask[i] & (1 << bit)) {
                g_519B32[count++] = bit + base + 1;
                g_519B2A[i]++;
            }
        }
        if (g_519B1F[i] >= g_519B2A[i])
            g_519B1F[i] = g_519B2A[i] - 1;
        base += 10;
    }
    g_519B1E = sub_434160(g_519B1E);
    g_473580->field_72 = sub_433E20(g_519B1E, g_519B1F[g_519B1E]);
    if ((g_473580->field_6C == 6 || g_473580->field_6C == 4) && g_473580->field_2974 == 6 &&
        g_51B618) {
        sub_434190(count);
        g_51B618 = 0;
    }
}

int sub_4340F0(void)
{
    int result = 2;
    int i;

    switch (g_473580->field_6C) {
    case 7:
    case 11:
        for (i = 0; i < g_473580->field_6A; i++) {
            if (g_473580->field_76[i] != 5 && g_473580->field_76[i] != 17) {
                if (g_473580->field_76[i] == 6 || g_473580->field_76[i] == 10)
                    result = 0;
                else
                    result = 1;
                break;
            }
        }
        break;
    }
    return result;
}

int sub_434160(int group)
{
    while (g_519B2A[group] == 0)
        group = (group + 1) % 8;
    return group;
}

/* NONMATCHING: base and index swapped in two address operands. */
void sub_434190(int count)
{
    u8 i;
    int used;
    u8 track, j;

    for (i = 0; i < 5; i++) {
        do {
            used = 0;
            g_473580->field_2978[i] = g_519B32[sub_409B00() % count];
            track = g_473580->field_2978[i];
            if (track == 15)
                used = 1;
            if (g_473580->field_6D == 4 && g_473580->field_6E == 1 && track == 13)
                used = 1;
            for (j = 0; j < i; j++)
                if (g_473580->field_2978[j] == track)
                    used = 1;
        } while (used);
    }
}

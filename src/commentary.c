#include "commentary.h"

/* FUNCTION: 0x00458430 */
void sub_458430(int phrase)
{
    char text[100];
    int frames;

    sub_45d000(&g_543ad4[phrase]);
    frames = g_543ad4[phrase].lastFrame - g_543ad4[phrase].firstFrame;
    sprintf(text, "playing phrase - %d\n", phrase);
    g_543ad0 = frames * 5;
}

/* FUNCTION: 0x004585e0 */
void sub_4585e0(Car *car)
{
    switch (g_543ace) {
    case 1:
        sub_459020(car);
        break;
    case 2:
        sub_459ad0(car);
        break;
    case 3:
        sub_45a430(car);
        break;
    case 4:
        sub_45ac10(car);
        break;
    case 5:
        sub_45b640(car);
        break;
    }
    g_4732c0++;
}

/* FUNCTION: 0x00458650 */
void sub_458650(s16 rule)
{
    u8 i;

    for (i = 0; i < g_4732b8; i++) {
        if (g_543a50[i] == rule) {
            break;
        }
    }
    if (i == g_4732b8) {
        g_543a50[g_4732b8++] = rule;
    }
}

/* FUNCTION: 0x004586a0 */
void sub_4586a0(u16 rule)
{
    u8 i;

    for (i = 0; i < g_4732bc; i++) {
        if (g_543a10[i] == rule) {
            break;
        }
    }
    if (i == g_4732bc) {
        g_543a10[g_4732bc++] = rule;
    }
}

/* FUNCTION: 0x00458700 */
void sub_458700(void)
{
    u8 i;
    u8 j;

    for (i = 0; i < g_4732b8; i++) {
        for (j = 0; j < g_4732b4; j++) {
            if (g_543a90[j] == g_543a50[i]) {
                break;
            }
        }
        if (j == g_4732b4) {
            g_543a90[g_4732b4++] = g_543a50[i];
        }
    }
    for (i = 0; i < g_4732bc; i++) {
        for (j = 0; j < g_4732b4; j++) {
            if (g_543a90[j] == g_543a10[i]) {
                break;
            }
        }
        if (g_4732b4 > j) {
            g_4732b4--;
        }
        for (; j < g_4732b4; j++) {
            g_543a90[j] = g_543a90[j + 1];
        }
    }
    g_4732b8 = 0;
    g_4732bc = 0;
}

/* FUNCTION: 0x00458820 */
u8 sub_458820(s16 rule, Car *car)
{
    u8 fired = 0;

    if (rule == 1) {
        car->unk30 = 332;
        sub_458650(32);
        fired = 1;
        g_50d620 = 1;
    }
    if (rule == 32 && (sub_45d050() || ((car->unk2C & 0x10) && g_4732c0 > 50))) {
        g_543acf = 0;
        sub_458430(0);
        fired = 1;
        sub_458650(2);
        g_4732c0 = 0;
    }
    if (rule == 2 && g_4732c0 > g_543ad0 + 40) {
        sub_458430(1);
        fired = 1;
        sub_458650(33);
        g_4732c0 = 0;
    }
    if (rule == 3 && (car->unk2C & 0x3)) {
        sub_4586a0(4);
        fired = 1;
        sub_4586a0(25);
        sub_458650(5);
        g_4732e0 = 0;
    }
    if (rule == 4 && g_4732c0 > g_543ad0 + 135) {
        sub_458430(2);
        fired = 1;
        sub_458650(25);
        g_4732c0 = 0;
    }
    if (rule == 5 && g_4732c0 > g_543ad0 + 85) {
        sub_458430(3);
        fired = 1;
        sub_458650(34);
        g_4732c0 = 0;
    }
    if (rule == 6 && g_4732c0 > g_543ad0 + 35 && (car->unk2C & 0x10)) {
        sub_458430(7);
        sub_458650(20);
        sub_458650(9);
        sub_4586a0(30);
        fired = 1;
        g_4732c0 = 0;
        g_4732e0 = 0;
    }
    if (rule == 7 && g_4732c0 > g_543ad0 + 135) {
        sub_458430((u8)(sub_409b00() % 3 + 4));
        fired = 1;
        sub_458650(30);
        g_4732c0 = 0;
    }
    if (rule == 8 && g_4732c0 > g_543ad0 + 95 && !(car->unk2C & 0x10)) {
        sub_458430(8);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 9 && g_4732c0 > g_543ad0 + 85 && (car->unk2C & 0x10)) {
        sub_458430(9);
        fired = 1;
        sub_458650(10);
        g_4732c0 = 0;
    }
    if (rule == 10 && g_4732c0 > g_543ad0 + 65 && (car->unk2C & 0x10)) {
        sub_458430(10);
        fired = 1;
        sub_458650(35);
        g_4732c0 = 0;
    }
    if (rule == 11) {
        sub_458430(13);
        fired = 1;
        sub_458650(13);
        sub_458650(14);
        g_4732c0 = 0;
        g_4732e0 = 0;
    }
    if (rule == 12 && g_4732c0 > g_543ad0 + 95 && car->unk18 > -1) {
        sub_458430((u8)(sub_409b00() % 2 + 11));
        sub_458650(31);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 13 && g_4732c0 > g_543ad0 + 35 && car->unk18 < 0) {
        sub_458430(14);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 14 && g_4732c0 > g_543ad0 + 95) {
        sub_458430(15);
        fired = 1;
        sub_458650(36);
        g_4732c0 = 0;
    }
    if (rule == 15 && g_4732c0 > g_543ad0 && (car->unk2C & 0x80)) {
        sub_458430(18);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 16 && g_4732c0 > g_543ad0 + 95) {
        sub_458430((u8)(sub_409b00() % 2 + 16));
        sub_458650(25);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 17 && g_4732c0 > g_543ad0 + 135) {
        sub_458430(19);
        fired = 1;
        sub_458650(18);
        g_4732e0 = 3;
        g_4732c0 = 0;
        g_51b794 = 1;
    }
    if (rule == 18 && g_4732c0 > g_543ad0 + 1500) {
        sub_458430(20);
        fired = 1;
        sub_458650(19);
        g_4732c0 = 0;
    }
    if (rule == 19 && g_4732c0 > g_543ad0 + 55) {
        g_4732e0 = 0;
        fired = 1;
        sub_4112e0();
    }
    if (rule == 20 && (car->unk2C & 0x3)) {
        sub_4586a0(9);
        fired = 1;
        sub_458650(10);
    }
    if (rule == 21 && (car->unk2C & 0x10)) {
        sub_4586a0(7);
        sub_4586a0(25);
        sub_458650(6);
        sub_458650(8);
        fired = 1;
        g_4732e0 = 0;
    }
    if (rule == 22 && (car->unk2C & 0x80)) {
        sub_4586a0(16);
        sub_4586a0(25);
        sub_458650(27);
        sub_458650(17);
        fired = 1;
        g_4732e0 = 0;
    }
    if (rule == 23 && (car->unk2C & 0x40)) {
        sub_458650(19);
        fired = 1;
        sub_4586a0(25);
        sub_4586a0(16);
        g_4732e0 = 0;
    }
    if (rule == 24 && (car->unk2C & 0x20)) {
        sub_458650(11);
        sub_4586a0(25);
        sub_4586a0(31);
        sub_4586a0(12);
        sub_4586a0(8);
        fired = 1;
        g_4732e0 = 0;
    }
    if (rule == 25 && g_4732c0 > g_543ad0 + 200) {
        sub_458430((u8)(sub_409b00() % 3 + 25));
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 27 && g_4732c0 > 10) {
        sub_458430(24);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 30 && g_4732c0 > g_543ad0 + 135) {
        sub_458430((u8)(sub_409b00() % 3 + 5));
        sub_458650(25);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 31 && g_4732c0 > g_543ad0 + 135) {
        sub_458430((u8)(sub_409b00() % 2 + 11));
        sub_458650(25);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 33 && g_4732c0 > g_543ad0 + 35) {
        car->unk30 = 335;
        g_4732e0 = 7;
        sub_458650(3);
        fired = 1;
        sub_458650(4);
    }
    if (rule == 34 && g_4732c0 > g_543ad0 + 35) {
        car->unk30 = 351;
        g_4732e0 = 6;
        sub_458650(21);
        fired = 1;
        sub_458650(7);
    }
    if (rule == 35 && g_4732c0 > g_543ad0 + 35) {
        g_4732e0 = 4;
        car->unk30 = 383;
        sub_458650(24);
        sub_458650(12);
        sub_4586a0(8);
        fired = 1;
    }
    if (rule == 36 && g_4732c0 > g_543ad0 + 35) {
        car->unk30 = 0xffff;
        g_4732e0 = 5;
        sub_458650(22);
        fired = 1;
        sub_458650(16);
    }
    return fired;
}

/* FUNCTION: 0x00459020 */
void sub_459020(Car *car)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; i < g_4732b4; i++) {
        if (sub_458820(g_543a90[i], car)) {
            sub_4586a0(g_543a90[i]);
        }
    }
    if (i == 0) {
        printf("\n no rules in firing set \n");
    }
    sub_458700();
}

/* FUNCTION: 0x00459ad0 */
void sub_459ad0(Car *car)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; i < g_4732b4; i++) {
        if (sub_4590a0(g_543a90[i], car)) {
            sub_4586a0(g_543a90[i]);
        }
    }
    sub_458700();
}

/* FUNCTION: 0x0045a430 */
void sub_45a430(Car *car)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; i < g_4732b4; i++) {
        if (sub_459b40(g_543a90[i], car)) {
            sub_4586a0(g_543a90[i]);
        }
    }
    sub_458700();
}

/* FUNCTION: 0x0045ac10 */
void sub_45ac10(Car *car)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; i < g_4732b4; i++) {
        if (sub_45a4a0(g_543a90[i], car)) {
            sub_4586a0(g_543a90[i]);
        }
    }
    sub_458700();
}

/* FUNCTION: 0x0045b640 */
void sub_45b640(Car *car)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; g_543a90[i] != 0 && i < g_4732b4; i++) {
        if (sub_45ac80(g_543a90[i], car)) {
            sub_4586a0(g_543a90[i]);
        }
    }
    sub_458700();
}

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

/* FUNCTION: 0x004590a0 */
u8 sub_4590a0(s16 rule, Car *car)
{
    u8 fired = 0;

    if (rule == 1 && (sub_45d050() || ((car->unk2C & 0x10) && g_4732c0 > 10))) {
        g_543acf = 0;
        sub_458650(3);
        sub_458650(4);
        sub_458650(5);
        sub_458650(6);
        sub_458650(11);
        sub_458650(16);
        sub_458650(18);
        sub_458650(24);
        sub_458650(26);
        sub_458650(27);
        sub_458650(28);
        fired = 1;
        g_50d61c = 1;
        g_50d620 = 1;
        car->unk30 = 0xffff;
    }
    if (rule == 2 && car->unk28) {
        if (g_4732c0 > g_543ad0 + 35) {
            g_4732c4 = 0;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        sub_458650(6);
        sub_458650(10);
        sub_4586a0(5);
        sub_4586a0(11);
        fired = 1;
    }
    if (rule == 3 && car->unk0 == 0x33 && car->unk1E < 0) {
        if (g_4732c0 > g_543ad0 + 35) {
            g_4732c4 = 6;
            sub_458430(g_4732c4);
            fired = 1;
            sub_458650(13);
            g_4732c0 = 0;
        } else {
            fired = 0;
        }
        if (!g_4732cc) {
            g_4732cc = 1;
        }
        sub_458650(7);
        sub_4586a0(5);
        sub_4586a0(11);
        sub_4586a0(24);
        sub_4586a0(10);
    }
    if (rule == 4) {
        int angle = (0x800 - car->unk14) % 0x1000;

        if (g_4732c0 > g_543ad0 + 35 && car->unk0 != 0x32 && sub_4295b0(angle) * car->unk18 / 0x1000 > 850) {
            g_4732c4 = 13;
            sub_458430(g_4732c4);
            fired = 1;
            g_4732c0 = 0;
        }
    }
    if (rule == 5 && g_4732c0 > g_543ad0 + 35 && car->unk0 == 0x32 && g_4732c8 && g_50d628 > 1200) {
        if (g_4732d0) {
            g_4732c4 = sub_409b00() % 2 + 15;
        } else {
            g_4732c4 = 14;
        }
        sub_458430(g_4732c4);
        g_4732d0 = 1;
        car->unk34->unk158 = 1;
        fired = 1;
        car->unk30 = 332;
        sub_458650(8);
        sub_4586a0(24);
        g_4732c0 = 0;
        g_4732c8 = 0;
    }
    if (rule == 6 && car->unk28) {
        if (g_4732c0 > g_543ad0 + 35) {
            g_4732c4 = sub_409b00() % 5 + 1;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        sub_458650(10);
        sub_4586a0(5);
        sub_4586a0(11);
        fired = 0;
    }
    if (rule == 7 && g_4732c0 > g_543ad0 + 35 && car->unk0 == 0x32 && g_4732cc) {
        g_4732c4 = sub_409b00() % 3 + 18;
        car->unk34->unk158 = 1;
        fired = 1;
        car->unk30 = 332;
        sub_458430(g_4732c4);
        sub_458650(8);
        sub_4586a0(24);
        g_4732c8 = 0;
        g_4732c0 = 0;
    }
    if (rule == 8 && g_4732c0 > g_543ad0 + 35) {
        sub_4112c0();
        car->unk34->unk158 = 0;
        car->unk30 = 0xffff;
        sub_41f170();
        g_50d620 = 1;
        g_50d61c = 1;
        if (g_4732d0) {
            g_543acc = sub_41d140(0, 54, 0, 0, 128, 0);
            sub_458650(29);
        }
        sub_458650(3);
        sub_458650(4);
        sub_458650(5);
        sub_458650(18);
        sub_458650(11);
        sub_458650(24);
        sub_458650(27);
        sub_458650(28);
        sub_4586a0(7);
        sub_4586a0(10);
        sub_4586a0(19);
        sub_4586a0(20);
        sub_4586a0(21);
        sub_4586a0(22);
        sub_4586a0(23);
        fired = 1;
        g_4732c8 = 0;
        g_4732cc = 0;
    }
    if (rule == 9 && g_4732c0 > g_543ad0 + 35 && car->unk0 == 0x33 && car->unk1E < 0) {
        g_4732c4 = 7;
        sub_458430(g_4732c4);
        fired = 1;
        car->unk34->unk158 = 1;
        car->unk30 = 332;
        sub_458650(8);
        g_4732c8 = 0;
        g_4732c0 = 0;
    }
    if (rule == 10 && g_4732c0 > g_543ad0 + 35 && car->unk0 == 0x32 && g_4732c8) {
        g_4732c4 = sub_409b00() % 3 + 21;
        sub_458430(g_4732c4);
        car->unk34->unk158 = 1;
        fired = 1;
        car->unk30 = 332;
        sub_458650(8);
        sub_4586a0(24);
        g_4732c8 = 0;
        g_4732c0 = 0;
    }
    if (rule == 11 && g_4732c0 > g_543ad0 + 35 && car->unk0 == 0x32 && g_4732c8 && g_50d628 < 1201) {
        g_4732c4 = 17;
        sub_458430(g_4732c4);
        fired = 1;
        car->unk34->unk158 = 1;
        car->unk30 = 332;
        sub_458650(12);
        sub_4586a0(24);
        g_4732c8 = 0;
        g_4732c0 = 0;
        g_51b794 = 1;
    }
    if (rule == 12 && g_4732c0 > g_543ad0 + 45) {
        sub_458650(8);
        fired = 1;
        sub_4112e0();
    }
    if (rule == 13 && car->unk0 != 0x33) {
        sub_458650(9);
        fired = 1;
    }
    if (rule == 16 && car->unk0 == 0x35) {
        sub_458650(25);
        fired = 1;
        sub_458650(17);
    }
    if (rule == 17 && car->unk0 != 0x35) {
        sub_458650(16);
        fired = 1;
        sub_4586a0(25);
    }
    if (rule == 18 && car->unk0 + g_4732cc == 0x36 && car->unk18 > 0) {
        sub_458650(19);
        fired = 1;
    }
    if (rule == 19 && car->unk0 + g_4732cc == 0x37 && car->unk18 > 0) {
        sub_458650(20);
        fired = 1;
        g_4732cc += 2;
    }
    if (rule == 20 && car->unk0 + g_4732cc == 0x38 && car->unk18 > 0) {
        sub_458650(21);
        fired = 1;
    }
    if (rule == 21 && car->unk0 + g_4732cc == 0x39 && car->unk18 > 0) {
        sub_458650(22);
        fired = 1;
        g_4732cc += 2;
    }
    if (rule == 22 && car->unk0 + g_4732cc == 0x3a && car->unk18 > 0) {
        sub_458650(23);
        fired = 1;
    }
    if (rule == 23 && car->unk0 + g_4732cc == 0x3b && car->unk18 > 0) {
        fired = 1;
        g_4732c8 = 1;
    }
    if (rule == 24 && g_4732c0 > 20 && car->unk0 == 0x32 && !g_4732c8) {
        g_4732c4 = sub_409b00() % 4 + 9;
        sub_458430(g_4732c4);
        sub_458650(8);
        car->unk34->unk158 = 1;
        fired = 1;
        car->unk30 = 332;
        g_4732c0 = 0;
    }
    if (rule == 25 && g_4732c0 > g_543ad0 + 200) {
        g_4732c4 = sub_409b00() % 4 + 24;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 26 && g_4732c0 > g_543ad0 + 100 && car->unk0 == 0x37 && car->unk1E < -10 && car->unk18 > 10) {
        g_4732c4 = sub_409b00() % 4 + 28;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 27 && car->unk0 == 0x32) {
        g_50d61c = 0;
        g_50d620 = 0;
        car->unk34->unk158 = 1;
        fired = 1;
        car->unk30 = 332;
        sub_41d350(g_543acc, 0);
        sub_4586a0(29);
    }
    if (rule == 28 && car->unk0 == 0x43) {
        if (g_4732c0 > g_543ad0) {
            g_4732c4 = sub_409b00() % 3 + 10;
            sub_458430(g_4732c4);
            sub_458650(8);
            fired = 1;
        } else {
            fired = 0;
        }
        sub_41d350(g_543acc, 0);
        g_50d61c = 0;
        g_50d620 = 0;
        car->unk34->unk158 = 1;
        car->unk30 = 332;
    }
    if (rule == 29 && g_50d628 > 1200) {
        sub_41d070(50, 0, 0, 128, 0);
        fired = 1;
        sub_41d350(g_543acc, 0);
    }
    if (rule == 30 && g_4732c0 > g_543ad0 + 15) {
        fired = 1;
        g_4732cc = 1;
        sub_458650(7);
    }
    return fired;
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

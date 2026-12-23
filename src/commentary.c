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

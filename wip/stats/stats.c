/* Time trial and test drive statistics screen. */
#include <string.h>
/* frontend.h has these two prototypes wrong; stats.h declares them again. */
#define sub_4323F0 sub_4323F0_unused
#define sub_40CD30 sub_40CD30_unused
#include "frontend.h"
#undef sub_4323F0
#undef sub_40CD30
#include "stats.h"

void sub_4323F0(Panel *panel, void *font, s16 x, s16 y, s16 width, s16 height);
void sub_40CD30(TextBox *box, void *font, u8 alignX, u8 alignY, s16 x, s16 y, s16 width, s16 height);

void sub_42C070(void)
{
    int i;

    sub_43C700(160, 120);
    sub_4557C0(5, 3);
    sub_40CD30(&g_517694, &g_517650, 0, 1, -18, -56, 64, 16);
    sub_40CD30(&g_5176B8, &g_517650, 0, 1, 71, -56, 64, 16);
    sub_40CD30(&g_5176DC, &g_51763C, 2, 0, -160, -70, 304, 12);
    sub_4323F0(&g_5178B0, &g_51763C, 60, 88, 24, 24);
    sub_4323F0(&g_5178F0, &g_51763C, 96, 88, 40, 24);
    sub_4323F0(&g_517930, &g_51763C, 132, 88, 24, 24);
    for (i = 0; i < 4; i++) {
        sub_40CD30(&g_517700[i][0], &g_51763C, 0, 1, -155, i * 28 - 36, 128, 24);
        sub_40CD30(&g_517700[i][1], &g_51763C, 0, 1, -18, i * 28 - 36, 64, 24);
        sub_40CD30(&g_517700[i][2], &g_51763C, 0, 1, 71, i * 28 - 36, 64, 24);
        sub_458210(&g_517973[i], 2, 12, i * 4, 320, 0, 1);
    }
    g_517970 = 0;
    g_517971 = 0;
    sub_458210(&g_517972, 2, 12, 0, 320, 0, 1);
    sub_41D3B0(9, 0);
    if (g_520084 == 1 || g_520084 == 3)
        sub_455190("TEST DRIVE\nSTATS", 0x23, 0);
    else
        sub_455190("TIME TRIAL\nSTATS", 0x24, 0);
}

/* NONMATCHING: the original compares al without reusing it for the switch below, and reloads g_517971
   into al before subtracting 4. */
int sub_42C230(void)
{
    u16 buttons;
    int i;

    buttons = sub_409BB0(sub_450EB0(), 5);
    sub_42C620();
    if ((buttons & 0x80) && (g_517970 == 2 || g_517970 == 4 || g_517970 == 3)) {
        sub_44FFB0();
        g_517970 = 1;
        sub_458210(&g_517972, 3, 12, 0, 0, 320, 1);
        sub_4557C0(6, 3);
        sub_41D3B0(10, 0);
        for (i = 0; i < 4; i++)
            sub_458210(&g_517973[i], 3, 12, i * 4, 0, 320, 1);
        return 0;
    }
    switch (g_517970) {
    case 0:
        if (!sub_458010(g_517972))
            g_517970 = 3;
        break;
    case 1:
        if (!sub_458010(g_517973[3])) {
            if (g_5191CC == 0 && (g_520084 == 2 || g_520084 == 3)) {
                g_517690 = 6;
                sub_44FDE0(6);
                return 0;
            }
            return 1;
        }
        break;
    case 2:
        if (buttons & 2) {
            sub_41D3B0(0, 0);
            g_517970 = 3;
        }
        if (buttons & 0x140) {
            sub_41D3B0(6, 0);
            sub_41D3B0(10, 0);
            g_517970 = 5;
            for (i = 0; i < 4; i++)
                sub_458210(&g_517973[i], 3, 12, i * 4, 0, 320, 1);
        }
        break;
    case 3:
        if (buttons & 1) {
            sub_41D3B0(0, 0);
            g_517970 = 2;
        }
        if (buttons & 2) {
            sub_41D3B0(0, 0);
            g_517970 = 4;
        }
        if (buttons & 0x140) {
            sub_41D3B0(6, 0);
            g_517970 = 1;
            sub_458210(&g_517972, 3, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
            for (i = 0; i < 4; i++)
                sub_458210(&g_517973[i], 3, 12, i * 4, 0, 320, 1);
        }
        break;
    case 4:
        if (buttons & 1) {
            sub_41D3B0(0, 0);
            g_517970 = 3;
        }
        if (buttons & 0x140) {
            sub_41D3B0(6, 0);
            sub_41D3B0(10, 0);
            g_517970 = 7;
            for (i = 0; i < 4; i++)
                sub_458210(&g_517973[i], 3, 12, i * 4, 0, -320, 1);
        }
        break;
    case 5:
        if (!sub_458010(g_517973[3])) {
            sub_41D3B0(9, 0);
            g_517970 = 6;
            g_517971 = g_517971 - 4;
            if (g_517971 < 0)
                g_517971 = 40;
            for (i = 0; i < 4; i++)
                sub_458210(&g_517973[i], 2, 12, i * 4, -320, 0, 1);
        }
        break;
    case 6:
        if (!sub_458010(g_517973[3]))
            g_517970 = 2;
        break;
    case 7:
        if (!sub_458010(g_517973[3])) {
            sub_41D3B0(9, 0);
            g_517970 = 8;
            g_517971 += 4;
            if (g_517971 > 40)
                g_517971 = 0;
            for (i = 0; i < 4; i++)
                sub_458210(&g_517973[i], 2, 12, i * 4, 320, 0, 1);
        }
        break;
    case 8:
        if (!sub_458010(g_517973[3]))
            g_517970 = 4;
        break;
    }
    return 0;
}

/* NONMATCHING: the first loop has the box pointer and the counter in each other's registers (16 bytes). */
void sub_42C620(void)
{
    s16 offset;
    int i;
    int track;
    char first[32];
    char second[32];

    offset = sub_458060(g_517972);
    sub_4323C0(&g_5178B0, 0, offset);
    sub_4323C0(&g_5178F0, 0, offset);
    sub_4323C0(&g_517930, 0, offset);
    sub_40CCA0(&g_517694, offset, 0);
    sub_40CCA0(&g_5176B8, offset, 0);
    sub_40CCA0(&g_5176DC, offset, 0);
    for (i = 0; i < 4; i++) {
        offset = sub_458060(g_517973[i]);
        sub_40CCA0(&g_517700[i][0], offset, 0);
        sub_40CCA0(&g_517700[i][1], offset, 0);
        sub_40CCA0(&g_517700[i][2], offset, 0);
    }
    sub_4328F0(&g_5178B0, g_517970 == 2, 0x1800);
    sub_4328F0(&g_5178F0, g_517970 == 3, 0x1800);
    sub_4328F0(&g_517930, g_517970 == 4, 0x1800);
    sub_432560("<", &g_5178B0, 1);
    sub_432560("OK", &g_5178F0, 1);
    sub_432560(">", &g_517930, 1);
    sub_4551E0();
    sub_40CDA0("1 LAP", &g_517694, 1);
    sub_40CDA0("3 LAPS", &g_5176B8, 1);
    for (i = 0; i < 4; i++) {
        track = g_517971 + i;
        if (track < 43) {
            sub_43CBD0(g_46C5E0[track].name, first);
            sub_40CDA0(first, &g_517700[i][0], 1);
            switch (g_520084) {
            case 0:
                sub_42CB40(&g_records[track][0], first);
                sub_42CB40(&g_records[track][1], second);
                break;
            case 1:
                sub_42CB40(&g_records[track][2], first);
                sub_42CB40(&g_records[track][3], second);
                break;
            case 2:
                sub_40CDA0(g_473580->players[g_473580->slots[g_5191A0].field_A].name, &g_5176DC, 1);
                sub_42CA20(g_473580->players[g_473580->slots[g_5191A0].field_A].field_C[track], track, 1, 0,
                           g_473580->players[g_473580->slots[g_5191A0].field_A].field_C[track], first);
                sub_42CA20(g_473580->players[g_473580->slots[g_5191A0].field_A].field_B8[track], track, 3, 0,
                           g_473580->players[g_473580->slots[g_5191A0].field_A].field_B8[track], second);
                break;
            case 3:
                sub_40CDA0(g_473580->players[g_473580->slots[g_5191A0].field_A].name, &g_5176DC, 1);
                sub_42CA20(g_473580->players[g_473580->slots[g_5191A0].field_A].field_164[track], track, 1, 1,
                           g_473580->players[g_473580->slots[g_5191A0].field_A].field_312[track], first);
                sub_42CA20(g_473580->players[g_473580->slots[g_5191A0].field_A].field_210[track], track, 3, 1,
                           g_473580->players[g_473580->slots[g_5191A0].field_A].field_33D[track], second);
                break;
            }
            sub_40CDA0(first, &g_517700[i][1], 1);
            sub_40CDA0(second, &g_517700[i][2], 1);
        }
    }
}

void sub_42CA20(int time, u8 track, u8 laps, int testDrive, u8 value, char *out)
{
    u8 trackBits = track & 0x3F;
    u8 lapsBit = laps == 3;
    u8 driveBit = testDrive & 1;
    u8 code[4];
    u8 scrambled[4];
    char text[16];

    sub_43CBF0(time, out);
    if (time != NO_TIME) {
        *(u16 *)code = time;
        code[2] = (trackBits * 2 | lapsBit) * 2 | driveBit;
        code[3] = value;
        sub_422730(0, code, 4, scrambled);
        sub_452800(scrambled, 4, text);
        strcat(out, "\n(");
        strcat(out, text);
        strcat(out, ")");
    }
}

void sub_42CB40(Record *record, char *out)
{
    sub_43CBF0(record->time, out);
    if (record->time != NO_TIME) {
        strcat(out, "\n(");
        strcat(out, record->name);
        strcat(out, ")");
    }
}

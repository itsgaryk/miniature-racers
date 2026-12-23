/* Race results: the record box, the line-up of winners and the knockout table. */
#include <stdio.h>
#include <string.h>
/* frontend.h has this prototype with wider arguments; declared again below. */
#define sub_40CBE0 sub_40CBE0_unused
#include "frontend.h"
#undef sub_40CBE0
#include "stats.h"
#include "powerups.h"
#include "results.h"

void sub_40CBE0(TextBox *box, u8 r, u8 g, u8 b, int field_18, s16 scale);

/* NONMATCHING: the original adds the tween value to angle.y instead of storing it (1 byte). */
void sub_4363A0(int unused, int time, int *record)
{
    s16 offset;
    SVec angle;
    char *name;

    offset = sub_458060(g_51A848);
    angle.x = 0;
    angle.y = 0;
    angle.z = 0;
    angle.pad = 0;
    angle.y += sub_458060(g_519E81);
    g_470620.x = sub_458060(g_519E80) * 4 + 0xC0;
    g_470620.y = 0x40;
    sub_41C850(g_519E7C, &g_470620, &angle);
    sub_448F80(0x140, 0xF0);
    sub_41C710(&g_4CDCB0[g_519E7C], &g_519B78);
    if (g_470620.x <= 0xC8) {
        sub_43C700(0xB0, 0x54);
        sub_43CBF0(*record, g_519C36);
        if (*record == NO_TIME) {
            if (sub_414CA0())
                sub_40CDA0("NO RECORD TIME", &g_519E84, 0);
        } else {
            if (g_473580->field_6D == 0) {
                switch (g_473580->field_6C) {
                case 2:
                    name = "TARGET TIME:";
                    break;
                case 11:
                    if (g_473580->field_6B == 1)
                        name = g_records[g_473580->field_72][2].name;
                    else
                        name = g_records[g_473580->field_72][3].name;
                    break;
                default:
                    if (g_473580->field_6B == 1)
                        name = g_records[g_473580->field_72][0].name;
                    else
                        name = g_records[g_473580->field_72][1].name;
                    break;
                }
            } else
                name = g_47BDA4;
            sub_40CDA0(name, &g_519E84, 0);
            if (!g_473580->field_29A3 || *record < time || sub_414CA0())
                sub_40CDA0(g_519C36, &g_519EA8, 0);
        }
    }
    sub_43C700(0xA0, 0x78);
    sub_40CCA0(&g_519EF0, -offset, 0);
    sub_40CCA0(&g_519ECC, 0, offset);
    if (g_473580->field_29A2 > 0 || g_473580->field_29A3) {
        if (g_473580->field_29A3) {
            if (*record >= time && time < NO_TIME) {
                if (sub_414CA0())
                    sub_40CDA0("A NEW RECORD", &g_519ECC, 0xFB);
                g_47BDA4 = sub_4097E0(0);
                *record = time;
            } else {
                sub_40CDA0("BAD LUCK!", &g_519ECC, 0xFB);
                if (sub_414CA0()) {
                    sub_43CBF0(time, (char *)g_519BD2);
                    sub_40CDA0((char *)g_519BD2, &g_519EF0, 0xFB);
                }
            }
        }
    }
}

/* NONMATCHING: the original keeps the second object index in ebx (register use only). */
void sub_436670(void)
{
    int x = sub_458060(g_519F20);
    int y = sub_458060(g_519F21);
    SVec angle = { 0 };
    SVec pos = { 0, 0, 600 };

    sub_40CCA0(&g_519C50, y, 0);
    sub_40CDA0(sub_4097E0(g_519F22 * 2), &g_519C50, 0xFB);
    if (g_51A854 == 8 && sub_414CA0())
        sub_40CDA0("PRESS\nFIRE", &g_519EA0[0], 0xFB);
    sub_448F80(g_4734D8 / 2, g_4734DC / 2);
    angle.x = sub_458060(g_519F14);
    angle.y = sub_458060(g_519F15);
    angle.z = sub_458060(g_519F16);
    pos.x = sub_458060(g_519F17) << 2;
    pos.y = sub_458060(g_519F18) * 4 + 40;
    sub_41C850(g_519F0C, &pos, &angle);
    sub_41C710(&g_4CDCB0[g_519F0C], &g_519B78);
    angle.x = sub_458060(g_519F1A);
    angle.y = sub_458060(g_519F1B);
    angle.z = sub_458060(g_519F1C);
    pos.x = sub_458060(g_519F1D) << 2;
    pos.y = sub_458060(g_519F1E) * 4 + 40;
    sub_41C850(g_519F10, &pos, &angle);
    sub_41C710(&g_4CDCB0[g_519F10], &g_519B78);
}

int sub_436850(Winner *winner)
{
    int shrunk = (0x1000 - winner->scale) * 4 / 3;
    s16 shiftX = shrunk * 5 / 4096;
    s16 shiftY = shrunk * 15 / 4096;
    int shown = winner < &g_519F24[g_50D2B0];
    int done = 0;
    SVec pos = { 0, 0, 0, 0 };
    Model3D *body;

    if (g_473580->field_6C != 9) {
        sub_43C3B0(&g_470628, 1, winner->x, winner->y);
        sub_40B140(winner->field_10, winner->x + shiftX, winner->y + shiftY - 2, winner->scale);
        if (g_473580->field_6D == 2) {
            sprintf((char *)g_519BD2, "PLAYER %d", ((winner - g_519F24) & 1) + 1);
            winner->text.offsetX = winner->x;
            winner->text.offsetY = winner->y;
            sub_40CDA0((char *)g_519BD2, &winner->text, 0);
        } else {
            winner->text.offsetX = winner->x;
            winner->text.offsetY = winner->y;
            sub_40CDA0(winner->name, &winner->text, 0);
        }
    }
    switch (winner->state) {
    case 0:
    case 1:
    case 2:
            switch (winner->state) {
            case 0:
                if (shown && sub_414CA0() && g_473580->field_6C != 9 &&
                    ((g_473580->field_6C != 11 && g_473580->field_6C != 3 && g_473580->field_6C != 4 &&
                      g_473580->field_6C != 9) || !g_473580->field_29A3)) {
                    g_5934E4[g_5940FC->cursor + 1].flags |= 0x100;
                    sub_43C1B0(&g_5934E4[g_5940FC->cursor + 1], 1, winner->x * 2 + 12, winner->y * 2 + 160);
                }
                break;
            case 1:
                if (g_473580->field_6D != 4 || g_46E658)
                    winner->scale += 0x100;
                if (winner->scale == 0x1000) {
                    winner->state = 2;
                    winner->timer = 2;
                }
                break;
            case 2:
                if (--winner->timer == 0)
                    winner->state = 3;
                break;
            }
            sub_436B30(winner);
            body = winner->body;
            pos.x = body->x;
            pos.y = body->y - winner->height;
            pos.z = body->z;
            if (g_473580->field_6C == 9)
                sub_448F80(winner->x * 2 + 64, winner->y * 2 + 72);
            else
                sub_448F80(winner->x * 2 + 64, winner->y * 2 + 128);
            sub_41C850(winner->model, &pos, &winner->body->angle);
            sub_41C710((Object3D *)winner->body->object, &g_519B78);
            break;
    case 3:
        done = 1;
        break;
    }
    return done;
}

/* Draw the scrolling background behind a winner. */
void sub_436B30(Winner *winner)
{
    SVec light = { -512, 0, 512 };
    Sprite *sprite = &g_58FCE0[winner->sprite];
    SVec point;
    Matrix m;
    Vec out;

    point.y = winner->lightY;
    point.x = winner->lightX;
    point.z = 0;

    sub_4495B0(&light, &m);
    sub_4490A0(&point, &m, &out);
    if (g_46C5B0[g_473580->field_72] == 16 || g_46C5B0[g_473580->field_72] == 17)
        memcpy(sprite, &g_5934E4[0x21D8 / 8], sizeof(Sprite));
    else
        memcpy(sprite, &g_5934E4[0x21E0 / 8], sizeof(Sprite));
    if (g_473580->field_6C == 9) {
        sprite->width = 65;
        sprite->height = 57;
    } else {
        sprite->width = 65;
        sprite->height = 89;
    }
    if (out.x < 0)
        sprite->field_4 -= out.x % 48;
    else
        sprite->field_4 += 48 - out.x % 48;
    sprite->field_5 += 31 - (out.y & 31);
    sub_43C1B0(sprite, 0xFD, winner->x, winner->y);
}

/* The knockout table: names in boxes joined by lines, one column per round. */
/* NONMATCHING: stack slots of the line coordinates and the order in which the offset is added differ. */
void sub_436C50(void)
{
    s16 offset;
    int i;

    offset = sub_458060(g_51A848);
    sub_4372F0(g_51A0BC);
    sub_4372F0(g_51A0C0);
    if (g_473580->field_6A > 4) {
        for (i = 0; i < 8; i++) {
            int car = g_473580->field_2990[i];

            if (car != 0x80) {
                sub_40CCA0(&g_519EA0[i], 0, offset);
                if (g_473580->field_29A1 != 0 || g_473580->field_29A2 != i / 2 || sub_414CA0())
                    sub_40CDA0(g_473580->players[car].name, &g_519EA0[i], 0xFB);
            }
        }
        for (i = 0; i < 8; i += 2) {
            s16 left = g_519EA0[0].x + g_519EA0[0].width / 2;
            s16 right = g_519FC0[0].x + g_519FC0[0].width / 2;
            s16 top = g_519EA0[i].y + g_519EA0[i].height / 2 + offset;
            s16 bottom = g_519EA0[i + 1].y + g_519EA0[i + 1].height / 2 + offset;
            s16 middle = (bottom + top) / 2;

            if (g_473580->field_2990[i] != 0x80) {
                sub_43C470(0x4C, 0xFC, left, top, right - left, 1);
                sub_43C470(0x4C, 0xFC, right, top, 1, middle - top);
            }
            if (g_473580->field_2990[i + 1] != 0x80) {
                sub_43C470(0x4C, 0xFC, right, middle, 1, bottom - middle + 1);
                sub_43C470(0x4C, 0xFC, left, bottom, right - left, 1);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        u8 car = g_473580->field_2998[i];

        if (car != 0x80) {
            sub_40CCA0(&g_519FC0[i], 0, offset);
            if (g_473580->field_29A1 != 1 || g_473580->field_29A2 != i / 2 || sub_414CA0())
                sub_40CDA0(car == 0xFF ? "????" : g_473580->players[car].name, &g_519FC0[i], 0xFB);
        }
    }
    for (i = 0; i < 2; i++) {
        u8 car = (&g_473580->field_299C)[i];
        s16 left;
        s16 right;
        s16 top;
        s16 bottom;
        s16 middle;

        sub_40CCA0(&g_51A050[i], 0, offset);
        if (g_473580->field_29A1 != 2 || g_473580->field_29A2 != i / 2 || sub_414CA0())
            sub_40CDA0(car == 0xFF ? "????" : g_473580->players[car].name, &g_51A050[i], 0xFB);
        left = g_519FC0[0].x + g_519FC0[0].width / 2;
        right = g_51A050[0].x + g_51A050[0].width / 2;
        top = g_519FC0[i * 2].y + g_519FC0[i * 2].height / 2 + offset;
        bottom = g_519FC0[i * 2 + 1].y + g_519FC0[i * 2 + 1].height / 2 + offset;
        middle = (bottom + top) / 2;
        if (g_473580->field_2998[i * 2] != 0x80) {
            sub_43C470(0x4C, 0xFC, left, top, right - left, 1);
            sub_43C470(0x4C, 0xFC, right, top, 1, middle - top);
        }
        if (g_473580->field_2998[i * 2 + 1] != 0x80) {
            sub_43C470(0x4C, 0xFC, right, middle, 1, bottom - middle + 1);
            sub_43C470(0x4C, 0xFC, left, bottom, right - left, 1);
        }
    }
    {
        u8 car = g_473580->field_299E;
        s16 left;
        s16 right;
        s16 top;
        s16 bottom;
        s16 middle;

        sub_40CCA0(&g_51A098, 0, offset);
        if (g_473580->field_29A1 != 3 || sub_414CA0())
            sub_40CDA0(car == 0xFF ? "????" : g_473580->players[car].name, &g_51A098, 0xFB);
        left = g_51A050[0].x + g_51A050[0].width / 2;
        right = g_51A098.x + g_51A098.width / 2;
        top = g_51A050[0].y + g_51A050[0].height / 2 + offset;
        bottom = g_51A050[1].y + g_51A050[1].height / 2 + offset;
        middle = (bottom + top) / 2;
        if (g_473580->field_299C != 0x80) {
            sub_43C470(0x4C, 0xFC, left, top, right - left, 1);
            sub_43C470(0x4C, 0xFC, right, top, 1, middle - top);
        }
        if (g_473580->field_299D != 0x80) {
            sub_43C470(0x4C, 0xFC, right, middle, 1, bottom - middle + 1);
            sub_43C470(0x4C, 0xFC, left, bottom, right - left, 1);
        }
    }
    if (g_473580->field_29A1 < 2)
        sprintf((char *)g_519BD2, "%s\nMATCH %d", g_473A18[g_473580->field_29A1], g_473580->field_29A2 + 1);
    else
        strcpy((char *)g_519BD2, g_473A18[g_473580->field_29A1]);
    sub_40CCA0(&g_519C50, offset, 0);
    sub_40CDA0((char *)g_519BD2, &g_519C50, 0xFB);
    sub_4328F0(&g_51A0C4, 1, 0x1800);
    sub_4323C0(&g_51A0C4, 0, offset);
    sub_432560("OK", &g_51A0C4, 0xFD);
}

/* Make a heading pulse. */
void sub_4372F0(TextBox *box)
{
    u8 shade;

    g_470638 = (g_470638 + 1) % 80;
    shade = g_470638 <= 40 ? g_470638 + 80 : 160 - g_470638;
    /* The last member of TextBox is 16 bits wide here; frontend.h has it as int. */
    sub_40CBE0(box, shade, shade, shade, box->field_18, *(s16 *)&box->field_1C);
}

/* Start the next knockout match. */
/* NONMATCHING: SIB base and index are swapped in one instruction (1 byte); depends on the rest of the file. */
void sub_437D60(void)
{
    int match = g_519F22;

    g_51A854 = 2;
    g_473580->field_6A = 2;
    sub_458210(&g_519F14, 2, 12, 0, 0, 0x1000, 1);
    sub_458210(&g_519F15, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_519F16, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_519F17, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_519F18, 2, 12, 0, 100, 0, 1);
    sub_458210(&g_519F1A, 2, 12, 0, 0, 0x1000, 1);
    sub_458210(&g_519F1B, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_519F1C, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_519F1D, 2, 12, 0, 0, 0, 1);
    sub_458210(&g_519F1E, 2, 12, 0, 100, 0, 1);
    sub_458210(&g_519F21, 2, 12, 0, 0x140, 0, 1);
    sub_458210(&g_519F20, 0, 1, 0, 0x140, 0x140, 0);
    sub_41B800(g_519F24[0].model);
    sub_41B800(g_519F24[1].model);
    sub_41B8B0();
    g_522B60[0].character = g_473584[match];
    g_522B60[0].field_13A = 0;
    g_522B60[1].field_13A = 1;
    g_522B60[1].character = g_522B60[0].character;
    sub_434770(&g_519F24[0], 0, g_522B60[0].character);
    sub_434770(&g_519F24[1], 1, g_473584[match]);
    sub_450F60(g_473580->field_8A);
    g_473580->field_8A[g_473580->field_2988[match]] = match;
}

int sub_437F50(Blinker *blinker)
{
    sub_45CE60(blinker->field_A);
    return 1;
}

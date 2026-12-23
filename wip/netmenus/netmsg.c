#include <string.h>
#include <stdlib.h>
#include "netmenus.h"

typedef struct CarSetup {
    u8 field_0[8];
    s16 field_8;
    s16 field_A;
    s8 field_C;
    u8 field_D[7];
    int field_14;
    u8 field_18[0x2C];
    s16 field_44;
    u8 field_46[2];
    int field_48;
    u8 field_4C[0x3C];
} CarSetup; /* 0x88 */

extern CarSetup g_519F24[];

typedef struct Wheel {
    u8 field_0[0x96];
    s16 field_96;
} Wheel;

typedef struct Car {
    s16 field_0;
    u8 field_2[0x12];
    s16 field_14;
    s16 field_16;
    u8 field_18[0x18];
    Matrix matrix;            /* 0x30 */
    u8 field_42[0x16];
    int field_58;
    int field_5C;
    u8 field_60[4];
    s16 field_64;
    u8 field_66[2];
    s16 field_68;
    s16 field_6A;
    int field_6C;
    u8 field_70[8];
    int field_78;
    int field_7C;
    int field_80;
    int field_84;
    u8 field_88[0x38];
    Triple field_C0;
    u8 field_C6[2];
    int posX;                 /* 0xC8 */
    int posY;
    int posZ;
    u8 field_D4[8];
    Wheel *field_DC;
    u8 field_E0[0x60];
    u8 *target;               /* 0x140 */
    u8 field_144[2];
    u8 field_146;
    u8 field_147[0x21];
    u16 field_168;
    u8 field_16A[0x12];
    int field_17C;
    u8 field_180[0x50];
    int field_1D0;
    u8 field_1D4[8];
    int field_1DC;
    u8 field_1E0[0x14];
    int field_1F4;
    u8 field_1F8[0x2A];
    s16 field_222;
    u8 field_224[0xC];
    int field_230;
    u8 field_234[6];
    s16 field_23A;
    s16 field_23C;
    s16 field_23E;
    u8 field_240[0x18];
    u16 field_258;
    u8 field_25A[2];
    int field_25C;
    u8 field_260[4];
    int field_264;
    u8 field_268[2];
    s16 field_26A;
    s16 field_26C;
    u8 field_26E[2];
    s16 field_270;
    u8 field_272[0x36];
} Car; /* 0x2A8 */

typedef struct CarTimer {
    int field_0;
    int field_4;
    int field_8;
    s16 field_C;
    u8 field_E[0x12];
} CarTimer; /* 0x20 */

typedef struct CarKind {
    s16 field_0;
    u8 field_2[0x72];
} CarKind; /* 0x74 */

extern Car g_522B88[];
extern CarTimer g_4F7210[];
extern CarKind g_4CDD08[];
extern u8 g_520970[0x23][0xF8];
extern u8 g_50D7C0[][2];
extern u8 g_50D7E0[][2];
extern s16 g_50DB10[];
extern s16 g_50DB30[];
extern int g_50D288[5];
extern s16 g_50D3A8;
extern s16 g_50D3AA;
extern int g_50D2C4;
extern u8 *g_58FCD4;
extern s16 g_58F8C4;
extern int g_46E660;

s16 sub_429670(s16 a, s16 b);
void sub_45BEE0(Triple *arg);

extern int (*g_51A6E0)(void);
extern int (*g_46C954)(void);
extern int g_50D2A8;
extern int g_50D2AC;
extern int g_50D2B4;
extern int g_50D2B8;
extern u8 g_46C5B0[];
extern char g_590E34[];
extern int g_592E04;

void sub_408E40(void);
void sub_423030(void (*build)(void), int size);
void sub_423120(int value, int isNew);
void sub_4391B0(int arg);
void sub_43A6D0(void *arg);
void sub_43CA40(void);
void sub_43CAA0(void);
void sub_43CB00(void);
void sub_41EAA0(int arg);
void sub_454090(void *arg);

void sub_407990(void);
void sub_407A20(void);
void sub_407AE0(void);
void sub_407F00(void);
int sub_4082D0(void);
int sub_4083C0(void);
int sub_408450(void);
int sub_408480(void);
int sub_4084C0(void);

__inline static void UnpackSettings(u32 settings)
{
    g_473580->field_70 = settings;
    g_473580->field_2974 = settings >> 8;
    g_473580->field_6E = (settings & 0x10000) != 0;
    g_473580->field_75 = (settings & 0x20000) != 0;
    g_473580->field_6C = ((settings & 0x40000) != 0) + 5;
}

int sub_407920(void)
{
    return g_51A6E0();
}

void sub_407930(void)
{
}

int sub_407940(void)
{
    int settings = (g_473580->field_2974 << 8) | g_473580->field_70;

    if (g_473580->field_6E == 1)
        settings |= 0x10000;
    if (g_473580->field_75)
        settings |= 0x20000;
    if (g_473580->field_6C == 6)
        settings |= 0x40000;
    return settings;
}

/* NONMATCHING: register assignment in the player loop (23 bytes) */
void sub_407990(void)
{
    NetSetup *msg = &g_592630.setup;
    int i;

    msg->field_0 = 5;
    msg->field_2 = g_46E65C;
    msg->field_18 = g_473580->field_72;
    msg->field_19 = g_51B610;
    msg->field_1A = g_473580->field_71;
    for (i = 0; i < g_592AF0.numPlayers; i++)
    {
        if (g_473580->field_6C == 6)
            msg->field_8[i] = g_592A40[i].field_10;
        else
            msg->field_8[i] = g_592AF0.players[i].field_8;
    }
}

/* NONMATCHING: loop counter and message offset swap registers (40 bytes); matched with other declarations in scope */
void sub_407A20(void)
{
    NetStart *msg = &g_592630.start;
    int i;

    msg->field_0 = 5;
    msg->field_2 = g_46E65C;
    for (i = 0; i < g_50D2B4; i++) {
        CarSetup *car = &g_519F24[i];

        msg->cars[i].field_0 = car->field_8;
        msg->cars[i].field_2 = car->field_A;
        msg->cars[i].field_4 = car->field_44;
        msg->cars[i].field_6 = car->field_48;
        msg->cars[i].field_8 = car->field_C;
        msg->cars[i].field_C = car->field_14;
        msg->cars[i].field_10 = 0;
        if (g_473580->field_6C == 6)
            msg->field_8[i] = g_592A40[i].field_10;
        else
            msg->field_8[i] = g_592AF0.players[i].field_8;
    }
}

/* NONMATCHING: induction pointer bases differ (original walks g_50D7E0 with ebp, ours indexes); 12 bytes longer */
void sub_407AE0(void)
{
    NetRace *msg = &g_592630.race;
    int i;
    int j;
    int flags;
    int speed;
    int revs;

    msg->field_0 = 5;
    msg->field_2 = g_46E65C;
    msg->field_20 = g_58F8C4;
    g_46E660 = g_58FCD4 - (u8 *)&g_592630;
    memcpy(msg->field_8, g_50D288, sizeof(msg->field_8));
    msg->field_1C = g_50D3A8;
    msg->field_1E = g_50D3AA;
    sub_45BEE0(&msg->field_24);
    for (i = 0; i < g_50D2B4; i++) {
        flags = g_522B88[i].field_1D0 & 0xF;
        msg->cars[i].posX = g_522B88[i].posX;
        msg->cars[i].posY = g_522B88[i].posY;
        msg->cars[i].posZ = g_522B88[i].posZ;
        msg->cars[i].field_C = g_522B88[i].field_C0;
        msg->cars[i].matrix = g_522B88[i].matrix;
        msg->cars[i].field_16 = g_522B88[i].field_6A;
        msg->cars[i].field_18 = g_522B88[i].field_DC->field_96;
        msg->cars[i].field_14 = g_522B88[i].field_0;
        msg->cars[i].field_1A = g_522B88[i].field_23E;
        msg->cars[i].field_36 = g_522B88[i].field_C0.z;
        msg->cars[i].field_38 = g_522B88[i].field_1F4;
        if (g_522B88[i].field_23A != -1) {
            flags |= 0x100;
            msg->cars[i].field_20 = g_522B88[i].field_23C;
        }
        msg->cars[i].field_3A = g_522B88[i].field_58;
        msg->cars[i].field_3C = g_522B88[i].field_5C;
        if (g_4F7210[i].field_4) {
            flags |= 0x4000;
            msg->cars[i].field_A = g_4F7210[i].field_C;
            msg->cars[i].field_12 = g_4F7210[i].field_0;
        } else
            msg->cars[i].field_12 = sub_429670(g_522B88[i].field_14, g_522B88[i].field_16);
        speed = g_522B88[i].field_222 * g_522B88[i].field_1F4 / 4096;
        revs = abs(g_522B88[i].field_58);
        if (g_522B88[i].field_1DC / 2 > revs)
            speed = speed * revs / g_522B88[i].field_1DC + speed / 2;
        msg->cars[i].speed = speed;
        if (g_473580->field_6E == 1)
            msg->cars[i].field_3F = g_50D7E0[i][0];
        else
            msg->cars[i].field_3F = g_50D7C0[i][0];
        msg->cars[i].field_40 = (g_50DB30[i] << 7) | (g_50DB10[i] & 0x7F);
        msg->cars[i].field_41 = g_522B88[i].field_258;
        msg->cars[i].field_42 = g_50D2C4 - g_522B88[i].field_146;
        switch (g_522B88[i].field_168) {
        case 1:
            msg->cars[i].state = 1;
            break;
        case 2:
            msg->cars[i].state = 2;
            break;
        case 5:
            msg->cars[i].state = 3;
            break;
        case 6:
            msg->cars[i].state = 10;
            break;
        case 9:
            msg->cars[i].state = 11;
            msg->cars[i].stateArg = g_522B88[i].field_17C;
            break;
        default:
            msg->cars[i].state = 0;
            break;
        }
        if (msg->cars[i].state == 0) {
            switch (g_522B88[i].field_258) {
            case 1:
                msg->cars[i].state = 8;
                msg->cars[i].stateArg = g_522B88[i].field_26A;
                break;
            case 2:
                msg->cars[i].state = 5;
                msg->cars[i].stateArg = g_522B88[i].field_270;
                break;
            case 5:
                msg->cars[i].state = 6;
                break;
            case 6:
                msg->cars[i].state = 9;
                break;
            case 7:
                msg->cars[i].state = 4;
                msg->cars[i].stateArg = g_522B88[i].field_26C;
                break;
            case 9:
                msg->cars[i].state = 7;
                msg->cars[i].stateArg = g_522B88[i].field_64;
                break;
            }
        }
        if (g_473580->field_6E == 0) {
            if (g_522B88[i].field_78 && g_522B88[i].field_6C) {
                flags |= 0x20;
                if (g_4CDD08[g_522B88[i].field_68].field_0)
                    flags |= 0x40;
            }
        } else if (g_522B88[i].field_6C)
            flags |= 0x20;
        if (g_522B88[i].field_25C)
            flags &= ~0x20;
        if (g_522B88[i].field_7C)
            flags |= 0x2000;
        if (g_522B88[i].field_84)
            flags |= 0x1000;
        if (g_522B88[i].field_80)
            flags |= 0x400;
        if (g_522B88[i].field_230)
            flags |= 0x8000;
        if (g_522B88[i].field_264)
            flags |= 0x80;
        msg->cars[i].flags = flags;
        msg->cars[i].target = 0xFF;
        if (g_522B88[i].target) {
            for (j = 0; j < 0x23; j++) {
                if (g_522B88[i].target == g_520970[j]) {
                    msg->cars[i].target = j;
                    break;
                }
            }
        }
    }
}

/* NONMATCHING: registers and induction variables in the result loops (about 120 bytes) */
void sub_407F00(void)
{
    NetResults *msg = &g_592630.results;
    int i;

    msg->field_0 = 5;
    msg->field_2 = g_46E65C;
    for (i = 0; i < g_50D2B4; i++)
        g_473580->players[i].field_36A = g_592A40[g_473580->slots[i].field_A].field_10;
    sub_43CAA0();
    for (i = 0; i < g_50D2B4; i++)
        msg->field_8[i] = g_473580->slots[i].field_A;
    sub_43CA40();
    for (i = 0; i < g_50D2B4; i++) {
        msg->field_18[i] = g_473580->slots[i].field_A;
        msg->field_20[i] = g_592A40[g_473580->slots[i].field_A].field_10;
    }
    sub_43CB00();
    for (i = 0; i < g_50D2B4; i++)
        msg->field_10[i] = g_473580->slots[i].field_8;
}

void sub_408020(int message)
{
    switch (message) {
    case 0:
        sub_423030(0, 0xFC);
        g_46C954 = sub_4082D0;
        break;
    case 1:
        g_46C954 = sub_4083C0;
        sub_423030(sub_407990, sizeof(NetSetup));
        break;
    case 2:
        sub_423030(sub_407A20, sizeof(NetStart));
        g_46C954 = sub_408450;
        break;
    case 3:
        sub_423030(sub_407AE0, g_592AF0.numPlayers * sizeof(NetCar) + 0x2C);
        g_46C954 = sub_408480;
        break;
    case 4:
        g_46C954 = sub_4084C0;
        sub_423030(sub_407F00, sizeof(NetResults));
        break;
    }
}

/* NONMATCHING: ours keeps 0 in ebx, original stores immediates (87 bytes) */
void sub_4080E0(void)
{
    if (g_51A6E8 == 4)
        g_50D2A0 = 1;
    g_51A6E8 = 0x11;
    sub_458210(&g_51A27F, 3, 12, 0, 0, 0x140, 1);
    sub_458210(&g_51A27C, 3, 12, 0, 0, 0x140, 1);
    sub_4557C0(6, 3);
    g_50D2AC = 0;
    g_50D2A8 = 1;
    if (g_473580->field_6E)
        g_50D2A8 = 0;
    g_473580->field_2975 = 0;
    sub_450CC0();
    g_473050 = 0;
}

/* NONMATCHING: register use around the inlined chat append (30 bytes) */
int sub_408190(int id)
{
    AddChatLine(g_590E30.msg.u.text, id);
    return 0;
}

int sub_408220(void)
{
    UnpackSettings(g_590E30.join.settings);
    return 0;
}

/* NONMATCHING: store order of the copied NetHead (8 bytes) */
int sub_408280(void)
{
    if (g_592A40[g_590E30.join.sender].field_8 < 2)
        memcpy(&g_592A40[g_590E30.join.sender].head, &g_590E30.msg.u.head, sizeof(NetHead));
    g_592A40[g_590E30.join.sender].field_C = g_592E04;
    return 0;
}

int sub_4082D0(void)
{
    int i;

    if (g_590E30.msg.u.type != g_8C0AC8) {
        g_8C0AC8 = g_590E30.msg.u.type;
        if (g_590E30.msg.u.type == 5) {
            sub_4080E0();
            return 0;
        }
    } else {
    if (g_590E30.msg.u.type != 7)
        return 0;
    if (!g_590E30.session.field_18)
        return 0;
    memcpy(&g_592AF0, &g_590E30, sizeof(NetSession));
    UnpackSettings(g_592AF0.settings);
    for (i = 0; i < g_592AF0.numPlayers; i++) {
        if (g_592AF0.players[i].id == g_592DF0) {
            g_592DF8 = i;
            break;
        }
    }
    }
    return 0;
}

int sub_4083C0(void)
{
    if (g_590E30.msg.u.type > 250)
        return 0;
    {
        g_592630.setup = g_590E30.setup;
        g_473580->field_72 = g_590E30.setup.field_18;
        g_473580->field_71 = g_590E30.setup.field_1A;
        g_50D2B8 = g_46C5B0[g_473580->field_72];
        g_51B610 = g_590E30.setup.field_19;
        if (g_590E30.msg.u.type != g_8C0AC8) {
            g_8C0AC8 = g_590E30.msg.u.type;
            sub_4391B0(g_8C0AC8);
        }
    }
    return 0;
}

int sub_408450(void)
{
    if (g_590E30.msg.u.type != 500)
        return 0;
    g_592630.start = g_590E30.start;
    return 0;
}

int sub_408480(void)
{
    memcpy(&g_592630, &g_590E30, 0x2C);
    sub_454090(g_590E30.race.cars);
    sub_43A6D0(&g_590E30.race.cars[g_592AF0.numPlayers]);
    return 0;
}

int sub_4084C0(void)
{
    g_592630.results = g_590E30.results;
    if (g_8C0AC8 != g_590E30.msg.u.type) {
        g_8C0AC8 = g_590E30.msg.u.type;
        sub_41EAA0(g_8C0AC8);
    }
    return 0;
}

int sub_408500(int value)
{
    if (g_8C08C0[g_590E30.msg.u.value]) {
        sub_423120(value, 0);
        return 0;
    }
    g_8C08C0[g_590E30.msg.u.value] = value;
    sub_423120(value, 1);
    return 0;
}

int sub_408530(void)
{
    g_8C0AD0 = g_590E30.msg.u.value;
    return 0;
}

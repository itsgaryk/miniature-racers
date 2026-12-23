/* The tournament selection screen and the three models spinning on it. */
#include <stdlib.h>
#include "options.h"

typedef struct Model {
    int id;
    int scaleX;
    int scaleY;
    int scaleZ;
    Vec3s rot;
    int field_18;
    int field_1C;
    int field_20;
    void *field_24;
} Model; /* 0x28 */

typedef struct Light {
    u8 field_0[0x1C];
} Light; /* 0x1C */

#define MODEL_COUNT 3
#define TOURNAMENT_PANELS 7

extern Model g_51791C[MODEL_COUNT];
extern Light g_517994;
extern Light g_5179B0;
extern Light g_5179CC;
extern u16 g_470AEC;
extern u16 g_470AF0;
extern u8 g_51763C[];
extern u8 g_517650[];
extern TextBox g_517694;
extern TextBox g_5176B8;
extern Panel g_5176DC;
extern Panel g_51771C;
extern Panel g_51775C[TOURNAMENT_PANELS];
extern int g_517690;
extern u8 g_5179F8;
extern int g_5179FC;
extern u8 g_517A00;   /* screen state */
extern u8 g_517A01;   /* selected tournament */
extern u8 g_517A02;
extern u8 g_517A03;
extern u8 g_517A04;
extern int g_5191CC;

int sub_429550(int angle);
void sub_43C710(int a, int b, int c);
void sub_448CD0(Light *light);
void sub_448CF0(Light *light);
void sub_448D10(Light *light, s16 x, s16 y);
void sub_448DA0(Light *light, u8 r, u8 g, u8 b);
void sub_448DF0(u8 r, u8 g, u8 b);
void sub_448E50(int a);
void sub_448F80(int width, int height);
void sub_44FDE0(int screen);
void sub_44FFB0(void);
void sub_4512F0(Model *model);
char *sub_45C990(int tournament);
int sub_45CCB0(int tournament);

void sub_43F030(void);
void sub_43F2C0(void);
int sub_43F600(void);
u16 sub_43F720(void);
u16 sub_43F750(void);

void sub_43F030(void)
{
    g_470AEC = 0;
    g_470AF0 = 0x400;
}

void sub_43F050(void)
{
    int i;

    sub_43C700(160, 120);
    sub_448DF0(50, 50, 50);
    sub_448CD0(&g_517994);
    sub_448D10(&g_517994, 318, 225);
    sub_448DA0(&g_517994, 128, 128, 128);
    sub_448CF0(&g_517994);
    sub_448CD0(&g_5179B0);
    sub_448D10(&g_5179B0, 195, 161);
    sub_448DA0(&g_5179B0, 50, 50, 50);
    sub_448CF0(&g_5179B0);
    sub_448CD0(&g_5179CC);
    sub_448D10(&g_5179CC, 278, 171);
    sub_448DA0(&g_5179CC, 40, 40, 40);
    sub_448CF0(&g_5179CC);
    sub_448E50(0);
    sub_43C710(25, 320, 240);
    sub_448F80(320, 240);
    sub_4557C0(5, 3);
    sub_43F2C0();
    sub_40CD30(&g_517694, g_51763C, 2, 1, -160, -70, 304, 12);
    sub_40CD30(&g_5176B8, g_517650, 1, 1, -64, -32, 128, 48);
    sub_4323F0(&g_5176DC, g_51763C, -36, 32, 64, 24);
    sub_4323F0(&g_51771C, g_51763C, 36, 32, 64, 24);
    for (i = 0; i < TOURNAMENT_PANELS; i++)
        sub_4323F0(&g_51775C[i], g_51763C, -48, i * 20 - 32, 160, 16);
    g_517A00 = 0;
    g_517A01 = 0;
    g_5179F8 = sub_45CCB0(0);
    g_5179FC = 0;
    sub_458210(&g_517A02, 2, 12, 0, -320, 0, 1);
    sub_458210(&g_517A04, 0, 1, 0, 0, 0, 1);
    sub_458210(&g_517A03, 2, 12, 0, -320, 0, 1);
    sub_41D3B0(9, 0);
    sub_43F030();
    switch (g_473580->field_6C) {
    default:
        sub_455190("TOURNAMENT", 22, 0);
        break;
    case 4:
        sub_455190("TIME TRIAL\nTOURNAMENT", 25, 0);
        break;
    }
}

/* NONMATCHING: the original reserves 8 bytes of frame and sets up its registers before the saves */
void sub_43F2C0(void)
{
    Vec3s rot;
    int i;

    rot.x = 0;
    rot.y = 0;
    rot.z = 0;
    for (i = 0; i < MODEL_COUNT; i++) {
        g_51791C[i].rot.x = rot.x;
        g_51791C[i].rot.y = rot.y;
        g_51791C[i].rot.z = rot.z;
        g_51791C[i].scaleX = 0x2666;
        g_51791C[i].scaleY = 0x2666;
        g_51791C[i].scaleZ = 0x2666;
        g_51791C[i].field_18 = 240;
        g_51791C[i].field_1C = 64;
        g_51791C[i].field_20 = 1000;
        g_51791C[i].id = i;
        g_51791C[i].field_24 = 0;
    }
}

int sub_43F320(void)
{
    u16 pressed = sub_409BB0(sub_450EB0(), 5);
    int done = sub_43F600();
    int i;

    switch (g_517A00) {
    case 0:
        if (!sub_458010(g_517A02) && !sub_458010(g_517A03) && done) {
            g_517A00 = 1;
            sub_458210(&g_517A04, 2, 6, 0, 0, 0x2666, 1);
        }
        break;
    case 1:
        if (!sub_458010(g_517A04)) {
            if (g_5179FC) {
                sub_43F030();
                g_5179F8 = sub_45CCB0(g_517A01);
                g_5179FC = 0;
                sub_458210(&g_517A04, 2, 6, 0, 0, 0x2666, 1);
            } else if (sub_45CCB0(g_517A01) != g_5179F8) {
                sub_458210(&g_517A04, 3, 6, 0, 0x2666, 0, 1);
                g_5179FC = 1;
            }
        }
        if ((pressed & 4) && g_517A01 != 0) {
            sub_41D3B0(0, 0);
            g_517A01--;
        }
        if ((pressed & 8) && g_517A01 < 6) {
            sub_41D3B0(0, 0);
            g_517A01++;
        }
        if (pressed & 0x140) {
            g_473580->field_2974 = g_517A01;
            g_517A00 = 2;
            sub_458210(&g_517A04, 3, 6, 0, 0x2666, 0, 1);
            sub_41D3B0(6, 0);
        }
        if (pressed & 0x80) {
            g_517A00 = 2;
            sub_44FFB0();
            sub_458210(&g_517A04, 3, 6, 0, 0x2666, 0, 1);
            sub_41D3B0(10, 0);
        }
        break;
    case 2:
        if (!sub_458010(g_517A04)) {
            g_517A00 = 3;
            sub_41D3B0(10, 0);
            sub_458210(&g_517A03, 3, 12, 0, 0, -320, 1);
            sub_4557C0(6, 3);
        }
        break;
    case 3:
        if (!sub_458010(g_517A02) && !sub_458010(g_517A03) && done) {
            for (i = 0; i < MODEL_COUNT; i++) {
                if (g_51791C[i].field_24)
                    free(g_51791C[i].field_24);
            }
            if (g_5191CC)
                return 1;
            switch (g_473580->field_6C) {
            case 4:
                g_517690 = 12;
                break;
            case 6:
                g_517690 = 11;
                break;
            }
            sub_44FDE0(g_517690);
        }
        break;
    }
    return 0;
}

/* NONMATCHING: the original reads g_5179F8 twice; register allocation differs after that */
int sub_43F600(void)
{
    s16 x;
    int scale;
    int i;

    sub_458060(g_517A02);
    x = sub_458060(g_517A03);
    scale = sub_458060(g_517A04);
    switch (g_517A00) {
    case 1:
    case 2:
        i = g_5179F8 == 7 ? 2 : g_5179F8 == 5;
        g_51791C[i].scaleX = g_51791C[i].scaleY = g_51791C[i].scaleZ = scale;
        g_51791C[i].rot.x = sub_43F720();
        g_51791C[i].rot.y = sub_43F750();
        sub_4512F0(&g_51791C[i]);
        break;
    }
    sub_40CCA0(&g_517694, x, 0);
    sub_40CDA0("SELECT TOURNAMENT", &g_517694, 0xFB);
    for (i = 0; i < TOURNAMENT_PANELS; i++) {
        sub_4323C0(&g_51775C[i], x, 0);
        sub_4328F0(&g_51775C[i], g_517A00 == 1 && g_517A01 == i, 0x1000);
        sub_432560(sub_45C990(i), &g_51775C[i], 0xFD);
    }
    return sub_4551E0();
}

u16 sub_43F720(void)
{
    g_470AEC += 32;
    return sub_429550(g_470AEC) >> 4;
}

u16 sub_43F750(void)
{
    g_470AF0 += 32;
    return sub_429550(g_470AF0) >> 4;
}

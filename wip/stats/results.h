/* Declarations used by the race results screens. */
#ifndef RESULTS_H
#define RESULTS_H

/* One car's line on the results screen. */
typedef struct Model3D {
    void *object;
    u8 field_4[0xC];
    SVec angle;          /* 0x10 */
    int x;               /* 0x18 */
    int y;
    int z;
} Model3D;

typedef struct Winner {
    u8 field_0[8];
    s16 lightX;          /* 0x8 */
    s16 lightY;
    s8 state;            /* 0xC */
    u8 field_D[3];
    int field_10;
    int scale;           /* 0x14, 12-bit fraction */
    s16 timer;           /* 0x18 */
    s16 field_1A;
    TextBox text;        /* 0x1C */
    char *name;          /* 0x40 */
    u8 field_44[4];
    s16 height;          /* 0x48 */
    u8 field_4A[0x10];
    s16 x;               /* 0x5A */
    s16 y;
    u8 field_5E[6];
    int sprite;          /* 0x64 */
    int model;           /* 0x68 */
    u8 field_6C[0x14];
    Model3D *body;       /* 0x80 */
    u8 field_84[4];
} Winner; /* 0x88 */

typedef struct Object3D {
    u8 field_0[0x74];
} Object3D; /* 0x74 */

typedef struct SpriteSet {
    u8 field_0[0x18];
    int cursor;
} SpriteSet;

typedef struct Blinker {
    u8 field_0[0xA];
    u8 field_A[1];
} Blinker;

extern Winner g_519F24[];
extern int g_50D2B0;         /* number of result lines */
extern Object3D g_4CDCB0[];
extern int g_519B78;
extern u8 g_519BD2[];        /* text being built */
extern char g_519C36[];      /* record time */
extern TextBox g_519C50;
extern int g_519E7C;
extern u8 g_519E80;
extern u8 g_519E81;
extern TextBox g_519E84;
extern TextBox g_519EA8;
extern TextBox g_519ECC;
extern TextBox g_519EF0;
extern TextBox g_519EA0[8];  /* knockout: quarter finalists */
extern TextBox g_519FC0[4];  /* semi finalists */
extern TextBox g_51A050[2];  /* finalists */
extern TextBox g_51A098;     /* champion */
extern Panel g_51A0C4;
extern TextBox *g_51A0BC;
extern TextBox *g_51A0C0;
extern int g_519F0C;
extern int g_519F10;
extern u8 g_519F14;
extern u8 g_519F15;
extern u8 g_519F16;
extern u8 g_519F17;
extern u8 g_519F18;
extern u8 g_519F1A;
extern u8 g_519F1B;
extern u8 g_519F1C;
extern u8 g_519F1D;
extern u8 g_519F1E;
extern u8 g_519F20;
extern u8 g_519F21;
extern s8 g_519F22;          /* knockout match */
extern u8 g_51A848;
extern s16 g_51A854;         /* results state */
extern char *g_47BDA4;       /* name of the record holder */
extern u16 g_470638;         /* text flash phase */
extern SVec g_470620;
extern int g_470628;
extern u8 g_46C5B0[];        /* track types */
extern s8 g_473584[];
extern char *g_473A18[];     /* knockout round names */
extern int g_4734D8;         /* screen size */
extern int g_4734DC;
extern Sprite g_58FCE0[];
extern Sprite *g_5934E4;
extern SpriteSet *g_5940FC;

int sub_414CA0(void);        /* blink phase */
void sub_40B140(int image, s16 x, s16 y, int scale);
void sub_41B800(int model);
void sub_41B8B0(void);
void sub_41C710(Object3D *object, void *context);
void sub_41C850(int model, SVec *pos, SVec *angle);
void sub_434770(Winner *winner, int index, int character);
void sub_43C3B0(int *image, int depth, int x, int y);
void sub_43C470(int colour, int depth, int x, int y, int width, int height);
void sub_448F80(int x, int y);
void sub_4490A0(SVec *in, Matrix *m, Vec *out);
void sub_45CE60(u8 *state);

void sub_4363A0(int unused, int time, int *record);
void sub_436670(void);
int sub_436850(Winner *winner);
void sub_436B30(Winner *winner);
void sub_436C50(void);
void sub_4372F0(TextBox *box);
void sub_437D60(void);
int sub_437F50(Blinker *blinker);

#endif

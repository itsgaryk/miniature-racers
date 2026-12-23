/* Types and helpers shared by the menu and front-end code. */
#ifndef FRONTEND_H
#define FRONTEND_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

/* shared: move to common headers ------------------------------------------ */

typedef struct Player {
    u8 field_0;
    char name[9];
    u8 field_A;
    u8 field_B;
    int field_C[43];
    int field_B8[43];
    int field_164[43];
    int field_210[43];
    u8 field_2BC[0x2B];
    u8 field_2E7[0x2B];
    u8 field_312[0x2B];
    u8 field_33D[0x2B];
    s16 field_368;
    s16 field_36A;
    s16 field_36C;
    s16 field_36E;
    s16 field_370;
    u8 field_372[0x19E];
} Player; /* 0x510 */

typedef struct RaceSlot {
    int field_0;
    int field_4;
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 field_B;
    u8 field_C;
    u8 field_D[3];
} RaceSlot; /* 0x10 */

typedef struct GameState {
    int field_0;
    int field_4;
    int field_8;
    u8 field_C[0x58];
    u8 field_64;
    u8 field_65;
    u8 field_66;
    u8 field_67;
    u8 field_68;
    u8 field_69;
    s8 field_6A;  /* number of players */
    s8 field_6B;
    s8 field_6C;  /* game mode */
    s8 field_6D;
    s8 field_6E;
    s8 field_6F;
    s8 field_70;
    s8 field_71;
    s8 field_72;
    s8 field_73;
    s8 field_74;
    s8 field_75;
    u8 field_76[4];
    u8 field_7A[15];
    s8 field_89;
    u8 field_8A[18];
    u8 field_9C;
    u8 field_9D;
    u8 field_9E;
    u8 field_9F[8];
    u8 field_A7[16];
    u8 field_B7;
    u8 field_B8;
    u8 field_B9[8];
    u8 field_C1[11];
    Player players[8];
    u8 field_294C;
    u8 field_294D;
    u8 field_294E;
    u8 field_294F;
    u8 field_2950;
    u8 field_2951[0x23];
    u8 field_2974;
    u8 field_2975;
    u8 field_2976;
    u8 field_2977;
    u8 field_2978[4];
    s16 field_297C;
    s16 field_297E[4];
    u8 field_2986;
    u8 field_2987;
    u8 field_2988[8];
    u8 field_2990[8];
    u8 field_2998[4];
    u8 field_299C;
    u8 field_299D;
    u8 field_299E;
    s8 field_299F;
    u8 field_29A0;
    s8 field_29A1;
    s8 field_29A2;
    u8 field_29A3;
    u8 field_29A4[4];
    RaceSlot slots[12];
} GameState;

extern GameState *g_473580;

/* Interpolated values that move menu items on and off the screen. --------- */

#define MAX_TWEENS 32

enum {
    TWEEN_LINEAR,
    TWEEN_BOUNCE,
    TWEEN_SLOW_IN,
    TWEEN_SLOW_OUT,
    TWEEN_SLOW_BOUNCE,
    TWEEN_FREE
};

typedef struct Tween {
    u8 curve;
    s8 sign;
    u16 frames;
    int origin;
    int end;
    int start;
    u8 hold;
    u8 pad_11[3];
    u8 checksum;
    u8 pad_15[3];
    int step;
    u8 *owner;
    u16 delay;
    u16 frame;
} Tween; /* 0x24 */

int sub_458010(u8 id);               /* still running? */
s16 sub_458060(u8 id);               /* step and return the value */
void sub_458210(u8 *id, int curve, int frames, int delay, int start, int end, u8 hold);
void sub_458410(void);               /* free every tween */

/* Text and framed panels -------------------------------------------------- */

typedef struct TextBox {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s8 alignX;
    s8 alignY;
    u8 field_A;
    u8 field_B;
    u8 field_C;
    u8 field_D;
    s16 drawX;
    s16 drawY;
    s16 offsetX;
    s16 offsetY;
    int field_18;
    int field_1C;
    void *font;
} TextBox; /* 0x24; field_A to field_D and the last members are not confirmed */

typedef struct Panel {
    s16 x;
    s16 y;
    s16 offsetX;
    s16 offsetY;
    s16 pulse;
    u8 field_A;
    u8 field_B;
    int field_C;
    int field_10;
    u8 field_14[3];
    u8 field_17;
    int field_18;
    TextBox text;
} Panel; /* 0x40 */

typedef struct Sprite {
    u32 flags;
    u8 field_4;
    u8 field_5;
    u8 width;
    u8 height;
} Sprite; /* 0x8 */

void sub_40CBE0(TextBox *box, int r, int g, int b, int field_18, int scale);
void sub_40CCA0(TextBox *box, s16 offsetX, s16 offsetY);
void sub_40CD30(TextBox *box, void *font, int alignX, int alignY, int x, int y, int width, int height);
void sub_40CDA0(char *text, TextBox *box, int depth);
void sub_432320(Panel *panel, u8 brightness);
void sub_4323C0(Panel *panel, s16 offsetX, s16 offsetY);
void sub_4323F0(Panel *panel, s16 x, s16 y, s16 width, s16 height);
void sub_432560(char *text, Panel *panel, int depth);
void sub_4328F0(Panel *panel, int selected, int scale);
void sub_43C1B0(Sprite *sprite, int depth, int x, int y);
void sub_43C700(int x, int y);       /* screen centre */

/* Title bar */
void sub_455190(char *title, int icon, int buttons);
int sub_4551E0(void);
void sub_4557C0(int state, u8 flags);

/* Input and sound */
u16 sub_450EB0(void);                /* buttons pressed on any pad */
void sub_450F60(void *buttons);
u16 sub_451180(int pad);
u16 sub_409BB0(u16 buttons, int delay);
void sub_41D3B0(s16 sound, int arg);
int sub_409B00(void);                /* random number */
char *sub_4097E0(int slot);          /* player name */

#endif

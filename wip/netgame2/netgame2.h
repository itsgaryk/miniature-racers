/* Declarations used by the cheat code and the network menus. */
#ifndef NETGAME2_H
#define NETGAME2_H

/* frontend.h lacks the font parameter of sub_4323F0 (six arguments, ret 0x10) and has
   y, width and height of sub_40CD30 as int; the code needs s16. */
#define sub_4323F0 sub_4323F0_without_font
#define sub_40CD30 sub_40CD30_int
#include "frontend.h"
#undef sub_4323F0
#undef sub_40CD30

void sub_40CD30(TextBox *box, void *font, int alignX, int alignY, int x, s16 y, s16 width, s16 height);
void sub_4323F0(Panel *panel, void *font, s16 x, s16 y, s16 width, s16 height);

/* Input recording --------------------------------------------------------- */

#define RECORD_SIZE 2000

/* data holds (value, repeat) pairs; a repeat of 0xFF ends the stream. */
typedef struct InputRecord {
    int time;                         /* -1: empty */
    int pos;
    int track;
    u8 data[RECORD_SIZE];
} InputRecord; /* 0x7DC */

typedef struct InputRepeat {
    int recValue;
    int playValue;
    s16 playCount;
    u16 recCount;
    int playing;
} InputRepeat;

extern InputRepeat g_5169A8;
extern int g_50D2B8;
extern int g_522CB8;
extern int g_522DD4;
extern u8 g_522E08[];
extern InputRecord g_53A650;          /* being recorded */
extern InputRecord g_53AE2C;          /* being played back */

void sub_40DA20(void *arg);
void sub_41DCD0(int value, u16 repeat);

/* Network players ---------------------------------------------------------- */

typedef struct NetPlayer {
    int time;                         /* countdown */
    int busy;
    int done;
    s16 event;
    s16 field_E[3];                   /* copied to the vehicle's field_3C */
    u8 field_14[8];
    int field_1C;
} NetPlayer; /* 0x20 */

typedef struct Sprite104 {
    u8 field_0[0x6E];
    s16 field_6E;
} Sprite104;

typedef struct Vehicle {
    int x;
    int y;
    u8 field_8[0x34];
    s16 field_3C[3];
    u8 field_42[0x3E];
    int field_80;
    u8 field_84[0xE];
    s16 field_92;
    int field_94;
    int field_98;
    u8 field_9C[0x54];
    int field_F0;
    int field_F4;
    u8 field_F8[0xC];
    Sprite104 *field_104;
    u8 field_108[0x30];
    s16 field_138;
    u8 field_13A[0xE];
    int field_148;
    u8 field_14C[4];
    int field_150;
    int field_154;
    u8 field_158[0xC4];
    int field_21C;
    u8 field_220[0x1E];
    s16 field_23E;                    /* player number */
    u8 field_240[0xA];
    s16 field_24A;
    u8 field_24C[8];
    int field_254;
    u8 field_258[0x34];
    int field_28C;
    s16 field_290;
    u8 field_292[6];
    int field_298;
    u8 field_29C[0xC];
} Vehicle; /* 0x2A8 */

typedef struct Packet {
    u8 field_0[4];
    s16 field_4;
    s16 field_6;
} Packet;

extern NetPlayer g_4F7210[8];
extern Vehicle g_522B60[];
extern int g_46DE58[];
extern int g_50D1C4;
extern int g_50D2A4;                  /* local player */
extern int g_50D2A8;
extern int g_50D2AC;
extern int g_50D2B0;
extern int g_50D2B4;                  /* number of vehicles */
extern int g_50D378;
extern int g_50D380;
extern int g_50D52C;
extern int g_50D5DC;
extern int g_50D5E4;
extern int g_50D5E8;
extern int g_50D5EC;
extern int g_50D5F0;
extern int g_50D5F4;
extern int g_50D5F8;
extern int g_50D5FC;
extern int g_50D604;
extern Packet *g_58FCD4;
extern int g_592DF8;

void sub_408E80(Sprite104 *sprite, s16 width, s16 height);
void sub_410AA0(Vehicle *vehicle, int a);
void sub_410B40(Vehicle *vehicle);
void sub_410B70(Vehicle *vehicle);
void sub_41CDC0(int a);
void sub_41D070(int sound, int player, int a, int volume, int *position);
void sub_425690(void);
void sub_426810(void);
void sub_427430(Vehicle *vehicle);
void sub_427670(Vehicle *vehicle);
void sub_42CF10(Vehicle *vehicle);
void sub_42D020(Vehicle *vehicle);
void sub_42E1E0(Vehicle *vehicle);
void sub_42F720(Vehicle *vehicle);
void sub_42F7D0(Vehicle *vehicle);
void sub_43A3F0(int message);
void sub_43D250(Vehicle *vehicle, s16 a, s16 sound);
void sub_43D840(Vehicle *vehicle);
void sub_43DA60(Vehicle *vehicle);
void sub_43DC50(Vehicle *vehicle);
void sub_4577A0(int *a, int b);
void sub_45DCA0(Vehicle *vehicle, int event);
void sub_45DFE0(Vehicle *vehicle, int event);
void sub_45E370(int player);
void sub_45E3B0(int event);
void sub_45E3F0(void);
void sub_45E9E0(s16 player, s16 event);
void sub_45EDA0(void);

/* Cheats ------------------------------------------------------------------ */

#define MAX_PARTICLES 64

typedef struct Car {
    int field_0;
    int field_4;
    u8 field_8[0x1C];
    s16 field_24;
    u8 field_26[0x12];
    int field_38;
    u8 field_3C[0xA];
    s16 field_46;
    u8 field_48[4];
} Car; /* 0x4C */

typedef struct Particle {
    int field_0;
    int field_4;
    int field_8;
    int field_C;
    u8 field_10;
    u8 field_11;
    u8 field_12[2];
} Particle; /* 0x14 */

extern Car g_4D12A0[];
extern Particle g_4D1500[MAX_PARTICLES];
extern u16 g_46E610;
extern u16 g_46E614;
extern u16 g_46E618;
extern u16 g_46E61C;

void sub_4227B0(u8 subtract, char *key, char *src, u16 count, char *dst);
void sub_422820(char *out, u8 which);

/* Phrases ----------------------------------------------------------------- */

typedef struct Phrase {
    u8 age;                           /* times said */
    u8 value[11];
} Phrase; /* 0xC */

typedef struct Speaker {
    u8 field_0[0x39A];
    Phrase field_39A[31];
} Speaker;

typedef struct PhraseBlend {
    u8 from[8];
    u8 to[8];
} PhraseBlend; /* 0x10 */

extern PhraseBlend g_46E1D8[];

void sub_41DDC0(Speaker *speaker, int phrase);

/* The list screen --------------------------------------------------------- */

#define LIST_ROWS 8

typedef struct Track {
    u8 field_0[0x54];
    int field_54;
} Track;

extern int g_46E658;
extern u16 g_519B9C;
extern Panel g_51A234;
extern int g_51A274;
extern int g_51A278;
extern int g_51A27C;
extern u8 *g_51A280;
extern u8 g_51A284;                   /* tweens */
extern u8 g_51A285;
extern u8 g_51A287;
extern u8 g_51A288;
extern TextBox g_51A28C;
extern TextBox g_51A2B0;
extern TextBox g_51A2D4;
extern TextBox g_51A2F8[5 * LIST_ROWS];  /* five columns */
extern u8 g_51A898[];
extern u8 *g_5934E4;
extern Track *g_5940FC;

void sub_414F70(void);
void sub_4151B0(int a);
void sub_415630(int a);
void sub_423000(int a);
void sub_45B890(void *a);

/* Network menus ------------------------------------------------------------ */

extern u8 g_51763C[];                 /* fonts */
extern u8 g_517650[];
extern int g_517690;                  /* next screen */
extern TextBox g_517694;
extern u8 g_517738;                   /* menu state */
extern u8 g_517739;                   /* tween */
extern u8 g_51919A;

void sub_431C70(void);
int sub_431D80(u16 buttons);
void sub_4322D0(void);
void sub_44FFB0(void);
void sub_4547B0(int a, int b);
void sub_41D690(void);
int sub_41DA20(void);

/* Connection menu ---------------------------------------------------------- */

void sub_409340(Player *player);
int sub_450F80(int buttons);
void sub_43C3B0(u8 *image, int depth, int x, int y);

#endif

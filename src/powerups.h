/* The "use power-ups?" screen. */
#ifndef POWERUPS_H
#define POWERUPS_H

/* Menu widgets owned by this screen; their layouts belong to their own units. */
typedef struct Unk40cd30 Unk40cd30;
typedef struct Unk4323f0 Unk4323f0;

/* Provisional view of the game state; only the members used here. */
typedef struct GameState {
    unsigned char pad_0[0x6a];
    signed char unk_6a;
    char unk_6b;
    signed char unk_6c;         /* game mode */
    unsigned char pad_6d[8];
    signed char unk_75;         /* non-zero: the second answer is selected */
} GameState;

extern GameState *g_473580;

extern Unk40cd30 g_517650;      /* roles of these widgets' types not established */
extern Unk40cd30 g_517694;      /* the question */
extern Unk4323f0 g_51763c;
extern Unk4323f0 g_5176b8;      /* first answer */
extern Unk4323f0 g_5176f8;      /* second answer */
extern unsigned char g_517738;  /* 0 entering, 1 choosing, 2 leaving */
extern unsigned char g_517739;  /* slide animation handle */

void sub_40cca0(Unk40cd30 *w, short offset, int flags);
void sub_40cd30(Unk40cd30 *w, Unk40cd30 *style, int a, int b, int x, int y, int width, int height);
void sub_40cda0(const char *text, Unk40cd30 *w, int flags);
void sub_41d3b0(int sound, int flags);
void sub_4323c0(Unk4323f0 *w, short x, short y);
void sub_4323f0(Unk4323f0 *w, Unk4323f0 *style, int x, int y, int width, int height);
void sub_4328f0(Unk4323f0 *w, int selected, int flags);
void sub_432560(const char *text, Unk4323f0 *w, int flags);
void sub_43c700(int x, int y);
void sub_44ffb0(void);
unsigned short sub_450eb0(void);        /* buttons pressed */
void sub_455190(const char *title, int message, int flags);
int sub_4551e0(void);
void sub_4557c0(int a, int b);
int sub_458010(unsigned char slide);
short sub_458060(unsigned char slide);
void sub_458210(unsigned char *slide, int a, int frames, int from, int to, int b, int c);

void sub_43be70(void);
int sub_43bfa0(void);
int sub_43c100(void);

#endif

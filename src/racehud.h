/* racehud.h - in-race overlay: clock digits, scores, energy bars, text and the
   overlay icon list. Types here are provisional until shared headers exist. */

/* Width and height of a graphic, copied as one unit. */
typedef struct Size {
    unsigned char w;
    unsigned char h;
} Size;

/* 8-byte graphic descriptor, as drawn by sub_40c4e0. */
typedef struct Gfx {
    unsigned short attr;
    unsigned short unk_02;
    unsigned char u;
    unsigned char v;
    Size size;
} Gfx;

typedef struct Pos {
    short x;
    short y;
} Pos;

#define ICON_BOX      0x4000    /* plain box: size and attr are held in the icon */
#define ICON_VISIBLE  0x8000

typedef struct Icon {
    union {
        Gfx *gfx;
        struct {
            Size size;
            unsigned short attr;
        } box;
    } u;
    short x;
    short y;
    unsigned short flags;
    unsigned short pad_0a;
    struct Icon *next;
} Icon;

#define ICON_COUNT 100

typedef struct Car {
    unsigned char pad_000[0x158];
    int unk_158;                    /* non-zero: left out of the ranking sort */
    unsigned char pad_15c[0x16e - 0x15c];
    short unk_16e;                  /* primary ranking key, ascending */
    unsigned char pad_170[2];
    short unk_172;                  /* secondary ranking key, ascending */
    unsigned char pad_174[0x23e - 0x174];
    short unk_23e;                  /* player number */
    unsigned char pad_240[0x27c - 0x240];
    Icon *unk_27c;                  /* this player's HUD icon */
    unsigned short unk_280;         /* state that selects the icon and bar */
    unsigned char pad_282[0x2a8 - 0x282];
} Car;

/* 0x120-byte record; only the icon pointer is used here. */
typedef struct Racer {
    Icon *unk_00;
    unsigned char pad_04[0x11c];
} Racer;

typedef struct PlayerInfo {
    unsigned char pad_00[3];
    unsigned char unk_03;           /* frame offset of the player's icon */
    unsigned char pad_04[12];
} PlayerInfo;

typedef struct GameState {
    unsigned char pad_0000[0x6d];
    char unk_6d;                    /* game mode */
    unsigned char pad_006e[0x29b0 - 0x6e];
    PlayerInfo unk_29b0[8];
} GameState;

/* Indices of the first frame of each graphic group. */
typedef struct GfxIndex {
    unsigned char pad_00[0x20];
    int unk_20;                     /* HUD panels */
    int unk_24;                     /* per-player HUD icon */
    unsigned char pad_28[0x40 - 0x28];
    int unk_40;                     /* font */
    unsigned char pad_44[0x54 - 0x44];
    int unk_54;                     /* score/ranking pips */
} GfxIndex;

extern GameState *g_473580;
extern GfxIndex *g_5940f8;
extern Gfx *g_5934e4;               /* graphic descriptor table */
extern Car g_522b60[];
extern Racer g_543b54[];

extern int g_46e658;
extern char g_46e4d0[];             /* glyph widths, indexed from the start of the font */
extern int g_473560[8];             /* base of each clock digit, most significant first */
extern int g_4734cc;                /* non-zero in the 640x480 mode */
extern int g_4734d8;                /* screen width */
extern int g_4734dc;                /* screen height */

extern Icon g_4d0a00[ICON_COUNT];
extern int g_50d2ac;
extern int g_50d2b4;                /* number of cars */
extern int g_50d2cc;
extern int g_50d2f8;                /* non-zero for team play */
extern int g_50d31c;                /* number of players */
extern int g_50d608;                /* number of sides shown on the HUD */
extern Icon *g_50d60c;              /* free icons */
extern Icon *g_50d610;              /* icons in use */
extern int g_50d614;                /* number of free icons */
extern int g_50d61c;                /* clock is running */
extern int g_50d620;                /* countdown is running */
extern int g_50d628;                /* countdown elapsed time */
extern int g_50d630;                /* countdown limit, 0x7fffffff if none */
extern unsigned char g_50d63c[8];   /* clock digits, as ASCII */
extern unsigned char g_50d644[8];   /* split time digits */
extern unsigned char g_50d64c[8];   /* clock digits at the previous split */
extern Icon *g_50d6bc[8];           /* score pips / ranking icons */
extern Icon *g_50d7bc;              /* "this is you" ranking marker */
extern short g_50d7c0[8];           /* score of each side */
extern int g_50d7d0;                /* pips needed to win */
extern int g_50d7d4;
extern int g_50d7d8;
extern short g_50d7e0[8];           /* car numbers in ranking order */
extern int g_50d7f0[8][24];         /* state of each side's pips */
extern int g_50daf0[8];             /* side's panel is on the right */
extern short g_50db10[8];           /* energy bar: shown value */
extern short g_50db20[8];           /* energy bar: length */
extern short g_50db30[8];           /* energy bar: style */
extern int g_50db40;                /* number of glyph icons */
extern Icon *g_543970[60];          /* glyph icons */
extern int g_592df8;                /* the local player's car */

void sub_40c4e0(Gfx *gfx, short x, short y, int unk);
void sub_41d070(short sound, int unk, short note, short volume, void *source);
void sub_4269c0(int colour_a, int colour_b, Icon *icon, short unk);
void sub_426a60(short pip, short side, int down);
void __cdecl sub_462a20(int code); /* C runtime _exit */

void sub_41fe20(int ticks);
void sub_420410(int pip, int side, int state);
void sub_420230(void);
void sub_420600(void);
void sub_420a40(int player, int length, int value, int style);
void sub_420ad0(char *text, short x, short y, int unk);
Icon *sub_420cd0(unsigned short frame, Pos *pos, unsigned short flags);
void sub_420e40(Icon *icon, short x, short y);
void sub_420eb0(Icon *icon);

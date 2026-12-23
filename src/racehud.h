/* racehud.h - in-race overlay: clock digits, scores, energy bars, text and the
   overlay icon list. Types here are provisional until shared headers exist. */

/* Width and height of a graphic, copied as one unit. */
typedef struct Size {
    unsigned char w;
    unsigned char h;
} Size;

/* 8-byte graphic descriptor, as drawn by sub_40c4e0. A box sets only the low
   half (the colour) of attr. */
typedef struct Gfx {
    union {
        unsigned int all;
        unsigned short colour;
    } attr;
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
/* The game's globals from 0x50d2ac on behave as one object: the compiler
   reloads a count after storing to an array element (sub_420230, sub_420190,
   sub_420250), which it does not do for separate variables. The start and the
   end of the object are not known yet. */
typedef struct HudState {
    int unk_000;
    unsigned char pad_004[0x4];
    int unk_008;                        /* number of cars */
    unsigned char pad_00c[0x14];
    int unk_020;
    unsigned char pad_024[0x28];
    int unk_04c;                        /* non-zero for team play */
    unsigned char pad_050[0x20];
    int unk_070;                        /* number of players */
    unsigned char pad_074[0x2e8];
    int unk_35c;                        /* number of sides shown on the HUD */
    Icon *unk_360;                      /* free icons */
    Icon *unk_364;                      /* icons in use */
    int unk_368;                        /* number of free icons */
    unsigned char pad_36c[0x4];
    int unk_370;                        /* clock is running */
    int unk_374;                        /* countdown is running */
    unsigned char pad_378[0x4];
    int unk_37c;                        /* countdown elapsed time */
    unsigned char pad_380[0x4];
    int unk_384;                        /* countdown limit, 0x7fffffff if none */
    unsigned char pad_388[0x8];
    unsigned char unk_390[8];           /* clock digits, as ASCII */
    unsigned char unk_398[8];           /* split time digits */
    unsigned char unk_3a0[8];           /* clock digits at the previous split */
    unsigned char pad_3a8[0x68];
    Icon *unk_410[8];                   /* score pips / ranking icons */
    unsigned char pad_430[0xe0];
    Icon *unk_510;                      /* "this is you" ranking marker */
    short unk_514[8];                   /* score of each side */
    int unk_524;                        /* pips needed to win */
    int unk_528;
    int unk_52c;
    unsigned char pad_530[0x4];
    short unk_534[8];                   /* car numbers in ranking order */
    int unk_544[8][24];                 /* state of each side's pips */
    int unk_844[8];                     /* side's panel is on the right */
    short unk_864[8];                   /* energy bar: shown value */
    short unk_874[8];                   /* energy bar: length */
    short unk_884[8];                   /* energy bar: style */
    int unk_894;                        /* number of glyph icons */
} HudState;

extern HudState g_50d2ac;
extern Icon *g_543970[60];          /* glyph icons */
extern int g_592df8;                /* the local player's car */

void sub_40c4e0(Gfx *gfx, short x, short y, int unk);
void sub_41d070(short sound, int unk, short note, short volume, void *source);
void sub_4269c0(int colour_a, int colour_b, Icon *icon, short unk);
void sub_426a60(int pip, short side, int down);
void __cdecl sub_462a20(int code); /* C runtime _exit */

void sub_41fe20(int ticks);
void sub_420410(int pip, int side, int state);
void sub_420230(void);
void sub_420600(void);
void sub_420a40(int player, int length, int value, int style);
void sub_420ad0(char *text, short x, short y, int unk);
Icon *sub_420cd0(unsigned short frame, Pos *pos, unsigned short flags);
void sub_420e40(Icon *icon, int x, int y);
void sub_420eb0(Icon *icon);

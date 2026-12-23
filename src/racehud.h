/* racehud.h - in-race overlay: clock digits, scores, energy bars, text and the
   overlay icon list. Types here are provisional until shared headers exist. */

/* Width and height of a graphic, copied as one unit. */
typedef struct Size
{
    unsigned char w;
    unsigned char h;
} Size;

/* 8-byte graphic descriptor, as drawn by sub_40c4e0. A box sets only the low
   half (the colour) of attr. */
typedef struct Gfx
{
    union
    {
        unsigned int all;
        unsigned short colour;
    } attr;
    unsigned char u;
    unsigned char v;
    Size size;
} Gfx;

typedef struct Pos
{
    short x;
    short y;
} Pos;

#include "car.h"
#include "game.h"

#define ICON_BOX      0x4000    /* plain box: size and attr are held in the icon */
#define ICON_VISIBLE  0x8000

typedef struct icon_s
{
    union
    {
        Gfx *gfx;
        struct
        {
            Size size;
            unsigned short attr;
        } box;
    } u;
    short x;
    short y;
    unsigned short flags;
    unsigned short unk_0a;
    struct icon_s *next;
} Icon;

#define ICON_COUNT 100

typedef struct Racer
{
    Icon *unk_00;
    unsigned char unk_04[0x11c];
} Racer;

/* Indices of the first frame of each graphic group. */
typedef struct GfxIndex
{
    unsigned char unk_00[0x20];
    int unk_20;                     /* HUD panels */
    int unk_24;                     /* per-player HUD icon */
    unsigned char unk_28[0x40 - 0x28];
    int unk_40;                     /* font */
    unsigned char unk_44[0x54 - 0x44];
    int unk_54;                     /* score/ranking pips */
} GfxIndex;

extern GfxIndex *g_5940f8;
extern Gfx *g_5934e4;               /* graphic descriptor table */
extern Racer g_543b54[];

extern char g_46e4d0[];             /* glyph widths, indexed from the start of the font */
extern int g_473560[8];             /* base of each clock digit, most significant first */
extern int g_4734cc;                /* non-zero in the 640x480 mode */
extern int g_4734d8;                /* screen width */
extern int g_4734dc;                /* screen height */

extern Icon g_4d0a00[ICON_COUNT];
/* The game's globals from 0x50d2ac on behave as one object: the compiler
   reloads a count after storing to an array element (sub_420230, sub_420190,
   sub_420250), which it does not do for separate variables. The start and the
   end of the object are not known yet.
   TODO: this overlaps g_carCount (car.h, 0x50d2b4); the shared globals need to
   move into one struct. */
typedef struct HudState
{
    int unk_000;
    unsigned char unk_004[0x4];
    int unk_008;                        /* number of cars */
    unsigned char unk_00c[0x14];
    int unk_020;
    unsigned char unk_024[0x28];
    int unk_04c;                        /* non-zero for team play */
    unsigned char unk_050[0x20];
    int unk_070;                        /* number of players */
    unsigned char unk_074[0x2e8];
    int unk_35c;                        /* number of sides shown on the HUD */
    Icon *unk_360;                      /* free icons */
    Icon *unk_364;                      /* icons in use */
    int unk_368;                        /* number of free icons */
    unsigned char unk_36c[0x4];
    int unk_370;                        /* clock is running */
    int unk_374;                        /* countdown is running */
    unsigned char unk_378[0x4];
    int unk_37c;                        /* countdown elapsed time */
    unsigned char unk_380[0x4];
    int unk_384;                        /* countdown limit, 0x7fffffff if none */
    unsigned char unk_388[0x8];
    unsigned char unk_390[8];           /* clock digits, as ASCII */
    unsigned char unk_398[8];           /* split time digits */
    unsigned char unk_3a0[8];           /* clock digits at the previous split */
    unsigned char unk_3a8[0x68];
    Icon *unk_410[8];                   /* score pips / ranking icons */
    unsigned char unk_430[0xe0];
    Icon *unk_510;                      /* "this is you" ranking marker */
    short unk_514[8];                   /* score of each side */
    int unk_524;                        /* pips needed to win */
    int unk_528;
    int unk_52c;
    unsigned char unk_530[0x4];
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
void sub_4207f0(car_t *car);
void sub_420a80(car_t *car, int value);
void sub_420a40(int player, int length, int value, int style);
void sub_420ad0(char *text, int x, int y, int unk);
Icon *sub_420cd0(int frame, Pos *pos, short flags);
void sub_420e40(Icon *icon, int x, int y);
void sub_420eb0(Icon *icon);

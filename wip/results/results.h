/* Declarations used by the result screens and the model list. */
#ifndef RESULTS_H
#define RESULTS_H

#include "frontend.h"

/* Best times of one track, one entry per record table. */
typedef struct Best {
    int time;
    char name[12];
} Best;

typedef struct TrackBests {
    Best best[4];
} TrackBests; /* 0x40 */

/* The record tables start where frontend.h has slots[8]; see the report. */
#define TRACK_BESTS ((TrackBests *)&g_473580->slots[8])

extern int g_50D2B4;
extern int g_50D2F8;       /* non-zero in team games */
extern char g_519BD2[];    /* scratch text buffer */
/* The race results screen. Its box columns have to be one object: the
   compiler reaches one set from a pointer into the other. */
typedef struct ResultsScreen {
    TextBox title[3];          /* 519DF8 */
    TextBox drivers[3][8];     /* 519E64: position, name, value */
    u8 field_3CC[0x50];
    int points[8];             /* 51A214: points still to be counted */
    TextBox totals[3][8];      /* 51A234 */
    u8 offsetTween;            /* 51A594 */
    u8 pointTween;             /* 51A595 */
    s8 row;                    /* row whose points are being counted */
    s8 wait;                   /* frames until the next point */
    u8 state;                  /* step of the points animation */
} ResultsScreen;

extern ResultsScreen g_519DF8;
extern char *g_473A28[];   /* finishing position names */

int sub_414CA0(void);
void sub_416780(void);
void sub_417350(int screen, int fade, int sound);
void sub_41CE00(void);
void sub_41C800(void);
void sub_41D070(int sound, int a, int b, int volume, int c);
char *sub_45C990(int track);
int sub_45CCB0(int track);
int sub_45C840(int track);

/* results.c */
void sub_41AA40(TextBox (*boxes)[8], int screen, s16 x);
void sub_41AAB0(TextBox (*boxes)[8], int i, int screen, s16 x);
void sub_41B230(int i, s16 points);
u8 sub_41B760(void);

/* models.c */
void sub_41B780(void);

#endif

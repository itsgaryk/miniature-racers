/* Results table: entry sorting, time formatting and best times. */
#ifndef TABLE_H
#define TABLE_H

#define TIME_NONE 0x7fffffff

typedef struct Entry {          /* one row, 16 bytes */
    int unk_0;                  /* sort key, shown as a time */
    int unk_4;
    unsigned char unk_8;
    unsigned char unk_9;
    unsigned char unk_a;        /* car number; bit 0 ignored in pairs */
    unsigned char pad_b[5];
} Entry;

typedef struct CarSlot {        /* 0x510 bytes; where the record starts is not known */
    unsigned short unk_0;       /* 0x43a from the game state */
    unsigned short unk_2;
    unsigned char pad_4[0x50c];
} CarSlot;

typedef struct CourseTimes {    /* 0x40 bytes */
    int unk_0;                  /* 0x2a28 from the game state */
    unsigned char pad_4[0xc];
    int unk_10;
    unsigned char pad_14[0xc];
    int unk_20;
    unsigned char pad_24[0xc];
    int unk_30;
    unsigned char pad_34[0xc];
} CourseTimes;

/* Provisional view of the game state; only the members used here. */
typedef struct GameState {
    unsigned char pad_0[0x6b];
    char unk_6b;
    signed char unk_6c;         /* game mode */
    char unk_6d;
    unsigned char pad_6e[4];
    signed char unk_72;         /* course */
    unsigned char pad_73[0x3c7];
    CarSlot unk_43a[5];         /* count not established */
    unsigned char pad_1d8a[0xbea];
    unsigned char unk_2974;
    unsigned char unk_2975;
    unsigned char pad_2976[8];
    unsigned short unk_297e[19];
    int unk_29a4;
    Entry unk_29a8[8];          /* count not established */
    CourseTimes unk_2a28[1];
} GameState;

extern GameState *g_473580;
extern int g_50d2b4;            /* number of entries */

int sprintf(char *buf, const char *format, ...);
int sub_45cc20(int a, int b);

typedef int (*CompareFn)(void *a, void *b);

void sub_43c830(int base, int count, unsigned int size, CompareFn compare);
int sub_43c8f0(Entry *a, Entry *b);
int sub_43c900(Entry *a, Entry *b);
int sub_43c910(Entry *a, Entry *b);
int sub_43c960(Entry *a, Entry *b);
int sub_43c9b0(Entry *a, Entry *b);
int sub_43c9c0(Entry *a, Entry *b);
int sub_43c9d0(Entry *a, Entry *b);
int sub_43cb60(Entry *a, Entry *b);
void sub_43c9e0(void);
void sub_43ca40(void);
void sub_43ca70(void);
void sub_43caa0(void);
void sub_43cad0(void);
void sub_43cb00(void);
void sub_43cb30(void);
void sub_43cba0(void);
void sub_43cbd0(char *src, char *dst);
void sub_43cbf0(int time, char *buf);
int sub_43cc70(void);

#endif

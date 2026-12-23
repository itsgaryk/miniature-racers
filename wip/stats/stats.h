/* Declarations used by the stats and results screens. */
#ifndef STATS_H
#define STATS_H

typedef struct Record {
    int time;
    char name[12];
} Record; /* 0x10 */

typedef struct TrackInfo {
    char *name;
    int field_4[4];
} TrackInfo; /* 0x14 */

/* The record table is the member of GameState after its race slots; frontend.h
   does not have it yet. */
typedef struct RecordState {
    u8 field_0[0x2A28];
    Record records[43][4];
} RecordState;

#define g_records (((RecordState *)g_473580)->records)

#define NO_TIME 0x7FFFFFFF

extern TrackInfo g_46C5E0[];
extern TextBox g_517694;
extern TextBox g_5176B8;
extern TextBox g_5176DC;
extern TextBox g_517700[4][3];
extern Panel g_5178B0;
extern Panel g_5178F0;
extern Panel g_517930;
extern u8 g_517970;          /* stats screen state */
extern s8 g_517971;          /* first track shown */
extern u8 g_517972;          /* heading tween */
extern u8 g_517973[4];       /* row tweens */
extern int g_517690;
extern int g_5191A0;
extern int g_5191CC;
extern u8 g_520084;          /* which table is shown */
extern int g_51763C;         /* fonts */
extern int g_517650;

void sub_422730(int key, void *src, u16 length, void *dst);
void sub_42C620(void);
void sub_42CA20(int time, u8 track, u8 laps, int testDrive, u8 value, char *out);
void sub_42CB40(Record *record, char *out);
void sub_43CBD0(char *src, char *dst);
void sub_43CBF0(int time, char *out);
void sub_44FDE0(int arg);
void sub_44FFB0(void);
void sub_452800(u8 *data, u16 length, char *out);

#endif

/* raceflow.c: between races (standings, knockout bracket, next screen). The file name is a guess.
   Include files.h first. */

#define ENTRIES		64		/* size of GameState.entries */
#define TIME_NONE	0x7fffffff

/* shared: move to common headers */
typedef struct {
	unsigned char unknown_0[0x14];
} Texture;

typedef struct {
	unsigned char unknown_0[0x24];
} Sprite;

typedef struct {
	short x, y, z, pad;
} SVector;

typedef struct {
	long x, y, z;
} Vector;

typedef struct {
	short m[3][3];
	long t[3];
} Matrix;

typedef struct {
	unsigned char unknown_0[0x1A98];
} Scene;

typedef struct {
	long x, y;
} Pair;

#pragma pack(push, 2)		/* the two longs after the nine shorts are not aligned */
typedef struct {
	long first[3];
	long second[3];
	short values[9];
	long other[2];
} SavedSettings;
#pragma pack(pop)

/* shared: move to common headers. One of the eight drivers. */
typedef struct {
	unsigned char unknown_0[0x368];
	unsigned short races;
	unsigned short wins;
	unsigned char unknown_36C[0x510 - 0x36C];
} Racer;

/* shared: move to common headers. One line of the standings. */
typedef struct {
	long best;
	long time;
	unsigned char rank;		/* 1 is first */
	unsigned char place;		/* 0 for the winner (guess) */
	unsigned char racer;
	unsigned char unknown_B[5];
} Entry;

/* shared: move to common headers */
typedef struct {
	unsigned char unknown_0[0x64];
	signed char field_64;
	unsigned char unknown_65[5];
	signed char playerCount;		/* 6A */
	signed char field_6B;
	signed char mode;			/* 6C */
	signed char field_6D;
	unsigned char unknown_6E[6];
	unsigned char field_74;
	unsigned char unknown_75[0xCC - 0x75];
	Racer racers[8];			/* CC */
	unsigned char unknown_294C[0x2974 - 0x294C];
	unsigned char field_2974;
	unsigned char field_2975;
	unsigned char unknown_2976;
	unsigned char field_2977;
	unsigned char unknown_2978[0x2986 - 0x2978];
	unsigned char field_2986;
	unsigned char unknown_2987;
	unsigned char startRacers[8];		/* 2988 */
	unsigned char entrants[8];		/* 2990: knockout bracket, 0x80 marks a bye */
	unsigned char semifinalists[4];		/* 2998 */
	unsigned char finalists[2];		/* 299C */
	unsigned char champion;			/* 299E */
	unsigned char unknown_299F[2];
	signed char round;			/* 29A1 */
	signed char match;			/* 29A2 */
	unsigned char field_29A3;
	long field_29A4;
	Entry entries[ENTRIES];			/* 29A8 */
} GameState;

extern GameState *g_473580;

extern long g_46da48;
extern long g_4734d8, g_4734dc;
extern char g_474000[], g_474100[], g_474188[], g_474210[];
extern Scene g_4f7310;
extern long g_50d2a0, g_50d2ac, g_50d2b4, g_50d2f4, g_50d2f8;
extern SavedSettings g_519ba0;
extern Pair g_50d594[3];
extern short g_50d5ac[9];
extern long g_50d5be, g_50d5c2;
extern Texture g_51763c, g_517650, g_517664, g_517678;
extern void *g_51768c;
extern long g_519b6c, g_519b70, g_519b74;
extern Scene g_519b78;
extern unsigned short g_519b9c;
extern ImagePos *g_519c4c;
extern Sprite g_519d0c, g_519d4c, g_519dd4, g_519df8, g_519e1c, g_519e40;
extern Sprite g_519e64[24];
extern Sprite g_519f84, g_519fa8, g_51a0a4, g_51a0c8;
extern ImagePos *g_51a1c4;
extern ImagePos *g_51a1c8;
extern unsigned short g_51a1cc;
extern unsigned char g_51a1ce;
extern long g_51a1e4;
extern signed char g_51a210;
extern long g_51a214[8];
extern Pair g_51a234[64];
extern unsigned char g_51a27d;
extern signed char g_51a660;
extern unsigned char g_51a663;
extern unsigned short g_51a664;
extern unsigned char g_51af90;
extern signed char g_51b5d8;
extern ImagePos *g_51b5dc;
extern unsigned char g_51b5e5, g_51b5e6, g_51b5e7;
extern unsigned short g_51b608;
extern unsigned char g_51b60a;
extern unsigned char g_51b60d;
extern unsigned char g_51b60e;
extern signed char g_51b610;
extern long g_51b614;
extern long g_51b61c;
extern unsigned char g_592e24, g_592e25;

void sub_4085f0(void);
char __fastcall sub_409870(int which);
int sub_409b00(void);
void __fastcall sub_40cb80(ImagePos *pos, Texture *texture, char *data, int count);
void __fastcall sub_40cd30(Sprite *sprite, Texture *texture, int a, int b, int x, int y, int w, int h);
void sub_41b780(void);
int __fastcall sub_41c380(int sound, SVector *a, SVector *b, int c, int d, int e);
void __fastcall sub_41d070(int a, int b, int c, int d, int e);
void __fastcall sub_4323e0(ImagePos *pos);
void __fastcall sub_4323f0(Sprite *sprite, Texture *texture, int x, int y, int w, int h);
void __fastcall sub_427c60(int a, int b, int c);
void __fastcall sub_427c80(int a, int b, int c);
void __fastcall sub_427ca0(int a, int b, int c);
void __fastcall sub_427cc0(int a, int b, int c);
void __fastcall sub_43c1b0(ImagePos *info, int alpha, int x, int y);
void __fastcall sub_43c700(int x, int y);
void sub_43c9e0(void);
void sub_43ca40(void);
void sub_43ca70(void);
void sub_43caa0(void);
void sub_43cad0(void);
void sub_43cb00(void);
void sub_43cb30(void);
void sub_43cba0(void);
int sub_43cc70(void);
void __fastcall sub_448f80(int x, int y);
void __fastcall sub_449130(SVector *in, Matrix *matrix, Pair *out);
void __fastcall sub_4494f0(Scene *scene, Vector *translation);
void __fastcall sub_4495b0(SVector *rotation, void *out);
void __fastcall sub_455190(int a, int text, int b);
void __fastcall sub_4557c0(int a, int b);
int __fastcall sub_458010(int id);
int __fastcall sub_458060(int id);
void __fastcall sub_458210(unsigned char *id, int a, int b, int c, int d, int e, int f);
void sub_458410(void);
void __fastcall sub_45b890(unsigned char *p);
unsigned char __fastcall sub_45b6c0(int value);
int __fastcall sub_45c840(int value);
void __fastcall sub_45ca40(Racer *racer, int a, int b, int c);
int sub_45ccc0(void);
int sub_45ccd0(void);
void __fastcall sub_45ce60(int value);
void __fastcall sub_45eed0(long sound, int flag);
void __fastcall sub_416780(void);
unsigned short __fastcall sub_4166d0(short *out);
void __fastcall sub_417350(int a, int b, int c);
void sub_417560(void);
unsigned char sub_417590(void);

void sub_414c80(void);
int sub_414ca0(void);
void sub_414cc0(void);
void __fastcall sub_414d90(int sound);
void sub_414de0(void);
int __fastcall sub_414e60(long *place);
void sub_414f50(void);
void sub_414f70(void);
void sub_414fa0(void);
void sub_415040(void);
void __fastcall sub_4151b0(int unused);
void __fastcall sub_415230(ImagePos *info, int unused);
void __fastcall sub_415280(int a, int b);
void sub_415400(void);
void sub_415420(void);
void sub_415440(void);
void sub_415460(void);
void sub_415480(void);
void __fastcall sub_415630(long sound);
void sub_415640(void);
void __fastcall sub_415670(long sound, int delay);
void sub_415690(void);
int sub_4156c0(void);
int sub_415980(void);
void __fastcall sub_415a60(int state);
void __fastcall sub_415aa0(int state);
void __fastcall sub_415af0(int advance);
int __fastcall sub_415e10(int entry);
int __fastcall sub_415e80(int team);
void sub_415ef0(void);
int __fastcall sub_416030(long *best, long *time);
void sub_4160b0(void);
void sub_416100(void);
void sub_416240(void);
void sub_4162e0(void);
void sub_416350(void);
void sub_4163b0(void);
int sub_416430(void);
int sub_416480(void);
int sub_4164a0(void);
void sub_4165e0(void);

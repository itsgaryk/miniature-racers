/*
 * Application window, message loop and frame timing, plus the car states that are
 * laid out in the same part of the executable.
 */
#ifndef PLATFORM_WINDOW_H
#define PLATFORM_WINDOW_H

#include <windows.h>
#include <ddraw.h>

/* menu command identifiers (names are guesses) */
#define IDM_TOGGLE_9C46		0x9c46
#define IDM_HIGH_RES		0x9c47

/* shared: move to common headers */
typedef struct Sprite {
	char unknown_00[0x5c];
	short field_5C;
	char unknown_5E[0x6];
	short field_64;
	char unknown_66[0x30];
	short field_96;
} Sprite;

/* per-state data of a car; which member is live follows from Car.state */
typedef union CarStateData {
	struct {				/* state 1 */
		Sprite *sprite;
		char unknown_04[0x2];
		short timer;
		short size;
	} state1;
	struct {				/* state 6 */
		Sprite *sprite;
		short spin;
		short spriteSize;
		char unknown_08[0x2];
		short timer;
		short scale;
		short sound;
		short frameDelay;
		short frame;
	} state6;
	struct {				/* states 7 and 8: fly to a point */
		short phase;
		short angle;
		short speed;
		short timer;
		long targetZ;
		short velocity[3];
	} fly;
	struct BounceState {			/* state 3: bouncing */
		char unknown_00[0x2];
		short time;
		short step;
		short count;
		short accel;
		short velocity;
		short height;
		char unknown_0E[0x2];
		long z;
		long sinkSpeed;
	} bounce;
	struct FallState {			/* state 9 */
		short time;
		short impact;
		short angle;
		char unknown_06[0x2];
		long height;
		long z;
		int field_1A8;
	} state9;
	char unknown_198[0x18];
} CarStateData;

/* shared: move to common headers */
typedef struct Car {
	long x;					/* 8.8 fixed point */
	long y;
	long z;
	char unknown_0C[0x10];
	int field_1C;
	char unknown_20[0x8];
	int field_28;
	char unknown_2C[0x10];
	short field_3C;
	short field_3E;
	short field_40;
	char unknown_42[0x16];
	char matrix_58[0x3c];
	int field_94;
	int field_98;
	char unknown_9C[0x4c];
	short angle[3];
	char unknown_EE[0x2];
	long pos[3];			/* x, y, z in whole units */
	char unknown_FC[0x8];
	Sprite *sprite;
	char unknown_108[0x8];
	char field_110[0x28];
	short field_138;
	char unknown_13A[0x56];
	short state;
	char unknown_192[0x6];
	CarStateData u;
	char unknown_1B0[0x48];
	int field_1F8;
	char unknown_1FC[0x20];
	long scale;
	char unknown_220[0x1e];
	short index;
	char unknown_240[0x44];
	int field_284;
} Car;

/* shared: move to common headers; the main game object */
typedef struct Game {
	char unknown_000[0x1c];
	long field_1C;
	char unknown_020[0x34];
	int field_54;
	char unknown_058[0x14];
	short field_6C;
	char unknown_06E[0x4a];
	int field_B8;
	char unknown_0BC[0x2c];
	int field_E8;
	char unknown_0EC[0x8];
	int field_F4;
	char unknown_0F8[0x60];
	int field_158;
	char unknown_15C[0x68];
	int field_1C4;
	char unknown_1C8[0x70];
	int field_238;
	char unknown_23C[0x12c];
	int field_368;
	char unknown_36C[0x58];
	short field_3C4;
	short field_3C6;
} Game;

/* shared: move to common headers */
typedef struct Unknown5940F8 {
	char unknown_00[0x4];
	int field_04;
	char unknown_08[0x3c];
	int field_44;
} Unknown5940F8;

/* shared: move to common headers */
typedef struct Unknown473580 {
	char unknown_00[0x6d];
	char field_6D;
	char field_6E;
} Unknown473580;

/* shared: move to common headers; an outgoing network message */
typedef struct NetMessage {
	char unknown_00[0x4];
	char car;
	char sound;
	unsigned char volume;
} NetMessage;

/* PlayStation-style vector and matrix */
typedef struct SVector {
	short vx, vy, vz, pad;
} SVector;

typedef struct Matrix {
	short m[3][3];
	long t[3];
} Matrix;

typedef struct Placement {
	SVector rotation;
	SVector position;
} Placement;

extern Game g_50d1c4;
extern Unknown5940F8 *g_5940f8;
extern Unknown473580 *g_473580;
extern NetMessage *g_58fcd4;
extern int g_46e658;
extern int g_592df8;
extern short g_592e00;
extern int g_592b08;
extern long g_58f864;
extern int g_4cc7b0;
extern int g_4c72f4;
extern int g_4734cc;
extern int g_4734d0;
extern int g_4734f0;
extern char g_4734f8[];
extern char g_5445a0[];
extern int g_590e24;
extern LPDIRECTDRAWSURFACE g_4c7264;
extern LPDIRECTDRAWSURFACE g_4c7268;

extern int g_47bdcc;

void sub_404d40(int a);
Sprite *sub_408630(short id, long *pos, short *offset, short width, short height, unsigned char *colour,
	int a, int b, int c);
void sub_408cd0(Sprite *sprite, short frame);
void sub_408e80(Sprite *sprite, short width, short height);
void sub_408f00(Sprite *sprite);
void sub_409f80(int a);
void sub_40c960(void);
void sub_40c9c0(int width, int height);
void sub_40ca10(unsigned char *pixels, int pitch);
void sub_40ca80(unsigned char *pixels, int pitch);
int sub_40cb20(unsigned char *pixels, int pitch);
void sub_40da10(Car *car);
void sub_40da20(Car *car);
void sub_410040(Car *car, char *a);
int sub_4133d0(void);
void sub_41d070(int sound, int car, int pitch, int volume, long *pos);
short sub_41d140(int a, int b, int car, int pitch, int volume, long *pos);
void sub_41d350(short handle, int car);
void sub_422900(void);
void sub_422ab0(void);
void sub_423090(void);
int sub_423190(void);
void sub_423270(void);
void sub_423c20(void);
void sub_423dd0(void);
void sub_427060(Car *car);
void sub_427670(Car *car);
int sub_429550(int angle);
void sub_43a3f0(int type);
void sub_43cd20(Car *car);
void sub_440ca0(HWND window, HINSTANCE instance);
void sub_440ea0(void);
void sub_441a80(void);
int sub_441b00(HWND window, HINSTANCE instance, int hasArguments);
void sub_441f60(void);
void sub_441fa0(void);
void sub_441fe0(void);
void sub_442230(void);
void sub_442340(int a, int b, int c);
void sub_442ae0(int width, int height);
void sub_442c10(void);
int sub_442d60(void);
int sub_443440(void);
void sub_443490(void);
void sub_443f40(void);
void sub_444190(int a);
void sub_444d40(Car *car);
void sub_4473c0(void);
int sub_447760(void);
void sub_447770(void);
void sub_448fa0(Matrix *matrix);
void sub_448fe0(Matrix *matrix);
void sub_4491c0(void *a, void *b, int c);
void sub_4495b0(SVector *rotation, Matrix *matrix);
void sub_449870(void *matrix, long *scale);
void sub_44a7c0(void *source, void *matrix);
void sub_44d680(long *pos, int a);
void sub_450bf0(WPARAM key);
void sub_450ca0(WPARAM key);
void sub_4578d0(Game *game, int a, int b, int c, int d);
void sub_45c5f0(void);
void sub_45c630(void);
int sub_45ccc0(void);
void sub_45cce0(void);
void sub_45cd10(void);
void sub_45d060(int a);
void sub_45dfa0(Car *car);
void sub_45f190(HWND window);
void sub_45f290(WPARAM wParam, LPARAM lParam);
void sub_45f2c0(void);

void sub_43d740(Car *car);
void sub_43d7b0(Car *car);
void sub_43d820(Car *car);
void sub_43d840(Car *car);
void sub_43d8f0(Car *car);
void sub_43da20(Car *car);
void sub_43da60(Car *car);
void sub_43dad0(Car *car);
void sub_43dba0(Car *car);
void sub_43dbd0(Car *car, int speed);
void sub_43dc50(Car *car);
void sub_43dcb0(Car *car);
void sub_43dd50(Car *car);
void sub_43dd80(Car *car);
void sub_43dec0(Car *car);
void sub_43e1d0(Car *car);
void sub_43e1f0(int unused, Placement *placement, void *a, int b);
void sub_43e270(Car *car);
void sub_43e3b0(Car *car);
void sub_43e630(Car *car);
int sub_43e650(HINSTANCE instance, HINSTANCE previous, int show, LPSTR commandLine);
void sub_43e8d0(int open);
int sub_43e910(void);
void sub_43e940(void);
void sub_43ebf0(void);
void sub_43ec00(int width, int height);
void sub_43ec80(void);
LRESULT CALLBACK sub_43ec90(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

#endif

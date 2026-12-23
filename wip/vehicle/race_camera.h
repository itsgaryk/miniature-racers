/* The race camera. */
#ifndef RACE_CAMERA_H
#define RACE_CAMERA_H

#include "vehicle.h"

/* Camera ------------------------------------------------------------------ */

/* A value that accelerates to a new setting over a number of frames. */
typedef struct Ease {
    int value;       /* 8.8 */
    int speed;
    int accel;
    s16 turnFrame;
    s16 endFrame;
    int active;
} Ease; /* 0x14 */

typedef struct Camera {
    s16 field_0;     /* rotation */
    s16 field_2;
    s16 field_4;
    s16 field_6;
    int field_8;     /* offset from the point looked at */
    int field_C;
    int field_10;    /* height */
    int field_14;    /* point looked at */
    int field_18;
    int field_1C;
    int field_20;
    int field_24;
    int field_28;
    int field_2C;    /* point followed */
    int field_30;
    int field_34;
    u8 field_38[0x1C];
    int field_54;
    int field_58;
    int field_5C;
    int field_60;
    int field_64;    /* angle */
    int field_68;    /* distance */
    u16 field_6C;    /* current preset */
    u8 field_6E[0xA];
    Ease field_78;   /* distance */
    Ease field_8C;   /* height */
    Ease field_A0;   /* angle */
    s16 field_B4;    /* frame of the movement */
    s16 field_B6;
    int field_B8;
    int field_BC;
    int field_C0;
} Camera; /* 0xC4 */

typedef struct CameraView {
    s16 field_0;
    s16 field_2;
    s16 field_4;
    s16 field_6;
    int field_8;
    int field_C;
    int field_10;
} CameraView;

typedef struct CameraPreset {
    s16 angle;
    s16 distance;
    s16 height;
} CameraPreset;

/* A point that moves to a target over a number of frames. */
typedef struct Mover {
    int x;
    int y;
    int z;
    int posX;        /* 8.8 */
    int posY;
    int posZ;
    int targetX;
    int targetY;
    int targetZ;
    int speedX;
    int speedY;
    int speedZ;
    s16 accelX;
    s16 accelY;
    s16 accelZ;
    s16 field_36;
    s16 mode;
    s16 frames;
    s16 turnFrame;
    s16 field_3E;
    int active;
} Mover; /* 0x44 */

typedef struct MovingObject {
    u8 field_0[0x14];
    Mover move;
} MovingObject;

void sub_457B00(Camera *camera);
extern int g_50D378;
extern int g_50D448;
void sub_4574D0(Camera *camera);
extern int g_50D380;
extern int g_50D384;
void sub_4579F0(int angle, Ease *ease, s16 frames);
extern int g_50D39C;
int sub_457B60(Ease *ease, Camera *camera);
void sub_4579A0(Camera *camera, s16 distance, s16 height, s16 angle);
extern int g_50D388;
extern int g_50D398;
void sub_4577A0(Camera *camera, u16 preset);
void sub_457A20(int target, Ease *ease, s16 frames);
extern int g_50D454;
extern Mover g_50D1D8;
extern int g_50D2E0;
extern CameraPreset g_4D1040[];
void sub_457C70(Camera *camera, int x, int y, int z);
int sub_429670(int x, int y);        /* angle of a vector */
extern int g_50D37C;
extern int g_50D38C;
extern int g_50D390;
void sub_457740(Camera *camera);
extern int g_50D374;
void sub_4575B0(Camera *camera);
int sub_429750(int value);           /* square */
void sub_4576C0(Camera *camera, CameraView *view);
int sub_429710(int value);           /* square root */
extern int g_50D3D0;         /* how far the camera lags before it follows */
int sub_429760(int x, int y);        /* squared length */
int sub_448F40(int value);
void sub_457E20(int x, int y, int z, int mode, int frames);
void sub_4578D0(Camera *camera, s16 distance, s16 height, s16 angle, s16 frames);
int sub_457BC0(Ease *ease, int value);
int sub_449510(int x, int y);        /* angle of a vector */

#endif

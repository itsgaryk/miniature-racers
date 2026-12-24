/* racecamera.h -- the camera that follows the race */

#ifndef RACECAMERA_H
#define RACECAMERA_H

#include "race.h"

typedef struct
{
    s16 heading;  /* 0x0 */
    s16 distance; /* 0x2 */
    s16 height;   /* 0x4 */
} cameraPreset_t; /* 0x6 */

#define MAX_VIEWS       100
#define START_VIEW      19  /* the angle of the start camera, probably */

extern cameraPreset_t g_4d1040[MAX_VIEWS];

void sub_4574d0(camera_t *camera);
void sub_4575b0(camera_t *camera);
void sub_4576c0(camera_t *camera, viewPoint_t *view);
void sub_457740(camera_t *camera);
void sub_4577a0(camera_t *camera, u16 preset);
void sub_4578d0(camera_t *camera, s16 distance, s16 height, s16 angle, s16 frames);
void sub_4579a0(camera_t *camera, s16 distance, s16 height, s16 angle);
void sub_4579f0(s32 angle, ease_t *ease, s16 frames);
void sub_457a20(s32 target, ease_t *ease, s16 frames);
void sub_457b00(camera_t *camera);
s32 sub_457b60(ease_t *ease, camera_t *camera);
s32 sub_457bc0(ease_t *ease, s32 value);
void sub_457be0(camera_t *camera, s32 x, s32 y, s32 z);
void sub_457c70(camera_t *camera, s32 x, s32 y, s32 z);
void sub_457e00(s32 mode, s32 frames);
void sub_457e20(s32 x, s32 y, s32 z, s32 mode, s32 frames);
void sub_457f40(camera_t *camera);

#endif

/* camera.h -- the view of the race */

#ifndef CAMERA_H
#define CAMERA_H

#include "geometry.h"

typedef struct
{
    VECTOR      position;           /* 0x00 */
    u8          unk_c[0x54];        /* 0x0c the length is a guess */
} camera_t;                         /* 0x60 */

void sub_4578d0(camera_t *camera, s16 a2, s16 a3, s16 a4, s16 a5);
void sub_457b00(camera_t *camera);

extern camera_t g_50d1c4;

#endif

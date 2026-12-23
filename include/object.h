/* object.h -- 3D objects placed on a track */

#ifndef OBJECT_H
#define OBJECT_H

#include "geometry.h"
#include "sheet.h"

#define MAX_OBJECTS     150

typedef struct object_s
{
    SVECTOR     rotation;           /* 0x00 */
    SVECTOR     position;           /* 0x08 */
    s32         model;              /* 0x10 number of its OBJT chunk */
    s32         unk_14;             /* 0x14 */
    s32         radius;             /* 0x18 set by the draw code, used by collisions */
    s32         unk_1c;             /* 0x1c scale, 4096 = 1.0, probably */
    struct object_s *next;          /* 0x20 */
    MATRIX      unk_24;             /* 0x24 */
    MATRIX      unk_44;             /* 0x44 */
    sheet_t     *sheet;             /* 0x64 */
    s16         depthBias;          /* 0x68 */
    s16         unk_6a;             /* 0x6a */
    s32         unk_6c;             /* 0x6c */
    s32         unk_70;             /* 0x70 */
    s16         unk_74;             /* 0x74 how far above its position it still collides */
    u8          castsShadow;        /* 0x76 */
    u8          collides;           /* 0x77 */
    void        *unk_78;            /* 0x78 freed with the object */
} object_t;                         /* 0x7c */

extern object_t *g_freeObjects;                 // 0x0050d468
extern object_t *g_objects;                     // 0x0050d46c
extern object_t g_objectPool[MAX_OBJECTS];      // 0x00504f80

#endif

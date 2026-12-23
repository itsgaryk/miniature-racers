/* The models on the menu screens. */
#ifndef MODELS_H
#define MODELS_H

#define MAX_MODELS 100

typedef struct SVec {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec;

typedef struct Matrix {
    s16 m[3][3];
    int t[3];
} Matrix; /* 0x20 */

typedef struct Model {
    u8 field_0[0x40];          /* 4CDCB0: starts with the matrix built from angle */
    SVec angle;                /* 4CDCF0 */
    SVec position;             /* 4CDCF8 */
    int mesh;                  /* index into g_5934E8, -1 when free */
    int field_54;
    s16 field_58;
    s16 field_5A;
    s16 field_5C;
    s16 field_5E;
    int field_60;
    int field_64;
    int next;
    int field_6C;
    u32 *colours;              /* lit colour of every face corner */
} Model; /* 0x74 */

extern Model g_4CDCB0[MAX_MODELS];

int sub_41C380(int mesh, SVec *position, SVec *angle, s16 a, s16 b, int c);

#endif

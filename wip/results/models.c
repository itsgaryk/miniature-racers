/* The list of 3D models drawn on the menu screens. */
#include <stdlib.h>
#include <string.h>
#include "results.h"
#include "models.h"

typedef struct FVec {
    float x;
    float y;
    float z;
} FVec;

typedef struct MeshCorner {
    u16 vertex;
    u16 field_2[5];            /* corner 0: field_2[0] is the face's flags */
} MeshCorner; /* 0xC */

/* Variable-length face record; size is in bytes. */
typedef struct MeshFace {
    u16 size;
    u16 corners;
    MeshCorner corner[4];
} MeshFace;

typedef struct Mesh {
    int field_0;
    int faceCount;
    int field_8;
    int field_C;
    int field_10;
    MeshFace *faces;
} Mesh;

typedef struct Unknown7C {
    int field_0;
    u8 field_4[0x78];
} Unknown7C;

extern int g_4734C8;
extern Unknown7C g_504F94[150];
extern int g_50D45C;           /* first free model */
extern int g_50D460;           /* first model in use */
extern int g_50D464;           /* first model waiting to be freed */
extern Mesh *g_5934E8[];
extern FVec *g_5938E8[];       /* vertices of each mesh */
extern u8 (*g_5940E8)[4];      /* palette of the flat faces */
extern Matrix g_50D4BC;
extern Matrix g_50D47C;        /* light colour matrix */
extern SVec g_50D5BE;          /* back colour */
extern Matrix g_5445A0;
void sub_448FA0(Matrix *matrix);
void sub_448FE0(Matrix *matrix);
void sub_449940(Matrix *matrix, Model *model);
void sub_44A7C0(Matrix *in, Matrix *out);
void sub_4491C0(SVec *normal, Matrix *matrix, int *out);
void sub_4495B0(SVec *angle, Model *matrix);
u32 sub_41B950(SVec *normal, int r, int g, int b);
void sub_41BAE0(SVec *normal, int r, int g, int b, u32 *out);
void sub_41B790(void);
void sub_41B800(int id);
void sub_41B8B0(void);
void sub_41B8E0(int id);
void sub_41BCE0(int mesh, u32 *colours, Model *model, int draw);
void sub_41C2F0(Model *model);

void sub_41B780(void)
{
    sub_41B790();
    sub_41CE00();
}

void sub_41B790(void)
{
    int i;

    for (i = 0; i < MAX_MODELS; i++) {
        g_4CDCB0[i].next = i + 1;
        g_4CDCB0[i].field_6C = -1;
        g_4CDCB0[i].mesh = -1;
        g_4CDCB0[i].field_54 = 0;
    }
    g_50D45C = 0;
    g_4CDCB0[MAX_MODELS - 1].next = -1;
    g_50D460 = -1;
    g_50D464 = -1;
    for (i = 0; i < 150; i++)
        g_504F94[i].field_0 = -1;
}

/* Takes a model out of the used list and queues it for freeing. */
void sub_41B800(int id)
{
    int i;

    if (id == g_50D460) {
        g_50D460 = g_4CDCB0[id].next;
    } else {
        for (i = g_50D460; g_4CDCB0[i].next != id; i = g_4CDCB0[i].next)
            ;
        g_4CDCB0[i].next = g_4CDCB0[id].next;
    }
    g_4CDCB0[id].next = g_50D464;
    g_50D464 = id;
}

/* NONMATCHING: the original keeps -1 in esi across the loop (9 bytes longer). */
void sub_41B8B0(void)
{
    while (g_50D464 != -1)
        sub_41B8E0(g_50D464);
}

/* Frees the first queued model. */
void sub_41B8E0(int id)
{
    if (g_4CDCB0[id].mesh != -1)
        g_4CDCB0[id].mesh = -1;
    if (g_4CDCB0[id].colours) {
        free(g_4CDCB0[id].colours);
        g_4CDCB0[id].colours = 0;
    }
    g_50D464 = g_4CDCB0[id].next;
    g_4CDCB0[id].next = g_50D45C;
    g_50D45C = id;
}

/* One row of the light matrix applied to the lit intensities. */
static __inline int lit(s16 *row, s16 back, int *light)
{
    return (row[0] * light[0] + row[1] * light[1] + row[2] * light[2] + (back << 16)) >> 12;
}

/* Colour of a flat corner under the menu lights. */
/* NONMATCHING: register allocation only (67 bytes, same size). Which registers
   VC4.1 picks changes with the number of declarations in the file. */
u32 sub_41B950(SVec *normal, int r, int g, int b)
{
    int light[3];
    int cr;
    int cg;
    int cb;

    sub_4491C0(normal, &g_5445A0, light);
    if (light[0] < 0)
        light[0] = 0;
    if (light[1] < 0)
        light[1] = 0;
    if (light[2] < 0)
        light[2] = 0;
    cr = lit(g_50D47C.m[0], g_50D5BE.x, light);
    cg = lit(g_50D47C.m[1], g_50D5BE.y, light);
    cb = lit(g_50D47C.m[2], g_50D5BE.z, light);
    if (cr > 0x8000)
        cr = 0x8000;
    if (cg > 0x8000)
        cg = 0x8000;
    if (cb > 0x8000)
        cb = 0x8000;
    if (cr < 0)
        cr = 0;
    if (cg < 0)
        cg = 0;
    if (cb < 0)
        cb = 0;
    r = (r * cr) >> 12;
    g = (g * cg) >> 12;
    b = (b * cb) >> 12;
    if (r > 0xff)
        r = 0xff;
    if (r < 0)
        r = 0;
    if (g > 0xff)
        g = 0xff;
    if (g < 0)
        g = 0;
    if (b > 0xff)
        b = 0xff;
    if (b < 0)
        b = 0;
    return 0xff000000 | (r << 16) | (g << 8) | b;
}

/* Colours of a textured corner: the modulating colour and the highlight. */
/* NONMATCHING: register allocation and order of the high-colour clamps (411 bytes,
   3 shorter); depends on the declarations in the file like sub_41B950. */
void sub_41BAE0(SVec *normal, int r, int g, int b, u32 *out)
{
    int light[3];
    int cr;
    int cg;
    int cb;
    int hr;
    int hg;
    int hb;

    sub_4491C0(normal, &g_5445A0, light);
    if (light[0] < 0)
        light[0] = 0;
    if (light[1] < 0)
        light[1] = 0;
    if (light[2] < 0)
        light[2] = 0;
    cr = lit(g_50D47C.m[0], g_50D5BE.x, light);
    cg = lit(g_50D47C.m[1], g_50D5BE.y, light);
    cb = lit(g_50D47C.m[2], g_50D5BE.z, light);
    if (cr > 0x8000)
        cr = 0x8000;
    if (cg > 0x8000)
        cg = 0x8000;
    if (cb > 0x8000)
        cb = 0x8000;
    if (cr < 0)
        cr = 0;
    if (cg < 0)
        cg = 0;
    if (cb < 0)
        cb = 0;
    r = (r * cr) >> 12;
    g = (g * cg) >> 12;
    b = (b * cb) >> 12;
    hr = r * 2 - 0x100;
    hg = g * 2 - 0x100;
    hb = b * 2 - 0x100;
    if (hr > 0xff)
        hr = 0xff;
    if (hr < 0)
        hr = 0;
    if (hg > 0xff)
        hg = 0xff;
    if (hg < 0)
        hg = 0;
    if (hb > 0xff)
        hb = 0xff;
    if (hb < 0)
        hb = 0;
    r *= 2;
    g *= 2;
    b *= 2;
    if (r > 0xff)
        r = 0xff;
    if (r < 0)
        r = 0;
    if (g > 0xff)
        g = 0xff;
    if (g < 0)
        g = 0;
    if (b > 0xff)
        b = 0xff;
    if (b < 0)
        b = 0;
    out[0] = 0xff000000 | (r << 16) | (g << 8) | b;
    out[1] = (hr << 16) | (hg << 8) | hb;
}

static __inline void toSVec(SVec *out, FVec *in)
{
    out->x = (s16)(in->x * 4096.0f);
    out->y = (s16)(in->y * 4096.0f);
    out->z = (s16)(in->z * 4096.0f);
}

/* Lights every face corner of a model. */
void sub_41BCE0(int mesh, u32 *colours, Model *model, int draw)
{
    Mesh *m = g_5934E8[mesh];
    u16 flags;
    Matrix matrix;
    int r;
    MeshFace *face;
    int b;
    int v0;
    int v2;
    SVec v;
    int v1;
    int n;
    int v3;
    int g;
    int i;
    FVec *vertices;

    n = 0;
    if (colours && g_5938E8[mesh]) {
        vertices = g_5938E8[mesh];
        sub_44A7C0(&g_50D4BC, &matrix);
        sub_449940(&matrix, model);
        matrix.t[0] = 0;
        matrix.t[1] = 0;
        matrix.t[2] = 0;
        sub_448FA0(&matrix);
        sub_448FE0(&matrix);
        face = m->faces;
        for (i = 0; i < m->faceCount; i++) {
            v0 = face->corner[0].vertex;
            v1 = face->corner[1].vertex;
            v2 = face->corner[2].vertex;
            v3 = face->corner[3].vertex;
            flags = face->corner[0].field_2[0];
            if (flags & 0x8000) {
                if (flags & 0x4000) {
                    toSVec(&v, &vertices[v0]);
                    sub_41BAE0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    colours[n + 1] = 0;
                    n += 2;
                    toSVec(&v, &vertices[v1]);
                    sub_41BAE0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    colours[n + 1] = 0;
                    n += 2;
                    toSVec(&v, &vertices[v2]);
                    sub_41BAE0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    colours[n + 1] = 0;
                    n += 2;
                    if (face->corners == 4) {
                        toSVec(&v, &vertices[v3]);
                        sub_41BAE0(&v, 0x80, 0x80, 0x80, &colours[n]);
                        colours[n + 1] = 0;
                        n += 2;
                    }
                } else {
                    toSVec(&v, &vertices[v0]);
                    sub_41BAE0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    n += 2;
                    toSVec(&v, &vertices[v1]);
                    sub_41BAE0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    n += 2;
                    toSVec(&v, &vertices[v2]);
                    sub_41BAE0(&v, 0x80, 0x80, 0x80, &colours[n]);
                    n += 2;
                    if (face->corners == 4) {
                        toSVec(&v, &vertices[v3]);
                        sub_41BAE0(&v, 0x80, 0x80, 0x80, &colours[n]);
                        n += 2;
                    }
                }
            } else {
                b = g_5940E8[flags & 0xff][0];
                g = g_5940E8[flags & 0xff][1];
                r = g_5940E8[flags & 0xff][2];
                toSVec(&v, &vertices[v0]);
                colours[n++] = sub_41B950(&v, r, g, b);
                toSVec(&v, &vertices[v1]);
                colours[n++] = sub_41B950(&v, r, g, b);
                toSVec(&v, &vertices[v2]);
                colours[n++] = sub_41B950(&v, r, g, b);
                if (face->corners == 4) {
                    toSVec(&v, &vertices[v3]);
                    colours[n++] = sub_41B950(&v, r, g, b);
                }
            }
            face = (MeshFace *)((u8 *)face + face->size);
        }
    }
}

void sub_41C2F0(Model *model)
{
    Mesh *mesh = g_5934E8[model->mesh];
    MeshFace *face;
    int count;
    int i;

    if (mesh) {
        if (model->colours) {
            free(model->colours);
            model->colours = 0;
        }
        face = mesh->faces;
        count = 0;
        for (i = 0; i < mesh->faceCount; i++) {
            count += face->corners;
            if (face->corner[0].field_2[0] & 0x8000)
                count += face->corners;
            face = (MeshFace *)((u8 *)face + face->size);
        }
        model->colours = malloc(count * 4);
        memset(model->colours, 0, count * 4);
        sub_41BCE0(model->mesh, model->colours, model, 1);
    }
}

/* Moves the first free model to the head of the used list. */
static __inline int takeModel(void)
{
    int id = g_50D45C;

    g_50D45C = g_4CDCB0[id].next;
    g_4CDCB0[id].next = g_50D460;
    g_50D460 = id;
    return id;
}

int sub_41C380(int mesh, SVec *position, SVec *angle, s16 a, s16 b, int c)
{
    Model *model;
    int id;

    if (g_50D45C == -1)
        return -1;
    id = takeModel();
    model = &g_4CDCB0[id];
    model->field_6C = -1;
    model->angle.x = angle->x;
    model->angle.y = angle->y;
    model->angle.z = angle->z;
    sub_4495B0(&model->angle, model);
    model->position.x = position->x;
    model->position.y = position->y;
    model->position.z = position->z;
    model->mesh = mesh;
    model->field_58 = 1;
    model->field_5A = a;
    model->field_5C = b;
    model->field_60 = c;
    model->field_54 = 0;
    model->field_64 = 0;
    model->colours = 0;
    if (g_4734C8)
        sub_41C2F0(model);
    return id;
}

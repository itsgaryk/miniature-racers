/* geometry.c -- vectors, matrices, projection */

#include "geometry.h"

// FUNCTION: 0x00449020
void PopMatrix(void)
{
    if (g_471fd8 > 0)
    {
        g_471fd8--;
        g_5445a0 = g_5445d0[g_471fd8 * 20];     /* BUG: PushMatrix saves at g_5445d0[n] */
        return;
    }
    g_471fd8 = 0;
}

// FUNCTION: 0x00449060
void PushMatrix(void)
{
    if (g_471fd8 < 20)
    {
        g_5445d0[g_471fd8++] = g_5445a0;
        return;
    }
    g_471fd8 = 0;
}

// FUNCTION: 0x004490a0
void ApplyMatrix(SVECTOR *v, MATRIX *m, VECTOR *out)
{
    out->vx = (m->m[0][0] * v->vx + m->m[0][1] * v->vy + m->m[0][2] * v->vz) >> 12;
    out->vy = (m->m[1][0] * v->vx + m->m[1][1] * v->vy + m->m[1][2] * v->vz) >> 12;
    out->vz = (m->m[2][0] * v->vx + m->m[2][1] * v->vy + m->m[2][2] * v->vz) >> 12;
}

// FUNCTION: 0x00449130
void ApplyMatrixSV(SVECTOR *v, MATRIX *m, SVECTOR *out)
{
    out->vx = (m->m[0][0] * v->vx + m->m[0][1] * v->vy + m->m[0][2] * v->vz) >> 12;
    out->vy = (m->m[1][0] * v->vx + m->m[1][1] * v->vy + m->m[1][2] * v->vz) >> 12;
    out->vz = (m->m[2][0] * v->vx + m->m[2][1] * v->vy + m->m[2][2] * v->vz) >> 12;
}

#include "particles.h"

/* FUNCTION: 0x0045b6c0 */
int sub_45b6c0(int spawn)
{
    int i;
    Particle *particle;

    if (spawn) {
        for (i = 2; i > 0; i--) {
            particle = sub_408540(g_519b68);
            if (particle) {
                particle->x = sub_409b00() % 0x5000;
                particle->y = -0x400;
                particle->vx = sub_409b00() % 64 - 32;
                particle->vy = sub_409b00() % 128 + 128;
                particle->colour = sub_409b00() % 5;
                particle->frame = sub_409b00() % 16;
                particle->shape = sub_409b00() % 4;
            }
        }
    }
    sub_4085a0(g_519b68, sub_45b790);
    return g_519b68->used != 0;
}

/* FUNCTION: 0x0045b890 */
void sub_45b890(Pool *pool)
{
    g_519b68 = pool;
    sub_4085c0(pool, pool + 1, 100, sizeof(Particle));
}

/* FUNCTION: 0x0045bb80 */
void sub_45bb80(void)
{
    sub_423000(-1);
    g_4cd980 = 0;
}

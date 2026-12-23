/*
 * Falling confetti: a pool of particles drawn over the screen.
 */

/* INTERIM SHARED TYPES */
typedef unsigned char u8;
typedef signed short s16;

typedef struct Game {
    char pad00[0x68];
    u8 unk68;
} Game;

/* 0x5940fc: first frame numbers of the loaded sprite sets */
typedef struct SpriteSets {
    char pad00[0x58];
    int unk58;
} SpriteSets;

typedef struct Sprite {
    u8 pad00[8];
} Sprite;

typedef struct Pool {
    void *freeList;
    unsigned int used;
} Pool;
/* END INTERIM SHARED TYPES */

/* Positions are in 1/64 pixel. */
typedef struct Particle {
    void *next;
    s16 x;
    s16 y;
    s16 vx;
    s16 vy;
    u8 frame;
    u8 shape;
    u8 colour;
    u8 pad0F;
} Particle;

extern u8 g_473318[];
extern Game *g_473580;
extern int g_4cd980;
extern Pool *g_519b68;
extern Sprite *g_5934e4;
extern SpriteSets *g_5940fc;

/* other units */
Particle *sub_408540(Pool *pool);
void sub_408560(Pool *pool, Particle *particle);
void sub_4085a0(Pool *pool, void (*update)(Particle *particle));
void sub_4085c0(Pool *pool, void *items, int count, int size);
int sub_409b00(void);
void sub_423000(int arg);
void sub_43c1b0(Sprite *sprite, int flags, int x, int y);
void sub_43c3b0(void *image, int flags, int x, int y);

int sub_45b6c0(int spawn);
void sub_45b790(Particle *particle);

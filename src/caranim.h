/* caranim.h - per-car animation state machine. Provisional types. */

typedef struct CarAnim {
    unsigned char unk_00[0x4c];
} CarAnim;

typedef struct AnimGameState {
    unsigned char pad_00[0x6a];
    char unk_6a;                    /* number of cars */
} AnimGameState;

extern AnimGameState *g_473580;
extern CarAnim g_4d12a0[];

int sub_420f50(CarAnim *anim, unsigned short car);

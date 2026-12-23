/* caranim.h - per-car animation state machine. Provisional types. */

#include "game.h"

typedef struct CarAnim
{
    unsigned char unk_00[0x4c];
} CarAnim;

extern CarAnim g_4d12a0[];

int sub_420f50(CarAnim *anim, unsigned short car);

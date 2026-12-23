#ifndef TYPES_MEDIA_H
#define TYPES_MEDIA_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;

/* INTERIM SHARED TYPES: belong to the shared headers in include/. */
typedef struct Player {
    u8 pad0[0x372];
    u8 progress0;           /* 0x372: highest group reached in game mode 0 */
    u8 progress2;           /* 0x373: game mode 2 */
    u8 progress1;           /* 0x374: game mode 1 */
    u8 results[1];          /* 0x375: per race, 2 bits for each game mode */
} Player;

typedef struct PlayerSlot {
    Player player;
    u8 pad376[0x510 - 0x376];
} PlayerSlot;

typedef struct GameState {
    u8 pad0[0x6c];
    s8 gameMode;            /* 0x6C */
    s8 unk6D;
    s8 unk6E;
    u8 pad6F[0xcc - 0x6f];
    PlayerSlot players[8];  /* 0xCC */
    u8 pad294C[0x2974 - 0x294c];
    u8 group;               /* 0x2974 */
    u8 track;               /* 0x2975 */
    u8 unk2976;
    u8 playerIndex;         /* 0x2977 */
    u8 unk2978[8];
} GameState;

typedef struct Car {
    u8 character;           /* 0x00 */
    u8 pad1[0xe0 - 1];
} Car;

typedef struct Object {
    u8 pad0[0x48];
    s16 x;
    s16 y;                  /* 0x4A */
    s16 z;
    u8 pad4E[0x74 - 0x4e];
} Object;

extern GameState *g_473580;
extern Car g_519258[];
extern u16 g_519234;
extern u16 g_519b08;
extern Object g_4cdcb0[];
extern s32 g_516840;
/* END INTERIM SHARED TYPES */

#endif

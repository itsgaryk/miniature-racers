/* memcard.h -- the memory-card screens: load a party, save a character, and name entry */

#ifndef MEMCARD_H
#define MEMCARD_H

#include "draw2d.h"
#include "game.h"
#include "menu.h"
#include "nameentry.h"
#include "savefile.h"
#include "types.h"

#define CARD_PORTS      8
#define CHARACTER_COUNT 8       /* characters a party can hold */
#define SAVE_SIZE       0x580

/* One save file found on a card. The key and seed come from the file name. */
typedef struct
{
    u8          used;               /* 0x0 its character is already in the game */
    u8          character;          /* 0x1 */
    u8          seed;               /* 0x2 */
    u8          key[3];             /* 0x3 */
    char        name[9];            /* 0x6 */
} cardEntry_t;                      /* 0xf */

typedef struct
{
    cardEntry_t entries[SAVE_MAX_FILES];    /* 0x00 */
    u8          freeSlots;              /* 0xe1 */
    u8          count;                  /* 0xe2 */
    u8          unk_e3;                 /* 0xe3 */
    u8          cardType;               /* 0xe4 */
} cardPort_t;                           /* 0xe5 */

/* The start of a save file */
typedef struct
{
    u8          unk_0[4];               /* 0x000 */
    char        title[0x1fc];           /* 0x004 */
} saveHeader_t;                         /* 0x200 */

/* Which menu of the card screen is up, and where it came from and goes next */
typedef struct
{
    u8          previous;           /* 0x0 */
    u8          current;            /* 0x1 */
    u8          next;               /* 0x2 */
} cardState_t;

/* The card screen's selection, animations and mode */
typedef struct
{
    u8          unk_0;              /* 0x0 */
    u8          unk_1;              /* 0x1 */
    u8          entry;              /* 0x2 */
    u8          player;             /* 0x3 */
    u8          titleAnim;          /* 0x4 */
    u8          playerAnim;         /* 0x5 */
    u8          saveAnim;           /* 0x6 */
    u8          unk_7;              /* 0x7 */
    u16         unk_8;              /* 0x8 */
    u16         unk_a;              /* 0xa */
    u8          slideBack;          /* 0xc */
    u8          party;              /* 0xd loading a party, not saving one character */
    u8          savingPlayer;       /* 0xe */
} cardScreen_t;

extern u8 g_470060[];                           // 0x00470060 the save file's icon
extern u32 g_470260;                            // blink timer
extern spriteDef_t g_470268;
extern spriteDef_t g_470278;
extern spriteDef_t g_470288;
extern s32 g_47bda0;                            // the card is full
extern textBox_t g_memcard_5178a4;              // 0x005178a4
extern textBox_t g_memcard_5178c8;              // 0x005178c8
extern panel_t g_memcard_517910[SAVE_MAX_FILES];    // 0x00517910
extern image_t *g_memcard_517748;               // 0x00517748 10 on characters, 18 on cars
extern textBox_t g_517cd0;
extern panel_t g_517cf4[CHARACTER_COUNT];
extern textBox_t g_517ef4;
extern panel_t g_517f18;
extern panel_t g_517f98;
extern panel_t g_518058;
extern cardPort_t g_5180a0[CARD_PORTS];
extern saveHeader_t g_5187c8;
extern saveList_t g_5189c8;
extern cardScreen_t g_518b14;
extern char g_518b23[60];
extern char g_518b5f[60];
extern cardState_t g_518b9b;
extern s32 g_5191d0;
extern u8 g_58fd30[];                           // 0x0058fd30 buffer for a save file

int __cdecl printf(const char *format, ...);     // 0x00463c90 (C run-time library)

s32 sub_42f9e0(s32 player);
void sub_42fb50(s8 player, u8 *key, u8 seed);
void sub_42fbb0(s32 party, s32 player);
s32 sub_42fe30(void);
void sub_4301c0(void);
void sub_4302a0(s32 quiet);
s32 sub_430310(void);
void sub_430360(void);
void sub_4304d0(void);
void sub_430520(u16 port);
u8 sub_4307c0(char *text);
s32 sub_430800(s8 entry);
void sub_430ac0(u16 port, u16 entry);
void sub_430b70(s8 player);
s32 sub_430c80(char *file);
void sub_430cf0(void);
void sub_430da0(void);
void sub_430fa0(void);
void sub_431080(void);
void sub_4310b0(void);
void sub_431120(void);
void sub_4311c0(void);
void sub_431240(void);
void sub_431330(void);
void sub_4313b0(void);
void sub_431440(void);
s32 sub_4314d0(void);
void sub_431510(void);
void sub_431970(s16 dx);
void sub_431c70(void);
s32 sub_431d80(u16 buttons);
s32 sub_431fa0(s32 key);

#endif

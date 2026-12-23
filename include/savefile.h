/* savefile.h -- save files; the globals describe the screen and the current mode */

#ifndef SAVEFILE_H
#define SAVEFILE_H

#include "gamemode.h"
#include "geometry.h"
#include "types.h"

#define SAVE_MAGIC       0x45564153L /* "SAVE" */
#define SAVE_SECTOR_SIZE 0x200
#define SAVE_MAX_FILES   15
#define SAVE_NAME_SIZE   22
#define SAVE_PORTS       2
#define SAVE_SLOTS       4

/* what sub_446cc0 returns; the caller also knows 2 as "usable" */
#define SAVE_CARD_OK    1
#define SAVE_CARD_NEW   2
#define SAVE_CARD_ERROR 4

/* first sector of savetest.bin; an empty name marks a free entry */
typedef struct
{
    s32 magic;
    char names[SAVE_MAX_FILES][SAVE_NAME_SIZE];
    char unk_14e[0xB2];
} saveDirectory_t;

/* names of the files found, as handed to the menus */
typedef struct
{
    u16 count;
    char names[SAVE_MAX_FILES][SAVE_NAME_SIZE];
} saveList_t;

/* header sector of a save, in the layout of a PlayStation memory-card file */
typedef struct
{
    char magic[2]; /* "SC" */
    u8 iconFlag;
    u8 blocks; /* in units of 8 KB */
    char title[0x40];
    char unk_44[SAVE_SECTOR_SIZE - 0x44];
} saveHeader_t;

extern u8 g_4cc840[SAVE_PORTS][SAVE_SLOTS];
extern char g_4cc848[0x240];
extern u8 g_4cca88[SAVE_PORTS][SAVE_SLOTS];
extern saveHeader_t g_4cca90;
extern char g_4ccc90[0x20];
extern saveDirectory_t g_4cccb0;
extern char g_4cceb0[SAVE_SECTOR_SIZE];

extern s32 g_4734d4;
extern s32 g_4734dc;                            /* screen height */


void sub_446ae0(char *path, saveList_t *list);
s32 sub_446cc0(s32 port, s32 slot, s32 unused, saveList_t *list);
s32 sub_446d30(u16 port, u16 slot);
void sub_446d60(void);
s32 sub_446d80(char *name, s32 port, s32 slot, void *data, u32 size, char *title,
               saveHeader_t *header);
s32 sub_447000(char *name, s32 port, s32 slot, void *data, u32 size, saveHeader_t *header);
void sub_4471b0(char *name, s32 port, s32 slot);
s32 sub_4472d0(char *name, s32 port, s32 slot);

#endif

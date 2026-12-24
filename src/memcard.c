#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "charsel.h"
#include "cheat.h"
#include "memcard.h"
#include "menustate.h"
#include "nameentry.h"
#include "option.h"
#include "panel.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"

// GLOBAL: 0x00470060
u8 g_470060[512] = { 83, 67, 1, 1 };
// GLOBAL: 0x00470260
u32 g_470260 = 0;
// GLOBAL: 0x00470268
spriteDef_t g_470268 = { 104, 16, { 1, 1, 1 }, 1, 0 };
// GLOBAL: 0x00470278
spriteDef_t g_470278 = { 80, 16, { 1, 1, 1 }, 1, 0 };
// GLOBAL: 0x00470288
spriteDef_t g_470288 = { 81, 96, { 1, 1, 1 }, 1, 0 };

// GLOBAL: 0x0047bda0
s32 g_47bda0;
// GLOBAL: 0x0058fd30
u8 g_58fd30[4096];

// GLOBAL: 0x00518058
panel_t g_518058;
// GLOBAL: 0x005180a0
cardPort_t g_5180a0[CARD_PORTS];
// GLOBAL: 0x005187c8
saveHeader_t g_5187c8;
// GLOBAL: 0x005189c8
saveList_t g_5189c8;
// GLOBAL: 0x00518b14
cardScreen_t g_518b14;
// GLOBAL: 0x00518b23
char g_518b23[60];
// GLOBAL: 0x00518b5f
char g_518b5f[60];
// GLOBAL: 0x00518b9b
cardState_t g_518b9b;
// GLOBAL: 0x005191d0
s32 g_5191d0;

/* Writes the player's save file again, if it is on the card. */
// FUNCTION: 0x0042f9e0
s32 sub_42f9e0(s32 player)
{
    character_t *data = &g_game->characters[player];
    saveId_t *id = &g_game->saveIds[player];
    u8 port = id->port;

    sprintf(g_518b5f, "%s%02X%02X%02X%02X", "BESLES-00016", id->key[0], id->key[1], id->key[2],
            id->seed);
    if (sub_4472d0(g_518b5f, port, port))
    {
        sub_4471b0(g_518b5f, port, port);
        sub_42fb50(player, id->key, id->seed);
        sprintf(g_518b5f, "%s%02X%02X%02X%02X", "BESLES-00016", id->key[0], id->key[1], id->key[2],
                id->seed);
        sub_422730(0, (char *)data, sizeof(character_t), (char *)g_58fd30);
        sprintf(g_518b23, "MICROMACHINES V3 (%02d.%d.%s)", 3, data->unk_a & 7, data->name);
        while (sub_446d30(port, port))
        {
            if (sub_446d80(g_518b5f, port, port, g_58fd30, SAVE_SIZE, g_518b23, g_470060))
                return 1;
        }
        return 0;
    }
    printf("File does not exist on card (port %d, slot %d)\n", port, port);
    return 0;
}

/* Derives the three key bytes of a save file name from the player and the seed. */
// FUNCTION: 0x0042fb50
void sub_42fb50(s8 player, u8 *key, u8 seed)
{
    u8 *data = (u8 *)&g_game->characters[player];
    s8 i;

    key[0] = key[1] = key[2] = seed;
    for (i = 0; i < sizeof(int); i++)
    {
        key[0] ^= *data;
        key[1] += *data;
        key[2] += *data++ * (i & 7);
    }
}

/* Opens the load-party (party set) or save-character screen. */
// FUNCTION: 0x0042fbb0
void sub_42fbb0(s32 party, s32 player)
{
    s8 i;

    if (player & 0x80)
        player = g_game->unk_9c - 1;
    sub_40cd30(&g_menuPage.memcard.unk_210, &g_517650, 1, 1, -160, -112, 320, 32);
    sub_40cd30(&g_menuPage.memcard.unk_234, &g_517650, 1, 1, -148, -52, 192, 136);
    sub_40cd30(&g_menuPage.memcard.unk_63c, &g_51763c, 1, 1, 68, -65, 80, 12);
    sub_40cd30(&g_menuPage.memcard.unk_860, &g_51763c, 1, 1, 68, 8, 80, 12);
    sub_4323f0(&g_menuPage.memcard.unk_904, &g_51763c, -44, 100, 140, 16);
    sub_4323f0(&g_menuPage.memcard.unk_884, &g_51763c, 108, 72, 80, 32);
    sub_4323f0(&g_518058, &g_51763c, 108, 100, 80, 16);
    for (i = 0; i < SAVE_MAX_FILES; i++)
    {
        sub_4323f0(&g_menuPage.memcard.unk_27c[i], &g_51763c, i % (s8)2 * 105 - 96,
                   i / (s8)2 * 17 - 44, 104, 16);
        g_menuPage.memcard.unk_27c[i].text.alignX = 0;
    }
    if (i & 1)
    {
        sub_4323f0(&g_menuPage.memcard.unk_27c[i - 1], &g_51763c, -43, i / (s8)2 * 17 - 44, 104,
                   16);
        g_menuPage.memcard.unk_27c[i - 1].text.alignX = 0;
    }
    for (i = 0; i < CHARACTER_COUNT; i++)
        sub_4323f0(&g_menuPage.memcard.unk_660[i], &g_51763c, 108, i * 17 - 44, 80, 16);
    for (i = 0; i < CARD_PORTS; i++)
    {
        g_5180a0[i].freeSlots = SAVE_MAX_FILES;
        g_5180a0[i].count = 0;
        g_5180a0[i].cardType = 3;
    }
    g_5191d0 = 1;
    sub_446d60();
    g_518b14.unk_8 = 0;
    g_518b14.unk_a = 0;
    g_518b14.unk_0 = 0;
    g_518b14.unk_1 = 0;
    g_518b14.entry = 0;
    g_518b14.player = 0;
    g_518b14.slideBack = 0;
    g_518b14.savingPlayer = player;
    g_518b14.party = party;
    g_518b9b.current = 0;
    sub_455190(g_518b14.party ? "LOADING" : "SAVING", 38, 0);
    if (!party)
        sub_458210(&g_518b14.saveAnim, 0, 1, 0, 64, 64, 1);
}

/* Runs one frame of the card screen; returns 1 when it has closed. */
// FUNCTION: 0x0042fe30
s32 sub_42fe30(void)
{
    s32 done = 1;
    s16 x;
    s8 i;

    if (g_518b9b.current)
    {
        sub_431510();
        done = sub_4551e0();
    }
    switch (g_518b9b.current)
    {
    case 0:
        sub_458210(&g_518b14.titleAnim, 2, 12, 0, -128, 0, 1);
        sub_4557c0(5, 3);
        sub_41d3b0(9, 0);
        g_518b9b.next = 1;
        g_518b9b.current = 3;
        break;
    case 1:
        g_5180a0[0].cardType = sub_446cc0(0, 0, 0, &g_5189c8);
        sub_430520(0);
        g_518b9b.current = 6;
        break;
    case 2: g_5191d0 = 0; return 1;
    case 3:
    case 4:
        if (!sub_458010(g_518b14.titleAnim) && done)
            g_518b9b.current = g_518b9b.next;
        break;
    case 6:
        g_518b9b.next = 13;
        g_518b9b.current = 3;
        sub_458210(&g_518b14.titleAnim, 2, 12, 0, -256, 0, 1);
        sub_41d3b0(9, 0);
        if (!g_518b14.party && g_5180a0[0].freeSlots)
            sub_458210(&g_518b14.saveAnim, 0, 6, 0, 64, 128, 1);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 20:
    case 25: sub_430cf0(); break;
    case 16:
        if (sub_430310())
        {
            sub_4301c0();
            sub_4302a0(1);
        }
        break;
    case 17:
        if (sub_430310())
        {
            sub_4301c0();
            if (g_5180a0[0].count - 1 > g_518b14.entry)
            {
                g_518b14.entry++;
                if (g_game->unk_9c == CHARACTER_COUNT)
                {
                    g_518b9b.current = 14;
                }
                else
                {
                    sub_430800(g_518b14.entry);
                    g_518b9b.current = 17;
                }
            }
            else
            {
                g_518b9b.current = 14;
            }
        }
        break;
    case 18:
        if (sub_458010(g_518b14.playerAnim))
        {
            sub_4323c0(&g_menuPage.memcard.unk_660[g_518b14.player],
                       sub_458060(g_518b14.playerAnim), 0);
        }
        else
        {
            g_518b9b.current = 19;
            sub_458210(&g_518b14.playerAnim, 0, 5, 0, 0, -17, 1);
        }
        break;
    case 19:
        if (g_game->unk_9c - 1 > g_518b14.player && sub_458010(g_518b14.playerAnim))
        {
            x = sub_458060(g_518b14.playerAnim);
            for (i = g_518b14.player + 1; i < g_game->unk_9c; i++)
                sub_4323c0(&g_menuPage.memcard.unk_660[i], 0, x);
        }
        else
        {
            sub_430360();
        }
        break;
    case 23:
        sub_430b70(g_518b14.savingPlayer);
        g_518b9b.previous = g_518b9b.current;
        g_518b9b.next = 2;
        g_518b9b.current = 3;
        sub_458210(&g_518b14.titleAnim, 3, 12, 0, 0, 256, 1);
        sub_4557c0(6, 3);
        sub_41d3b0(10, 0);
        break;
    }
    return 0;
}

/* Marks the card entries that belong to a player already in the game. */
// FUNCTION: 0x004301c0
void sub_4301c0(void)
{
    s8 count = g_5180a0[0].count;
    s8 i, j;

    for (i = 0; i < count; i++)
    {
        g_5180a0[0].entries[i].used = 0;
        for (j = 0; j < g_game->unk_9c; j++)
        {
            if (g_game->saveIds[j].key[0] == g_5180a0[0].entries[i].key[0] &&
                g_5180a0[0].entries[i].key[1] == g_game->saveIds[j].key[1] &&
                g_5180a0[0].entries[i].key[2] == g_game->saveIds[j].key[2] &&
                g_5180a0[0].entries[i].seed == g_game->saveIds[j].seed && g_game->characters[j].unk_b)
            {
                g_5180a0[0].entries[i].used = 1;
                break;
            }
        }
    }
}

/* Moves the selection to the next unused entry in the same column. */
// FUNCTION: 0x004302a0
void sub_4302a0(s32 quiet)
{
    s8 i, side;

    if (!quiet)
        sub_41d3b0(0, 0);
    for (side = 0; side < 2; side++)
    {
        i = side ^ g_518b14.entry;
        do
        {
            i += 2;
            if (i >= 0 && g_5180a0[0].count > i && !g_5180a0[0].entries[i].used)
            {
                g_518b14.entry = i;
                g_518b9b.current = 9;
                return;
            }
        } while (i >= 0 && i < g_5180a0[0].count);
    }
    g_518b9b.current = 14;
}

/* Slides the newest player's button in; returns 1 when it has arrived. */
// FUNCTION: 0x00430310
s32 sub_430310(void)
{
    if (!sub_458010(g_518b14.playerAnim))
        return 1;
    sub_4323c0(&g_menuPage.memcard.unk_660[g_game->unk_9c - 1], sub_458060(g_518b14.playerAnim), 0);
    return 0;
}

/* Removes the selected player and closes the gap. */
// FUNCTION: 0x00430360
void sub_430360(void)
{
    s8 i;

    for (i = g_518b14.player + 1; i < g_game->unk_9c; i++)
    {
        sub_4323c0(&g_menuPage.memcard.unk_660[i - 1], 0, 0);
        g_menuPage.memcard.unk_660[i - 1].pulse = g_menuPage.memcard.unk_660[i].pulse;
        g_game->characters[i - 1] = g_game->characters[i];
        g_game->saveIds[i - 1] = g_game->saveIds[i];
    }
    for (i = 0; i < CHARACTER_COUNT; i++)
    {
        if (g_game->players[i].character > g_518b14.player)
            g_game->players[i].character--;
    }
    g_game->unk_9c--;
    sub_409340(&g_game->characters[g_game->unk_9c]);
    if (g_game->unk_9c && g_game->unk_9c != g_518b14.player)
    {
        if (sub_45f6b0(g_518b14.player))
            sub_4304d0();
        else
            g_518b9b.current = 10;
    }
    else
    {
        g_518b9b.current = 13;
    }
    sub_4301c0();
}

/* Moves the player selection down to the next one that can be removed. */
// FUNCTION: 0x004304d0
void sub_4304d0(void)
{
    s32 i;

    g_518b9b.current = 10;
    i = g_518b14.player;
    do
    {
        if (g_game->unk_9c - i == 1)
        {
            g_518b9b.current = 13;
            return;
        }
        i++;
    } while (sub_45f6b0(i));
    g_518b14.player = i;
}

/* Reads the headers of the save files on a card into its entry list. */
// FUNCTION: 0x00430520
void sub_430520(u16 port)
{
    saveList_t *files = &g_5189c8;
    s8 i;

    g_5180a0[port].count = 0;
    g_5180a0[port].freeSlots = SAVE_MAX_FILES;
    for (i = 0; i < files->count; i++)
    {
        while (!sub_447000(files->names[i], port, port, 0, sizeof(saveHeader_t), &g_5187c8))
            ;
        strcpy(g_518b23, g_5187c8.title);
        if (strlen(g_518b23) > 24 && strlen(g_518b23) <= 32 && g_518b23[18] == '0' &&
            g_518b23[19] == '3' && g_518b23[20] == '.' && g_518b23[21] >= '0' &&
            g_518b23[21] < '8' && g_518b23[22] == '.')
        {
            g_5180a0[port].entries[g_5180a0[port].count].character = g_518b23[21] - '0';
            g_5180a0[port].entries[g_5180a0[port].count].used = 0;
            strcpy(g_5180a0[port].entries[g_5180a0[port].count].name, &g_518b23[23]);
            g_5180a0[port]
                .entries[g_5180a0[port].count]
                .name[strlen(g_5180a0[port].entries[g_5180a0[port].count].name) - 1] = 0;
            g_5180a0[port].entries[g_5180a0[port].count].key[0] =
                sub_4307c0(&files->names[i][12]);
            g_5180a0[port].entries[g_5180a0[port].count].key[1] =
                sub_4307c0(&files->names[i][14]);
            g_5180a0[port].entries[g_5180a0[port].count].key[2] =
                sub_4307c0(&files->names[i][16]);
            g_5180a0[port].entries[g_5180a0[port].count].seed = sub_4307c0(&files->names[i][18]);
            g_5180a0[port].count++;
        }
        g_5180a0[port].freeSlots--;
    }
    sub_4301c0();
}

/* Value of two upper-case hex digits, 0 if either is not one. */
// FUNCTION: 0x004307c0
u8 sub_4307c0(char *text)
{
    u8 value = 0;
    s8 i;
    char c;

    for (i = 0; i < sizeof(short); i++)
    {
        value <<= 4;
        c = text[i];
        if (c >= '0' && c <= '9')
            value += c - '0';
        else if (c >= 'A' && c <= 'F')
            value += c - 'A' + 10;
        else
            return 0;
    }
    return value;
}

/* Loads the chosen card entry as a new player and merges its best times. */
// FUNCTION: 0x00430800
s32 sub_430800(s8 entry)
{
    character_t *player = &g_game->characters[g_game->unk_9c];
    saveId_t *id = &g_game->saveIds[g_game->unk_9c];
    s8 i;
    s16 index;

    if (g_game->unk_9c == CHARACTER_COUNT || g_5180a0[0].entries[g_518b14.entry].used)
        return 0;
    index = entry;
    id->key[0] = g_5180a0[0].entries[entry].key[0];
    id->key[1] = g_5180a0[0].entries[entry].key[1];
    id->key[2] = g_5180a0[0].entries[entry].key[2];
    id->seed = g_5180a0[0].entries[entry].seed;
    sprintf(g_518b5f, "%s%02X%02X%02X%02X", "BESLES-00016", id->key[0], id->key[1], id->key[2],
            id->seed);
    while (!sub_447000(g_518b5f, 0, 0, g_58fd30, SAVE_SIZE, 0))
        printf("*** ERROR writing to memory card!\n");
    sub_422770(0, (char *)g_58fd30, sizeof(character_t), (char *)player);
    id->port = 0;
    sub_430ac0(0, index);
    g_518b9b.current = 16;
    player->unk_b = 1;
    for (i = 0; i < TRACK_COUNT; i++)
    {
        if (player->times[0][i] < g_game->records[i][0].time ||
            g_game->records[i][0].time == NO_TIME)
        {
            g_game->records[i][0].time = player->times[0][i];
            strcpy(g_game->records[i][0].name, player->name);
        }
        if (player->times[1][i] < g_game->records[i][1].time ||
            g_game->records[i][1].time == NO_TIME)
        {
            g_game->records[i][1].time = player->times[1][i];
            strcpy(g_game->records[i][1].name, player->name);
        }
        if (player->times[2][i] < g_game->records[i][2].time ||
            g_game->records[i][2].time == NO_TIME)
        {
            g_game->records[i][2].time = player->times[2][i];
            strcpy(g_game->records[i][2].name, player->name);
        }
        if (player->times[3][i] < g_game->records[i][3].time ||
            g_game->records[i][3].time == NO_TIME)
        {
            g_game->records[i][3].time = player->times[3][i];
            strcpy(g_game->records[i][3].name, player->name);
        }
    }
    return 1;
}

/* Adds a player named after a card entry and slides its button in. */
// FUNCTION: 0x00430ac0
void sub_430ac0(u16 port, u16 entry)
{
    strcpy(g_game->characters[g_game->unk_9c].name, g_5180a0[0].entries[entry].name);
    g_518b14.player = g_game->unk_9c;
    g_game->unk_9c++;
    sub_458210(&g_518b14.playerAnim, 2, 6, 0, 128, 0, 1);
    sub_458210(&g_518b14.saveAnim, 0, 6, 0, 128, 64, 1);
    sub_41d3b0(9, 0);
    sub_430310();
}

/* Saves a character under a new file name. */
// FUNCTION: 0x00430b70
void sub_430b70(s8 player)
{
    character_t *data;
    saveId_t *id;
    s32 seed;

    data = &g_game->characters[player];
    id = &g_game->saveIds[player];
    do
    {
        seed = sub_409b00() % 256;
        id->seed = seed;
        id->port = 0;
        sub_42fb50(player, id->key, id->seed);
        sprintf(g_518b5f, "%s%02X%02X%02X%02X", "BESLES-00016", id->key[0], id->key[1], id->key[2],
                id->seed);
    } while (!sub_430c80(g_518b5f));
    sub_422730(0, (char *)data, sizeof(character_t), (char *)g_58fd30);
    sprintf(g_518b23, "MICROMACHINES V3 (%02d.%d.%s)", 3, data->unk_a & 7, data->name);
    if (sub_446d80(g_518b5f, 0, 0, g_58fd30, SAVE_SIZE, g_518b23, g_470060))
        g_game->characters[player].unk_b = 1;
}

/* Returns 1 if no file on the card has this name. */
// FUNCTION: 0x00430c80
s32 sub_430c80(char *file)
{
    s8 i;

    for (i = 0; i < g_5189c8.count; i++)
    {
        if (!strcmp(g_5189c8.names[i], file))
            return 0;
    }
    return 1;
}

/* Handles the pad on the card screen. */
// FUNCTION: 0x00430cf0
void sub_430cf0(void)
{
    u16 pad = sub_409bb0(sub_450eb0(), 5);

    if (pad & 0x80)
    {
        sub_44ffb0();
        sub_41d3b0(10, 0);
        g_518b9b.previous = g_518b9b.current;
        g_518b9b.next = 2;
        g_518b9b.current = 3;
        sub_458210(&g_518b14.titleAnim, 3, 12, 0, 0, 256, 1);
        sub_4557c0(6, 3);
    }
    else if (pad & 0x140)
    {
        sub_41d3b0(6, 0);
        sub_430da0();
    }
    else if (pad & 1)
    {
        sub_431240();
    }
    else if (pad & 2)
    {
        sub_4313b0();
    }
    else if (pad & 4)
    {
        sub_430fa0();
    }
    else if (pad & 8)
    {
        sub_4311c0();
    }
}

/* The confirm button. */
// FUNCTION: 0x00430da0
void sub_430da0(void)
{
    s32 free;
    s32 j;

    switch (g_518b9b.current)
    {
    case 9: sub_430800(g_518b14.entry); break;
    case 10:
        g_518b9b.current = 18;
        sub_458210(&g_518b14.playerAnim, 3, 6, 0, 0, 128, 1);
        sub_458210(&g_518b14.saveAnim, 0, 6, 0, 64, 128, 1);
        sub_41d3b0(10, 0);
        break;
    case 14:
        if (g_game->unk_9c < CHARACTER_COUNT && g_5180a0[0].count)
        {
            g_518b14.entry = 0;
            do
            {
                free = 1;
                for (j = 0; j < g_game->unk_9c && free; j++)
                {
                    if (g_5180a0[0].entries[g_518b14.entry].key[0] == g_game->saveIds[j].key[0] &&
                        g_5180a0[0].entries[g_518b14.entry].key[1] == g_game->saveIds[j].key[1] &&
                        g_5180a0[0].entries[g_518b14.entry].key[2] == g_game->saveIds[j].key[2] &&
                        g_5180a0[0].entries[g_518b14.entry].seed == g_game->saveIds[j].seed &&
                        g_game->characters[j].unk_b)
                        free = 0;
                }
                if (free)
                {
                    sub_430800(g_518b14.entry);
                    g_518b9b.current = 17;
                    break;
                }
                g_518b14.entry++;
            } while (g_5180a0[0].count > g_518b14.entry);
        }
        break;
    case 15: g_518b9b.current = 23; break;
    case 13:
    case 20:
    case 25:
        g_518b9b.previous = g_518b9b.current;
        g_518b9b.next = 2;
        g_518b9b.current = 3;
        sub_458210(&g_518b14.titleAnim, 3, 12, 0, 0, 256, 1);
        sub_4557c0(6, 3);
        sub_41d3b0(10, 0);
        break;
    }
}

/* Pad up. */
// FUNCTION: 0x00430fa0
void sub_430fa0(void)
{
    s8 selected;
    s8 state = g_518b9b.current;

    switch (g_518b9b.current)
    {
    case 9: sub_4310b0(); break;
    case 10:
        selected = g_518b14.player;
        sub_431080();
        if (g_518b14.player != selected)
            sub_41d3b0(0, 0);
        break;
    case 13:
        if (g_518b14.party)
        {
            if (g_game->unk_9c)
            {
                g_518b14.player = g_game->unk_9c;
                sub_431080();
            }
        }
        else if (g_5180a0[0].cardType != 4 && g_5180a0[0].freeSlots)
        {
            g_518b9b.current = 15;
        }
        break;
    case 14:
        if (g_518b14.party && g_5180a0[0].count)
            sub_431120();
        break;
    }
    if (state != g_518b9b.current)
        sub_41d3b0(0, 0);
}

/* Moves the player selection up to the previous one that can be removed. */
// FUNCTION: 0x00431080
void sub_431080(void)
{
    s32 i = g_518b14.player;

    while (i)
    {
        i--;
        if (!sub_45f6b0(i))
        {
            g_518b9b.current = 10;
            g_518b14.player = i;
            break;
        }
    }
}

/* Moves the selection to the previous unused entry in the same column. */
// FUNCTION: 0x004310b0
void sub_4310b0(void)
{
    s8 side, i;

    for (side = 0; side < 2; side++)
    {
        i = side ^ g_518b14.entry;
        do
        {
            i -= 2;
            if (i >= 0 && g_5180a0[0].count > i && !g_5180a0[0].entries[i].used)
            {
                sub_41d3b0(0, 0);
                g_518b14.entry = i;
                g_518b9b.current = 9;
                return;
            }
        } while (i >= 0 && i < g_5180a0[0].count);
    }
}

/* Selects the last card entry that no player has. */
// FUNCTION: 0x00431120
void sub_431120(void)
{
    s32 used;
    s32 j;

    g_518b14.entry = g_5180a0[0].count - 1;
    for (;;)
    {
        used = 0;
        for (j = 0; j < g_game->unk_9c; j++)
        {
            if (g_game->saveIds[j].key[0] == g_5180a0[0].entries[g_518b14.entry].key[0] &&
                g_5180a0[0].entries[g_518b14.entry].key[1] == g_game->saveIds[j].key[1] &&
                g_5180a0[0].entries[g_518b14.entry].key[2] == g_game->saveIds[j].key[2] &&
                g_5180a0[0].entries[g_518b14.entry].seed == g_game->saveIds[j].seed)
                used = 1;
        }
        if (!used)
            break;
        g_518b14.entry--;
    }
    g_518b9b.current = 9;
}

/* Pad down. */
// FUNCTION: 0x004311c0
void sub_4311c0(void)
{
    s8 selected;
    s8 state = g_518b9b.current;

    switch (g_518b9b.current)
    {
    case 9: sub_4302a0(0); break;
    case 10:
        selected = g_518b14.player;
        sub_4304d0();
        if (g_518b14.player != selected)
            sub_41d3b0(0, 0);
        break;
    case 15: g_518b9b.current = 13; break;
    }
    if (state != g_518b9b.current)
        sub_41d3b0(0, 0);
}

/* Pad left. */
// FUNCTION: 0x00431240
void sub_431240(void)
{
    s8 state = g_518b9b.current;

    switch (g_518b9b.current)
    {
    case 9: sub_431330(); break;
    case 10:
        if (g_5180a0[0].cardType == 4 || g_5180a0[0].count)
            sub_431120();
        break;
    case 11:
        if (g_518b14.party && g_5180a0[0].count || g_5180a0[0].cardType == 4)
            g_518b9b.current = 14;
        else
            g_518b9b.current = 12;
        break;
    case 13:
        if (g_518b14.party && g_5180a0[0].count || g_5180a0[0].cardType == 4)
            g_518b9b.current = 14;
        else
            g_518b9b.current = 13;
        break;
    case 15:
        if (g_518b14.party && g_5180a0[0].count || g_5180a0[0].cardType == 4)
            g_518b9b.current = 14;
        else
            g_518b9b.current = 15;
        break;
    }
    if (state != g_518b9b.current)
        sub_41d3b0(0, 0);
}

/* Moves from the left column of entries to the right one. */
// FUNCTION: 0x00431330
void sub_431330(void)
{
    s8 i, k;
    s32 base;

    if ((g_518b14.entry & 1) > 0u)
    {
        for (i = 0, base = g_518b14.entry & 0xfe; i < 16; i += 2)
        {
            k = (base + i) % 16;
            if (g_5180a0[0].count > k && !g_5180a0[0].entries[k].used)
            {
                sub_41d3b0(0, 0);
                g_518b9b.current = 9;
                g_518b14.entry = k;
                return;
            }
        }
    }
}

/* Pad right. */
// FUNCTION: 0x004313b0
void sub_4313b0(void)
{
    s8 state = g_518b9b.current;

    switch (g_518b9b.current)
    {
    case 9: sub_431440(); break;
    case 11: g_518b9b.current = 13; break;
    case 12:
        if (g_518b14.party && g_5180a0[0].count || g_5180a0[0].cardType == 4)
            g_518b9b.current = 14;
        else
            g_518b9b.current = 11;
        break;
    case 14: g_518b9b.current = 13; break;
    }
    if (state != g_518b9b.current)
        sub_41d3b0(0, 0);
}

/* Moves from the right column of entries to the left one, or on to the players. */
// FUNCTION: 0x00431440
void sub_431440(void)
{
    s8 i, k;

    if ((g_518b14.entry & 1) < 1)
    {
        for (i = 0; i < 16; i += 2)
        {
            k = ((g_518b14.entry | 1) + i) % 16;
            if (k < g_5180a0[0].count && !g_5180a0[0].entries[k].used)
            {
                sub_41d3b0(0, 0);
                g_518b9b.current = 9;
                g_518b14.entry = k;
                return;
            }
        }
    }
    if (sub_4314d0())
        g_518b9b.current = 10;
}

/* Returns 1 if any player can be removed. */
// FUNCTION: 0x004314d0
s32 sub_4314d0(void)
{
    s8 i;

    for (i = 0; i < g_game->unk_9c; i++)
    {
        if (!sub_45f6b0(i))
            return 1;
    }
    return 0;
}

/* Left edge of a text box, moved by its offset. The helper and its name are a guess: only its
   order of evaluation gives the original code. */
static __inline s32 GetTextLeft(textBox_t *box)
{
    s32 x = box->offsetX;

    return x + box->x;
}

/* Draws the card screen, sliding its parts while it opens or closes. */
// FUNCTION: 0x00431510
void sub_431510(void)
{
    s16 dx = 0;
    s16 side = 0;
    s16 down = 0;
    s32 state = g_518b9b.current;
    s32 selected;
    s8 i;
    panel_t *button;
    character_t *player;

    if (g_518b9b.current == 3 || g_518b9b.current == 4)
    {
        state = g_518b9b.current == 3 ? g_518b9b.next : g_518b9b.previous;
        switch (state)
        {
        case 1:
            side = -200;
            dx = side;
            down = sub_458060(g_518b14.titleAnim);
            break;
        case 2:
            down = dx = side = -sub_458060(g_518b14.titleAnim);
            state = g_518b9b.previous;
            break;
        case 20:
        case 21:
        case 22:
        case 23:
        case 25:
            side = sub_458060(g_518b14.titleAnim);
            if (g_518b14.slideBack)
                side = -side;
            break;
        default:
            dx = sub_458060(g_518b14.titleAnim);
            if (g_518b14.slideBack)
                dx = -dx;
            break;
        }
        sub_40cca0(&g_menuPage.memcard.unk_210, 0, down);
        down = -down;
        sub_40cca0(&g_menuPage.memcard.unk_860, down, 0);
        sub_40cca0(&g_menuPage.memcard.unk_63c, down, 0);
        sub_4323c0(&g_menuPage.memcard.unk_884, down, 0);
        sub_4323c0(&g_518058, down, 0);
        for (i = 0; i < CHARACTER_COUNT; i++)
            sub_4323c0(&g_menuPage.memcard.unk_660[i], down, 0);
        sub_40cca0(&g_menuPage.memcard.unk_234, side, 0);
    }
    switch (g_518b9b.current)
    {
    case 2: return;
    case 13: selected = 1; break;
    case 20: selected = 1; break;
    case 25: selected = 1; break;
    default: selected = 0; break;
    }
    sub_4328f0(&g_518058, selected, 0x1000);
    if (g_518b14.party)
    {
        sub_40cda0("PARTY", &g_menuPage.memcard.unk_63c, 99);
        for (i = 0; i < CHARACTER_COUNT; i++)
        {
            sub_43c3b0(&g_470278, 99, GetTextLeft(&g_menuPage.memcard.unk_63c),
                       g_menuPage.memcard.unk_660[i].text.y + 1);
            if (g_game->unk_9c > i)
            {
                selected = g_518b9b.current == 10 && g_518b14.player == i;
                button = &g_menuPage.memcard.unk_660[i];
                sub_432320(button, sub_45f6b0(i) ? 64 : 128);
                sub_4328f0(button, selected, 0x1000);
                sub_432560(g_game->characters[i].name, button, 98);
            }
        }
        sub_432560("DONE", &g_518058, 99);
    }
    else
    {
        player = &g_game->characters[g_518b14.savingPlayer];
        sub_43c3b0(&g_470288, 100, GetTextLeft(&g_menuPage.memcard.unk_63c),
                   g_menuPage.memcard.unk_660[0].text.y + 1);
        sub_40cda0(player->name, &g_menuPage.memcard.unk_63c, 99);
        sub_43c1b0(&g_menuPage.memcard.unk_b4[18 + (s8)player->unk_a], 98,
                   GetTextLeft(&g_menuPage.memcard.unk_63c) + 28,
                   g_menuPage.memcard.unk_660[0].text.y + 9);
        sprintf(g_518b23, "%s%d\n%s%d\n%s%d", "CARS ", player->unk_36c, "RACES ", player->unk_368,
                "WINS ", player->unk_36a);
        sub_40cda0(g_518b23, &g_menuPage.memcard.unk_860, 99);
        sub_432320(&g_menuPage.memcard.unk_884, sub_458060(g_518b14.saveAnim));
        sub_4328f0(&g_menuPage.memcard.unk_884, g_518b9b.current == 15, 0x1000);
        sub_432560("SAVE\nCHARACTER", &g_menuPage.memcard.unk_884, 99);
        sub_432560("CANCEL", &g_518058, 99);
    }
    switch (state)
    {
    case 1: break;
    case 5:
    case 6:
    case 7:
    case 8: break;
    case 24: break;
    default: sub_431970(dx); break;
    }
}

/* Draws the list of card entries and the text under it. */
// FUNCTION: 0x00431970
void sub_431970(s16 dx)
{
    s8 i;
    u8 shade;

    g_470260 = (g_470260 + 1) % 12;
    if (g_518b9b.current != 4)
    {
        if (!g_518b14.party && (g_5180a0[0].cardType == 1 || g_5180a0[0].cardType == 2) &&
            !g_5180a0[0].freeSlots)
            g_47bda0 = 1;
        else
            g_47bda0 = 0;
    }
    for (i = 0; i < SAVE_MAX_FILES; i++)
    {
        if (g_5180a0[0].count > i)
        {
            if (g_518b14.party && g_5180a0[0].entries[i].used || g_47bda0)
                shade = 64;
            else
                shade = 128;
            switch (g_518b9b.current)
            {
            case 16:
            case 17:
            case 18:
            case 19:
                if (g_5180a0[0].entries[i].key[0] == g_game->saveIds[g_518b14.player].key[0] &&
                    g_5180a0[0].entries[i].key[1] == g_game->saveIds[g_518b14.player].key[1] &&
                    g_5180a0[0].entries[i].key[2] == g_game->saveIds[g_518b14.player].key[2] &&
                    g_5180a0[0].entries[i].seed == g_game->saveIds[g_518b14.player].seed &&
                    g_game->characters[g_518b14.player].unk_b)
                    shade = sub_458060(g_518b14.saveAnim);
                break;
            }
            sub_43c1b0(&g_menuPage.memcard.unk_b4[10 + g_5180a0[0].entries[i].character], 199,
                       g_menuPage.memcard.unk_27c[i].text.x + dx + 8,
                       g_menuPage.memcard.unk_27c[i].text.y + 2);
            g_menuPage.memcard.unk_27c[i].text.alignX = 0;
            sprintf(g_518b23, "      %s", g_5180a0[0].entries[i].name);
            sub_432320(&g_menuPage.memcard.unk_27c[i], shade);
            sub_4328f0(&g_menuPage.memcard.unk_27c[i], g_518b9b.current == 9 &&
                       g_518b14.entry == i, 0x1000);
            sub_4323c0(&g_menuPage.memcard.unk_27c[i], dx, 0);
            sub_432560(g_518b23, &g_menuPage.memcard.unk_27c[i], 199);
        }
        else
        {
            sub_43c3b0(&g_470268, 200, g_menuPage.memcard.unk_27c[i].text.x + dx,
                       g_menuPage.memcard.unk_27c[i].text.y + 1);
        }
        sub_4323c0(&g_menuPage.memcard.unk_904, dx, 0);
        if (g_518b14.party)
        {
            if (!g_5180a0[0].count)
            {
                if (g_470260 < 9)
                    sub_40cda0("NO MMV3 SAVE GAMES FOUND!", &g_menuPage.memcard.unk_904.text, 199);
            }
            else
            {
                sub_4328f0(&g_menuPage.memcard.unk_904, g_518b9b.current == 14, 0x1000);
                sub_432560("LOAD ALL", &g_menuPage.memcard.unk_904, 199);
            }
        }
        else if (!g_47bda0 || g_470260 < 9)
        {
            sprintf(g_518b23, "%d SLOTS FREE", g_5180a0[0].freeSlots);
            sub_40cda0(g_518b23, &g_menuPage.memcard.unk_904.text, 199);
        }
    }
}

/* Opens the name entry keyboard. */
// FUNCTION: 0x00431c70
void sub_431c70(void)
{
    char *name = g_519188.name;
    s32 i;

    *name = 0;
    g_519188.length = 0;
    g_519188.state = 0;
    g_519188.row = 3;
    g_519188.column = 9;
    if (g_517690 == 13 || g_517690 == 14)
        sub_458210(&g_519188.anim, 2, 12, 0, -160, 80, 1);
    else
        sub_458210(&g_519188.anim, 2, 6, 0, -160, 0, 1);
    sub_41d3b0(9, 0);
    for (i = 0; i < 40; i++)
    {
        sub_40cd30(&g_518ba0[i], &g_51763c, 1, 1, i % 10 * 12 - 140, i / 10 * 14 + 8, 12, 14);
        sub_40cbe0(&g_518ba0[i], 64, 64, 64, 0, 0x1000);
    }
    sub_40cd30(&g_519140, &g_51763c, 1, 1, -158, 64, 156, 16);
    sub_40cd30(&g_519164, &g_51763c, 0, 1, -112, 80, 96, 16);
}

/* Runs one frame of name entry; returns 1 when it has closed. */
// FUNCTION: 0x00431d80
s32 sub_431d80(u16 pad)
{
    s32 key;

    switch (g_519188.state)
    {
    default:
        if (pad & 4)
        {
            sub_41d3b0(0, 0);
            g_519188.row = (g_519188.row + 3) % 4;
        }
        else if (pad & 8)
        {
            sub_41d3b0(0, 0);
            g_519188.row = (g_519188.row + 5) % 4;
        }
        else if (pad & 1)
        {
            sub_41d3b0(0, 0);
            g_519188.column = (g_519188.column + 9) % 10;
        }
        else if (pad & 2)
        {
            sub_41d3b0(0, 0);
            g_519188.column = (g_519188.column + 11) % 10;
        }
        key = g_519188.row * 10 + g_519188.column;
        if (pad & 0x140)
        {
            g_5200cc = 0;
            if (sub_431fa0(key))
            {
                if (g_519188.length)
                {
                    if (g_517690 == 14)
                        strcpy(g_game->unk_7a, g_519188.name);
                    else
                        strcpy(g_game->characters[g_game->unk_9c - 1].name, g_519188.name);
                }
                g_519188.state = 2;
                if (g_517690 == 0)
                    sub_458210(&g_519188.anim, 3, 6, 0, 0, -160, 1);
                else
                    sub_458210(&g_519188.anim, 3, 12, 0, 80, -160, 1);
                sub_41d3b0(10, 0);
            }
            if (!g_5200cc)
                sub_41d3b0(6, 0);
        }
        break;
    case 0:
        if (!sub_458010(g_519188.anim))
            g_519188.state = 1;
        break;
    case 2:
        if (!sub_458010(g_519188.anim))
            return 1;
        break;
    }
    sub_432100(g_519188.row * 10 + g_519188.column);
    return 0;
}

/* Applies one key of the keyboard; returns 1 when the name is accepted. */
// FUNCTION: 0x00431fa0
s32 sub_431fa0(s32 key)
{
    switch (key)
    {
    default:
        if (g_519188.length != 8)
        {
            g_519188.name[g_519188.length] = g_474248[key];
            g_519188.name[++g_519188.length] = 0;
        }
        break;
    case 38:
        if (g_519188.length)
            g_519188.name[--g_519188.length] = 0;
        break;
    case 39:
        if (!sub_432020())
            return 1;
        break;
    }
    return 0;
}

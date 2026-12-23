/* Race table lookups and each player's best results. */
#include "results.h"

/* FUNCTION: 0x0045c840 */
int sub_45c840(int group)
{
    switch (g_473580->gameMode) {
    case 4:
    case 6:
        return g_473fd0[group];
    default:
        return g_473f88[group];
    }
}

/* FUNCTION: 0x0045c870 */
int sub_45c870(int group, int track)
{
    u8 sum = 0;
    u8 i;

    for (i = 0; i < group; i++)
        sum += sub_45c840(i);
    return sum + track;
}

/* FUNCTION: 0x0045c8b0 */
int sub_45c8b0(void)
{
    u8 group;
    u8 race;

    group = g_473580->group;
    if (group == 6)
        return sub_404d20(g_473580->unk2978[g_473580->track]);
    race = sub_45c870(group, g_473580->track);
    if (g_473580->unk6D == 4 && g_473580->unk6E == 1) {
        if (g_473fd8[race] == 13)
            return sub_404d20(54);
        return sub_404d20(g_473fd8[race]);
    }
    switch (g_473580->gameMode) {
    case 0:
    case 1:
    case 2:
        return sub_404d20(g_473f90[race]);
    case 4:
    case 6:
        return sub_404d20(g_473fd8[race]);
    default:
        return 1;
    }
}

/* FUNCTION: 0x0045c990 */
s32 sub_45c990(int group)
{
    switch (g_473580->gameMode) {
    case 4:
    case 6:
        return g_473fb0[group];
    default:
        return g_473f70[group];
    }
}

/* FUNCTION: 0x0045c9c0 */
int sub_45c9c0(Player *player, int group, int track)
{
    u8 race = sub_45c870(group, track);

    switch (g_473580->gameMode) {
    case 0:
        return player->results[race] & 3;
    case 1:
        return (player->results[race] & 0x30) >> 4;
    case 2:
        return (player->results[race] & 0xc) >> 2;
    default:
        return 3;
    }
}

/* FUNCTION: 0x0045ca40 */
void sub_45ca40(Player *player, int group, int track, u8 result)
{
    u8 race = sub_45c870(group, track);

    switch (g_473580->gameMode) {
    case 0:
        player->results[race] &= ~3;
        player->results[race] |= result;
        break;
    case 1:
        player->results[race] &= ~0x30;
        player->results[race] |= result << 4;
        break;
    case 2:
        player->results[race] &= ~0xc;
        player->results[race] |= result << 2;
        break;
    }
}

/* FUNCTION: 0x0045cad0 */
void sub_45cad0(Player *player)
{
    u8 first;
    u8 last;
    u8 next;
    u8 group;
    u8 track;

    if (g_473580->group < 3) {
        next = 4;
        last = 2;
        first = 0;
    } else {
        first = last = g_473580->group;
        next = last + 2;
    }
    for (group = first; group <= last; group++) {
        for (track = 0; track < sub_45c840(group); track++) {
            if (sub_45c9c0(player, group, track) == 3)
                return;
        }
    }
    if (next > 6)
        next = 6;
    switch (g_473580->gameMode) {
    case 0:
        if (player->progress0 < next)
            player->progress0 = next;
        break;
    case 1:
        if (player->progress1 < next)
            player->progress1 = next;
        break;
    case 2:
        if (player->progress2 < next)
            player->progress2 = next;
        break;
    }
}

/* FUNCTION: 0x0045cbe0 */
int sub_45cbe0(Player *player)
{
    switch (g_473580->gameMode) {
    case 0:
        return player->progress0;
    case 1:
        return player->progress1;
    case 2:
        return player->progress2;
    default:
        return 6;
    }
}

/* FUNCTION: 0x0045cc20 */
s32 sub_45cc20(int group, int track)
{
    u8 race = sub_45c870(group, track);
    u8 name = sub_404d20(g_473f90[race]);

    return g_46c5f0[name].unk0;
}

/* FUNCTION: 0x0045cc50 */
void sub_45cc50(void)
{
    Player *player = &g_473580->players[g_473580->playerIndex].player;
    int count = sub_45c840(g_473580->group);
    int i;

    for (i = 0; i < count; i++)
        sub_45ca40(player, g_473580->group, i, 3);
}

/* FUNCTION: 0x0045ccb0 */
int sub_45ccb0(int i)
{
    return g_473ff8[i];
}

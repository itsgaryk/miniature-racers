/*
 * Save files on the PC, behind the interface of the PlayStation memory card.
 *
 * Every save lives in one file, savetest.bin in the game's folder: a directory
 * sector, then fifteen slots of four sectors each.
 */

#include <fcntl.h>
#include <io.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#include "loader.h"
#include "savefile.h"

// GLOBAL: 0x004734dc
s32 g_4734dc = 240;

// GLOBAL: 0x004cc840
u8 g_4cc840[SAVE_PORTS][SAVE_SLOTS];
// GLOBAL: 0x004cc848
char g_4cc848[0x240];
// GLOBAL: 0x004cca88
u8 g_4cca88[SAVE_PORTS][SAVE_SLOTS];
// GLOBAL: 0x004cca90
saveHeader_t g_4cca90;
// GLOBAL: 0x004ccc90
char g_4ccc90[0x20];
// GLOBAL: 0x004cccb0
saveDirectory_t g_4cccb0;

// GLOBAL: 0x004cceb0
char g_4cceb0[SAVE_SECTOR_SIZE];

/*
 * The original's list of headers is unknown. VC 4.1 breaks ties between
 * registers by how many symbols it has seen, and this list reproduces the
 * original's choices; malloc.h is here only for that.
 */

#define SAVE_FILE_NAME      "savetest.bin"
#define SAVE_FILE_SECTORS   4
#define SAVE_FILE_OFFSET(i) ((i) * SAVE_FILE_SECTORS * SAVE_SECTOR_SIZE + SAVE_SECTOR_SIZE)

/* Lists the saves in savetest.bin; creates an empty file when there is none. */
// FUNCTION: 0x00446ae0
void sub_446ae0(char *path, saveList_t *list)
{
    int file;
    int i;
    char *entry;
    long magic;

    if (!path || !list)
    {
        return;
    }
    list->count = 0;
    if (!sub_4133f0(g_4cc848, g_4cceb0))
    {
        return;
    }
    strcat(g_4cc848, SAVE_FILE_NAME);
    file = _open(g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE);
    if (file > 0)
    {
        _lseek(file, 0, SEEK_SET);
        _read(file, &g_4cccb0, SAVE_SECTOR_SIZE);
        _close(file);
        if (g_4cccb0.magic == SAVE_MAGIC)
        {
            entry = g_4cccb0.names[0];
            for (i = 0; i < SAVE_MAX_FILES; i++)
            {
                if (*entry)
                {
                    strcpy(list->names[list->count], entry);
                    list->count++;
                }
                entry += SAVE_NAME_SIZE;
            }
            return;
        }
    }

    memset(g_4cceb0, 0, SAVE_SECTOR_SIZE);
    file = _open(g_4cc848, O_RDWR | O_CREAT | O_TRUNC | O_BINARY, S_IREAD | S_IWRITE);
    if (file > 0)
    {
        magic = SAVE_MAGIC;
        _write(file, &magic, sizeof(magic));
        _write(file, g_4cceb0, SAVE_SECTOR_SIZE - sizeof(magic));
        for (i = 0; i < SAVE_MAX_FILES; i++)
        {
            _write(file, g_4cceb0, SAVE_SECTOR_SIZE);
            _write(file, g_4cceb0, SAVE_SECTOR_SIZE);
            _write(file, g_4cceb0, SAVE_SECTOR_SIZE);
            _write(file, g_4cceb0, SAVE_SECTOR_SIZE);
        }
        _close(file);
    }
}

/* Checks a card and, if list is given, fills it with the saves on the card. */
// FUNCTION: 0x00446cc0
int sub_446cc0(int port, int slot, int unused, saveList_t *list)
{
    int result;
    unsigned char card;

    card = (port << 4) + slot;
    result = SAVE_CARD_OK;
    g_4cca88[port][slot] = 0;
    g_4cc840[port][slot] = 0;
    if (list)
    {
        sprintf(g_4ccc90, "a:\\", card);
        sub_446ae0(g_4ccc90, list);
    }
    if (g_4cc840[port][slot])
    {
        result = SAVE_CARD_ERROR;
    }
    return result;
}

/* Says whether a card can be used. */
// FUNCTION: 0x00446d30
int sub_446d30(unsigned short port, unsigned short slot)
{
    int result;

    result = sub_446cc0(port, slot, 0, NULL);
    if (result == SAVE_CARD_OK || result == SAVE_CARD_NEW)
    {
        return 1;
    }
    return 0;
}

/* Resets the state of every card slot. */
// FUNCTION: 0x00446d60
void sub_446d60(void)
{
    int port;
    int slot;

    for (port = 0; port < SAVE_PORTS; port++)
    {
        for (slot = 0; slot < SAVE_SLOTS; slot++)
        {
            g_4cca88[port][slot] = 1;
            g_4cc840[port][slot] = 0;
        }
    }
}

/* Writes a save into the first free slot, building its header; returns 1 when written. */
// FUNCTION: 0x00446d80
int sub_446d80(char *name, int port, int slot, void *data, unsigned int size, char *title,
               saveHeader_t *header)
{
    int file;
    int i;
    char *entry;

    if (name && data && title && header)
    {
        if (sub_4133f0(g_4cc848, g_4cceb0))
        {
            strcat(g_4cc848, SAVE_FILE_NAME);
            file = _open(g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE);
            if (file > 0)
            {
                _lseek(file, 0, SEEK_SET);
                _read(file, &g_4cccb0, SAVE_SECTOR_SIZE);
                _lseek(file, 0, SEEK_SET);

                /* look for a free entry; entry is NULL when there is one */
                entry = g_4cccb0.names[0];
                for (i = 0; i < SAVE_MAX_FILES; i++)
                {
                    if (!*entry)
                    {
                        entry = NULL;
                        break;
                    }
                    entry += SAVE_NAME_SIZE;
                }
                if (entry)
                {
                    _close(file);
                    return 0;
                }

                /* the name goes in only once the data is safely written */
                entry = g_4cccb0.names[i];
                *entry = 0;
                _write(file, &g_4cccb0, SAVE_SECTOR_SIZE);
                _lseek(file, SAVE_FILE_OFFSET(i), SEEK_SET);
                header->blocks = (size + SAVE_SECTOR_SIZE + 0x1FFF) >> 13;
                header->magic[0] = 'S';
                header->magic[1] = 'C';
                header->iconFlag = 0x11;
                strncpy(header->title, title, sizeof(header->title));
                sprintf(g_4ccc90, "a:\\%s", name);
                if (_write(file, header, SAVE_SECTOR_SIZE) != SAVE_SECTOR_SIZE)
                {
                    _close(file);
                    sub_4471b0(name, port, slot);
                    return 0;
                }
                size = (size + 0x7F) & ~0x7F;
                if (_write(file, data, size) != (int)size)
                {
                    _close(file);
                    sub_4471b0(name, port, slot);
                    return 0;
                }
                _lseek(file, 0, SEEK_SET);
                strcpy(entry, name);
                _write(file, &g_4cccb0, SAVE_SECTOR_SIZE);
                _close(file);
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

/*
 * Reads a save's header and, if data is given, its data; returns 1 when read.
 * Relies on the directory that an earlier call left in memory.
 */
// FUNCTION: 0x00447000
int sub_447000(char *name, int port, int slot, void *data, unsigned int size, saveHeader_t *header)
{
    int file;
    char *entry;
    int i;
    unsigned int count;

    if (!name)
    {
        return 0;
    }
    if (!header)
    {
        header = &g_4cca90;
    }
    if (!sub_4133f0(g_4cc848, g_4cceb0))
    {
        return 0;
    }
    strcat(g_4cc848, SAVE_FILE_NAME);
    file = _open(g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE);
    if (file < 0)
    {
        return 0;
    }

    /* look for the name; entry is NULL when it is there */
    entry = g_4cccb0.names[0];
    for (i = 0; i < SAVE_MAX_FILES; i++)
    {
        if (*entry && !strcmp(name, entry))
        {
            entry = NULL;
            break;
        }
        entry += SAVE_NAME_SIZE;
    }
    if (entry)
    {
        _close(file);
        return 0;
    }
    _lseek(file, SAVE_FILE_OFFSET(i), SEEK_SET);
    if (_read(file, header, SAVE_SECTOR_SIZE) < 0)
    {
        _close(file);
        return 0;
    }
    if (data)
    {
        if (!size)
        {
            size = (header->blocks << 13) - SAVE_SECTOR_SIZE;
        }
        else
        {
            size = (size + 0x7F) & ~0x7F;
        }
        count = _read(file, data, size);
        if (count != size)
        {
            _close(file);
            return 0;
        }
    }
    _close(file);
    return 1;
}

/* Deletes a save by clearing its directory entry. */
// FUNCTION: 0x004471b0
void sub_4471b0(char *name, int port, int slot)
{
    int file;
    int i;
    char *entry;

    if (!sub_4133f0(g_4cc848, g_4cceb0))
    {
        return;
    }
    strcat(g_4cc848, SAVE_FILE_NAME);
    file = _open(g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE);
    if (file > 0)
    {
        _lseek(file, 0, SEEK_SET);
        _read(file, &g_4cccb0, SAVE_SECTOR_SIZE);
        _lseek(file, 0, SEEK_SET);
        entry = g_4cccb0.names[0];
        for (i = 0; i < SAVE_MAX_FILES; i++)
        {
            if (*entry && !strcmp(name, entry))
            {
                *entry = 0;
                _write(file, &g_4cccb0, SAVE_SECTOR_SIZE);
                _close(file);
                return;
            }
            entry += SAVE_NAME_SIZE;
        }
        _close(file);
    }
}

/*
 * Says whether a save of this name exists.
 * It reads only part of the directory, so later names may be out of date.
 */
// FUNCTION: 0x004472d0
int sub_4472d0(char *name, int port, int slot)
{
    int file;
    int i;
    char *entry;

    if (sub_4133f0(g_4cc848, g_4cceb0))
    {
        strcat(g_4cc848, SAVE_FILE_NAME);
        file = _open(g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE);
        if (file > 0)
        {
            _lseek(file, 0, SEEK_SET);
            _read(file, &g_4cccb0, 0x80);
            _close(file);
            entry = g_4cccb0.names[0];
            for (i = 0; i < SAVE_MAX_FILES; i++)
            {
                if (*entry && !strcmp(name, entry))
                {
                    return 1;
                }
                entry += SAVE_NAME_SIZE;
            }
        }
    }
    return 0;
}

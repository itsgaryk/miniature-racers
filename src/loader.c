#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "directx.h"
#include "loader_local.h"
#include "trackcol.h"

// GLOBAL: 0x0046d760
carCache_t g_carCache = { 0, 0, 0, { 0 } };
// GLOBAL: 0x0046d7ac
carEntry_t *g_carDirectory = 0;
// GLOBAL: 0x0046d7b0
s32 g_46d7b0 = -1;
// GLOBAL: 0x0046d7b4
s32 g_levelFileSize = 0;
// GLOBAL: 0x0046d7b8
u8 *g_levelFile = 0;
// GLOBAL: 0x0046d7bc
void *g_tileData = 0;
// GLOBAL: 0x0046d7c0
s32 g_tileSize = 0;
// GLOBAL: 0x0046d7c8
char *g_levelNames[LEVEL_COUNT] =
{
    "", "levels\\breaky\\breaky1.bin",
    "levels\\breaky\\breaky2.bin", "levels\\breaky\\breaky3.bin",
    "levels\\breaky\\breaky4.bin", "levels\\breaky\\breaky5.bin",
    "levels\\breaky\\breaky6.bin", "levels\\breaky\\breaky7.bin",
    "", "",
    "", "levels\\garden\\garden1.bin",
    "levels\\garden\\garden2.bin", "levels\\garden\\garden3.bin",
    "levels\\garden\\garden4.bin", "levels\\garden\\garden5.bin",
    "levels\\garden\\garden6.bin", "levels\\garden\\garden7.bin",
    "", "",
    "", "levels\\pool\\pool1.bin",
    "levels\\pool\\pool2.bin", "levels\\pool\\pool3.bin",
    "levels\\pool\\pool4.bin", "levels\\pool\\pool5.bin",
    "", "",
    "", "",
    "", "levels\\lab\\lab1.bin",
    "levels\\lab\\lab2.bin", "levels\\lab\\lab3.bin",
    "levels\\lab\\lab4.bin", "levels\\lab\\lab5.bin",
    "levels\\lab\\lab6.bin", "levels\\lab\\lab7.bin",
    "", "",
    "", "levels\\cherry\\cherry1.bin",
    "levels\\cherry\\cherry2.bin", "levels\\cherry\\cherry3.bin",
    "levels\\cherry\\cherry4.bin", "levels\\cherry\\cherry5.bin",
    "", "",
    "", "",
    "", "levels\\beach\\beach1.bin",
    "levels\\beach\\beach2.bin", "levels\\beach\\beach3.bin",
    "levels\\beach\\beach4.bin", "levels\\beach\\beach5.bin",
    "levels\\beach\\beach6.bin", "",
    "", "",
    "", "levels\\rest\\rest1.bin",
    "levels\\rest\\rest2.bin", "levels\\rest\\rest3.bin",
    "levels\\rest\\rest4.bin", "levels\\rest\\rest5.bin",
    "", "",
    "", "",
    "", "levels\\school\\school1.bin",
    "levels\\school\\school2.bin", "levels\\school\\school3.bin",
    "levels\\school\\school4.bin", "levels\\school\\school5.bin",
    "levels\\school\\school6.bin", "",
    "", "",
    "", "levels\\front\\frontend.bin",
    "levels\\front\\prerace.bin", "levels\\cars.bin"
};
// GLOBAL: 0x0046d918
char *g_tileSetNames[10] =
{
    "levels\\breaky\\breaky.tbs", "levels\\garden\\garden.tbs",
    "levels\\pool\\pool.tbs", "levels\\lab\\lab.tbs",
    "levels\\cherry\\cherry.tbs", "levels\\beach\\beach.tbs",
    "levels\\rest\\rest.tbs", "levels\\school\\school.tbs",
    "levels\\front\\frontend.tbs", 0
};
// GLOBAL: 0x0046d940
char *g_lessonNames[LESSON_COUNT + 1] =
{
    "streams\\driv\\english\\lesson1.smk", "streams\\driv\\english\\lesson2.smk",
    "streams\\driv\\english\\lesson3.smk", "streams\\driv\\english\\lesson4.smk",
    "streams\\driv\\english\\lesson5.smk", 0
};
// GLOBAL: 0x0046d958
carPageRect_t g_carRects[CAR_SLOTS] =
{
    { 1, 0, 0 },
    { 1, 128, 0 },
    { 1, 0, 128 },
    { 0, 0, 0 },
    { 0, 0, 128 },
    { 0, 128, 0 },
    { 0, 128, 128 },
    { 1, 128, 128 }
};
// GLOBAL: 0x0046d988
carRect_t g_carSmallRects[CAR_SLOTS] =
{ { 0, 64 }, { 64, 64 }, { 128, 64 }, { 0, 0 }, { 128, 0 }, { 64, 0 }, { 192, 0 }, { 192, 64 } };

// GLOBAL: 0x00539d80
s16 g_539d80[8];
// GLOBAL: 0x00592e30
carSlot_t g_carSlots[CAR_SLOTS];
// GLOBAL: 0x005930d0
image_t g_5930d0;

// GLOBAL: 0x005930e0
level_t g_levelData;

/* returns the loaded tile file */
// FUNCTION: 0x004133e0
void sub_4133e0(char **data, int *size)
{
    *size = g_tileSize;
    *data = (char *)g_tileData;
}

/* reads the install path and the CD drive from the registry; either may be NULL */
// FUNCTION: 0x004133f0
s32 sub_4133f0(char *path, char *drive)
{
    DWORD type;
    DWORD size;
    HKEY key;

    RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software\\Toolbox Design\\Micro Machines V3", 0,
                  KEY_ALL_ACCESS, &key);
    if (path)
    {
        RegQueryValueExA(key, "Path", 0, &type, 0, &size);
        if (type == REG_SZ)
            RegQueryValueExA(key, "Path", 0, &type, (BYTE *)path, &size);
        else
            return 0;
    }
    if (drive)
    {
        RegQueryValueExA(key, "Drive", 0, &type, 0, &size);
        if (type == REG_SZ)
            RegQueryValueExA(key, "Drive", 0, &type, (BYTE *)drive, &size);
        else
            return 0;
    }
    return 1;
}

/* opens the first of the two files that exists; the other name is overwritten with a message */
// FUNCTION: 0x004134d0
s32 sub_4134d0(char *path, char *drive, s32 *size)
{
    struct _stat info;
    int file;

    if (_stat(path, &info) == 0)
    {
        file = _open(path, _O_BINARY);
        if (file != -1)
        {
            *size = info.st_size;
            sprintf(drive, "opened file - %s \n", path);
            return file;
        }
    }
    if (_stat(drive, &info) == 0)
    {
        file = _open(drive, _O_BINARY);
        if (file != -1)
        {
            *size = info.st_size;
            sprintf(path, "opened file - %s\n", drive);
            return file;
        }
    }
    return -1;
}

/* loads a whole file into a new buffer */
// FUNCTION: 0x00413580
s32 sub_413580(char *path, char *drive, void **data, s32 *size)
{
    int file;

    file = sub_4134d0(path, drive, size);
    if (file == -1)
        return 0;
    *data = malloc(*size);
    _read(file, *data, *size);
    _close(file);
    return 1;
}

/* copies a level file from the CD to levels\cached.bin */
// FUNCTION: 0x004135d0
void sub_4135d0(s32 level)
{
    char path[512];
    char drive[512];

    if (level < 0 || level >= sizeof(g_levelNames) / sizeof(g_levelNames[0]) ||
        !g_levelNames[level])
        return;
    if (!sub_4133f0(path, drive))
        return;
    strcat(path, "levels\\cached.bin");
    strcat(drive, g_levelNames[level]);
    if (!CopyFileA(drive, path, FALSE))
    {
        GetLastError();
        DeleteFileA(path);
        exit(-999);
    }
    if (!SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL))
    {
        DeleteFileA(path);
        exit(-999);
    }
    sprintf(path, "cached file - %s\n", g_levelNames[level]);
}

/* copies a driving school video from the CD to the hard disc */
// FUNCTION: 0x00413710
void sub_413710(s32 lesson)
{
    char path[512];
    char drive[512];

    if (lesson < 0 || lesson >= LESSON_COUNT)
        return;
    if (!sub_4133f0(path, drive))
        return;
    strcat(path, "cdscache.smk");
    strcat(drive, g_lessonNames[lesson]);
    if (!CopyFileA(drive, path, FALSE))
    {
        GetLastError();
        DeleteFileA(path);
        exit(-999);
    }
    if (!SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL))
    {
        DeleteFileA(path);
        exit(-999);
    }
    sprintf(path, "cached file - %s\n", g_lessonNames[lesson]);
}

/* loads level g_levelData.number and its tile file and indexes the chunks */
// FUNCTION: 0x00413840
void sub_413840(void)
{
    char drive[512];
    u8 *ptr;
    s32 tag;
    int i, shadowCount;
    s32 size;
    int modelCount, pageCount, collisionCount, animCount;
    char path[512];
    int bpalCount, epalCount;
    model_t *model;
    int j;

    modelCount = 0;
    pageCount = 0;
    collisionCount = 0;
    shadowCount = 0;
    animCount = 0;
    bpalCount = 0;
    epalCount = 0;
    for (i = 0; i < 256; i++)
    {
        g_levelData.models[i] = 0;
        g_levelData.pages[i] = 0;
        if (g_levelData.normals[i])
        {
            free(g_levelData.normals[i]);
            g_levelData.normals[i] = 0;
        }
    }
    g_levelData.marks = 0;
    memset(g_levelData.shadows, 0, sizeof(g_levelData.shadows));
    g_levelData.pshd = 0;
    sub_413e30();

    if (g_levelData.number < 0 || g_levelData.number >= sizeof(g_levelNames) / sizeof(g_levelNames[0]) ||
        !g_levelNames[g_levelData.number])
    {
        g_levelData.loadError = LOAD_BAD_LEVEL;
        return;
    }
    if (!sub_4133f0(path, drive))
    {
        g_levelData.loadError = LOAD_NOT_INSTALLED;
        return;
    }
    if (g_levelData.number >= LEVEL_FILE_COUNT)
    {
        strcat(path, g_levelNames[g_levelData.number]);
        strcat(drive, g_levelNames[g_levelData.number]);
    }
    else
    {
        strcat(path, "levels\\cached.bin");
        strcat(drive, g_levelNames[g_levelData.number]);
    }
    if (!sub_413580(path, drive, (void **)&g_levelFile, &g_levelFileSize))
    {
        g_levelData.loadError = LOAD_NO_LEVEL_FILE;
        return;
    }

    ptr = g_levelFile;
    while (ptr - g_levelFile < g_levelFileSize)
    {
        tag = *(s32 *)ptr;
        ptr += 4;
        switch (tag)
        {
        case TAG_SHAD:
            g_levelData.shadows[shadowCount].model = (model_t *)(ptr + 4);
            sub_404580(g_levelData.shadows[shadowCount].model);
            shadowCount++;
            break;
        case TAG_CRED: g_levelData.credits = ptr + 4; break;
        case TAG_PSHD:
            g_levelData.pshd = ptr + 4;
            sub_404580((model_t *)g_levelData.pshd);
            break;
        case TAG_PAGE: g_levelData.pages[pageCount++] = ptr + 4; break;
        case TAG_PALE: g_levelData.palette = (struct tagRGBQUAD *)(ptr + 4); break;
        case TAG_BOBJ: g_levelData.bobj = (u16 *)(ptr + 4); break;
        case TAG_FMAK:
            g_levelData.groups = (imageGroups_t *)(ptr + 4);
            /* falls through */
        case TAG_ANIM: g_levelData.anims[animCount++] = (faceAnim_t *)(ptr + 4); break;
        case TAG_MARK: g_levelData.marks = (imageBases_t *)(ptr + 4); break;
        case TAG_BPAL: g_levelData.bpal[bpalCount++] = ptr + 4; break;
        case TAG_EPAL: g_levelData.epal[epalCount++] = ptr + 4; break;
        case TAG_COLL: g_levelData.collision[collisionCount++] = ptr + 4; break;
        case TAG_CAMP: g_levelData.camp = (struct gridPoint_t *)(ptr + 4); break;
        case TAG_SELS: g_levelData.sels = ptr + 4; break;
        case TAG_IPOS:
            g_levelData.images = (image_t *)(ptr + 4);
            g_levelData.imageCount = *(s32 *)ptr / (s32)sizeof(image_t);
            break;
        case TAG_SHET: g_levelData.sheetData = ptr + 4; break;
        case TAG_OBJT:
            if (*(s32 *)ptr)
            {
                g_levelData.models[modelCount] = (model_t *)(ptr + 4);
                sub_404580(g_levelData.models[modelCount]);
                sub_404610(modelCount);
                modelCount++;
            }
            else
            {
                g_levelData.models[modelCount++] = 0;
            }
            break;
        }
        size = *(s32 *)ptr;
        ptr += size + 4;
    }

    if (!sub_4133f0(path, drive))
    {
        g_levelData.loadError = LOAD_NOT_INSTALLED;
        return;
    }
    strcat(path, g_tileSetNames[g_levelData.number / 10]);
    strcat(drive, g_tileSetNames[g_levelData.number / 10]);
    if (!sub_413580(path, drive, &g_tileData, &g_tileSize))
    {
        g_levelData.loadError = LOAD_NO_TILE_FILE;
        return;
    }

    g_levelData.pages[pageCount] = 0;
    g_levelData.models[modelCount] = 0;
    g_levelData.collision[collisionCount] = 0;
    g_levelData.loadError = LOAD_OK;
    g_levelData.shadowCount = shadowCount;

    /* the models of this level are stored at a quarter of the size (guess) */
    if (g_levelData.number == 82)
    {
        for (i = 0; i < 3; i++)
        {
            model = g_levelData.models[i];
            for (j = 0; j < model->vertexCount; j++)
            {
                model->vertices[j].vx <<= 2;
                model->vertices[j].vy <<= 2;
                model->vertices[j].vz <<= 2;
            }
        }
        for (i = 10; i < 16; i++)
        {
            model = g_levelData.models[i];
            for (j = 0; j < model->vertexCount; j++)
            {
                model->vertices[j].vx <<= 2;
                model->vertices[j].vy <<= 2;
                model->vertices[j].vz <<= 2;
            }
        }
        model = g_levelData.models[20];
        for (j = 0; j < model->vertexCount; j++)
        {
            model->vertices[j].vx <<= 2;
            model->vertices[j].vy <<= 2;
            model->vertices[j].vz <<= 2;
        }
    }
}

/* frees the level and tile files */
// FUNCTION: 0x00413e30
void sub_413e30(void)
{
    if (g_levelFile)
        free(g_levelFile);
    if (g_tileData)
        free(g_tileData);
    g_46d7b0 = -1;
    g_tileData = 0;
    g_levelFile = 0;
}

/* sets bit 15 of every image position's page */
// FUNCTION: 0x00413e70
void sub_413e70(void)
{
    int i;

    if (g_levelData.images)
    {
        for (i = 0; i < g_levelData.imageCount; i++)
            g_levelData.images[i].flags.all |= 0x8000;
    }
}

/* empties the car cache and gives each slot its chosen car */
// FUNCTION: 0x00413eb0
void sub_413eb0(void)
{
    int i;

    if (g_carCache.buffer)
        free(g_carCache.buffer);
    memset(&g_carCache, 0, sizeof(g_carCache));
    for (i = 0; i < CAR_SLOTS; i++)
    {
        if (g_carSlots[i].buffer)
            free(g_carSlots[i].buffer);
        memset(&g_carSlots[i], 0, sizeof(g_carSlots[i]));
        g_carSlots[i].car = g_539d80[i];
    }
}

/* lists the engine sounds of all slots */
// FUNCTION: 0x00413f10
void sub_413f10(s32 **samples, s32 *sizes)
{
    int i;
    int j;

    for (i = 0; i < CAR_SLOTS; i++)
    {
        for (j = 0; j < CAR_SAMPLES; j++)
        {
            samples[i * CAR_SAMPLES + j] = g_carSlots[i].samples[j];
            sizes[i * CAR_SAMPLES + j] = g_carSlots[i].sampleSizes[j];
        }
    }
}

/* counts a player using a car slot */
// FUNCTION: 0x00413f50
void sub_413f50(s32 slot)
{ g_carSlots[slot].uses++; }

/* reads the chosen cars from cars.bin and allocates the car cache */
// FUNCTION: 0x00413f60
void sub_413f60(void)
{
    char path[512];
    char drive[512];
    s32 size;
    s32 tag;
    int file;
    carEntry_t *directory;
    int i;
    int modelCount;
    int sampleCount;
    int pageCount;
    u8 *ptr;

    if (!sub_4133f0(path, drive))
    {
        g_levelData.loadError = LOAD_NOT_INSTALLED;
        return;
    }
    strcat(path, g_levelNames[LEVEL_CARS]);
    strcat(drive, g_levelNames[LEVEL_CARS]);
    file = sub_4134d0(path, drive, &size);
    if (file == -1)
    {
        g_carSlots[0].failed = 1;
        return;
    }
    _read(file, &tag, 4);
    if (tag == TAG_CARS)
    {
        _read(file, &size, 4);
        directory = (carEntry_t *)malloc(size);
        _read(file, directory, size);
        for (i = 0; i < CAR_SLOTS; i++)
        {
            memset(g_carSlots[i].models, 0, sizeof(g_carSlots[i].models));
            memset(g_carSlots[i].modelSizes, 0, sizeof(g_carSlots[i].modelSizes));
            if (g_carSlots[i].uses)
            {
                size = directory[g_carSlots[i].car].size;
                g_carSlots[i].buffer = (u8 *)malloc(size);
                _lseek(file, directory[g_carSlots[i].car].offset, SEEK_SET);
                _read(file, g_carSlots[i].buffer, size);
                pageCount = 0;
                modelCount = 0;
                sampleCount = 0;
                ptr = g_carSlots[i].buffer;
                while (ptr - g_carSlots[i].buffer < size)
                {
                    tag = *(s32 *)ptr;
                    ptr += 4;
                    switch (tag)
                    {
                    case TAG_PAGE: g_carSlots[i].pages[pageCount++] = ptr + 4; break;
                    case TAG_SAMP:
                        if (*(s32 *)ptr)
                        {
                            g_carSlots[i].sampleSizes[sampleCount] = *(s32 *)ptr + 4;
                            g_carSlots[i].samples[sampleCount] = (s32 *)ptr;
                            sampleCount++;
                        }
                        else
                        {
                            g_carSlots[i].sampleSizes[sampleCount] = 0;
                            g_carSlots[i].samples[sampleCount] = 0;
                            sampleCount++;
                        }
                        break;
                    case TAG_OBJT:
                        if (*(s32 *)ptr)
                        {
                            g_carSlots[i].modelSizes[modelCount] = *(s32 *)ptr;
                            g_carSlots[i].models[modelCount++] = (model_t *)(ptr + 4);
                        }
                        else
                        {
                            g_carSlots[i].models[modelCount++] = 0;
                        }
                        break;
                    }
                    ptr += *(s32 *)ptr + 4;
                }
            }
        }
        free(directory);
    }
    else
    {
        g_carSlots[0].failed = 1;
    }
    _close(file);

    size = 0;
    for (i = 0; i < CAR_SLOTS; i++)
    {
        if (g_carSlots[i].uses)
        {
            size += g_carSlots[i].modelSizes[0] * g_carSlots[i].uses;
            size += g_carSlots[i].modelSizes[1] * g_carSlots[i].uses;
        }
    }
    g_carCache.buffer = (u8 *)malloc(size + 0x30000);
    memset(g_carCache.buffer, 0, size + 0x30000);
    g_carCache.next = g_carCache.buffer + 0x30000;
    g_carCache.count = 0;
}

/* reads the directory of cars.bin, for loading cars one at a time */
// FUNCTION: 0x004142a0
void sub_4142a0(void)
{
    char path[512];
    char drive[512];
    s32 size;
    s32 tag;
    int file;
    int i;

    if (g_carDirectory)
        free(g_carDirectory);
    if (!sub_4133f0(path, drive))
    {
        g_levelData.loadError = LOAD_NOT_INSTALLED;
        return;
    }
    strcat(path, g_levelNames[LEVEL_CARS]);
    strcat(drive, g_levelNames[LEVEL_CARS]);
    file = sub_4134d0(path, drive, &size);
    if (file == -1)
    {
        g_carSlots[0].failed = 1;
        return;
    }
    _read(file, &tag, 4);
    if (tag == TAG_CARS)
    {
        _read(file, &size, 4);
        g_carDirectory = (carEntry_t *)malloc(size);
        _read(file, g_carDirectory, size);
    }
    g_carCache.buffer = (u8 *)malloc(0x50000);
    g_carCache.next = g_carCache.buffer + 0x30000;
    g_carCache.count = 0;
    for (i = 0; i < 3; i++)
        g_levelData.pages[128 + i] = g_carCache.buffer + i * 0x10000;
}

/* loads one car through slot 0 into cache position `slot` */
// FUNCTION: 0x00414420
void sub_414420(s32 car, s32 slot, s32 colour)
{
    char path[512];
    char drive[512];
    s32 size;
    int file;
    u8 *ptr;
    s32 tag;
    s32 length;
    int pageCount;
    int modelCount;

    if (!g_carDirectory)
        return;
    if (!sub_4133f0(path, drive))
    {
        g_levelData.loadError = LOAD_NOT_INSTALLED;
        return;
    }
    strcat(path, g_levelNames[LEVEL_CARS]);
    strcat(drive, g_levelNames[LEVEL_CARS]);
    file = sub_4134d0(path, drive, &size);
    if (file == -1)
    {
        g_carSlots[slot].failed = 1;
        return;
    }
    pageCount = 0;
    size = g_carDirectory[car].size;
    g_carSlots[0].buffer = (u8 *)malloc(size);
    _lseek(file, g_carDirectory[car].offset, SEEK_SET);
    _read(file, g_carSlots[0].buffer, size);
    _close(file);
    modelCount = 0;
    ptr = g_carSlots[0].buffer;
    while (ptr - g_carSlots[0].buffer < size)
    {
        tag = *(s32 *)ptr;
        ptr += 4;
        switch (tag)
        {
        case TAG_PAGE: g_carSlots[0].pages[pageCount++] = ptr + 4; break;
        case TAG_OBJT:
            length = *(s32 *)ptr;
            if (length)
            {
                g_carSlots[0].modelSizes[modelCount] = length;
                g_carSlots[0].models[modelCount++] = (model_t *)(ptr + 4);
            }
            else
            {
                g_carSlots[0].models[modelCount++] = 0;
            }
            break;
        }
        ptr += *(s32 *)ptr + 4;
    }
    g_carCache.count = slot;
    g_carCache.next = g_carCache.buffer + slot * 0x4000 + 0x30000;
    sub_414630(0, colour);
    free(g_carSlots[0].buffer);
    memset(&g_carSlots[0], 0, sizeof(g_carSlots[0]));
    g_levelData.models[CAR_MODELS + slot * 2] = g_carCache.models[slot * 2];
    g_levelData.models[CAR_MODELS + slot * 2 + 1] = g_carCache.models[slot * 2 + 1];
}

/* copies a car's models and textures into the cache, in the given colour */
// FUNCTION: 0x00414630
void sub_414630(s32 slot, s32 colour)
{
    image_t *pos;
    u8 *src;
    u8 *dst;
    int page;
    int x;
    int y;
    int i;
    int j;

    switch (g_levelData.number)
    {
    case 41:
    case 42:
    case 43:
    case 44:
    case 45: pos = g_levelData.images + 334; break;
    case 81: pos = g_levelData.images + 1038; break;
    case 82: pos = g_levelData.images + 1092; break;
    }
    memcpy(&g_5930d0, pos, sizeof(g_5930d0));

    memcpy(g_carCache.next, g_carSlots[slot].models[0], g_carSlots[slot].modelSizes[0]);
    g_carCache.models[g_carCache.count * 2] = (model_t *)g_carCache.next;
    sub_404580(g_carCache.models[g_carCache.count * 2]);
    g_carCache.next += g_carSlots[slot].modelSizes[0];
    memcpy(g_carCache.next, g_carSlots[slot].models[1], g_carSlots[slot].modelSizes[1]);
    g_carCache.models[g_carCache.count * 2 + 1] = (model_t *)g_carCache.next;
    sub_404580(g_carCache.models[g_carCache.count * 2 + 1]);
    g_carCache.next += g_carSlots[slot].modelSizes[1];

    page = g_carCache.count / 4;
    x = (g_carCache.count & 1) << 7;
    y = ((g_carCache.count / 2) & 1) << 7;
    sub_4149d0(g_carCache.models[g_carCache.count * 2], page, x, y, pos);
    dst = g_carCache.buffer + (((page << 8) + y) << 8) + x;
    src = g_carSlots[slot].pages[g_carRects[colour].page] + (g_carRects[colour].y << 8) +
          g_carRects[colour].x;
    for (i = 0; i < 128; i++)
    {
        for (j = 0; j < 128; j++)
            *dst++ = *src++;
        dst += 256 - 128;
        src += 256 - 128;
    }

    x = (g_carCache.count & 3) << 6;
    y = (g_carCache.count / 4) << 6;
    sub_4149d0(g_carCache.models[g_carCache.count * 2 + 1], 2, x, y, pos);
    dst = g_carCache.buffer + 0x20000 + (y << 8) + x;
    src = g_carSlots[slot].pages[2] + (g_carSmallRects[colour].y << 8) + g_carSmallRects[colour].x;
    for (i = 0; i < 64; i++)
    {
        for (j = 0; j < 64; j++)
            *dst++ = *src++;
        dst += 256 - 64;
        src += 256 - 64;
    }
    g_carCache.count++;
}

/* paints a car's silhouette, upside down, in one colour */
// FUNCTION: 0x004148f0
void sub_4148f0(int slot, u8 colour)
{
    u8 *src;
    u8 *dst;
    int i;
    int j;
    int x;
    int y;

    if (!g_carSlots[slot].buffer)
        return;
    x = (slot & 3) << 6;
    y = (slot / 4) << 6;
    dst = g_carCache.buffer + 0x28000 + (y << 8) + x;
    src = g_carSlots[slot].pages[2] + 0xbf00;
    for (i = 0; i < 64; i++)
    {
        for (j = 0; j < 64; j++)
        {
            if (*src++)
                *dst++ = colour;
            else
                *dst++ = 0;
        }
        dst += 256 - 64;
        src -= 256 + 64;
    }
}

/* frees the car slots and the directory of cars.bin */
// FUNCTION: 0x00414980
void sub_414980(void)
{
    int i;

    for (i = 0; i < CAR_SLOTS; i++)
    {
        if (g_carSlots[i].buffer)
            free(g_carSlots[i].buffer);
        memset(&g_carSlots[i], 0, sizeof(g_carSlots[i]));
    }
    if (g_carDirectory)
    {
        free(g_carDirectory);
        g_carDirectory = 0;
    }
}

/* moves a cached car model's texture coordinates to its place in the cache */
// FUNCTION: 0x004149d0
void sub_4149d0(model_t *model, int page, int x, int y, image_t *pos)
{
    poly_t *face;
    int i;
    int j;
    s32 *uv;    /* a corner's u and v */

    page += 128;
    face = model->polygons;
    x <<= 16;
    y <<= 16;
    for (i = 0; i < model->polygonCount; i++)
    {
        face->corners[0].texture = (face->corners[0].texture & 0xff00) | page;
        uv = &face->corners[0].u;
        for (j = 0; j < face->cornerCount + 1;
             uv += sizeof(corner_t) / sizeof(s32), j++)
        {
            if (uv[0] >= 0x800000 && uv[1] >= 0x800000)
            {
                uv[0] += (pos->u - 128) << 16;
                uv[1] += (pos->v - 128) << 16;
                face->corners[0].texture = (u16)pos->flags.all;
            }
            else
            {
                uv[0] += x;
                uv[1] += y;
            }
        }
        face = (poly_t *)((char *)face + (face->size & ~1));
    }
}

/* repoints the car models at this level's colour texture */
// FUNCTION: 0x00414ad0
void sub_414ad0(void)
{
    image_t *pos;
    model_t *model;
    poly_t *face;
    s32 du;
    s32 dv;
    int i;
    int f;
    s32 *uv;    /* a corner's u and v */
    int j;

    if (g_levelData.number < LEVEL_FILE_COUNT)
    {
        if (g_levelData.number == 33)
            pos = &g_levelData.images[g_levelData.marks->unk_54 - 4];
        else
            pos = &g_levelData.images[g_levelData.marks->unk_54 - 1];
    }
    else if (g_levelData.number == 81)
    {
        pos = g_levelData.images + 1038;
    }
    else
    {
        pos = g_levelData.images + 1092;
    }
    if (g_5930d0.u == pos->u && g_5930d0.v == pos->v)
        return;
    du = (pos->u - g_5930d0.u) << 16;
    dv = (pos->v - g_5930d0.v) << 16;
    for (i = CAR_MODELS; i < CAR_MODELS + CAR_SLOTS * 2; i += 2)
    {
        model = g_levelData.models[i];
        if (model)
        {
            face = model->polygons;
            for (f = 0; f < model->polygonCount; f++)
            {
                if (face->corners[0].texture == g_5930d0.flags.all)
                {
                    face->corners[0].texture = (u16)pos->flags.all;
                    uv = &face->corners[0].u;
                    for (j = 0; j < face->cornerCount + 1;
                         uv += sizeof(corner_t) / sizeof(s32), j++)
                    {
                        uv[0] += du;
                        uv[1] += dv;
                    }
                }
                face = (poly_t *)((char *)face + (face->size & ~1));
            }
        }
    }
    memcpy(&g_5930d0, pos, sizeof(g_5930d0));
}

/* puts the cached car models back into the model table after a level load */
// FUNCTION: 0x00414c20
void sub_414c20(void)
{
    int i;

    for (i = 0; i < CAR_SLOTS * 2; i++)
    {
        g_levelData.models[CAR_MODELS + i] = g_carCache.models[i];
        sub_404610(CAR_MODELS + i);
    }
    for (i = 0; i < 3; i++)
        g_levelData.pages[128 + i] = g_carCache.buffer + i * 0x10000;
    sub_414ad0();
    if (g_4734c8)
        sub_443530();
}

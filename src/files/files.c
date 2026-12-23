#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "files.h"

/* returns the loaded tile file */
void __fastcall sub_4133e0(void **data, long *size)
{
	*size = g_tileSize;
	*data = g_tileData;
}

/* reads the install path and the CD drive from the registry; either may be NULL */
int __fastcall sub_4133f0(char *path, char *drive)
{
	DWORD type;
	DWORD size;
	HKEY key;

	RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software\\Toolbox Design\\Micro Machines V3", 0, KEY_ALL_ACCESS, &key);
	if (path) {
		RegQueryValueExA(key, "Path", 0, &type, 0, &size);
		if (type == REG_SZ)
			RegQueryValueExA(key, "Path", 0, &type, (BYTE *)path, &size);
		else
			return 0;
	}
	if (drive) {
		RegQueryValueExA(key, "Drive", 0, &type, 0, &size);
		if (type == REG_SZ)
			RegQueryValueExA(key, "Drive", 0, &type, (BYTE *)drive, &size);
		else
			return 0;
	}
	return 1;
}

/* opens the first of the two files that exists; the other name is overwritten with a message */
int __fastcall sub_4134d0(char *path, char *drive, long *size)
{
	struct _stat info;
	int file;

	if (_stat(path, &info) == 0) {
		file = _open(path, _O_BINARY);
		if (file != -1) {
			*size = info.st_size;
			sprintf(drive, "opened file - %s \n", path);
			return file;
		}
	}
	if (_stat(drive, &info) == 0) {
		file = _open(drive, _O_BINARY);
		if (file != -1) {
			*size = info.st_size;
			sprintf(path, "opened file - %s\n", drive);
			return file;
		}
	}
	return -1;
}

/* loads a whole file into a new buffer */
int __fastcall sub_413580(char *path, char *drive, void **data, long *size)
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
void __fastcall sub_4135d0(int level)
{
	char path[512];
	char drive[512];

	if (level < 0 || level >= sizeof(g_levelNames) / sizeof(g_levelNames[0]) || !g_levelNames[level])
		return;
	if (!sub_4133f0(path, drive))
		return;
	strcat(path, "levels\\cached.bin");
	strcat(drive, g_levelNames[level]);
	if (!CopyFileA(drive, path, FALSE)) {
		GetLastError();
		DeleteFileA(path);
		exit(-999);
	}
	if (!SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL)) {
		DeleteFileA(path);
		exit(-999);
	}
	sprintf(path, "cached file - %s\n", g_levelNames[level]);
}

/* copies a driving school video from the CD to the hard disc */
void __fastcall sub_413710(int lesson)
{
	char path[512];
	char drive[512];

	if (lesson < 0 || lesson >= LESSON_COUNT)
		return;
	if (!sub_4133f0(path, drive))
		return;
	strcat(path, "cdscache.smk");
	strcat(drive, g_lessonNames[lesson]);
	if (!CopyFileA(drive, path, FALSE)) {
		GetLastError();
		DeleteFileA(path);
		exit(-999);
	}
	if (!SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL)) {
		DeleteFileA(path);
		exit(-999);
	}
	sprintf(path, "cached file - %s\n", g_lessonNames[lesson]);
}

/* shipped levels of one theme use coarser model coordinates (guess) */
static __inline void scaleModel(Model *model)
{
	int i;

	for (i = 0; i < model->vertexCount; i++) {
		model->vertices[i].x <<= 2;
		model->vertices[i].y <<= 2;
		model->vertices[i].z <<= 2;
	}
}

/* loads level g_5930e0 and its tile file and indexes the chunks */
/* NON-MATCHING: register allocation and a few block placements differ; level-name branch 2 bytes short */
void sub_413840(void)
{
	char path[512];
	char drive[512];
	unsigned char *ptr;
	char *name;
	long tag;
	int i;
	int modelCount = 0;
	int pageCount = 0;
	int collisionCount = 0;
	int shadowCount = 0;
	int animCount = 0;
	int bpalCount = 0;
	int epalCount = 0;

	for (i = 0; i < 256; i++) {
		g_5930e4.models[i] = 0;
		g_5930e4.pages[i] = 0;
		if (g_5930e4.field_804[i]) {
			free(g_5930e4.field_804[i]);
			g_5930e4.field_804[i] = 0;
		}
	}
	g_5930e4.marks = 0;
	memset(g_5930e4.shadows, 0, sizeof(g_5930e4.shadows));
	g_5930e4.pshd = 0;
	sub_413e30();

	if (g_5930e0 < 0 || g_5930e0 >= sizeof(g_levelNames) / sizeof(g_levelNames[0]) || !g_levelNames[g_5930e0]) {
		g_5930e4.loadError = LOAD_BAD_LEVEL;
		return;
	}
	if (!sub_4133f0(path, drive)) {
		g_5930e4.loadError = LOAD_NOT_INSTALLED;
		return;
	}
	if (g_5930e0 >= LEVEL_FILE_COUNT)
		name = g_levelNames[g_5930e0];
	else
		name = "levels\\cached.bin";
	strcat(path, name);
	strcat(drive, g_levelNames[g_5930e0]);
	if (!sub_413580(path, drive, (void **)&g_levelData, &g_levelSize)) {
		g_5930e4.loadError = LOAD_NO_LEVEL_FILE;
		return;
	}

	ptr = g_levelData;
	while (ptr - g_levelData < g_levelSize) {
		tag = *(long *)ptr;
		ptr += 4;
		switch (tag) {
		case TAG_SHAD:
			g_5930e4.shadows[shadowCount].data = ptr + 4;
			sub_404580(g_5930e4.shadows[shadowCount].data);
			shadowCount++;
			break;
		case TAG_CRED:
			g_5930e4.credits = ptr + 4;
			break;
		case TAG_PSHD:
			g_5930e4.pshd = ptr + 4;
			sub_404580(g_5930e4.pshd);
			break;
		case TAG_PAGE:
			g_5930e4.pages[pageCount++] = ptr + 4;
			break;
		case TAG_PALE:
			g_5930e4.palette = ptr + 4;
			break;
		case TAG_BOBJ:
			g_5930e4.bobj = ptr + 4;
			break;
		case TAG_FMAK:
			g_5930e4.frameMakers = (long *)(ptr + 4);
			/* falls through */
		case TAG_ANIM:
			g_5930e4.anims[animCount++] = ptr + 4;
			break;
		case TAG_MARK:
			g_5930e4.marks = (long *)(ptr + 4);
			break;
		case TAG_BPAL:
			g_5930e4.bpal[bpalCount++] = ptr + 4;
			break;
		case TAG_EPAL:
			g_5930e4.epal[epalCount++] = ptr + 4;
			break;
		case TAG_COLL:
			g_5930e4.collision[collisionCount++] = ptr + 4;
			break;
		case TAG_CAMP:
			g_5930e4.camp = ptr + 4;
			break;
		case TAG_SELS:
			g_5930e4.sels = ptr + 4;
			break;
		case TAG_IPOS:
			g_5930e4.imagePos = (ImagePos *)(ptr + 4);
			g_5930e4.imagePosCount = *(long *)ptr / (long)sizeof(ImagePos);
			break;
		case TAG_SHET:
			g_5930e4.sheet = ptr + 4;
			break;
		case TAG_OBJT:
			if (*(long *)ptr) {
				g_5930e4.models[modelCount] = (Model *)(ptr + 4);
				sub_404580(g_5930e4.models[modelCount]);
				sub_404610(modelCount);
				modelCount++;
			} else {
				g_5930e4.models[modelCount++] = 0;
			}
			break;
		}
		ptr += *(long *)ptr + 4;
	}

	if (!sub_4133f0(path, drive)) {
		g_5930e4.loadError = LOAD_NOT_INSTALLED;
		return;
	}
	strcat(path, g_tileSetNames[g_5930e0 / 10]);
	strcat(drive, g_tileSetNames[g_5930e0 / 10]);
	if (!sub_413580(path, drive, &g_tileData, &g_tileSize)) {
		g_5930e4.loadError = LOAD_NO_TILE_FILE;
		return;
	}

	g_5930e4.pages[pageCount] = 0;
	g_5930e4.models[modelCount] = 0;
	g_5930e4.collision[collisionCount] = 0;
	g_5930e4.loadError = LOAD_OK;
	g_5930e4.shadowCount = shadowCount;

	if (g_5930e0 == 82) {
		for (i = 0; i < 3; i++)
			scaleModel(g_5930e4.models[i]);
		for (i = 10; i < 16; i++)
			scaleModel(g_5930e4.models[i]);
		scaleModel(g_5930e4.models[20]);
	}
}

/* frees the level and tile files */
void sub_413e30(void)
{
	if (g_levelData)
		free(g_levelData);
	if (g_tileData)
		free(g_tileData);
	g_46d7b0 = -1;
	g_tileData = 0;
	g_levelData = 0;
}

/* sets bit 15 of every image position's page */
/* NON-MATCHING: 2 bytes long here; codegen varies with the headers included */
void sub_413e70(void)
{
	int i;

	if (g_5930e4.imagePos) {
		for (i = 0; i < g_5930e4.imagePosCount; i++)
			g_5930e4.imagePos[i].page |= 0x8000;
	}
}

/* empties the car cache and gives each slot its chosen car */
void sub_413eb0(void)
{
	int i;

	if (g_carCache.buffer)
		free(g_carCache.buffer);
	memset(&g_carCache, 0, sizeof(g_carCache));
	for (i = 0; i < CAR_SLOTS; i++) {
		if (g_carSlots[i].buffer)
			free(g_carSlots[i].buffer);
		memset(&g_carSlots[i], 0, sizeof(g_carSlots[i]));
		g_carSlots[i].car = g_539d80[i];
	}
}

/* lists the engine sounds of all slots */
void __fastcall sub_413f10(long **samples, long *sizes)
{
	int i;
	int j;

	for (i = 0; i < CAR_SLOTS; i++) {
		for (j = 0; j < CAR_SAMPLES; j++) {
			samples[i * CAR_SAMPLES + j] = g_carSlots[i].samples[j];
			sizes[i * CAR_SAMPLES + j] = g_carSlots[i].sampleSizes[j];
		}
	}
}

/* counts a player using a car slot */
void __fastcall sub_413f50(int slot)
{
	g_carSlots[slot].uses++;
}

/* reads the chosen cars from cars.bin and allocates the car cache */
/* NON-MATCHING: register allocation in the chunk loop; frame 4 bytes smaller */
void sub_413f60(void)
{
	char path[512];
	char drive[512];
	long size;
	long tag;
	int file;
	CarEntry *directory;
	unsigned char *ptr;
	long length;
	int i;
	int pageCount;
	int modelCount;
	int sampleCount;

	if (!sub_4133f0(path, drive)) {
		g_5930e4.loadError = LOAD_NOT_INSTALLED;
		return;
	}
	strcat(path, g_levelNames[LEVEL_CARS]);
	strcat(drive, g_levelNames[LEVEL_CARS]);
	file = sub_4134d0(path, drive, &size);
	if (file == -1) {
		g_carSlots[0].failed = 1;
		return;
	}
	_read(file, &tag, 4);
	if (tag == TAG_CARS) {
		_read(file, &size, 4);
		directory = (CarEntry *)malloc(size);
		_read(file, directory, size);
		for (i = 0; i < CAR_SLOTS; i++) {
			pageCount = 0;
			modelCount = 0;
			sampleCount = 0;
			memset(g_carSlots[i].models, 0, sizeof(g_carSlots[i].models));
			memset(g_carSlots[i].modelSizes, 0, sizeof(g_carSlots[i].modelSizes));
			if (g_carSlots[i].uses) {
				size = directory[g_carSlots[i].car].size;
				g_carSlots[i].buffer = (unsigned char *)malloc(size);
				_lseek(file, directory[g_carSlots[i].car].offset, SEEK_SET);
				_read(file, g_carSlots[i].buffer, size);
				ptr = g_carSlots[i].buffer;
				while (ptr - g_carSlots[i].buffer < size) {
					tag = *(long *)ptr;
					ptr += 4;
					switch (tag) {
					case TAG_PAGE:
						g_carSlots[i].pages[pageCount++] = ptr + 4;
						break;
					case TAG_SAMP:
						length = *(long *)ptr;
						if (length) {
							g_carSlots[i].sampleSizes[sampleCount] = length + 4;
							g_carSlots[i].samples[sampleCount] = (long *)ptr;
							sampleCount++;
						} else {
							g_carSlots[i].sampleSizes[sampleCount] = 0;
							g_carSlots[i].samples[sampleCount] = 0;
							sampleCount++;
						}
						break;
					case TAG_OBJT:
						length = *(long *)ptr;
						if (length) {
							g_carSlots[i].modelSizes[modelCount] = length;
							g_carSlots[i].models[modelCount++] = (Model *)(ptr + 4);
						} else {
							g_carSlots[i].models[modelCount++] = 0;
						}
						break;
					}
					ptr += *(long *)ptr + 4;
				}
			}
		}
		free(directory);
	} else {
		g_carSlots[0].failed = 1;
	}
	_close(file);

	size = 0;
	for (i = 0; i < CAR_SLOTS; i++) {
		if (g_carSlots[i].uses) {
			size += g_carSlots[i].modelSizes[0] * g_carSlots[i].uses;
			size += g_carSlots[i].modelSizes[1] * g_carSlots[i].uses;
		}
	}
	g_carCache.buffer = (unsigned char *)malloc(size + 0x30000);
	memset(g_carCache.buffer, 0, size + 0x30000);
	g_carCache.next = g_carCache.buffer + 0x30000;
	g_carCache.count = 0;
}

/* reads the directory of cars.bin, for loading cars one at a time */
void sub_4142a0(void)
{
	char path[512];
	char drive[512];
	long size;
	long tag;
	int file;
	int i;

	if (g_carDirectory)
		free(g_carDirectory);
	if (!sub_4133f0(path, drive)) {
		g_5930e4.loadError = LOAD_NOT_INSTALLED;
		return;
	}
	strcat(path, g_levelNames[LEVEL_CARS]);
	strcat(drive, g_levelNames[LEVEL_CARS]);
	file = sub_4134d0(path, drive, &size);
	if (file == -1) {
		g_carSlots[0].failed = 1;
		return;
	}
	_read(file, &tag, 4);
	if (tag == TAG_CARS) {
		_read(file, &size, 4);
		g_carDirectory = (CarEntry *)malloc(size);
		_read(file, g_carDirectory, size);
	}
	g_carCache.buffer = (unsigned char *)malloc(0x50000);
	g_carCache.next = g_carCache.buffer + 0x30000;
	g_carCache.count = 0;
	for (i = 0; i < 3; i++)
		g_5930e4.pages[128 + i] = g_carCache.buffer + i * 0x10000;
}

/* loads one car through slot 0 into cache position `slot` */
void __fastcall sub_414420(int car, int slot, int colour)
{
	char path[512];
	char drive[512];
	long size;
	int file;
	unsigned char *ptr;
	long tag;
	long length;
	int pageCount;
	int modelCount;

	if (!g_carDirectory)
		return;
	if (!sub_4133f0(path, drive)) {
		g_5930e4.loadError = LOAD_NOT_INSTALLED;
		return;
	}
	strcat(path, g_levelNames[LEVEL_CARS]);
	strcat(drive, g_levelNames[LEVEL_CARS]);
	file = sub_4134d0(path, drive, &size);
	if (file == -1) {
		g_carSlots[slot].failed = 1;
		return;
	}
	pageCount = 0;
	size = g_carDirectory[car].size;
	g_carSlots[0].buffer = (unsigned char *)malloc(size);
	_lseek(file, g_carDirectory[car].offset, SEEK_SET);
	_read(file, g_carSlots[0].buffer, size);
	_close(file);
	modelCount = 0;
	ptr = g_carSlots[0].buffer;
	while (ptr - g_carSlots[0].buffer < size) {
		tag = *(long *)ptr;
		ptr += 4;
		switch (tag) {
		case TAG_PAGE:
			g_carSlots[0].pages[pageCount++] = ptr + 4;
			break;
		case TAG_OBJT:
			length = *(long *)ptr;
			if (length) {
				g_carSlots[0].modelSizes[modelCount] = length;
				g_carSlots[0].models[modelCount++] = (Model *)(ptr + 4);
			} else {
				g_carSlots[0].models[modelCount++] = 0;
			}
			break;
		}
		ptr += *(long *)ptr + 4;
	}
	g_carCache.count = slot;
	g_carCache.next = g_carCache.buffer + slot * 0x4000 + 0x30000;
	sub_414630(0, colour);
	free(g_carSlots[0].buffer);
	memset(&g_carSlots[0], 0, sizeof(g_carSlots[0]));
	g_5930e4.models[CAR_MODELS + slot * 2] = g_carCache.models[slot * 2];
	g_5930e4.models[CAR_MODELS + slot * 2 + 1] = g_carCache.models[slot * 2 + 1];
}

/* copies a car's models and textures into the cache, in the given colour */
/* NON-MATCHING: register allocation */
void __fastcall sub_414630(int slot, int colour)
{
	ImagePos *pos;
	unsigned char *src;
	unsigned char *dst;
	int page;
	int x;
	int y;
	int i;
	int j;

	switch (g_5930e0) {
	case 41:
	case 42:
	case 43:
	case 44:
	case 45:
		pos = g_5930e4.imagePos + 334;
		break;
	case 81:
		pos = g_5930e4.imagePos + 1038;
		break;
	case 82:
		pos = g_5930e4.imagePos + 1092;
		break;
	}
	memcpy(&g_5930d0, pos, sizeof(g_5930d0));

	memcpy(g_carCache.next, g_carSlots[slot].models[0], g_carSlots[slot].modelSizes[0]);
	g_carCache.models[g_carCache.count * 2] = (Model *)g_carCache.next;
	sub_404580(g_carCache.models[g_carCache.count * 2]);
	g_carCache.next += g_carSlots[slot].modelSizes[0];
	memcpy(g_carCache.next, g_carSlots[slot].models[1], g_carSlots[slot].modelSizes[1]);
	g_carCache.models[g_carCache.count * 2 + 1] = (Model *)g_carCache.next;
	sub_404580(g_carCache.models[g_carCache.count * 2 + 1]);
	g_carCache.next += g_carSlots[slot].modelSizes[1];

	page = g_carCache.count / 4;
	x = (g_carCache.count & 1) << 7;
	y = ((g_carCache.count / 2) & 1) << 7;
	sub_4149d0(g_carCache.models[g_carCache.count * 2], page, x, y, pos);
	dst = g_carCache.buffer + (((page << 8) + y) << 8) + x;
	src = g_carSlots[slot].pages[g_carRects[colour].page] + (g_carRects[colour].y << 8) + g_carRects[colour].x;
	for (i = 0; i < 128; i++) {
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
	for (i = 0; i < 64; i++) {
		for (j = 0; j < 64; j++)
			*dst++ = *src++;
		dst += 256 - 64;
		src += 256 - 64;
	}
	g_carCache.count++;
}

/* paints a car's silhouette, upside down, in one colour */
/* NON-MATCHING: inner copy loop spills; original likely used a helper */
void __fastcall sub_4148f0(int slot, unsigned char colour)
{
	unsigned char *src;
	unsigned char *dst;
	int i;
	int j;

	if (!g_carSlots[slot].buffer)
		return;
	dst = g_carCache.buffer + 0x28000 + ((slot & 3) << 6) + (slot / 4 << 14);
	src = g_carSlots[slot].pages[2] + 0xbf00;
	for (i = 0; i < 64; i++) {
		for (j = 0; j < 64; j++) {
			*dst++ = *src++ ? colour : 0;
		}
		dst += 256 - 64;
		src -= 256 + 64;
	}
}

/* frees the car slots and the directory of cars.bin */
void sub_414980(void)
{
	int i;

	for (i = 0; i < CAR_SLOTS; i++) {
		if (g_carSlots[i].buffer)
			free(g_carSlots[i].buffer);
		memset(&g_carSlots[i], 0, sizeof(g_carSlots[i]));
	}
	if (g_carDirectory) {
		free(g_carDirectory);
		g_carDirectory = 0;
	}
}

/* moves a cached car model's texture coordinates to its place in the cache */
/* NON-MATCHING: x/y shifts scheduled differently */
void __fastcall sub_4149d0(Model *model, int page, int x, int y, ImagePos *pos)
{
	ModelFace *face;
	FaceUV *uv;
	int i;
	int j;

	page += 128;
	x <<= 16;
	y <<= 16;
	face = model->faces;
	for (i = 0; i < model->faceCount; i++) {
		face->page = (face->page & 0xff00) | page;
		uv = face->uv;
		for (j = 0; j < face->lastVertex + 1; j++) {
			if (uv[j].u >= 0x800000 && uv[j].v >= 0x800000) {
				uv[j].u += (pos->u - 128) << 16;
				uv[j].v += (pos->v - 128) << 16;
				face->page = (unsigned short)pos->page;
			} else {
				uv[j].u += x;
				uv[j].v += y;
			}
		}
		face = (ModelFace *)((char *)face + (face->size & ~1));
	}
}

/* repoints the car models at this level's colour texture */
void sub_414ad0(void)
{
	ImagePos *pos;
	Model *model;
	ModelFace *face;
	FaceUV *uv;
	long du;
	long dv;
	int i;
	int f;
	int j;

	if (g_5930e0 < LEVEL_FILE_COUNT) {
		if (g_5930e0 == 33)
			pos = &g_5930e4.imagePos[g_5930e4.marks[21] - 4];
		else
			pos = &g_5930e4.imagePos[g_5930e4.marks[21] - 1];
	} else if (g_5930e0 == 81) {
		pos = g_5930e4.imagePos + 1038;
	} else {
		pos = g_5930e4.imagePos + 1092;
	}
	if (g_5930d0.u == pos->u && g_5930d0.v == pos->v)
		return;
	du = (pos->u - g_5930d0.u) << 16;
	dv = (pos->v - g_5930d0.v) << 16;
	for (i = CAR_MODELS; i < CAR_MODELS + CAR_SLOTS * 2; i += 2) {
		model = g_5930e4.models[i];
		if (model) {
			face = model->faces;
			for (f = 0; f < model->faceCount; f++) {
				if (face->page == g_5930d0.page) {
					face->page = (unsigned short)pos->page;
					uv = face->uv;
					for (j = 0; j < face->lastVertex + 1; j++) {
						uv[j].u += du;
						uv[j].v += dv;
					}
				}
				face = (ModelFace *)((char *)face + (face->size & ~1));
			}
		}
	}
	memcpy(&g_5930d0, pos, sizeof(g_5930d0));
}

/* puts the cached car models back into the model table after a level load */
/* NON-MATCHING: two registers swapped */
void sub_414c20(void)
{
	int i;

	for (i = 0; i < CAR_SLOTS * 2; i++) {
		g_5930e4.models[CAR_MODELS + i] = g_carCache.models[i];
		sub_404610(CAR_MODELS + i);
	}
	for (i = 0; i < 3; i++)
		g_5930e4.pages[128 + i] = g_carCache.buffer + i * 0x10000;
	sub_414ad0();
	if (g_4734c8)
		sub_443530();
}

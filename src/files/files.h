/* files.c: finding game files on the hard disc or CD, and loading levels and cars. */

#define LEVEL_COUNT		84	/* entries in g_levelNames */
#define LEVEL_FILE_COUNT	80	/* levels below this are copied to the hard disc before loading */
#define LEVEL_CARS		83	/* index of cars.bin in g_levelNames */
#define LESSON_COUNT		5
#define CAR_SLOTS		8
#define CAR_PAGES		3
#define CAR_SAMPLES		5
#define MAX_MODELS		256
#define CAR_MODELS		128	/* first car model in g_models */

#define TAG_CARS	MAKEFOURCC('C','A','R','S')
#define TAG_SHAD	MAKEFOURCC('S','H','A','D')
#define TAG_CRED	MAKEFOURCC('C','R','E','D')
#define TAG_PSHD	MAKEFOURCC('P','S','H','D')
#define TAG_PAGE	MAKEFOURCC('P','A','G','E')
#define TAG_PALE	MAKEFOURCC('P','A','L','E')
#define TAG_BOBJ	MAKEFOURCC('B','O','B','J')
#define TAG_FMAK	MAKEFOURCC('F','M','A','K')
#define TAG_ANIM	MAKEFOURCC('A','N','I','M')
#define TAG_MARK	MAKEFOURCC('M','A','R','K')
#define TAG_BPAL	MAKEFOURCC('B','P','A','L')
#define TAG_EPAL	MAKEFOURCC('E','P','A','L')
#define TAG_COLL	MAKEFOURCC('C','O','L','L')
#define TAG_CAMP	MAKEFOURCC('C','A','M','P')
#define TAG_SELS	MAKEFOURCC('S','E','L','S')
#define TAG_IPOS	MAKEFOURCC('I','P','O','S')
#define TAG_SHET	MAKEFOURCC('S','H','E','T')
#define TAG_OBJT	MAKEFOURCC('O','B','J','T')
#define TAG_SAMP	MAKEFOURCC('S','A','M','P')

/* values of g_loadError (names are guesses) */
enum {
	LOAD_OK,
	LOAD_NO_LEVEL_FILE,
	LOAD_NOT_INSTALLED,
	LOAD_BAD_LEVEL,
	LOAD_NO_TILE_FILE
};

typedef struct {
	short x, y, z;
	short unknown_6;
} ModelVertex;

typedef struct {
	long u, v;
	long field_8;
} FaceUV;

typedef struct {
	unsigned short size;		/* bytes to the next face; bit 0 is not part of it */
	unsigned short lastVertex;
	unsigned short field_4;
	unsigned short page;		/* texture page in the low byte */
	FaceUV uv[1];
} ModelFace;

/* data of an OBJT chunk */
typedef struct {
	long vertexCount;
	long faceCount;
	long unknown_8[2];
	ModelVertex *vertices;
	ModelFace *faces;
} Model;

/* one entry of the IPOS chunk */
typedef struct {
	unsigned long page;
	unsigned char u, v;
	unsigned char width, height;
} ImagePos;

/* one entry of the directory in cars.bin */
typedef struct {
	long offset;
	long size;
} CarEntry;

typedef struct {
	unsigned char *buffer;			/* the car's chunks */
	unsigned char *pages[CAR_PAGES];
	Model *models[2];
	long modelSizes[2];
	long *samples[CAR_SAMPLES];
	long sampleSizes[CAR_SAMPLES];
	long uses;				/* players driving this car */
	long car;				/* index into the cars.bin directory */
	long failed;
} CarSlot;

typedef struct {
	long count;				/* cars copied into the cache */
	unsigned char *next;
	unsigned char *buffer;			/* 0x30000 bytes of texture, then the models */
	Model *models[CAR_SLOTS * 2];
} CarCache;

/* one entry of g_shadows, filled from the SHAD chunks */
typedef struct {
	long unknown_0[2];
	unsigned char *data;
	long unknown_C[2];
} Shadow;

/* source rectangle of a car's first texture page */
typedef struct {
	short page, x, y;
} CarPageRect;

typedef struct {
	short x, y;
} CarRect;

extern char *g_levelNames[LEVEL_COUNT];
extern char *g_tileSetNames[10];
extern char *g_lessonNames[LESSON_COUNT + 1];
extern CarPageRect g_carRects[CAR_SLOTS];
extern CarRect g_carSmallRects[CAR_SLOTS];

extern CarCache g_carCache;
extern CarEntry *g_carDirectory;
extern long g_46d7b0;
extern long g_levelSize;
extern unsigned char *g_levelData;
extern void *g_tileData;
extern long g_tileSize;

extern CarSlot g_carSlots[CAR_SLOTS];
extern ImagePos g_5930d0;
extern long g_5930e0;				/* level number */
/* shared: move to common headers. Everything a level load fills in. */
typedef struct {
	unsigned char *pages[256];		/* PAGE */
	ImagePos *imagePos;			/* IPOS */
	Model *models[MAX_MODELS];		/* OBJT */
	void *field_804[256];			/* freed before a load */
	unsigned char *collision[256];		/* COLL */
	unsigned char *palette;			/* PALE */
	unsigned char *sheet;			/* SHET */
	unsigned char *credits;			/* CRED */
	long imagePosCount;
	long *marks;				/* MARK */
	long *frameMakers;			/* FMAK */
	unsigned char *anims[256];		/* ANIM */
	unsigned char *sels;			/* SELS */
	unsigned char *camp;			/* CAMP */
	unsigned char *bobj;			/* BOBJ */
	unsigned char *bpal[14];		/* BPAL */
	unsigned char *epal[11];		/* EPAL */
	long loadError;
	Shadow shadows[100];			/* SHAD */
	long shadowCount;
	unsigned char *pshd;			/* PSHD */
} LevelData;

extern LevelData g_5930e4;

extern short g_539d80[CAR_SLOTS];		/* car chosen for each slot */
extern long g_4734c8;

void __fastcall sub_404580(void *model);
void __fastcall sub_404610(long index);
void sub_443530(void);

void __fastcall sub_4133e0(void **data, long *size);
int __fastcall sub_4133f0(char *path, char *drive);
int __fastcall sub_4134d0(char *path, char *drive, long *size);
int __fastcall sub_413580(char *path, char *drive, void **data, long *size);
void __fastcall sub_4135d0(int level);
void __fastcall sub_413710(int lesson);
void sub_413840(void);
void sub_413e30(void);
void sub_413e70(void);
void sub_413eb0(void);
void __fastcall sub_413f10(long **samples, long *sizes);
void __fastcall sub_413f50(int slot);
void sub_413f60(void);
void sub_4142a0(void);
void __fastcall sub_414420(int car, int slot, int colour);
void __fastcall sub_414630(int slot, int colour);
void __fastcall sub_4148f0(int slot, unsigned char colour);
void sub_414980(void);
void __fastcall sub_4149d0(Model *model, int page, int x, int y, ImagePos *pos);
void sub_414ad0(void);
void sub_414c20(void);

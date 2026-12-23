/* Memory-card saves and the screens around them: load/save party, save character, name entry. */
#ifndef SAVEGAME_H
#define SAVEGAME_H

/* Struct and member names are guesses from use; field_XX is unknown. */
#define PLAYER_COUNT 8
#define CARD_PORTS 8
#define CARD_ENTRIES 15
#define TRACK_COUNT 43
#define RECORD_KINDS 4
#define SAVE_SIZE 0x580
#define NO_TIME 0x7fffffff

/* One drawn box; also the position part of a button. */
typedef struct Box {
	short x, y;
	unsigned char unknown_04[4];
	unsigned char field_08;
	unsigned char unknown_09[9];
	short field_12;
	unsigned char unknown_14[0x10];
} Box;

/* A highlightable menu button. */
typedef struct Button {
	unsigned char unknown_00[8];
	short field_08;
	unsigned char unknown_0a[0x12];
	Box box;
} Button;

/* One save file found on a card. The key and seed come from the file name. */
typedef struct CardEntry {
	unsigned char used;
	unsigned char character;
	unsigned char seed;
	unsigned char key[3];
	char name[9];
} CardEntry;

typedef struct CardPort {
	CardEntry entries[CARD_ENTRIES];
	unsigned char freeSlots;
	unsigned char count;
	unsigned char unknown_e3;
	unsigned char cardType;
} CardPort;

typedef struct CardDirectory {
	unsigned short count;
	char names[CARD_ENTRIES][22];
} CardDirectory;

typedef struct SaveHeader {
	unsigned char unknown_00[4];
	char title[0x1fc];
} SaveHeader;

/* shared: move to common headers */
typedef struct Player {
	unsigned char field_00;
	char name[9];
	char field_0a;
	unsigned char saved;
	int times[RECORD_KINDS][TRACK_COUNT];
	unsigned char unknown_2bc[0xac];
	unsigned short races;
	unsigned short wins;
	unsigned short cars;
	unsigned char unknown_36e[0x1a2];
} Player;

typedef struct SaveId {
	unsigned char port;
	unsigned char key[3];
	unsigned char seed;
} SaveId;

typedef struct Field29a8 {
	unsigned char unknown_0[0xa];
	unsigned char field_a;
	unsigned char unknown_b[5];
} Field29a8;

typedef struct BestTime {
	int time;
	char name[12];
} BestTime;

typedef struct TrackRecords {
	BestTime best[RECORD_KINDS];
} TrackRecords;

typedef struct GameState {
	unsigned char unknown_0000[0x7a];
	char field_7a[0x22];
	unsigned char playerCount;
	unsigned char unknown_009d[0x2f];
	Player players[PLAYER_COUNT];
	SaveId ids[PLAYER_COUNT];
	unsigned char unknown_2974[0x34];
	Field29a8 field_29a8[8];
	TrackRecords records[TRACK_COUNT];
} GameState;

/* Which menu of the card screen is up, and where it came from and goes next. */
typedef struct ScreenState {
	unsigned char previous;
	unsigned char current;
	unsigned char next;
} ScreenState;

/* The card screen's selection, animations and mode. */
typedef struct CardScreen {
	unsigned char field_00;
	unsigned char field_01;
	unsigned char entry;
	unsigned char player;
	unsigned char titleAnim;
	unsigned char playerAnim;
	unsigned char saveAnim;
	unsigned char field_07;
	unsigned short field_08;
	unsigned short field_0a;
	unsigned char slideBack;
	unsigned char party;
	unsigned char savingPlayer;
} CardScreen;

/* The name being typed and the keyboard cursor. */
typedef struct NameEntry {
	char name[15];
	unsigned char length;
	unsigned char row;
	unsigned char column;
	unsigned char state;
	unsigned char anim;
} NameEntry;

typedef struct Icon {
	unsigned char unknown_0[8];
} Icon;

typedef struct IconSet {
	unsigned char unknown_00[0x50];
	Icon characters[8];
	Icon cars[8];
} IconSet;

extern GameState *g_473580;

extern unsigned char g_470060[];
extern unsigned int g_470260;
extern unsigned char g_470268[];
extern unsigned char g_470278[];
extern unsigned char g_470288[];
extern char g_474248[];
extern int g_47bda0;
extern unsigned char g_51763c[];
extern unsigned char g_517650[];
extern int g_517690;
extern IconSet *g_517748;
extern Box g_5178a4;
extern Box g_5178c8;
extern Button g_517910[CARD_ENTRIES];
extern Box g_517cd0;
extern Button g_517cf4[PLAYER_COUNT];
extern Box g_517ef4;
extern Button g_517f18;
extern Button g_517f98;
extern Button g_518058;
extern CardPort g_5180a0[CARD_PORTS];
extern SaveHeader g_5187c8;
extern CardDirectory g_5189c8;
extern char g_518b23[60];
extern char g_518b5f[60];
extern CardScreen g_518b14;
extern ScreenState g_518b9b;
extern Box g_518ba0[40];
extern Box g_519140;
extern Box g_519164;
extern NameEntry g_519188;
extern int g_5191d0;
extern int g_5200cc;
extern unsigned char g_58fd30[];

/* Functions outside this file. */
void sub_409340(Player *player);
int sub_409b00(void);
unsigned short sub_409bb0(int pad, int mode);
void sub_40cbe0(Box *box, int r, int g, int b, int a, int c);
void sub_40cca0(Box *box, short dx, short dy);
void sub_40cd30(Box *box, void *image, int a, int b, short x, short y, short w, short h);
void sub_40cda0(char *text, Box *box, int z);
void sub_41d3b0(int sound, int flags);
void sub_422730(int flags, void *dst, int size, void *src);
void sub_422770(int flags, void *dst, int size, void *src);
int sub_432020(void);
void sub_432100(int key);
void sub_432320(Button *button, unsigned char shade);
void sub_4323c0(Button *button, short dx, short dy);
void sub_4323f0(Button *button, void *image, short x, short y, short w, short h);
void sub_432560(char *text, Button *button, int z);
void sub_4328f0(Button *button, int selected, int scale);
void sub_43c1b0(Icon *icon, int z, int x, int y);
void sub_43c3b0(void *style, int z, int x, int y);
int sub_446cc0(int port, int slot, int flags, CardDirectory *directory);
int sub_446d30(unsigned short port, unsigned short slot);
void sub_446d60(void);
int sub_446d80(char *file, int port, int slot, void *data, int size, char *title, void *icon);
int sub_447000(char *file, int port, int slot, void *src, int size, void *dst);
void sub_4471b0(char *file, int port, int slot);
int sub_4472d0(char *file, int port, int slot);
void sub_44ffb0(void);
int sub_450eb0(void);
void sub_455190(char *title, int a, int b);
int sub_4551e0(void);
void sub_4557c0(int a, int b);
int sub_458010(unsigned char handle);
short sub_458060(unsigned char handle);
void sub_458210(unsigned char *handle, int mode, int a, int b, int c, int d, int e);
int sub_45f6b0(int player);

/* This file, in address order. */
int sub_42f9e0(int player);
void sub_42fb50(char player, unsigned char *key, unsigned char seed);
void sub_42fbb0(int party, int player);
int sub_42fe30(void);
void sub_4301c0(void);
void sub_4302a0(int quiet);
int sub_430310(void);
void sub_430360(void);
void sub_4304d0(void);
void sub_430520(unsigned short port);
unsigned char sub_4307c0(char *text);
int sub_430800(char entry);
void sub_430ac0(unsigned short port, unsigned short entry);
void sub_430b70(char player);
int sub_430c80(char *file);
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
int sub_4314d0(void);
void sub_431510(void);
void sub_431970(short dx);
void sub_431c70(void);
int sub_431d80(unsigned short pad);
int sub_431fa0(int key);

#endif

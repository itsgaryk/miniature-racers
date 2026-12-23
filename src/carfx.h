/* Per-car death / finish effects. */
#ifndef CARFX_H
#define CARFX_H

#define EFFECT_PARTS 20

/* Values of Car.state that this unit sets; sub_43cd20 dispatches 1,3,6-9. */
#define CARFX_NONE   0
#define CARFX_SINK   2          /* shrinking sprite, set by sub_43d250 */
#define CARFX_BURST  5          /* particle parts, set by sub_43d6e0 */

typedef struct Obj {            /* sprite or particle object; layout partial */
    unsigned char pad_0[6];
    unsigned short unk_6;
    unsigned char pad_8[0x4c];
    short unk_54;
    unsigned char pad_56[6];
    short unk_5c;
    unsigned char pad_5e[0x38];
    short unk_96;
} Obj;

typedef struct Node {           /* 0x20 bytes */
    unsigned char pad_0[0x14];
    Obj *unk_14;
    unsigned char pad_18[8];
} Node;

typedef struct Unk168 {
    unsigned char pad_0[0xc0];
    short unk_c0;
    short unk_c2;
} Unk168;

typedef struct TrackSeg {
    unsigned char pad_0[4];
    short unk_4;
} TrackSeg;

typedef struct TrackPos {
    int unk_0;
    int unk_4;
    TrackSeg *unk_8;
} TrackPos;

typedef struct SinkEffect {
    Obj *obj;
    unsigned char pad_4[2];
    short timer;
    short size;
} SinkEffect;

typedef union CarEffect {       /* which member is live depends on Car.state */
    SinkEffect sink;
    Obj *parts[EFFECT_PARTS];
} CarEffect;

typedef struct Car {            /* 0x2a8 bytes; provisional */
    int x;
    int y;
    int z;
    unsigned char pad_c[0x30];
    short unk_3c;
    short unk_3e;
    short unk_40;
    unsigned char pad_42[0x3e];
    int unk_80;
    unsigned char pad_84[0x10];
    int unk_94;
    unsigned char pad_98[0xc];
    int unk_a4;
    int unk_a8;
    int unk_ac;
    unsigned char pad_b0[0x3c];
    short unk_ec;
    unsigned char pad_ee[0x2];
    Node unk_f0;
    Node unk_110;
    unsigned char pad_130[0x8];
    short unk_138;
    unsigned char pad_13a[0xe];
    int unk_148;
    unsigned char pad_14c[0x4];
    int unk_150;
    int unk_154;
    unsigned char pad_158[0x8];
    short unk_160;
    unsigned char pad_162[0x6];
    Unk168 *unk_168;
    short unk_16c;
    short unk_16e;
    unsigned char pad_170[0x2];
    short unk_172;
    unsigned char pad_174[0x4];
    TrackPos unk_178;
    unsigned char pad_184[0xc];
    unsigned short state;
    unsigned char pad_192[0x6];
    CarEffect effect;
    short effect_delay;
    short effect_time;
    short effect_count;
    unsigned char pad_1ee[0x2];
    short unk_1f0;
    short unk_1f2;
    short effect_size;
    unsigned char pad_1f6[0x2];
    int unk_1f8;
    unsigned char pad_1fc[0x28];
    short unk_224;
    unsigned char pad_226[0x18];
    short index;
    unsigned char pad_240[0xa];
    short unk_24a;
    unsigned char pad_24c[0x34];
    short unk_280;
    unsigned char pad_282[0x26];
} Car;

typedef struct NetMsg {
    unsigned char pad_0[4];
    short car;
    short kind;
    short unk_8;
    short sound;
} NetMsg;

/* Provisional view of the game state; only the members used here. */
typedef struct GameState {
    unsigned char pad_0[0x6d];
    char unk_6d;
    char unk_6e;
} GameState;

typedef struct Unk5940f8 {
    unsigned char pad_0[4];
    int unk_4;
} Unk5940f8;

extern Car g_522b60[];
extern GameState *g_473580;
extern int g_50d2b4;            /* number of cars */
extern int g_50d31c;
extern int g_50d2a4;            /* a car index, -1 for none */
extern int g_50d2a8;
extern int g_50d2b8;
extern int g_50d21c;
extern int g_50d220;
extern short g_50d230;
extern int g_50d378;
extern int g_50d37c;
extern int g_50d51c;
extern int g_50d528;            /* counts calls of sub_43cf70 */
extern int g_50d584;
extern int g_47bdc0;
extern int g_46e658;
extern NetMsg *g_58fcd4;
extern Unk5940f8 *g_5940f8;
extern Node g_50d1c4;
extern short g_473518[8];       /* restart offsets, x */
extern short g_473528[8];       /* restart offsets, y */
extern int g_46de58[];
extern int g_470a60;
extern int g_470a68;
extern int g_470a6c;

Obj *sub_408630(short frame, Node *pos, int *a, short w, short h, int *b, int c, int d, int e);
void sub_408e80(Obj *obj, short w, short h);
void sub_408f00(Obj *obj);
void sub_40da10(Car *car);
void sub_40da20(Car *car);
void sub_4118e0(Node *a, Node *b);
void sub_412300(Car *car, int a);
void sub_412340(Car *car);
void sub_412850(Car *car, TrackPos *pos, int dx, int dy);
void sub_41d070(short sound, int player, int a, int volume, Node *pos);
void sub_425420(short *a, short *b, int c);
void sub_426ae0(int ticks, void (*callback)(int car), int arg);
void sub_42ced0(Car *car);
void sub_42d600(Car *car);
void sub_43a3f0(int message);
void sub_444d40(Car *car);
void sub_44b8d0(Obj *obj);
void sub_44c250(Node *node);
void sub_44c430(Node *node);
void sub_44c560(Node *node, int a);
void sub_44c9f0(Node *node, int *data);
void sub_44d680(Node *node, int a);
Obj *sub_44dd10(Node *node, int size, int height);
void sub_457be0(Node *node, int x, int y, int z);

void sub_43d820(Car *car);
void sub_43da20(Car *car);
void sub_43dba0(Car *car);
void sub_43dd50(Car *car);
void sub_43e1d0(Car *car);
void sub_43e630(Car *car);

void sub_43cd20(Car *car);
void sub_43cd80(Car *car);
void sub_43cf70(void);
int sub_43d130(Car *car);
void sub_43d250(Car *car, short kind, short sound);
void sub_43d4c0(int car);
void sub_43d4e0(Car *car);
void sub_43d6e0(Car *car);

#endif

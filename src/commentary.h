/*
 * The race commentator: a small rule engine that picks which phrase of the
 * commentary video to play.
 */

/* INTERIM SHARED TYPES */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;

typedef struct Car {
    char pad00[0x18];
    int unk18;
    char pad1C[0x10];
    int unk2C; /* flag bits */
    int unk30;
} Car;
/* END INTERIM SHARED TYPES */

/* One spoken phrase: a range of frames in the commentary video. */
typedef struct Phrase {
    int firstFrame;
    int lastFrame;
} Phrase;

#define MAX_RULES 31

extern u8 g_4732b0;
extern s16 g_4732b4;     /* number of rules in the firing set */
extern s16 g_4732b8;     /* number of rules waiting to be added */
extern s16 g_4732bc;     /* number of rules waiting to be removed */
extern s16 g_4732c0;     /* time since the last phrase */
extern u8 g_4732c4;
extern u8 g_4732c8;
extern u8 g_4732cc;
extern u8 g_4732d0;
extern u8 g_4732d4;
extern u8 g_4732d8;
extern int g_4732e0;
extern int g_50d620;
extern Phrase g_473a50[];
extern Phrase g_473b58[];
extern Phrase g_473c60[];
extern Phrase g_473d68[];
extern Phrase g_473e70[];
extern int g_51b794;
extern s16 g_543a10[];   /* rules waiting to be removed */
extern s16 g_543a50[];   /* rules waiting to be added */
extern s16 g_543a90[];   /* the firing set */
extern u8 g_543ace;      /* which commentator, 1 to 5 */
extern u8 g_543acf;
extern int g_543ad0;     /* length of the phrase being played */
extern Phrase *g_543ad4; /* this commentator's phrases */

/* other units */
void sub_4112e0(void);
int sub_409b00(void);
void sub_45ce60(int video);
void sub_45d000(Phrase *phrase);
int sub_45d050(void);
int sprintf(char *buf, const char *format, ...);
int printf(const char *format, ...);

void sub_458430(int phrase);
void sub_458650(s16 rule);
void sub_4586a0(u16 rule);
void sub_458700(void);
u8 sub_458820(s16 rule, Car *car);
u8 sub_4590a0(s16 rule, Car *car);
u8 sub_459b40(s16 rule, Car *car);
u8 sub_45a4a0(s16 rule, Car *car);
u8 sub_45ac80(s16 rule, Car *car);
void sub_459020(Car *car);
void sub_459ad0(Car *car);
void sub_45a430(Car *car);
void sub_45ac10(Car *car);
void sub_45b640(Car *car);

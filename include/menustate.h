/* menustate.h -- the memory that the menu screens share

   Members are named after their offset. A screen's struct starts where the shared memory starts, so
   members with the same name in two structs are at the same place. */

#ifndef MENUSTATE_H
#define MENUSTATE_H

#include "challenge.h"
#include "chalresult.h"
#include "charsel.h"
#include "credits.h"
#include "draw2d.h"
#include "frontend.h"
#include "gametype.h"
#include "geometry.h"
#include "listscreen.h"
#include "memcard.h"
#include "menu.h"
#include "netlobby.h"
#include "postrace.h"
#include "results.h"
#include "savefile.h"
#include "sound.h"
#include "standings.h"
#include "text.h"
#include "tourney.h"
#include "vehicle.h"
#include "winner.h"

/* What every screen of this group shares */
typedef struct
{
    textBox_t unk_0;
} pageCommon_t;

/* character.c */
typedef struct
{
    u8 unk_0[0x58];
    image_t unk_58;
    u8 unk_60[0x80];
    textBox_t unk_e0;
    textBox_t unk_104;
    textBox_t unk_128;
    panel_t unk_14c;
    panel_t unk_18c;
    panel_t unk_1cc;
    panel_t unk_20c;
    u8 unk_24c; /* state to draw while moving */
    u8 unk_24d; /* state */
    u8 unk_24e; /* state after moving */
    u8 unk_24f[0x1];
    u16 unk_250; /* player being saved */
    u16 unk_252; /* delay */
    u8 unk_254;
    u8 unk_255[0x3];
    s32 unk_258; /* yes or retry is selected */
    s32 unk_25c;
} pageCharacter_t;

/* charsel.c */
typedef struct
{
    u8 unk_0[0x24];
    textBox_t unk_24;
    textBox_t unk_48;
    textBox_t unk_6c;
    textBox_t unk_90;
    image_t *unk_b4; /* character portraits */
    u8 unk_b8[0x10];
    panel_t unk_c8;
    panel_t unk_108;
    char unk_148[0xa0];
    charSelect_t unk_1e8;
} pageCharsel_t;

/* ctrlsel.c */
typedef struct
{
    u8 unk_0[0x24];
    panel_t unk_24;
    menuModel_t unk_64;
    u8 unk_8c[0x66];
    u8 unk_f2;
    u8 unk_f3;
    u8 unk_f4; /* tween ids */
    u8 unk_f5[0x1];
    u8 unk_f6;
} pageCtrlsel_t;

/* gametype.c */
typedef struct
{
    u8 unk_0[0x48];
    textBox_t unk_48[7];
    u8 unk_144[0x14];
    panel_t unk_158[7];
    panel_t unk_318;
    u8 unk_358; /* state */
    u8 unk_359; /* tween ids */
    u8 unk_35a;
    u8 unk_35b[0x1];
    u8 unk_35c; /* number of entries */
} pageGametype_t;

/* lapmenu.c */
typedef struct
{
    u8 unk_0[0x24];
    panel_t unk_24;
    panel_t unk_64;
    u8 unk_a4;
    u8 unk_a5;
} pageLapmenu_t;

/* memcard.c */
typedef struct
{
    u8 unk_0[0xb4];
    image_t *unk_b4; /* 10 on characters, 18 on cars */
    u8 unk_b8[0x158];
    textBox_t unk_210;
    textBox_t unk_234;
    u8 unk_258[0x24];
    panel_t unk_27c[SAVE_MAX_FILES];
    textBox_t unk_63c;
    panel_t unk_660[CHARACTER_COUNT];
    textBox_t unk_860;
    panel_t unk_884;
    u8 unk_8c4[0x40];
    panel_t unk_904;
} pageMemcard_t;

/* The game type screen with 3D models */
typedef struct
{
    u8 unk_0[0x24];
    panel_t unk_24;
    menuModel_t unk_64;
    light_t unk_8c; /* three 3D models */
    light_t unk_a8;
    light_t unk_c4;
    s8 unk_e0[18];
    u8 unk_f2;
    u8 unk_f3;
    u8 unk_f4; /* tween ids */
    u8 unk_f5;
    u8 unk_f6;
} pageMenuModels_t;

/* nethost.c */
typedef struct
{
    u8 unk_0[0x24];
    panel_t unk_24;
    panel_t unk_64;
    u8 unk_a4; /* menu state */
    u8 unk_a5; /* tween */
} pageNethost_t;

/* The network connection */
typedef struct
{
    u8 unk_0[0x24];
    textBox_t unk_24;
    panel_t unk_48; /* YES and NO */
    panel_t unk_88;
    panel_t unk_c8; /* TCP/IP and IPX */
    panel_t unk_108;
    s16 unk_148; /* menu state */
    s16 unk_14a; /* connection chosen */
    u8 unk_14c;
} pageNetname_t;

/* option.c */
typedef struct
{
    u8 unk_0[0x24];
    textBox_t unk_24;
    panel_t unk_48;
    panel_t unk_88;
    panel_t unk_c8[6];
    u8 unk_248[0x18];
    u8 unk_260; /* state: sliding in, choosing, sliding out */
    u8 unk_261; /* the tournament selected */
    u8 unk_262[0x1];
    u8 unk_263; /* tween */
} pageOption_t;

/* The number of players, and who plays */
typedef struct
{
    u8 unk_0[0x24];
    panel_t unk_24;
    panel_t unk_64;
    u8 unk_a4;
    u8 unk_a5[0x8f];
    u8 unk_134;
    u8 unk_135; /* the button selected at the last change */
    u8 unk_136; /* fewest players */
    u8 unk_137; /* most players */
    u8 unk_138; /* players added or taken away at a time */
    u8 unk_139;
    u8 unk_13a;
    u8 unk_13b[8];
    u8 unk_143[0x1];
    s8 *unk_144; /* the number being chosen */
    s32 unk_148;
} pagePlayers_t;

/* powerups.c */
typedef struct
{
    u8 unk_0[0x24];
    panel_t unk_24; /* first answer */
    panel_t unk_64; /* second answer */
    u8 unk_a4; /* 0 entering, 1 choosing, 2 leaving */
    u8 unk_a5; /* slide animation handle */
} pagePowerups_t;

/* records.c */
typedef struct
{
    u8 unk_0[0x24];
    textBox_t unk_24;
    panel_t unk_48[6];
    panel_t unk_1c8;
    char unk_208[0xc8];
    u8 unk_2d0; /* state */
    u8 unk_2d1[0x3];
    s32 unk_2d4; /* cursor */
    u8 unk_2d8; /* panel tween */
    u8 unk_2d9; /* slide tween */
} pageRecords_t;

/* stats.c */
typedef struct
{
    u8 unk_0[0x24];
    textBox_t unk_24;
    textBox_t unk_48;
    textBox_t unk_6c[4][3];
    panel_t unk_21c;
    panel_t unk_25c;
    panel_t unk_29c;
    u8 unk_2dc; /* stats screen state */
    s8 unk_2dd; /* first track shown */
    u8 unk_2de; /* heading tween */
    u8 unk_2df[4]; /* row tweens */
} pageStats_t;

/* tourney.c */
typedef struct
{
    u8 unk_0[0x24];
    textBox_t unk_24;
    panel_t unk_48;
    panel_t unk_88;
    panel_t unk_c8[TOURNAMENT_PANELS];
    menuModel_t unk_288[MODEL_COUNT];
    light_t unk_300;
    light_t unk_31c;
    light_t unk_338;
    u8 unk_354[0x10];
    u8 unk_364;
    u8 unk_365[0x3];
    s32 unk_368;
    u8 unk_36c; /* screen state */
    u8 unk_36d; /* selected tournament */
    u8 unk_36e;
    u8 unk_36f;
    u8 unk_370;
} pageTourney_t;

/* vehicle.c */
typedef struct
{
    vehicleRow_t unk_0;
    light_t unk_644;
    light_t unk_660;
    light_t unk_67c;
    textBox_t unk_698;
    textBox_t unk_6bc;
    textBox_t unk_6e0;
    textBox_t unk_704;
    textBox_t unk_728;
    panel_t unk_74c;
    panel_t unk_78c;
    panel_t unk_7cc;
    panel_t unk_80c;
    char unk_84c[0xa0];
    u16 unk_8ec[32]; /* vehicles the player has */
    image_t *unk_92c;
    image_t *unk_930;
    u8 unk_934; /* state */
    u8 unk_935; /* cursor */
    u8 unk_936[0x1];
    u8 unk_937; /* number of vehicles */
    u8 unk_938; /* tweens */
    u8 unk_939;
    u8 unk_93a;
    u8 unk_93b;
    u8 unk_93c;
    u8 unk_93d;
} pageVehicle_t;

/* What every screen of this group shares */
typedef struct
{
    MATRIX camera;
    s32 unk_20;
    u8 unk_24[0x36];
    char text[100];
    u8 unk_be[0x19a2];
    u8 unk_1a60;
    u8 unk_1a61[0x3];
    screenItem_t unk_1a64;
    u8 unk_1a68[0x4];
    u8 unk_1a6c; /* tween ids */
    u8 unk_1a6d;
    u8 unk_1a6e;
    u8 unk_1a6f;
    u8 unk_1a70[0x22];
    u8 unk_1a92; /* "YES" is highlighted */
    u8 unk_1a93;
    u8 previousScreen;
    u8 screen;
    u8 nextScreen;
} stateCommon_t;

/* challenge.c */
typedef struct
{
    u8 unk_0[0xf8];
    light_t unk_f8[3];
    worldObject_t *unk_14c;
    u8 unk_150[0xc];
    SVECTOR unk_15c; /* rotation of the unlocked car */
    VECTOR unk_164; /* its position */
    u8 unk_170[0x8];
    s32 unk_178;
    u8 unk_17c[0x18];
    panel_t unk_194;
    panel_t unk_1d4;
    textBox_t unk_214;
    textBox_t unk_238;
    textBox_t unk_25c;
    textBox_t unk_280;
    textBox_t unk_2a4;
    textBox_t unk_2c8;
    textBox_t unk_2ec[24]; /* three columns of eight */
    image_t *unk_64c;
    image_t *unk_650;
    u8 unk_654[0x2];
    u8 unk_656;
    u8 unk_657[0x1];
    modelSlot_t unk_658[2]; /* the spinning trophies */
    s16 unk_668;
    u8 unk_66a[0x52];
    sunburst_t unk_6bc; /* shares its memory with the text boxes of other screens */
    s16 unk_abc;
    u8 unk_abe[0x2];
    s32 unk_ac0;
    textBox_t unk_ac4;
    u8 unk_ae8; /* the car just unlocked */
    u8 unk_ae9;
    u8 unk_aea;
    u8 unk_aeb;
    u16 unk_aec;
    u8 unk_aee; /* tween ids */
    u8 unk_aef;
} stateChallenge_t;

/* chalresult.c */
typedef struct
{
    u8 unk_0[0x6bc];
    textBox_t unk_6bc;
    textBox_t unk_6e0;
    u8 unk_704; /* tween id */
    u8 unk_705; /* state of the challenge-completed screen */
    u16 unk_706;
    scroller_t unk_708;
} stateChalresult_t;

/* collection.c */
typedef struct
{
    u8 unk_0[0x6bc];
    textBox_t unk_6bc;
    u8 unk_6e0; /* tween ids */
    u8 unk_6e1[0x1];
    SVECTOR unk_6e2[4]; /* positions of the spinning cars */
    SVECTOR unk_702[4]; /* and their rotations */
    u8 unk_722[0x2];
    s32 unk_724[4]; /* their models */
    s32 unk_734;
    s32 unk_738;
    u8 unk_73c;
    u8 unk_73d;
    u8 unk_73e;
    u8 unk_73f;
    u8 unk_740;
    u8 unk_741;
    u8 unk_742;
    u8 unk_743;
    u8 unk_744;
    u8 unk_745;
    u8 unk_746;
    u8 unk_747;
    s16 unk_748; /* delay */
    s8 unk_74a; /* state of the screen */
    s8 unk_74b; /* player being shown */
} stateCollection_t;

/* course.c */
typedef struct
{
    u8 unk_0[0x304];
    u8 unk_304;
    u8 unk_305;
    u8 unk_306;
    u8 unk_307[0x1];
    image_t *unk_308;
} stateCourse_t;

/* frontend.c */
typedef struct
{
    u8 unk_0[0x24];
    u16 unk_24;
    u8 unk_26[0x98];
    char unk_be[22]; /* record time */
    image_t *unk_d4;
    textBox_t unk_d8;
    textBox_t unk_fc;
    textBox_t unk_120;
    textBox_t unk_144;
    textBox_t unk_168;
    textBox_t unk_18c;
    image_t *unk_1b0;
    image_t *unk_1b4;
    image_t *unk_1b8;
    u8 unk_1bc[0x4];
    panel_t unk_1c0;
    panel_t unk_200;
    panel_t unk_240;
    panel_t unk_280;
    panel_t unk_2c0;
    u8 unk_300;
    u8 unk_301;
    u8 unk_302[0x2];
    s32 unk_304;
    u8 unk_308;
    u8 unk_309;
    u8 unk_30a[0x2];
    textBox_t unk_30c;
    textBox_t unk_330;
    textBox_t unk_354;
    textBox_t unk_378;
    u8 unk_39c; /* tween ids */
    u8 unk_39d;
    u8 unk_39e;
    u8 unk_39f;
    u8 unk_3a0;
    u8 unk_3a1[0x1];
    u8 unk_3a2;
    u8 unk_3a3;
    u8 unk_3a4;
    u8 unk_3a5;
    u8 unk_3a6;
    u8 unk_3a7[0x1];
    u8 unk_3a8;
    u8 unk_3a9;
    s8 unk_3aa; /* knockout match */
    u8 unk_3ab[0x1];
    preview_t unk_3ac[8];
    u16 unk_7ec;
    u8 unk_7ee[0x39a];
    previewModel_t unk_b88[8];
    u8 unk_cc8[0x8];
    u8 unk_cd0;
    u8 unk_cd1;
    u8 unk_cd2;
    u8 unk_cd3;
    u8 unk_cd4;
    u8 unk_cd5;
    u8 unk_cd6; /* the car picked at random */
    u8 unk_cd7;
    u8 unk_cd8;
    u8 unk_cd9;
    u16 unk_cda; /* frames left to wait */
    u16 unk_cdc; /* results state */
    u16 unk_cde;
} stateFrontend_t;

/* The knockout ladder */
typedef struct
{
    u8 unk_0[0x328];
    textBox_t unk_328[8]; /* knockout: quarter finalists */
    textBox_t unk_448[4]; /* semi finalists */
    textBox_t unk_4d8[2]; /* finalists */
    textBox_t unk_520; /* champion */
    textBox_t *unk_544[2]; /* the two names about to race */
    panel_t unk_54c;
} stateLadder_t;

/* listscreen.c */
typedef struct
{
    u8 unk_0[0x24];
    u16 unk_24;
    u8 unk_26[0x696];
    panel_t unk_6bc;
    s32 unk_6fc;
    s32 unk_700;
    s32 unk_704;
    image_t *unk_708;
    u8 unk_70c; /* tweens */
    u8 unk_70d;
    u8 unk_70e[0x1];
    u8 unk_70f;
    u8 unk_710;
    u8 unk_711[0x3];
    textBox_t unk_714;
    textBox_t unk_738;
    textBox_t unk_75c;
    textBox_t unk_780[5 * LIST_ROWS]; /* five columns */
    u8 unk_d20[0xd40];
} stateListscreen_t;

/* netlobby.c */
typedef struct
{
    u8 unk_0[0xd4];
    image_t *unk_d4; /* the background */
    u8 unk_d8[0x22c];
    panel_t unk_304; /* JOIN, or OK */
    panel_t unk_344; /* < */
    panel_t unk_384; /* > */
    panel_t unk_3c4; /* EXIT */
    panel_t unk_404; /* START */
    panel_t unk_444; /* GAME TYPE */
    panel_t unk_484; /* CHAT */
    panel_t unk_4c4; /* the first of two choices */
    panel_t unk_504; /* and the second */
    panel_t unk_544[7]; /* the tournaments */
    u8 unk_704; /* tweens that slide the items */
    u8 unk_705;
    u8 unk_706;
    u8 unk_707;
    u8 unk_708[0x1];
    u8 unk_709;
    u8 unk_70a[0x2];
    textBox_t unk_70c;
    textBox_t unk_730;
    textBox_t unk_754;
    textBox_t unk_778;
    textBox_t unk_79c;
    textBox_t unk_7c0[16]; /* eight names, then eight ranks */
    textBox_t unk_a00[CHAT_LINES];
    textBox_t unk_b20;
    textBox_t unk_b44;
    s32 (*unk_b68)(void); /* runs the current screen */
    s32 (*unk_b6c)(void); /* the screen to switch to */
    s32 unk_b70; /* state of the screen */
    s32 unk_b74; /* state to switch to */
    s32 unk_b78; /* setup page being left */
    u8 unk_b7c[0x4];
    s32 unk_b80; /* character shown */
} stateNetlobby_t;

/* Two cars shown next to each other */
typedef struct
{
    u8 unk_0[0x394];
    s32 unk_394;
    s32 unk_398;
} statePair_t;

/* postrace.c */
typedef struct
{
    u8 unk_0[0x214];
    textBox_t unk_214;
    textBox_t unk_238;
    u8 unk_25c[0x1b0];
    textBox_t unk_40c[6];
    u8 unk_4e4[0x1b8];
    s32 unk_69c[8];
    postScreen_t unk_6bc;
} statePostrace_t;

/* raceover.c */
typedef struct
{
    u8 unk_0[0x6bc];
    panel_t unk_6bc[7];
    image_t *unk_87c;
    u8 unk_880; /* state of the screen */
    u8 unk_881; /* blink counter */
    u8 unk_882; /* number of groups */
    u8 unk_883;
    u8 unk_884; /* the race has been counted */
    u8 unk_885; /* tween id */
    u16 unk_886; /* delay */
} stateRaceover_t;

/* racescreen.c */
typedef struct
{
    u8 unk_0[0x6bc];
    u8 unk_6bc; /* tween id */
    u8 unk_6bd[0x13d3];
    u16 unk_1a90; /* frames on the lives screen */
} stateRacescreen_t;

/* results.c */
typedef struct
{
    u8 unk_0[0x280];
    resultsScreen_t unk_280;
    u8 unk_a24[0x104c];
    s32 unk_1a70[8]; /* value shown on each row */
} stateResults_t;

/* winner.c */
typedef struct
{
    u8 unk_0[0xd4];
    image_t *unk_d4;
    u8 unk_d8[0x5e4];
    winnerScreen_t unk_6bc;
    u8 unk_d20[0x648];
    light_t unk_1368[3];
    SVECTOR unk_13bc; /* trophy position */
    SVECTOR unk_13c4; /* trophy angle */
    s32 unk_13cc;
    textBox_t unk_13d0;
    textBox_t unk_13f4;
} stateWinner_t;

/* The menu screens before a race. Only one of them is on at a time, so they share this memory. */
typedef union
{
    pageCommon_t common;
    pageCharacter_t character;
    pageCharsel_t charsel;
    pageCtrlsel_t ctrlsel;
    pageGametype_t gametype;
    pageLapmenu_t lapmenu;
    pageMemcard_t memcard;
    pageMenuModels_t menuModels;
    pageNethost_t nethost;
    pageNetname_t netname;
    pageOption_t option;
    pagePlayers_t players;
    pagePowerups_t powerups;
    pageRecords_t records;
    pageStats_t stats;
    pageTourney_t tourney;
    pageVehicle_t vehicle;
} menuPage_t; /* 0x944 */

/* The screens around a race. The whole of it is kept in g_spritePool while a race runs. */
typedef union
{
    stateCommon_t common;
    stateChallenge_t challenge;
    stateChalresult_t chalresult;
    stateCollection_t collection;
    stateCourse_t course;
    stateFrontend_t frontend;
    stateLadder_t ladder;
    stateListscreen_t listscreen;
    stateNetlobby_t netlobby;
    statePair_t pair;
    statePostrace_t postrace;
    stateRaceover_t raceover;
    stateRacescreen_t racescreen;
    stateResults_t results;
    standingsScreen_t standings;
    stateWinner_t winner;
} menuState_t; /* 0x1a98 */

extern menuPage_t g_menuPage;   // 0x00517694
extern menuState_t g_menuState; // 0x00519b78

#endif

/* Save files, and the game-mode code that follows them in the program. */

#ifndef SAVES_H
#define SAVES_H

/* ------------------------------------------------------------------ */
/* Save files                                                          */
/* ------------------------------------------------------------------ */

#define SAVE_MAGIC			0x45564153L		/* "SAVE" */
#define SAVE_SECTOR_SIZE	0x200
#define SAVE_MAX_FILES		15
#define SAVE_NAME_SIZE		22
#define SAVE_PORTS			2
#define SAVE_SLOTS			4

/* what sub_446cc0 returns; the caller also knows 2 as "usable" */
#define SAVE_CARD_OK		1
#define SAVE_CARD_NEW		2
#define SAVE_CARD_ERROR		4

/* first sector of savetest.bin; an empty name marks a free entry */
typedef struct {
	long	magic;
	char	names[SAVE_MAX_FILES][SAVE_NAME_SIZE];
	char	unknown_14E[0xB2];
} SaveDirectory;

/* names of the files found, as handed to the menus */
typedef struct {
	unsigned short	count;
	char			names[SAVE_MAX_FILES][SAVE_NAME_SIZE];
} SaveList;

/* header sector of a save, in the layout of a PlayStation memory-card file */
typedef struct {
	char			magic[2];		/* "SC" */
	unsigned char	iconFlag;
	unsigned char	blocks;			/* in units of 8 KB */
	char			title[0x40];
	char			unknown_44[SAVE_SECTOR_SIZE - 0x44];
} SaveHeader;

extern unsigned char	g_4cc840[SAVE_PORTS][SAVE_SLOTS];
extern char				g_4cc848[0x240];
extern unsigned char	g_4cca88[SAVE_PORTS][SAVE_SLOTS];
extern SaveHeader		g_4cca90;
extern char				g_4ccc90[0x20];
extern SaveDirectory	g_4cccb0;
extern char				g_4cceb0[SAVE_SECTOR_SIZE];

void	sub_446ae0( char *path, SaveList *list );
int		sub_446cc0( int port, int slot, int unused, SaveList *list );
int		sub_446d30( unsigned short port, unsigned short slot );
void	sub_446d60( void );
int		sub_446d80( char *name, int port, int slot, void *data, unsigned int size, char *title, SaveHeader *header );
int		sub_447000( char *name, int port, int slot, void *data, unsigned int size, SaveHeader *header );
void	sub_4471b0( char *name, int port, int slot );
int		sub_4472d0( char *name, int port, int slot );

/* ------------------------------------------------------------------ */
/* Game modes                                                          */
/* ------------------------------------------------------------------ */

/* values of g_4734ec and g_4734f0 (the names are guesses) */
#define MODE_FRONTEND		1
#define MODE_FRONTEND_EXIT	2
#define MODE_MENU			3
#define MODE_RACE			4

extern int	g_471dd8;		/* time at which the race clock started, 0 before */
extern int	g_471ddc;		/* which menu screen sub_4480a0 runs */
extern int	g_471de0;
extern int	g_471de4;		/* step within sub_447ef0 */
extern int	g_471de8;
extern int	g_471dec;		/* the mode before the current one */
extern int	g_471df0;		/* game ticks to run this frame */

void	sub_4473c0( void );
void	sub_447400( void );
void	sub_447470( void );
void	sub_447600( void );
int		sub_447760( void );
void	sub_447770( void );
void	sub_447830( void );
void	sub_447b00( void );
int		sub_447c50( void );
void	sub_447ef0( void );
void	sub_4480a0( void );
void	sub_4484d0( void );
void	sub_4488f0( void );
void	sub_448910( void );

/* shared: move to common headers */

typedef struct {
	short	x, y, z, pad;
} ShortVector;

typedef struct {
	int		x, y, z;
} Vector;

typedef struct {
	short	m[3][3];
	int		t[3];
} Matrix;

typedef struct {
	ShortVector	angle;
	Vector		pos;
} View;

/* the view as it is received from the network host */
typedef struct {
	View	view;
	short	offsetX;
	short	offsetY;
} NetView;

typedef struct {
	ShortVector	angle;
	Vector		pos;
	Vector		offset;
	char		unknown_20[0x98];
	Vector		viewPos;
} Camera;

typedef struct {
	int				field_0;
	int				field_4;
	unsigned char	field_8;
	char			unknown_9[7];
} GameStateEntry;

typedef struct {
	char			unknown_0[0x64];
	signed char		field_64;
	char			unknown_65[5];
	signed char		field_6A;
	signed char		field_6B;
	signed char		field_6C;
	signed char		field_6D;		/* 4: network game */
	signed char		field_6E;
	char			unknown_6F[3];
	signed char		field_72;
	char			unknown_73;
	signed char		field_74;
	char			unknown_75[0x14];
	signed char		field_89;
	char			unknown_8A[0x291E];
	GameStateEntry	field_29A8[8];
} GameState;

typedef struct {
	char			unknown_0[0x274];
	int				field_274;
	unsigned char	field_278;
	char			unknown_279[0x2F];
} Player;

typedef struct {
	char	unknown_0[0x10];
	int		flags;
	char	unknown_14[0x1A];
	short	field_2E;
	char	unknown_30[2];
	short	field_32;
	char	unknown_34[0xEC];
} Car;

typedef struct {
	char			unknown_0[5];
	unsigned char	field_5;
	char			unknown_6;
	unsigned char	field_7;
} AnimFrame;

typedef struct {
	int			field_0;
	void		*field_4;
	int			field_8;
	int			field_C;
	AnimFrame	*field_10;
} Anim;

extern int				g_46cd74;
extern int				g_46cdf0;
extern unsigned char	g_46c5b0[];
extern int				g_46e658;
extern int				g_4734c8;		/* hardware renderer in use */
extern int				g_4734cc;		/* high resolution */
extern int				g_4734d4;
extern int				g_4734d8;		/* screen width */
extern int				g_4734dc;		/* screen height */
extern int				g_4734e0;		/* screen centre x */
extern int				g_4734e4;		/* screen centre y */
extern int				g_4734e8;		/* projection distance */
extern int				g_4734ec;		/* current mode */
extern int				g_4734f0;		/* requested mode */
extern GameState		*g_473580;
extern unsigned char	g_474000[0x100];
extern unsigned char	g_474100[0x88];
extern unsigned char	g_474188[];
extern int				g_4cd980;
extern char				g_4f7310[0x1A98];
extern Camera			g_50d1c4;
extern View				g_50d288;
extern int				g_50d2a0;
extern int				g_50d2a8;
extern int				g_50d2ac;
extern int				g_50d2b0;
extern int				g_50d2b4;
extern int				g_50d2b8;
extern int				g_50d2c4;
extern int				g_50d2cc;
extern int				g_50d2d0;
extern int				g_50d2d4;
extern int				g_50d2e0;
extern int				g_50d2e8;
extern int				g_50d2ec;
extern int				g_50d2f0;
extern int				g_50d2f4;
extern int				g_50d2f8;
extern short			g_50d312;
extern int				g_50d314;
extern int				g_50d318;
extern int				g_50d31c;
extern short			g_50d3a0;
extern short			g_50d3a2;
extern short			g_50d3a8;
extern short			g_50d3aa;
extern int				g_50d454;
extern int				g_50d624;
extern int				g_5171a0;
extern int				g_5171b0;
extern Anim				g_51763c[3];
extern AnimFrame		*g_51768c;
extern int				g_517690;
extern char				g_519b78[0x1A98];
extern int				g_520080;
extern int				g_5200c4;
extern Player			g_522b60[];
extern Car				g_543ad0[];
extern int				g_544858;
extern unsigned char	g_544860[480][640];
extern int				g_58f860;
extern int				g_58f864;		/* time in milliseconds */
extern int				g_58f868;
extern int				g_58f884;
extern int				g_590e24;		/* background colour, software renderer */
extern NetView			g_592638;
extern int				g_592b08;
extern int				g_592df0;
extern int				g_592df4;
extern int				g_592df8;
extern int				g_5930e0;
extern AnimFrame		*g_5934e4;
extern int				g_5940ec;
extern int				*g_5940fc;
extern unsigned char	*g_59d274;
extern unsigned char	g_59e230[256];
extern int				g_8b6c24;

void	sub_401000( void );
void	sub_403790( int arg );
void	sub_4043a0( void );
void	sub_4045c0( void );
void	sub_404880( void );
void	sub_404bf0( Matrix *view );
void	sub_404d40( int arg );
void	sub_404e50( int arg );
int		sub_407920( void );
void	sub_407930( void );
void	sub_408020( int arg );
void	sub_4085f0( void );
void	sub_408a30( Matrix *view );
void	sub_409400( int arg );
void	sub_40af40( void );
int		sub_40c8d0( int r, int g, int b );
void	sub_40cb80( AnimFrame *frames, Anim *anim, unsigned char *arg3, int arg4 );
void	sub_40cff0( void );
void	sub_40d260( void );
void	sub_40d610( Matrix *view );
void	sub_40e860( void );
void	sub_40f040( void );
void	sub_4102e0( Camera *camera );
void	sub_411140( void );
int		sub_4133f0( char *path, char *drive );
void	sub_4135d0( int track );
void	sub_413710( int arg );
void	sub_413840( void );
void	sub_413e70( void );
void	sub_414c20( void );
int		sub_4156c0( void );
void	sub_416430( void );
void	sub_416480( void );
int		sub_4164a0( void );
void	sub_41b320( void );
void	sub_41b780( void );
void	sub_41c470( void );
void	sub_41c690( Matrix *view );
void	sub_41c800( void );
void	sub_41ccc0( void );
void	sub_41ce70( Matrix *view );
void	sub_41d010( void );
void	sub_41d040( void );
void	sub_41d3f0( void );
void	sub_41db30( void );
void	sub_41db70( void );
void	sub_41dda0( void );
void	sub_41e280( void );
int		sub_41ee90( void );
void	sub_41f160( void );
void	sub_41f1e0( void );
void	sub_41fbf0( void );
void	sub_420000( void );
void	sub_420c50( void );
void	sub_420c90( void );
void	sub_420db0( void );
void	sub_420e50( void );
void	sub_422710( int index, int arg );
void	sub_423000( int arg );
int		sub_4233d0( int track );
int		sub_4236d0( void );
void	sub_424660( int arg1, int arg2, int arg3 );
void	sub_424690( int arg1, int arg2, int arg3 );
void	sub_424700( void );
void	sub_4247e0( void );
void	sub_424d80( void );
void	sub_429010( int track );
void	sub_429300( int track );
void	sub_429a80( void );
void	sub_42b260( int track );
void	sub_4323e0( AnimFrame *frames );
int		sub_433ca0( int arg );
void	sub_434ac0( void );
int		sub_437340( void );
void	sub_4390b0( void );
void	sub_439e50( void );
int		sub_43a2d0( void );
int		sub_43a2f0( void );
void	sub_43a350( void );
void	sub_43a390( void );
int		sub_43ae00( void );
void	sub_43bcc0( int arg );
void	sub_43bd80( void );
void	sub_43be20( void );
void	sub_43c520( int arg );
void	sub_43c6d0( void );
void	sub_43c780( unsigned char *image );
void	sub_43c7e0( unsigned char *image );
void	sub_43f8a0( void );
void	sub_43fa70( Matrix *view );
int		sub_442340( int r, int g, int b );
void	sub_4429f0( int arg );
void	sub_442a20( void );
void	sub_442a50( void );
void	sub_442aa0( void );
void	sub_444110( void );
void	sub_444bf0( void );
void	sub_446ac0( void );
void	sub_448ad0( void );
void	sub_448b30( void );
void	sub_448f80( int x, int y );
void	sub_448f90( int distance );
void	sub_4494f0( Matrix *matrix, Vector *pos );
void	sub_4495b0( ShortVector *angle, Matrix *matrix );
void	sub_44b060( void );
void	sub_44b290( void );
void	sub_44b2f0( void );
void	sub_44fe00( int arg );
int		sub_44fed0( int arg );
void	sub_44fef0( int arg );
void	sub_450230( void );
void	sub_450af0( void );
void	sub_450ce0( void );
void	sub_450fd0( int arg );
void	sub_4529a0( void );
void	sub_453460( void );
void	sub_453ef0( Matrix *view );
void	sub_454360( Camera *camera );
void	sub_455a10( void );
void	sub_4560f0( void );
void	sub_456120( Matrix *view );
void	sub_4561a0( void );
void	sub_456450( void );
void	sub_4574d0( Camera *camera );
void	sub_4575b0( Camera *camera );
void	sub_4576c0( Camera *camera, View *view );
void	sub_457b00( Camera *camera );
void	sub_458480( int track );
void	sub_45b8b0( void );
void	sub_45bb80( void );
void	sub_45bba0( void );
void	sub_45cce0( void );
void	sub_45d970( void );
void	sub_45d9f0( void );
void	sub_45ee90( void );
void	sub_45eed0( int arg1, int arg2 );
void	sub_45f020( void );
void	sub_45f170( void );
void	sub_45f320( void );
void	sub_45f340( int track );
void	sub_45f420( void );

#endif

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

#include "saves.h"

/*
 * The original's list of headers is unknown. VC 4.1 breaks ties between
 * registers by how many symbols it has seen, and this list reproduces the
 * original's choices; malloc.h is here only for that.
 */

#define SAVE_FILE_NAME		"savetest.bin"
#define SAVE_FILE_SECTORS	4
#define SAVE_FILE_OFFSET( i )	( ( i ) * SAVE_FILE_SECTORS * SAVE_SECTOR_SIZE + SAVE_SECTOR_SIZE )

/* Lists the saves in savetest.bin; creates an empty file when there is none. */
void sub_446ae0( char *path, SaveList *list ) {
	int		file;
	int		i;
	char	*entry;
	long	magic;

	if ( !path || !list ) {
		return;
	}
	list->count = 0;
	if ( !sub_4133f0( g_4cc848, g_4cceb0 ) ) {
		return;
	}
	strcat( g_4cc848, SAVE_FILE_NAME );
	file = open( g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE );
	if ( file > 0 ) {
		lseek( file, 0, SEEK_SET );
		read( file, &g_4cccb0, SAVE_SECTOR_SIZE );
		close( file );
		if ( g_4cccb0.magic == SAVE_MAGIC ) {
			entry = g_4cccb0.names[0];
			for ( i = 0; i < SAVE_MAX_FILES; i++ ) {
				if ( *entry ) {
					strcpy( list->names[list->count], entry );
					list->count++;
				}
				entry += SAVE_NAME_SIZE;
			}
			return;
		}
	}

	memset( g_4cceb0, 0, SAVE_SECTOR_SIZE );
	file = open( g_4cc848, O_RDWR | O_CREAT | O_TRUNC | O_BINARY, S_IREAD | S_IWRITE );
	if ( file > 0 ) {
		magic = SAVE_MAGIC;
		write( file, &magic, sizeof( magic ) );
		write( file, g_4cceb0, SAVE_SECTOR_SIZE - sizeof( magic ) );
		for ( i = 0; i < SAVE_MAX_FILES; i++ ) {
			write( file, g_4cceb0, SAVE_SECTOR_SIZE );
			write( file, g_4cceb0, SAVE_SECTOR_SIZE );
			write( file, g_4cceb0, SAVE_SECTOR_SIZE );
			write( file, g_4cceb0, SAVE_SECTOR_SIZE );
		}
		close( file );
	}
}

/* Checks a card and, if list is given, fills it with the saves on the card. */
int sub_446cc0( int port, int slot, int unused, SaveList *list ) {
	int				result;
	unsigned char	card;

	card = ( port << 4 ) + slot;
	result = SAVE_CARD_OK;
	g_4cca88[port][slot] = 0;
	g_4cc840[port][slot] = 0;
	if ( list ) {
		sprintf( g_4ccc90, "a:\\", card );
		sub_446ae0( g_4ccc90, list );
	}
	if ( g_4cc840[port][slot] ) {
		result = SAVE_CARD_ERROR;
	}
	return result;
}

/* Says whether a card can be used. */
int sub_446d30( unsigned short port, unsigned short slot ) {
	int		result;

	result = sub_446cc0( port, slot, 0, NULL );
	if ( result == SAVE_CARD_OK || result == SAVE_CARD_NEW ) {
		return 1;
	}
	return 0;
}

/* Resets the state of every card slot. */
void sub_446d60( void ) {
	int		port;
	int		slot;

	for ( port = 0; port < SAVE_PORTS; port++ ) {
		for ( slot = 0; slot < SAVE_SLOTS; slot++ ) {
			g_4cca88[port][slot] = 1;
			g_4cc840[port][slot] = 0;
		}
	}
}

/* Writes a save into the first free slot, building its header; returns 1 when written. */
int sub_446d80( char *name, int port, int slot, void *data, unsigned int size, char *title, SaveHeader *header ) {
	int		file;
	int		i;
	char	*entry;

	if ( name && data && title && header ) {
		if ( sub_4133f0( g_4cc848, g_4cceb0 ) ) {
			strcat( g_4cc848, SAVE_FILE_NAME );
			file = open( g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE );
			if ( file > 0 ) {
				lseek( file, 0, SEEK_SET );
				read( file, &g_4cccb0, SAVE_SECTOR_SIZE );
				lseek( file, 0, SEEK_SET );

				/* look for a free entry; entry is NULL when there is one */
				entry = g_4cccb0.names[0];
				for ( i = 0; i < SAVE_MAX_FILES; i++ ) {
					if ( !*entry ) {
						entry = NULL;
						break;
					}
					entry += SAVE_NAME_SIZE;
				}
				if ( entry ) {
					close( file );
					return 0;
				}

				/* the name goes in only once the data is safely written */
				entry = g_4cccb0.names[i];
				*entry = 0;
				write( file, &g_4cccb0, SAVE_SECTOR_SIZE );
				lseek( file, SAVE_FILE_OFFSET( i ), SEEK_SET );
				header->blocks = ( size + SAVE_SECTOR_SIZE + 0x1FFF ) >> 13;
				header->magic[0] = 'S';
				header->magic[1] = 'C';
				header->iconFlag = 0x11;
				strncpy( header->title, title, sizeof( header->title ) );
				sprintf( g_4ccc90, "a:\\%s", name );
				if ( write( file, header, SAVE_SECTOR_SIZE ) != SAVE_SECTOR_SIZE ) {
					close( file );
					sub_4471b0( name, port, slot );
					return 0;
				}
				size = ( size + 0x7F ) & ~0x7F;
				if ( write( file, data, size ) != (int)size ) {
					close( file );
					sub_4471b0( name, port, slot );
					return 0;
				}
				lseek( file, 0, SEEK_SET );
				strcpy( entry, name );
				write( file, &g_4cccb0, SAVE_SECTOR_SIZE );
				close( file );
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
int sub_447000( char *name, int port, int slot, void *data, unsigned int size, SaveHeader *header ) {
	int				file;
	char			*entry;
	int				i;
	unsigned int	count;

	if ( !name ) {
		return 0;
	}
	if ( !header ) {
		header = &g_4cca90;
	}
	if ( !sub_4133f0( g_4cc848, g_4cceb0 ) ) {
		return 0;
	}
	strcat( g_4cc848, SAVE_FILE_NAME );
	file = open( g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE );
	if ( file < 0 ) {
		return 0;
	}

	/* look for the name; entry is NULL when it is there */
	entry = g_4cccb0.names[0];
	for ( i = 0; i < SAVE_MAX_FILES; i++ ) {
		if ( *entry && !strcmp( name, entry ) ) {
			entry = NULL;
			break;
		}
		entry += SAVE_NAME_SIZE;
	}
	if ( entry ) {
		close( file );
		return 0;
	}
	lseek( file, SAVE_FILE_OFFSET( i ), SEEK_SET );
	if ( read( file, header, SAVE_SECTOR_SIZE ) < 0 ) {
		close( file );
		return 0;
	}
	if ( data ) {
		if ( !size ) {
			size = ( header->blocks << 13 ) - SAVE_SECTOR_SIZE;
		} else {
			size = ( size + 0x7F ) & ~0x7F;
		}
		count = read( file, data, size );
		if ( count != size ) {
			close( file );
			return 0;
		}
	}
	close( file );
	return 1;
}

/* Deletes a save by clearing its directory entry. */
void sub_4471b0( char *name, int port, int slot ) {
	int		file;
	int		i;
	char	*entry;

	if ( !sub_4133f0( g_4cc848, g_4cceb0 ) ) {
		return;
	}
	strcat( g_4cc848, SAVE_FILE_NAME );
	file = open( g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE );
	if ( file > 0 ) {
		lseek( file, 0, SEEK_SET );
		read( file, &g_4cccb0, SAVE_SECTOR_SIZE );
		lseek( file, 0, SEEK_SET );
		entry = g_4cccb0.names[0];
		for ( i = 0; i < SAVE_MAX_FILES; i++ ) {
			if ( *entry && !strcmp( name, entry ) ) {
				*entry = 0;
				write( file, &g_4cccb0, SAVE_SECTOR_SIZE );
				close( file );
				return;
			}
			entry += SAVE_NAME_SIZE;
		}
		close( file );
	}
}

/*
 * Says whether a save of this name exists.
 * It reads only part of the directory, so later names may be out of date.
 */
int sub_4472d0( char *name, int port, int slot ) {
	int		file;
	int		i;
	char	*entry;

	if ( sub_4133f0( g_4cc848, g_4cceb0 ) ) {
		strcat( g_4cc848, SAVE_FILE_NAME );
		file = open( g_4cc848, O_RDWR | O_BINARY, S_IREAD | S_IWRITE );
		if ( file > 0 ) {
			lseek( file, 0, SEEK_SET );
			read( file, &g_4cccb0, 0x80 );
			close( file );
			entry = g_4cccb0.names[0];
			for ( i = 0; i < SAVE_MAX_FILES; i++ ) {
				if ( *entry && !strcmp( name, entry ) ) {
					return 1;
				}
				entry += SAVE_NAME_SIZE;
			}
		}
	}
	return 0;
}

/* ------------------------------------------------------------------ */
/* Game modes: almost certainly a source file of its own originally     */
/* ------------------------------------------------------------------ */

int		g_471dd8 = 0;
int		g_471ddc = 0;
int		g_471de0 = 0;
int		g_471de4 = 0;
int		g_471de8 = 0;
int		g_471dec = 0;
int		g_471df0 = 0;

/* Sets the starting mode and the 640x480 screen. */
void sub_4473c0( void ) {
	g_4734ec = MODE_MENU;
	g_4734f0 = MODE_FRONTEND;
	g_4734d8 = 640;
	g_4734dc = 480;
	g_4734e0 = 320;
	g_4734e4 = 240;
}

/* Loads the front end and sets up its view. */
void sub_447400( void ) {
	sub_45b8b0();
	g_5930e0 = 0x51;
	sub_413840();
	g_46e658 = 0;
	sub_448f90( 0x100 );
	g_4734e8 = 0x100;
	sub_448f80( 320, 240 );
	if ( g_4734c8 ) {
		sub_442340( 0, 0, 0 );
	} else {
		g_590e24 = 0;
	}
	sub_43bd80();
}

/* Starts the front end: its screen, its time limit and its animations. */
void sub_447470( void ) {
	int			i;
	AnimFrame	*frame;

	sub_43be20();
	sub_45eed0( 0x10, 1 );
	if ( g_473580->field_74 ) {
		g_58f884 = g_58f864 + 30000;
		g_5171b0 = 0;
	} else if ( g_473580->field_64 ) {
		sub_424660( g_5171a0, 0xCB, 0x30 );
		sub_424690( 0x80, 0, 6 );
		g_58f884 = g_58f864 + 10000;
		g_5171b0 = 4;
	} else {
		g_58f884 = g_58f864 + 30000;
		g_5171b0 = 2;
	}
	g_473580->field_64 = 0;
	sub_450af0();
	sub_40cb80( &g_5934e4[g_5940fc[0]], &g_51763c[2], g_474000, 4 );
	sub_40cb80( &g_5934e4[g_5940fc[1]], &g_51763c[1], g_474100, 1 );
	sub_40cb80( &g_5934e4[g_5940fc[2]], &g_51763c[0], g_474188, 1 );
	sub_4323e0( &g_5934e4[g_5940fc[3]] );
	g_51768c = &g_5934e4[g_5940fc[4]];
	if ( g_473580->field_74 ) {
		for ( i = 0; i < 8; i++ ) {
			sub_422710( i, 8 );
		}
	}
	frame = &g_5934e4[g_5940fc[15] + 8];
	for ( i = 8; i; i-- ) {
		frame->field_7 = 3;
		frame->field_5++;
		frame++;
	}
}

/* Loads the menus and takes the race settings from the game state. */
void sub_447600( void ) {
	signed char		*type;

	sub_45b8b0();
	g_5930e0 = 0x52;
	sub_413840();
	g_58f868 = 0;
	sub_448f80( 320, 240 );
	sub_448f90( 0x200 );
	if ( g_4734c8 ) {
		sub_442340( 0, 0, 0 );
	} else {
		g_590e24 = 0;
	}
	sub_409400( 0 );
	sub_450ce0();
	sub_41d040();
	g_50d2b0 = g_473580->field_6A;
	g_50d2c4 = g_473580->field_6B;
	g_50d2b8 = g_46c5b0[g_473580->field_72];
	g_50d2f4 = g_473580->field_64 > 0;
	type = &g_473580->field_6C;
	switch ( *type ) {
	case 0:
	case 10:
		g_50d2ac = 0;
		g_50d2a8 = 0;
		break;
	case 1:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
		g_50d2ac = 0;
		g_50d2a8 = 1;
		break;
	case 2:
	case 3:
	case 4:
	case 11:
		g_50d2ac = 1;
		g_50d2a8 = 0;
		break;
	}
	if ( g_473580->field_6D == 2 || *type == 9 ) {
		g_50d2f8 = 1;
	} else {
		g_50d2f8 = 0;
	}
	sub_41db30();
}

int sub_447760( void ) {
	return g_50d2f4;
}

/* Sets the race view for the high or the low resolution. */
void sub_447770( void ) {
	if ( g_4734cc ) {
		g_4734d8 = 640;
		g_4734dc = 480;
		g_4734e0 = 320;
		g_4734e4 = 240;
		g_4734e8 = 0x200;
		g_50d3a0 = 320;
		g_50d3a2 = 240;
		sub_448f80( 320, 240 );
		sub_448f90( 0x200 );
	} else {
		g_4734d8 = 320;
		g_4734dc = 240;
		g_4734e0 = 160;
		g_4734e4 = 120;
		g_4734e8 = 0x100;
		g_50d3a0 = 320;
		g_50d3a2 = 240;
		sub_448f90( 0x100 );
		sub_448f80( 160, 120 );
	}
	sub_420e50();
}

/* Loads the track and sets everything up for a race. */
void sub_447830( void ) {
	sub_447770();
	g_5930e0 = g_50d2b8;
	sub_43c6d0();
	sub_413840();
	sub_43a350();
	sub_414c20();
	sub_4045c0();

	/* background colour by track group */
	if ( g_4734c8 ) {
		if ( g_50d2b8 > 0 && g_50d2b8 < 10 ) {
			sub_442340( 168, 56, 0 );
		} else if ( g_50d2b8 > 50 && g_50d2b8 < 60 ) {
			sub_442340( 217, 202, 170 );
		} else if ( g_50d2b8 > 50 && g_50d2b8 < 60 ) {
			/* never reached: the software branch below tests 70 to 80 here */
			sub_442340( 180, 180, 180 );
		} else {
			sub_442340( 0, 0, 0 );
		}
	} else {
		if ( g_50d2b8 > 0 && g_50d2b8 < 10 ) {
			g_590e24 = sub_40c8d0( 168, 56, 0 );
		} else if ( g_50d2b8 > 50 && g_50d2b8 < 60 ) {
			g_590e24 = sub_40c8d0( 217, 202, 170 );
		} else if ( g_50d2b8 > 70 && g_50d2b8 < 80 ) {
			g_590e24 = sub_40c8d0( 180, 180, 180 );
		} else {
			g_590e24 = 0;
		}
	}

	sub_41d3f0();
	sub_413e70();
	sub_41c470();
	sub_403790( g_5940ec );
	sub_444bf0();
	sub_41b780();
	sub_4574d0( &g_50d1c4 );
	sub_4085f0();
	sub_420c90();
	sub_424700();
	sub_45d970();
	sub_455a10();
	sub_4561a0();
	sub_43f8a0();
	sub_404880();
	sub_41b780();
	sub_44b290();
	g_50d2d0 = 0;
	g_50d2d4 = 0;
	g_4734d4 = 0;
	g_471de0 = 0;
	g_50d31c = g_50d2a8 == 1 ? g_50d2b4 : g_50d2b0;
	g_50d314 = g_50d31c;
	g_50d318 = g_50d2b0;
	if ( g_473580->field_6D == 4 ) {
		sub_45bb80();
	}
	sub_401000();
	if ( g_50d2ac ) {
		g_50d2b4 = 2;
	}
	if ( g_473580->field_6D == 4 && !g_46e658 ) {
		sub_4529a0();
	} else {
		sub_40e860();
	}
	sub_40cff0();
	sub_446ac0();
	sub_456450();
	if ( g_50d2cc ) {
		sub_458480( g_50d2b8 );
		sub_4043a0();
		sub_414c20();
	}
	sub_429010( g_50d2b8 );
	sub_45f340( g_50d2b8 );
	sub_424d80();
	if ( g_50d2ac ) {
		sub_41db70();
	}
	g_5200c4 = 1;
	g_50d312 = 0;
	g_50d2e0 = 0;
	g_50d2e8 = 0;
	g_50d2ec = 0;
	g_50d2f0 = 0;
	sub_429300( g_50d2b8 );
	sub_42b260( g_50d2b8 );
	sub_41f1e0();
	g_50d2d0 = 0;
	g_471dd8 = 0;
}

/* Returns to the menus after a race and picks the screen that comes next. */
void sub_447b00( void ) {
	g_5930e0 = 0x52;
	sub_413840();
	g_4734d8 = 640;
	g_4734dc = 480;
	g_4734e0 = 320;
	g_4734e4 = 240;
	g_4734e8 = 0x200;
	sub_448f80( 320, 240 );
	sub_448f90( 0x200 );
	if ( g_4734c8 ) {
		sub_442340( 0, 0, 0 );
	} else {
		g_590e24 = 0;
	}
	if ( g_473580->field_6D == 4 ) {
		g_4734f0 = MODE_MENU;
		sub_41e280();
		sub_408020( 4 );
		g_471ddc = 6;
		return;
	}
	switch ( sub_4156c0() ) {
	case 1:
		if ( g_50d2a0 ) {
			g_4734f0 = MODE_FRONTEND;
			sub_433ca0( 1 );
		} else if ( sub_433ca0( 1 ) ) {
			sub_439e50();
			g_471ddc = 0;
			g_4734f0 = MODE_MENU;
		} else {
			g_4734f0 = MODE_MENU;
			g_471ddc = 1;
			sub_434ac0();
		}
		break;
	case 2:
		g_4734f0 = MODE_MENU;
		g_471ddc = 3;
		sub_434ac0();
		break;
	case 3:
		g_4734f0 = MODE_MENU;
		g_471ddc = 4;
		sub_434ac0();
		break;
	}
}

/* Runs one frame of the game: changes mode if asked to, else runs the current mode. */
int sub_447c50( void ) {
	g_471dec = g_4734ec;
	if ( g_4734f0 != g_4734ec ) {
		g_4734ec = g_4734f0;
		switch ( g_4734ec ) {
		case MODE_FRONTEND:
			g_46cdf0 = 0;
			g_520080 = 0;
			sub_447400();
			sub_447470();
			g_471de4 = 0;
			return 122;
		case MODE_MENU:
			g_46cdf0 = 0;
			g_520080 = 1;
			if ( g_471dec == MODE_FRONTEND ) {
				sub_45ee90();
				sub_447600();
				if ( g_473580->field_6D == 4 ) {
					g_471ddc = 5;
					g_46e658 = g_473580->field_89;
					sub_404e50( 1 );
					return 122;
				}
				g_471ddc = 0;
				sub_433ca0( 1 );
				sub_439e50();
				return 122;
			}
			sub_447b00();
			return 122;
		case MODE_RACE:
			g_46cdf0 = 1;
			sub_45ee90();
			sub_447830();
			if ( g_473580->field_6D == 4 ) {
				sub_408020( 3 );
			}
			g_520080 = 1;
			return g_4734cc ? 234 : 230;
		}
	}

	switch ( g_4734f0 ) {
	case MODE_FRONTEND:
		sub_447ef0();
		if ( g_4734f0 == MODE_FRONTEND_EXIT ) {
			g_4734f0 = MODE_FRONTEND;
			return 2;
		}
		return 1;
	case MODE_MENU:
		sub_4480a0();
		if ( g_58f868 ) {
			g_58f868 = 0;
			return 2;
		}
		return 1;
	case MODE_RACE:
		sub_4484d0();
		if ( g_50d2d0 ) {
			if ( g_473580->field_6D == 4 && !g_46e658 ) {
				g_592df4 = 10000;
			}
			if ( g_4734c8 ) {
				sub_442340( 0, 0, 0 );
			} else {
				g_590e24 = 0;
			}
			sub_444110();
			sub_45f020();
			sub_45cce0();
			sub_45f170();
			sub_429a80();
			sub_420c50();
			sub_41c800();
			sub_41d010();
			sub_40d260();
			if ( g_50d2ac && g_50d2d4 ) {
				sub_41dda0();
			}
			g_4734f0 = MODE_MENU;
			sub_420c90();
			sub_448910();
			g_50d624 = 0;
			sub_442a20();
			if ( g_473580->field_6D == 4 && g_50d2d4 ) {
				g_4734ec = MODE_FRONTEND;
			} else {
				g_471ddc = 2;
				sub_408020( 4 );
				return g_4734cc ? 40 : 36;
			}
		}
		return 1;
	default:
		return 1;
	}
}

/* Runs one frame of the front end. */
void sub_447ef0( void ) {
	int				x;
	int				y;
	unsigned char	*image;
	unsigned char	*screen;

	sub_43c6d0();
	g_471de0 = 1;
	switch ( g_471de4 ) {
	case 0:
		sub_450fd0( 0 );
		g_520080 = 0;
		g_46cd74 = 1000;
		sub_450230();
		g_471de8 = sub_43ae00();
		if ( g_471de8 == -1 ) {
			g_471de8 = sub_43ae00();
		}
		sub_43c520( 0 );
		if ( g_471de8 != -1 ) {
			g_471de4 = 1;
			sub_44fe00( g_471de8 );
			if ( !g_4734c8 ) {
				/* keep a copy of the screen, with its colours remapped */
				image = g_544860[0];
				screen = g_59d274;
				for ( y = 0; y < 480; y++ ) {
					memcpy( image, screen, 640 );
					for ( x = 0; x < 640; x++ ) {
						image[x] = g_59e230[image[x]];
					}
					image += 640;
					screen += g_8b6c24;
				}
			} else {
				sub_43c780( g_544860[0] );
			}
		}
		break;
	case 1:
		if ( g_471de8 == 79 && g_517690 == 3 ) {
			sub_450fd0( g_473580->field_6C == 9 );
		} else {
			sub_450fd0( 0 );
		}
		g_520080 = 1;
		if ( !g_4734c8 ) {
			image = g_544860[0];
			screen = g_59d274;
			for ( y = 0; y < 480; y++ ) {
				memcpy( screen, image, 640 );
				image += 640;
				screen += g_8b6c24;
			}
		} else {
			sub_43c7e0( g_544860[0] );
		}
		if ( sub_44fed0( g_471de4 ) ) {
			sub_44fef0( g_471de8 );
			sub_43bcc0( g_471de8 );
			g_471de4 = 0;
		}
		g_46cd74 = 1000;
		sub_43c520( 0 );
		break;
	}
}

/* Runs one frame of the menus. */
void sub_4480a0( void ) {
	sub_43c6d0();
	g_471de0 = 1;
	sub_442a20();
	switch ( g_471ddc ) {
	case 0:
		if ( g_473580->field_6D == 4 && !g_46e658 ) {
			g_592df4 = 10000;
		}
		sub_450fd0( 0 );
		if ( sub_43a2d0() ) {
			if ( sub_43a2f0() ) {
				if ( g_473580->field_6D == 4 ) {
					if ( g_46e658 ) {
						sub_4233d0( g_50d2b8 );
					} else {
						if ( sub_4236d0() == -1 ) {
							sub_404d40( 0 );
							g_471ddc = 5;
							g_46cd74 = 1000;
							sub_43c520( 0 );
							return;
						}
						g_592df4 = 5000;
					}
				} else {
					if ( g_50d2b8 > 40 && g_50d2b8 < 50 ) {
						sub_413710( g_50d2b8 - 41 );
					}
					sub_4135d0( g_50d2b8 );
				}
				g_471ddc = 10;
			}
			if ( g_50d2a0 ) {
				g_4734f0 = MODE_FRONTEND;
			} else {
				g_471ddc = 1;
				sub_434ac0();
				sub_423000( 500 );
				sub_408020( 2 );
			}
		}
		g_46cd74 = 1000;
		sub_43c520( 0 );
		break;
	case 1:
		sub_450fd0( g_473580->field_6C == 9 );
		if ( sub_437340() ) {
			sub_4390b0();
			g_471ddc = 0;
			g_4734f0 = MODE_RACE;
			g_46cdf0 = 1;
			return;
		}
		g_46cd74 = 1000;
		sub_43c520( 0 );
		break;
	case 2:
		sub_450fd0( 0 );
		if ( sub_4164a0() ) {
			sub_41b320();
			if ( g_50d2a0 ) {
				g_4734f0 = MODE_FRONTEND;
			} else {
				g_471ddc = 0;
				if ( sub_433ca0( 1 ) ) {
					sub_439e50();
					g_58f868 = 1;
				} else {
					memcpy( g_4f7310, g_519b78, sizeof( g_4f7310 ) );
					g_471ddc = 1;
					sub_434ac0();
				}
			}
		}
		g_46cd74 = 1000;
		sub_43c520( 0 );
		break;
	case 3:
		sub_450fd0( 0 );
		if ( sub_437340() ) {
			sub_4390b0();
			sub_416430();
			g_471ddc = 2;
		}
		g_46cd74 = 1000;
		sub_43c520( 0 );
		break;
	case 4:
		sub_450fd0( 0 );
		if ( sub_437340() ) {
			sub_4390b0();
			sub_416480();
			g_471ddc = 2;
		}
		g_46cd74 = 1000;
		sub_43c520( 0 );
		break;
	case 5:
		if ( g_46e658 || !g_592b08 ) {
			sub_450fd0( 0 );
		}
		if ( sub_407920() ) {
			g_471dd8 = g_58f864;
			sub_407930();
			if ( g_50d2a0 ) {
				if ( g_592df0 ) {
					sub_404d40( 0 );
				} else {
					sub_404d40( 1 );
				}
			} else {
				sub_408020( 1 );
				if ( !g_46e658 ) {
					g_473580->field_72 = -1;
					g_471ddc = 7;
				} else {
					g_471ddc = 0;
					sub_433ca0( 1 );
					sub_439e50();
					g_58f868 = 1;
				}
			}
		}
		g_46cd74 = 1000;
		sub_43c520( 0 );
		break;
	case 6:
		sub_450fd0( 0 );
		if ( sub_41ee90() ) {
			sub_41f160();
			if ( g_50d2a0 ) {
				g_471ddc = 5;
				sub_404e50( 0 );
			} else {
				sub_408020( 1 );
				if ( !g_46e658 ) {
					g_473580->field_72 = -1;
					g_471ddc = 7;
				} else {
					g_471ddc = 0;
					sub_433ca0( 1 );
					sub_439e50();
					g_58f868 = 1;
				}
			}
		}
		g_46cd74 = 1000;
		sub_43c520( 0 );
		break;
	case 7:
		/* wait until the host has chosen a track */
		if ( g_473580->field_72 != -1 ) {
			g_471ddc = 0;
			sub_433ca0( 1 );
			sub_439e50();
			g_58f868 = 1;
		}
		break;
	}
}

/* NON-MATCHING: one load (offsetX of the received view) is scheduled five instructions late */
/* Runs the race for as many ticks as the clock asks for, then draws it. */
void sub_4484d0( void ) {
	int		i;
	int		ticks;
	Matrix	view;
	Camera	*camera;

	camera = &g_50d1c4;
	if ( !g_471dd8 ) {
		g_471dd8 = g_58f864;
		g_471df0 = g_58f860 = 2;
	} else {
		ticks = ( g_58f864 - g_471dd8 ) / 20 - g_58f860;
		if ( ticks > 0 ) {
			if ( ticks == 1 ) {
				g_58f860 += 3;
				g_471df0 = 3;
			} else {
				g_58f860 += 4;
				g_471df0 = 4;
				if ( ticks > 2 ) {
					g_471dd8 = 0;
				}
			}
		} else {
			g_58f860 += 2;
			g_471df0 = 2;
		}
	}

	if ( g_473580->field_6D == 4 && !g_46e658 ) {
		sub_45bba0();
		if ( !g_4cd980 ) {
			return;
		}
		g_471de0 = 1;
		g_544858 = 1;
		for ( i = 0; i < g_471df0; i++ ) {
			sub_453460();
			sub_4247e0();
			sub_44b2f0();
			if ( g_50d454 ) {
				sub_41ccc0();
			}
			g_544858 = 0;
		}
		if ( !g_473580->field_6E ) {
			g_50d288 = g_592638.view;
			camera->viewPos = g_50d288.pos;
			g_50d3a8 = g_592638.offsetX;
			g_50d3aa = g_592638.offsetY;
		} else {
			if ( g_543ad0[g_592df8].flags & 0x4000 ) {
				sub_45f420();
			} else {
				for ( i = 0; i < g_471df0; i++ ) {
					sub_454360( camera );
					sub_457b00( camera );
				}
			}
			if ( g_543ad0[g_592df8].field_2E == 11 ) {
				/* i is a tick count here, not a car: a bug in the original */
				camera->offset.z = g_543ad0[i].field_32;
			}
			sub_4575b0( camera );
			sub_4576c0( camera, &g_50d288 );
		}
	} else {
		sub_43a390();
		sub_448ad0();
		if ( !g_50d2e0 ) {
			if ( g_4734d4 && !g_50d2f4 ) {
				g_50d2e0 = 1;
			}
			g_544858 = 1;
			for ( i = 0; i < g_471df0; i++ ) {
				sub_4560f0();
				sub_40f040();
				sub_411140();
				sub_45d9f0();
				sub_4247e0();
				sub_44b2f0();
				if ( g_50d454 ) {
					sub_41ccc0();
				}
				sub_4102e0( camera );
				sub_457b00( camera );
				sub_420000();
				g_544858 = 0;
			}
		} else {
			sub_448b30();
		}
		sub_4575b0( camera );
		sub_4576c0( camera, &g_50d288 );
	}

	if ( g_50d2d0 == 1 ) {
		sub_40af40();
		return;
	}
	if ( !g_471de0 ) {
		return;
	}
	if ( g_4734cc ) {
		g_4734e8 = 0x200;
	}
	sub_4495b0( &g_50d288.angle, &view );
	sub_4494f0( &view, &g_50d288.pos );
	if ( g_50d3a8 || g_50d3aa ) {
		view.t[0] += g_50d3a8;
		view.t[1] += g_50d3aa;
	}
	sub_45f320();
	if ( g_473580->field_6D == 4 && !g_46e658 ) {
		sub_453ef0( &view );
	} else {
		sub_40d610( &view );
	}
	sub_44b060();
	sub_442a20();
	if ( g_4734cc ) {
		sub_448f90( 0x100 );
		g_4734e8 = 0x100;
	}
	if ( g_4734c8 ) {
		sub_442a50();
	}
	sub_456120( &view );
	if ( g_4734cc ) {
		sub_448f90( 0x200 );
		g_4734e8 = 0x200;
	}
	sub_41ce70( &view );
	sub_43fa70( &view );
	sub_41c690( &view );
	if ( g_4734c8 ) {
		sub_442aa0();
	}
	sub_404bf0( &view );
	g_46cd74 = 1000;
	sub_408a30( &view );
	sub_4429f0( 500 );
	g_46cd74 = 0;
}

/* Redraws the screen from outside the mode code. */
void sub_4488f0( void ) {
	if ( g_4734f0 != MODE_RACE ) {
		sub_43c520( 1 );
	} else {
		sub_41fbf0();
		sub_420db0();
	}
}

/* Copies each player's result from the race into the game state. */
void sub_448910( void ) {
	Player	*player;
	int		count;
	int		i;

	count = g_50d2ac ? 1 : g_50d2b4;
	for ( i = 0; i < count; i++ ) {
		player = &g_522b60[i];
		if ( g_473580->field_6B == 1 ) {
			g_473580->field_29A8[i].field_0 = player->field_274;
		} else {
			g_473580->field_29A8[i].field_4 = player->field_274;
		}
		g_473580->field_29A8[i].field_8 = player->field_278;
	}
}

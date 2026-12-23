#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include "files.h"
#include "raceflow.h"

/* steps a 16-frame animation counter */
/* NON-MATCHING: original increments in memory (matches only with /O1) */
void sub_414c80(void)
{
	g_519b9c++;
	if (g_519b9c >= 16)
		g_519b9c = 0;
}

int sub_414ca0(void)
{
	return g_519b9c < 12;
}

/* saves the sound settings (guess) and sets the race's own */
/* NON-MATCHING: compiler block-copies the word loop */
void sub_414cc0(void)
{
	int i;

	for (i = 0; i < 9; i++)
		g_519ba0.values[i] = g_50d5ac[i];
	g_519ba0.first[0] = g_50d594[0].x;
	g_519ba0.first[1] = g_50d594[1].x;
	g_519ba0.first[2] = g_50d594[2].x;
	g_519ba0.second[0] = g_50d594[0].y;
	g_519ba0.second[1] = g_50d594[1].y;
	g_519ba0.second[2] = g_50d594[2].y;
	g_519ba0.other[0] = g_50d5be;
	g_519ba0.other[1] = g_50d5c2;
	sub_427c60(2500, 2500, 2500);
	sub_427c80(2500, 2500, 2500);
	sub_427ca0(2500, 2500, 2500);
	sub_427cc0(100, 100, 100);
	g_50d594[0].x = -1;
	g_50d594[0].y = -1;
}

/* plays a sound at the left of the screen */
/* NON-MATCHING: vector stores ordered differently */
void __fastcall sub_414d90(int sound)
{
	SVector position;
	SVector velocity;

	position.x = -512;
	velocity.x = 0;
	velocity.y = 0;
	velocity.z = 0;
	velocity.pad = 0;
	position.y = 0;
	position.z = 0;
	position.pad = 0;
	sub_41c380(sound, &velocity, &position, 0, 0, 1);
}

/* puts the saved settings back */
/* NON-MATCHING: compiler block-copies the word loop */
void sub_414de0(void)
{
	int i;

	for (i = 0; i < 9; i++)
		g_50d5ac[i] = g_519ba0.values[i];
	g_50d594[0].x = g_519ba0.first[0];
	g_50d594[1].x = g_519ba0.first[1];
	g_50d594[2].x = g_519ba0.first[2];
	g_50d594[0].y = g_519ba0.second[0];
	g_50d594[1].y = g_519ba0.second[1];
	g_50d594[2].y = g_519ba0.second[2];
	g_50d5be = g_519ba0.other[0];
	g_50d5c2 = g_519ba0.other[1];
}

/* says whether the result was good, and which place it was */
/* NON-MATCHING: loop compare operands reversed */
int __fastcall sub_414e60(long *place)
{
	int i;
	int time;

	for (i = 0; g_50d2b4 > i; i++) {
		if (!g_473580->entries[i].place) {
			*place = g_473580->entries[i].rank - 1;
			break;
		}
	}
	switch (g_473580->mode) {
	case 1:
		return *place == 0;
	case 2:
		time = sub_43cc70();
		*place = 0;
		if (g_473580->field_6B == 1)
			return g_473580->entries[0].best < time;
		return g_473580->entries[0].time < time;
	default:
		if (sub_45c840(g_473580->field_2974) - g_473580->field_2975 == 1)
			return *place == 0;
		return *place < 2;
	}
}

void sub_414f50(void)
{
	if (g_51b614)
		g_51b614 = 0;
}

/* sets up the screen graphics once */
void sub_414f70(void)
{
	if (!g_51b614) {
		if (!g_50d2f4)
			sub_414fa0();
		sub_415040();
		g_51b614 = 1;
	}
}

/* picks g_46da48 from the game mode */
void sub_414fa0(void)
{
	if (g_473580->field_6D == 4) {
		g_46da48 = 1;
		return;
	}
	switch (g_473580->mode) {
	case 0:
	case 5:
	case 6:
	case 9:
	case 10:
		g_46da48 = 1;
		break;
	case 1:
	case 8:
		g_46da48 = 4;
		break;
	case 2:
	case 3:
	case 4:
		g_46da48 = 13;
		break;
	case 7:
		g_46da48 = 7;
		break;
	case 11:
		g_46da48 = 10;
		break;
	}
}

/* builds the textures of the screen shown between races and loads its palette */
/* NON-MATCHING: registers of the palette copy */
void sub_415040(void)
{
	unsigned char *src;
	unsigned char *dst;
	int mode;
	int i;

	if (g_473580->field_74)
		g_473580->field_74 = 0;
	sub_40cb80(&g_5930e4.imagePos[g_5930e4.frameMakers[0]], &g_517664, g_474000, 4);
	sub_40cb80(&g_5930e4.imagePos[g_5930e4.frameMakers[1]], &g_517650, g_474100, 1);
	sub_40cb80(&g_5930e4.imagePos[g_5930e4.frameMakers[2]], &g_51763c, g_474188, 4);
	sub_4323e0(&g_5930e4.imagePos[g_5930e4.frameMakers[3]]);
	g_51768c = &g_5930e4.imagePos[g_5930e4.frameMakers[4]];
	sub_40cb80(&g_5930e4.imagePos[g_5930e4.frameMakers[5]], &g_517678, g_474210, 4);
	if (g_473580->field_6D != 4) {
		mode = g_50d2f4 ? 0 : g_473580->mode + 1;
		g_519c4c = &g_5930e4.imagePos[g_5930e4.frameMakers[7] + mode];
		src = g_5930e4.bpal[mode];
		dst = g_5930e4.palette + 0x3d4;
		for (i = 0; i < 40; i++)
			*dst++ = *src++ >> 1;
	} else {
		g_519c4c = &g_5930e4.imagePos[g_5930e4.frameMakers[22] + 328];
		src = g_5930e4.bpal[13];
		dst = g_5930e4.palette + 0x3d4;
		for (i = 0; i < 40; i++)
			*dst++ = *src++ >> 1;
	}
}

/* resets the scene's camera */
/* NON-MATCHING: argument setup scheduled differently */
void __fastcall sub_4151b0(int unused)
{
	SVector rotation;
	Vector translation;

	rotation.x = 0;
	translation.x = 0;
	rotation.y = 0;
	rotation.z = 0;
	rotation.pad = 0;
	translation.y = 0;
	translation.z = 0;
	sub_43c700(160, 120);
	sub_448f80(g_4734d8 / 2, g_4734dc / 2);
	sub_4495b0(&rotation, &g_519b78);
	sub_4494f0(&g_519b78, &translation);
}

/* tiles the background over the 320x240 screen */
/* NON-MATCHING: two registers swapped */
void __fastcall sub_415230(ImagePos *info, int unused)
{
	short y;
	short x;

	for (y = -120; y < 120; y += info->height) {
		for (x = -160; x < 160; x += info->width)
			sub_43c1b0(info, 255, x, y);
	}
}

/* shows the title of the current game mode */
/* NON-MATCHING: one instruction pair ordered differently */
void __fastcall sub_415280(int a, int b)
{
	int text;

	if (g_50d2f4) {
		sub_455190(a, 39, b);
		return;
	}
	switch (g_473580->mode) {
	case 0:
		text = 17;
		break;
	case 1:
		text = 18;
		break;
	case 2:
		text = 23;
		break;
	case 3:
		text = 24;
		break;
	case 4:
		text = 25;
		break;
	case 5:
		text = 21;
		break;
	case 6:
		text = 22;
		break;
	case 7:
		text = 19;
		break;
	case 8:
		text = 20;
		break;
	case 9:
		switch (g_473580->playerCount) {
		case 4:
			text = 26;
			break;
		case 6:
			text = 27;
			break;
		case 8:
			text = 28;
			break;
		}
		break;
	case 10:
		text = 29;
		break;
	case 11:
		text = 30;
		break;
	default:
		text = 22;
		break;
	}
	sub_455190(a, text, b);
}

void sub_415400(void)
{
	sub_41d070(50, 0, 0, 100, 0);
}

void sub_415420(void)
{
	sub_41d070(51, 0, 0, 100, 0);
}

void sub_415440(void)
{
	sub_41d070(52, 0, 0, 100, 0);
}

void sub_415460(void)
{
	sub_41d070(53, 0, 0, 100, 0);
}

/* moves the winner of a knockout match on and picks the next match */
/* NON-MATCHING: address computation in the bye loops */
void sub_415480(void)
{
	switch (g_473580->round) {
	case 0:
		g_473580->semifinalists[g_473580->match] = g_473580->entries[0].racer;
		g_473580->match++;
		while (g_473580->match < 4 && g_473580->entrants[g_473580->match * 2] == 0x80) {
			g_473580->semifinalists[g_473580->match] = g_473580->entrants[g_473580->match * 2 + 1];
			g_473580->match++;
		}
		if (g_473580->match == 4) {
			g_473580->match = 0;
			g_473580->round = 1;
		}
		break;
	case 1:
		g_473580->finalists[g_473580->match] = g_473580->entries[0].racer;
		g_473580->match++;
		while (g_473580->match < 2 && g_473580->semifinalists[g_473580->match * 2] == 0x80) {
			g_473580->finalists[g_473580->match] = g_473580->semifinalists[g_473580->match * 2 + 1];
			g_473580->match++;
		}
		if (g_473580->match == 2) {
			g_473580->match = 0;
			g_473580->round = 2;
		}
		break;
	case 2:
		g_473580->champion = g_473580->entries[0].racer;
		g_473580->match = 0;
		g_473580->round = 3;
		break;
	}
}

void __fastcall sub_415630(long sound)
{
	g_519b70 = sound;
}

/* starts the queued music if it changed */
/* NON-MATCHING: registers of the reload */
void sub_415640(void)
{
	long sound = g_519b70;

	if (sound != g_519b6c) {
		g_519b6c = sound;
		if (sound)
			sub_45eed0(sound, 1);
	}
}

/* plays something now and restarts the music after a delay (guess) */
void __fastcall sub_415670(long sound, int delay)
{
	g_519b74 = delay;
	if (sound)
		sub_45eed0(sound, 0);
}

/* NON-MATCHING: registers of the reload */
void sub_415690(void)
{
	if (g_519b74 > 0) {
		if (--g_519b74 == 0 && g_519b6c)
			sub_45eed0(g_519b6c, 1);
	}
}

/* decides what follows a finished race */
/* NON-MATCHING: block layout differs */
int sub_4156c0(void)
{
	int i;

	if (g_50d2f4) {
		if (g_50d2a0) {
			g_473580->field_64 = -1;
			return 1;
		}
		g_51b610 = -1;
		g_473580->field_64++;
		if (g_473580->field_64 >= 5)
			g_50d2a0 = 1;
		return 1;
	}
	if (g_473580->mode == 10)
		return 1;
	if (g_50d2a0 && g_473580->mode == 7)
		return 1;
	if (g_50d2a0 && g_50d2ac && g_473580->field_6D == 1 && g_473580->match > 0) {
		g_473580->entries[0].time = TIME_NONE;
		g_473580->entries[0].best = g_473580->entries[0].time;
		g_50d2a0 = 0;
	}
	sub_458410();
	sub_414f70();
	sub_4151b0(0);
	switch (g_473580->mode) {
	case 3:
	case 4:
	case 11:
		g_473580->field_29A3 = g_473580->field_6D != 0;
		if (!g_473580->field_6D)
			break;
		if (g_473580->playerCount - g_473580->match == 1) {
			g_4f7310 = g_519b78;
			return 2;
		}
		if (g_50d2a0) {
			sub_458210(&g_51b5e7, 0, 12, 0, 0, 48, 1);
			sub_4557c0(5, 3);
			g_473580->field_29A3 = 0;
			for (i = 0; i < g_473580->playerCount; i++) {
				g_473580->entries[i].time = TIME_NONE;
				g_473580->entries[i].best = g_473580->entries[i].time;
				g_473580->entries[i].racer = g_473580->startRacers[i];
			}
			return sub_415980();
		}
		g_4f7310 = g_519b78;
		return 1;
	case 8:
		g_4f7310 = g_519b78;
		sub_43caa0();
		sub_415480();
		sub_43cb00();
		return g_473580->round == 3 ? 3 : 1;
	}
	sub_458210(&g_51b5e7, 0, 12, 0, 0, 48, 1);
	sub_4557c0(5, 3);
	return sub_415980();
}

/* sets up the results screen */
/* NON-MATCHING: store scheduling */
int sub_415980(void)
{
	sub_414cc0();
	if (g_50d2f8) {
		sub_41b780();
		sub_4085f0();
	}
	if (!g_50d2a0)
		sub_415af0(1);
	g_51b608 = 0;
	g_51b60d = 0;
	g_51b5d8 = 0;
	g_51b60a = 1;
	g_519b9c = 0;
	g_51a663 = 0;
	g_51a664 = 0;
	g_51a660 = -1;
	g_51b60e = g_50d2a0 ? 11 : 3;
	sub_415a60(1);
	sub_458210(&g_51b5e5, 2, 12, 0, -320, 0, 1);
	sub_458210(&g_51b5e6, 2, 12, 0, 320, 0, 1);
	sub_41b780();
	sub_416100();
	sub_415ef0();
	sub_45b890(&g_51af90);
	return 0;
}

void __fastcall sub_415a60(int state)
{
	g_51a1e4 = 50;
	g_51a210 = state;
	sub_415aa0(state);
	if (g_51b60d == 3 && g_51a660 >= 0)
		g_51a1e4 = -1;
}

/* picks the announcer's face (guess) */
void __fastcall sub_415aa0(int state)
{
	switch (state) {
	case 0:
		g_51a1e4 = -1;
		break;
	case 1:
		g_51a1cc = 7;
		break;
	case 3:
		g_51a1cc = 15;
		break;
	case 4:
		g_51a1cc = 24;
		break;
	}
}

/* updates the drivers' records and awards points */
/* NON-MATCHING: duplicate switch arms not merged */
void __fastcall sub_415af0(int advance)
{
	long place;
	Racer *racer;
	int i;

	if (g_50d2f8) {
		sub_43cba0();
		g_473580->field_2986 = g_473580->entries[0].racer >> 1;
	} else {
		switch (g_473580->mode) {
		case 0:
		case 1:
			racer = &g_473580->racers[g_473580->field_2977];
			sub_43caa0();
			if (sub_414e60(&place))
				sub_45ca40(racer, g_473580->field_2974, g_473580->field_2975, place);
			break;
		case 2:
		case 3:
		case 4:
			g_50d2b4 = g_473580->playerCount;
			sub_43c9e0();
			if (advance) {
				for (i = 0; i < g_50d2b4; i++)
					g_473580->entries[i].rank = i + 1;
			}
			if (g_473580->mode == 2) {
				racer = &g_473580->racers[g_473580->field_2977];
				if (sub_414e60(&place))
					sub_45ca40(racer, g_473580->field_2974, g_473580->field_2975, place);
			}
			break;
		case 5:
		case 6:
		case 7:
			sub_43caa0();
			break;
		case 9:
			sub_43caa0();
			break;
		case 11:
			g_50d2b4 = g_473580->playerCount;
			sub_43c9e0();
			if (advance) {
				for (i = 0; i < g_50d2b4; i++)
					g_473580->entries[i].rank = i + 1;
			}
			if (g_473580->mode == 2) {
				racer = &g_473580->racers[g_473580->field_2977];
				if (sub_414e60(&place))
					sub_45ca40(racer, g_473580->field_2974, g_473580->field_2975, place);
			}
			break;
		}
	}
	if (!advance)
		return;
	if (!g_50d2f8) {
		if (!g_473580->field_6D && g_50d2ac
				? sub_43cc70() > (g_473580->field_6B == 1 ? g_473580->entries[0].best : g_473580->entries[0].time)
				: g_473580->playerCount > g_473580->entries[0].place)
			g_473580->racers[g_473580->entries[0].racer].wins++;
		for (i = 0; i < g_50d2b4; i++) {
			if (g_473580->playerCount > g_473580->entries[i].place)
				g_473580->racers[g_473580->entries[i].racer].races++;
		}
	}
	memset(g_51a214, 0, sizeof(g_51a214));
	if (g_50d2f8) {
		if (g_473580->mode == 6) {
			g_51a214[0] = 1;
			return;
		}
		for (i = 0; i < g_50d2b4 / 2; i++)
			g_51a214[i] = sub_415e80(i);
	} else {
		switch (g_473580->mode) {
		case 3:
		case 5:
			for (i = 0; i < g_473580->playerCount; i++)
				g_51a214[i] = sub_415e10(i);
			break;
		default:
			g_51a214[0] = 1;
			break;
		}
	}
}

/* championship points of a standings line */
int __fastcall sub_415e10(int entry)
{
	int rank = g_473580->entries[entry].rank;
	int points = 0;

	switch (g_473580->playerCount) {
	default:
		switch (rank) {
		case 1:
			points = 30;
			break;
		case 2:
			points = 20;
			break;
		case 3:
			points = 10;
			break;
		}
		break;
	case 2:
		if (rank == 1)
			points = 30;
			break;
		break;
	case 3:
		switch (rank) {
		case 1:
			points = 30;
			break;
		case 2:
			points = 15;
			break;
		}
		break;
	}
	return points;
}

/* championship points of a team */
int __fastcall sub_415e80(int team)
{
	int rank = g_473580->entries[team * 2].rank;
	int points = 0;

	switch (g_473580->playerCount) {
	default:
		switch (rank) {
		case 1:
			points = 30;
			break;
		case 2:
			points = 20;
			break;
		case 3:
			points = 10;
			break;
		}
		break;
	case 4:
		if (rank == 1)
			points = 30;
			break;
		break;
	case 6:
		switch (rank) {
		case 1:
			points = 30;
			break;
		case 2:
			points = 15;
			break;
		}
		break;
	}
	return points;
}

/* works out the announcer's reaction without changing the standings */
/* NON-MATCHING: register allocation */
void sub_415ef0(void)
{
	Entry *saved;
	long best;
	long time;
	int face;

	saved = (Entry *)malloc(sizeof(g_473580->entries));
	memcpy(saved, g_473580->entries, sizeof(g_473580->entries));
	if (g_50d2f8) {
		g_51a1cc = 3;
	} else {
		switch (g_51b60e) {
		case 3:
			sub_415af0(0);
			if (!g_473580->field_6D && g_50d2ac && !sub_416030(&best, &time))
				sub_415aa0(3);
			else
				sub_415aa0(1);
			break;
		case 5:
			sub_4160b0();
			sub_415aa0(1);
			break;
		case 7:
			sub_43cad0();
			sub_415aa0(3);
			break;
		case 8:
			sub_43cb00();
			sub_415aa0(3);
			break;
		case 9:
			if (g_473580->mode >= 0 && g_473580->mode <= 2)
				sub_43cb00();
			sub_415aa0(1);
			break;
		}
	}
	face = sub_409870(0);
	memcpy(g_473580->entries, saved, sizeof(g_473580->entries));
	free(saved);
	g_51b5dc = &g_51a1c4[g_51a1cc + face];
	g_51a1ce = 1;
}

/* says whether the race just run beat the best time */
int __fastcall sub_416030(long *best, long *time)
{
	*time = sub_43cc70();
	switch (g_473580->mode) {
	case 2:
		*best = g_473580->field_6B == 1 ? g_473580->entries[0].best : g_473580->entries[0].time;
		break;
	case 11:
		*best = g_473580->field_6B == 1 ? g_473580->entries[0].best : g_473580->entries[0].time;
		break;
	default:
		*best = g_473580->field_6B == 1 ? g_473580->entries[0].best : g_473580->entries[0].time;
		break;
	}
	return *time > *best;
}

void sub_4160b0(void)
{
	if (g_50d2f8) {
		sub_43cb30();
		return;
	}
	switch (g_473580->mode) {
	case 3:
	case 5:
	case 9:
		sub_43ca70();
		break;
	case 4:
	case 6:
		sub_43ca40();
		break;
	}
}

/* lays out the results screen's text */
/* NON-MATCHING: duplicate switch arms not merged */
void sub_416100(void)
{
	g_51a1c4 = &g_5930e4.imagePos[g_5930e4.frameMakers[21]];
	switch (g_473580->mode) {
	case 1:
		sub_416350();
		break;
	case 2:
	case 3:
	case 4:
		if (!g_473580->field_6D)
			sub_4163b0();
		else
			sub_4162e0();
		break;
	case 7:
		sub_4162e0();
		break;
	case 8:
		break;
	case 11:
		if (!g_473580->field_6D)
			sub_4163b0();
		else
			sub_4162e0();
		break;
	default:
		sub_4162e0();
		break;
	}
	sub_4323f0(&g_519d0c, &g_51763c, 64, 88, 48, 24);
	sub_4323f0(&g_519d4c, &g_51763c, 120, 88, 48, 24);
	sub_40cd30(&g_519dd4, &g_517650, 1, 1, -128, 84, 128, 16);
	sub_40cd30(&g_519df8, &g_51763c, 2, 0, -160, -70, 304, 12);
	sub_40cd30(&g_519e40, &g_51763c, 1, 1, -128, 66, 128, 12);
	sub_40cd30(&g_519e1c, &g_517650, 1, 1, 16, -64, 128, 128);
	if (g_473580->mode != 7)
		sub_416240();
}

/* places the 64 markers of a ring */
/* NON-MATCHING: induction setup order */
void sub_416240(void)
{
	SVector rotation;
	SVector point;
	Matrix matrix;
	int i;

	rotation.x = 0;
	rotation.y = 0;
	rotation.z = 0;
	rotation.pad = 0;
	point.x = 0;
	point.y = 0;
	point.z = 0;
	point.pad = 0;
	for (i = 0; i < 64; i++) {
		rotation.z = i * 4096 / 64;
		point.y = (i & 1 ? 8 : -8) * 4 + 540;
		sub_4495b0(&rotation, &matrix);
		sub_449130(&point, &matrix, &g_51a234[i]);
	}
}

/* the standings columns */
/* NON-MATCHING: sprite pointer strength reduction */
void sub_4162e0(void)
{
	short y;
	int i;

	y = -48;
	for (i = 0; i < 8; i++) {
		sub_40cd30(&g_519e64[i], &g_51763c, 0, 1, 8, y, 32, 12);
		sub_40cd30(&g_519e64[i + 8], &g_51763c, 0, 1, 40, y, 64, 12);
		sub_40cd30(&g_519e64[i + 16], &g_51763c, 0, 1, 104, y, 64, 12);
		y += 14;
	}
}

void sub_416350(void)
{
	sub_40cd30(&g_519f84, &g_517650, 1, 1, 0, -32, 128, 12);
	sub_40cd30(&g_519fa8, &g_51763c, 1, 1, 0, 16, 128, 12);
	sub_40cd30(&g_51a0c8, &g_517650, 1, 1, 0, 32, 128, 16);
}

void sub_4163b0(void)
{
	sub_40cd30(&g_519f84, &g_51763c, 1, 1, 0, -48, 128, 12);
	sub_40cd30(&g_51a0a4, &g_517650, 1, 1, 0, -32, 128, 16);
	sub_40cd30(&g_519fa8, &g_51763c, 1, 1, 0, 16, 128, 12);
	sub_40cd30(&g_51a0c8, &g_517650, 1, 1, 0, 32, 128, 16);
}

/* restarts the current match with no best time */
int sub_416430(void)
{
	sub_458210(&g_51b5e7, 0, 1, 0, 48, 48, 0);
	g_473580->field_29A3 = 0;
	g_473580->field_29A4 = TIME_NONE;
	g_473580->match = 0;
	return sub_415980();
}

int sub_416480(void)
{
	sub_458210(&g_51b5e7, 0, 1, 0, 48, 48, 0);
	sub_43caa0();
	return sub_415980();
}

/* one frame of the results screen; returns 1 when it is finished */
/* NON-MATCHING: block layout differs */
int sub_4164a0(void)
{
	sub_414c80();
	sub_415230(g_519c4c, sub_458060(g_51b5e7));
	g_592e25 = sub_417590();
	switch (g_51b60d) {
	case 0:
		if (g_592e25) {
			if (g_50d2a0) {
				sub_417350(11, 1, 1);
				sub_416780();
			} else if (g_473580->mode == 8) {
				sub_417560();
				sub_416780();
			} else {
				sub_417350(3, 1, 1);
				sub_416780();
			}
		}
		break;
	case 1:
		if (!sub_458010(g_51b5e5) && !sub_458010(g_51b5e6) && g_592e25)
			g_51b60d = g_51b60e;
		break;
	case 2:
		if (!sub_458010(g_51b5e5) && !sub_458010(g_51b5e6) && g_592e25)
			sub_416780();
		break;
	}
	sub_415690();
	g_592e24 = sub_45b6c0(g_51b5d8);
	if (g_51a27d != 3)
		sub_4165e0();
	return g_51b60d == 12 && g_592e25 && !g_592e24;
}

/* runs the announcer: waits, speaks, and changes face */
/* NON-MATCHING: register allocation */
void sub_4165e0(void)
{
	short line;
	int sample;

	if (sub_45ccc0()) {
		if (sub_45ccd0())
			g_51a1c8 = &g_5930e4.imagePos[g_5930e4.frameMakers[23]];
	} else if (g_51a1e4 > 0) {
		g_51a1e4--;
	} else if (g_51a1e4 == 0 && g_51b60d != 1 && g_51b60d != 2) {
		sample = sub_4166d0(&line);
		sub_45ce60(sample * 10 + sub_409870(0));
		g_51b61c = 1;
		g_51a1e4 = -1;
	}
	if (g_51b61c && !sub_45ccc0()) {
		g_51b61c = 0;
		if (g_51a210 < 1 || g_51a210 > 2) {
			g_51a1e4 = -1;
			return;
		}
		g_51a210 = 2;
		g_51a1e4 = sub_409b00() % 75 + 75;
	}
}

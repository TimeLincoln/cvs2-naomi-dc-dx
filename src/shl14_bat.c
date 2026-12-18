/* Morrigan's bats: eight works drawn from her pictures round her, four in the fight and four in
   her entrance and win poses. Each frame of hers names a mode, and each mode moves them its way. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "effect.h"

/* a bat's own work, over the fighter's fields from obj_mtx */
typedef struct BAT_WORK {
	Uint8	unk_00 ;
	Uint8	mode ;		/* 001: the mode it moves by, her frame's pl_free */
	Sint16	x ;		/* 002: its place from hers */
	Sint16	y ;		/* 004 */
	Sint16	base_x ;	/* 006: the start of its path, from hers */
	Sint16	base_y ;	/* 008 */
	Uint16	no ;		/* 00a: its step along the path, four to a step */
	Sint16	*path ;		/* 00c: a path's steps: x, y and its priority */
	Sint8	dir ;		/* 010: set to go back along it */
	Sint8	turn ;		/* 011: set to go along it upside down, once it is high */
	Sint16	mask ;		/* 012: the steps' count, less 1 */
	Sint32	dec_x ;		/* 014: taken from its acceleration each frame */
	Sint32	dec_y ;		/* 018 */
	Sint32	*tbl ;		/* 01c: Morrigan's pictures' table */
	Sint32	pos_x ;		/* 020: its place along the path */
	Sint32	pos_y ;		/* 024 */
	Sint32	home_x ;	/* 028: the place it flies back to (in modes 11 and 13 first its slowing) */
	Sint32	home_y ;	/* 02c */
	Sint8	prio ;		/* 030: 8 drawn in front of her, 4 behind */
} BAT_WORK ;
#define BAT_WK( w )	( ( BAT_WORK * )&( w )->obj_mtx )

/* a speed up and how it slows */
typedef struct BAT_SPD {
	Sint32	spd ;
	Sint32	acc ;
} BAT_SPD ;

/* a place from hers */
typedef struct BAT_POS {
	Sint16	x ;
	Sint16	y ;
} BAT_POS ;

/* a path and where on it a bat starts */
typedef struct BAT_PATH {
	Sint32	x ;
	Sint32	y ;
	Sint16	no ;
	Sint16	unk_0a ;
	Sint16	*path ;
	Sint8	dir ;
	Sint8	unk_11 ;
	Sint16	mask ;
} BAT_PATH ;

/* a place in one of her poses, the way it faces and its priority */
typedef struct BAT_POSE {
	Sint16	x ;
	Sint16	y ;
	Sint16	turn ;
	Sint8	prio ;
	Sint8	unk_07 ;
} BAT_POSE ;

/* a place from hers and its priority */
typedef struct BAT_PLACE {
	Sint16	x ;
	Sint16	y ;
	Sint8	prio ;
	Sint8	unk_05 ;
} BAT_PLACE ;

/* a flight: its speeds, accelerations and their slowing */
typedef struct BAT_FLY {
	Sint32	spd_x ;
	Sint32	spd_y ;
	Sint32	acc_x ;
	Sint32	dec_x ;
	Sint32	acc_y ;
	Sint32	dec_y ;
} BAT_FLY ;

/* a place from hers, a speed and its priority */
typedef struct BAT_LEAVE {
	Sint16	x ;
	Sint16	y ;
	Sint32	spd_x ;
	Sint32	spd_y ;
	Sint8	prio ;
} BAT_LEAVE ;

static void pl0e_bat_main( PLAYER_WORK *ew ) ;
static void rate_add_nm( PLAYER_WORK *ew ) ;
static void rate_add_sub( PLAYER_WORK *ew, BAT_WORK *wk ) ;
static void bat_prio_set( PLAYER_WORK *ew ) ;
static void bat_000( PLAYER_WORK *ew ) ;
static void bat_100( PLAYER_WORK *ew ) ;
static void bat_100_init( PLAYER_WORK *ew ) ;
static void bat_100_move( PLAYER_WORK *ew ) ;
static void bat_200( PLAYER_WORK *ew ) ;
static void bat_200_init( PLAYER_WORK *ew ) ;
static void bat_200_move( PLAYER_WORK *ew ) ;
static void bat_300( PLAYER_WORK *ew ) ;
static void bat_300_init( PLAYER_WORK *ew ) ;
static void bat_400( PLAYER_WORK *ew ) ;
static void bat_400_init( PLAYER_WORK *ew ) ;
static void bat_400_move( PLAYER_WORK *ew ) ;
static void bat_500( PLAYER_WORK *ew ) ;
static void bat_500_init( PLAYER_WORK *ew ) ;
static void bat_500_move( PLAYER_WORK *ew ) ;
static void bat_700( PLAYER_WORK *ew ) ;
static void bat_700_init( PLAYER_WORK *ew ) ;
static void bat_700_move( PLAYER_WORK *ew ) ;
static void bat_800( PLAYER_WORK *ew ) ;
static void bat_800_init( PLAYER_WORK *ew ) ;
static void bat_800_move( PLAYER_WORK *ew ) ;
static void bat_800_die( PLAYER_WORK *ew ) ;
static void bat_900( PLAYER_WORK *ew ) ;
static void bat_900_init( PLAYER_WORK *ew ) ;
static void bat_a00( PLAYER_WORK *ew ) ;
static void bat_a00_init( PLAYER_WORK *ew ) ;
static void bat_a00_move( PLAYER_WORK *ew ) ;
static void bat_b00( PLAYER_WORK *ew ) ;
static void bat_b00_init( PLAYER_WORK *ew ) ;
static void bat_b00_move( PLAYER_WORK *ew ) ;
static void bat_b00_die( PLAYER_WORK *ew ) ;
static void bat_c00( PLAYER_WORK *ew ) ;
static void bat_c00_init( PLAYER_WORK *ew ) ;
static void bat_c00_move( PLAYER_WORK *ew ) ;
static void bat_d00( PLAYER_WORK *ew ) ;
static void bat_d00_init( PLAYER_WORK *ew ) ;
static void bat_d00_move( PLAYER_WORK *ew ) ;
static void bat_d00_die( PLAYER_WORK *ew ) ;
static void pl0e_bat_die( PLAYER_WORK *ew ) ;
static void pl0e_bat_erase( PLAYER_WORK *ew ) ;
static void bat_test_main( PLAYER_WORK *ew ) ;
static void bat_test_set( PLAYER_WORK *w, Uint8 no ) ;

/* the mode bat_test_main moves them by */
static Sint8 bat_test_mode ;
/* nothing reads or writes it */
static Uint32 unused_buf[256] ;

/* mode 1's and 9's: a speed up, by chance */

static BAT_SPD bat_spd_tbl[] = {
	{ 0x9800, 0x80 },
	{ 0xb800, 0x80 },
	{ 0xb800, 0x80 },
	{ 0x9800, 0x80 },
} ;

/* and a place round her */
static BAT_POS bat_pos_tbl[] = {
	{ -31, 1 }, { -28, 1 }, { -26, 2 }, { -22, 2 },
	{ -18, 3 }, { -14, 4 }, { -7, 4 }, { -4, 4 },
	{ 0, 4 }, { 5, 4 }, { 10, 3 }, { 14, 2 },
	{ 18, 2 }, { 20, 1 }, { 23, 1 }, { 24, 0 },
	{ 23, -1 }, { 20, -2 }, { 19, -3 }, { 15, -3 },
	{ 11, -4 }, { 6, -5 }, { 1, -5 }, { -4, -5 },
	{ -9, -5 }, { -14, -5 }, { -19, -4 }, { -23, -3 },
	{ -27, -3 }, { -29, -2 }, { -31, -1 }, { -32, 0 },
} ;

/* the paths of modes 2 and 3: each step's x, y, priority and 0 */
static Sint16 bat_path_0[] = {
	0, 2, 4, 0, 3, 2, 4, 0, 8, 2, 4, 0, 12, 1, 4, 0,
	16, 1, 4, 0, 19, 1, 4, 0, 21, 1, 4, 0, 23, 1, 4, 0,
	24, 0, 8, 0, 24, 1, 8, 0, 23, 1, 8, 0, 21, 1, 8, 0,
	18, 1, 8, 0, 15, 1, 8, 0, 10, 1, 8, 0, 6, 2, 8, 0,
	1, 2, 8, 0, -3, 2, 8, 0, -7, 2, 8, 0, -12, 1, 8, 0,
	-16, 1, 8, 0, -19, 1, 8, 0, -22, 1, 8, 0, -23, 1, 8, 0,
	-24, 0, 4, 0, -24, 1, 4, 0, -23, 1, 4, 0, -21, 1, 4, 0,
	-18, 1, 4, 0, -15, 1, 4, 0, -11, 1, 4, 0, -7, 2, 4, 0,
} ;

static Sint16 bat_path_1[] = {
	0, 2, 8, 0, 0, 2, 8, 0, 0, 2, 8, 0, 0, 2, 8, 0,
	0, 2, 8, 0, 1, 2, 8, 0, 1, 2, 8, 0, 2, 2, 8, 0,
	2, 2, 8, 0, 3, 2, 8, 0, 3, 1, 8, 0, 4, 1, 8, 0,
	4, 1, 8, 0, 4, 1, 8, 0, 5, 1, 8, 0, 5, 1, 8, 0,
	6, 1, 8, 0, 6, 1, 8, 0, 6, 1, 8, 0, 8, 1, 8, 0,
	8, 1, 8, 0, 8, 1, 8, 0, 8, 1, 8, 0, 9, 1, 8, 0,
	9, 1, 8, 0, 9, 1, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0,
	9, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0,
	10, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0,
	9, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0, 9, -1, 8, 0,
	9, -1, 8, 0, 9, -1, 8, 0, 8, -1, 8, 0, 8, -1, 8, 0,
	8, -1, 8, 0, 8, -1, 8, 0, 7, -2, 8, 0, 7, -2, 8, 0,
	7, -2, 8, 0, 6, -2, 8, 0, 6, -2, 8, 0, 5, -2, 8, 0,
	5, -2, 8, 0, 5, -2, 8, 0, 4, -2, 8, 0, 4, -3, 8, 0,
	3, -3, 8, 0, 3, -3, 8, 0, 2, -3, 8, 0, 2, -3, 8, 0,
	1, -3, 8, 0, 1, -3, 8, 0, 0, -3, 8, 0, 0, -3, 8, 0,
	0, -3, 8, 0, 0, -3, 8, 0, 0, -3, 8, 0, -1, -3, 8, 0,
	-1, -3, 8, 0, -2, -3, 8, 0, -2, -3, 8, 0, -3, -3, 8, 0,
	-3, -3, 8, 0, -4, -3, 8, 0, -4, -2, 8, 0, -5, -2, 8, 0,
	-5, -2, 8, 0, -5, -2, 8, 0, -6, -2, 8, 0, -6, -2, 8, 0,
	-7, -2, 8, 0, -7, -2, 8, 0, -7, -2, 8, 0, -8, -1, 8, 0,
	-8, -1, 8, 0, -8, -1, 8, 0, -8, -1, 8, 0, -9, -1, 8, 0,
	-9, -1, 8, 0, -9, -1, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0,
	-9, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0,
	-10, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0,
	-9, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0, -9, 1, 8, 0,
	-9, 1, 8, 0, -9, 1, 8, 0, -8, 1, 8, 0, -8, 1, 8, 0,
	-8, 1, 8, 0, -8, 1, 8, 0, -6, 1, 8, 0, -6, 1, 8, 0,
	-6, 1, 8, 0, -5, 1, 8, 0, -5, 1, 8, 0, -4, 1, 8, 0,
	-4, 1, 8, 0, -4, 1, 8, 0, -3, 1, 8, 0, -3, 2, 8, 0,
	-2, 2, 8, 0, -2, 2, 8, 0, -1, 2, 8, 0, -1, 2, 8, 0,
	0, 2, 8, 0, 0, 2, 8, 0, 0, 2, 8, 0, 0, 2, 8, 0,
} ;

static Sint16 bat_path_2[] = {
	0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0,
	0, 1, 4, 0, 0, 1, 4, 0, 1, 1, 4, 0, 1, 1, 4, 0,
	1, 1, 4, 0, 1, 1, 4, 0, 2, 1, 4, 0, 2, 1, 4, 0,
	3, 1, 4, 0, 4, 1, 4, 0, 4, 1, 4, 0, 4, 1, 4, 0,
	4, 1, 4, 0, 5, 1, 4, 0, 5, 1, 4, 0, 5, 1, 4, 0,
	5, 1, 4, 0, 6, 1, 4, 0, 6, 1, 4, 0, 6, 0, 4, 0,
	6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0,
	6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0,
	7, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0,
	6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0,
	6, 0, 4, 0, 6, 0, 4, 0, 6, -1, 4, 0, 6, -1, 4, 0,
	5, -1, 4, 0, 5, -1, 4, 0, 5, -1, 4, 0, 5, -1, 4, 0,
	4, -1, 4, 0, 4, -1, 4, 0, 4, -1, 4, 0, 4, -1, 4, 0,
	3, -1, 4, 0, 3, -2, 4, 0, 3, -2, 4, 0, 2, -2, 4, 0,
	2, -2, 4, 0, 2, -2, 4, 0, 2, -2, 4, 0, 1, -2, 4, 0,
	1, -2, 4, 0, 1, -2, 4, 0, 0, -2, 4, 0, 0, -2, 4, 0,
	0, -2, 4, 0, 0, -2, 4, 0, 0, -2, 4, 0, -1, -2, 4, 0,
	-1, -2, 4, 0, -1, -2, 4, 0, -2, -2, 4, 0, -2, -2, 4, 0,
	-2, -2, 4, 0, -2, -2, 4, 0, -3, -2, 4, 0, -3, -2, 4, 0,
	-3, -1, 4, 0, -4, -1, 4, 0, -4, -1, 4, 0, -4, -1, 4, 0,
	-4, -1, 4, 0, -5, -1, 4, 0, -5, -1, 4, 0, -5, -1, 4, 0,
	-5, -1, 4, 0, -6, -1, 4, 0, -6, -1, 4, 0, -6, 0, 4, 0,
	-6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0,
	-6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0,
	-7, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0,
	-6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0,
	-6, 0, 4, 0, -6, 0, 4, 0, -6, 1, 4, 0, -6, 1, 4, 0,
	-5, 1, 4, 0, -5, 1, 4, 0, -5, 1, 4, 0, -5, 1, 4, 0,
	-4, 1, 4, 0, -4, 1, 4, 0, -4, 1, 4, 0, -4, 1, 4, 0,
	-3, 1, 4, 0, -2, 1, 4, 0, -2, 1, 4, 0, -1, 1, 4, 0,
	-1, 1, 4, 0, -1, 1, 4, 0, -1, 1, 4, 0, 0, 1, 4, 0,
	0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0,
} ;

/* each bat's path, its place from hers and its first step */
static BAT_PATH bat_path_tbl[] = {
	{ -0x160000, 0x4d0000, 0, 0, bat_path_1, 0, 0, 0x1ff },
	{ 0x120000, 0x4a0000, 256, 0, bat_path_2, 0, 0, 0x1ff },
	{ 0, 0x400000, 0, 0, bat_path_0, 0, 0, 0x7f },
	{ 0, 0x180000, 48, 0, bat_path_0, 1, 0, 0x7f },
} ;

/* mode 4's: each bat's place, by her frame's picture */
static BAT_POSE bat_40_data[][4] = {
	{ { -28, 28, 1, 4 }, { -13, 35, 1, 4 }, { -66, 10, 0, 4 }, { -2, 8, 1, 4 } },
	{ { -13, 1, 0, 8 }, { -58, 35, 0, 4 }, { -36, 6, 0, 4 }, { 2, 33, 0, 4 } },
	{ { -15, 24, 0, 8 }, { -49, 43, 0, 4 }, { -25, 59, 0, 4 }, { -26, 35, 0, 8 } },
	{ { -11, 26, 0, 8 }, { -13, 34, 0, 8 }, { -19, 41, 0, 8 }, { 5, 48, 0, 4 } },
	{ { -13, 26, 0, 8 }, { -17, 36, 0, 8 }, { -17, 46, 0, 8 }, { 0, 72, 0, 8 } },
	{ { -5, 23, 0, 4 }, { -3, 28, 0, 4 }, { -37, 6, 0, 4 }, { 2, 5, 0, 4 } },
	{ { 18, 18, 0, 4 }, { 7, 21, 0, 4 }, { -8, 2, 0, 4 }, { 6, 2, 0, 4 } },
	{ { 41, 13, 0, 4 }, { 17, 14, 0, 4 }, { 21, -2, 0, 4 }, { 10, -1, 0, 4 } },
	{ { 64, 8, 0, 4 }, { 27, 7, 0, 4 }, { 50, -6, 0, 4 }, { 14, -4, 0, 4 } },
	{ { -20, 28, 1, 4 }, { -22, 23, 1, 4 }, { -16, 4, 1, 4 }, { -56, 6, 1, 4 } },
	{ { -27, 21, 1, 4 }, { -16, 18, 1, 4 }, { -30, 0, 1, 4 }, { -46, 2, 1, 4 } },
	{ { -34, 14, 1, 4 }, { -10, 13, 1, 4 }, { -44, -4, 1, 4 }, { -36, -2, 1, 4 } },
	{ { -41, 7, 1, 4 }, { -4, 8, 1, 4 }, { -58, -8, 1, 4 }, { -26, -6, 1, 4 } },
} ;

/* the places of modes 5 and 6 */
static BAT_PLACE bat_5_tbl[] = {
	{ -24, 42, 4 },
	{ -26, 34, 4 },
	{ -28, 27, 4 },
	{ -30, 20, 4 },
	{ -2, 27, 4 },
	{ -3, 18, 4 },
} ;

/* mode 7's */
static BAT_PLACE bat_7_tbl[] = {
	{ -25, 23, 4 },
	{ -2, 28, 8 },
	{ -12, 22, 8 },
	{ -33, 22, 4 },
	{ -22, 19, 8 },
	{ 2, 21, 8 },
	{ -32, 33, 4 },
	{ -2, 45, 4 },
} ;

/* mode 8's flights */
static BAT_FLY bat_8_tbl[] = {
	{ 0x13333, 0xcccc, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ 0x12aaa, -0x3bbb, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ 0x1f333, 0x6666, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ 0x1aaaa, 0x2222, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ -0xeaaa, 0x11111, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ -0x1b333, 0x8888, -0x1159e, -0x91a, 0xad82, 0x5b0 },
	{ -0x14ccc, -0x1ddd, -0x1159e, -0x91a, 0xad82, 0x5b0 },
	{ -0x16222, 0xcccc, -0x1159e, -0x91a, 0xad82, 0x5b0 },
} ;

/* mode 10's places */
static BAT_POS bat_10_tbl[] = {
	{ -4, -8 }, { 10, -4 }, { -18, -3 }, { 19, 1 }, { 0, 0 }, { 16, -10 }, { 4, -9 }, { -9, -12 },
} ;

/* mode 11's flights */
static BAT_FLY bat_11_tbl[] = {
	{ -0x9999, 0x21111, -0x42222, -0x4444, -0x1159e, -0x91a },
	{ -0xc444, 0x1cccc, -0x3db97, -0x3fbd, -0x1159e, -0x91a },
	{ -0xcccc, 0x18000, -0x34e81, -0x369d, -0x1159e, -0x91a },
	{ -0xcccc, 0x12aaa, -0xad82, -0x5b0, -0x1159e, -0x91a },
	{ -0x3333, 0x2aaaa, -0x582d8, -0x5b05, 0x6e38e, 0x71c7 },
	{ 0x2aaa, 0x2b333, 0x2c16c, 0x2d82, 0x63333, 0x6666 },
	{ -0x888, 0xa222, 0xb05b, 0xb60, -0xb05b, -0xb60 },
	{ 0x1999, 0x10888, -0xb05b, -0xb60, -0x69d0, -0x6d3 },
} ;

/* mode 12's */
static BAT_LEAVE bat_12_tbl[] = {
	{ -3, 82, -0x2000, 0x1800, 8 },
	{ 7, 81, 0x1800, 0x2000, 4 },
} ;

/* mode 13's places, and its flights */
static BAT_POS bat_13_pos_tbl[] = {
	{ -7, 42 }, { 4, 15 }, { -2, 35 }, { 5, 25 }, { -19, 42 }, { -37, 20 }, { -40, 6 }, { -32, 33 },
} ;

static BAT_FLY bat_13_tbl[] = {
	{ 0xeeee, 0xcccc, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ 0xe666, -0x3bbb, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ 0x1aeee, 0x6666, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ 0x16666, 0x2222, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ -0xa666, 0x11111, 0xad82, 0x5b0, -0x1159e, -0x91a },
	{ -0x16eee, 0x8888, -0x1159e, -0x91a, 0xad82, 0x5b0 },
	{ -0x10888, -0x1ddd, -0x1159e, -0x91a, 0xad82, 0x5b0 },
	{ -0x11ddd, 0xcccc, -0x1159e, -0x91a, 0xad82, 0x5b0 },
} ;

/* the modes her frames name */
static void ( *bat_kind_tbl[] )( PLAYER_WORK *ew ) = {
	bat_000,
	bat_100,
	bat_200,
	bat_300,
	bat_400,
	bat_500,
	bat_500,
	bat_700,
	bat_800,
	bat_900,
	bat_a00,
	bat_b00,
	bat_c00,
	bat_d00
} ;

/****************************************************************/
/*			Her bat no set, its work returned					*/
/****************************************************************/
PLAYER_WORK *pl0e_bat_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;
	BAT_WORK *wk ;
	PL_CHAR_HEAD *hd ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pl0e_bat_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		wk = BAT_WK( ew ) ;
		ew->type = no ;
		ew->id = w->pl_id ;
		ew->be_flag = 1 ;
		wk->prio = 8 ;
		ew->obj_prio = 3 ;
		ew->table_bin = w->table_bin ;
		ew->color_flag = 1 ;
		ew->obj_color = w->obj_color ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		wk->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	}
	return ew ;
}

/*==============================================================*/
/*			Its speeds added to its place, its accelerations to	*/
/*			its speeds											*/
/*==============================================================*/
static void rate_add_nm( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
}

/*==============================================================*/
/*			Its accelerations slowed, and its speeds with them	*/
/*			added to its place, by its size						*/
/*==============================================================*/
static void rate_add_sub( PLAYER_WORK *ew, BAT_WORK *wk )
{
	Sint32 spd ;

	ew->rate_gx -= wk->dec_x ;
	spd = ew->rate_x + ew->rate_gx ;
	ew->xyz.x.l += ( int )( ( float )spd * ew->scale.x ) ;
	ew->rate_gy -= wk->dec_y ;
	ew->xyz.y.l += ( int )( ( float )( ew->rate_gy + ew->rate_y ) * ew->scale.y ) ;
}

/*==============================================================*/
/*			Each frame: gone once her work is another			*/
/*			fighter's; her frame's mode taken when it changes,	*/
/*			drawn as she is, and its mode run unless the screen	*/
/*			is stopped											*/
/*==============================================================*/
static void pl0e_bat_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( wk->mode != w->code_ptr->pl_free ){
		wk->mode = w->code_ptr->pl_free ;
		if( wk->mode > 13 ) wk->mode = 0 ;
		ew->routine_0 = 0 ;
	}
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ){
		if( Sys->wait_appear_flag == 0 ) bat_kind_tbl[wk->mode]( ew ) ;
	}
}

/*==============================================================*/
/*			Drawn at her priority, behind or in front of her	*/
/*==============================================================*/
static void bat_prio_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->obj_prio = w->obj_prio ;
	if( wk->prio == 4 ) ew->prio_level = w->prio_level - 1 ;
	else ew->prio_level = w->prio_level + 1 ;
}

/*==============================================================*/
/*			Mode 0: hidden										*/
/*==============================================================*/
static void bat_000( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		break ;
	case 1 :
		bat_prio_set( ew ) ;
		break ;
	case 2 :
		pl0e_bat_die( ew ) ;
		break ;
	case 3 :
		pl0e_bat_erase( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Mode 1: the four of the fight flutter round her;	*/
/*			the others hidden									*/
/*==============================================================*/
static void bat_100( PLAYER_WORK *ew )
{
	static void ( *bat_100_jp[] )( PLAYER_WORK *ew ) = {
		bat_100_init,
		bat_100_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_100_jp[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			A speed up and a place round her by chance, in		*/
/*			front of her or behind								*/
/*==============================================================*/
static void bat_100_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 r ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = ew->rate_gx = 0 ;
	r = Rnd() & 3 ;
	ew->rate_y = bat_spd_tbl[r].spd ;
	ew->rate_gy = bat_spd_tbl[r].acc ;
	ew->xyz = w->xyz ;
	r = Rnd() ;
	if( r & 1 ){
		wk->prio = 8 ;
		ef_char_set( ew, wk->tbl, 3 ) ;
	} else {
		wk->prio = 4 ;
		ef_char_set( ew, wk->tbl, 2 ) ;
	}
	ew->timer0 = ( r & 31 ) + 80 ;
	r = Rnd() & 31 ;
	wk->x = bat_pos_tbl[r].x ;
	wk->y = bat_pos_tbl[r].y - 16 ;
	if( ew->chr_dir ) wk->x = -wk->x ;
	ew->xyz.x.w.h += ( int )( wk->x * ew->scale.x ) ;
	ew->xyz.y.w.h += ( int )( wk->y * ew->scale.y ) ;
	bat_100_move( ew ) ;
}

/*==============================================================*/
/*			Kept at its place from her in x while it flutters	*/
/*			up and down; picked again when its time is up		*/
/*==============================================================*/
static void bat_100_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->timer0 -- ;
	if( ew->timer0 <= 0 ) ew->routine_0 = 0 ;
	ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( wk->x * ew->scale.x ) ;
	rate_add_nm( ew ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 2: the four of the fight fly round her along	*/
/*			their paths											*/
/*==============================================================*/
static void bat_200( PLAYER_WORK *ew )
{
	static void ( *bat_200_jp[] )( PLAYER_WORK *ew ) = {
		bat_200_init,
		bat_200_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_200_jp[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Its path and its place on it						*/
/*==============================================================*/
static void bat_200_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	if( ew->type >= 4 ) ew->in_screen = 0 ;
	else {
		ew->in_screen = 1 ;
		wk->prio = 8 ;
		ew->chr_dir = w->chr_dir ;
		ew->xyz.x.l = w->xyz.x.l + ( int )( bat_path_tbl[ew->type].x * ew->scale.x ) ;
		ew->xyz.y.l = w->xyz.y.l + ( int )( bat_path_tbl[ew->type].y * ew->scale.y ) ;
		wk->base_x = bat_path_tbl[ew->type].x / 0x10000 ;
		wk->base_y = bat_path_tbl[ew->type].y / 0x10000 ;
		wk->no = bat_path_tbl[ew->type].no ;
		wk->path = bat_path_tbl[ew->type].path ;
		wk->dir = bat_path_tbl[ew->type].dir ;
		wk->mask = bat_path_tbl[ew->type].mask ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_200_move( ew ) ;
	}
}

/*==============================================================*/
/*			A step along its path from her place, turned with	*/
/*			her, and upside down while it is high				*/
/*==============================================================*/
static void bat_200_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 *p ;
	Sint16 x, y ;

	if( ew->type < 4 ){
		p = wk->path + wk->no ;
		wk->pos_x = wk->base_x << 16 ;
		wk->pos_y = wk->base_y << 16 ;
		x = p[0] ;
		wk->home_x = x << 16 ;
		y = p[1] ;
		wk->home_y = y << 16 ;
		if( wk->home_y == 0 ){
			if( ew->scale.y * 100.0f <= ew->xyz.y.w.h ) wk->turn = 1 ;
			if( ew->scale.y * 56.0f >= ew->xyz.y.w.h ) wk->turn = 0 ;
		}
		if( wk->turn ) wk->home_y = -wk->home_y ;
		if( ew->chr_dir ){
			wk->pos_x = -wk->pos_x ;
			wk->home_x = -wk->home_x ;
		}
		wk->pos_x += w->xyz.x.l ;
		wk->pos_x += wk->home_x ;
		wk->pos_y += w->xyz.y.l ;
		wk->pos_y += wk->home_y ;
		if( ew->type >= 2 ){
			wk->pos_y = ew->xyz.y.l ;
			wk->pos_y += wk->home_y ;
		}
		ew->xyz.x.l = ( int )( wk->pos_x * ew->scale.x ) ;
		ew->xyz.y.l = ( int )( wk->pos_y * ew->scale.y ) ;
		wk->prio = p[2] ;
		if( wk->dir ) wk->no -= 4 ;
		else wk->no += 4 ;
		wk->no &= wk->mask ;
		ef_char_move( ew ) ;
	}
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 3: as mode 2 from her place, the path's other	*/
/*			way up												*/
/*==============================================================*/
static void bat_300( PLAYER_WORK *ew )
{
	static void ( *bat_300_jp[] )( PLAYER_WORK *ew ) = {
		bat_300_init,
		bat_200_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_300_jp[ew->routine_0]( ew ) ;
}

static void bat_300_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	if( ew->type >= 4 ) ew->in_screen = 0 ;
	else {
		ew->in_screen = 1 ;
		wk->prio = 8 ;
		ew->chr_dir = w->chr_dir ;
		ew->xyz = w->xyz ;
		ew->xyz.x.l = w->xyz.x.l + ( int )( bat_path_tbl[ew->type].x * ew->scale.x ) ;
		ew->xyz.y.l = w->xyz.y.l + ( int )( bat_path_tbl[ew->type].y * ew->scale.y ) ;
		wk->base_x = bat_path_tbl[ew->type].x / 0x10000 ;
		wk->base_y = bat_path_tbl[ew->type].y / 0x10000 ;
		wk->no = bat_path_tbl[ew->type].no ;
		wk->path = bat_path_tbl[ew->type].path ;
		wk->dir = bat_path_tbl[ew->type].dir ;
		wk->mask = bat_path_tbl[ew->type].mask ;
		wk->mask ^= 1 ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_200_move( ew ) ;
	}
}

/*==============================================================*/
/*			Mode 4: held at places in her pose, by her frame's	*/
/*			picture												*/
/*==============================================================*/
static void bat_400( PLAYER_WORK *ew )
{
	static void ( *bat_400_jp[] )( PLAYER_WORK *ew ) = {
		bat_400_init,
		bat_400_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	bat_400_jp[ew->routine_0]( ew ) ;
}

static void bat_400_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	if( ew->type >= 4 ) ew->in_screen = 0 ;
	else {
		ew->in_screen = 1 ;
		wk->prio = 8 ;
		ew->chr_dir = w->chr_dir ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_400_move( ew ) ;
	}
}

static void bat_400_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	BAT_POSE *p ;
	Sint16 x, y ;

	if( ew->type < 4 ){
		p = &bat_40_data[w->code_ptr->free_no][ew->type] ;
		x = p->x ;
		if( ew->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( x * ew->scale.x ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( x * ew->scale.x ) ;
		y = p->y ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( y * ew->scale.y ) ;
		ew->chr_dir = w->chr_dir ;
		ew->chr_dir ^= p->turn ;
		wk->prio = p->prio ;
		ef_char_move( ew ) ;
	}
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Modes 5 and 6: three held at places from her		*/
/*==============================================================*/
static void bat_500( PLAYER_WORK *ew )
{
	static void ( *bat_500_jp[] )( PLAYER_WORK *ew ) = {
		bat_500_init,
		bat_500_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_500_jp[ew->routine_0]( ew ) ;
}

static void bat_500_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	if( ew->type >= 3 ) ew->in_screen = 0 ;
	else {
		ew->in_screen = 1 ;
		wk->prio = 8 ;
		ew->chr_dir = w->chr_dir ;
		ew->xyz = w->xyz ;
		x = bat_5_tbl[ew->type].x ;
		wk->x = x ;
		if( !ew->chr_dir ) wk->x = -wk->x ;
		ew->xyz.x.w.h += ( int )( wk->x * ew->scale.x ) ;
		y = bat_5_tbl[ew->type].y ;
		ew->xyz.y.w.h += ( int )( y * ew->scale.y ) ;
		wk->prio = bat_5_tbl[ew->type].prio ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_500_move( ew ) ;
	}
}

static void bat_500_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	if( ew->type < 3 ){
		ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( wk->x * ew->scale.x ) ;
		ef_char_move( ew ) ;
	}
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 7: all eight held at places from her			*/
/*==============================================================*/
static void bat_700( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		bat_700_init,
		bat_700_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void bat_700_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	x = bat_7_tbl[ew->type].x ;
	wk->x = x ;
	if( !ew->chr_dir ) wk->x = -wk->x ;
	y = bat_7_tbl[ew->type].y ;
	wk->y = y ;
	wk->prio = bat_7_tbl[ew->type].prio ;
	ef_char_set( ew, wk->tbl, 1 ) ;
	bat_700_move( ew ) ;
}

static void bat_700_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->chr_dir = w->chr_dir ;
	ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( wk->x * ew->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( wk->y * ew->scale.y ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 8: all eight fly off from over her, then turn	*/
/*			and fly back to where they turned					*/
/*==============================================================*/
static void bat_800( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		bat_800_init,
		bat_800_move,
		bat_800_die,
		pl0e_bat_erase
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void bat_800_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	wk->prio = 8 ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( ew->scale.y * 56.0f ) ;
	ew->rate_y = bat_8_tbl[ew->type].spd_y ;
	ew->rate_gy = bat_8_tbl[ew->type].acc_y ;
	wk->dec_y = bat_8_tbl[ew->type].dec_y ;
	if( ew->chr_dir ){
		ew->rate_x = bat_8_tbl[ew->type].spd_x ;
		ew->rate_gx = bat_8_tbl[ew->type].acc_x ;
		wk->dec_x = bat_8_tbl[ew->type].dec_x ;
	} else {
		ew->rate_x = -bat_8_tbl[ew->type].spd_x ;
		ew->rate_gx = -bat_8_tbl[ew->type].acc_x ;
		wk->dec_x = -bat_8_tbl[ew->type].dec_x ;
	}
	ew->timer0 = 60 ;
	ef_char_set( ew, wk->tbl, 1 ) ;
	bat_800_move( ew ) ;
}

/*==============================================================*/
/*			Flown for its time; then the place it has reached	*/
/*			kept, and a turn by its number						*/
/*==============================================================*/
static void bat_800_move( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->timer0 -- ;
	if( ew->timer0 <= 0 ){
		ew->routine_0 ++ ;
		wk->home_x = ew->xyz.x.l ;
		wk->home_y = ew->xyz.y.l ;
		ew->rate_x = 0x10000 ;
		ew->rate_gx = -0x1000 ;
		ew->rate_y = 0xc000 ;
		ew->rate_gy = -0x800 ;
		if( ew->type & 2 ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
		if( ew->type & 1 ){
			ew->rate_y = -ew->rate_y ;
			ew->rate_gy = -ew->rate_gy ;
		}
	} else rate_add_sub( ew, wk ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Its accelerations turned toward that place as it	*/
/*			passes it											*/
/*==============================================================*/
static void bat_800_die( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;

	if( ew->rate_y < 0 ){
		if( ew->xyz.y.l <= wk->home_y ){
			if( ew->xyz.y.l == wk->home_y ) goto y_home ;
			if( ew->rate_gy < 0 ) ew->rate_gy = -ew->rate_gy ;
		}
	}
	if( ew->xyz.y.l > wk->home_y && ew->rate_gy >= 0 ) ew->rate_gy = -ew->rate_gy ;
y_home :
	if( ew->rate_x < 0 ){
		if( ew->xyz.x.l <= wk->home_x ){
			if( ew->xyz.x.l == wk->home_x ) goto x_home ;
			if( ew->rate_gx < 0 ) ew->rate_gx = -ew->rate_gx ;
		}
	}
	if( ew->xyz.x.l > wk->home_x && ew->rate_gx >= 0 ) ew->rate_gx = -ew->rate_gx ;
x_home :
	rate_add_nm( ew ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 9: as mode 1, from her place					*/
/*==============================================================*/
static void bat_900( PLAYER_WORK *ew )
{
	static void ( *bat_900_jp[] )( PLAYER_WORK *ew ) = {
		bat_900_init,
		bat_100_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_900_jp[ew->routine_0]( ew ) ;
}

static void bat_900_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 r ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = ew->rate_gx = 0 ;
	r = Rnd() & 3 ;
	ew->rate_y = bat_spd_tbl[r].spd ;
	ew->rate_gy = bat_spd_tbl[r].acc ;
	ew->xyz = w->xyz ;
	r = Rnd() ;
	if( r & 1 ) wk->prio = 8 ;
	else wk->prio = 4 ;
	ef_char_set( ew, wk->tbl, 3 ) ;
	ew->timer0 = ( r & 31 ) + 80 ;
	r = Rnd() & 31 ;
	wk->x = bat_pos_tbl[r].x ;
	wk->y = bat_pos_tbl[r].y - 16 ;
	if( ew->chr_dir ) wk->x = -wk->x ;
	ew->xyz.x.w.h += ( int )( wk->x * ew->scale.x ) ;
	ew->xyz.y.w.h += ( int )( wk->y * ew->scale.y ) ;
	bat_100_move( ew ) ;
}

/*==============================================================*/
/*			Mode 10: all eight put at places from her once,		*/
/*			then left there										*/
/*==============================================================*/
static void bat_a00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		bat_a00_init,
		bat_a00_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void bat_a00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->chr_dir = w->chr_dir ;
	wk->prio = 4 ;
	ew->xyz = w->xyz ;
	if( ew->type < 6 ) wk->prio = 8 ;
	x = bat_10_tbl[ew->type].x ;
	if( !ew->chr_dir ) x = -x ;
	ew->xyz.x.w.h += ( int )( x * ew->scale.x ) ;
	y = bat_10_tbl[ew->type].y ;
	ew->xyz.y.w.h += ( int )( y * ew->scale.y ) ;
	ef_char_set( ew, wk->tbl, 1 ) ;
	bat_a00_move( ew ) ;
}

static void bat_a00_move( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 11: all eight fly off from her place for a		*/
/*			time, slowing, then stay where they are				*/
/*==============================================================*/
static void bat_b00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		bat_b00_init,
		bat_b00_move,
		bat_b00_die,
		pl0e_bat_erase
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void bat_b00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	wk->prio = 8 ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ew->type >= 5 ) wk->prio = 8 ;
	ew->rate_x = bat_11_tbl[ew->type].spd_x ;
	ew->rate_gx = bat_11_tbl[ew->type].acc_x ;
	wk->home_x = bat_11_tbl[ew->type].dec_x ;
	ew->rate_y = bat_11_tbl[ew->type].spd_y ;
	ew->rate_gy = bat_11_tbl[ew->type].acc_y ;
	wk->home_y = bat_11_tbl[ew->type].dec_y ;
	if( !ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
		wk->home_x = -wk->home_x ;
	}
	ew->timer0 = 30 ;
	ef_char_set( ew, wk->tbl, 1 ) ;
	bat_b00_move( ew ) ;
}

static void bat_b00_move( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->timer0 -- ;
	if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
	ew->rate_gx -= wk->home_x ;
	ew->xyz.x.l += ( int )( ( float )( ew->rate_gx + ew->rate_x ) * ew->scale.x ) ;
	ew->rate_gy -= wk->home_y ;
	ew->xyz.y.l += ( int )( ( float )( ew->rate_gy + ew->rate_y ) * ew->scale.y ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

static void bat_b00_die( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 12: two fly off from places by her				*/
/*==============================================================*/
static void bat_c00( PLAYER_WORK *ew )
{
	static void ( *bat_c00_jp[] )( PLAYER_WORK *ew ) = {
		bat_c00_init,
		bat_c00_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	bat_c00_jp[ew->routine_0]( ew ) ;
}

static void bat_c00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	if( ew->type >= 2 ) ew->in_screen = 0 ;
	else {
		ew->in_screen = 1 ;
		ew->chr_dir = w->chr_dir ;
		ew->xyz = w->xyz ;
		wk->x = bat_12_tbl[ew->type].x ;
		wk->y = bat_12_tbl[ew->type].y ;
		ew->rate_x = bat_12_tbl[ew->type].spd_x ;
		ew->rate_y = bat_12_tbl[ew->type].spd_y ;
		if( !ew->chr_dir ){
			wk->x = -wk->x ;
			ew->rate_x = -ew->rate_x ;
		}
		ew->xyz.x.w.h += ( int )( wk->x * ew->scale.x ) ;
		ew->xyz.y.w.h += ( int )( wk->y * ew->scale.y ) ;
		ew->rate_gx = ew->rate_gy = 0 ;
		wk->prio = bat_12_tbl[ew->type].prio ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_c00_move( ew ) ;
	}
}

static void bat_c00_move( PLAYER_WORK *ew )
{
	if( ew->type < 2 ){
		rate_add_nm( ew ) ;
		ef_char_move( ew ) ;
	}
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 13: all eight fly off from by her, facing the	*/
/*			way they go, then turn and fly back to where they	*/
/*			turned												*/
/*==============================================================*/
static void bat_d00( PLAYER_WORK *ew )
{
	static void ( *bat_d00_jp[] )( PLAYER_WORK *ew ) = {
		bat_d00_init,
		bat_d00_move,
		bat_d00_die,
		pl0e_bat_erase
	} ;

	bat_d00_jp[ew->routine_0]( ew ) ;
}

static void bat_d00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	wk->prio = 4 ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	wk->x = bat_13_pos_tbl[ew->type].x ;
	wk->y = bat_13_pos_tbl[ew->type].y ;
	ew->xyz.y.w.h += ( int )( wk->y * ew->scale.x ) ;
	ew->rate_x = bat_13_tbl[ew->type].spd_x ;
	ew->rate_gx = bat_13_tbl[ew->type].acc_x ;
	wk->home_x = bat_13_tbl[ew->type].dec_x ;
	ew->rate_y = bat_13_tbl[ew->type].spd_y ;
	ew->rate_gy = bat_13_tbl[ew->type].acc_y ;
	wk->home_y = bat_13_tbl[ew->type].dec_y ;
	if( !ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
		wk->home_x = -wk->home_x ;
	}
	ew->timer0 = 60 ;
	ef_char_set( ew, wk->tbl, 1 ) ;
}

static void bat_d00_move( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint32 spd ;

	ew->timer0 -- ;
	if( ew->timer0 <= 0 ){
		ew->routine_0 ++ ;
		wk->home_x = ew->xyz.x.l ;
		wk->home_y = ew->xyz.y.l ;
		ew->rate_x = 0x10000 ;
		ew->rate_gx = -0x1000 ;
		ew->rate_y = 0xc000 ;
		ew->rate_gy = -0x800 ;
		if( ew->type & 2 ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
		if( ew->type & 1 ){
			ew->rate_y = -ew->rate_y ;
			ew->rate_gy = -ew->rate_gy ;
		}
	} else {
		ew->rate_gx -= wk->home_x ;
		ew->chr_dir = 1 ;
		spd = ew->rate_x + ew->rate_gx ;
		if( spd >= 0 ) ew->chr_dir = 0 ;
		ew->xyz.x.l += ( int )( ( float )spd * ew->scale.x ) ;
		ew->rate_gy -= wk->home_y ;
		ew->xyz.y.l += ( int )( ( float )( ew->rate_gy + ew->rate_y ) * ew->scale.y ) ;
	}
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

static void bat_d00_die( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;

	if( ew->rate_y < 0 ){
		if( ew->xyz.y.l <= wk->home_y ){
			if( ew->xyz.y.l == wk->home_y ) goto y_home ;
			if( ew->rate_gy < 0 ) ew->rate_gy = -ew->rate_gy ;
		}
	}
	if( ew->xyz.y.l > wk->home_y && ew->rate_gy >= 0 ) ew->rate_gy = -ew->rate_gy ;
y_home :
	if( ew->rate_x < 0 ){
		if( ew->xyz.x.l <= wk->home_x ){
			if( ew->xyz.x.l == wk->home_x ) goto x_home ;
			if( ew->rate_gx < 0 ) ew->rate_gx = -ew->rate_gx ;
		}
	}
	if( ew->xyz.x.l > wk->home_x && ew->rate_gx >= 0 ) ew->rate_gx = -ew->rate_gx ;
x_home :
	rate_add_nm( ew ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pl0e_bat_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void pl0e_bat_erase( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			A test's: as pl0e_bat_main, from a mode of its own, and	*/
/*			four more bats set while her stick is held and a	*/
/*			button pressed										*/
/*==============================================================*/
static void bat_test_main( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint8 i ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( ( w->pl_sw_buff.new & KEY_HK ) && ( w->pl_sw_buff.on & KEY_UP ) ){
		for( i = 4 ; i < 8 ; i ++ ) bat_test_set( w, i ) ;
	}
	if( wk->mode != bat_test_mode ){
		wk->mode = bat_test_mode ;
		if( wk->mode > 13 ){
			wk->mode = 0 ;
			bat_test_mode = 0 ;
		}
		ew->routine_0 = 0 ;
	}
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ){
		if( Sys->wait_appear_flag == 0 ) bat_kind_tbl[wk->mode]( ew ) ;
	}
}

static void bat_test_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;
	BAT_WORK *wk ;
	PL_CHAR_HEAD *hd ;

	bat_test_mode = 0 ;
	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = bat_test_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		wk = BAT_WK( ew ) ;
		ew->type = no ;
		ew->id = w->pl_id ;
		ew->be_flag = 1 ;
		wk->prio = 8 ;
		ew->obj_prio = 3 ;
		ew->table_bin = w->table_bin ;
		ew->color_flag = 1 ;
		ew->obj_color = w->obj_color ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		wk->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	}
}

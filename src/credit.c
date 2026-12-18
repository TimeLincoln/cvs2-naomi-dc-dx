/* The staff roll after the ending: the credits rise up the screen a letter at a time, over the
   ending's models; a team that won shows its members and their names, then THANK YOU. */
#include "system.h"
#include "work.h"
#include "o_sub1.h"
#include "scr.h"
#include "font.h"

/* the roll's codes: a letter is below ROLL_SP, a code from ROLL_COL up */
#define ROLL_SP	0x7f	/* a space */
#define ROLL_COL( n )	( 0x80 + ( n ) )	/* the letters' colour from here */
#define ROLL_SIZE( n )	( 0x90 + ( n ) )	/* their size: 0 small, 1 large */
#define ROLL_CENTRE( n )	( 0xa0 + ( n ) )	/* the line, n letters wide, centred */
#define ROLL_OBJ	0xf1	/* the closing models are set */
#define ROLL_LF	0xfe	/* the line ends */
#define ROLL_END	0xff	/* the roll ends */

/* the letters' texture: 9 by 9 cells, each this wide */
#define FONT_CELL	0.109375f

/* a step of a model's animation: its frames, and its place, turn and size at the end */
typedef struct {
	Sint16	time ;	/* 000: -1 ends the animation */
	Sint8	pos ;	/* 002 */
	Sint8	rot ;	/* 003 */
	Sint8	scale ;	/* 004 */
	Sint8	flag ;	/* 005: set, the step is a jump; at the end, 0 starts again, -1 frees the model */
} ANIM_KEY ;

/* a model of the closing scene and its animation */
typedef struct {
	Uint8	obj ;
	Sint8	key ;
} ANIM_DATA ;

void StaffrollMain( void ) ;
extern void dm_mes_put( Sint32 no, Sint32 col, VEC3 *pos ) ;	/* staff.c: message no at pos */

static void staff_roll00( void ) ;
static void staff_roll01( void ) ;
static void staff_roll02( void ) ;
static void staff_roll03( void ) ;
static void staff_end( void ) ;
static void staff_model_set( void ) ;
static void staff_model_set2( void ) ;
static void thunder_set0( void ) ;
static void thunder_set1( void ) ;
static void staff_model_sub( Uint8 kind, Uint8 no, Uint8 sub, Sint16 wait ) ;
static void staff_model_sub2( Uint8 kind, Uint8 no, Uint8 sub, Sint16 wait ) ;
static void staff_model_sub3( Uint8 kind, Sint8 no, Uint8 sub, Sint16 wait ) ;
static void staff_model_sub4( Uint8 kind, Uint8 no, Uint8 sub, Sint16 wait ) ;
static void staff_name_set( Uint8 c, Float x, Uint8 col, Uint8 size ) ;
static void staff_mv( PLAYER_WORK *ew ) ;
static void staff_mv00( PLAYER_WORK *ew ) ;
static void staff_mv01( PLAYER_WORK *ew ) ;
static void staff_mv02( PLAYER_WORK *ew ) ;
static void staff_mv03( PLAYER_WORK *ew ) ;
static void staff_mv04( PLAYER_WORK *ew ) ;
static VEC3 work_pos_calc( VEC3 *a, VEC3 *b, Sint32 n, Sint32 t ) ;
static void eplogue_mv( PLAYER_WORK *ew ) ;
static void staff_mv06( PLAYER_WORK *ew ) ;
static void staff_mv07( PLAYER_WORK *ew ) ;
static void staff_mv08( PLAYER_WORK *ew ) ;
static void staff_mv09( PLAYER_WORK *ew ) ;
static void staff_mv0a( PLAYER_WORK *ew ) ;

static Uint8 *roll_ptr ;	/* the roll's next line */
static Uint8 roll_col ;	/* the letters' colour */
static Uint8 roll_size ;	/* and size */
static Float roll_x ;	/* the next letter's place */

/* by the ending's kind (Sys->ending_type): the frames between lines, and the letters' rise a frame */
#ifdef TARGET_DC
static Sint16 line_time[5] = { 36, 36, 36, 34, 34 } ;
static Float chr_speed[5] = { 0.033333335f, 0.033333335f, 0.033333335f, 0.03529412f, 0.03529412f } ;
#else
static Sint16 line_time[5] = { 40, 40, 40, 38, 38 } ;
static Float chr_speed[5] = { 0.030000001f, 0.030000001f, 0.030000001f, 0.031578947f, 0.031578947f } ;
#endif

static Uint8 roll_text[] = {
	ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_CENTRE( 16 ), 0x02, 0x00, 0x0f, 0x02, 0x0e, 0x0c, ROLL_SP, 0x15, 0x12, 0x3f, ROLL_SP, 0x12, 0x0d, 0x0a, ROLL_SP, 0x36, ROLL_LF,	/* CAPCOM VS. SNK 2 */
	ROLL_SIZE( 1 ), ROLL_CENTRE( 5 ), 0x12, 0x13, 0x00, 0x05, 0x05, ROLL_LF,	/* STAFF */
	ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 7 ), 0x0f, 0x0b, 0x00, 0x0d, 0x0d, 0x04, 0x11, ROLL_LF,	/* PLANNER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 17 ), 0x0d, 0x1e, 0x28, 0x4a, 0x06, 0x46, 0x07, 0x3f, 0x08, 0x12, 0x07, 0x08, 0x19, 0x00, 0x16, 0x00, 0x47, ROLL_LF,	/* Neo?G(H.ISHIZAWA) */
	ROLL_CENTRE( 9 ), 0x13, 0x00, 0x0a, 0x04, 0x02, 0x07, 0x00, 0x0d, ROLL_COL( 1 ), 0x50, ROLL_COL( 0 ), ROLL_LF,	/* TAKECHAN? */
	ROLL_LF,
	ROLL_CENTRE( 12 ), ROLL_COL( 3 ), 0x4f, ROLL_COL( 0 ), 0x0e, 0x0d, 0x08, 0x4b, 0x12, 0x14, 0x19, 0x14, 0x0a, 0x08, ROLL_COL( 3 ), 0x4f, ROLL_COL( 0 ), ROLL_LF,	/* ?ONI-SUZUKI? */
	ROLL_CENTRE( 14 ), 0x0c, 0x08, 0x13, 0x12, 0x14, 0x00, 0x0a, 0x08, ROLL_SP, 0x00, 0x11, 0x00, 0x0a, 0x08, ROLL_LF,	/* MITSUAKI ARAKI */
	ROLL_CENTRE( 12 ), 0x07, 0x00, 0x0c, 0x00, 0x0d, 0x50, 0x12, 0x00, 0x13, 0x0e, 0x11, 0x14, ROLL_LF,	/* HAMAN?SATORU */
	ROLL_CENTRE( 15 ), 0x01, 0x14, 0x11, 0x14, 0x0c, 0x00, ROLL_SP, 0x46, 0x0a, 0x0e, 0x09, 0x08, 0x0c, 0x00, 0x17, 0x47, ROLL_LF,	/* BURUMA (KOJIMAX) */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 14 ), 0x15, 0x08, 0x12, 0x14, 0x00, 0x0b, ROLL_SP, 0x0f, 0x0b, 0x00, 0x0d, 0x0d, 0x04, 0x11, ROLL_LF,	/* VISUAL PLANNER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 12 ), 0x07, 0x00, 0x11, 0x14, 0x0e, ROLL_SP, 0x0c, 0x14, 0x11, 0x00, 0x13, 0x00, ROLL_LF,	/* HARUO MURATA */
	ROLL_CENTRE( 15 ), 0x13, 0x0e, 0x0c, 0x0e, 0x0d, 0x0e, 0x11, 0x08, ROLL_SP, 0x0e, 0x07, 0x0d, 0x14, 0x0c, 0x00, ROLL_LF,	/* TOMONORI OHNUMA */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 10 ), 0x0f, 0x11, 0x0e, 0x06, 0x11, 0x00, 0x0c, 0x0c, 0x04, 0x11, ROLL_LF,	/* PROGRAMMER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 14 ), 0x07, 0x18, 0x0f, 0x04, 0x11, ROLL_SP, 0x12, 0x07, 0x08, 0x0d, 0x02, 0x07, 0x00, 0x0d, ROLL_LF,	/* HYPER SHINCHAN */
	ROLL_CENTRE( 5 ), 0x12, 0x04, 0x0d, 0x0e, 0x11, ROLL_LF,	/* SENOR */
	ROLL_CENTRE( 16 ), 0x07, 0x00, 0x11, 0x03, 0x3f, 0x18, 0x00, 0x12, 0x4b, 0x06, 0x11, 0x0e, 0x0e, 0x15, 0x04, 0x4b, ROLL_LF,	/* HARD.YAS-GROOVE- */
	ROLL_CENTRE( 11 ), 0x18, 0x14, ROLL_SP, 0x0a, 0x00, 0x16, 0x00, 0x0c, 0x14, 0x11, 0x00, ROLL_LF,	/* YU KAWAMURA */
	ROLL_CENTRE( 6 ), 0x18, 0x00, 0x0d, 0x00, 0x06, 0x08, ROLL_LF,	/* YANAGI */
	ROLL_CENTRE( 13 ), 0x0a, 0x14, 0x0c, 0x08, 0x0a, 0x0e, ROLL_SP, 0x0c, 0x0e, 0x11, 0x08, 0x13, 0x00, ROLL_LF,	/* KUMIKO MORITA */
	ROLL_CENTRE( 6 ), 0x2d, 0x1e, 0x27, 0x1c, 0x21, 0x28, ROLL_LF,	/* tencho */
	ROLL_CENTRE( 11 ), 0x18, 0x0e, 0x09, 0x08, ROLL_SP, 0x0c, 0x08, 0x0a, 0x00, 0x0c, 0x08, ROLL_LF,	/* YOJI MIKAMI */
	ROLL_CENTRE( 10 ), ROLL_COL( 4 ), 0x50, ROLL_COL( 0 ), 0x0d, 0x00, 0x04, ROLL_COL( 4 ), 0x50, ROLL_COL( 0 ), 0x02, 0x21, 0x1a, 0x26, ROLL_COL( 4 ), 0x50, ROLL_COL( 0 ), ROLL_LF,	/* ?NAE?Cham? */
#ifdef TARGET_DC
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 7 ), 0x0d, 0x04, 0x13, 0x16, 0x0e, 0x11, 0x0a, ROLL_LF,	/* NETWORK */
	ROLL_CENTRE( 10 ), ROLL_COL( 2 ), 0x0f, 0x11, 0x0e, 0x06, 0x11, 0x00, 0x0c, 0x0c, 0x04, 0x11, ROLL_LF,	/* PROGRAMMER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 13 ), 0x13, 0x0e, 0x0c, 0x0e, 0x07, 0x08, 0x11, 0x0e, ROLL_SP, 0x14, 0x04, 0x0d, 0x0e, ROLL_LF,	/* TOMOHIRO UENO */
	ROLL_CENTRE( 7 ), 0x01, 0x00, 0x13, 0x00, 0x18, 0x0e, 0x0d, ROLL_LF,	/* BATAYON */
	ROLL_CENTRE( 15 ), 0x0c, 0x00, 0x13, 0x12, 0x14, 0x0c, 0x0e, 0x13, 0x0e, ROLL_SP, 0x0c, 0x1a, 0x2c, 0x1a, 0x28, ROLL_LF,	/* MATSUMOTO Masao */
	ROLL_CENTRE( 4 ), 0x0c, 0x22, 0x2c, 0x2c, ROLL_LF,	/* Miss */
	ROLL_CENTRE( 13 ), 0x0a, 0x28, 0x22, 0x1d, 0x1e, ROLL_SP, 0x13, 0x1e, 0x2d, 0x2c, 0x2e, 0x32, 0x4e, ROLL_LF,	/* Koide Tetsuy? */
	ROLL_CENTRE( 15 ), 0x0a, 0x1e, 0x27, 0x2d, 0x1a, 0x2b, 0x28, 0x4f, 0x0a, 0x1a, 0x27, 0x1e, 0x24, 0x28, ROLL_LF,	/* Kentaro?Kaneko */
	ROLL_CENTRE( 9 ), 0x0a, 0x00, 0x19, ROLL_SP, 0x18, 0x14, 0x0d, 0x03, 0x04, ROLL_LF,	/* KAZ YUNDE */
	ROLL_CENTRE( 13 ), 0x09, 0x14, 0x0d, ROLL_SP, 0x0c, 0x00, 0x13, 0x12, 0x14, 0x0c, 0x0e, 0x13, 0x0e, ROLL_LF,	/* JUN MATSUMOTO */
	ROLL_CENTRE( 5 ), 0x12, 0x07, 0x08, 0x0d, 0x3f, ROLL_LF,	/* SHIN. */
	ROLL_CENTRE( 13 ), 0x0a, 0x0e, 0x07, 0x04, 0x08, ROLL_SP, 0x00, 0x0a, 0x08, 0x18, 0x00, 0x0c, 0x00, ROLL_LF,	/* KOHEI AKIYAMA */
#endif
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 17 ), 0x00, 0x3f, 0x02, 0x3f, 0x11, 0x3f, ROLL_SP, 0x0f, 0x11, 0x0e, 0x06, 0x11, 0x00, 0x0c, 0x0c, 0x04, 0x11, ROLL_LF,	/* A.C.R. PROGRAMMER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 6 ), 0x0c, 0x04, 0x08, 0x09, 0x08, 0x0d, ROLL_LF,	/* MEIJIN */
	ROLL_CENTRE( 4 ), 0x07, 0x08, 0x11, 0x0e, ROLL_LF,	/* HIRO */
	ROLL_CENTRE( 6 ), 0x0a, 0x0e, 0x01, 0x14, 0x13, 0x00, ROLL_LF,	/* KOBUTA */
	ROLL_CENTRE( 11 ), 0x0e, 0x0a, 0x00, 0x19, 0x4e, 0x0a, 0x00, 0x06, 0x00, 0x16, 0x00, ROLL_LF,	/* OKAZ?KAGAWA */
	ROLL_CENTRE( 14 ), 0x0a, 0x00, 0x19, 0x14, 0x07, 0x08, 0x13, 0x0e, ROLL_SP, 0x0d, 0x00, 0x0a, 0x00, 0x08, ROLL_LF,	/* KAZUHITO NAKAI */
	ROLL_CENTRE( 18 ), 0x0c, 0x00, 0x12, 0x00, 0x0a, 0x00, 0x19, 0x14, ROLL_SP, 0x0c, 0x00, 0x13, 0x12, 0x14, 0x12, 0x08, 0x13, 0x00, ROLL_LF,	/* MASAKAZU MATSUSITA */
	ROLL_CENTRE( 10 ), 0x07, 0x08, 0x11, 0x0e, 0x13, 0x00, 0x0a, 0x00, 0x3f, 0x00, ROLL_LF,	/* HIROTAKA.A */
	ROLL_CENTRE( 5 ), 0x0c, 0x08, 0x0a, 0x08, 0x0e, ROLL_LF,	/* MIKIO */
	ROLL_CENTRE( 16 ), 0x07, 0x08, 0x11, 0x0e, 0x00, 0x0a, 0x08, ROLL_SP, 0x16, 0x00, 0x13, 0x00, 0x0d, 0x00, 0x01, 0x04, ROLL_LF,	/* HIROAKI WATANABE */
	ROLL_CENTRE( 10 ), 0x12, 0x07, 0x08, 0x0d, 0x08, 0x02, 0x07, 0x08, 0x3f, 0x18, ROLL_LF,	/* SHINICHI.Y */
	ROLL_CENTRE( 9 ), 0x12, 0x0e, 0x09, 0x08, ROLL_SP, 0x12, 0x04, 0x13, 0x00, ROLL_LF,	/* SOJI SETA */
	ROLL_CENTRE( 7 ), 0x19, 0x00, 0x06, 0x36, 0x34, 0x34, 0x35, ROLL_LF,	/* ZAG2001 */
	ROLL_CENTRE( 6 ), 0x0a, 0x14, 0x16, 0x00, 0x0d, 0x00, ROLL_LF,	/* KUWANA */
	ROLL_CENTRE( 12 ), 0x0a, 0x00, 0x13, 0x12, 0x14, 0x0c, 0x08, ROLL_SP, 0x00, 0x0e, 0x0a, 0x08, ROLL_LF,	/* KATSUMI AOKI */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 14 ), 0x13, 0x08, 0x13, 0x0b, 0x04, ROLL_SP, 0x03, 0x04, 0x12, 0x08, 0x06, 0x0d, 0x04, 0x11, ROLL_LF,	/* TITLE DESIGNER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 6 ), 0x14, 0x0a, 0x00, 0x01, 0x08, 0x0d, ROLL_LF,	/* UKABIN */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 11 ), 0x08, 0x0b, 0x0b, 0x14, 0x12, 0x13, 0x11, 0x00, 0x13, 0x0e, 0x11, ROLL_LF,	/* ILLUSTRATOR */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 14 ), 0x0a, 0x08, 0x0d, 0x14, ROLL_SP, 0x0d, 0x08, 0x12, 0x07, 0x08, 0x0c, 0x14, 0x11, 0x00, ROLL_LF,	/* KINU NISHIMURA */
	ROLL_CENTRE( 8 ), 0x12, 0x07, 0x08, 0x0d, 0x0a, 0x08, 0x11, 0x0e, ROLL_LF,	/* SHINKIRO */
	ROLL_CENTRE( 5 ), 0x08, 0x0a, 0x04, 0x0d, 0x0e, ROLL_LF,	/* IKENO */
	ROLL_LF,
	ROLL_CENTRE( 6 ), 0x02, 0x00, 0x0f, 0x02, 0x0e, 0x0c, ROLL_LF,	/* CAPCOM */
	ROLL_CENTRE( 11 ), 0x03, 0x04, 0x12, 0x08, 0x06, 0x0d, ROLL_SP, 0x13, 0x04, 0x00, 0x0c, ROLL_LF,	/* DESIGN TEAM */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 11 ), 0x08, 0x0d, 0x12, 0x13, 0x11, 0x14, 0x02, 0x13, 0x08, 0x0e, 0x0d, ROLL_LF,	/* INSTRUCTION */
	ROLL_CENTRE( 13 ), ROLL_COL( 2 ), 0x02, 0x00, 0x11, 0x03, ROLL_SP, 0x03, 0x04, 0x12, 0x08, 0x06, 0x0d, 0x04, 0x11, ROLL_LF,	/* CARD DESIGNER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 8 ), 0x12, 0x00, 0x0a, 0x0e, 0x0c, 0x08, 0x19, 0x14, ROLL_LF,	/* SAKOMIZU */
	ROLL_LF,
	ROLL_CENTRE( 4 ), 0x0c, 0x4f, 0x11, 0x14, ROLL_LF,	/* M?RU */
	ROLL_CENTRE( 8 ), 0x18, 0x3f, 0x14, 0x02, 0x07, 0x08, 0x03, 0x00, ROLL_LF,	/* Y.UCHIDA */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 15 ), 0x0e, 0x01, 0x09, 0x04, 0x02, 0x13, ROLL_SP, 0x03, 0x04, 0x12, 0x08, 0x06, 0x0d, 0x04, 0x11, ROLL_LF,	/* OBJECT DESIGNER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 8 ), 0x06, 0x3e, 0x0a, 0x00, 0x0c, 0x08, 0x0d, 0x00, ROLL_LF,	/* G?KAMINA */
	ROLL_CENTRE( 4 ), 0x19, 0x19, 0x00, 0x0a, ROLL_LF,	/* ZZAK */
	ROLL_CENTRE( 8 ), 0x08, 0x0a, 0x14, 0x12, 0x00, 0x0d, ROLL_SP, 0x19, ROLL_LF,	/* IKUSAN Z */
	ROLL_CENTRE( 9 ), 0x1a, 0x24, 0x00, ROLL_SP, 0x26, 0x1a, 0x27, 0x22, 0x00, ROLL_LF,	/* akA maniA */
	ROLL_CENTRE( 15 ), 0x02, 0x07, 0x08, 0x0c, 0x0e, 0x11, 0x08, 0x0d, ROLL_SP, 0x12, 0x07, 0x0e, 0x06, 0x14, 0x0d, ROLL_LF,	/* CHIMORIN SHOGUN */
	ROLL_CENTRE( 11 ), 0x09, 0x14, 0x0d, ROLL_SP, 0x4f, ROLL_SP, 0x08, 0x0a, 0x00, 0x16, 0x00, ROLL_LF,	/* JUN ? IKAWA */
	ROLL_CENTRE( 15 ), 0x13, 0x0e, 0x0c, 0x0e, 0x07, 0x08, 0x0a, 0x0e, ROLL_SP, 0x0e, 0x07, 0x12, 0x14, 0x0c, 0x08, ROLL_LF,	/* TOMOHIKO OHSUMI */
	ROLL_CENTRE( 16 ), 0x4f, 0x2d, 0x28, 0x2c, 0x21, 0x22, 0x4e, 0x25, 0x28, 0x2f, 0x1e, 0x32, 0x2e, 0x24, 0x28, 0x4f, ROLL_LF,	/* ?toshi?loveyuko? */
	ROLL_CENTRE( 14 ), 0x11, 0x15, 0x13, 0x35, 0x34, 0x34, 0x34, 0x11, 0x46, 0x11, 0x02, 0x39, 0x35, 0x47, ROLL_LF,	/* RVT1000R(RC51) */
	ROLL_CENTRE( 8 ), 0x18, 0x1a, 0x26, 0x1a, 0x27, 0x1c, 0x21, 0x1a, ROLL_LF,	/* Yamancha */
	ROLL_CENTRE( 13 ), 0x07, 0x08, 0x03, 0x04, 0x18, 0x00, ROLL_SP, 0x13, 0x00, 0x0a, 0x00, 0x03, 0x00, ROLL_LF,	/* HIDEYA TAKADA */
	ROLL_CENTRE( 6 ), 0x11, 0x08, 0x0d, 0x01, 0x0e, 0x0a, 0x14, ROLL_LF,	/* RINBOKU */
	ROLL_CENTRE( 12 ), 0x07, 0x08, 0x11, 0x00, 0x0d, 0x0e, 0x03, 0x00, 0x08, 0x02, 0x07, 0x08, ROLL_LF,	/* HIRANODAICHI */
	ROLL_CENTRE( 14 ), 0x0c, 0x00, 0x12, 0x00, 0x13, 0x12, 0x14, 0x06, 0x14, ROLL_SP, 0x12, 0x00, 0x13, 0x0e, ROLL_LF,	/* MASATSUGU SATO */
	ROLL_CENTRE( 9 ), 0x18, 0x0e, 0x12, 0x07, 0x08, 0x07, 0x08, 0x0a, 0x0e, ROLL_LF,	/* YOSHIHIKO */
	ROLL_CENTRE( 6 ), 0x18, 0x0e, 0x4b, 0x07, 0x04, 0x4b, ROLL_LF,	/* YO-HE- */
	ROLL_CENTRE( 4 ), 0x00, 0x4b, 0x0a, 0x0e, ROLL_LF,	/* A-KO */
	ROLL_LF,
	ROLL_CENTRE( 4 ), 0x0a, 0x00, 0x0d, 0x00, ROLL_LF,	/* KANA */
	ROLL_CENTRE( 4 ), 0x0d, 0x00, 0x11, 0x00, ROLL_LF,	/* NARA */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 15 ), 0x04, 0x05, 0x05, 0x04, 0x02, 0x13, ROLL_SP, 0x03, 0x04, 0x12, 0x08, 0x06, 0x0d, 0x04, 0x11, ROLL_LF,	/* EFFECT DESIGNER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 5 ), 0x13, 0x00, 0x0a, 0x04, 0x0f, ROLL_LF,	/* TAKEP */
	ROLL_CENTRE( 3 ), 0x00, 0x0d, 0x19, ROLL_LF,	/* ANZ */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 10 ), 0x01, 0x00, 0x02, 0x0a, 0x06, 0x11, 0x0e, 0x14, 0x0d, 0x03, ROLL_LF,	/* BACKGROUND */
	ROLL_CENTRE( 8 ), ROLL_COL( 2 ), 0x03, 0x04, 0x12, 0x08, 0x06, 0x0d, 0x04, 0x11, ROLL_LF,	/* DESIGNER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 10 ), 0x08, 0x16, 0x00, 0x08, ROLL_SP, 0x02, 0x07, 0x08, 0x0a, 0x00, ROLL_LF,	/* IWAI CHIKA */
	ROLL_CENTRE( 12 ), 0x18, 0x14, 0x0a, 0x08, ROLL_SP, 0x0a, 0x18, 0x0e, 0x13, 0x00, 0x0d, 0x08, ROLL_LF,	/* YUKI KYOTANI */
	ROLL_CENTRE( 4 ), 0x13, 0x00, 0x0c, 0x00, ROLL_LF,	/* TAMA */
	ROLL_CENTRE( 4 ), 0x12, 0x00, 0x11, 0x14, ROLL_LF,	/* SARU */
	ROLL_CENTRE( 13 ), 0x0a, 0x2e, 0x30, 0x1a, 0x23, 0x22, 0x26, 0x1a, 0x4e, 0x02, 0x4b, 0x32, 0x1a, ROLL_LF,	/* Kuwajima?C-ya */
	ROLL_CENTRE( 16 ), 0x12, 0x14, 0x19, 0x14, 0x0a, 0x08, ROLL_SP, 0x06, 0x0e, 0x11, 0x0e, ROLL_SP, 0x36, 0x34, 0x34, 0x35, ROLL_LF,	/* SUZUKI GORO 2001 */
	ROLL_CENTRE( 6 ), 0x08, 0x0d, 0x0e, 0x18, 0x00, 0x0d, ROLL_LF,	/* INOYAN */
	ROLL_CENTRE( 13 ), 0x0d, 0x08, 0x08, 0x18, 0x00, 0x0c, 0x00, ROLL_SP, 0x0d, 0x00, 0x0e, 0x0a, 0x0e, ROLL_LF,	/* NIIYAMA NAOKO */
	ROLL_CENTRE( 7 ), 0x11, 0x18, 0x0e, ROLL_SP, 0x14, 0x0d, 0x0e, ROLL_LF,	/* RYO UNO */
	ROLL_CENTRE( 12 ), 0x07, 0x0e, 0x0d, 0x06, 0x0e, 0x14, ROLL_SP, 0x00, 0x0a, 0x08, 0x0a, 0x0e, ROLL_LF,	/* HONGOU AKIKO */
	ROLL_CENTRE( 9 ), 0x12, 0x00, 0x08, 0x13, 0x0e, ROLL_SP, 0x00, 0x18, 0x00, ROLL_LF,	/* SAITO AYA */
	ROLL_CENTRE( 15 ), 0x0d, 0x00, 0x0a, 0x00, 0x0c, 0x14, 0x11, 0x00, ROLL_SP, 0x13, 0x00, 0x0a, 0x00, 0x0a, 0x0e, ROLL_LF,	/* NAKAMURA TAKAKO */
	ROLL_CENTRE( 7 ), 0x0a, 0x08, 0x12, 0x00, 0x01, 0x0e, 0x0d, ROLL_LF,	/* KISABON */
	ROLL_CENTRE( 13 ), 0x0c, 0x0e, 0x11, 0x08, 0x12, 0x00, 0x0a, 0x08, ROLL_SP, 0x02, 0x07, 0x08, 0x04, ROLL_LF,	/* MORISAKI CHIE */
	ROLL_CENTRE( 13 ), 0x0e, 0x07, 0x0d, 0x08, 0x12, 0x07, 0x08, ROLL_SP, 0x00, 0x0a, 0x08, 0x0a, 0x0e, ROLL_LF,	/* OHNISHI AKIKO */
	ROLL_CENTRE( 14 ), 0x18, 0x0e, 0x14, 0x08, 0x02, 0x07, 0x08, ROLL_SP, 0x13, 0x00, 0x0d, 0x0e, 0x14, 0x04, ROLL_LF,	/* YOUICHI TANOUE */
	ROLL_CENTRE( 17 ), 0x18, 0x00, 0x0c, 0x00, 0x0c, 0x0e, 0x13, 0x0e, ROLL_SP, 0x18, 0x00, 0x12, 0x14, 0x07, 0x08, 0x11, 0x0e, ROLL_LF,	/* YAMAMOTO YASUHIRO */
	ROLL_CENTRE( 16 ), 0x07, 0x08, 0x11, 0x0e, 0x18, 0x14, 0x0a, 0x08, ROLL_SP, 0x08, 0x0c, 0x00, 0x07, 0x0e, 0x11, 0x08, ROLL_LF,	/* HIROYUKI IMAHORI */
	ROLL_CENTRE( 15 ), 0x0a, 0x00, 0x09, 0x08, 0x13, 0x00, ROLL_SP, 0x0c, 0x00, 0x12, 0x00, 0x0d, 0x0e, 0x11, 0x08, ROLL_LF,	/* KAJITA MASANORI */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 14 ), 0x0c, 0x14, 0x12, 0x08, 0x02, ROLL_SP, 0x02, 0x0e, 0x0c, 0x0f, 0x0e, 0x12, 0x04, 0x11, ROLL_LF,	/* MUSIC COMPOSER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 11 ), 0x12, 0x00, 0x13, 0x0e, 0x12, 0x07, 0x08, ROLL_SP, 0x08, 0x12, 0x04, ROLL_LF,	/* SATOSHI ISE */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 14 ), 0x12, 0x0e, 0x14, 0x0d, 0x03, ROLL_SP, 0x03, 0x04, 0x12, 0x08, 0x06, 0x0d, 0x04, 0x11, ROLL_LF,	/* SOUND DESIGNER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 13 ), 0x0c, 0x00, 0x12, 0x00, 0x18, 0x14, 0x0a, 0x08, ROLL_SP, 0x04, 0x0d, 0x03, 0x0e, ROLL_LF,	/* MASAYUKI ENDO */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 18 ), 0x11, 0x04, 0x02, 0x0e, 0x11, 0x03, 0x08, 0x0d, 0x06, ROLL_SP, 0x04, 0x0d, 0x06, 0x08, 0x0d, 0x04, 0x04, 0x11, ROLL_LF,	/* RECORDING ENGINEER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 15 ), 0x0a, 0x00, 0x19, 0x14, 0x18, 0x00, ROLL_SP, 0x13, 0x00, 0x0a, 0x08, 0x0c, 0x0e, 0x13, 0x0e, ROLL_LF,	/* KAZUYA TAKIMOTO */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 2 ), 0x03, 0x23, ROLL_LF,	/* Dj */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 12 ), 0x07, 0x08, 0x11, 0x0e, 0x00, 0x0a, 0x08, ROLL_SP, 0x00, 0x12, 0x00, 0x08, ROLL_LF,	/* HIROAKI ASAI */
	ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 8 ), 0x03, 0x08, 0x11, 0x04, 0x02, 0x13, 0x0e, 0x11, ROLL_LF,	/* DIRECTOR */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 14 ), 0x07, 0x08, 0x03, 0x04, 0x00, 0x0a, 0x08, ROLL_SP, 0x08, 0x13, 0x12, 0x14, 0x0d, 0x0e, ROLL_LF,	/* HIDEAKI ITSUNO */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 18 ), 0x00, 0x12, 0x12, 0x08, 0x12, 0x13, 0x00, 0x0d, 0x13, ROLL_SP, 0x0f, 0x11, 0x0e, 0x03, 0x14, 0x02, 0x04, 0x11, ROLL_LF,	/* ASSISTANT PRODUCER */
	ROLL_SIZE( 0 ), ROLL_LF,
	ROLL_CENTRE( 16 ), 0x13, 0x00, 0x0a, 0x00, 0x18, 0x0e, 0x12, 0x07, 0x08, ROLL_SP, 0x13, 0x04, 0x11, 0x00, 0x03, 0x00, ROLL_LF,	/* TAKAYOSHI TERADA */
	ROLL_CENTRE( 12 ), 0x0a, 0x04, 0x0d, 0x09, 0x08, ROLL_SP, 0x08, 0x13, 0x12, 0x14, 0x0d, 0x0e, ROLL_LF,	/* KENJI ITSUNO */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 8 ), 0x0f, 0x11, 0x0e, 0x03, 0x14, 0x02, 0x04, 0x11, ROLL_LF,	/* PRODUCER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 14 ), 0x18, 0x0e, 0x12, 0x07, 0x08, 0x07, 0x08, 0x11, 0x0e, ROLL_SP, 0x12, 0x14, 0x03, 0x0e, ROLL_LF,	/* YOSHIHIRO SUDO */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 16 ), 0x06, 0x04, 0x0d, 0x04, 0x11, 0x00, 0x0b, ROLL_SP, 0x0f, 0x11, 0x0e, 0x03, 0x14, 0x02, 0x04, 0x11, ROLL_LF,	/* GENERAL PRODUCER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 17 ), 0x0d, 0x0e, 0x11, 0x08, 0x13, 0x00, 0x0a, 0x00, ROLL_SP, 0x05, 0x14, 0x0d, 0x00, 0x0c, 0x08, 0x19, 0x14, ROLL_LF,	/* NORITAKA FUNAMIZU */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 18 ), 0x04, 0x17, 0x04, 0x02, 0x14, 0x13, 0x08, 0x15, 0x04, ROLL_SP, 0x0f, 0x11, 0x0e, 0x03, 0x14, 0x02, 0x04, 0x11, ROLL_LF,	/* EXECUTIVE PRODUCER */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 15 ), 0x18, 0x0e, 0x12, 0x07, 0x08, 0x0a, 0x08, ROLL_SP, 0x0e, 0x0a, 0x00, 0x0c, 0x0e, 0x13, 0x0e, ROLL_LF,	/* YOSHIKI OKAMOTO */
	ROLL_LF, ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 14 ), 0x12, 0x0f, 0x04, 0x02, 0x08, 0x00, 0x0b, ROLL_SP, 0x13, 0x07, 0x00, 0x0d, 0x0a, 0x12, ROLL_LF,	/* SPECIAL THANKS */
	ROLL_LF,
	ROLL_SIZE( 0 ), ROLL_CENTRE( 18 ), 0x18, 0x1a, 0x2c, 0x2e, 0x21, 0x22, 0x2b, 0x28, ROLL_SP, 0x0a, 0x28, 0x1b, 0x1a, 0x32, 0x1a, 0x2c, 0x21, 0x22, ROLL_LF,	/* Yasuhiro Kobayashi */
	ROLL_LF,
	ROLL_CENTRE( 11 ), 0x04, 0x22, 0x22, 0x1c, 0x21, 0x22, ROLL_SP, 0x18, 0x1a, 0x23, 0x22, ROLL_LF,	/* Eiichi Yaji */
	ROLL_CENTRE( 11 ), 0x07, 0x3f, 0x05, 0x2e, 0x2b, 0x2e, 0x1b, 0x1e, 0x29, 0x29, 0x2e, ROLL_LF,	/* H.Furubeppu */
	ROLL_CENTRE( 16 ), 0x0a, 0x1e, 0x27, 0x2c, 0x2e, 0x24, 0x1e, ROLL_SP, 0x0d, 0x1a, 0x24, 0x1a, 0x21, 0x1a, 0x2b, 0x1a, ROLL_LF,	/* Kensuke Nakahara */
	ROLL_CENTRE( 6 ), 0x24, 0x28, 0x24, 0x28, 0x2b, 0x28, ROLL_LF,	/* kokoro */
	ROLL_LF,
	ROLL_CENTRE( 7 ), 0x09, 0x3f, 0x0d, 0x00, 0x06, 0x00, 0x08, ROLL_LF,	/* J.NAGAI */
	ROLL_CENTRE( 5 ), 0x07, 0x00, 0x06, 0x04, 0x04, ROLL_LF,	/* HAGEE */
	ROLL_CENTRE( 5 ), 0x00, 0x0a, 0x14, 0x13, 0x00, ROLL_LF,	/* AKUTA */
	ROLL_CENTRE( 4 ), 0x0e, 0x09, 0x04, 0x04, ROLL_LF,	/* OJEE */
	ROLL_CENTRE( 7 ), 0x12, 0x07, 0x0e, 0x14, 0x03, 0x04, 0x0d, ROLL_LF,	/* SHOUDEN */
	ROLL_CENTRE( 11 ), 0x0d, 0x00, 0x0e, 0x13, 0x0e, ROLL_SP, 0x12, 0x00, 0x13, 0x0e, 0x14, ROLL_LF,	/* NAOTO SATOU */
	ROLL_CENTRE( 12 ), 0x13, 0x12, 0x14, 0x13, 0x0e, 0x0c, 0x14, ROLL_SP, 0x08, 0x0a, 0x00, 0x08, ROLL_LF,	/* TSUTOMU IKAI */
	ROLL_CENTRE( 15 ), 0x18, 0x14, 0x11, 0x08, 0x0a, 0x0e, ROLL_SP, 0x18, 0x00, 0x0c, 0x00, 0x0c, 0x0e, 0x13, 0x0e, ROLL_LF,	/* YURIKO YAMAMOTO */
	ROLL_CENTRE( 12 ), 0x0c, 0x08, 0x02, 0x07, 0x08, 0x18, 0x0e, ROLL_SP, 0x00, 0x0e, 0x0a, 0x08, ROLL_LF,	/* MICHIYO AOKI */
	ROLL_LF,
	ROLL_CENTRE( 15 ), 0x13, 0x1a, 0x24, 0x2e, 0x32, 0x1a, ROLL_SP, 0x12, 0x21, 0x22, 0x2b, 0x1a, 0x22, 0x30, 0x1a, ROLL_LF,	/* Takuya Shiraiwa */
	ROLL_CENTRE( 11 ), 0x12, 0x21, 0x22, 0x33, 0x2e, 0x24, 0x2e, ROLL_SP, 0x00, 0x1b, 0x1e, ROLL_LF,	/* Shizuku Abe */
	ROLL_CENTRE( 16 ), 0x0a, 0x00, 0x0e, 0x11, 0x08, ROLL_SP, 0x05, 0x14, 0x0d, 0x18, 0x00, 0x0a, 0x0e, 0x12, 0x07, 0x08, ROLL_LF,	/* KAORI FUNYAKOSHI */
	ROLL_CENTRE( 14 ), 0x00, 0x18, 0x14, 0x0c, 0x08, ROLL_SP, 0x02, 0x0e, 0x0c, 0x04, 0x01, 0x00, 0x11, 0x00, ROLL_LF,	/* AYUMI COMEBARA */
	ROLL_LF,
	ROLL_CENTRE( 19 ), 0x04, 0x2b, 0x22, 0x24, ROLL_SP, 0x06, 0x04, 0x0d, 0x00, 0x19, 0x04, 0x00, ROLL_SP, 0x12, 0x2e, 0x33, 0x2e, 0x24, 0x22, ROLL_LF,	/* Erik GENAZEA Suzuki */
	ROLL_LF, ROLL_LF,
	ROLL_CENTRE( 8 ), 0x03, 0x38, 0x38, 0x46, 0x01, 0x00, 0x12, 0x47, ROLL_LF,	/* D44(BAS) */
	ROLL_CENTRE( 5 ), 0x0a, 0x0d, 0x0d, 0x08, 0x13, ROLL_LF,	/* KNNIT */
	ROLL_CENTRE( 10 ), 0x0d, 0x14, 0x0a, 0x08, ROLL_COL( 1 ), 0x50, ROLL_COL( 0 ), 0x01, 0x0b, 0x00, 0x02, 0x0a, ROLL_LF,	/* NUKI?BLACK */
	ROLL_CENTRE( 4 ), 0x17, 0x08, 0x00, 0x0e, ROLL_LF,	/* XIAO */
	ROLL_CENTRE( 7 ), 0x03, 0x11, 0x3f, 0x2c, 0x1e, 0x27, 0x28, ROLL_LF,	/* DR.seno */
	ROLL_CENTRE( 18 ), 0x0a, 0x00, 0x16, 0x00, 0x0c, 0x0e, 0x13, 0x0e, ROLL_SP, 0x13, 0x0e, 0x12, 0x07, 0x08, 0x13, 0x00, 0x0a, 0x00, ROLL_LF,	/* KAWAMOTO TOSHITAKA */
	ROLL_CENTRE( 16 ), 0x0a, 0x08, 0x18, 0x0e, 0x0c, 0x00, 0x13, 0x14, 0x4f, 0x2d, 0x1e, 0x1a, 0x1c, 0x21, 0x1e, 0x2b, ROLL_LF,	/* KIYOMATU?teacher */
	ROLL_CENTRE( 8 ), 0x14, 0x0c, 0x04, 0x4b, 0x19, 0x0e, 0x0d, 0x0e, ROLL_LF,	/* UME-ZONO */
	ROLL_LF,
	ROLL_CENTRE( 13 ), 0x01, 0x14, 0x06, 0x02, 0x07, 0x04, 0x02, 0x0a, ROLL_SP, 0x13, 0x04, 0x00, 0x0c, ROLL_LF,	/* BUGCHECK TEAM */
	ROLL_LF,
	ROLL_CENTRE( 11 ), 0x12, 0x00, 0x11, 0x14, 0x06, 0x00, 0x0a, 0x14, 0x02, 0x07, 0x0e, ROLL_LF,	/* SARUGAKUCHO */
	ROLL_LF, ROLL_LF,
#ifdef TARGET_DC
	ROLL_CENTRE( 18 ), 0x09, 0x2e, 0x27, 0x27, 0x28, 0x2c, 0x2e, 0x24, 0x1e, ROLL_SP, 0x0c, 0x22, 0x32, 0x1a, 0x26, 0x28, 0x2d, 0x28, ROLL_LF,	/* Junnosuke Miyamoto */
	ROLL_CENTRE( 14 ), 0x00, 0x24, 0x22, 0x2b, 0x1a, ROLL_SP, 0x13, 0x1a, 0x2d, 0x1e, 0x22, 0x2c, 0x21, 0x22, ROLL_LF,	/* Akira Tateishi */
	ROLL_CENTRE( 12 ), 0x0a, 0x28, 0x2e, 0x2d, 0x1a, ROLL_SP, 0x12, 0x1a, 0x2c, 0x1a, 0x24, 0x22, ROLL_LF,	/* Kouta Sasaki */
	ROLL_CENTRE( 16 ), 0x13, 0x1a, 0x2d, 0x2c, 0x2e, 0x32, 0x1a, ROLL_SP, 0x07, 0x1a, 0x2c, 0x1e, 0x20, 0x1a, 0x30, 0x1a, ROLL_LF,	/* Tatsuya Hasegawa */
	ROLL_CENTRE( 12 ), 0x0a, 0x1a, 0x33, 0x2e, 0x28, ROLL_SP, 0x12, 0x21, 0x28, 0x2e, 0x27, 0x28, ROLL_LF,	/* Kazuo Shouno */
	ROLL_CENTRE( 15 ), 0x07, 0x22, 0x1d, 0x1e, 0x24, 0x22, ROLL_SP, 0x08, 0x2c, 0x21, 0x22, 0x33, 0x2e, 0x24, 0x1a, ROLL_LF,	/* Hideki Ishizuka */
	ROLL_CENTRE( 11 ), 0x0a, 0x28, 0x21, 0x23, 0x22, ROLL_SP, 0x0e, 0x24, 0x1a, 0x1d, 0x1a, ROLL_LF,	/* Kohji Okada */
	ROLL_CENTRE( 16 ), 0x09, 0x22, 0x27, 0x22, 0x1c, 0x21, 0x22, ROLL_SP, 0x13, 0x28, 0x24, 0x2e, 0x2d, 0x28, 0x26, 0x22, ROLL_LF,	/* Jinichi Tokutomi */
	ROLL_CENTRE( 16 ), 0x13, 0x28, 0x2c, 0x21, 0x22, 0x21, 0x22, 0x2b, 0x28, ROLL_SP, 0x0a, 0x28, 0x26, 0x22, 0x32, 0x1a, ROLL_LF,	/* Toshihiro Komiya */
	ROLL_CENTRE( 15 ), 0x13, 0x1a, 0x24, 0x1a, 0x2c, 0x21, 0x22, ROLL_SP, 0x0a, 0x22, 0x24, 0x2e, 0x1c, 0x21, 0x22, ROLL_LF,	/* Takashi Kikuchi */
	ROLL_CENTRE( 14 ), 0x07, 0x22, 0x2b, 0x28, 0x2c, 0x21, 0x22, ROLL_SP, 0x13, 0x1e, 0x2b, 0x1a, 0x1d, 0x1a, ROLL_LF,	/* Hiroshi Terada */
	ROLL_CENTRE( 16 ), 0x0c, 0x1a, 0x2c, 0x1a, 0x1f, 0x2e, 0x26, 0x22, ROLL_SP, 0x02, 0x21, 0x22, 0x20, 0x2e, 0x2c, 0x1a, ROLL_LF,	/* Masafumi Chigusa */
	ROLL_CENTRE( 11 ), 0x11, 0x32, 0x2e, 0x2e, 0x23, 0x22, ROLL_SP, 0x0a, 0x22, 0x1d, 0x1a, ROLL_LF,	/* Ryuuji Kida */
	ROLL_CENTRE( 10 ), 0x09, 0x2e, 0x27, ROLL_SP, 0x13, 0x1a, 0x26, 0x2e, 0x2b, 0x1a, ROLL_LF,	/* Jun Tamura */
	ROLL_LF, ROLL_LF, ROLL_LF,
#endif
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 13 ), 0x00, 0x0b, 0x0b, ROLL_SP, 0x12, 0x0d, 0x0a, ROLL_SP, 0x12, 0x13, 0x00, 0x05, 0x05, ROLL_LF,	/* ALL SNK STAFF */
	ROLL_SIZE( 0 ), ROLL_LF,
	ROLL_LF, ROLL_LF,
	ROLL_SIZE( 1 ), ROLL_COL( 2 ), ROLL_CENTRE( 16 ), 0x00, 0x0b, 0x0b, ROLL_SP, 0x02, 0x00, 0x0f, 0x02, 0x0e, 0x0c, ROLL_SP, 0x12, 0x13, 0x00, 0x05, 0x05, ROLL_LF,	/* ALL CAPCOM STAFF */
	ROLL_SIZE( 0 ), ROLL_LF,
#ifdef TARGET_DC
	ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF,
#else
	ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF,
#endif
	ROLL_CENTRE( 10 ), 0x3f, 0x3f, 0x3f, 0x00, 0x0d, 0x03, ROLL_SP, 0x18, 0x0e, 0x14, ROLL_LF,	/* ...AND YOU */
#ifdef TARGET_DC
	ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF,
#else
	ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF, ROLL_LF,
#endif
	ROLL_OBJ, ROLL_LF,
	ROLL_END,
} ;
/* by size: the step to the next letter, and the letters' scale */
static Float chr_step[2] = { 0.9f, 1.18f } ;
static Float chr_scale[2] = { 1.0f, 1.4f } ;
/* the colours */
static Float chr_col[5][3] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.6f, 0.7f },
	{ 1.0f, 0.2f, 0.2f },
	{ 1.0f, 1.0f, 0.0f },
	{ 1.0f, 0.0f, 1.0f },
} ;

/* the closing scene's models: their places, turns and sizes, and their animations */
static VEC3 anim_pos[30] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 2489.0f, 1052.95f, -2157.58f },
	{ 2048.17f, 899.65f, -2157.58f },
#ifdef TARGET_DC
	{ 448.42f, 842.15f, 0.02f },
#else
	{ 448.42f, 842.15f, 0.03f },
#endif
	{ 2774.51f, 2113.24f, -1479.41f },
	{ -39.83f, 2113.24f, 0.07f },
	{ 2365.45f, 1279.1f, -1604.48f },
	{ 1958.88f, 1279.1f, -1604.48f },
	{ 1599.24f, 1068.27f, -1604.48f },
	{ 1082.24f, 1018.1f, -1604.48f },
#ifdef TARGET_DC
	{ 479.52f, 928.96f, 0.05f },
#else
	{ 479.52f, 928.96f, 0.01f },
#endif
	{ 3305.23f, 1214.34f, -2624.8f },
#ifdef TARGET_DC
	{ 1863.8f, 1172.1f, 0.01f },
#else
	{ 1863.8f, 1172.1f, 0.02f },
#endif
	{ 1902.58f, 851.23f, -1516.47f },
	{ 603.66f, 758.95f, -1516.47f },
	{ -808.03f, 824.48f, 0.06f },
	{ 1739.611f, 1029.79f, -1807.87f },
	{ 21.0f, 831.18f, -1778.65f },
#ifdef TARGET_DC
	{ -1676.08f, 1059.07f, 0.04f },
#else
	{ -1676.08f, 1059.07f, 0.05f },
#endif
	{ 2229.71f, 944.51f, -2089.63f },
	{ 1528.29f, 864.11f, -2089.63f },
	{ 35.38f, 805.34f, -2089.63f },
	{ -776.45f, 831.29f, -2089.63f },
#ifdef TARGET_DC
	{ -1531.19f, 868.73f, 0.03f },
#else
	{ -1531.19f, 868.73f, 0.04f },
#endif
	{ -701.26f, 159.05f, -3090.0f },
	{ 997.01f, 159.07f, -3070.0f },
	{ -107.27f, 160.0f, -3060.0f },
	{ -1820.0f, 159.06f, -3080.0f },
	{ 1696.39f, 159.08f, -3050.0f },
#ifdef TARGET_DC
	{ 1275.02f, 766.37f, 0.08f },
#else
	{ 1275.02f, 766.37f, -1970.06f },
#endif
} ;
static VEC3 anim_rot[2] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 5.0f, 0.0f, 0.0f },
} ;
static VEC3 anim_scale[27] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 0.3f, 0.0f, 1.0f },
	{ 0.6f, 0.5f, 1.0f },
	{ 0.5f, 0.5f, 1.0f },
	{ 1.3f, 0.5f, 1.0f },
	{ 2.0f, 1.25f, 1.0f },
	{ 0.8f, 0.4f, 1.0f },
	{ 1.0f, 0.5f, 1.0f },
	{ 0.8f, 0.8f, 1.0f },
	{ 1.4f, 0.0f, 1.0f },
	{ 1.5f, 1.0f, 1.0f },
	{ 2.0f, 1.0f, 1.0f },
	{ 1.0f, 0.0f, 1.0f },
	{ 1.0f, 0.4f, 1.0f },
	{ 0.3f, 0.0f, 1.0f },
	{ 0.5f, 0.1f, 1.0f },
	{ 0.6f, 0.3f, 1.0f },
	{ 0.7f, 0.45f, 1.0f },
	{ 0.8f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 2.0f, 1.0f, 1.3f },
	{ 2.0f, 1.0f, 2.0f },
	{ 1.2f, 1.0f, 1.0f },
	{ 1.0f, 0.4f, 1.0f },
	{ 0.0f, 1.0f, 1.0f },
	{ 0.0f, 0.0f, 1.0f },
	{ 1.0f, 0.2f, 1.0f },
} ;
static ANIM_KEY anim_key0[3] = { { 0, 3, 0, 25, 0 }, { 250, 3, 0, 3, 0 }, { -1, 3, 0, 3, 1 } } ;
static ANIM_KEY anim_key1[3] = { { 0, 5, 0, 25, 0 }, { 250, 5, 0, 5, 0 }, { -1, 5, 0, 5, 1 } } ;
static ANIM_KEY anim_key2[3] = { { 0, 10, 0, 25, 0 }, { 250, 10, 0, 7, 0 }, { -1, 10, 0, 7, 1 } } ;
static ANIM_KEY anim_key3[3] = { { 0, 12, 0, 25, 0 }, { 250, 12, 0, 8, 0 }, { -1, 12, 0, 8, 1 } } ;
static ANIM_KEY anim_key4[3] = { { 0, 15, 0, 25, 0 }, { 250, 15, 0, 11, 0 }, { -1, 15, 0, 11, 1 } } ;
static ANIM_KEY anim_key5[3] = { { 0, 18, 0, 25, 0 }, { 250, 18, 0, 7, 0 }, { -1, 18, 0, 7, 1 } } ;
static ANIM_KEY anim_key6[3] = { { 0, 23, 0, 25, 0 }, { 250, 23, 0, 17, 0 }, { -1, 23, 0, 17, 1 } } ;
static ANIM_KEY anim_key7[3] = { { 0, 24, 1, 21, 0 }, { 250, 24, 1, 21, 0 }, { -1, 24, 1, 21, 1 } } ;
static ANIM_KEY anim_key8[3] = { { 0, 25, 1, 21, 0 }, { 250, 25, 1, 21, 0 }, { -1, 25, 1, 21, 1 } } ;
static ANIM_KEY anim_key9[3] = { { 0, 26, 1, 20, 0 }, { 250, 26, 1, 20, 0 }, { -1, 26, 1, 20, 1 } } ;
static ANIM_KEY anim_key10[3] = { { 0, 27, 1, 21, 0 }, { 250, 27, 1, 21, 0 }, { -1, 27, 1, 21, 1 } } ;
static ANIM_KEY anim_key11[3] = { { 0, 28, 0, 21, 0 }, { 250, 28, 1, 21, 0 }, { -1, 28, 1, 21, 1 } } ;
static ANIM_KEY anim_key12[3] = { { 0, 29, 0, 25, 0 }, { 250, 29, 0, 23, 0 }, { -1, 29, 0, 23, 1 } } ;
static ANIM_KEY *anim_key[13] = {
	anim_key0, anim_key1, anim_key2, anim_key3, anim_key4, anim_key5, anim_key6,
	anim_key7, anim_key8, anim_key9, anim_key10, anim_key11, anim_key12,
} ;
static ANIM_DATA anim_tbl[12] = {
	{ 16, 0 }, { 17, 1 }, { 18, 2 }, { 19, 3 }, { 20, 4 }, { 21, 5 },
	{ 22, 6 }, { 23, 7 }, { 24, 8 }, { 26, 10 }, { 27, 11 }, { 35, 12 },
} ;

static Uint8 name_len[96] ;	/* each name's length, with the names below */

/****************************************************************/
/*			The roll, run each frame							*/
/****************************************************************/
void StaffrollMain( void )
{
	static void ( *staff_roll_jmp[4] )( void ) = {
		staff_roll00, staff_roll01, staff_roll02, staff_roll03,
	} ;

	staff_roll_jmp[Sys->r_no_4]() ;
	Work_move( 4 ) ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	GameTransSet( scene_disp_g ) ;
}

/*==============================================================*/
/*			The start													*/
/*==============================================================*/
static void staff_roll00( void )
{
	Sys->r_no_4 ++ ;
#ifdef CVS2_REV2
	sound_all_off() ;
#endif
	Palette_Init() ;
	Texture_Init() ;
	nfInit( 0 ) ;
	Work_init_all() ;
	player_work[0].team_order[0] = 0 ;
	player_work[0].team_order[1] = 1 ;
	player_work[0].team_order[2] = 2 ;
	player_work[1].team_order[0] = 0 ;
	player_work[1].team_order[1] = 1 ;
	player_work[1].team_order[2] = 2 ;
	screen_init() ;
	camera_init( 2 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_CREDIT ) ;
	switch( Sys->ending_type ){
	case 0 :
	case 3 :
	case 4 :
		screen_fade_set( 0xffffffff, 30, SCREEN_FADE_IN ) ;
		break ;
	case 1 :
	case 2 :
		screen_fade_set( 0xffff0000, 30, SCREEN_FADE_IN ) ;
		break ;
	}
	Sys->cnt_0 = 0 ;
	Sys->cnt_2 = 80 ;
	Sys->cnt_3 = 180 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_6 = 0 ;
	Sys->cnt_7 = 0 ;
	staff_model_set() ;
	roll_ptr = roll_text ;
	roll_col = 0 ;
	roll_size = 0 ;
#ifdef TARGET_DC
	bgm_load( BGM_ROLL ) ;
#else
	bgm_req( BGM_ROLL ) ;
#endif
#ifdef CVS2_REV2
	load_init() ;
	if( Sys->back_load_flag ){
		scene_file_req( SCENE_RESULT_1 ) ;
		scene_file_req( SCENE_RESULT_2 ) ;
	}
#endif
}

/*==============================================================*/
/*			The roll, a line at a time							*/
/*==============================================================*/
static void staff_roll01( void )
{
	Sint32 n ;

	if( Start_demo_cut() ) staff_end() ;
	Sys->cnt_1 ++ ;
	if( Sys->cnt_6 ) Sys->cnt_6 -- ;
	if( !Sys->cnt_7 && Sys->ending_type ){
		if( -- Sys->cnt_2 < 0 ){
			Sys->cnt_2 = 160 ;
			thunder_set0() ;
		}
		if( -- Sys->cnt_3 < 0 ){
			Sys->cnt_3 = 360 ;
			thunder_set1() ;
		}
	}
	if( *roll_ptr != ROLL_END ){
		if( -- Sys->cnt_0 <= 0 ){
			Sys->cnt_0 = line_time[Sys->ending_type] ;
			roll_x = 0.0f ;
			roll_col = 0 ;
			while( *roll_ptr != ROLL_LF ){
				if( *roll_ptr <= ROLL_SP ){
					if( *roll_ptr != ROLL_SP ) staff_name_set( *roll_ptr, roll_x, roll_col, roll_size ) ;
					roll_x += chr_step[roll_size] ;
				}
				else if( *roll_ptr < ROLL_SIZE( 0 ) ) roll_col = *roll_ptr & 15 ;
				else if( *roll_ptr < ROLL_CENTRE( 0 ) ) roll_size = *roll_ptr & 15 ;
				else if( *roll_ptr < 0xf0 ){
					n = *roll_ptr - ROLL_CENTRE( 0 ) ;
					if( n < 2 ) roll_x = 0.0f ;
					else roll_x = -( ( n - 1 ) * chr_step[roll_size] ) / 2.0f ;
				}
				else if( *roll_ptr == ROLL_OBJ ){
					Sys->cnt_7 = 1 ;
					staff_model_set2() ;
				}
				roll_ptr ++ ;
			}
			roll_ptr ++ ;
		}
	}
	else {
		Sys->r_no_4 ++ ;
		Sys->r_no_5 = 0 ;
		Sys->cnt_1 = 0 ;
	}
}

/*==============================================================*/
/*			THANK YOU, then the fade							*/
/*==============================================================*/
static void staff_roll02( void )
{
	static Sint16 end_time_tbl[5] = { 12, 12, 12, 600, 600 } ;

	if( Start_demo_cut() ) staff_end() ;
	Sys->cnt_1 ++ ;
	switch( Sys->r_no_5 ){
	case 0 :
		if( Sys->cnt_1 > end_time_tbl[Sys->ending_type] ){
			Sys->r_no_5 ++ ;
			staff_model_sub2( 7, 0, 0, 0 ) ;
		}
		break ;
	case 1 :
		if( Sys->cnt_1 > end_time_tbl[Sys->ending_type] + 500 ) Sys->r_no_5 ++ ;
		break ;
	case 2 :
		Sys->r_no_4 ++ ;
		Sys->r_no_5 = 0 ;
		Sys->cnt_1 = 0 ;
		screen_fade_set( 0xff000000, 30, SCREEN_FADE_OUT ) ;
		break ;
	}
}

/*==============================================================*/
/*			The fade done: the roll ends						*/
/*==============================================================*/
static void staff_roll03( void )
{
	if( screen_fade_ck() ) return ;
	Work_init_all() ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
}

/* start pressed: the roll fades out at once */
static void staff_end( void )
{
	Sys->r_no_4 = 3 ;
	Sys->r_no_5 = 0 ;
	screen_fade_set( 0xff000000, 30, SCREEN_FADE_OUT ) ;
	sdStreamFadeOutN( 60 ) ;
}

/* the models behind the roll, by the ending's kind */
static void staff_model_set( void )
{
	PLAYER_WORK *ew, *w ;

	if( Sys->ending_type >= 1 ){
		staff_model_sub4( 0, 0, 0, 0 ) ;
		staff_model_sub4( 0, 1, 0, 0 ) ;
		staff_model_sub4( 0, 2, 0, 0 ) ;
		staff_model_sub4( 2, 0, 0, 0 ) ;
	}
	if( Sys->ending_type >= 3 ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = staff_mv ;
		ew->id = 5 ;
		if( ( w = Pull_work( ew, 3, 2 ) ) == NULL ) return ;
		w->jmp_addr = staff_mv ;
		w->id = 9 ;
		w->master_add = ew ;
	}
}

/* the closing scene's models */
static void staff_model_set2( void )
{
	Uint32 i ;

	if( Sys->ending_type >= 3 ){
		staff_model_sub4( 2, 1, 0, 0 ) ;
		for( i = 0 ; i < 12 ; i ++ ) staff_model_sub( 4, i, 0, 0 ) ;
	}
}

/* the flashes: six at a time, in one of the patterns */
static void thunder_set0( void )
{
	static Uint8 flash_wait[6] = { 0, 3, 6, 0, 3, 6 } ;
	static Uint8 flash_place[8] = { 0, 2, 4, 0, 2, 4, 0, 2 } ;
	Sint32 i ;
	Uint32 r ;

	r = Rnd() & 7 ;
	for( i = 0 ; i < 6 ; i ++ ) staff_model_sub( 1, i, flash_place[r], flash_wait[i] ) ;
	Sys->cnt_6 = 2 ;
}

static void thunder_set1( void )
{
	static Uint8 flash_wait2[6] = { 0, 3, 6, 0, 3, 6 } ;
	Sint32 i ;
	Uint32 r ;

	r = ( Rnd() & 1 ) * 2 ;
	for( i = 0 ; i < 6 ; i ++ ) staff_model_sub( 1, i + 6, r + 1, flash_wait2[i] ) ;
	Sys->cnt_6 = 2 ;
}

/*==============================================================*/
/*			The effects' works, in lists 5, 3 and 4				*/
/*==============================================================*/
static void staff_model_sub( Uint8 kind, Uint8 no, Uint8 sub, Sint16 wait )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	ew->jmp_addr = staff_mv ;
	/* an effect's bytes: id its routine (credit_ef_jmp), type its number in that kind, type0 its place or colour */
	ew->id = kind ;
	ew->type = no ;
	ew->type0 = sub ;
	ew->timer1 = wait ;
}

static void staff_model_sub2( Uint8 kind, Uint8 no, Uint8 sub, Sint16 wait )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = staff_mv ;
	ew->id = kind ;
	ew->type = no ;
	ew->type0 = sub ;
	ew->timer1 = wait ;
}

/* a member of the winning team: its picture's three parts, and its name a letter at a time */
static void staff_model_sub3( Uint8 kind, Sint8 no, Uint8 sub, Sint16 wait )
{
	PLAYER_WORK *ew, *w ;
	Sint32 i, n, c ;

	for( i = 2 ; i >= 0 ; i -- ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = staff_mv ;
		ew->id = kind ;
		ew->type = no ;
		ew->type0 = i ;
	}
	c = player_work[Sys->end_pl_id].team_pl_type[no] ;
#ifndef TARGET_DC
	if( Sys->country_flag ) c += 48 ;	/* the names outside Japan */
#endif
	n = name_len[c] ;
	for( i = 0 ; i < n ; i ++ ){
		if( ( w = Pull_work( ew, 3, 2 ) ) == NULL ) return ;
		w->jmp_addr = staff_mv ;
		w->id = 10 ;
		w->type = c ;
		w->type0 = i ;
		w->master_add = ew ;
	}
}

static void staff_model_sub4( Uint8 kind, Uint8 no, Uint8 sub, Sint16 wait )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	ew->jmp_addr = staff_mv ;
	ew->id = kind ;
	ew->type = no ;
	ew->type0 = sub ;
	ew->timer1 = wait ;
}

/* a letter of the roll */
static void staff_name_set( Uint8 c, Float x, Uint8 col, Uint8 size )
{
	PLAYER_WORK *ew ;
	Uint8 u, v ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = staff_mv ;
	ew->in_screen = 1 ;
	ew->id = 6 ;
	ew->type = c ;
	ew->type0 = col ;
	ew->dir = size ;
	ew->pos.x = x ;
	ew->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FADE | OBJ_UV_SCROLL ;
	ew->obj_no = 33 ;
	ew->obj = scene_head->obj[33] ;
	u = c % 9 ;
	ew->scroll_u = u * FONT_CELL ;
	v = c / 9 ;
	ew->scroll_v = v * FONT_CELL ;
	ew->spd.y = chr_speed[Sys->ending_type] ;
	ew->scale.x = chr_scale[size] ;
	ew->scale.y = chr_scale[size] ;
	ew->scale.z = 1.0f ;
	ew->col.r = chr_col[col][0] ;
	ew->col.g = chr_col[col][1] ;
	ew->col.b = chr_col[col][2] ;
}

/****************************************************************/
/*			The effects, by their kind (id)					*/
/****************************************************************/
static void staff_mv( PLAYER_WORK *ew )
{
	static void ( *staff_mv_jmp[11] )( PLAYER_WORK *ew ) = {
		staff_mv00, staff_mv01, staff_mv02, staff_mv03, staff_mv04, eplogue_mv,
		staff_mv06, staff_mv07, staff_mv08, staff_mv09, staff_mv0a,
	} ;

	staff_mv_jmp[ew->id]( ew ) ;
}

/* the ending's three pictures, lit by the flashes; they brighten for the closing scene */
static void staff_mv00( PLAYER_WORK *ew )
{
	static Uint8 back_obj[3] = { 36, 37, 38 } ;
	static Float back_z[3] = { -3300.0f, -3200.0f, -3100.0f } ;

	if( !ew->routine_0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->obj_no = back_obj[ew->type] ;
		ew->obj = scene_head->obj[back_obj[ew->type]] ;
		ew->draw_type |= OBJ_POS | OBJ_FADE ;
		ew->pos.z = back_z[ew->type] ;
		ew->col.r = ew->col.g = ew->col.b = 0.5f ;
	}
	else if( ew->routine_0 == 1 ){
		if( Sys->cnt_7 && Sys->ending_type >= 3 ){
			ew->routine_0 ++ ;
			ew->timer0 = 250 ;
			ew->spd.x = 0.5f / ew->timer0 ;
		}
		if( Sys->cnt_6 ) ew->col.r = ew->col.g = ew->col.b = 1.0f ;
		else ew->col.r = ew->col.g = ew->col.b = 0.5f ;
	}
	else if( ew->routine_0 == 2 ){
		ew->col.r += ew->spd.x ;
		ew->col.g = ew->col.b = ew->col.r ;
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->col.r = ew->col.g = ew->col.b = 1.0f ;
		}
	}
}

/* a flash: a model grown and shrunk over six frames */
static void staff_mv01( PLAYER_WORK *ew )
{
	static TBL_POINT flash_s0[4] = { { 0, 0 }, { 16, 2 }, { 16, 4 }, { 0, 6 } } ;
	static TBL_POINT flash_s1[4] = { { 0, 0 }, { 24, 2 }, { 24, 4 }, { 0, 6 } } ;
	static TBL_POINT flash_s2[4] = { { 0, 0 }, { 32, 2 }, { 32, 4 }, { 0, 6 } } ;
	static TBL_POINT flash_s3[4] = { { 0, 0 }, { 48, 2 }, { 48, 4 }, { 0, 6 } } ;
	static TBL_POINT flash_s4[4] = { { 0, 0 }, { 9, 2 }, { 9, 4 }, { 0, 6 } } ;
	static TBL_POINT flash_s5[4] = { { 0, 0 }, { 11, 2 }, { 11, 4 }, { 0, 6 } } ;
	static TBL_POINT *flash_s[6] = {
		flash_s0, flash_s1, flash_s2, flash_s3, flash_s4, flash_s5,
	} ;
	static Uint8 flash_sx[12] = { 0, 0, 0, 2, 1, 0, 1, 1, 1, 1, 0, 0 } ;
	static Uint8 flash_sy[12] = { 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 4, 4 } ;
	static VEC3 flash_pos[5] = {
		{ -320.0f, 667.0f, 0.0f },
		{ -196.0f, 935.0f, 0.0f },
		{ 37.0f, 770.0f, 30.0f },
		{ 505.0f, 700.0f, 570.0f },
		{ -909.0f, 598.0f, -87.0f },
	} ;
	static Float flash_z[10] = {
#ifdef TARGET_DC
		0.0f, 15.0f, 20.0f, 25.0f, 1.0f,
		5.0f, 30.0f, 35.0f, 40.0f, 10.0f,
#else
		0.0f, 0.04f, 0.05f, 0.06f, 0.01f,
		0.02f, 0.07f, 0.08f, 0.09f, 0.03f,
#endif
	} ;
	static Uint8 flash_obj[12] = { 1, 2, 3, 4, 5, 9, 6, 7, 8, 9, 9, 9 } ;
	static Sint16 flash_unused[16] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } ;	/* nothing reads it */

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_POS | OBJ_SCALE ;
		ew->scale.z = 1.0f ;
		ew->timer0 = 0 ;
		ew->pos = flash_pos[ew->type0] ;
		ew->obj_no = flash_obj[ew->type] ;
		ew->obj = scene_head->obj[flash_obj[ew->type]] ;
		ew->pos.z += flash_z[ew->obj_no] ;
		break ;
	case 1 :
		if( -- ew->timer1 >= 0 ) break ;
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 2 :
		ew->scale.x = motion_float_liner( flash_s[flash_sx[ew->type]], ew->timer0, 4 ) / 16.0f ;
		ew->scale.y = motion_float_liner( flash_s[flash_sy[ew->type]], ew->timer0, 4 ) / 16.0f ;
		ew->timer0 ++ ;
		if( ew->timer0 > 6 ) Push_work( ew ) ;
		break ;
	}
}

/* the turning emblem behind the roll (type 0), and the closing scene's (1) */
static void staff_mv02( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->spd.y = 0.054545455f ;
		ew->col.a = 1.0f ;
		ew->draw_type |= OBJ_POS | OBJ_ROT_Y | OBJ_TRNSL ;
		ew->obj_no = ew->type + 10 ;
		ew->obj = scene_head->obj[ew->type + 10] ;
		if( ew->type ){
			ew->rot.y = 0.0f ;
			ew->routine_0 = 3 ;
			ew->pos.z = -3000.0f ;
		}
		else {
			ew->draw_type |= OBJ_FADE ;
			ew->col.r = ew->col.g = ew->col.b = 0.6f ;
		}
		break ;
	case 1 :
		ew->rot.y += ew->spd.y ;
		if( ew->rot.y >= 360.0f ) ew->rot.y = 0.0f ;
		if( Sys->cnt_7 && Sys->ending_type >= 3 ){
			ew->routine_0 ++ ;
			ew->timer0 = 240 ;
			ew->spd.x = -1.0f / ew->timer0 ;
		}
		if( Sys->cnt_6 ) ew->col.r = ew->col.g = ew->col.b = 1.0f ;
		else ew->col.r = ew->col.g = ew->col.b = 0.6f ;
		break ;
	case 2 :
		ew->col.a += ew->spd.x ;
		ew->rot.y += ew->spd.y ;
		if( ew->rot.y >= 360.0f ) ew->rot.y = 0.0f ;
		if( -- ew->timer0 <= 0 ) Push_work( ew ) ;
		break ;
	case 3 :
		break ;
	}
}

static void staff_mv03( PLAYER_WORK *ew )
{
}

/* a model of the closing scene, moved along its animation */
static void staff_mv04( PLAYER_WORK *ew )
{
	ANIM_DATA *ad ;
	ANIM_KEY *key, *old ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->timer1 = 180 ;
		break ;
	case 1 :
		if( -- ew->timer1 >= 0 ) break ;
		ew->timer1 = 0 ;
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->draw_type = ew->draw_type | OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_SCALE ;
		ew->dir = 0 ;
		if( ew->type <= 6 || ew->type == 11 ){
			ew->draw_type = ew->draw_type | OBJ_FADE ;
			ew->col.r = ew->col.g = ew->col.b = !ew->type ? 0.3f : 0.8f ;
		}
		if( ew->type >= 7 && ew->type <= 10 ){
			ew->draw_type |= OBJ_TRNSL ;
			ew->col.a = 0.0f ;
			ew->timer1 = 100 ;
			ew->spd.x = 1.0f / ew->timer1 ;
		}
		ad = &anim_tbl[ew->type] ;
		key = &anim_key[ad->key][ew->dir] ;
		ew->pos = anim_pos[key->pos] ;
		ew->rot = anim_rot[key->rot] ;
		ew->scale = anim_scale[key->scale] ;
		ew->obj_no = ad->obj ;
		ew->obj = scene_head->obj[ad->obj] ;
		break ;
	case 2 :
		if( -- ew->timer0 < 0 ){
			ew->dir ++ ;
			ad = &anim_tbl[ew->type] ;
			key = &anim_key[ad->key][ew->dir] ;
			if( ( ew->timer0 = key->time ) < 0 ){
				if( !key->flag ) ew->routine_0 = 0 ;
				else if( key->flag < 0 ) Push_work( ew ) ;
				else ew->routine_0 ++ ;
				return ;
			}
		}
		ad = &anim_tbl[ew->type] ;
		key = &anim_key[ad->key][ew->dir] ;
		if( key->flag ){
			ew->pos = anim_pos[key->pos] ;
			ew->rot = anim_rot[key->rot] ;
			ew->scale = anim_scale[key->scale] ;
		}
		else {
			key = &anim_key[ad->key][ew->dir] ;
			old = &anim_key[ad->key][ew->dir - 1] ;
			ew->pos = work_pos_calc( &anim_pos[old->pos], &anim_pos[key->pos], key->time, key->time - ew->timer0 ) ;
			ew->rot = work_pos_calc( &anim_rot[old->rot], &anim_rot[key->rot], key->time, key->time - ew->timer0 ) ;
			ew->scale = work_pos_calc( &anim_scale[old->scale], &anim_scale[key->scale], key->time, key->time - ew->timer0 ) ;
			if( ew->timer1 ){
				ew->timer1 -- ;
				ew->col.a += ew->spd.x ;
				if( ew->col.a >= 1.0f ) ew->col.a = 1.0f ;
			}
		}
		break ;
	case 3 :
		break ;
	}
}

/* the point t of n frames along the line from a to b */
static VEC3 work_pos_calc( VEC3 *a, VEC3 *b, Sint32 n, Sint32 t )
{
	VEC3 v ;

	v.x = a->x + ( b->x - a->x ) / n * t ;
	v.y = a->y + t * ( ( b->y - a->y ) / n ) ;
	v.z = a->z + t * ( ( b->z - a->z ) / n ) ;
	return v ;
}

/* the winning team's frame, by its groove, and each member's lines in turn */
static void eplogue_mv( PLAYER_WORK *ew )
{
	static VEC3 team_mes_pos = { 200.0f, 390.0f, 2.0f } ;
	PLAYER_WORK *pl = &player_work[Sys->end_pl_id] ;
#ifdef CVS2_REV2
	Sint8 groove ;
#endif

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 30 ;
		ew->draw_type |= OBJ_POS | OBJ_SCALE ;
		ew->pos.z = 58.0f ;
		ew->cam_no = 1 ;
		ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
#ifdef CVS2_REV2
		/* an edited groove shows the groove whose gauge it has */
		if( pl->groove == 6 || pl->groove == 7 ){
			if( Sys->ed_gauge[Sys->end_pl_id][pl->groove - 6] == 6 ) groove = 0 ;
			else groove = Sys->ed_gauge[Sys->end_pl_id][pl->groove - 6] ;
		}
		else groove = pl->groove ;
		switch( groove ){
#else
		switch( pl->groove ){
#endif
		case 0 :
		case 1 :
		case 2 :
			ew->obj_no = 31 ;
			ew->obj = scene_head->obj[31] ;
			break ;
		case 3 :
		case 4 :
		case 5 :
			ew->obj_no = 32 ;
			ew->obj = scene_head->obj[32] ;
			break ;
		}
		staff_model_sub3( 8, 0, 0, 0 ) ;
		break ;
	case 1 :
		switch( ew->routine_1 ){
		case 0 :
			if( -- ew->timer0 >= 0 ) break ;
			ew->routine_1 ++ ;
			ew->timer0 = 300 ;
			ew->dir = 0 ;
			ew->rate_y = 0 ;
			ew->rate_x = pl->team_pl_type[ew->rate_y] * 3 ;
			break ;
		case 1 :
			if( -- ew->timer0 < 0 ){
				ew->timer0 = ew->dir == 2 ? 60 : 30 ;
				ew->routine_1 ++ ;
			}
			dm_mes_put( ew->dir + ew->rate_x + 48, 0, &team_mes_pos ) ;
			break ;
		case 2 :
			if( -- ew->timer0 < 0 ){
				if( ew->dir == 2 ){
					ew->rate_y ++ ;
					if( ew->rate_y == pl->team_cnt ){
						ew->routine_0 ++ ;
						ew->routine_1 = 0 ;
						ew->timer0 = 32 ;
						ew->spd.y = 1.0f / ew->timer0 ;
					}
					else {
						ew->routine_1 = 1 ;
						ew->timer0 = 300 ;
						ew->dir = 0 ;
						ew->rate_x = pl->team_pl_type[ew->rate_y] * 3 ;
						staff_model_sub3( 8, ew->rate_y, 0, 0 ) ;
					}
				}
				else {
					ew->dir ++ ;
					ew->routine_1 = 1 ;
					ew->timer0 = 300 ;
				}
			}
			break ;
		}
		break ;
	case 2 :
		ew->scale.y += ew->spd.y ;
		if( -- ew->timer0 <= 0 ) ew->routine_0 ++ ;
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/* a letter of the roll: it fades in as it rises, and out near the top */
static void staff_mv06( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->pos.z = 57.5f ;
		ew->pos.y = -10.0f ;
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = 0.0f ;
		ew->timer0 = 32 ;
		ew->spd.x = 1.0f / ew->timer0 ;
	case 1 :
		if( ew->pos.y > -8.7f ) ew->routine_0 ++ ;
		break ;
	case 2 :
		ew->col.a += ew->spd.x ;
		if( -- ew->timer0 <= 0 ){
			ew->col.a = 1.0f ;
			ew->routine_0 ++ ;
		}
		break ;
	case 3 :
		if( ew->pos.y > 7.0f ){
			ew->routine_0 ++ ;
			ew->timer0 = 32 ;
		}
		break ;
	case 4 :
		ew->col.a -= ew->spd.x ;
		if( -- ew->timer0 <= 0 ){
			ew->col.a = 0.0f ;
			ew->routine_0 ++ ;
		}
		break ;
	case 5 :
		break ;
	}
	ew->pos.y += ew->spd.y ;
	if( ew->pos.y > 10.0f ) Push_work( ew ) ;
}

/* THANK YOU, faded in */
static void staff_mv07( PLAYER_WORK *ew )
{
	if( !ew->routine_0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->draw_type |= OBJ_POS | OBJ_TRNSL ;
		ew->pos.z = 57.5f ;
		ew->col.a = 0.0f ;
		ew->timer0 = 32 ;
		ew->spd.x = 1.0f / ew->timer0 ;
		ew->obj_no = 34 ;
		ew->obj = scene_head->obj[34] ;
	}
	if( ew->routine_0 == 1 ){
		ew->col.a += ew->spd.x ;
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->col.a = 1.0f ;
		}
	}
}

/* a part of a member's picture: faded in, held, faded out */
static void staff_mv08( PLAYER_WORK *ew )
{
	static Float member_z[3] = { 76.95f, 76.96f, 76.97f } ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->draw_type |= OBJ_POS ;
		ew->obj_no = ew->type * 3 + 44 + ew->type0 ;
		ew->obj = scene_head->obj[ew->type * 3 + 44 + ew->type0] ;
		ew->timer0 = 30 ;
		ew->spd.y = 1.0f / ew->timer0 ;
		ew->draw_type |= OBJ_POS | OBJ_TRNSL ;
		ew->pos.x = -1.6823f ;
		ew->pos.y = 1.1642f ;
		ew->pos.z += member_z[ew->type0] ;
		ew->col.a = 0.0f ;
		break ;
	case 1 :
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 30 ;
		}
		break ;
	case 2 :
		ew->col.a += ew->spd.y ;
		if( -- ew->timer0 <= 0 ){
			ew->col.a = 1.0f ;
			ew->timer0 = 870 ;
			ew->routine_0 ++ ;
		}
		break ;
	case 3 :
		if( -- ew->timer0 < 0 ){
			ew->timer0 = 30 ;
			ew->spd.y = -1.0f / ew->timer0 ;
			ew->routine_0 ++ ;
		}
		break ;
	case 4 :
		ew->col.a += ew->spd.y ;
		if( -- ew->timer0 < 0 ){
			ew->col.a = 0.0f ;
			ew->routine_0 ++ ;
		}
		break ;
	case 5 :
		Push_work( ew ) ;
		break ;
	}
}

/* the frame's second model, kept on it */
static void staff_mv09( PLAYER_WORK *ew )
{
	PLAYER_WORK *mw = ew->master_add ;

	if( !ew->routine_0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->obj_no = 39 ;
		ew->obj = scene_head->obj[39] ;
		ew->draw_type |= OBJ_POS | OBJ_SCALE ;
	}
	ew->pos = mw->pos ;
	ew->scale = mw->scale ;
	if( mw->routine_0 == 3 ) Push_work( ew ) ;
}

/* by character, in Japan (0 to 47) and elsewhere (48 on): its name's letters and their places */
static Float ryu_x[3] = { -0.5614f, -0.4364f, -0.3186f } ;
static Float ken_x[3] = { -0.5614f, -0.4436f, -0.3196f } ;
static Float chunli_x[7] = { -0.5614f, -0.4436f, -0.3186f, -0.2008f, -0.0758f, 0.0542f, 0.1572f } ;
static Float guile_x[5] = { -0.5614f, -0.4354f, -0.3356f, -0.2406f, -0.1156f } ;
static Float zangief_x[7] = { -0.5614f, -0.4484f, -0.3099f, -0.1899f, -0.0881f, 0.0137f, 0.1327f } ;
static Float dhalsim_x[7] = { -0.5614f, -0.4344f, -0.3244f, -0.2019f, -0.0834f, 0.0184f, 0.1344f } ;
static Float ehonda_x[7] = { -0.5614f, -0.4746f, -0.3653f, -0.2475f, -0.122f, -0.0055f, 0.1123f } ;
static Float blanka_x[6] = { -0.5614f, -0.4436f, -0.3256f, -0.1906f, -0.0706f, 0.0439f } ;
static Float balrog_x[6] = { -0.5614f, -0.4471f, -0.3258f, -0.205f, -0.0897f, 0.0276f } ;
static Float sagat_x[5] = { -0.5614f, -0.4511f, -0.3273f, -0.22f, -0.0972f } ;
static Float vega_x[4] = { -0.5614f, -0.4511f, -0.3348f, -0.2278f } ;
static Float sakura_x[6] = { -0.5614f, -0.4514f, -0.3214f, -0.1994f, -0.0856f, 0.0274f } ;
static Float cammy_x[5] = { -0.5614f, -0.4579f, -0.3149f, -0.1699f, -0.0316f } ;
static Float gouki_x[5] = { -0.5614f, -0.4499f, -0.3249f, -0.2101f, -0.1101f } ;
static Float morrigan_x[8] = { -0.5614f, -0.4371f, -0.3208f, -0.203f, -0.103f, -0.008f, 0.1f, 0.235f } ;
static Float ryu2_x[3] = { -0.5614f, -0.4364f, -0.3186f } ;
static Float kyo_x[3] = { -0.5614f, -0.4356f, -0.3306f } ;
static Float iori_x[4] = { -0.5614f, -0.4684f, -0.3506f, -0.2488f } ;
static Float terry_x[5] = { -0.5614f, -0.4461f, -0.3283f, -0.2085f, -0.0857f } ;
static Float ryo_x[3] = { -0.5614f, -0.4386f, -0.3336f } ;
static Float mai_x[3] = { -0.5614f, -0.4386f, -0.3266f } ;
static Float kim_x[3] = { -0.5614f, -0.4614f, -0.3476f } ;
static Float geese_x[5] = { -0.5614f, -0.4436f, -0.3258f, -0.208f, -0.0902f } ;
static Float yamazaki_x[8] = { -0.5614f, -0.4764f, -0.3336f, -0.2116f, -0.0838f, 0.0262f, 0.1577f, 0.2602f } ;
static Float raiden_x[6] = { -0.5614f, -0.4464f, -0.3357f, -0.2407f, -0.1179f, 0.0069f } ;
static Float rugal_x[5] = { -0.5614f, -0.4386f, -0.3268f, -0.2183f, -0.094f } ;
static Float vice_x[4] = { -0.5614f, -0.4689f, -0.3669f, -0.2541f } ;
static Float benimaru_x[8] = { -0.5614f, -0.4401f, -0.3173f, -0.2173f, -0.1048f, 0.0187f, 0.1462f, 0.2687f } ;
static Float yuri_x[4] = { -0.5614f, -0.4436f, -0.3288f, -0.2288f } ;
static Float king_x[4] = { -0.5614f, -0.4644f, -0.3599f, -0.2424f } ;
static Float nakoruru_x[8] = { -0.5614f, -0.4569f, -0.3266f, -0.2151f, -0.0986f, 0.0249f, 0.1374f, 0.2614f } ;
static Float iori2_x[4] = { -0.5614f, -0.4684f, -0.3506f, -0.2488f } ;
static Float mbison_x[7] = { -0.5614f, -0.4614f, -0.3536f, -0.2511f, -0.1611f, -0.0481f, 0.0749f } ;
static Float dan_x[3] = { -0.5614f, -0.4454f, -0.3075f } ;
static Float joe_x[3] = { -0.5614f, -0.4764f, -0.3572f } ;
static Float eagle_x[5] = { -0.5614f, -0.4489f, -0.3241f, -0.2121f, -0.0896f } ;
static Float maki_x[4] = { -0.5614f, -0.4384f, -0.3064f, -0.2064f } ;
static Float kyosuke_x[7] = { -0.5614f, -0.4376f, -0.3316f, -0.2138f, -0.0885f, 0.0268f, 0.1446f } ;
static Float athena_x[6] = { -0.5614f, -0.4436f, -0.3258f, -0.208f, -0.0852f, 0.0188f } ;
static Float chang_x[5] = { -0.5614f, -0.4436f, -0.3333f, -0.1993f, -0.0835f } ;
static Float todo_x[4] = { -0.5614f, -0.4514f, -0.3386f, -0.2198f } ;
static Float rock_x[4] = { -0.5614f, -0.4456f, -0.3231f, -0.2103f } ;
static Float hibiki_x[6] = { -0.5614f, -0.4485f, -0.3332f, -0.2203f, -0.11f, 0.0029f } ;
static Float haohmaru_x[8] = { -0.5614f, -0.4436f, -0.3209f, -0.1932f, -0.0556f, 0.0696f, 0.1948f, 0.32f } ;
static Float yun_x[3] = { -0.5614f, -0.4436f, -0.3258f } ;
static Float shingouki_x[9] = { -0.5614f, -0.4361f, -0.3344f, -0.2326f, -0.029f, 0.0888f, 0.219f, 0.3368f, 0.4386f } ;
static Float godrugal_x[8] = { -0.5614f, -0.4522f, -0.3356f, -0.132f, -0.0043f, 0.1099f, 0.2191f, 0.3418f } ;
static Float rolento_x[7] = { -0.5614f, -0.4436f, -0.3258f, -0.2031f, -0.0779f, 0.0523f, 0.1701f } ;
static Float akuma_x[5] = { -0.5614f, -0.4263f, -0.2986f, -0.1635f, -0.0383f } ;
static Float bison_x[5] = { -0.5614f, -0.4547f, -0.3529f, -0.2351f, -0.1074f } ;
static Float shinakuma_x[9] = { -0.5614f, -0.4387f, -0.3369f, -0.2351f, -0.0315f, 0.0987f, 0.2239f, 0.3516f, 0.4694f } ;
static Float ultrugal_x[9] = { -0.5614f, -0.455f, -0.3369f, -0.2449f, -0.1382f, -0.013f, 0.0888f, 0.2115f, 0.3133f } ;

static Float *name_x[96] = {
	ryu_x, ken_x, chunli_x, guile_x, zangief_x, dhalsim_x,
	ehonda_x, blanka_x, balrog_x, sagat_x, vega_x, sakura_x,
	cammy_x, gouki_x, morrigan_x, ryu2_x, kyo_x, iori_x,
	terry_x, ryo_x, mai_x, kim_x, geese_x, yamazaki_x,
	raiden_x, rugal_x, vice_x, benimaru_x, yuri_x, king_x,
	nakoruru_x, iori2_x, mbison_x, dan_x, joe_x, eagle_x,
	maki_x, kyosuke_x, athena_x, chang_x, todo_x, rock_x,
	hibiki_x, haohmaru_x, yun_x, shingouki_x, godrugal_x, rolento_x,
	ryu_x, ken_x, chunli_x, guile_x, zangief_x, dhalsim_x,
	ehonda_x, blanka_x, vega_x, sagat_x, bison_x, sakura_x,
	cammy_x, akuma_x, morrigan_x, ryu2_x, kyo_x, iori_x,
	terry_x, ryo_x, mai_x, kim_x, geese_x, yamazaki_x,
	raiden_x, rugal_x, vice_x, benimaru_x, yuri_x, king_x,
	nakoruru_x, iori2_x, balrog_x, dan_x, joe_x, eagle_x,
	maki_x, kyosuke_x, athena_x, chang_x, todo_x, rock_x,
	hibiki_x, haohmaru_x, yun_x, shinakuma_x, ultrugal_x, rolento_x,
} ;
static Uint8 name_len[96] = {
	3, 3, 7, 5, 7, 7, 7, 6, 6, 5, 4, 6, 5, 5, 8, 3,
	3, 4, 5, 3, 3, 3, 5, 8, 6, 5, 4, 8, 4, 4, 8, 4,
	7, 3, 3, 5, 4, 7, 6, 5, 4, 4, 6, 8, 3, 9, 8, 7,
	3, 3, 7, 5, 7, 7, 7, 6, 4, 5, 5, 6, 5, 5, 8, 3,
	3, 4, 5, 3, 3, 3, 5, 8, 6, 5, 4, 8, 4, 4, 8, 4,
	6, 3, 3, 5, 4, 7, 6, 5, 4, 4, 6, 8, 3, 9, 9, 7,
} ;
static Uint8 ryu_name[3] = { 0x11, 0x18, 0x14 } ;	/* RYU */
static Uint8 ken_name[3] = { 0x0a, 0x04, 0x0d } ;	/* KEN */
static Uint8 chunli_name[7] = { 0x02, 0x07, 0x14, 0x0d, 0x4b, 0x0b, 0x08 } ;	/* CHUN-LI */
static Uint8 guile_name[5] = { 0x06, 0x14, 0x08, 0x0b, 0x04 } ;	/* GUILE */
static Uint8 zangief_name[7] = { 0x19, 0x00, 0x0d, 0x06, 0x08, 0x04, 0x05 } ;	/* ZANGIEF */
static Uint8 dhalsim_name[7] = { 0x03, 0x07, 0x00, 0x0b, 0x12, 0x08, 0x0c } ;	/* DHALSIM */
static Uint8 ehonda_name[7] = { 0x04, 0x3f, 0x07, 0x0e, 0x0d, 0x03, 0x00 } ;	/* E.HONDA */
static Uint8 blanka_name[6] = { 0x01, 0x0b, 0x00, 0x0d, 0x0a, 0x00 } ;	/* BLANKA */
static Uint8 balrog_name[6] = { 0x01, 0x00, 0x0b, 0x11, 0x0e, 0x06 } ;	/* BALROG */
static Uint8 sagat_name[5] = { 0x12, 0x00, 0x06, 0x00, 0x13 } ;	/* SAGAT */
static Uint8 vega_name[4] = { 0x15, 0x04, 0x06, 0x00 } ;	/* VEGA */
static Uint8 sakura_name[6] = { 0x12, 0x00, 0x0a, 0x14, 0x11, 0x00 } ;	/* SAKURA */
static Uint8 cammy_name[5] = { 0x02, 0x00, 0x0c, 0x0c, 0x18 } ;	/* CAMMY */
static Uint8 gouki_name[5] = { 0x06, 0x0e, 0x14, 0x0a, 0x08 } ;	/* GOUKI */
static Uint8 morrigan_name[8] = { 0x0c, 0x0e, 0x11, 0x11, 0x08, 0x06, 0x00, 0x0d } ;	/* MORRIGAN */
static Uint8 ryu2_name[3] = { 0x11, 0x18, 0x14 } ;	/* RYU */
static Uint8 kyo_name[3] = { 0x0a, 0x18, 0x0e } ;	/* KYO */
static Uint8 iori_name[4] = { 0x08, 0x0e, 0x11, 0x08 } ;	/* IORI */
static Uint8 terry_name[5] = { 0x13, 0x04, 0x11, 0x11, 0x18 } ;	/* TERRY */
static Uint8 ryo_name[3] = { 0x11, 0x18, 0x0e } ;	/* RYO */
static Uint8 mai_name[3] = { 0x0c, 0x00, 0x08 } ;	/* MAI */
static Uint8 kim_name[3] = { 0x0a, 0x08, 0x0c } ;	/* KIM */
static Uint8 geese_name[5] = { 0x06, 0x04, 0x04, 0x12, 0x04 } ;	/* GEESE */
static Uint8 yamazaki_name[8] = { 0x18, 0x00, 0x0c, 0x00, 0x19, 0x00, 0x0a, 0x08 } ;	/* YAMAZAKI */
static Uint8 raiden_name[6] = { 0x11, 0x00, 0x08, 0x03, 0x04, 0x0d } ;	/* RAIDEN */
static Uint8 rugal_name[5] = { 0x11, 0x14, 0x06, 0x00, 0x0b } ;	/* RUGAL */
static Uint8 vice_name[4] = { 0x15, 0x08, 0x02, 0x04 } ;	/* VICE */
static Uint8 benimaru_name[8] = { 0x01, 0x04, 0x0d, 0x08, 0x0c, 0x00, 0x11, 0x14 } ;	/* BENIMARU */
static Uint8 yuri_name[4] = { 0x18, 0x14, 0x11, 0x08 } ;	/* YURI */
static Uint8 king_name[4] = { 0x0a, 0x08, 0x0d, 0x06 } ;	/* KING */
static Uint8 nakoruru_name[8] = { 0x0d, 0x00, 0x0a, 0x0e, 0x11, 0x14, 0x11, 0x14 } ;	/* NAKORURU */
static Uint8 iori2_name[4] = { 0x08, 0x0e, 0x11, 0x08 } ;	/* IORI */
static Uint8 mbison_name[7] = { 0x0c, 0x3f, 0x01, 0x08, 0x12, 0x0e, 0x0d } ;	/* M.BISON */
static Uint8 dan_name[3] = { 0x03, 0x00, 0x0d } ;	/* DAN */
static Uint8 joe_name[3] = { 0x09, 0x0e, 0x04 } ;	/* JOE */
static Uint8 eagle_name[5] = { 0x04, 0x00, 0x06, 0x0b, 0x04 } ;	/* EAGLE */
static Uint8 maki_name[4] = { 0x0c, 0x00, 0x0a, 0x08 } ;	/* MAKI */
static Uint8 kyosuke_name[7] = { 0x0a, 0x18, 0x0e, 0x12, 0x14, 0x0a, 0x04 } ;	/* KYOSUKE */
static Uint8 athena_name[6] = { 0x00, 0x13, 0x07, 0x04, 0x0d, 0x00 } ;	/* ATHENA */
static Uint8 chang_name[5] = { 0x02, 0x07, 0x00, 0x0d, 0x06 } ;	/* CHANG */
static Uint8 todo_name[4] = { 0x13, 0x0e, 0x03, 0x0e } ;	/* TODO */
static Uint8 rock_name[4] = { 0x11, 0x0e, 0x02, 0x0a } ;	/* ROCK */
static Uint8 hibiki_name[6] = { 0x07, 0x08, 0x01, 0x08, 0x0a, 0x08 } ;	/* HIBIKI */
static Uint8 haohmaru_name[8] = { 0x07, 0x00, 0x0e, 0x07, 0x0c, 0x00, 0x11, 0x14 } ;	/* HAOHMARU */
static Uint8 yun_name[3] = { 0x18, 0x14, 0x0d } ;	/* YUN */
static Uint8 shingouki_name[9] = { 0x12, 0x07, 0x08, 0x0d, 0x06, 0x0e, 0x14, 0x0a, 0x08 } ;	/* SHINGOUKI */
static Uint8 godrugal_name[8] = { 0x06, 0x0e, 0x03, 0x11, 0x14, 0x06, 0x00, 0x0b } ;	/* GODRUGAL */
static Uint8 rolento_name[7] = { 0x11, 0x0e, 0x0b, 0x04, 0x0d, 0x13, 0x0e } ;	/* ROLENTO */
static Uint8 akuma_name[5] = { 0x00, 0x0a, 0x14, 0x0c, 0x00 } ;	/* AKUMA */
static Uint8 bison_name[5] = { 0x01, 0x08, 0x12, 0x0e, 0x0d } ;	/* BISON */
static Uint8 shinakuma_name[9] = { 0x12, 0x07, 0x08, 0x0d, 0x00, 0x0a, 0x14, 0x0c, 0x00 } ;	/* SHINAKUMA */
static Uint8 ultrugal_name[9] = { 0x14, 0x0b, 0x13, 0x3f, 0x11, 0x14, 0x06, 0x00, 0x0b } ;	/* ULT.RUGAL */
static Uint8 *name_tbl[96] = {
	ryu_name, ken_name, chunli_name, guile_name, zangief_name, dhalsim_name,
	ehonda_name, blanka_name, balrog_name, sagat_name, vega_name, sakura_name,
	cammy_name, gouki_name, morrigan_name, ryu2_name, kyo_name, iori_name,
	terry_name, ryo_name, mai_name, kim_name, geese_name, yamazaki_name,
	raiden_name, rugal_name, vice_name, benimaru_name, yuri_name, king_name,
	nakoruru_name, iori2_name, mbison_name, dan_name, joe_name, eagle_name,
	maki_name, kyosuke_name, athena_name, chang_name, todo_name, rock_name,
	hibiki_name, haohmaru_name, yun_name, shingouki_name, godrugal_name, rolento_name,
	ryu_name, ken_name, chunli_name, guile_name, zangief_name, dhalsim_name,
	ehonda_name, blanka_name, vega_name, sagat_name, bison_name, sakura_name,
	cammy_name, akuma_name, morrigan_name, ryu2_name, kyo_name, iori_name,
	terry_name, ryo_name, mai_name, kim_name, geese_name, yamazaki_name,
	raiden_name, rugal_name, vice_name, benimaru_name, yuri_name, king_name,
	nakoruru_name, iori2_name, balrog_name, dan_name, joe_name, eagle_name,
	maki_name, kyosuke_name, athena_name, chang_name, todo_name, rock_name,
	hibiki_name, haohmaru_name, yun_name, shinakuma_name, ultrugal_name, rolento_name,
} ;

/* a letter of a member's name, faded with its picture */
static void staff_mv0a( PLAYER_WORK *ew )
{
	PLAYER_WORK *mw = ew->master_add ;
	Float *x ;
	Uint8 *name, c, u, v ;

	if( !ew->routine_0 ){
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->obj_no = 33 ;
		ew->obj = scene_head->obj[33] ;
		ew->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_TRNSL | OBJ_UV_SCROLL ;
		x = name_x[ew->type] ;
		name = name_tbl[ew->type] ;
		ew->pos.x = x[ew->type0] + 0.1472f ;
		ew->pos.y = 0.5947f ;
		ew->pos.z = 79.0f ;
		c = name[ew->type0] ;
		u = c % 9 ;
		ew->scroll_u = u * FONT_CELL ;
		v = c / 9 ;
		ew->scroll_v = v * FONT_CELL ;
		ew->col.a = 1.0f ;
		ew->scale.x = ew->scale.y = 0.15f ;
		ew->scale.z = 1.0f ;
	}
	if( mw->routine_0 == 5 ) Push_work( ew ) ;
	else ew->col.a = mw->col.a ;
}

/* A talk of one camera, by the talk's kind (Sys->boss_talk_no, as Sys->cnt_1): its models moved by
   their keys, the camera shaken at some keys, and its lines; Start skips it in the first kind. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "font.h"

/* a key of the camera: its frames, its place and the point it looks at, set at once or moved to
   from the key before, the screen faded as it starts, the camera shaken (2: dying away), and the
   narrator's line (-1 none) */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the talk */
	Sint8	pos ;		/* 002 */
	Sint8	tgt ;		/* 003 */
	Sint8	fade ;		/* 004 */
	Sint8	jump ;		/* 005 */
	Sint8	shake ;		/* 006 */
	Sint8	na ;		/* 007 */
} TALK3_CAM_KEY ;

/* a key of a model: its frames, its place, size, turn and colour, set at once or moved to from
   the key before, and whether it is shown */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the model */
	Sint8	pos ;		/* 002 */
	Sint8	scale ;		/* 003 */
	Sint8	rot ;		/* 004 */
	Sint8	col ;		/* 005: 0 drawn see-through */
	Sint8	jump ;		/* 006 */
	Sint8	disp ;		/* 007 */
} TALK3_KEY ;

/* a model of the talk: its model, its keys, its list, how it moves, and its pair of places */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	unk_02 ;	/* 002 */
	Sint8	list ;		/* 003 */
	Sint8	kind ;		/* 004 */
	Sint8	no ;		/* 005 */
	Sint8	unk_06 ;	/* 006 */
	Sint8	unk_07 ;	/* 007 */
} TALK3_OBJ ;

/* a line: its frames, its line, and the place it is shown at (-1 none; 1 in the first colour) */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Uint8	no ;		/* 002 */
	Sint8	pos ;		/* 003 */
} TALK3_MSG ;

/* a model's own data, kept over a fighter's fields from 090 */
typedef struct {
	Sint32	no ;		/* 000: its row in talk3_obj_tbl */
	Sint32	obj ;		/* 004: its model */
	Sint32	unk_08 ;	/* 008 */
	Uint32	slide ;		/* 00c: the frames of its slide, its third key's */
} TALK3_LOCAL ;

#define TALK3_WK( w )	( ( TALK3_LOCAL * )&( w )->rate_x )

extern Sint32 CheckDemoCut( Sint32 mode ) ;
extern void ending_sl_vo_work_init( void ) ;
extern void ending_sl_vo_init( Sint8 in, Uint8 no, Sint16 time ) ;
extern void ending_sl_vo_move( void ) ;
extern void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;

static void dm23_init( void ) ;
static void dm23_wait( void ) ;
static void dm23_move( void ) ;
static void dm23_exit( void ) ;
static void dm23_cam_init( void ) ;
static void dm23_cam_move( void ) ;
static void dm23_cam_shake_mov( void ) ;
static void dm23_mes_init( void ) ;
static void dm23_mes_move( void ) ;
static void dm23_work_set( void ) ;
static void dm23_work_ini( PLAYER_WORK *ew ) ;
static void dm23_work_move( PLAYER_WORK *ew ) ;
static void dm23_work_mov00( PLAYER_WORK *ew ) ;
static void dm23_work_mov01( PLAYER_WORK *ew ) ;
static void dm23_work_mov02( PLAYER_WORK *ew ) ;
static void dm23_work_mov03( PLAYER_WORK *ew ) ;
static void dm23_work_mov( PLAYER_WORK *ew ) ;
static void dm23_work_die( PLAYER_WORK *ew ) ;
static void dm23_work_calc( PLAYER_WORK *ew ) ;
static VEC3 dm23_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;
static NLCOLOR dm23_calc_fade( NLCOLOR *from, NLCOLOR *to, Sint32 n, Sint32 t ) ;
static float dm23_calc_point( float from, float to, Sint32 n, Sint32 t ) ;

static VEC3 talk3_cam_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.416f, 1.076f, -5.7f },
} ;
static VEC3 talk3_cam_tgt[] = {
	{ 0.0f, 0.0f, -1.0f },
	{ 0.416f, 1.084f, -6.4f },
} ;
static VEC3 talk3_scale[] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 3.0f, 1.0f, 3.0f },
	{ 0.0f, 1.0f, 0.0f },
} ;
static VEC3 talk3_rot[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -157.563f, 180.0f, 10.8862f },
	{ 150.3411f, 0.0f, 15.0114f },
} ;
static VEC3 talk3_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.7f, 0.21f, -8.6f },
	{ -1.2579f, 0.8114f, -7.0168f },
	{ -9.4579f, 0.8114f, -2.2168f },
	{ 1.897f, 1.5871f, -7.0168f },
	{ 9.997f, 1.5871f, -2.3168f },
	{ 0.2937f, 1.2768f, -7.0168f },
	{ -0.3984f, 3.8575f, -2.3242f },
	{ -1.1823f, -0.5137f, -9.2478f },
	{ -13.0823f, -0.5137f, -9.2478f },
	{ 0.732f, -0.0018f, -9.2478f },
	{ -1.668f, -11.7018f, -16.2478f },
	{ 2.4557f, 0.3424f, -9.2478f },
	{ 12.5557f, 0.3424f, -9.2478f },
	{ 2.5275f, -0.4453f, -11.0201f },
	{ 18.0275f, -0.4453f, -16.7201f },
	{ 0.732f, -0.9313f, -10.9942f },
	{ 0.732f, -11.8314f, -16.5942f },
	{ -0.9181f, -1.4192f, -10.9646f },
	{ -19.6181f, -1.4192f, -17.8646f },
	{ 10.2f, 0.0f, -5.123f },
	{ -9.2f, 0.0f, -5.213f },
	{ -9.2f, 0.0f, -5.195f },
	{ 0.0f, -2.56f, 0.0f },
	{ 0.0f, 0.0f, -35.0f },
	{ 0.0f, 0.0f, -35.298f },
	{ 0.0f, 0.0f, -33.8f },
	{ 0.0f, 0.0f, -5.213f },
	{ 0.0f, 0.0f, -10.61f },
	{ 0.0f, 0.0f, -5.195f },
	{ 0.0f, 0.0f, -5.123f },
	{ 0.0f, 0.0f, 0.1f },
	{ 0.0f, -2.56f, 0.1f },
} ;
static NLCOLOR talk3_col[] = {
	{ 0.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.6f, 0.6f, 0.6f },
	{ 1.0f, 0.4f, 0.4f, 0.4f },
	{ 1.0f, 0.2f, 0.2f, 0.2f },
	{ 1.0f, 0.0f, 0.0f, 0.0f },
	{ 1.0f, 0.8f, 0.8f, 0.8f },
} ;
static TALK3_CAM_KEY talk3_cam_key0[] = {
	{     1,   1,   1,   0,   1,   0,  11 },
	{    39,   0,   0,   0,   0,   1,  -1 },
	{    60,   0,   0,   0,   0,   1,  -1 },
	{   175,   0,   0,   1,   0,   2,  -1 },
	{    -1,   0,   0,   0,   0,   0,  -1 },
} ;
static TALK3_CAM_KEY talk3_cam_key1[] = {
	{     1,   0,   0,   0,   1,   0,   2 },
	{   239,   0,   0,   0,   1,   0,  -1 },
	{   180,   0,   0,   0,   1,   0,  -1 },
	{   239,   0,   0,   0,   1,   0,  -1 },
	{     1,   1,   1,   0,   1,   0,  11 },
	{    39,   0,   0,   0,   0,   1,  -1 },
	{    60,   0,   0,   0,   0,   1,  -1 },
	{   175,   0,   0,   0,   0,   2,  -1 },
	{   480,   0,   0,   0,   0,   0,  -1 },
	{    60,   0,   0,   1,   0,   0,  -1 },
	{    -1,   0,   0,   0,   0,   0,   3 },
} ;
static TALK3_CAM_KEY *talk3_cam_key_tbl[] = {
	talk3_cam_key0, talk3_cam_key1, talk3_cam_key1,
} ;
static TALK3_KEY talk3_key0[] = {
	{   275,  24,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key1[] = {
#ifdef TARGET_DC
	{    14,   1,   2,   1,   2,   1,   1 },
	{    24,   1,   0,   1,   2,   0,   1 },
#else
	{    38,   1,   0,   1,   2,   1,   1 },
#endif
	{    42,   1,   1,   1,   5,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key2[] = {
	{    20,   0,   0,   2,   1,   1,   1 },
	{    20,   0,   0,   2,   1,   1,   1 },
	{   120,   0,   0,   2,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key3[] = {
	{    40,   0,   0,   0,   1,   1,   1 },
	{    60,   0,   0,   0,   1,   1,   1 },
	{    87,   0,   0,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key4[] = {
	{   275,  25,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key5[] = {
#ifdef TARGET_DC
	{    14,   1,   2,   1,   3,   1,   1 },
	{    24,   1,   0,   1,   3,   0,   1 },
#else
	{    38,   1,   0,   1,   3,   1,   1 },
#endif
	{    27,   1,   1,   1,   5,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key6[] = {
#ifdef TARGET_DC
	{    14,   1,   2,   1,   4,   1,   1 },
	{    28,   1,   0,   1,   4,   0,   1 },
#else
	{    38,   1,   0,   1,   4,   1,   1 },
#endif
	{    12,   1,   1,   1,   5,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key7[] = {
	{   660,  28,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key8[] = {
	{   240,  30,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key9[] = {
	{   240,  20,   0,   0,   1,   1,   0 },
	{   180,  30,   0,   0,   1,   0,   1 },
	{   240,  30,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key10[] = {
	{   240,  21,   0,   0,   1,   1,   0 },
	{   180,  27,   0,   0,   1,   0,   1 },
	{   240,  27,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key11[] = {
	{   240,  22,   0,   0,   1,   1,   0 },
	{   180,  29,   0,   0,   1,   0,   1 },
	{   240,  29,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key12[] = {
	{   240,  29,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key13[] = {
	{   240,  23,   0,   0,   1,   1,   1 },
	{   180,   0,   0,   0,   1,   1,   1 },
	{   240,   0,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key14[] = {
	{   660,   0,   0,   0,   1,   1,   0 },
	{   275,   0,   0,   0,   1,   1,   0 },
	{   480,   0,   0,   0,   1,   1,   1 },
	{    60,   0,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key15[] = {
	{   275,  26,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key16[] = {
	{   660,  24,   0,   0,   1,   1,   0 },
	{   275,  24,   0,   0,   1,   1,   1 },
	{   815,  24,   0,   0,   6,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key17[] = {
	{   660,   1,   0,   1,   2,   1,   0 },
	{    38,   1,   0,   1,   2,   1,   1 },
	{    42,   1,   1,   1,   5,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key18[] = {
	{   660,   0,   0,   2,   1,   1,   0 },
	{    40,   0,   0,   2,   1,   1,   1 },
	{   120,   0,   0,   2,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key19[] = {
	{   660,   0,   0,   0,   1,   1,   0 },
	{    40,   0,   0,   0,   1,   1,   1 },
	{    60,   0,   0,   0,   1,   1,   1 },
	{    87,   0,   0,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key20[] = {
	{   660,   1,   0,   1,   0,   1,   0 },
	{    46,   1,   0,   1,   0,   1,   0 },
	{    54,   1,   1,   1,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key21[] = {
	{   660,   1,   0,   1,   3,   1,   0 },
	{    38,   1,   0,   1,   3,   1,   1 },
	{    27,   1,   1,   1,   5,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key22[] = {
	{   660,   1,   0,   1,   4,   1,   0 },
	{    38,   1,   0,   1,   4,   1,   1 },
	{    12,   1,   1,   1,   5,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key23[] = {
	{   660,  25,   0,   0,   1,   1,   0 },
	{   275,  25,   0,   0,   1,   1,   1 },
	{   815,  25,   0,   0,   6,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key24[] = {
	{   660,  26,   0,   0,   1,   1,   0 },
	{   275,  26,   0,   0,   1,   1,   1 },
	{   815,  26,   0,   0,   6,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY talk3_key25[] = {
	{   240,  32,   0,   0,   1,   1,   1 },
	{   180,  31,   0,   0,   1,   1,   1 },
	{   240,  31,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_KEY *talk3_key_tbl[] = {
	talk3_key0, talk3_key1, talk3_key2, talk3_key3, talk3_key4,
	talk3_key5, talk3_key6, talk3_key7, talk3_key8, talk3_key9,
	talk3_key10, talk3_key11, talk3_key12, talk3_key13, talk3_key14,
	talk3_key15, talk3_key16, talk3_key17, talk3_key18, talk3_key19,
	talk3_key20, talk3_key21, talk3_key22, talk3_key23, talk3_key24,
	talk3_key25,
} ;
static TALK3_OBJ talk3_obj0[] = {
	{   1,   4,   0,   0,   0,   0,   0,   0 },
	{   0,   0,   0,   0,   0,   0,   0,   0 },
	{  28,  15,   0,   0,   0,   0,   0,   0 },
	{   2,   5,   0,   0,   0,   0,   0,   0 },
	{   4,   1,   0,   0,   0,   0,   0,   0 },
	{   5,   3,   0,   0,   3,   0,   0,   0 },
	{   6,   2,   0,   0,   2,   0,   0,   0 },
	{   7,   2,   0,   0,   2,   1,   0,   0 },
	{   8,   2,   0,   0,   2,   2,   0,   0 },
	{   9,   2,   0,   0,   2,   3,   0,   0 },
	{  10,   2,   0,   0,   2,   4,   0,   0 },
	{  11,   2,   0,   0,   2,   5,   0,   0 },
	{  12,   2,   0,   0,   2,   6,   0,   0 },
	{  13,   2,   0,   0,   2,   7,   0,   0 },
	{  14,   2,   0,   0,   2,   8,   0,   0 },
	{  -1,   0,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_OBJ talk3_obj1[] = {
	{  16,   8,   0,   1,   0,   0,   0,   0 },
	{  18,   9,   0,   1,   1,   0,   0,   0 },
	{  19,  10,   0,   1,   0,   0,   0,   0 },
	{  21,   7,   0,   1,   0,   0,   0,   0 },
	{  26,  12,   0,   1,   0,   0,   0,   0 },
	{  27,  11,   0,   1,   0,   0,   0,   0 },
	{  22,  25,   0,   2,   0,   0,   0,   0 },
	{  25,  13,   0,   2,   0,   0,   0,   0 },
	{  24,  14,   0,   2,   0,   1,   0,   0 },
	{   1,  23,   0,   0,   0,   0,   0,   0 },
	{   0,  16,   0,   0,   0,   0,   0,   0 },
	{  28,  24,   0,   0,   0,   0,   0,   0 },
	{   2,  21,   0,   0,   0,   0,   0,   0 },
	{   4,  17,   0,   0,   0,   0,   0,   0 },
	{   5,  19,   0,   0,   3,   0,   0,   0 },
	{   6,  18,   0,   0,   2,   0,   0,   0 },
	{   7,  18,   0,   0,   2,   1,   0,   0 },
	{   8,  18,   0,   0,   2,   2,   0,   0 },
	{   9,  18,   0,   0,   2,   3,   0,   0 },
	{  10,  18,   0,   0,   2,   4,   0,   0 },
	{  11,  18,   0,   0,   2,   5,   0,   0 },
	{  12,  18,   0,   0,   2,   6,   0,   0 },
	{  13,  18,   0,   0,   2,   7,   0,   0 },
	{  14,  18,   0,   0,   2,   8,   0,   0 },
	{  -1,   0,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_OBJ talk3_obj2[] = {
	{  15,   8,   0,   1,   0,   0,   0,   0 },
	{  17,   9,   0,   1,   1,   0,   0,   0 },
	{  20,  10,   0,   1,   0,   0,   0,   0 },
	{  21,   7,   0,   1,   0,   0,   0,   0 },
	{  26,  12,   0,   1,   0,   0,   0,   0 },
	{  27,  11,   0,   1,   0,   0,   0,   0 },
	{  23,  25,   0,   2,   0,   0,   0,   0 },
	{  25,  13,   0,   2,   0,   0,   0,   0 },
	{  24,  14,   0,   2,   0,   1,   0,   0 },
	{   1,  23,   0,   0,   0,   0,   0,   0 },
	{   0,  16,   0,   0,   0,   0,   0,   0 },
	{  28,  24,   0,   0,   0,   0,   0,   0 },
	{   2,  21,   0,   0,   0,   0,   0,   0 },
	{   4,  17,   0,   0,   0,   0,   0,   0 },
	{   5,  19,   0,   0,   3,   0,   0,   0 },
	{   6,  18,   0,   0,   2,   0,   0,   0 },
	{   7,  18,   0,   0,   2,   1,   0,   0 },
	{   8,  18,   0,   0,   2,   2,   0,   0 },
	{   9,  18,   0,   0,   2,   3,   0,   0 },
	{  10,  18,   0,   0,   2,   4,   0,   0 },
	{  11,  18,   0,   0,   2,   5,   0,   0 },
	{  12,  18,   0,   0,   2,   6,   0,   0 },
	{  13,  18,   0,   0,   2,   7,   0,   0 },
	{  14,  18,   0,   0,   2,   8,   0,   0 },
	{  -1,   0,   0,   0,   0,   0,   0,   0 },
} ;
static TALK3_OBJ *talk3_obj_tbl[] = {
	talk3_obj0, talk3_obj1, talk3_obj2,
} ;
static TALK3_MSG talk3_msg0[] = {
	{    -1,   0, -1 },
} ;
static TALK3_MSG talk3_msg1[] = {
	{   239,   3,  3 },
	{   181,   4,  2 },
	{   240,   5,  2 },
	{   275,   0, -1 },
	{   240,   6,  1 },
	{   300,   7,  1 },
	{    -1,   0, -1 },
} ;
static TALK3_MSG talk3_msg2[] = {
	{   239,  10,  5 },
	{   181,  11,  4 },
	{   240,  12,  4 },
	{   275,   0, -1 },
	{   240,   6,  1 },
	{   300,   7,  1 },
	{    -1,   0, -1 },
} ;
static TALK3_MSG *talk3_msg_tbl[] = {
	talk3_msg0, talk3_msg1, talk3_msg2,
} ;

/****************************************************************/
/*			The talk: 1 once it has ended						*/
/****************************************************************/
Sint32 Dm23_set( void )
{
	Sint32 mode ;
	static void ( *talk3_jmp[] )( void ) = {
		dm23_init, dm23_wait, dm23_move, dm23_exit,
	} ;

	talk3_jmp[Sys->r_no_7]() ;
	if( Sys->r_no_7 == 0 ) return 1 ;
	if( Sys->cnt_1 == 0 ){
		if( Sys->cnt_4 < 3 ) mode = 1 ;
		else mode = 2 ;
		if( CheckDemoCut( mode ) ) Sys->r_no_7 = 3 ;
	}
	if( !Sys->demo_cut_flag ){
		Work_move( 5 ) ;
		Work_move( 3 ) ;
		Work_move( 6 ) ;
	}
	GameTransSet( scene_disp_c ) ;
	return 0 ;
}

/* the talk's kind, its camera and lines, and its files; none once skipped */
static void dm23_init( void )
{
	if( Sys->demo_cut_flag ){
		Sys->r_no_7 = 0 ;
		return ;
	}
	Sys->r_no_7 ++ ;
	Sys->cnt_5 = Sys->cnt_6 = Sys->cnt_2 = Sys->cnt_3 = Sys->cnt_4 = 0 ;
	if( Sys->boss_talk_no == 0 ) Sys->cnt_1 = 1 ;
	else if( Sys->boss_talk_no == 1 ) Sys->cnt_1 = 2 ;
	else Sys->cnt_1 = 0 ;
	Sys->no_attend_flag = 1 ;
	Sys->name_entry_off = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	dm23_cam_init() ;
	dm23_mes_init() ;
	ending_sl_vo_work_init() ;
	country_file2_load() ;
	scene_sound_load( 0 ) ;
	scene_file_set( SCENE_TALK_3 ) ;
}

/* once the files are in: the models, the song in the later kinds, the fade in and the narrator */
static void dm23_wait( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_7 ++ ;
	dm23_work_set() ;
	if( Sys->cnt_1 ){
		sdStreamStopN() ;
#ifdef TARGET_DC
		bgm_load( BGM_END2 ) ;
#else
		bgm_req( BGM_END2 ) ;
#endif
	}
	screen_fade_set( -1, 20, SCREEN_FADE_IN ) ;
	if( talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4].na >= 0 ){
		CpSnd_sl_vo_Req( talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4].na, 8, 0 ) ;
	}
}

/* the camera's keys, to the last */
static void dm23_move( void )
{
	if( -- Sys->cnt_2 <= 0 ){
		Sys->cnt_4 ++ ;
		Sys->cnt_2 = talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4].time ;
		if( talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4].fade ){
			if( Sys->cnt_1 == 0 ){
				screen_fade_set( 0xffff0000, 175, SCREEN_FADE_OUT ) ;
				sdStreamFadeOutN( 191 ) ;
			} else {
				screen_fade_set( 0xffff0000, 60, SCREEN_FADE_OUT ) ;
				sdStreamFadeOutN( 60 ) ;
			}
			ending_sl_vo_init( 0, 2, 60 ) ;
		}
		if( talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4].na >= 0 ){
			CpSnd_sl_vo_Req( talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4].na, 8, 0 ) ;
		}
		if( Sys->cnt_2 == -1 ){
			Sys->r_no_7 ++ ;
			return ;
		}
	}
	ending_sl_vo_move() ;
	dm23_cam_move() ;
	dm23_mes_move() ;
}

/* the fade out: the talk marked seen if it ran to its end in the first kind, the music stopped
   otherwise, the models freed */
static void dm23_exit( void )
{
	if( screen_fade_ck() ) return ;
	if( Sys->demo_cut_flag && Sys->cnt_1 == 0 ){
		if( Sys->cnt_4 < 3 ) Sys->bgm_noreq_flag = 1 ;
		else {
			Sys->bgm_noreq_flag = 0 ;
			sdStreamStopN() ;
		}
	} else {
		sdStreamStopN() ;
		Sys->bgm_noreq_flag = 0 ;
	}
	Sys->r_no_7 = 0 ;
	Sys->cnt_1 = Sys->cnt_5 = Sys->cnt_6 = Sys->cnt_2 = Sys->cnt_3 = Sys->cnt_4 = 0 ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 3 ) ;
}

/****************************************************************/
/*			The camera											*/
/****************************************************************/
static void dm23_cam_init( void )
{
	TALK3_CAM_KEY *key ;
	CAM_WORK *cam ;
	Sint16 pos, tgt, time ;

	Sys->cnt_4 = 0 ;
	key = &talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4] ;
	pos = key->pos ;
	tgt = key->tgt ;
	time = key->time ;
	cam = cam_w ;
	cam->pos = talk3_cam_pos[pos] ;
	cam->tar = talk3_cam_tgt[tgt] ;
	if( 0 ) cam->tar = talk3_cam_tgt[tgt] ;	/* left out of the build */
	Sys->cnt_2 = time ;
}

static void dm23_cam_move( void )
{
	TALK3_CAM_KEY *key, *old ;
	Sint32 n, t ;
	int j, i ;
	VEC3 *tbl ;

	old = &talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4 - 1] ;
	key = &talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4] ;
	n = key->time ;
	t = key->time - Sys->cnt_2 ;
	if( key->jump ){
		cam_w[0].pos = talk3_cam_pos[key->pos] ;
		cam_w[0].tar = talk3_cam_tgt[key->tgt] ;
		return ;
	}
	if( old->pos != key->pos ){
		i = old->pos ;
		j = key->pos ;
		tbl = talk3_cam_pos ;
		cam_w[0].pos = dm23_calc_point3( &tbl[i], &tbl[j], n, t ) ;
	}
	i = old->tgt ;
	j = key->tgt ;
	tbl = talk3_cam_tgt ;
	cam_w[0].tar = dm23_calc_point3( &tbl[i], &tbl[j], n, t ) ;
	dm23_cam_shake_mov() ;
}

/* the point looked at shaken, from one step of the shake to the next every four frames; at a
   key of 2 the shake dies away */
static void dm23_cam_shake_mov( void )
{
	Sint8 x_tbl[8] = { 0, -1, 2, 1, -2, 0, -2, 0 } ;
	Sint8 y_tbl[8] = { 3, -2, -5, 4, -2, 3, -4, 3 } ;
	struct { float x, y ; } from, to ;	/* the shake's steps in x and y */
	Float deg ;	/* the shake's angle, in degrees */
	Float rate ;	/* frames per degree */
	Sint8 n, m ;

	if( talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4].shake == 0 ) return ;
	n = Sys->cnt_2 / 4 % 7 + 1 ;
	n = 8 - n ;
	m = Sys->cnt_2 % 4 ;
	from.x = x_tbl[n - 1] * 0.01f ;
	to.x = x_tbl[n] * 0.01f ;
	from.y = y_tbl[n - 1] * 0.01f ;
	to.y = y_tbl[n] * 0.01f ;
	from.x = dm23_calc_point( from.x, to.x, 4, 4 - m ) ;
	from.y = dm23_calc_point( from.y, to.y, 4, 4 - m ) ;
	if( talk3_cam_key_tbl[Sys->cnt_1][Sys->cnt_4].shake < 2 ){
		cam_w[0].tar.x += from.x ;
		cam_w[0].tar.y = cam_w[0].tar.y + from.y ;
	} else {
		rate = 1.9444444f ;
		deg = Sys->cnt_2 / rate ;
		to.x = nlSin( DEG_ANG( deg ) ) * from.x ;
		to.y = nlSin( DEG_ANG( deg ) ) * from.y ;
		cam_w[0].tar.x += to.x ;
		cam_w[0].tar.y = cam_w[0].tar.y + to.y ;
	}
}

/****************************************************************/
/*			The lines, by the talk's kind						*/
/****************************************************************/
static void dm23_mes_init( void )
{
	Sys->cnt_5 = 0 ;
	Sys->cnt_6 = talk3_msg_tbl[Sys->cnt_1][Sys->cnt_5].time ;
	nfInit( 0 ) ;
}

static void dm23_mes_move( void )
{
	Sint16 line, pos, col ;

	if( Sys->cnt_6 < 0 ) return ;
	if( -- Sys->cnt_6 == 0 ){
		Sys->cnt_5 ++ ;
		Sys->cnt_6 = talk3_msg_tbl[Sys->cnt_1][Sys->cnt_5].time ;
		if( Sys->cnt_6 < 0 ) return ;
	}
	if( talk3_msg_tbl[Sys->cnt_1][Sys->cnt_5].pos >= 0 ){
		line = talk3_msg_tbl[Sys->cnt_1][Sys->cnt_5].no ;
		pos = talk3_msg_tbl[Sys->cnt_1][Sys->cnt_5].pos ;
		if( pos == 1 ) col = 0 ;
		else col = 3 ;
		dm_mes_put00( line, pos, col ) ;
	}
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
/* those of the talk's kind */
static void dm23_work_set( void )
{
	Sint8 list[4] = { 3, 5, 6, 6 } ;
	TALK3_OBJ *obj ;
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; ; i ++ ){
		obj = &talk3_obj_tbl[Sys->cnt_1][i] ;
		if( obj->obj < 0 ) return ;
		if( ( ew = Pull_work( NULL, list[obj->list], 1 ) ) == NULL ) return ;
		TALK3_WK( ew )->obj = obj->obj ;
		ew->jmp_addr = dm23_work_move ;
		ew->id = obj->no ;
		TALK3_WK( ew )->no = i ;
		ew->type = obj->kind ;
		ew->in_screen = 0 ;
		dm23_work_ini( ew ) ;
	}
}

/* at its first key */
static void dm23_work_ini( PLAYER_WORK *ew )
{
	TALK3_OBJ *obj ;
	TALK3_KEY *key ;

	ew->dir = 0 ;
	obj = &talk3_obj_tbl[Sys->cnt_1][TALK3_WK( ew )->no] ;
	key = &talk3_key_tbl[obj->key][ew->dir] ;
	ew->pos = talk3_pos[key->pos] ;
	ew->scale = talk3_scale[key->scale] ;
	ew->rot = talk3_rot[key->rot] ;
	ew->col = talk3_col[key->col] ;
	ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->timer0 = key->time ;
	ew->in_screen = key->disp ;
}

/* by how it moves */
static void dm23_work_move( PLAYER_WORK *ew )
{
	static void ( *dm23_work_move_jp[] )( PLAYER_WORK *ew ) = {
		dm23_work_mov00, dm23_work_mov01, dm23_work_mov02, dm23_work_mov03, dm23_work_mov,
	} ;

	/* a model's bytes: type its routine (dm23_work_move_jp), id its place, dir the key reached */
	dm23_work_move_jp[ew->type]( ew ) ;
}

/* by its keys alone */
static void dm23_work_mov00( PLAYER_WORK *ew )
{
	dm23_work_mov( ew ) ;
}

static void dm23_work_mov01( PLAYER_WORK *ew )
{
	dm23_work_mov( ew ) ;
	switch( ew->dir ){
	}
}

/* and slid from the first of its pair of places to the second at its third key */
static void dm23_work_mov02( PLAYER_WORK *ew )
{
	TALK3_OBJ *obj ;
	TALK3_KEY *key ;
	Sint32 t ;

	dm23_work_mov( ew ) ;
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		/* its pair of places, from the third */
		ew->pos = ew->acc = talk3_pos[ew->id * 2 + 2] ;
		ew->spd = talk3_pos[ew->id * 2 + 1 + 2] ;
		obj = &talk3_obj_tbl[Sys->cnt_1][TALK3_WK( ew )->no] ;
		key = &talk3_key_tbl[obj->key][2] ;
		TALK3_WK( ew )->slide = key->time ;
		break ;
	case 1:
		switch( ew->dir ){
		case 0:
		case 1:
			break ;
		case 2:
			/* the frames gone, read through the fighter's field, then the slide's own */
			t = ew->rate_gy - ew->timer0 ;
			ew->pos = dm23_calc_point3( &ew->acc, &ew->spd, TALK3_WK( ew )->slide, t ) ;
			break ;
		case 3:
			ew->routine_0 ++ ;
			break ;
		}
		break ;
	}
}

/* and swelling and shrinking every other frame */
static void dm23_work_mov03( PLAYER_WORK *ew )
{
	Sint32 size[4] = { 100, 130, 105, 120 } ;
	Sint8 n ;
	float f ;

	dm23_work_mov( ew ) ;
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_SCALE ;
		ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
		break ;
	}
	n = ( ew->timer0 / 2 ) % 4 ;
	f = size[n] * 0.01f ;
	ew->scale.x = ew->scale.y = f ;
}

/* its keys while the talk runs, then freed */
static void dm23_work_mov( PLAYER_WORK *ew )
{
	TALK3_OBJ *obj ;
	TALK3_KEY *key ;

	if( Sys->r_no_7 != 2 ){
		ew->in_screen = 0 ;
		dm23_work_die( ew ) ;
		return ;
	}
	obj = &talk3_obj_tbl[Sys->cnt_1][TALK3_WK( ew )->no] ;
	key = &talk3_key_tbl[obj->key][ew->dir] ;
	ew->in_screen = key->disp ;
	obj = &talk3_obj_tbl[Sys->cnt_1][TALK3_WK( ew )->no] ;
	if( -- ew->timer0 <= 0 ){
		ew->dir ++ ;
		key = &talk3_key_tbl[obj->key][ew->dir] ;
		ew->timer0 = key->time ;
		if( ew->timer0 < 0 ){
			ew->in_screen = 0 ;
			dm23_work_die( ew ) ;
			return ;
		}
		if( key->col == 0 ) ew->draw_type |= OBJ_TRNSL ;
		ew->in_screen = key->disp ;
	}
	dm23_work_calc( ew ) ;
}

static void dm23_work_die( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* at its key, or moved to its place, size, turn and colour from the key before */
static void dm23_work_calc( PLAYER_WORK *ew )
{
	TALK3_OBJ *obj ;
	TALK3_KEY *key, *old ;
	Sint32 n, t ;
	VEC3 *tbl ;

	obj = &talk3_obj_tbl[Sys->cnt_1][TALK3_WK( ew )->no] ;
	key = &talk3_key_tbl[obj->key][ew->dir] ;
	if( key->jump ){
		ew->pos = talk3_pos[key->pos] ;
		ew->scale = talk3_scale[key->scale] ;
		ew->rot = talk3_rot[key->rot] ;
		ew->col = talk3_col[key->col] ;
		return ;
	}
	key = &talk3_key_tbl[obj->key][ew->dir] ;
	old = &talk3_key_tbl[obj->key][ew->dir - 1] ;
	n = key->time ;
	t = key->time - ew->timer0 ;
	if( old->pos != key->pos ){
		tbl = talk3_pos ;
		ew->pos = dm23_calc_point3( &tbl[old->pos], &tbl[key->pos], n, t ) ;
	}
	if( old->scale != key->scale ){
		tbl = talk3_scale ;
		ew->scale = dm23_calc_point3( &tbl[old->scale], &tbl[key->scale], n, t ) ;
	}
	if( old->rot != key->rot ){
		tbl = talk3_rot ;
		ew->rot = dm23_calc_point3( &tbl[old->rot], &tbl[key->rot], n, t ) ;
	}
	if( old->col != key->col ){
		ew->col = dm23_calc_fade( &talk3_col[old->col], &talk3_col[key->col], n, t ) ;
	}
}

/* the place t frames of n from one place to another */
static VEC3 dm23_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
{
	VEC3 v ;

	v.x = dm23_calc_point( from->x, to->x, n, t ) ;
	v.y = dm23_calc_point( from->y, to->y, n, t ) ;
	v.z = dm23_calc_point( from->z, to->z, n, t ) ;
	return v ;
}

/* a colour */
static NLCOLOR dm23_calc_fade( NLCOLOR *from, NLCOLOR *to, Sint32 n, Sint32 t )
{
	NLCOLOR c ;

	c.a = dm23_calc_point( from->a, to->a, n, t ) ;
	c.r = dm23_calc_point( from->r, to->r, n, t ) ;
	c.g = dm23_calc_point( from->g, to->g, n, t ) ;
	c.b = dm23_calc_point( from->b, to->b, n, t ) ;
	return c ;
}

/* and a value */
static float dm23_calc_point( float from, float to, Sint32 n, Sint32 t )
{
	return ( to - from ) / n * t + from ;
}

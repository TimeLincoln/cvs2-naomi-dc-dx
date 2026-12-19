/* Stage 5's models: kind 1's, which grows as it comes in from afar once the round is on and shakes
   the screen as it arrives, the parts set with it that light, move and open as it comes, and the
   ones that turn, bob and run through their models after. */
#include "system.h"
#include "work.h"
#include "effect.h"
#include "se_req.h"
#include "stg_ef.h"
#include "scr.h"

/* a model's number, which the Dreamcast's set routines read as a short */
#ifdef CVS2_REV2
#define OBJ_NO( w )	( ( Sint16 )( w )->rate_x )
#else
#define OBJ_NO( w )	( ( w )->rate_x )
#endif

/* a model's place and where it moves to (spd) */
typedef struct {
	VEC3	pos ;
	VEC3	to ;
} STG5_MOVE ;

/* kind 7's: whether it goes once in, its place, where it moves to, and the z of kind 1's at which
   it dims */
typedef struct {
	Sint8	flag ;
	VEC3	pos ;
	VEC3	to ;
	Float	z ;
} STG5_EF7_DATA ;

/* kind 8's: its place, where it moves to, and the z of kind 1's at which it dims */
typedef struct {
	VEC3	pos ;
	VEC3	to ;
	Float	z ;
} STG5_EF8_DATA ;

/* kind 10's: the x of its parent's at which it starts, its place and where it moves to */
typedef struct {
	VEC3	at ;
	VEC3	pos ;
	VEC3	to ;
} STG5_EF10_DATA ;

/* kind 11's: its model, its place and where it moves to */
typedef struct {
	Sint16	no ;
	VEC3	pos ;
	VEC3	to ;
} STG5_EF11_DATA ;

/* kind 12's: its model and where it moves to */
typedef struct {
	Sint16	no ;
	VEC3	to ;
} STG5_EF12_DATA ;

static void st05_00_move( PLAYER_WORK *ew ) ;
static void st05_01_move( PLAYER_WORK *ew ) ;
static void st05_02_move( PLAYER_WORK *ew ) ;
static void st05_03_move( PLAYER_WORK *ew ) ;
static void st05_04_move( PLAYER_WORK *ew ) ;
static void st05_05_move( PLAYER_WORK *ew ) ;
static void st05_06_move( PLAYER_WORK *ew ) ;
static void st05_07_move( PLAYER_WORK *ew ) ;
static void st05_08_move( PLAYER_WORK *ew ) ;
static void st05_09_move( PLAYER_WORK *ew ) ;
static void st05_0A_move( PLAYER_WORK *ew ) ;
static void st05_0B_move( PLAYER_WORK *ew ) ;
static void st05_0C_move( PLAYER_WORK *ew ) ;
static void st05_0D_move( PLAYER_WORK *ew ) ;
static void st05_0E_move( PLAYER_WORK *ew ) ;
static void st05_0F_move( PLAYER_WORK *ew ) ;
static void st05_10_move( PLAYER_WORK *ew ) ;
static void st05_11_move( PLAYER_WORK *ew ) ;
static void st05_12_move( PLAYER_WORK *ew ) ;
static Sint8 color_add( PLAYER_WORK *ew, Sint16 time, Float at, Float now ) ;
static Sint8 color_sub( PLAYER_WORK *ew, Sint16 time, Float at, Float now ) ;
static void st05_01_pull_sub( PLAYER_WORK *ew ) ;
static void st05_01_pull_sub2( PLAYER_WORK *ew ) ;
static void st05_01_pull_sub3( Sint8 no, PLAYER_WORK *ew ) ;
static void st05_01_pull_sub4( PLAYER_WORK *ew ) ;
static void st05_01_pull_sub5( PLAYER_WORK *ew ) ;
static void st05_01_pull_sub6( PLAYER_WORK *ew ) ;
static void st05_01_pull_sub7( PLAYER_WORK *ew ) ;
static void st05_05_pull_sub( PLAYER_WORK *ew ) ;
static void st05_05_pull_sub2( void ) ;
static void st05_03_pull_sub( PLAYER_WORK *ew ) ;
static void st05_10_pull_sub( void ) ;

/* places and turns: none, kind 14's three turns, and kind 17's place */
static VEC3 stg5_vec[5] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 50.0f, 0.0f },
	{ 7.0f, -28.0f, -15.0f },
	{ -3.0f, -15.0f, 14.0f },
	{ -10.2667f, 50.6226f, -0.3427f },
} ;

/* colours: white, kind 12's three, and kind 13's second model's */
static NLCOLOR stg5_col[5] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.45f, 0.45f, 0.42f },
	{ 1.0f, 0.47f, 0.47f, 0.45f },
	{ 1.0f, 0.4f, 0.4f, 0.3f },
	{ 1.0f, 0.4f, 0.6f, 1.0f },
} ;

/****************************************************************/
/*			A stage 5 model's frame, by its kind				*/
/****************************************************************/
void st05_wk_move( PLAYER_WORK *ew )
{
	static void ( *st05_wk_jmp_tbl[19] )( PLAYER_WORK *ew ) = {
		st05_00_move, st05_01_move, st05_02_move, st05_03_move, st05_04_move,
		st05_05_move, st05_06_move, st05_07_move, st05_08_move, st05_09_move,
		st05_0A_move, st05_0B_move, st05_0C_move, st05_0D_move, st05_0E_move,
		st05_0F_move, st05_10_move, st05_11_move, st05_12_move,
	} ;

	/* a stage effect's bytes: type its routine (st05_wk_jmp_tbl); type0, dir and id its routine's own (id a swing's number) */
	st05_wk_jmp_tbl[ew->type]( ew ) ;
}

/* kind 8's bob, over 192 frames */
static Float stg5_bob[8] = {
	0.0f, 1.0f, -1.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.0f,
} ;

/* the models run through by stg_mdlmove_calc */
static Sint16 stg5_key4[4] = { 0, 1, 2, 3, } ;

/* kind 14's three swings, by id, and their lengths */
static Float stg5_swing0[16] = {
	0.0f, -4.0f, -7.0f, 0.0f, 4.0f, 7.0f, 4.0f, -1.0f,
	7.0f, 3.0f, -2.0f, -6.0f, 1.0f, -3.0f, 1.0f, -1.0f,
} ;
static Float stg5_swing1[16] = {
	7.0f, -3.0f, 8.0f, 11.0f, 10.0f, 8.0f, 0.0f, -1.0f,
	10.0f, 7.0f, 8.0f, 0.0f, -3.0f, 9.0f, 7.0f, 11.0f,
} ;
static Float stg5_swing2[16] = {
	-3.0f, 1.0f, -6.0f, -2.0f, -6.0f, -1.0f, 1.0f, 0.0f,
	-6.0f, -4.0f, 0.0f, 1.0f, -1.0f, -6.0f, 0.0f, -4.0f,
} ;
static Float *stg5_swing[3] = { stg5_swing0, stg5_swing1, stg5_swing2, } ;
static Sint32 stg5_swing_time[3] = { 320, 448, 576, } ;

/* kind 15's animations, by dir: each frame's length and model, and how many frames */
static Sint16 stg5_anim0[2] = { 300, 229, } ;
static Sint16 *stg5_anim[1] = { stg5_anim0, } ;
static Sint8 st05_0f_num[1] = { 1, } ;

/* kind 16's bob, over 16 frames, and kind 17's rock, over 168 */
static Float st05_s215_pos[4] = {
	0.0f, 0.5f, 0.0f, -0.5f,
} ;
static Float st05_s216_ang[7] = {
	0.0f, 1.0f, 2.0f, 1.0f, 0.0f, -1.0f, -2.0f,
} ;

static Sint16 stg5_key4b[4] = { 0, 1, 2, 3, } ;	/* not read */

/* the parts set with kind 1's: each one's model, and whether it goes once in */
static Sint8 stg5_part[10][2] = {
	{ 1, 0 }, { 2, 0 }, { 3, 1 }, { 4, 0 }, { 6, 0 },
	{ 7, 0 }, { 8, 0 }, { 9, 0 }, { 10, 1 }, { 11, 1 },
} ;

/* kind 3's, and kind 4's pair */
static STG5_MOVE stg5_ef3[2] = {
	{ { 44.293f, 55.77f, -189.359f }, { -46.068f, 55.77f, -178.264f } },
	{ { 36.977f, 52.556f, -248.947f }, { -53.385f, 52.556f, -237.852f } },
} ;
static STG5_MOVE stg5_ef4[2] = {
	{ { 0.0f, 0.0f, 0.0f }, { -11.787f, 55.77f, -182.359f } },
	{ { 0.0f, 0.0f, 0.0f }, { -39.707f, 55.77f, -179.379f } },
} ;

static Sint8 stg5_no6[10] = { 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, } ;	/* not read */

/* kind 6's: the z of kind 1's at which each dims, and the height the first five move to */
static Float stg5_z6[10] = {
	-700.0f, -677.0f, -640.0f, -581.0f, -528.0f, -480.0f, -425.0f, -360.0f,
	-310.0f, -250.0f,
} ;
static Float stg5_y6[5] = {
	-564.0f, -500.0f, -380.0f, -260.0f, -145.0f,
} ;

static STG5_EF7_DATA stg5_ef7[24] = {
	{ 0, { 26.099f, 0.0f, -171.579f }, { 26.099f, 0.0f, -171.579f }, -210.0f },
	{ 1, { 66.933f, 0.0f, -177.704f }, { 72.933f, -10.0f, -175.704f }, -210.0f },
	{ 0, { 25.735f, 0.0f, -144.539f }, { 25.735f, -1.0f, -144.539f }, -170.0f },
	{ 0, { 52.373f, 0.0f, -148.184f }, { 56.373f, 0.0f, -147.184f }, -170.0f },
	{ 0, { 52.417f, 0.0f, -125.482f }, { 54.417f, 0.0f, -124.482f }, -170.0f },
	{ 0, { 69.012f, 0.0f, -150.304f }, { 75.012f, -3.0f, -146.304f }, -170.0f },
	{ 1, { 76.575f, 0.0f, -124.774f }, { 115.575f, -6.0f, -115.774f }, -170.0f },
	{ 0, { 33.918f, 0.0f, -94.628f }, { 33.918f, 0.0f, -94.628f }, -130.0f },
	{ 0, { 58.3f, 0.0f, -99.252f }, { 61.3f, -4.0f, -98.252f }, -130.0f },
	{ 0, { 64.587f, 0.0f, -81.139f }, { 67.587f, 0.0f, -79.139f }, -110.0f },
	{ 1, { 79.11f, 0.0f, -105.15f }, { 131.11f, 0.0f, -93.15f }, -130.0f },
	{ 1, { 81.72f, 0.0f, -85.519f }, { 85.72f, -5.0f, -84.519f }, -130.0f },
	{ 0, { 32.667f, 0.0f, -67.004f }, { 33.666f, -3.0f, -66.004f }, -95.0f },
	{ 0, { 37.492f, 0.0f, -48.922f }, { 38.492f, -2.0f, -46.922f }, -95.0f },
	{ 0, { 52.052f, 0.0f, -38.853f }, { 54.052f, -1.0f, -36.853f }, -95.0f },
	{ 0, { 67.047f, 0.0f, -49.179f }, { 70.147f, -3.0f, -46.179f }, -95.0f },
	{ 0, { 73.112f, 0.0f, -26.018f }, { 77.112f, -1.0f, -22.013f }, -95.0f },
	{ 1, { 87.902f, 0.0f, -38.296f }, { 120.902f, 0.0f, -15.296f }, -95.0f },
	{ 1, { 80.833f, 0.0f, -67.571f }, { 85.833f, -7.0f, -61.571f }, -50.0f },
	{ 0, { 5.571f, 0.0f, 19.609f }, { 7.571f, 0.0f, 21.609f }, 50.0f },
	{ 0, { 23.131f, 0.0f, 49.844f }, { 26.131f, 0.0f, 52.844f }, 50.0f },
	{ 0, { 70.565f, 0.0f, 20.68f }, { 74.565f, 0.0f, 23.68f }, -50.0f },
	{ 0, { 50.265f, 0.0f, -10.634f }, { 53.265f, -0.5f, -7.634f }, -50.0f },
	{ 0, { 73.952f, 0.0f, -9.642f }, { 82.952f, 0.0f, -3.642f }, -50.0f },
} ;

static STG5_EF8_DATA stg5_ef8[3] = {
	{ { 47.405f, 0.0f, -539.222f }, { 89.405f, 0.0f, -539.222f }, -1.0f },
	{ { 84.561f, 0.0f, -245.659f }, { 116.561f, -3.0f, -245.659f }, -1.0f },
	{ { 97.209f, 0.0f, -128.794f }, { 149.209f, 0.0f, -116.794f }, -1.0f },
} ;

/* kind 9's two, its two more, and the two kind 10's on each of those */
static STG5_MOVE stg5_ef9a[2] = {
	{ { 59.3f, 54.689f, -45.76f }, { 29.229f, 7.825f, -39.526f } },
	{ { 60.58f, 56.324f, -45.98f }, { 30.506f, 9.457f, -39.746f } },
} ;
static STG5_MOVE stg5_ef9b[2] = {
	{ { 50.176f, 47.119f, -167.42f }, { 17.087f, 2.988f, -162.595f } },
	{ { 51.47f, 48.76f, -167.604f }, { 18.368f, 4.637f, -162.779f } },
} ;
static STG5_EF10_DATA stg5_ef10[4] = {
	{ { 42.534f, 36.926f, -166.306f }, { 55.272f, 53.915f, -168.163f }, { 29.825f, 19.976f, -164.452f } },
	{ { 29.825f, 19.976f, -164.452f }, { 56.568f, 55.556f, -168.347f }, { 42.534f, 36.926f, -166.306f } },
	{ { 43.826f, 38.571f, -166.49f }, { 56.568f, 55.556f, -168.347f }, { 31.11f, 21.622f, -164.636f } },
	{ { 31.11f, 21.622f, -164.636f }, { 56.568f, 55.556f, -168.347f }, { 43.826f, 38.571f, -166.49f } },
} ;

/* kind 11's three, and the second ones on the first two */
static STG5_EF11_DATA stg5_ef11[5] = {
	{ 62, { 68.051f, 21.152f, -175.074f }, { -83.713f, 29.78f, 14.417f } },
	{ 77, { 93.006f, 23.204f, -94.368f }, { -34.599f, 58.515f, -159.58f } },
	{ 92, { 85.155f, 84.931f, -68.739f }, { -51.449f, 48.913f, -111.47f } },
	{ 98, { 68.051f, 21.152f, -175.074f }, { 20.725f, 23.948f, -115.958f } },
	{ 101, { 93.006f, 23.204f, 94.368f }, { 27.11f, 41.411f, -127.893f } },
} ;

/* kind 12's, by kind 11's: four, four and one */
static STG5_EF12_DATA stg5_ef12[9] = {
	{ 65, { -70.671f, 27.889f, -1.867f } },
	{ 68, { -42.215f, 24.921f, -37.397f } },
	{ 71, { -13.759f, 22.6531f, -72.927f } },
	{ 74, { 28.924f, 20.876f, -126.221f } },
	{ 80, { -25.648f, 55.421f, -154.995f } },
	{ 83, { 22.204f, 39.979f, -130.54f } },
	{ 86, { 34.167f, 36.669f, -124.426f } },
	{ 89, { 70.056f, 28.438f, -106.085f } },
	{ 95, { 9.91f, 62.54f, -92.278f } },
} ;
static VEC3 stg5_pos12[3] = {
	{ 64.48f, 20.208f, -170.61f },
	{ 87.999f, 24.097f, -96.892f },
	{ 121.041f, 93.443f, -57.513f },
} ;
static VEC3 stg5_to12[3] = {
	{ 28.924f, 20.876f, -126.221f },
	{ 34.167f, 36.669f, -124.426f },
	{ 67.449f, 78.713f, -70.559f },
} ;
static Uint8 stg5_n12[3] = { 4, 4, 1, } ;

/* kind 16's two */
static STG5_MOVE stg5_ef16[2] = {
	{ { 84.08f, 56.5f, -204.66f }, { -1.8f, 56.5f, -190.44f } },
	{ { 84.08f, 56.5f, -266.28f }, { -8.6f, 56.5f, -251.0f } },
} ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st05_00_move( PLAYER_WORK *ew )
{
	ew->in_screen = 1 ;
}

/*==============================================================*/
/*			Kind 1's sound, again when the stage's look changes	*/
/*==============================================================*/
static void ship_se_req( PLAYER_WORK *ew )
{
	if( ew->rate_y != Sys->round ){
		ew->rate_y = Sys->round ;
		CpSnd_sw_vo_Req( ew, 8 ) ;
		CpSnd_st_pan_Req( ew, 8, 8 ) ;
	}
}

/*==============================================================*/
/*			Kind 1: comes in from afar over 1020 frames once	*/
/*			the round is on, growing to its size, and shakes	*/
/*			the screen as it arrives; its sound louder as it	*/
/*			nears												*/
/*==============================================================*/
static void st05_01_move( PLAYER_WORK *ew )
{
	Float vol ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->scale.x = ew->scale.y = ew->scale.z = 0.1f ;
		st05_01_pull_sub( ew ) ;
		st05_01_pull_sub2( ew ) ;
		st05_01_pull_sub4( ew ) ;
		st05_01_pull_sub5( ew ) ;
		st05_01_pull_sub6( ew ) ;
		st05_01_pull_sub7( ew ) ;
		ew->spd.z = -ew->pos.z / 1020.0f ;
		ew->spd.y = ( 1.0f - ew->scale.x ) / 1020.0f ;
		ew->timer1 = 1020 ;
		ew->timer0 = 127 ;
		ew->utimer = 0 ;
		ew->rate_y = -1 ;
		break ;
	case 1 :
		if( scroll_work.timer0 < 0 ){
			ew->routine_0 ++ ;
			ship_se_req( ew ) ;
		}
		break ;
	case 2 :
		ship_se_req( ew ) ;
		ew->timer1 -- ;
		ew->scale.x = ew->scale.x + ew->spd.y ;
		ew->scale.y = ew->scale.y + ew->spd.y ;
		ew->scale.z = ew->scale.z + ew->spd.y ;
		ew->pos.z = ew->pos.z + ew->spd.z ;
		if( ew->timer1 <= 654 ){
			ew->routine_0 ++ ;
			cam_shake_set( 5 ) ;
			CpSnd_sw_vo_Req( ew, 12 ) ;
		}
		if( -- ew->timer0 < 0 ){
			ew->timer0 = 145 ;
			ew->utimer ++ ;
			CpSnd_st_pan_Req( ew, 8, ew->utimer + 8 ) ;
		}
		break ;
	case 3 :
		ship_se_req( ew ) ;
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ){
			ew->routine_0 ++ ;
			ew->pos.z = 0.0f ;
			ew->scale.x = 1.0f ;
			ew->scale.y = 1.0f ;
			ew->scale.z = 1.0f ;
		} else {
			ew->pos.z = ew->pos.z + ew->spd.z ;
			ew->scale.x = ew->scale.x + ew->spd.y ;
			ew->scale.y = ew->scale.y + ew->spd.y ;
			ew->scale.z = ew->scale.z + ew->spd.y ;
		}
		if( -- ew->timer0 < 0 ){
			ew->timer0 = 145 ;
			ew->utimer ++ ;
			CpSnd_st_pan_Req( ew, 8, ew->utimer + 8 ) ;
		}
		break ;
	case 4 :
		break ;
	}
	if( ( ew->timer1 & 7 ) == 0 ){
		if( ew->pos.z > -1024.0f ){
			vol = -ew->pos.z ;
			vol = ( 1023.0f - vol ) / 8.0f ;
		}
		else vol = 0.0f ;
		CpSnd_st_vol_Req( ew, 8, vol ) ;
	}
}

/*==============================================================*/
/*			Kind 2: a part of kind 1's, with it; those with		*/
/*			type0 gone once it is in							*/
/*==============================================================*/
static void st05_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->pos = w->pos ;
	ew->scale = w->scale ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		if( w->routine_0 >= 4 ){
			ew->routine_0 ++ ;
			if( ew->type0 ){
				ew->in_screen = 0 ;
				ew->routine_0 ++ ;
			}
		}
		break ;
	case 2 :
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: moves in x and z over 240 frames once kind	*/
/*			1's is in, and sets kind 16's						*/
/*==============================================================*/
static void st05_03_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		if( w->routine_0 >= 4 ){
			ew->routine_0 ++ ;
			ew->in_screen = 1 ;
			ew->timer0 = 240 ;
			ew->scale.x = ( ew->spd.x - ew->pos.x ) / ew->timer0 ;
			ew->scale.z = ( ew->spd.z - ew->pos.z ) / ew->timer0 ;
		}
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			st05_03_pull_sub( ew ) ;
		} else {
			ew->pos.x = ew->pos.x + ew->scale.x ;
			ew->pos.z = ew->pos.z + ew->scale.z ;
		}
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 4: dims to its colour once kind 1's comes in,	*/
/*			when its parent passes it							*/
/*==============================================================*/
static void st05_04_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		break ;
	case 1 :
		if( w->routine_0 >= 1 ){
			ew->routine_0 ++ ;
			ew->acc.x = 0.6f ;
			ew->acc.y = 0.7f ;
			ew->acc.z = 0.9f ;
		}
		break ;
	case 2 :
		if( color_sub( ew, 10, ew->spd.x, w->pos.x ) ) ew->routine_0 ++ ;
		break ;
	case 3 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 5: with kind 1's until it is in, then set in	*/
/*			its own place and turned over 360 frames, setting	*/
/*			kinds 9 to 12										*/
/*==============================================================*/
static void st05_05_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		if( w->routine_0 >= 4 ){
			ew->routine_0 ++ ;
			ew->pos.x = 61.884f ;
			ew->pos.y = 11.804f ;
			ew->pos.z = -107.959f ;
			ew->rate_x = 5 ;
			ew->obj_no = ew->rate_x ;
			ew->obj = stage_head->obj[( Sint16 )ew->rate_x] ;
			ew->timer0 = 360 ;
			ew->acc.x = 9.365f / 360.0f ;
			ew->acc.y = -5.0f / 360.0f ;
			ew->acc.z = 92.4f / 360.0f ;
			st05_05_pull_sub( ew ) ;
			CpSnd_sw_vo_Req( ew, 9 ) ;
		} else {
			ew->pos = w->pos ;
			ew->scale = w->scale ;
		}
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			st05_05_pull_sub2() ;
			CpSnd_sw_vo_Req( ew, 10 ) ;
		} else {
			ew->rot.x = ew->rot.x + ew->acc.x ;
			ew->rot.y = ew->rot.y + ew->acc.y ;
			ew->rot.z = ew->rot.z + ew->acc.z ;
		}
		break ;
	case 3 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 6: dims as kind 1's passes the z in its		*/
/*			spd, and those with type0 light again as it	*/
/*			passes the one in spd.y							*/
/*==============================================================*/
static void st05_06_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->acc.x = 0.4f ;
		ew->acc.y = 0.55f ;
		ew->acc.z = 0.75f ;
	case 1 :
		if( color_sub( ew, 80, w->pos.z, ew->spd.z ) ){
			if( ew->type0 == 0 ) ew->routine_0 = 3 ;
			else {
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
			}
		}
		break ;
	case 2 :
		if( color_add( ew, 80, w->pos.z, ew->spd.y ) ) ew->routine_0 ++ ;
		break ;
	case 3 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: moves to its spd over 50 frames as kind	*/
/*			1's nears, and dims as it passes the z in its		*/
/*			scale.z; those with type0 go once it is in		*/
/*==============================================================*/
static void st05_07_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->acc.x = 0.4f ;
		ew->acc.y = 0.55f ;
		ew->acc.z = 0.75f ;
	case 1 :
		if( w->routine_0 >= 3 ){
			ew->routine_0 ++ ;
			ew->timer0 = 50 ;
			ew->spd.x = ( ew->spd.x - ew->pos.x ) / ew->timer0 ;
			ew->spd.y = ( ew->spd.y - ew->pos.y ) / ew->timer0 ;
			ew->spd.z = ( ew->spd.z - ew->pos.z ) / ew->timer0 ;
		}
		break ;
	case 2 :
		if( color_sub( ew, 80, w->pos.z, ew->scale.z ) ){
			ew->routine_0 ++ ;
		} else if( ew->timer0 ){
			ew->timer0 -- ;
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
		}
		break ;
	case 3 :
		if( ew->type0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		break ;
	case 4 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 8: moves to its spd over 340 frames as kind	*/
/*			1's comes, bobs, and goes as it passes the z in its	*/
/*			scale.z												*/
/*==============================================================*/
static void st05_08_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Float y ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		if( w->routine_0 >= 2 ){
			ew->routine_0 ++ ;
			ew->timer0 = 340 ;
			ew->spd.x = ( ew->spd.x - ew->pos.x ) / ew->timer0 ;
			ew->spd.y = ( ew->spd.y - ew->pos.y ) / ew->timer0 ;
			ew->spd.z = ( ew->spd.z - ew->pos.z ) / ew->timer0 ;
		}
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->spd = ew->pos ;
			ew->timer0 = 0 ;
			ew->timer1 = 80 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
		}
		break ;
	case 3 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_0 ++ ;
		} else {
			if( ++ ew->timer0 >= 192 ) ew->timer0 = 0 ;
			y = stg_tblmove_calc( stg5_bob, 192, ew->timer0, 8 ) ;
			ew->pos.y = y + ew->spd.y ;
		}
		break ;
	case 4 :
		if( w->pos.z < ew->scale.z ) break ;
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		break ;
	case 5 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 9: moves to its spd over 360 frames, and	*/
/*			takes its second model								*/
/*==============================================================*/
static void st05_09_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 360 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			switch( ew->rate_x ){
			case 56 :
				ew->rate_x = 54 ;
				ew->obj_no = ew->rate_x ;
				ew->obj = stage_head->obj[( Sint16 )ew->rate_x] ;
				break ;
			case 57 :
				ew->rate_x = 55 ;
				ew->obj_no = ew->rate_x ;
				ew->obj = stage_head->obj[( Sint16 )ew->rate_x] ;
				break ;
			}
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
		}
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 10: on kind 9's; moves to its spd once its	*/
/*			parent passes the x in its acc, in the time its	*/
/*			parent has left										*/
/*==============================================================*/
static void st05_0A_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		if( w->pos.x > ew->acc.x ) break ;
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = w->timer0 - 1 ;
		ew->spd.x = ( ew->spd.x - ew->pos.x ) / ew->timer0 ;
		ew->spd.y = ( ew->spd.y - ew->pos.y ) / ew->timer0 ;
		ew->spd.z = ( ew->spd.z - ew->pos.z ) / ew->timer0 ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ) ew->routine_0 ++ ;
		else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
		}
		break ;
	case 2 :
		if( w->routine_0 >= 2 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: moves to its spd over 20 frames, then	*/
/*			runs through its models until kind 14's swing is	*/
/*			set; the second ones follow the first's				*/
/*==============================================================*/
static void st05_0B_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	Sint16 no ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 20 ;
		ew->spd.x = ( ew->spd.x - ew->pos.x ) / ew->timer0 ;
		ew->spd.y = ( ew->spd.y - ew->pos.y ) / ew->timer0 ;
		ew->spd.z = ( ew->spd.z - ew->pos.z ) / ew->timer0 ;
		CpSnd_sw_vo_Req( ew, 11 ) ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->timer1 = 0 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
		}
		break ;
	case 2 :
		if( ew->timer1 ){
			ew->routine_0 ++ ;
			ew->timer0 = 0 ;
			if( ew->type0 == 1 ) CpSnd_sw_vo_Req( ew, 13 ) ;
		}
		break ;
	case 3 :
		if( ew->dir ){
			w = ew->master_add ;
			if( w->routine_0 >= 4 ) ew->routine_0 ++ ;
			else {
				no = w->utimer ;
				no = no + ( Sint16 )ew->rate_x ;
				ew->obj_no = no ;
				ew->obj = stage_head->obj[no] ;
			}
		} else {
			if( ++ ew->timer0 >= 24 ) ew->routine_0 ++ ;
			else {
				no = stg_mdlmove_calc( stg5_key4, 24, ew->timer0, 3 ) ;
				ew->utimer = no ;
				no += ( Sint16 )ew->rate_x ;
				ew->obj_no = no ;
				ew->obj = stage_head->obj[no] ;
			}
		}
		break ;
	case 4 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 12: on kind 14's; moves to its spd over 50	*/
/*			frames as kind 5's turns, lighting, runs through	*/
/*			its models and then swings with its parent			*/
/*==============================================================*/
static void st05_0C_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *ww = w->master_add ;
	Sint16 no ;

	switch( ew->routine_0 ){
	case 0 :
		if( ww->routine_0 >= 2 ){
			ew->routine_0 ++ ;
			ew->in_screen = 1 ;
			ew->timer0 = 50 ;
			ew->spd.x = ( ew->spd.x - ew->pos.x ) / ew->timer0 ;
			ew->spd.y = ( ew->spd.y - ew->pos.y ) / ew->timer0 ;
			ew->spd.z = ( ew->spd.z - ew->pos.z ) / ew->timer0 ;
		}
		break ;
	case 1 :
		color_add( ew, 10, ew->acc.x, ew->pos.x ) ;
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		ew->pos.x = ew->pos.x + ew->spd.x ;
		ew->pos.y = ew->pos.y + ew->spd.y ;
		ew->pos.z = ew->pos.z + ew->spd.z ;
		break ;
	case 2 :
		if( ++ ew->timer0 >= 24 ) ew->routine_0 ++ ;
		else {
			no = stg_mdlmove_calc( stg5_key4, 24, ew->timer0, 3 ) ;
			no += ( Sint16 )ew->rate_x ;
			ew->obj_no = no ;
			ew->obj = stage_head->obj[no] ;
		}
		break ;
	case 3 :
		ew->rot.x = w->rot.x ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 13: with kind 1's, gone with those of type0	*/
/*			once it is in										*/
/*==============================================================*/
static void st05_0D_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		if( w->routine_0 >= 4 ){
			ew->routine_0 ++ ;
			if( ew->type0 ){
				ew->in_screen = 0 ;
				ew->routine_0 ++ ;
			}
		}
		break ;
	case 2 :
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 14: on kind 11's, unseen; once kind 11's has	*/
/*			moved it lets it and its second one run through		*/
/*			their models, then swings on x by its id		*/
/*==============================================================*/
static void st05_0E_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		if( w->routine_0 >= 2 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
			ew->timer0 = 50 ;
		}
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			w->timer1 = 1 ;
			if( ew->id != 2 ){
				w = ew->ef_w ;
				w->timer1 = 1 ;
			}
			ew->timer0 = 24 ;
		}
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 > 0 ) break ;
		ew->routine_0 ++ ;
	case 3 :
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
	case 4 :
		if( ++ ew->timer0 >= stg5_swing_time[ew->id] ){
			ew->routine_0 -- ;
			break ;
		}
		ew->rot.x = stg_tblmove_calc( stg5_swing[ew->id], stg5_swing_time[ew->id], ew->timer0, 16 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 15's animation: its next frame's model, once	*/
/*			its frame is done									*/
/*==============================================================*/
static void st05_0f_model_move( PLAYER_WORK *ew )
{
	Sint16 *p ;

	ew->timer0 -- ;
	if( ew->timer0 > 0 ) return ;
	ew->timer1 ++ ;
	if( ew->timer1 >= ew->routine_3 ) ew->timer1 = 0 ;
	p = stg5_anim[ew->dir] ;
	p += ew->timer1 * 2 ;
	ew->timer0 = *p ++ ;
	ew->rate_x = *p ;
	ew->obj_no = ew->rate_x ;
	ew->obj = stage_head->obj[( Sint16 )ew->rate_x] ;
}

/*==============================================================*/
/*			Kind 15: through its animation (dir)				*/
/*==============================================================*/
static void st05_0F_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->routine_2 = 0 ;
		ew->timer1 = 0 ;
		ew->timer0 = 0 ;
		ew->routine_3 = st05_0f_num[ew->dir] ;
	case 1 :
		st05_0f_model_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 16: after its wait (routine_2), moves in x and	*/
/*			z in its time (timer0), bobbing; the first sets		*/
/*			kind 17's											*/
/*==============================================================*/
static void st05_10_move( PLAYER_WORK *ew )
{
	Float y ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_2 -- ;
		if( ew->routine_2 > 0 ) break ;
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer1 = 0 ;
		ew->spd.x = ( ew->spd.x - ew->pos.x ) / ew->timer0 ;
		ew->spd.z = ( ew->spd.z - ew->pos.z ) / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			if( ew->type0 == 0 ) st05_10_pull_sub() ;
			break ;
		}
		ew->pos.x = ew->pos.x + ew->spd.x ;
		ew->pos.z = ew->pos.z + ew->spd.z ;
		ew->timer1 ++ ;
		if( ew->timer1 >= 16 ) ew->timer1 = 0 ;
		y = stg_tblmove_calc( st05_s215_pos, 16, ew->timer1, 4 ) ;
		ew->pos.y = y + ew->spd.y ;
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 17: rises to its spd.y over 120 frames,		*/
/*			then rocks on x										*/
/*==============================================================*/
static void st05_11_move( PLAYER_WORK *ew )
{
	Float x ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 120 ;
		ew->timer1 = 0 ;
		ew->spd.y = ( ew->spd.y - ew->pos.y ) / ew->timer0 ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else ew->pos.y = ew->pos.y + ew->spd.y ;
		break ;
	case 2 :
		ew->timer1 ++ ;
		if( ew->timer1 >= 168 ) ew->timer1 = 0 ;
		x = stg_tblmove_calc( st05_s216_ang, 168, ew->timer1, 7 ) ;
		ew->rot.x = x + ew->spd.y ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 18: on kind 17's, rocking with it and running	*/
/*			through its models									*/
/*==============================================================*/
static void st05_12_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 no ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		ew->rot.x = w->rot.x ;
		if( ew->dir ){
			if( ++ ew->timer0 >= 30 ) ew->timer0 = 0 ;
			no = stg_mdlmove_calc( stg5_key4, 30, ew->timer0, 3 ) ;
		} else {
			if( ++ ew->timer0 >= 40 ) ew->timer0 = 0 ;
			no = stg_mdlmove_calc( stg5_key4, 40, ew->timer0, 4 ) ;
		}
		no += ( Sint16 )ew->rate_x ;
		ew->obj_no = no ;
		ew->obj = stage_head->obj[no] ;
		break ;
	}
}

/*==============================================================*/
/*			A model's colour up to white in time frames, once	*/
/*			now is no longer past at; 1 when it is done			*/
/*==============================================================*/
static Sint8 color_add( PLAYER_WORK *ew, Sint16 time, Float at, Float now )
{
	Sint8 done = 0 ;

	switch( ew->routine_1 ){
	case 0 :
		if( now > at ) break ;
		ew->routine_1 ++ ;
		ew->timer1 = time ;
		ew->acc.x = ( 1.0f - ew->col.g ) / ew->timer1 ;	/* g's for r too */
		ew->acc.y = ( 1.0f - ew->col.g ) / ew->timer1 ;
		ew->acc.z = ( 1.0f - ew->col.b ) / ew->timer1 ;
		break ;
	case 1 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ) ew->routine_1 ++ ;
		else {
			ew->col.r = ew->col.r + ew->acc.x ;
			ew->col.g = ew->col.g + ew->acc.y ;
			ew->col.b = ew->col.b + ew->acc.z ;
		}
		break ;
	case 2 :
		done = 1 ;
		break ;
	}
	return done ;
}

/*==============================================================*/
/*			A model's colour down from white to the one in its	*/
/*			acc, the same										*/
/*==============================================================*/
static Sint8 color_sub( PLAYER_WORK *ew, Sint16 time, Float at, Float now )
{
	Sint8 done = 0 ;

	switch( ew->routine_1 ){
	case 0 :
		if( now > at ) break ;
		ew->routine_1 ++ ;
		ew->timer1 = time ;
		ew->acc.x = ( 1.0f - ew->acc.x ) / ew->timer1 ;
		ew->acc.y = ( 1.0f - ew->acc.y ) / ew->timer1 ;
		ew->acc.z = ( 1.0f - ew->acc.z ) / ew->timer1 ;
		break ;
	case 1 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ) ew->routine_1 ++ ;
		else {
			ew->col.r = ew->col.r - ew->acc.x ;
			ew->col.g = ew->col.g - ew->acc.y ;
			ew->col.b = ew->col.b - ew->acc.z ;
		}
		break ;
	case 2 :
		done = 1 ;
		break ;
	}
	return done ;
}

/*==============================================================*/
/*			Kind 1's parts (kinds 2 and 5)						*/
/*==============================================================*/
static void st05_01_pull_sub( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;
	int i ;

	for( i = 0 ; i < 10 ; i ++ ){
		if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->rate_x = stg5_part[i][0] ;
		nw->obj_no = nw->rate_x ;
		nw->obj = stage_head->obj[( Sint16 )nw->rate_x] ;
		nw->type0 = stg5_part[i][1] ;
		nw->timer0 = 0 ;
		nw->master_add = ew ;
		nw->draw_type = OBJ_POS | OBJ_SCALE ;
		nw->pos = ew->pos ;
		if( i == 1 ){
			nw->type = 5 ;
			nw->draw_type |= OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
			nw->rot = stg5_vec[0] ;
		} else {
			nw->type = 2 ;
			nw->spd.x = 0.0f ;
			nw->spd.y = 0.0f ;
			nw->spd.z = 0.0f ;
		}
	}
}

/*==============================================================*/
/*			Kind 3's, with its kind 4's							*/
/*==============================================================*/
static void st05_01_pull_sub2( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	nw->rate_x = 12 ;
	nw->obj_no = nw->rate_x ;
	nw->obj = stage_head->obj[( Sint16 )nw->rate_x] ;
	nw->timer0 = 0 ;
	nw->draw_type = OBJ_POS ;
	nw->type = 3 ;
	nw->pos = stg5_ef3[0].pos ;
	nw->spd = stg5_ef3[0].to ;
	nw->master_add = ew ;
	st05_01_pull_sub3( 0, nw ) ;
}

/*==============================================================*/
/*			Kind 4's pair, on kind 3's							*/
/*==============================================================*/
static void st05_01_pull_sub3( Sint8 no, PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	nw->rate_x = no + 13 ;
	nw->obj_no = nw->rate_x ;
	nw->obj = stage_head->obj[( Sint16 )nw->rate_x] ;
	nw->timer0 = 0 ;
	nw->draw_type = OBJ_POS | OBJ_FADE ;
	nw->type = 4 ;
	nw->pos = stg5_ef4[no * 2].pos ;
	nw->spd = stg5_ef4[no * 2].to ;
	nw->master_add = ew ;
	nw->col = stg5_col[0] ;
	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	nw->rate_x = no + 14 ;
	nw->obj_no = nw->rate_x ;
	nw->obj = stage_head->obj[( Sint16 )nw->rate_x] ;
	nw->timer0 = 0 ;
	nw->draw_type = OBJ_POS | OBJ_FADE ;
	nw->type = 4 ;
	nw->pos = stg5_ef4[no * 2 + 1].pos ;
	nw->spd = stg5_ef4[no * 2 + 1].to ;
	nw->master_add = ew ;
	nw->col = stg5_col[0] ;
}

/*==============================================================*/
/*			Kind 6's ten										*/
/*==============================================================*/
static void st05_01_pull_sub4( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;
	Uint32 i ;

	for( i = 0 ; i < 10 ; i ++ ){
		if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->rate_x = i + 15 ;
		nw->obj_no = nw->rate_x ;
		nw->obj = stage_head->obj[( Sint16 )nw->rate_x] ;
		nw->timer0 = 0 ;
		nw->draw_type = OBJ_POS | OBJ_FADE ;
		nw->type = 6 ;
		nw->pos = stg5_vec[0] ;
		nw->spd.z = stg5_z6[i] ;
		if( nw->rate_x >= 20 ) nw->type0 = 0 ;
		else {
			nw->spd.y = stg5_y6[i] ;
			nw->type0 = 1 ;
		}
		nw->master_add = ew ;
		nw->col = stg5_col[0] ;
	}
}

/*==============================================================*/
/*			Kind 7's 24											*/
/*==============================================================*/
static void st05_01_pull_sub5( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;
	Uint32 i ;

	for( i = 0 ; i < 24 ; i ++ ){
		if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->rate_x = i + 25 ;
		nw->obj_no = nw->rate_x ;
		nw->obj = stage_head->obj[( Sint16 )nw->rate_x] ;
		nw->timer0 = 0 ;
		nw->draw_type = OBJ_POS | OBJ_FADE ;
		nw->type = 7 ;
		nw->type0 = stg5_ef7[i].flag ;
		nw->pos = stg5_ef7[i].pos ;
		nw->spd = stg5_ef7[i].to ;
		nw->scale.z = stg5_ef7[i].z ;
		nw->master_add = ew ;
		nw->col = stg5_col[0] ;
	}
}

/*==============================================================*/
/*			Kind 8's three										*/
/*==============================================================*/
static void st05_01_pull_sub6( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;
	Uint32 i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->rate_x = i + 49 ;
		nw->obj_no = nw->rate_x ;
		nw->obj = stage_head->obj[( Sint16 )nw->rate_x] ;
		nw->timer0 = 0 ;
		nw->draw_type = OBJ_POS | OBJ_FADE ;
		nw->type = 8 ;
		nw->pos = stg5_ef8[i].pos ;
		nw->spd = stg5_ef8[i].to ;
		nw->scale.z = stg5_ef8[i].z ;
		nw->master_add = ew ;
		nw->col = stg5_col[0] ;
	}
}

/*==============================================================*/
/*			Kind 13's two, the second in its own colour			*/
/*==============================================================*/
static void st05_01_pull_sub7( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->rate_x = i + 104 ;
		nw->type0 = i ;
		nw->obj_no = nw->rate_x ;
		nw->obj = stage_head->obj[( Sint16 )nw->rate_x] ;
		nw->timer0 = 0 ;
		nw->draw_type = OBJ_POS ;
		nw->type = 13 ;
		nw->pos = stg5_vec[0] ;
		nw->master_add = ew ;
		if( i ){
			nw->draw_type |= OBJ_FADE ;
			nw->col = stg5_col[4] ;
		}
	}
}

/*==============================================================*/
/*			Kind 9's four, and the two kind 10's on each of		*/
/*			the last two										*/
/*==============================================================*/
static void st05_05_pull_sub( PLAYER_WORK *ew )
{
	PLAYER_WORK *mw, *w, *nw ;
	STG5_MOVE *mv, *m ;
	STG5_EF10_DATA *dt, *d ;
	int i, j, k ;

	mw = ew ;
	mv = stg5_ef9a ;
	for( i = 52 ; i < 54 ; i ++ ){
		if( ( nw = Pull_work( mw, 7, 2 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->rate_x = i ;
		nw->obj_no = nw->rate_x ;
		nw->obj = stage_head->obj[OBJ_NO( nw )] ;
		nw->timer0 = 0 ;
		nw->draw_type = OBJ_POS ;
		nw->type = 9 ;
		m = mv ++ ;
		nw->pos = m->pos ;
		nw->spd = m->to ;
		nw->master_add = mw ;
		nw->spd.x = ( nw->spd.x - nw->pos.x ) / 360.0f ;
		nw->spd.y = ( nw->spd.y - nw->pos.y ) / 360.0f ;
		nw->spd.z = ( nw->spd.z - nw->pos.z ) / 360.0f ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( mw, 7, 2 ) ) == NULL ) return ;
		w->jmp_addr = stg_ef_main ;
		w->rate_x = i + 56 ;
		w->obj_no = w->rate_x ;
		w->obj = stage_head->obj[OBJ_NO( w )] ;
		w->timer0 = 0 ;
		w->draw_type = OBJ_POS ;
		w->type = 9 ;
		w->pos = stg5_ef9b[i].pos ;
		w->spd = stg5_ef9b[i].to ;
		w->master_add = mw ;
		w->timer0 = 359 ;
		w->spd.x = ( w->spd.x - w->pos.x ) / 359.0f ;
		w->spd.y = ( w->spd.y - w->pos.y ) / 359.0f ;
		w->spd.z = ( w->spd.z - w->pos.z ) / 359.0f ;
		j = 0 ;
		k = 0 ;	/* twice j: a pair's models are numbered two apart */
		dt = &stg5_ef10[i * 2] ;
		while( j < 2 ){
			if( ( nw = Pull_work( w, 7, 2 ) ) == NULL ) return ;
			nw->jmp_addr = stg_ef_main ;
			nw->rate_x = i + k + 58 ;
			nw->obj_no = nw->rate_x ;
			nw->obj = stage_head->obj[OBJ_NO( nw )] ;
			nw->timer0 = 0 ;
			nw->draw_type = OBJ_POS ;
			nw->type = 10 ;
			d = dt ++ ;
			nw->acc = d->at ;
			nw->pos = d->pos ;
			nw->spd = d->to ;
			nw->master_add = w ;
			j ++ ;
			k += 2 ;
		}
	}
}

/*==============================================================*/
/*			Kind 11's three, the second ones on the first two,	*/
/*			and kind 14's on each with its kind 12's			*/
/*==============================================================*/
static void st05_05_pull_sub2( void )
{
	PLAYER_WORK *w, *w2, *sw, *nw ;
	Uint8 i, j ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 7, 1 ) ) == NULL ) return ;
		w->jmp_addr = stg_ef_main ;
		w->type0 = i ;
		w->timer0 = 0 ;
		w->draw_type = OBJ_POS ;
		w->type = 11 ;
		w->rate_x = stg5_ef11[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = stage_head->obj[OBJ_NO( w )] ;
		w->pos = stg5_ef11[i].pos ;
		w->spd = stg5_ef11[i].to ;
		w->dir = 0 ;
		if( i != 2 ){
			if( ( w2 = Pull_work( w, 7, 2 ) ) == NULL ) return ;
			w2->jmp_addr = stg_ef_main ;
			w2->timer0 = 0 ;
			w2->draw_type = OBJ_POS ;
			w2->col = stg5_col[0] ;
			w2->type = 11 ;
			w2->type0 = i ;
			w2->rate_x = stg5_ef11[i + 3].no ;
			w2->obj_no = w2->rate_x ;
			w2->obj = stage_head->obj[OBJ_NO( w2 )] ;
			w2->pos = stg5_ef11[i + 3].pos ;
			w2->spd = stg5_ef11[i + 3].to ;
			w2->dir = 1 ;
			w2->master_add = w ;
		}
		if( ( sw = Pull_work( w, 7, 2 ) ) == NULL ) return ;
		sw->jmp_addr = stg_ef_main ;
		sw->type = 14 ;
		sw->id = i ;
		sw->rot = stg5_vec[i + 1] ;
		sw->master_add = w ;
		if( i != 2 ) sw->ef_w = w2 ;
		for( j = 0 ; j < stg5_n12[i] ; j ++ ){
			if( ( nw = Pull_work( sw, 7, 2 ) ) == NULL ) return ;
			nw->jmp_addr = stg_ef_main ;
			nw->rate_x = stg5_ef12[i * 4 + j].no ;
			nw->obj_no = nw->rate_x ;
			nw->obj = stage_head->obj[OBJ_NO( nw )] ;
			nw->spd = stg5_ef12[i * 4 + j].to ;
			nw->type = 12 ;
			nw->type0 = j ;
			nw->id = i ;
			nw->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_FADE ;
			nw->pos = stg5_pos12[i] ;
			nw->acc = stg5_to12[i] ;
			nw->rot = stg5_vec[i + 1] ;
			nw->col = stg5_col[i + 1] ;
			nw->master_add = sw ;
		}
	}
}

/*==============================================================*/
/*			Kind 16's two, each after its wait					*/
/*==============================================================*/
static void st05_03_pull_sub( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( nw = Pull_work( NULL, 7, 1 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->rate_x = i + 107 ;
		nw->obj_no = nw->rate_x ;
		nw->obj = stage_head->obj[OBJ_NO( nw )] ;
		nw->timer0 = 0 ;
		nw->type0 = i ;
		nw->draw_type = OBJ_POS ;
		nw->type = 16 ;
		nw->pos = stg5_ef16[i].pos ;
		nw->spd = stg5_ef16[i].to ;
		nw->master_add = ew ;
		nw->timer0 = i * 40 + 300 ;
		nw->routine_2 = ( Sint16 )( i * 40 ) + 60 ;	/* the same product as timer0's */
	}
}

/*==============================================================*/
/*			Kind 17's, 30 under its place, and its two kind		*/
/*			18's												*/
/*==============================================================*/
static void st05_10_pull_sub( void )
{
	PLAYER_WORK *w, *nw ;
	int i ;

	if( ( w = Pull_work( NULL, 7, 1 ) ) == NULL ) return ;
	w->jmp_addr = stg_ef_main ;
	w->rate_x = 109 ;
	w->obj_no = w->rate_x ;
	w->obj = stage_head->obj[OBJ_NO( w )] ;
	w->timer0 = 0 ;
	w->draw_type = OBJ_POS | OBJ_ROT_X ;
	w->type = 17 ;
	w->pos = stg5_vec[4] ;
	w->spd = w->pos ;
	w->pos.y += 30.0f ;
	w->rot.x = 1.0f ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( nw = Pull_work( NULL, 7, 1 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->rate_x = i * 4 + 110 ;
		nw->obj_no = nw->rate_x ;
		nw->obj = stage_head->obj[OBJ_NO( nw )] ;
		nw->timer0 = 0 ;
		nw->type0 = i ;
		nw->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_BASE_MTX ;
		nw->type = 18 ;
		nw->pos = stg5_vec[0] ;
		nw->master_add = w ;
		nw->base_mtx = &w->obj_mtx ;
		nw->timer0 = i * 40 + 300 ;
		nw->dir = i ;
	}
}

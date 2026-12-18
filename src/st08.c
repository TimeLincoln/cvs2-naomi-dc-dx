/* Stage 8's models: the ones that fall and run through their models, the lights that come on
   with the stage's flash (the screen's st_r_no_1), and the flashes that strike at random places
   with their sounds. */
#include "system.h"
#include "work.h"
#include "o_sub1.h"
#include "se_req.h"
#include "stg_ef.h"
#include "scr.h"

static void st08_00_move( PLAYER_WORK *ew ) ;
static void st08_01_move( PLAYER_WORK *ew ) ;
static void st08_02_move( PLAYER_WORK *ew ) ;
static void st08_03_move( PLAYER_WORK *ew ) ;
static void st08_04_move( PLAYER_WORK *ew ) ;
static void st08_05_move( PLAYER_WORK *ew ) ;
static void st08_06_move( PLAYER_WORK *ew ) ;
static void st08_07_move( PLAYER_WORK *ew ) ;
static void st08_08_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 8 model's frame, by its kind				*/
/****************************************************************/
void st08_wk_move( PLAYER_WORK *ew )
{
	static void ( *st08_wk_jmp_tbl[9] )( PLAYER_WORK *ew ) = {
		st08_00_move, st08_01_move, st08_02_move, st08_03_move, st08_04_move,
		st08_05_move, st08_06_move, st08_07_move, st08_08_move,
	} ;

	ew->in_screen = 1 ;
	/* a stage effect's bytes: type its routine (st08_wk_jmp_tbl), id its first model; dir and type0 its routine's own */
	st08_wk_jmp_tbl[ew->type]( ew ) ;
}

/* kind 5's models over its 8 frames, by dir, 0 none */
static Sint8 stg8_no[24] = {
	6, 6, 6, 0, 0, 7, 7, 7,
	9, 9, 9, 0, 0, 10, 10, 10,
	11, 11, 11, 0, 0, 11, 11, 11,
} ;

/* and its places in turn, in 15ths from the middle less 5, also the pan of its sound */
static Sint8 stg8_x[16] = {
	1, 5, 0, 3, 10, 6, 0, 12, 9, 8, 2, 13, 11, 4, 0, 7,
} ;

/* kind 8's models, over 192 frames */
static Sint16 stg8_key[6] = { 0, 1, 2, 3, 2, 1, } ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st08_00_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: falls, and runs through its five models		*/
/*==============================================================*/
static void st08_01_move( PLAYER_WORK *ew )
{
	if( ew->pos.y <= -40.0f ){
		ew->pos.x = ew->spd.x ;
		ew->pos.y = 40.0f ;
	}
	ew->pos.x = ew->pos.x + 0.1f ;
	ew->pos.y = ew->pos.y + -2.0f ;
	ew->obj_no = ( ew->id + ew->timer0 ) % 5 + 1 ;
	ew->obj = stage_head->obj[( ew->id + ew->timer0 ) % 5 + 1] ;
	if( ++ ew->timer0 >= 5 ) ew->timer0 = 0 ;
}

/*==============================================================*/
/*			Kind 2: runs through its models, dimmed during the	*/
/*			flash												*/
/*==============================================================*/
static void st08_02_move( PLAYER_WORK *ew )
{
	ew->draw_type = 0 ;
	if( scroll_work.st_r_no_1 ){
		ew->draw_type = OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 0.1f ;
	}
	if( ++ ew->timer0 >= 24 ) ew->timer0 = 0 ;
	ew->obj_no = ew->id + ew->timer0 / 4 ;
	ew->obj = stage_head->obj[ew->id + ew->timer0 / 4] ;
}

/*==============================================================*/
/*			Kind 3: dimmed during the flash						*/
/*==============================================================*/
static void st08_03_move( PLAYER_WORK *ew )
{
	ew->draw_type = 0 ;
	if( scroll_work.st_r_no_1 ){
		ew->draw_type = OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 0.1f ;
	}
}

/*==============================================================*/
/*			Kind 4: its next model during the flash				*/
/*==============================================================*/
static void st08_04_move( PLAYER_WORK *ew )
{
	ew->obj_no = ew->id ;
	ew->obj = stage_head->obj[ew->id] ;
	if( scroll_work.st_r_no_1 ){
		ew->obj_no = ew->id + 1 ;
		ew->obj = stage_head->obj[ew->id + 1] ;
	}
}

/*==============================================================*/
/*			Kind 5: a flash, struck at its next place with a	*/
/*			sound as the stage's flash starts					*/
/*==============================================================*/
static void st08_05_move( PLAYER_WORK *ew )
{
	Sint16 no ;
	Uint8 se ;

	if( ew->routine_0 == 0 ){
		ew->in_screen = 0 ;
		if( scroll_work.st_r_no_1 == 0 ) return ;
		ew->routine_0 ++ ;
		ew->timer0 = ( ew->timer0 + 1 ) & 15 ;
		ew->timer1 = 0 ;
		ew->draw_type = OBJ_POS ;
		ew->pos.x = ( stg8_x[ew->timer0] - 5 ) * 15.0f ;
		if( ew->dir == 0 ) se = Rnd() & 1 ? 9 : 8 ;
		else {
			if( ew->dir != 1 ) return ;
			se = Rnd() & 1 ? 11 : 10 ;
		}
		CpSnd_sw_vo_Req( ew, se ) ;
		CpSnd_st_pan_Req( ew, se, stg8_x[ew->timer0] ) ;
		return ;
	} else {	/* the frames after the first */
		if( ew->dir ){
			if( ew->timer0 & 1 ) ew->in_screen = 0 ;
		} else {
			if( !( ew->timer0 & 1 ) ) ew->in_screen = 0 ;
		}
		no = stg8_no[ew->dir * 8 + ew->timer1] ;
		if( no == 0 ){
			ew->in_screen = 0 ;
		} else {
			ew->obj_no = no ;
			ew->obj = stage_head->obj[no] ;
		}
		if( ++ ew->timer1 >= 8 ) ew->routine_0 = 0 ;
	}
}

/*==============================================================*/
/*			Kind 6: runs through its dir models, two frames		*/
/*			each												*/
/*==============================================================*/
static void st08_06_move( PLAYER_WORK *ew )
{
	if( ++ ew->timer0 >= ew->dir * 2 ) ew->timer0 = 0 ;
	ew->obj_no = ew->id + ew->timer0 / 2 ;
	ew->obj = stage_head->obj[ew->id + ew->timer0 / 2] ;
}

/*==============================================================*/
/*			Kind 7: the same, blinking							*/
/*==============================================================*/
static void st08_07_move( PLAYER_WORK *ew )
{
	Sint32 n ;

	if( ++ ew->timer0 >= ew->dir * 4 ) ew->timer0 = 0 ;
	n = ew->timer0 / 2 ;
	if( n & 1 ){
		ew->in_screen = 0 ;
	} else {
		ew->obj_no = ew->id + n / 2 ;
		ew->obj = stage_head->obj[ew->id + n / 2] ;
	}
}

/*==============================================================*/
/*			Kind 8: runs through its models along its keys		*/
/*==============================================================*/
static void st08_08_move( PLAYER_WORK *ew )
{
	Sint16 no ;

	if( ++ ew->timer0 >= 192 ) ew->timer0 = 0 ;
	no = stg_mdlmove_calc( stg8_key, 192, ew->timer0, 6 ) ;
	no += ew->id ;
	ew->obj_no = no ;
	ew->obj = stage_head->obj[no] ;
}

/* Stage 9's models: the lights that pulse, the ones that bob (higher during its flash), and the
   ones that run through their models, sized by their place, with their sounds. */
#include "system.h"
#include "work.h"
#include "se_req.h"
#include "stg_ef.h"
#include "scr.h"
#include "nl.h"

static void st09_00_move( PLAYER_WORK *ew ) ;
static void st09_01_move( PLAYER_WORK *ew ) ;
static void st09_02_move( PLAYER_WORK *ew ) ;
static void st09_03_move( PLAYER_WORK *ew ) ;
static void st09_04_move( PLAYER_WORK *ew ) ;
static void st09_05_move( PLAYER_WORK *ew ) ;

/* kinds 3 and 4's sizes, by their place (stg_get_initpos) */
static VEC3 st09_s018_scl[16] = {
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 2.2f, 1.4f, 1.0f }, { 2.4f, 1.4f, 1.0f },
	{ 2.6f, 1.3f, 1.0f }, { 3.2f, 1.3f, 1.0f }, { 3.2f, 1.3f, 1.0f }, { 3.2f, 1.3f, 1.0f },
	{ 2.0f, 1.3f, 1.0f }, { 2.0f, 1.2f, 1.0f }, { 4.0f, 1.6f, 1.0f }, { 3.2f, 1.8f, 1.0f },
	{ 3.2f, 2.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 2.2f, 2.2f, 1.0f }, { 1.6f, 2.0f, 1.0f },
} ;

/****************************************************************/
/*			A stage 9 model's frame, by its kind				*/
/****************************************************************/
void st09_wk_move( PLAYER_WORK *ew )
{
	static void ( *st09_wk_jmp_tbl[6] )( PLAYER_WORK *ew ) = {
		st09_00_move, st09_01_move, st09_02_move, st09_03_move, st09_04_move, st09_05_move,
	} ;

	ew->in_screen = 1 ;
	/* a stage effect's bytes: type its routine (st09_wk_jmp_tbl), id its first model; dir and type0 its routine's own */
	st09_wk_jmp_tbl[ew->type]( ew ) ;
}

/* the bob of kinds 2 and 5, over 16 frames */
static Float st09_s030_pos[4] = { -0.18f, 0.0f, -0.18f, 0.0f, } ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st09_00_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: a light that pulses, its texture scrolling,	*/
/*			with its sound each round							*/
/*==============================================================*/
static void st09_01_move( PLAYER_WORK *ew )
{
	Float c ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->rate_x = -1 ;
	}
	if( ew->rate_x != Sys->round ){
		ew->rate_x = Sys->round ;
		CpSnd_st_vo_Req( 8 ) ;
	}
	if( ++ ew->timer0 >= 360 ) ew->timer0 = 0 ;
	c = nlSin( DEG_ANG( ew->timer0 * 4 ) ) * 0.25f + 0.75f ;
	ew->draw_type = OBJ_FADE | OBJ_UV_SCROLL ;
	ew->col.r = ew->col.g = ew->col.b = c ;
	ew->scroll_u = ew->timer1 * 0.0005f ;
	ew->scroll_v = 0.0f ;
	if( ++ ew->timer1 >= 1000 ) ew->timer1 = 0 ;
	if( ++ ew->utimer >= 120 ){
		ew->utimer = 0 ;
		CpSnd_st_vol_Req( ew, 8, 127 ) ;
	}
}

/*==============================================================*/
/*			Kind 2: pulses at its own speed, and bobs			*/
/*==============================================================*/
static void st09_02_move( PLAYER_WORK *ew )
{
	Float c ;

	ew->timer0 += ew->dir ;
	if( ew->timer0 >= 360 ) ew->timer0 = 0 ;
	c = nlSin( DEG_ANG( ew->timer0 * 4 ) ) * 0.1f + 0.9f ;
	ew->draw_type = OBJ_FADE ;
	ew->col.r = ew->col.g = ew->col.b = c ;
	ew->draw_type |= OBJ_POS ;
	if( ++ ew->routine_3 >= 16 ) ew->routine_3 = 0 ;
	ew->pos.y = stg_tblmove_calc( st09_s030_pos, 16, ew->routine_3, 4 ) ;
	if( scroll_work.st_r_no_1 ) ew->pos.y = ew->pos.y * 4.0f ;
}

/*==============================================================*/
/*			Kind 3: runs through its 16 models, dir frames		*/
/*			each; the one of 4 frames has a sound each round,	*/
/*			louder the lower the screen							*/
/*==============================================================*/
static void st09_03_move( PLAYER_WORK *ew )
{
	Uint8 vol ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->rate_x = -1 ;
	}
	if( ew->rate_x != Sys->round && ew->dir == 4 ){
		ew->rate_x = Sys->round ;
		CpSnd_st_vo_Req( 9 ) ;
		vol = ( 192 - scroll_work.center_x.w.h ) / 48 * 8 + 64 ;
		if( vol & 0x80 ) vol = 127 ;
		CpSnd_st_vol_Req( ew, 9, vol ) ;
	}
	ew->draw_type = OBJ_POS | OBJ_SCALE ;
	ew->scale = st09_s018_scl[stg_get_initpos( ew->type0 )] ;
	if( ++ ew->timer0 >= ew->dir * 16 ) ew->timer0 = 0 ;
	ew->obj_no = ew->id + ew->timer0 / ew->dir ;
	ew->obj = stage_head->obj[ew->id + ew->timer0 / ew->dir] ;
	if( ew->dir == 4 ){
		if( ++ ew->utimer >= 120 ){
			ew->utimer = 0 ;
			vol = ( 192 - scroll_work.center_x.w.h ) / 48 * 8 + 64 ;
			if( vol & 0x80 ) vol = 127 ;
			CpSnd_st_vol_Req( ew, 9, vol ) ;
		}
	}
}

/*==============================================================*/
/*			Kind 4: the same over 12 models, silent				*/
/*==============================================================*/
static void st09_04_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_POS | OBJ_SCALE ;
	ew->scale = st09_s018_scl[stg_get_initpos( ew->type0 )] ;
	if( ++ ew->timer0 >= ew->dir * 12 ) ew->timer0 = 0 ;
	ew->obj_no = ew->id + ew->timer0 / ew->dir ;
	ew->obj = stage_head->obj[ew->id + ew->timer0 / ew->dir] ;
}

/*==============================================================*/
/*			Kind 5: bobs										*/
/*==============================================================*/
static void st09_05_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_POS ;
	if( ++ ew->routine_3 >= 16 ) ew->routine_3 = 0 ;
	ew->pos.y = stg_tblmove_calc( st09_s030_pos, 16, ew->routine_3, 4 ) ;
	if( scroll_work.st_r_no_1 ) ew->pos.y = ew->pos.y * 4.0f ;
}

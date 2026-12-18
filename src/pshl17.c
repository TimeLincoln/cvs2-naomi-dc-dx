/* Yamazaki's shot: the one the Baigaeshi sends back, its speed and place by strength. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"
#include "pl17_def.h"

static void pshl17_00_move( PLAYER_WORK *ew ) ;
static void pshl17_00_int( PLAYER_WORK *ew ) ;
static void pshl17_00_mov( PLAYER_WORK *ew ) ;
static void pshl17_00_die( PLAYER_WORK *ew ) ;
static void pshl17_00_die0( PLAYER_WORK *ew ) ;
static void pshl17_00_die1( PLAYER_WORK *ew ) ;
static void pshl17_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The shot set, by strength							*/
/****************************************************************/
PLAYER_WORK *pshl17_00_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl17_00_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = no ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by step; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl17_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl17_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl17_00_int,
		pshl17_00_mov,
		pshl17_00_die,
		pshl17_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl17_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before his hand, for 60 frames						*/
/*--------------------------------------------------------------*/
static void pshl17_00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3][2] = {
		{ 0x70000, 0 },
		{ 0x80000, 0 },
		{ 0x90000, 0 }
	} ;
	static const Sint16 pos_tbl[3][2] = {
		{ 68, 60 },
		{ 68, 60 },
		{ 68, 60 }
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->type ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - pos_tbl[ew->type][0] * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + pos_tbl[ew->type][0] * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + pos_tbl[ew->type][1] * w->scale.y ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 60 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till its time is up, it leaves the		*/
/*			screen or it falls to the floor						*/
/*--------------------------------------------------------------*/
static void pshl17_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ) ew->routine_0 ++ ;
	else if( ew->xyz.y.w.h < w->land_pos ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl17_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl17_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl17_00_die0,
		pshl17_00_die1
	} ;

	pshl17_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl17_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 3 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl17_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl17_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

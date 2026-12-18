/* Raiden's mist: the Dokugiri's (0) and the super combo's (1), which hits again and again while
   his move goes on. His unk_14 holds it while it is out. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"
#include "pl18_def.h"

static void pshl18_00_move( PLAYER_WORK *ew ) ;
static void pshl18_00_int( PLAYER_WORK *ew ) ;
static void pshl18_00_mov( PLAYER_WORK *ew ) ;
static void pshl18_00_die( PLAYER_WORK *ew ) ;
static void pshl18_00_die0( PLAYER_WORK *ew ) ;
static void pshl18_00_die1( PLAYER_WORK *ew ) ;
static void pshl18_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The mist set										*/
/****************************************************************/
PLAYER_WORK *pshl18_00_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl18_00_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		w->ef_w = ew ;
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
static void pshl18_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl18_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl18_00_int,
		pshl18_00_mov,
		pshl18_00_die,
		pshl18_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl18_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him; the super combo's, its vitality and box by	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl18_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	if( ew->type == 1 ){
		ew->damage_new = ew->atck_level + 2 ;
		ew->damage_old = ew->damage_new ;
		pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	}
	else pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + ew->type * 3 ) ;
	ew->xyz = w->xyz ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	if( ew->type == 1 ) ew->dst_mode = 1 ;
	else ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			With him till his move (the super combo's, special	*/
/*			8's first part) ends or its animation does; a pause	*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void pshl18_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ( ew->type == 1 && ( w->routine_2 != 8 || w->pl_sp_kind != 1 ) ) || w->pl_damage_flag || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	else if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 8 ;
			shell_char_move( ew ) ;
			return ;
		}
		if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
		return ;
	}
	ew->xyz = w->xyz ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl18_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl18_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl18_00_die0,
		pshl18_00_die1
	} ;

	pshl18_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out; the Dokugiri's gone			*/
/*--------------------------------------------------------------*/
static void pshl18_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = NULL ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = NULL ;
	}
	if( ew->type == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
		if( ew == w->ef_w ) w->ef_w = NULL ;
	}
}

/*--------------------------------------------------------------*/
/*			The super combo's, till its animation ends			*/
/*--------------------------------------------------------------*/
static void pshl18_00_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		if( ew == w->ef_w ) w->ef_w = NULL ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl18_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

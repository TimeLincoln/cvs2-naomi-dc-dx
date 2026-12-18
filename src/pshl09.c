/* Sagat's shots: the Tiger Shot (0), the Ground Tiger Shot (1) and the Tiger Cannon's (2 to 7,
   high and low by strength), which take hits and pause between theirs. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl09_00_move( PLAYER_WORK *ew ) ;
static void pshl09_00_int( PLAYER_WORK *ew ) ;
static void pshl09_00_mov( PLAYER_WORK *ew ) ;
static void pshl09_00_die( PLAYER_WORK *ew ) ;
static void pshl09_00_die0( PLAYER_WORK *ew ) ;
static void pshl09_00_die1( PLAYER_WORK *ew ) ;
static void pshl09_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Sagat's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl09_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl09_00_move ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl09_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl09_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl09_00_int,
		pshl09_00_mov,
		pshl09_00_die,
		pshl09_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl09_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: its vitality, boxes, picture and	*/
/*			speed by type and strength, and its place, high		*/
/*			or low												*/
/*==============================================================*/
static void pshl09_00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0x34000, 0x44000, 0x54000 } ;
	static const Sint32 spd_tbl2[3] = { 0x70000, 0x70000, 0x70000 } ;
	static const Sint32 spd_tbl3[3] = { 0x58000, 0x58000, 0x58000 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	if( ew->type < 2 ) ew->damage_new = 0 ;
	else ew->damage_new = ew->atck_level + 3 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( ew->type == 0 ) shell_char_set( ew, tbl, ew->atck_level ) ;
	else if( ew->type == 1 ) shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	if( ew->type < 2 ) ew->rate_x = spd_tbl[ew->atck_level] ;
	else if( ew->type < 5 ) ew->rate_x = spd_tbl2[ew->atck_level] ;
	else ew->rate_x = spd_tbl3[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->type < 2 ){
		ew->shell_vs_refrect = 1 ;
		ew->baigaeshi_ok = 1 ;
		ew->repel_ok = 1 ;
	}
	else {
		ew->shell_vs_refrect = 0 ;
		ew->baigaeshi_ok = 0 ;
		ew->repel_ok = 0 ;
	}
	if( ew->type == 1 || ew->type >= 5 ){
		if( w->chr_dir == 0 ){
			ew->rate_x = -ew->rate_x ;
			ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 106.0f * w->scale.x ) ;
		}
		else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 106.0f * w->scale.x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 51.0f * w->scale.y ) ;
	}
	else {
		if( w->chr_dir == 0 ){
			ew->rate_x = -ew->rate_x ;
			ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 120.0f * w->scale.x ) ;
		}
		else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 120.0f * w->scale.x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 86.0f * w->scale.y ) ;
	}
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up; a pause between its hits						*/
/*==============================================================*/
static void pshl09_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->type ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl09_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl09_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl09_00_die0,
		pshl09_00_die1
	} ;

	pshl09_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl09_00_die0( PLAYER_WORK *ew )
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
	if( ew->type < 2 ) shell_char_set( ew, tbl, 9 ) ;
	else shell_char_set( ew, tbl, 10 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl09_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl09_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

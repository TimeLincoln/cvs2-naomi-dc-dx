/* Dan's shots: the Gadouken (type 0) and the Shinkuu Gadouken (1 to 3, by its level), a short
   flight slowing to a stop; the Shinkuu Gadouken has a vitality and a pause between its hits. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl21_00_move( PLAYER_WORK *ew ) ;
static void pshl21_00_int( PLAYER_WORK *ew ) ;
static void pshl21_00_mov( PLAYER_WORK *ew ) ;
static void pshl21_00_die( PLAYER_WORK *ew ) ;
static void pshl21_00_die0( PLAYER_WORK *ew ) ;
static void pshl21_00_die1( PLAYER_WORK *ew ) ;
static void pshl21_00_die2( PLAYER_WORK *ew ) ;
static void pshl21_00_die3( PLAYER_WORK *ew ) ;
static void pshl21_00_ers( PLAYER_WORK *ew ) ;
static void pshl21_rate_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Dan's set, by the move					*/
/****************************************************************/
PLAYER_WORK *pshl21_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl21_00_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			The shot, by step; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl21_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl21_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl21_00_int,
		pshl21_00_mov,
		pshl21_00_die,
		pshl21_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl21_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands, its vitality, picture, speed and time	*/
/*			by the shot and strength							*/
/*--------------------------------------------------------------*/
static void pshl21_00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd0_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
	static const Sint32 spd1_tbl[3] = { 0x50000, 0x50000, 0x50000 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	if( ew->type < 1 ){
		ew->damage_new = 0 ;
		ew->damage_old = 0 ;
		ew->shell_vs_refrect = 1 ;
		ew->baigaeshi_ok = 1 ;
		ew->repel_ok = 1 ;
	}
	else {
		ew->damage_new = ew->atck_level + 2 ;
		ew->damage_old = ew->damage_new ;
		ew->shell_vs_refrect = 1 ;
		ew->baigaeshi_ok = 1 ;
		ew->repel_ok = 1 ;
	}
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( ew->type < 1 ) shell_char_set( ew, tbl, ew->atck_level ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	if( ew->type < 1 ) ew->rate_x = spd0_tbl[ew->atck_level] ;
	else ew->rate_x = spd1_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 90.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 90.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 68.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	if( ew->type < 1 ) ew->timer0 = ew->atck_level * 3 + 6 ;
	else ew->timer0 = ew->atck_level * 2 + 14 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, a pause between its hits; at its end it	*/
/*			fades (timer1 set) or, out of the screen, is gone	*/
/*--------------------------------------------------------------*/
static void pshl21_00_mov( PLAYER_WORK *ew )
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
		ew->timer1 = 1 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	pshl21_rate_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, or its end, by step						*/
/*--------------------------------------------------------------*/
static void pshl21_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl21_00_die0,
		pshl21_00_die1,
		pshl21_00_die2,
		pshl21_00_die3
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, slowing to a stop					*/
/*--------------------------------------------------------------*/
static void pshl21_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	ew->rate_gx = -ew->rate_x / 24 ;
	pshl21_00_die1( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its burst where it hit, or its fade at its end,		*/
/*			by the shot											*/
/*--------------------------------------------------------------*/
static void pshl21_00_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( !ew->timer1 ){
		ew->routine_1 ++ ;
		ew->rate_x = 0 ;
		ew->rate_gx = 0 ;
		if( ew->type < 1 ) shell_char_set( ew, tbl, 8 ) ;
		else shell_char_set( ew, tbl, 9 ) ;
	}
	else {
		if( ew->type < 1 ) shell_char_set( ew, tbl, 6 ) ;
		else shell_char_set( ew, tbl, 7 ) ;
		ew->rate_x /= 2 ;
	}
	shell_char_move( ew ) ;
	pshl21_rate_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			The fade, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl21_00_die2( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	else pshl21_rate_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl21_00_die3( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
}

/*--------------------------------------------------------------*/
static void pshl21_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Across, slowing by rate_gx till it stops				*/
/*--------------------------------------------------------------*/
static void pshl21_rate_move( PLAYER_WORK *ew )
{
	if( ew->rate_x ){
		ew->xyz.x.l += ew->rate_x ;
		ew->rate_x += ew->rate_gx ;
		if( ew->rate_x * ew->rate_gx > 0 ){
			ew->rate_x = 0 ;
			ew->rate_gx = 0 ;
		}
	}
}

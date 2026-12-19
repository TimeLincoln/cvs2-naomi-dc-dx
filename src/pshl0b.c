/* Sakura's shots: the Hadouken (0), by its size, the Shinkuu Hadouken (1 to 3), which hits more
   than once, and the Hadouken that stays at her hands (4) till its animation ends. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"
#include "pl0b_def.h"

static void pshl0b_00_move( PLAYER_WORK *ew ) ;
static void pshl0b_01_move( PLAYER_WORK *ew ) ;
static void pshl0b_00_int( PLAYER_WORK *ew ) ;
static void pshl0b_01_int( PLAYER_WORK *ew ) ;
static void pshl0b_00_mov( PLAYER_WORK *ew ) ;
static void pshl0b_01_mov( PLAYER_WORK *ew ) ;
static void pshl0b_04_move( PLAYER_WORK *ew ) ;
static void pshl0b_04_int( PLAYER_WORK *ew ) ;
static void pshl0b_04_mov( PLAYER_WORK *ew ) ;
static void pshl0b_00_die( PLAYER_WORK *ew ) ;
static void pshl0b_00_die0( PLAYER_WORK *ew ) ;
static void pshl0b_00_die1( PLAYER_WORK *ew ) ;
static void pshl0b_01_die( PLAYER_WORK *ew ) ;
static void pshl0b_01_die0( PLAYER_WORK *ew ) ;
static void pshl0b_01_die1( PLAYER_WORK *ew ) ;
static void pshl0b_04_die( PLAYER_WORK *ew ) ;
static void pshl0b_04_die0( PLAYER_WORK *ew ) ;
static void pshl0b_04_die1( PLAYER_WORK *ew ) ;
static void pshl0b_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Sakura's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl0b_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl0b_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_00_move,
		pshl0b_01_move,
		pshl0b_01_move,
		pshl0b_01_move,
		pshl0b_04_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl0b_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once her work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl0b_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl0b_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_00_int,
		pshl0b_00_mov,
		pshl0b_00_die,
		pshl0b_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0b_00_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pshl0b_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl0b_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_01_int,
		pshl0b_01_mov,
		pshl0b_01_die,
		pshl0b_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0b_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Hadouken's first step: its picture, speed and	*/
/*			time by its size, and its place before her hands	*/
/*==============================================================*/
static void pshl0b_00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[4] = { 0x48000, 0x38000, 0x24000, 0x24000 } ;
	static const Uint8 time_tbl[4] = { 45, 30, 20, 20 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	if( ew->type == 4 ) ew->damage_new = ew->atck_level + 2 ;
	else ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 89.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 89.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The Shinkuu's first step: its vitality, which its	*/
/*			frames take away, and its place before her hands	*/
/*==============================================================*/
static void pshl0b_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = ew->atck_level + 2 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->dir = ew->cg_type ;
	ew->rate_x = 0x30000 ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 89.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 89.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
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
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->timer1 = 0 ;
}

/*==============================================================*/
/*			The Hadouken's flight, till it leaves the screen or	*/
/*			its time is up; a pause between its hits			*/
/*==============================================================*/
static void pshl0b_00_mov( PLAYER_WORK *ew )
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
/*			The Shinkuu's flight: a box less at each new frame,	*/
/*			till it leaves the screen, its time is up or its	*/
/*			animation ends (timer1 set)							*/
/*==============================================================*/
static void pshl0b_01_mov( PLAYER_WORK *ew )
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
	if( ew->dir != ew->cg_type ){
		ew->dir = ew->cg_type ;
		if( ew->damage_new ){
			ew->damage_new -- ;
			pshl_tbl_set( ew, ew->type ) ;
		}
	}
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	else if( ew->timer0 -- <= 0 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Hadouken at her hands							*/
/*==============================================================*/
static void pshl0b_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl0b_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_04_int,
		pshl0b_04_mov,
		pshl0b_04_die,
		pshl0b_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0b_04_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes and picture by strength, and no speed		*/
/*--------------------------------------------------------------*/
static void pshl0b_04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = ew->atck_level ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 15 ) ;
	ew->rate_gx = 0 ;
	ew->rate_x = 0 ;
	ew->rate_gy = 0 ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 89.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 89.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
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
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Till her move is struck or its animation ends; a	*/
/*			pause between its hits								*/
/*--------------------------------------------------------------*/
static void pshl0b_04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 12 ;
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
	if( w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->in_screen = 0 ;
		return ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Hadouken's hit, by step							*/
/*==============================================================*/
static void pshl0b_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl0b_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_00_die0,
		pshl0b_00_die1
	} ;

	pshl0b_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl0b_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->be_flag = 2 ;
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
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl0b_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Shinkuu's hit, by step							*/
/*==============================================================*/
static void pshl0b_01_die( PLAYER_WORK *ew )
{
	static void ( *pshl0b_01_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_01_die0,
		pshl0b_01_die1
	} ;

	pshl0b_01_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, or its end	*/
/*			once its animation has ended						*/
/*--------------------------------------------------------------*/
static void pshl0b_01_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->be_flag = 2 ;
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
	if( ew->timer1 != 0 ) shell_char_set( ew, tbl, ew->atck_level + 9 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 21 ) ;
}

/*--------------------------------------------------------------*/
static void pshl0b_01_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Hadouken at her hands: its hit, by step			*/
/*==============================================================*/
static void pshl0b_04_die( PLAYER_WORK *ew )
{
	static void ( *pshl0b_04_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_04_die0,
		pshl0b_04_die1
	} ;

	pshl0b_04_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out; its picture plays on		*/
/*--------------------------------------------------------------*/
static void pshl0b_04_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;	/* set and never read */

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	ew->be_flag = 2 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends, which lets her move go on	*/
/*--------------------------------------------------------------*/
static void pshl0b_04_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PL0B_LOCAL *lw ;

	if( ew->cg_end_flag < 0 ){
		w = ew->master_add ;
		lw = PL0B_LW( w ) ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		lw->shot_end_flag = 1 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl0b_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

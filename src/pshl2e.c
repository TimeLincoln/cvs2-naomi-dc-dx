/* God Rugal's shots, as Rugal's (pshl19.c) at twice his size: the Reppuken (0), the Kaiser
   Wave (1), the Dark Barrier (2), special move 5's (3), special move 6's from the air (4), the
   Gigantic Pressure's blast (5) and the level 3 super combo's hits (6). His unk_14 holds the one
   that is out. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "ef_char.h"
#include "pl2e_def.h"

static void pshl2e_move( PLAYER_WORK *ew ) ;
static void pshl2e_00_move( PLAYER_WORK *ew ) ;
static void pshl2e_00_int( PLAYER_WORK *ew ) ;
static void pshl2e_00_mov( PLAYER_WORK *ew ) ;
static void pshl2e_00_die( PLAYER_WORK *ew ) ;
static void pshl2e_00_die0( PLAYER_WORK *ew ) ;
static void pshl2e_00_die1( PLAYER_WORK *ew ) ;
static void pshl2e_01_move( PLAYER_WORK *ew ) ;
static void pshl2e_01_int( PLAYER_WORK *ew ) ;
static void pshl2e_01_mov( PLAYER_WORK *ew ) ;
static void pshl2e_01_die( PLAYER_WORK *ew ) ;
static void pshl2e_01_die0( PLAYER_WORK *ew ) ;
static void pshl2e_01_die1( PLAYER_WORK *ew ) ;
static void pshl2e_02_move( PLAYER_WORK *ew ) ;
static void pshl2e_02_int( PLAYER_WORK *ew ) ;
static void pshl2e_02_mov( PLAYER_WORK *ew ) ;
static void pshl2e_02_mov0( PLAYER_WORK *ew ) ;
static void pshl2e_02_mov1( PLAYER_WORK *ew ) ;
static void pshl2e_02_pos( PLAYER_WORK *ew ) ;
static void pshl2e_02_die( PLAYER_WORK *ew ) ;
static void pshl2e_02_die0( PLAYER_WORK *ew ) ;
static void pshl2e_02_die1( PLAYER_WORK *ew ) ;
static void pshl2e_03_move( PLAYER_WORK *ew ) ;
static void pshl2e_03_int( PLAYER_WORK *ew ) ;
static void pshl2e_03_mov( PLAYER_WORK *ew ) ;
static void pshl2e_03_mov00( PLAYER_WORK *ew ) ;
static void pshl2e_03_mov01( PLAYER_WORK *ew ) ;
static void pshl2e_03_die( PLAYER_WORK *ew ) ;
static void pshl2e_04_move( PLAYER_WORK *ew ) ;
static void pshl2e_04_int( PLAYER_WORK *ew ) ;
static void pshl2e_04_mov( PLAYER_WORK *ew ) ;
static void pshl2e_04_die( PLAYER_WORK *ew ) ;
static void pshl2e_05_move( PLAYER_WORK *ew ) ;
static void pshl2e_05_int( PLAYER_WORK *ew ) ;
static void pshl2e_05_mov( PLAYER_WORK *ew ) ;
static void pshl2e_05_die( PLAYER_WORK *ew ) ;
static void pshl2e_06_move( PLAYER_WORK *ew ) ;
static void pshl2e_06_int( PLAYER_WORK *ew ) ;
static void pshl2e_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of God Rugal's set, by the move				*/
/****************************************************************/
PLAYER_WORK *pshl2e_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl2e_move ;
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
		w->ef_w = ew ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl2e_move( PLAYER_WORK *ew )
{
	static void ( *pshl2e_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_00_move,
		pshl2e_01_move,
		pshl2e_02_move,
		pshl2e_03_move,
		pshl2e_04_move,
		pshl2e_05_move,
		pshl2e_06_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl2e_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Reppuken, by step								*/
/*==============================================================*/
static void pshl2e_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl2e_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_00_int,
		pshl2e_00_mov,
		pshl2e_00_die,
		pshl2e_ers
	} ;

	pshl2e_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, twice his size, its speed by strength			*/
/*--------------------------------------------------------------*/
static void pshl2e_00_int( PLAYER_WORK *ew )
{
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
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->chr_dir = w->chr_dir ;
	if( w->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 57.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 57.0f * w->scale.x ) ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x40000 ;
		break ;
	case 1 :
		ew->rate_x = 0x50000 ;
		break ;
	case 2 :
		ew->rate_x = 0x60000 ;
		break ;
	}
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->xyz = w->xyz ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its run, till it leaves the screen or his move is	*/
/*			past												*/
/*--------------------------------------------------------------*/
static void pshl2e_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_0 ++ ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl2e_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl2e_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_00_die0,
		pshl2e_00_die1
	} ;

	pshl2e_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl2e_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	shell_char_set( ew, tbl, 14 ) ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl2e_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Kaiser Wave, by step							*/
/*==============================================================*/
static void pshl2e_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl2e_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_01_int,
		pshl2e_01_mov,
		pshl2e_01_die,
		pshl2e_ers
	} ;

	pshl2e_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him for 180 frames, its vitality, box and	*/
/*			speed by strength									*/
/*--------------------------------------------------------------*/
static void pshl2e_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->shot_take_end = 1 ;
	ew->damage_new = ew->atck_level ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->chr_dir = w->chr_dir ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x50000 ;
		break ;
	case 1 :
		ew->rate_x = 0x60000 ;
		break ;
	case 2 :
		ew->rate_x = 0x70000 ;
		break ;
	}
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( w->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 104.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 104.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 72.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->timer0 = 180 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->rate_gx = 6 ;
	lw->unk_3c6 = 0 ;
	lw->unk_3c7 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till its time is up or it leaves the	*/
/*			screen; a pause between its hits					*/
/*--------------------------------------------------------------*/
static void pshl2e_01_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
			shell_char_move( ew ) ;
		}
		else {
			if( -- ew->utimer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ew->atck_level + 1 ) ;
			}
		}
		return ;
	}
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl2e_01_die( PLAYER_WORK *ew )
{
	static void ( *pshl2e_01_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_01_die0,
		pshl2e_01_die1
	} ;

	pshl2e_01_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl2e_01_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 15 ) ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl2e_01_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Dark Barrier, by step							*/
/*==============================================================*/
static void pshl2e_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl2e_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_02_int,
		pshl2e_02_mov,
		pshl2e_02_die,
		pshl2e_ers
	} ;

	pshl2e_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, small, its time by strength				*/
/*--------------------------------------------------------------*/
static void pshl2e_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = -1 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->chr_dir = w->chr_dir ;
	pshl2e_02_pos( ew ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.2f ;
	ew->scale.y *= 0.2f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->rate_x = 10 ;
	ew->in_screen = 1 ;
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 30 ;
		break ;
	case 1 :
		ew->timer0 = 60 ;
		break ;
	case 2 :
		ew->timer0 = 75 ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			By step: growing, then held							*/
/*--------------------------------------------------------------*/
static void pshl2e_02_mov( PLAYER_WORK *ew )
{
	static void ( *pshl2e_02_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_02_mov0,
		pshl2e_02_mov1
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pshl2e_02_mov_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Grown to twice his size; gone once his move ends		*/
/*			or a shot meets him (his hit_flag)						*/
/*--------------------------------------------------------------*/
static void pshl2e_02_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->rate_x -- ;
	ew->scale.x += 0.2f * w->scale.x ;
	ew->scale.y += 0.2f * w->scale.y ;
	if( ew->rate_x == 0 ){
		ew->routine_1 ++ ;
		ew->scale = w->scale ;
		ew->scale.x *= 2.0f ;
		ew->scale.y *= 2.0f ;
	}
	if( w->pl_damage_flag || w->hit_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	pshl2e_02_pos( ew ) ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held while its time lasts and his move (special 7)	*/
/*			goes on												*/
/*--------------------------------------------------------------*/
static void pshl2e_02_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( -- ew->timer0 <= 0 || w->pl_damage_flag || w->routine_2 != 7 || w->pl_sp_kind != 2 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	else {
		pshl2e_02_pos( ew ) ;
		shell_char_move( ew ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its place before him								*/
/*--------------------------------------------------------------*/
static void pshl2e_02_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 72.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 72.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 52.0f * w->scale.y ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl2e_02_die( PLAYER_WORK *ew )
{
	static void ( *pshl2e_02_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_02_die0,
		pshl2e_02_die1
	} ;

	pshl2e_02_die_tbl[ew->routine_2]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its burst at twice his size, a sound if a shot			*/
/*			met it													*/
/*--------------------------------------------------------------*/
static void pshl2e_02_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_2 ++ ;
	ew->rate_x = 20 ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 9 ) ;
	if( ew->hit_flag ) CpSnd_pl_vo_Req( w, 43 ) ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			Shrunk over 20 frames, then no longer out			*/
/*--------------------------------------------------------------*/
static void pshl2e_02_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->rate_x -- ;
	ew->scale.x -= 0.05f * w->scale.y ;
	ew->scale.y -= 0.05f * w->scale.y ;
	if( ew->rate_x == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->in_screen = 0 ;
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 5's shot, by step						*/
/*==============================================================*/
static void pshl2e_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl2e_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_03_int,
		pshl2e_03_mov,
		pshl2e_03_die,
		pshl2e_ers
	} ;

	pshl2e_03_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, small									*/
/*--------------------------------------------------------------*/
static void pshl2e_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 10 ) ;
	ew->chr_dir = w->chr_dir ;
	if( w->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 96.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 96.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 68.0f * w->scale.y ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.2f ;
	ew->scale.y *= 0.2f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->rate_gx = 6 ;
}

/*--------------------------------------------------------------*/
/*			By step, while it hits								*/
/*--------------------------------------------------------------*/
static void pshl2e_03_mov( PLAYER_WORK *ew )
{
	static void ( *pshl2e_03_jmp_tblb[] )( PLAYER_WORK *ew ) = {
		pshl2e_03_mov00,
		pshl2e_03_mov01
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pshl2e_03_jmp_tblb[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Out to 116 before him, growing for 6 frames; gone	*/
/*			once his move ends or its frame says so (his cg_type)	*/
/*--------------------------------------------------------------*/
static void pshl2e_03_mov00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->pl_damage_flag || !w->cg_type ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	if( ew->chr_dir == 1 ){
		if( ew->xyz.x.w.h >= ( Sint16 )( w->xyz.x.w.h + 116.0f * w->scale.x ) ) ew->xyz.x.w.h = w->xyz.x.w.h + 116.0f * w->scale.x ;
		else ew->xyz.x.w.h += ( Sint16 )( 4.0f * w->scale.x ) ;
	}
	else {
		if( ew->xyz.x.w.h <= ( Sint16 )( w->xyz.x.w.h - 116.0f * w->scale.x ) ) ew->xyz.x.w.h = w->xyz.x.w.h - 116.0f * w->scale.x ;
		else ew->xyz.x.w.h -= ( Sint16 )( 4.0f * w->scale.x ) ;
	}
	ew->rate_gx -- ;
	ew->scale.x *= 1.2f ;
	ew->scale.y *= 1.2f ;
	if( ew->rate_gx == 0 ){
		ew->routine_3 = 1 ;
		ew->scale.x = w->scale.x * 0.7f ;
		ew->scale.y = w->scale.y * 0.7f ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held 116 before him									*/
/*--------------------------------------------------------------*/
static void pshl2e_03_mov01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->pl_damage_flag || !w->cg_type ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 116.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 116.0f * w->scale.x ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl2e_03_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew == w->ef_w ) w->ef_w = 0 ;
	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}

/*==============================================================*/
/*			Special move 6's shot from the air, by step			*/
/*==============================================================*/
static void pshl2e_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl2e_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_04_int,
		pshl2e_04_mov,
		pshl2e_04_die,
		pshl2e_ers
	} ;

	pshl2e_04_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him												*/
/*--------------------------------------------------------------*/
static void pshl2e_04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 16 ) ;
	ew->xyz = w->xyz ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			With him while he is in special move 6 (his move		*/
/*			7), its picture set again at his frame's cg_type 2;		*/
/*			a pause between its hits								*/
/*--------------------------------------------------------------*/
static void pshl2e_04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
			shell_char_move( ew ) ;
		}
		else {
			if( -- ew->utimer == 0 ){
				ew->be_flag = 2 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				ew->damage_new = ew->damage_old = 1 ;
				pshl_tbl_set( ew, 0 ) ;
			}
		}
		return ;
	}
	if( w->cg_type == 2 ){
		ew->timer1 = 1 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, 10 ) ;
	}
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->pl_damage_flag || w->pl_sp_kind != 6 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		pshl2e_04_die( ew ) ;
		return ;
	}
	else ew->xyz = w->xyz ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: its shot no longer out						*/
/*--------------------------------------------------------------*/
static void pshl2e_04_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew == w->ef_w ) w->ef_w = 0 ;
	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
	w->pl_shl_adrs = 0 ;
}

/*==============================================================*/
/*			The Gigantic Pressure's blast, by step				*/
/*==============================================================*/
static void pshl2e_05_move( PLAYER_WORK *ew )
{
	static void ( *pshl2e_05_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_05_int,
		pshl2e_05_mov,
		pshl2e_05_die,
		pshl2e_ers
	} ;

	pshl2e_05_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, half again his size, for 88 frames		*/
/*--------------------------------------------------------------*/
static void pshl2e_05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 11 ) ;
	ew->chr_dir = w->chr_dir ;
	if( ew->chr_dir != 1 ) ew->xyz.x.w.h = w->xyz.x.w.h - 80.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 80.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 1.5f ;
	ew->scale.y *= 1.5f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->rate_x = 88 ;
	CpSnd_pl_vo_Req( w, 51 ) ;
}

/*--------------------------------------------------------------*/
/*			Narrowed and stretched as its time runs out			*/
/*--------------------------------------------------------------*/
static void pshl2e_05_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else ew->rate_x -- ;
	if( ew->rate_x < 28 ) ew->scale.x *= 0.8f ;
	if( ew->rate_x < 48 ) ew->scale.y *= 1.2f ;
	if( w->pl_damage_flag || ew->rate_x == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl2e_05_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew == w->ef_w ) w->ef_w = 0 ;
	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}

/*==============================================================*/
/*			The level 3 super combo's hits, by step: as the		*/
/*			blast's but for its first								*/
/*==============================================================*/
static void pshl2e_06_move( PLAYER_WORK *ew )
{
	static void ( *pshl2e_06_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2e_06_int,
		pshl2e_05_mov,
		pshl2e_05_die,
		pshl2e_ers
	} ;

	pshl2e_06_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, half again his size, faded, its picture	*/
/*			by the hit (his timer0), for 88 frames				*/
/*--------------------------------------------------------------*/
static void pshl2e_06_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, w->timer0 + 12 ) ;
	ew->chr_dir = w->chr_dir ;
	if( ew->chr_dir != 1 ) ew->xyz.x.w.h = w->xyz.x.w.h - 26.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 26.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->draw_type = OBJ_FADE ;
	ew->col.a = 1.0f ;
	ew->col.r = ew->col.g = ew->col.b = 0.35f ;
	ew->scale = w->scale ;
	ew->scale.x *= 1.5f ;
	ew->scale.y *= 1.5f ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->rate_x = 88 ;
	CpSnd_pl_vo_Req( w, 51 ) ;
}

/*--------------------------------------------------------------*/
static void pshl2e_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

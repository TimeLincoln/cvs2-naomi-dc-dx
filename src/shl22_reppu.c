/* Geese's shots: the Shippuken (0), down from the air, the Reppuken (1) along the floor, the
   gust at his hand as he throws it (2), the Raging Storm's blast (3) and a blast no move
   throws (4). In his entrance (type0 1) the Reppuken shakes the screen at the opponent's
   place and tells him so (his timer1). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "chrmove.h"
#include "ef_char.h"
#include "pl16_def.h"

static void pshl16_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type01_die( PLAYER_WORK *ew ) ;
static void type01_die0( PLAYER_WORK *ew ) ;
static void type01_die1( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void pshl16_die( PLAYER_WORK *ew ) ;
static void pshl16_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Geese's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl16_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl16_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = no ;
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
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl16_move( PLAYER_WORK *ew )
{
	static void ( *pshl16_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl16_move_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Shippuken, by step								*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *type00_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		type01_die,
		pshl16_ers
	} ;

	type00_move_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, down at a slant by strength				*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	static Sint32 spd_tbl[6] = {
		-0x28000, -0x30000,
		-0x30000, -0x38000,
		-0x38000, -0x40000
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
	shell_char_set( ew, tbl, w->atck_level ) ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = spd_tbl[ew->atck_level * 2] ;
	ew->rate_gx = 0 ;
	ew->rate_y = spd_tbl[ew->atck_level * 2 + 1] ;
	ew->rate_gy = 0 ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 89.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 89.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen or reaches	*/
/*			the floor											*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pl_rate_add( ew ) ;
	shell_char_move( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
	}
	else if( ew->xyz.y.w.h <= w->land_pos ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		pl_setoff_sd( ew ) ;
	}
}

/*==============================================================*/
/*			The Reppuken, by step								*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *type01_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		type01_die,
		pshl16_ers
	} ;

	type01_move_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him on the floor, its speed by strength		*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew )
{
	static Sint32 ty01_rate_t[3] = { -0x40000, -0x50000, -0x60000 } ;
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
	shell_char_set( ew, tbl, w->atck_level + 3 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = ty01_rate_t[ew->atck_level] ;
	ew->rate_gx = 0 ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( !ew->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 56.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 56.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its run, till it leaves the screen; in his			*/
/*			entrance, till it passes the opponent's place		*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Uint8 past ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pl_rate_add_x( ew ) ;
	shell_char_move( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
	}
	else if( ew->type0 == 1 ){
		past = 0 ;
		if( !w->pl_id ){
			if( pl_init_pos_tbl[em->pl_id].x.l < ew->xyz.x.l ) past = 1 ;
		}
		else if( pl_init_pos_tbl[em->pl_id].x.l > ew->xyz.x.l ) past = 1 ;
		if( past ){
			ew->routine_0 ++ ;
			cam_shake_set( 3 ) ;
			w->timer1 = 1 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void type01_die( PLAYER_WORK *ew )
{
	static void ( *type01_die_tbl[] )( PLAYER_WORK *ew ) = {
		type01_die0,
		type01_die1
	} ;

	type01_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void type01_die0( PLAYER_WORK *ew )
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
	if( ew->type == 0 ){
		shell_char_set( ew, tbl, 14 ) ;
		ew->scale.x *= 0.8f ;
		ew->scale.y *= 0.8f ;
	}
	else shell_char_set( ew, tbl, 13 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void type01_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The gust at his hand, by step						*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *type02_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		type01_die,
		pshl16_ers
	} ;

	type02_move_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void type02_int( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 6 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !ew->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 56.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 56.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Till the Reppuken is thrown or his move is past		*/
/*--------------------------------------------------------------*/
static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( PL16_LW( w )->reppu_flag ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
	}
	else switch( ew->type0 ){
	case 0 :
		if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
			ew->routine_0 ++ ;
			ew->be_flag = 2 ;
		}
		break ;
	case 1 :
		if( w->routine_0 != 1 || w->routine_1 != 7 ) ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			The Raging Storm's blast, by step					*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *type03_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pshl16_die,
		pshl16_ers
	} ;

	type03_move_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, unbeatable									*/
/*--------------------------------------------------------------*/
static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->damage_new = 255 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 15 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 12.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 12.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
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
}

/*--------------------------------------------------------------*/
/*			With him while his move (special 8) goes on, ready	*/
/*			to hit again once it has hit						*/
/*--------------------------------------------------------------*/
static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( PL16_LW( w )->storm_end_flag ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
	}
	else if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( ew->routine_1 ){
		ew->be_flag = 1 ;
		ew->damage_new = 255 ;
		ew->routine_1 = 0 ;
	}
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 12.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 12.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

/*==============================================================*/
/*			A blast no move throws, by step						*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *type04_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pshl16_die,
		pshl16_ers
	} ;

	type04_move_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him for 4 frames, its picture by type0		*/
/*--------------------------------------------------------------*/
static void type04_int( PLAYER_WORK *ew )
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
	if( !ew->type0 ) shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 10 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 12.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 12.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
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
	ew->timer0 = 4 ;
}

/*--------------------------------------------------------------*/
/*			Till its time is up or his move is past				*/
/*--------------------------------------------------------------*/
static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( PL16_LW( w )->storm_end_flag ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
	}
	else if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( w->routine_0 != 1 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: its shot no longer out						*/
/*--------------------------------------------------------------*/
static void pshl16_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = NULL ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = NULL ;
	}
}

/*--------------------------------------------------------------*/
static void pshl16_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/* Guile's shots: the Sonic Boom (also thrown in his entrance) and the Sonic Hurricane, which
   stays at his hands and hits more than once while his move lasts. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl03_00_move( PLAYER_WORK *ew ) ;
static void pshl03_01_move( PLAYER_WORK *ew ) ;
static void pshl03_00_int( PLAYER_WORK *ew ) ;
static void pshl03_01_int( PLAYER_WORK *ew ) ;
static void pshl03_00_mov( PLAYER_WORK *ew ) ;
static void pshl03_01_mov( PLAYER_WORK *ew ) ;
static void pshl03_00_die( PLAYER_WORK *ew ) ;
static void pshl03_00_die0( PLAYER_WORK *ew ) ;
static void pshl03_00_die1( PLAYER_WORK *ew ) ;
static void pshl03_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Guile's set: type 0 the Sonic Boom,		*/
/*			1 the Sonic Hurricane, 2 the entrance's, which		*/
/*			starts at once										*/
/****************************************************************/
PLAYER_WORK *pshl03_00_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl03_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl03_00_move,
		pshl03_01_move,
		pshl03_00_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		w->pl_shl_cnt ++ ;
		ew->jmp_addr = pshl03_set_tbl[type] ;
		ew->type = type ;
		ew->master_add = w ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->square_flag = 0 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	if( type == 2 ) pshl03_00_move( ew ) ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl03_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl03_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl03_00_int,
		pshl03_00_mov,
		pshl03_00_die,
		pshl03_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl03_00_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pshl03_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl03_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl03_01_int,
		pshl03_01_mov,
		pshl03_00_die,
		pshl03_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl03_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Sonic Boom's first step: its boxes, its			*/
/*			picture, its speed by strength and its place		*/
/*==============================================================*/
static void pshl03_00_int( PLAYER_WORK *ew )
{
	static const Sint32 pshl03_00_spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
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
	if( ew->type == 2 ) shell_char_set( ew, tbl, 0 ) ;
	else shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_y = 0 ;
	ew->rate_x = pshl03_00_spd_tbl[ew->atck_level] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 60.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	if( ew->type == 2 ) ew->timer0 = 28 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The Sonic Hurricane's: still, with vitality to		*/
/*			take hits											*/
/*==============================================================*/
static void pshl03_01_int( PLAYER_WORK *ew )
{
	static const Sint32 pshl03_01_spd_tbl[3] = { 0, 0, 0 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = 10 ;
	pshl_tbl_set2( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rate_y = 0 ;
	ew->rate_x = pshl03_01_spd_tbl[ew->atck_level] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 92.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 92.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 60.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->timer0 = 60 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The Sonic Boom's flight, till it leaves the screen	*/
/*			or its time is up									*/
/*==============================================================*/
static void pshl03_00_mov( PLAYER_WORK *ew )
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
			pshl_tbl_set2( ew, 0 ) ;
			ew->rate_x = 0 ;
			ew->rate_gx = 0 ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Sonic Hurricane's, while his move lasts and its	*/
/*			time is not up; a pause between its hits			*/
/*==============================================================*/
static void pshl03_01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 8 ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set2( ew, 0 ) ;
		}
	}
	else if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl03_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl03_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl03_00_die0,
		pshl03_00_die1
	} ;

	pshl03_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst; the Sonic	*/
/*			Hurricane goes on, out again, as a third type		*/
/*--------------------------------------------------------------*/
static void pshl03_00_die0( PLAYER_WORK *ew )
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
	if( ew->type == 1 ){
		ew->be_flag = 1 ;
		ew->routine_0 = 1 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->type = 2 ;
		ew->damage_new = ew->damage_old = 0 ;
		pshl_tbl_set2( ew, 0 ) ;
		shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
		w->pl_shl_cnt ++ ;
		w->pl_shl_adrs = ew ;
	}
	if( ew->type == 0 ) shell_char_set( ew, tbl, 6 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl03_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl03_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

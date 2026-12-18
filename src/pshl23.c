/* Eagle's knocked back shot: a shot met by his swing goes back from him at the height it met him,
   kept between his chest and head, faster up by his swing's strength. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl23_move( PLAYER_WORK *ew ) ;
static void pshl23_int( PLAYER_WORK *ew ) ;
static void pshl23_mov( PLAYER_WORK *ew ) ;
static void pshl23_die( PLAYER_WORK *ew ) ;
static void pshl23_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The shot sw knocked back by him						*/
/****************************************************************/
PLAYER_WORK *pshl23_set( PLAYER_WORK *w, PLAYER_WORK *sw )
{
	PLAYER_WORK *ew ;
	Sint16 y ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pshl23_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = w->atck_level ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		y = sw->xyz.y.w.h ;
		if( w->xyz.y.w.h + 32.0f * w->scale.y > y ) y = w->xyz.y.w.h + ( Sint16 )( 32.0f * w->scale.y ) ;
		else if( w->xyz.y.w.h + 64.0f * w->scale.y < y ) y = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
		ew->xyz.y.w.h = y ;
		ew->obj_prio = 2 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			The shot, by step; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl23_move( PLAYER_WORK *ew )
{
	static void ( *pshl23_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl23_int,
		pshl23_mov,
		pshl23_die,
		pshl23_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl23_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its speed by strength, drawn as he is	*/
/*--------------------------------------------------------------*/
static void pshl23_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3][2] = {
		{ 0x80000, 0 },
		{ 0x80000, 0x20000 },
		{ 0x80000, 0x50000 }
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 0 ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->draw_type = w->draw_type ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight till it leaves the screen, its time ends	*/
/*			or it falls below the floor							*/
/*--------------------------------------------------------------*/
static void pshl23_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( ew->cg_type == 0 ){
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( ew->timer0 -- <= 0 || ew->xyz.y.w.h < w->land_pos ) ew->routine_0 ++ ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out, its burst till its			*/
/*			animation ends										*/
/*--------------------------------------------------------------*/
static void pshl23_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->routine_1 == 0 ){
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
		shell_char_set( ew, tbl, 1 ) ;
	}
	else {
		shell_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
static void pshl23_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/* three more speeds; nothing reads them */
static const Sint32 unused_spd_tbl[3] = { 0x18000, 0x20000, 0x28000 } ;

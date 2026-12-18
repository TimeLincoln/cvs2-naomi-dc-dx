/* Ken's Hadouken: it flies straight till it hits, leaves the screen or its time is up. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl01_00_move( PLAYER_WORK *ew ) ;
static void pshl01_00_int( PLAYER_WORK *ew ) ;
static void pshl01_00_mov( PLAYER_WORK *ew ) ;
static void pshl01_00_die( PLAYER_WORK *ew ) ;
static void pshl01_00_die0( PLAYER_WORK *ew ) ;
static void pshl01_00_die1( PLAYER_WORK *ew ) ;
static void pshl01_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Ken's Hadouken set									*/
/****************************************************************/
PLAYER_WORK *pshl01_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl01_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl01_00_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl01_set_tbl[0] ;
		ew->master_add = w ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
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
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl01_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl01_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl01_00_int,
		pshl01_00_mov,
		pshl01_00_die,
		pshl01_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl01_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: its boxes, its picture, its speed	*/
/*			by strength, and its place before his hands			*/
/*==============================================================*/
static void pshl01_00_int( PLAYER_WORK *ew )
{
	static const Sint32 pshl01_00_spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_x = pshl01_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 87.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 87.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color + ew->type ;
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
/*			is up												*/
/*==============================================================*/
static void pshl01_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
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
static void pshl01_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl01_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl01_00_die0,
		pshl01_00_die1
	} ;

	pshl01_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl01_00_die0( PLAYER_WORK *ew )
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
static void pshl01_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl01_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

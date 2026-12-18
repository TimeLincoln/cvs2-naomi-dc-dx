/* Terry's shots: the Power Geyser's blasts (0 to 2), each one further before him, and the Power
   Wave (6 to 8), which runs along the floor. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"
#include "pl12_def.h"

static void pshl12_move( PLAYER_WORK *ew ) ;
static void pshl12_00_move( PLAYER_WORK *ew ) ;
static void pshl12_00_int( PLAYER_WORK *ew ) ;
static void pshl12_00_mov( PLAYER_WORK *ew ) ;
static void pshl12_00_die( PLAYER_WORK *ew ) ;
static void pshl12_ers( PLAYER_WORK *ew ) ;
static void pshl12_08_move( PLAYER_WORK *ew ) ;
static void pshl12_08_int( PLAYER_WORK *ew ) ;
static void pshl12_08_mov( PLAYER_WORK *ew ) ;
static void pshl12_08_die( PLAYER_WORK *ew ) ;
static void pshl12_08_die0( PLAYER_WORK *ew ) ;
static void pshl12_08_die1( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Terry's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl12_00_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl12_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->dm_rate = w->dm_rate ;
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
static void pshl12_move( PLAYER_WORK *ew )
{
	static void ( *pshl12_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		pshl12_08_move,
		pshl12_08_move,
		pshl12_08_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl12_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			A Power Geyser blast, by step						*/
/*==============================================================*/
static void pshl12_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl12_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_00_int,
		pshl12_00_mov,
		pshl12_00_die,
		pshl12_ers
	} ;

	pshl12_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, 40 further for each blast made, twice	*/
/*			his size; the dust it raises						*/
/*--------------------------------------------------------------*/
static void pshl12_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL12_LOCAL *lw = PL12_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 1 ) ;
	ew->chr_dir = w->chr_dir ;
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 48.0f * w->scale.x ) + lw->geyser_cnt * 40 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 48.0f * w->scale.x ) - lw->geyser_cnt * 40 ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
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
	ef_sp_gr_hit_set( w, 0, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Till it leaves the screen, or his move is past and	*/
/*			its animation ends									*/
/*--------------------------------------------------------------*/
static void pshl12_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: on till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl12_00_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	else ew->no_hit_flag = 1 ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl12_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/*==============================================================*/
/*			The Power Wave, by step								*/
/*==============================================================*/
static void pshl12_08_move( PLAYER_WORK *ew )
{
	static void ( *pshl12_08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_08_int,
		pshl12_08_mov,
		pshl12_08_die,
		pshl12_ers
	} ;

	pshl12_08_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its speed by strength					*/
/*--------------------------------------------------------------*/
static void pshl12_08_int( PLAYER_WORK *ew )
{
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
	shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
	ew->chr_dir = w->chr_dir ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x30000 ;
		ew->rate_gx = 0 ;
		break ;
	case 1 :
		ew->rate_x = 0x40000 ;
		ew->rate_gx = 0 ;
		break ;
	case 2 :
		ew->rate_x = 0x50000 ;
		ew->rate_gx = 0 ;
		break ;
	}
	if( !ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 57.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 57.0f * w->scale.x ) ;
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
/*			Its run, till it leaves the screen					*/
/*--------------------------------------------------------------*/
static void pshl12_08_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl12_08_die( PLAYER_WORK *ew )
{
	static void ( *pshl12_08_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_08_die0,
		pshl12_08_die1
	} ;

	pshl12_08_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl12_08_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 12 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl12_08_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

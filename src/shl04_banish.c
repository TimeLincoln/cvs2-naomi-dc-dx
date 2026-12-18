/* Zangief's Banishing Flat: a shot held at his hand while his move's frame lasts, which wipes
   out the opponent's shots. */
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl04_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void pshl04_die( PLAYER_WORK *ew ) ;
static void pshl04_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Banishing Flat's shot set						*/
/****************************************************************/
PLAYER_WORK *pshl04_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl04_move ;
		ew->type = type ;
		ew->type0 = type0 ;
		ew->atck_level = w->atck_level ;
		ew->square_flag = 0 ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->pl_no = w->pl_id ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl04_move( PLAYER_WORK *ew )
{
	static void ( *pshl04_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl04_move_jmp_tbl[ew->type]( ew ) ;
}

static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pshl04_die,
		pshl04_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes and its picture by strength, and no		*/
/*			vitality to lose									*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 0 ;
	ew->range_l = ew->range_r = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type00_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at his hand while his move's frame lasts		*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( w->cg_prm == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 75.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 75.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 71.0f * w->scale.y ) ;
}

/*--------------------------------------------------------------*/
static void pshl04_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl04_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

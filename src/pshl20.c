/* Balrog's shot: the Gigaton Blow's, held at him while his move (special 8) goes on, drawn behind
   him at frames with a loose part behind. */
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl20_000_move( PLAYER_WORK *ew ) ;
static void pshl20_000_int( PLAYER_WORK *ew ) ;
static void pshl20_000_mov( PLAYER_WORK *ew ) ;
static void move_free( PLAYER_WORK *ew ) ;
static void move_damg( PLAYER_WORK *ew ) ;
static void pshl20_000_die( PLAYER_WORK *ew ) ;
static void pshl20_000_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Balrog's set								*/
/****************************************************************/
PLAYER_WORK *pshl20_00_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl20_000_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_no ;
		ew->square_flag = 0 ;
		ew->type = no ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->be_flag = 1 ;
		ew->obj_prio = 5 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			The Gigaton Blow's shot, by step; gone once his		*/
/*			work is another fighter's							*/
/*==============================================================*/
static void pshl20_000_move( PLAYER_WORK *ew )
{
	static void ( *pshl20_000_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl20_000_int,
		pshl20_000_mov,
		pshl20_000_die,
		pshl20_000_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl20_000_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, its vitality without end					*/
/*--------------------------------------------------------------*/
static void pshl20_000_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->xyz = w->xyz ;
	ew->damage_new = 0xff ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set2( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 0 ) ;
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
/*			By step: at him, or again after a hit				*/
/*--------------------------------------------------------------*/
static void pshl20_000_mov( PLAYER_WORK *ew )
{
	static void ( *pshl20_00_mov_jp[] )( PLAYER_WORK *ew ) = {
		move_free,
		move_damg,
		move_damg,
		move_damg
	} ;

	pshl20_00_mov_jp[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him while his move (special 8) goes on			*/
/*--------------------------------------------------------------*/
static void move_free( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_2 != 8 ) ew->routine_0 ++ ;
	else {
		ew->xyz.x.w.h = w->xyz.x.w.h ;
		ew->xyz.y.w.h = w->xyz.y.w.h ;
		if( !w->code_ptr->free_no ) ew->be_flag = 2 ;
		else ew->be_flag = 1 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, 0 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: on again									*/
/*--------------------------------------------------------------*/
static void move_damg( PLAYER_WORK *ew )
{
	ew->be_flag = 1 ;
	ew->damage_new = 0xff ;
	ew->routine_1 = 0 ;
	pshl_tbl_set2( ew, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Its end: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl20_000_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
	if( ew->reflect_flag ){
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else w->pl_shl_adrs = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl20_000_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

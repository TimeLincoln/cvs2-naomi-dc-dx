/* M. Bison's Psycho Shot: a shot held on him while his move's frame lasts. */
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl0a_move( PLAYER_WORK *ew ) ;
static void pshl0a_int( PLAYER_WORK *ew ) ;
static void pshl0a_mov( PLAYER_WORK *ew ) ;
static void pshl0a_die( PLAYER_WORK *ew ) ;
static void pshl0a_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Psycho Shot's shot set							*/
/****************************************************************/
PLAYER_WORK *pshl0a_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl0a_move ;
		ew->type = 0 ;
		ew->type0 = 0 ;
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
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl0a_move( PLAYER_WORK *ew )
{
	static void ( *pshl0a_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0a_int,
		pshl0a_mov,
		pshl0a_die,
		pshl0a_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0a_move_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes and its picture		*/
/*--------------------------------------------------------------*/
static void pshl0a_int( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 0 ) ;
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
	pshl0a_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held on him while his move's frame lasts			*/
/*--------------------------------------------------------------*/
static void pshl0a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( w->cg_type != 1 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
static void pshl0a_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl0a_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

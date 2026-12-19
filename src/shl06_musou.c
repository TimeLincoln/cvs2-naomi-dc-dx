/* E. Honda's Oni-Musou: a shot held on him while his move lasts, which takes any number of hits. */
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl06_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void move_free( PLAYER_WORK *ew ) ;
static void move_damg( PLAYER_WORK *ew ) ;
static void pshl06_die( PLAYER_WORK *ew ) ;
static void pshl06_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Oni-Musou's shot set							*/
/****************************************************************/
PLAYER_WORK *pshl06_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl06_move ;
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
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl06_move( PLAYER_WORK *ew )
{
	static void ( *pshl06_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl06_move_jmp_tbl[ew->type]( ew ) ;
}

static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pshl06_die,
		pshl06_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes and its picture, and all the vitality		*/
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
	ew->damage_new = 255 ;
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
	type00_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held on him; struck, ready again at once			*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_free,
		move_damg,
		move_damg,
		move_damg
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void move_free( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( w->cg_type == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	ew->xyz = w->xyz ;
}

static void move_damg( PLAYER_WORK *ew )
{
	ew->be_flag = 1 ;
	ew->damage_new = 255 ;
	ew->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl06_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl06_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

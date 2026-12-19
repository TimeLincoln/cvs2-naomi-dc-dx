/* Akuma's effects: a loose part, a work drawn from pictures his frames name just behind
   him, following him each frame. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void efct0d_move( PLAYER_WORK *ew ) ;
static void efct0d_int( PLAYER_WORK *ew ) ;
static void efct0d_mov( PLAYER_WORK *ew ) ;
static void efct0d_die( PLAYER_WORK *ew ) ;
static void efct0d_ers( PLAYER_WORK *ew ) ;
static void efct0d_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct0d_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct0d_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void efct0d_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct0d_int,
		efct0d_mov,
		efct0d_die,
		efct0d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place and		*/
/*			colours taken, its way 0							*/
/*==============================================================*/
static void efct0d_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	efct0d_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following him, 5 (by its size) less in x while		*/
/*			his chr_dir is set; gone once his work is			*/
/*			another fighter's									*/
/*==============================================================*/
static void efct0d_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct0d_char_set( ew ) ;
	ew->xyz = w->xyz ;
	if( w->chr_dir ) ew->xyz.x.w.h -= ( int )( ew->scale.x * 5.0f ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct0d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct0d_ers( ew ) ;
}

static void efct0d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part, set		*/
/*			again each frame; hidden for none					*/
/*==============================================================*/
static void efct0d_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->free_no ){
		ew->in_screen = 1 ;
		ef_char_set( ew, tbl, w->code_ptr->free_no ) ;
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

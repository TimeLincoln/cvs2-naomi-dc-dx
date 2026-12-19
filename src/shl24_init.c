/* Raiden's effects: a loose part, a work drawn from pictures his frames name, following him each
   frame, at priority 2 and last in it. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void efct18_move( PLAYER_WORK *ew ) ;
static void efct18_int( PLAYER_WORK *ew ) ;
static void efct18_mov( PLAYER_WORK *ew ) ;
static void efct18_die( PLAYER_WORK *ew ) ;
static void efct18_ers( PLAYER_WORK *ew ) ;
static void efct18_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct18_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = efct18_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is at priority 2, last in	*/
/*			it, and its step run unless a super stops the		*/
/*			screen												*/
/*==============================================================*/
static void efct18_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct18_int,
		efct18_mov,
		efct18_die,
		efct18_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = 2 ;
	ew->prio_level = -1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void efct18_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct18_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void efct18_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct18_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct18_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct18_ers( ew ) ;
}

static void efct18_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't	*/
/*			unless a hit stops him, hidden for none				*/
/*==============================================================*/
static void efct18_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->free_no ){
		ew->in_screen = 1 ;
		if( ew->dir == w->code_ptr->free_no ){
			if( w->hs_timer2 == 0 ) ef_char_move( ew ) ;
		}
		else {
			ew->dir = w->code_ptr->free_no ;
			ef_char_set( ew, tbl, w->code_ptr->free_no ) ;
		}
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

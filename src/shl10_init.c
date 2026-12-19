/* M. Bison's effects: a loose part, a work drawn from pictures his frames name just behind
   him, following him each frame, tinted purple. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void efct0a_move( PLAYER_WORK *ew ) ;
static void efct0a_int( PLAYER_WORK *ew ) ;
static void efct0a_mov( PLAYER_WORK *ew ) ;
static void efct0a_die( PLAYER_WORK *ew ) ;
static void efct0a_ers( PLAYER_WORK *ew ) ;
static void efct0a_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct0a_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct0a_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: his size taken, just behind him, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void efct0a_move( PLAYER_WORK *ew )
{
	static void ( *efct0a_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		efct0a_int,
		efct0a_mov,
		efct0a_die,
		efct0a_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) efct0a_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void efct0a_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct0a_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void efct0a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct0a_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct0a_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct0a_ers( ew ) ;
}

static void efct0a_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none; tinted purple unless its cg_type	*/
/*			is set												*/
/*==============================================================*/
static void efct0a_char_set( PLAYER_WORK *ew )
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
	if( ew->cg_type == 0 ){
		ew->draw_type = OBJ_FADE ;
		ew->col.r = 0.6f ;
		ew->col.g = 0.3f ;
		ew->col.b = 0.6f ;
	}
	else {
		ew->draw_type = 0 ;
		ew->col.r = 1.0f ;
		ew->col.g = 1.0f ;
		ew->col.b = 1.0f ;
	}
}

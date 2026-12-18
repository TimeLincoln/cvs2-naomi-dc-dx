/* Mai's effects: her loose parts, works drawn twice her size from pictures her frames name, one
   behind her and one in front, and one behind another of her works, each following its own. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void free14_move( PLAYER_WORK *ew ) ;
static void free14_ps_move( PLAYER_WORK *ew ) ;
static void free14_int( PLAYER_WORK *ew ) ;
static void free14_ps_int( PLAYER_WORK *ew ) ;
static void free14_mov( PLAYER_WORK *ew ) ;
static void free14_ps_mov( PLAYER_WORK *ew ) ;
static void free14_die( PLAYER_WORK *ew ) ;
static void free14_ers( PLAYER_WORK *ew ) ;
static void free14_char_set( PLAYER_WORK *ew ) ;
static void efct14_char_set( PLAYER_WORK *ew ) ;
static void free14_ps_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her parts set up when she comes in, the one behind	*/
/*			her (type 0) and the one in front (1); the last		*/
/*			work returned										*/
/****************************************************************/
PLAYER_WORK *efct14_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free14_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
	}
	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free14_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = 1 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/****************************************************************/
/*			A part behind her work mw; its work returned		*/
/****************************************************************/
PLAYER_WORK *free14_ps_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *w = mw->master_add ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free14_ps_move ;
		ew->master_add = w ;
		ew->ef_w = mw ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is at twice her size, just	*/
/*			behind her or in front, and its step run unless a	*/
/*			super stops the screen								*/
/*==============================================================*/
static void free14_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		free14_int,
		free14_mov,
		free14_die,
		free14_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	if( ew->type == 0 ) ew->prio_level = w->prio_level - 1 ;
	else ew->prio_level = w->prio_level + 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The same, just behind her work						*/
/*==============================================================*/
static void free14_ps_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		free14_ps_int,
		free14_ps_mov,
		free14_die,
		free14_ers
	} ;
	PLAYER_WORK *mw = ew->ef_w ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = mw->obj_prio ;
	ew->prio_level = mw->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, picture, place and		*/
/*			colours taken, its way 0							*/
/*==============================================================*/
static void free14_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	if( ew->type == 0 ) free14_char_set( ew ) ;
	else efct14_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void free14_ps_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *mw = ew->ef_w ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	free14_ps_char_set( ew ) ;
	ew->xyz = mw->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following her, or her work; ended once that ends,	*/
/*			gone once her work is another fighter's				*/
/*==============================================================*/
static void free14_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( w->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( ew->type == 0 ) free14_char_set( ew ) ;
	else efct14_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

static void free14_ps_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *mw = ew->ef_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( mw->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else free14_ps_char_set( ew ) ;
	ew->chr_dir = mw->chr_dir ;
	ew->xyz = mw->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void free14_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	free14_ers( ew ) ;
}

static void free14_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't	*/
/*			unless a hit stops her, hidden for none				*/
/*==============================================================*/
static void free14_char_set( PLAYER_WORK *ew )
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

static void efct14_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->efct_no ){
		ew->in_screen = 1 ;
		if( ew->dir == w->code_ptr->efct_no ){
			if( w->hs_timer2 == 0 ) ef_char_move( ew ) ;
		}
		else {
			ew->dir = w->code_ptr->efct_no ;
			ef_char_set( ew, tbl, w->code_ptr->efct_no ) ;
		}
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

/* the picture her work's frame names */
static void free14_ps_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *mw = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( mw->code_ptr->free_no ){
		ew->in_screen = 1 ;
		if( ew->dir == mw->code_ptr->free_no ){
			if( w->hs_timer2 == 0 ) ef_char_move( ew ) ;
		}
		else {
			ew->dir = mw->code_ptr->free_no ;
			ef_char_set( ew, tbl, mw->code_ptr->free_no ) ;
		}
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

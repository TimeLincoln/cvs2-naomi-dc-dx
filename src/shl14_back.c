/* Morrigan's loose part for one of her own works: a work drawn from the picture the other
   work's frame names, just behind it, following it each frame. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void efct_move( PLAYER_WORK *ew ) ;
static void efct_int( PLAYER_WORK *ew ) ;
static void efct_mov( PLAYER_WORK *ew ) ;
static void efct_die( PLAYER_WORK *ew ) ;
static void efct_ers( PLAYER_WORK *ew ) ;
static void efct_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Set for work mw; its work returned					*/
/****************************************************************/
PLAYER_WORK *efct0e_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *w = mw->master_add ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->ef_w = mw ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as the work is, just behind it,	*/
/*			and its step run unless a super stops the screen	*/
/*==============================================================*/
static void efct_move( PLAYER_WORK *ew )
{
	static void ( *efct_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		efct_int,
		efct_mov,
		efct_die,
		efct_ers
	} ;
	PLAYER_WORK *mw = ew->ef_w ;

	ew->obj_prio = mw->obj_prio ;
	ew->prio_level = mw->prio_level - 1 ;
	ew->draw_type = mw->draw_type ;
	ew->col = mw->col ;
	ew->scale = mw->scale ;
	if( special_req_ck() == 0 ) efct_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data taken, and the work's		*/
/*			picture, place, way and colours						*/
/*==============================================================*/
static void efct_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *mw = ew->ef_w ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct_char_set( ew ) ;
	ew->xyz = mw->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = mw->obj_color ;
	ew->chr_dir = mw->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following the work; gone once it is gone, ending or	*/
/*			another fighter's									*/
/*==============================================================*/
static void efct_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *mw = ew->ef_w ;

	if( mw == NULL || mw->routine_0 > 1 ){
		Push_work( ew ) ;
		return ;
	}
	if( ew->pl_type != mw->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct_char_set( ew ) ;
	ew->chr_dir = mw->chr_dir ;
	ew->xyz = mw->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct_ers( ew ) ;
}

static void efct_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture the work's frame names for the part:	*/
/*			shown and started when it changes, run on while it	*/
/*			doesn't, hidden for none							*/
/*==============================================================*/
static void efct_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *mw = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( mw->code_ptr->free_no ){
		ew->in_screen = 1 ;
		if( ew->dir == mw->code_ptr->free_no ) ef_char_move( ew ) ;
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

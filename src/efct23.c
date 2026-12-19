/* Eagle's effects: a loose part, a work drawn from pictures his frames name just behind him,
   following him each frame, and the flash of his counter super combo's swings. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void efct23_move( PLAYER_WORK *ew ) ;
static void efct23_int( PLAYER_WORK *ew ) ;
static void efct23_mov( PLAYER_WORK *ew ) ;
static void efct23_die( PLAYER_WORK *ew ) ;
static void efct23_ers( PLAYER_WORK *ew ) ;
static void efct23_char_set( PLAYER_WORK *ew ) ;
static void smoke23_move( PLAYER_WORK *ew ) ;
static void smoke23_int( PLAYER_WORK *ew ) ;
static void smoke23_mov( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct23_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = efct23_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen; at	*/
/*			priority 2 from picture 7 on						*/
/*==============================================================*/
static void efct23_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct23_int,
		efct23_mov,
		efct23_die,
		efct23_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
	if( ew->dir >= 7 ) ew->obj_prio = 2 ;
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void efct23_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct23_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = ( ew->dir >= 7 ) ? 5 : 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void efct23_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct23_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct23_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct23_ers( ew ) ;
}

static void efct23_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part: shown and	*/
/*			started when it changes, last in its priority from	*/
/*			picture 7 on, run on while it doesn't unless a hit	*/
/*			stops him, hidden for none							*/
/*==============================================================*/
static void efct23_char_set( PLAYER_WORK *ew )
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
			ew->dst_mode = ( ew->dir >= 7 ) ? 5 : 1 ;
		}
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			The flash of his counter super combo's swings; its	*/
/*			work returned										*/
/****************************************************************/
PLAYER_WORK *efct23_smoke_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = smoke23_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void smoke23_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		smoke23_int,
		smoke23_mov,
		efct23_die,
		efct23_ers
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
/*			The first step: picture 5 of his, at his place and	*/
/*			way, with his colours								*/
/*==============================================================*/
static void smoke23_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 5 ) ;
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
/*			Following him: picture 6 once picture 5 has run		*/
/*			out, unless his frame names picture 4 for it; gone	*/
/*			when 6 has run out, or once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void smoke23_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ef_char_move( ew ) ;
	if( ew->routine_1 == 0 ){
		if( w->code_ptr->free_no != 4 && ew->cg_end_flag < 0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, 6 ) ;
		}
	}
	else if( ew->cg_end_flag < 0 ) Push_work( ew ) ;
}

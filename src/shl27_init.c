/* The effects of Benimaru, Yuri and King: their loose parts, works drawn from pictures their
   frames name, one behind the fighter and one in front, and a third for a fighter that has one,
   following the fighter each frame. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static PLAYER_WORK *free_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *shl27_third_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *efct_set( PLAYER_WORK *w ) ;
static void free1e_move( PLAYER_WORK *ew ) ;
static void efct1b_move( PLAYER_WORK *ew ) ;
static void shl27_third_main( PLAYER_WORK *ew ) ;
static void free1e_int( PLAYER_WORK *ew ) ;
static void efct1b_int( PLAYER_WORK *ew ) ;
static void shl27_third_init( PLAYER_WORK *ew ) ;
static void free1e_mov( PLAYER_WORK *ew ) ;
static void efct1b_mov( PLAYER_WORK *ew ) ;
static void shl27_third_move( PLAYER_WORK *ew ) ;
static void efct1b_die( PLAYER_WORK *ew ) ;
static void efct1b_ers( PLAYER_WORK *ew ) ;
static void free1e_char_set( PLAYER_WORK *ew ) ;
static void efct1b_char_set( PLAYER_WORK *ew ) ;
static void shl27_third_char( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Each fighter's parts set up as the fighter comes	*/
/*			in: the ones behind and in front, or the third		*/
/*			alone												*/
/****************************************************************/
void efct1b_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	return ;
}

void shl27_third_ef_init( PLAYER_WORK *w )
{
	shl27_third_set( w ) ;
	return ;
}

void efct1c_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	return ;
}

void efct1d_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	return ;
}

/*==============================================================*/
/*			The work of the part behind the fighter, of the		*/
/*			third, and of the one in front						*/
/*==============================================================*/
static PLAYER_WORK *free_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free1e_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

static PLAYER_WORK *shl27_third_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = shl27_third_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
		ew->obj_prio = 0 ;
	}
	return ew ;
}

static PLAYER_WORK *efct_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct1b_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as the fighter is, just behind	*/
/*			or in front, and its step run unless a super stops	*/
/*			the screen											*/
/*==============================================================*/
static void free1e_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		free1e_int,
		free1e_mov,
		efct1b_die,
		efct1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void efct1b_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct1b_int,
		efct1b_mov,
		efct1b_die,
		efct1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* the third: drawn as the fighter is, at its own priority */
static void shl27_third_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_third_init,
		shl27_third_move,
		efct1b_die,
		efct1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: the data, picture, place, way and	*/
/*			colours taken, hidden								*/
/*==============================================================*/
static void free1e_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	free1e_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void efct1b_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct1b_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void shl27_third_init( PLAYER_WORK *ew )
{
	free1e_int( ew ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following the fighter; gone once its work is		*/
/*			another fighter's									*/
/*==============================================================*/
static void free1e_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	free1e_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

static void efct1b_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct1b_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

static void shl27_third_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	shl27_third_char( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct1b_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct1b_ers( ew ) ;
}

static void efct1b_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture the fighter's frame names for the		*/
/*			part: shown and started when it changes, run on		*/
/*			while it doesn't, hidden for none					*/
/*==============================================================*/
static void free1e_char_set( PLAYER_WORK *ew )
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

static void efct1b_char_set( PLAYER_WORK *ew )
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

/* the third's, its frame's unk_0b */
static void shl27_third_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->land_high ){
		ew->in_screen = 1 ;
		if( ew->dir == w->code_ptr->land_high ){
			if( w->hs_timer2 == 0 ) ef_char_move( ew ) ;
		}
		else {
			ew->dir = w->code_ptr->land_high ;
			ef_char_set( ew, tbl, w->code_ptr->land_high ) ;
		}
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

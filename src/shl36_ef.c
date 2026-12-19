/* Maki's effects: her loose parts, two works drawn from pictures her frames name, one behind her
   and one in front, following her each frame (her own copy of shl00_init.c's); and two more, one
   on the floor under her, and one at her place through her move 7. */
#define SHL36_EF_SET_NEW
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static PLAYER_WORK *free_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *efct_set( PLAYER_WORK *w ) ;
static void free_move( PLAYER_WORK *ew ) ;
static void efct_move( PLAYER_WORK *ew ) ;
static void free_int( PLAYER_WORK *ew ) ;
static void efct_int( PLAYER_WORK *ew ) ;
static void free_mov( PLAYER_WORK *ew ) ;
static void efct_mov( PLAYER_WORK *ew ) ;
static void efct_die( PLAYER_WORK *ew ) ;
static void efct_ers( PLAYER_WORK *ew ) ;
static void free_char_set( PLAYER_WORK *ew ) ;
static void efct_char_set( PLAYER_WORK *ew ) ;
static void pls24_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her parts set up when she comes in					*/
/****************************************************************/
void efct24_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	return ;
}

/*==============================================================*/
/*			The work of the part behind her, and of the one in	*/
/*			front												*/
/*==============================================================*/
static PLAYER_WORK *free_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

static PLAYER_WORK *efct_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is, and its step run		*/
/*			unless a super stops the screen						*/
/*==============================================================*/
static void free_move( PLAYER_WORK *ew )
{
	static void ( *free_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		free_int,
		free_mov,
		efct_die,
		efct_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	if( special_req_ck() == 0 ) free_jmp_tbl[ew->routine_0]( ew ) ;
}

static void efct_move( PLAYER_WORK *ew )
{
	static void ( *efct_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		efct_int,
		efct_mov,
		efct_die,
		efct_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	if( special_req_ck() == 0 ) efct_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, picture, place and		*/
/*			colours taken, just behind her or in front			*/
/*==============================================================*/
static void free_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	free_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void efct_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following her; gone once her work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void free_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	free_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
}

static void efct_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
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
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void free_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->free_no ){
		ew->in_screen = 1 ;
		if( ew->dir == w->code_ptr->free_no ) ef_char_move( ew ) ;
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

static void efct_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->efct_no ){
		ew->in_screen = 1 ;
		if( ew->dir == w->code_ptr->efct_no ) ef_char_move( ew ) ;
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

/****************************************************************/
/*			An effect of hers, of kind type						*/
/****************************************************************/
PLAYER_WORK *pls24_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls24_move ;
		ew->type = type ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/* drawn as she is; still while a super stops the screen */
static void pls24_move( PLAYER_WORK *ew )
{
	static void ( *pls24_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) pls24_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 28, 88 over the floor at her x,		*/
/*			till its animation ends								*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		efct_die,
		efct_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	ef_char_set( ew, tbl, 28 ) ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h = w->land_pos + 88 ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type00_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1: picture 29 at her place through her move 7,	*/
/*			then picture 30 once her free_no leaves 21		*/
/*			to 26, till its animation ends						*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		efct_die,
		efct_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	ef_char_set( ew, tbl, 29 ) ;
	ew->xyz = w->xyz ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 ){
		ew->xyz = w->xyz ;
		if( ew->routine_1 == 0 ){
			if( w->code_ptr->free_no >= 21 && w->code_ptr->free_no <= 26 ) ef_char_move( ew ) ;
			else {
				ew->routine_1 ++ ;
				ef_char_set( ew, tbl, 30 ) ;
			}
		}
		else {
			ef_char_move( ew ) ;
			if( ew->cg_end_flag < 0 ){
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
			}
		}
	}
	else {
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
}

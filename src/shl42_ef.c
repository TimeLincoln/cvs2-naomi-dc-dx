/* Hibiki's effects: her loose parts, two works drawn from pictures her frames name, one behind her
   and one in front, following her each frame (her own copy of shl00_init.c's); and works drawn from
   her pictures at her size and colour, each kind by its own steps, among them one over the screen
   and one at a mark on the opponent. */
#include "work.h"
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
static void pls2a_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void efct_die( PLAYER_WORK *ew ) ;
static void efct_ers( PLAYER_WORK *ew ) ;
static void free_char_set( PLAYER_WORK *ew ) ;
static void efct_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her parts set up when she comes in					*/
/****************************************************************/
void efct2a_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	return ;
}

/* the work of the part behind her */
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

/****************************************************************/
/*			An effect of hers, of kind type, piece no			*/
/****************************************************************/
PLAYER_WORK *pls2a_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls2a_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/* the work of the part in front of her */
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

/* drawn at half its colours */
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
	ew->draw_type |= OBJ_FADE ;
	ew->col.r = 0.5f ;
	ew->col.g = 0.5f ;
	ew->col.b = 0.5f ;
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

/* gone with her work or her pl_damage_flag; its steps wait while the opponent's pl_special_req is set */
static void pls2a_move( PLAYER_WORK *ew )
{
	static void ( *pls2a_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type || w->pl_damage_flag ){
		Push_work( ew ) ;
		return ;
	}
	if( em->pl_special_req == 0 ) pls2a_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 55 at her place, till its animation	*/
/*			ends												*/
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

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 55 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/* kinds 0 and 1 */
static void type00_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: a picture by its piece no at a mark on her,	*/
/*			till its animation ends								*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type00_mov,
		efct_die,
		efct_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	Sint16 pos_tbl[7][2] = { { 38, 30 }, { 44, 16 }, { 24, 26 }, { 24, 26 }, { 5, 46 }, { 14, 38 }, { 4, 39 } } ;
	Sint16 char_tbl[7] = { 56, 56, 56, 57, 57, 58, 57 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, char_tbl[ew->type0] ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	if( !ew->chr_dir ) ew->xyz.x.w.h -= pos_tbl[ew->type0][0] ;
	else ew->xyz.x.w.h += pos_tbl[ew->type0][0] ;
	ew->xyz.y.w.h += pos_tbl[ew->type0][1] ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Kind 2: picture 61 over the screen, 64 times wide	*/
/*			and 32 high, while her elem_disp is set				*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		efct_die,
		efct_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 61 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 4 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->in_screen = 1 ;
	ew->scale.x = 64.0f ;
	ew->scale.y = 32.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h = scroll_work.center_x.w.h - 224 ;
	ew->xyz.y.w.h = scroll_work.center_y.w.h + 224 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->elem_disp == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 3: picture 62 at a mark on the opponent, by	*/
/*			its character, at her size; while its frame's cg_type	*/
/*			is set the opponent's frame is held					*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		efct_die,
		efct_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[PL_MAX][2] = {
		{ 2, 70 }, { 2, 70 }, { 0, 64 }, { 12, 74 }, { -24, 70 }, { -2, 62 }, { -10, 58 }, { 2, 62 },
		{ 15, 65 }, { -5, 85 }, { -8, 62 }, { 4, 58 }, { 12, 62 }, { 2, 70 }, { 6, 58 }, { 2, 70 },
		{ 10, 70 }, { -18, 76 }, { 0, 70 }, { -4, 70 }, { 8, 60 }, { -4, 66 }, { -2, 72 }, { -20, 74 },
		{ -6, 84 }, { -6, 85 }, { 4, 68 }, { 8, 74 }, { 2, 64 }, { -4, 72 }, { 0, 62 }, { -18, 76 },
		{ -28, 69 }, { 2, 68 }, { -6, 70 }, { -6, 76 }, { -12, 72 }, { -4, 72 }, { 9, 61 }, { -18, 77 },
		{ -8, 73 }, { 2, 67 }, { 12, 58 }, { -6, 52 }, { 14, 64 }, { 2, 70 }, { -6, 85 }, { -16, 68 },
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 62 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = em->chr_dir ;
	ew->in_screen = 1 ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->xyz = em->xyz ;
	if( em->chr_dir == 0 ) ew->xyz.x.w.h += ( Sint16 )( pos_tbl[em->pl_type][0] * w->scale.x ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( pos_tbl[em->pl_type][0] * w->scale.x ) ;
	ew->xyz.y.w.h += ( Sint16 )( pos_tbl[em->pl_type][1] * w->scale.y ) ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ef_char_move( ew ) ;
	if( ew->cg_type ) em->cg_ctr = 32 ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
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

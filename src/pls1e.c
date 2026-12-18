/* Nakoruru's effects: works drawn from her pictures, each kind run by its own routines: two over
   her in super combo 2's prayer, two that follow her frames in her moves, one thrown off the
   screen in her entrance, and the one in her third win pose that Mamahaha flies to. */
#include "pl_char.h"
#include "o_sub1.h"
#include "effect.h"
#include "pl1e_def.h"

static void pls1e_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void ty00_m01( PLAYER_WORK *ew ) ;
static void ty00_m02( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void ty01_m00( PLAYER_WORK *ew ) ;
static void ty01_m01( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void ty05_m00( PLAYER_WORK *ew ) ;
static void ty05_m01( PLAYER_WORK *ew ) ;
static void pls1e_die( PLAYER_WORK *ew ) ;
static void pls1e_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers, by its number, and its work		*/
/****************************************************************/
PLAYER_WORK *pls1e_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls1e_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = -1 ;
	}
	return ew ;
}

/* each effect run by its kind, freed once its fighter's work holds another fighter */
static void pls1e_move( PLAYER_WORK *ew )
{
	static void ( *pls1e_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move,
		type05_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls1e_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: over her head while her prayer lasts		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls1e_die,
		pls1e_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* her data and colours, its picture 0 at her place, unseen at first */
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
	ef_char_set( ew, tbl, 0 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->draw_type = w->draw_type ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->xyz = w->xyz ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->col.a = 0.0f ;
	ew->timer0 = 16 ;
	type00_mov( ew ) ;
}

/* over her while she prays; its steps are picked by routine_0, so only the second runs */
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00,
		ty00_m01,
		ty00_m02
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y * 64.0f ) ;
	ef_char_move( ew ) ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* faded in over 16 frames, to her colours */
static void ty00_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->col.a += 0.0625f ;
	if( ew->timer0-- == 0 ){
		ew->routine_1 ++ ;
		ew->col = w->col ;
		return ;
	}
	if( PL1E_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->routine_1 ++ ;
	}
}

/* till the prayer ends */
static void ty00_m01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( PL1E_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->timer0 = 40 ;
	}
}

/* shrunk away in 40 frames */
static void ty00_m02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->scale.x -= w->scale.x / 40.0f ;
	ew->scale.y -= w->scale.y / 40.0f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: on her, taller, while her prayer lasts		*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pls1e_die,
		pls1e_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 1 ) ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y * 1.1f ;
	ew->scale.z = w->scale.z ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type01_mov( ew ) ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty01_m00,
		ty01_m01
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
	tbl[ew->routine_1]( ew ) ;
}

/* till the prayer ends */
static void ty01_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( PL1E_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->timer0 = 40 ;
	}
}

/* widened and faded out in 40 frames */
static void ty01_m01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->scale.x += w->scale.x / 40.0f / 2.0f ;
	ew->col.a -= 0.025f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 2: on her while her frame's cg_type is set		*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *type02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pls1e_die,
		pls1e_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) type02_jmp_tbl[ew->routine_0]( ew ) ;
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
	ef_char_set( ew, tbl, 19 ) ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_type == 0 || w->pl_damage_flag != 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			Kind 3: kind 2 with picture 23						*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *type03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pls1e_die,
		pls1e_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) type03_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 23 ) ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_type == 0 || w->pl_damage_flag != 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			Kind 4: from 60 before her, off the screen			*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *type04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pls1e_die,
		pls1e_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
	}
	else {
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = -1 ;
		type04_jmp_tbl[ew->routine_0]( ew ) ;
	}
}

static void type04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 25 ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ){
		ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 60.0f ) ;
		ew->rate_x = 0x40000 ;
	}
	else {
		ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 60.0f ) ;
		ew->rate_x = -0x40000 ;
	}
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/* moved while its frame's cg_type is set, till it leaves the screen */
static void type04_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_type != 0 ) ew->xyz.x.l += ew->rate_x ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 5: her third win pose's, from off the screen	*/
/*			behind her for 72 frames, then still while			*/
/*			Mamahaha comes to it (her win_ef_step)					*/
/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *type05_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		pls1e_die,
		pls1e_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
	}
	else {
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = -1 ;
		type05_jmp_tbl[ew->routine_0]( ew ) ;
	}
}

static void type05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 26 ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir == 0 ){
		ew->rate_x = -0x38000 ;
		ew->xyz.x.w.h = w->xyz.x.w.h + 430 ;
	}
	else {
		ew->rate_x = 0x38000 ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 430 ;
	}
	ew->timer0 = 72 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void type05_mov( PLAYER_WORK *ew )
{
	static void ( *type05_mov_tbl[] )( PLAYER_WORK *ew ) = {
		ty05_m00,
		ty05_m01
	} ;

	type05_mov_tbl[ew->routine_1]( ew ) ;
}

/* moving in; then its picture 27, and her win_ef_step 1 */
static void ty05_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( -- ew->timer0 == 0 ){
		ew->routine_1 ++ ;
		PL1E_LW( w )->win_ef_step = 1 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 27 ) ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.l += ew->rate_x ;
	}
}

/* stepped back by its frames' cg_prm, moved while cg_type is 1; at 2, her win_ef_step 2 */
static void ty05_m01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	if( ew->cg_prm != 0 ){
		if( ew->chr_dir == 0 ) ew->xyz.x.w.h -= ew->cg_prm ;
		else ew->xyz.x.w.h += ew->cg_prm ;
		ew->cg_prm = 0 ;
	}
	if( ew->cg_type == 1 ) ew->xyz.x.l += ew->rate_x ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		PL1E_LW( w )->win_ef_step = 2 ;
	}
}

static void pls1e_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void pls1e_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

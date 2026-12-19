/* Todoh's effects: his loose parts, two works drawn from pictures his frames name, following him
   each frame (his own copy of shl00_init.c's); and two more, a picture thrown back off him once
   his frame is done with it, and one coming in from the screen's side. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"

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
static void pls28_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void pls28_die( PLAYER_WORK *ew ) ;
static void pls28_ers( PLAYER_WORK *ew ) ;
static void pls28_char_set( PLAYER_WORK *ew, int no ) ;

/****************************************************************/
/*			His parts set up when he comes in					*/
/****************************************************************/
void efct28_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	return ;
}

/*==============================================================*/
/*			The work of each part								*/
/*==============================================================*/
static PLAYER_WORK *free_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_no ;
		ew->be_flag = 1 ;
		ew->unk_8d = 0 ;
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
		ew->pl_no = w->pl_no ;
		ew->be_flag = 1 ;
		ew->unk_8d = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, and its step run		*/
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
/*			The first step: his data, picture, place and		*/
/*			colours taken, 4 nearer than he is					*/
/*==============================================================*/
static void free_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	free_char_set( ew ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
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

static void efct_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct_char_set( ew ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->draw_type |= OBJ_FADE ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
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
/*			The picture his frame names for the part: shown and	*/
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
/*			An effect of his, of kind type						*/
/****************************************************************/
PLAYER_WORK *pls28_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pls28_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_no ;
		ew->square_flag = 0 ;
		ew->obj_prio = 2 ;
		ew->type = type ;
	}
	return ew ;
}

/* gone with his work; drawn just behind him, as he is */
static void pls28_move( PLAYER_WORK *ew )
{
	static void ( *pls28_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ) Push_work( ew ) ;
	else {
		ew->obj_prio = 2 ;
		ew->prio_level = w->prio_level - 1 ;
		ew->draw_type = w->draw_type ;
		ew->col = w->col ;
		ew->scale = w->scale ;
		pls28_jmp_tbl[ew->type]( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 0: the picture his frame's cg_prm names, 64	*/
/*			ahead of him, then picture 13 thrown back with		*/
/*			sound 63 for 32 frames or till it leaves the screen	*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *type00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls28_die,
		pls28_ers
	} ;

	type00_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	pls28_char_set( ew, w->cg_prm ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 64.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 64.0f ) ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void type00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !ew->routine_1 ){
		if( w->cg_prm ){
			pls28_char_set( ew, w->cg_prm ) ;
			return ;
		}
		ew->routine_1 ++ ;
		ew->timer0 = 32 ;
		ew->rate_x = -0x40000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x10000 ;
		ew->rate_gy = -0x2000 ;
		pls28_char_set( ew, 13 ) ;
		pl_rate_dir( ew ) ;
		CpSnd_cw_vo_Req( ew, 63 ) ;
	}
	else {
		if( screen_lr_ck( ew ) == 0 || -- ew->timer0 == 0 ) ew->routine_0 ++ ;
		else pl_rate_dir( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 1: picture 14, 472 to his side of him, coming	*/
/*			in from the side the screen's middle is off, for 96	*/
/*			frames, then picture 15								*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *type01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pls28_die,
		pls28_ers
	} ;

	type01_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	pls28_char_set( ew, 14 ) ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.l = 0 ;
	if( w->xyz.x.l > scroll_work.center_x.l ){
		ew->chr_dir = 1 ;
		ew->xyz.x.w.h -= 472 ;
	}
	else {
		ew->chr_dir = 0 ;
		ew->xyz.x.w.h += 472 ;
	}
	ew->rate_x = ew->chr_dir == 0 ? -0x40000 : 0x40000 ;
	ew->timer0 = 96 ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->routine_1 == 0 ){
		ew->xyz.x.l += ew->rate_x ;
		if( -- ew->timer0 == 0 ){
			ew->routine_1 ++ ;
			pls28_char_set( ew, 15 ) ;
		}
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls28_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void pls28_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* his picture no */
static void pls28_char_set( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, no ) ;
}

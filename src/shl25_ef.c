/* Rugal's effects: the pictures his entrances throw out beside him, and the ones on him through
   his special move 8, each kind by its own routines. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "effect.h"
#include "se_req.h"

static void free_set( PLAYER_WORK *w, Uint8 kind ) ;
static void pls19_move( PLAYER_WORK *ew ) ;
static void pls19_move00( PLAYER_WORK *ew ) ;
static void pls19_move01( PLAYER_WORK *ew ) ;
static void pls19_move02( PLAYER_WORK *ew ) ;
static void pls19_move03( PLAYER_WORK *ew ) ;
static void pls19_move04( PLAYER_WORK *ew ) ;
static void pls19_move05( PLAYER_WORK *ew ) ;
static void pls19_move06( PLAYER_WORK *ew ) ;
static void pls19_int0( PLAYER_WORK *ew ) ;
static void pls19_mov( PLAYER_WORK *ew ) ;
static void pls19_mov00( PLAYER_WORK *ew ) ;
static void pls19_mov01( PLAYER_WORK *ew ) ;
static void pls19_int1( PLAYER_WORK *ew ) ;
static void pls19_mov1( PLAYER_WORK *ew ) ;
static void pls19_mov10( PLAYER_WORK *ew ) ;
static void pls19_mov11( PLAYER_WORK *ew ) ;
static void pls19_int2( PLAYER_WORK *ew ) ;
static void pls19_mov2( PLAYER_WORK *ew ) ;
static void pls19_mov20( PLAYER_WORK *ew ) ;
static void pls19_mov21( PLAYER_WORK *ew ) ;
static void pls19_mov22( PLAYER_WORK *ew ) ;
static void pls19_int3( PLAYER_WORK *ew ) ;
static void pls19_mov3( PLAYER_WORK *ew ) ;
static void pls19_mov30( PLAYER_WORK *ew ) ;
static void pls19_mov31( PLAYER_WORK *ew ) ;
static void pls19_mov32( PLAYER_WORK *ew ) ;
static void pls19_int4( PLAYER_WORK *ew ) ;
static void pls19_mov4( PLAYER_WORK *ew ) ;
static void pls19_mov40( PLAYER_WORK *ew ) ;
static void pls19_int5( PLAYER_WORK *ew ) ;
static void pls19_mov5( PLAYER_WORK *ew ) ;
static void pls19_mov50( PLAYER_WORK *ew ) ;
static void pls19_int6( PLAYER_WORK *ew ) ;
static void pls19_mov6( PLAYER_WORK *ew ) ;
static void pls19_mov60( PLAYER_WORK *ew ) ;
static void pls19_die( PLAYER_WORK *ew ) ;
static void pls19_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind no: 0 to 3 his entrances',	*/
/*			4 to 6 his special move 8's							*/
/****************************************************************/
void pls19_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 0 ) ;
		break ;
	case 1 :
		free_set( w, 1 ) ;
		break ;
	case 2 :
		free_set( w, 2 ) ;
		break ;
	case 3 :
		free_set( w, 3 ) ;
		break ;
	case 4 :
		free_set( w, 4 ) ;
		break ;
	case 5 :
		free_set( w, 5 ) ;
		break ;
	case 6 :
		free_set( w, 6 ) ;
		break ;
	}
}

/* its work, its first frame run at once (even when it got none) */
static void free_set( PLAYER_WORK *w, Uint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls19_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = kind ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->obj_prio = 2 ;
	}
	pls19_move( ew ) ;
}

/* each frame: drawn as he is, by its kind's routines unless his opponent is stopped; gone once
   his work is another fighter's. Kinds 5 and 6 were meant to keep their own colour, but the test
   lets every kind through */
static void pls19_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_move00,
		pls19_move01,
		pls19_move02,
		pls19_move03,
		pls19_move04,
		pls19_move05,
		pls19_move06
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	if( ew->type != 5 || ew->type != 6 ){
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = w->col.a ;
	}
	if( em->pl_special_req == 0 ) tbl[ew->type]( ew ) ;
}

static void pls19_move00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int0,
		pls19_mov,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls19_move01( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int1,
		pls19_mov1,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls19_move02( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int2,
		pls19_mov2,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls19_move03( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int3,
		pls19_mov3,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls19_move04( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int4,
		pls19_mov4,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls19_move05( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int5,
		pls19_mov5,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls19_move06( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int6,
		pls19_mov6,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Kind 0, against Guile: picture 11, 96 to his side	*/
/*			and turned to face him								*/
/*==============================================================*/
static void pls19_int0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( !w->chr_dir ) ew->xyz.x.w.h -= ( int )( w->scale.x * 96.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 96.0f ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->chr_dir = ( ew->chr_dir + 1 ) & 1 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 11 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls19_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov00,
		pls19_mov01
	} ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

/* to its animation's end, while it is on the screen, his fight goes on and it is not below the
   floor */
static void pls19_mov00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) ){
		if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->land_pos ) ew->routine_1 ++ ;
		if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
	}
	else ew->routine_1 ++ ;
	ef_char_move( ew ) ;
}

/* gone once off the screen */
static void pls19_mov01( PLAYER_WORK *ew )
{
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1, set by nothing: picture 12, 32 to his side	*/
/*			and turned to face him, for 30 frames				*/
/*==============================================================*/
static void pls19_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( !w->chr_dir ) ew->xyz.x.w.h -= ( int )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 32.0f ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->chr_dir = ( ew->chr_dir + 1 ) & 1 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 12 ) ;
	ew->obj_prio = 5 ;
	ew->rate_x = 30 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls19_mov1( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov10,
		pls19_mov11
	} ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

static void pls19_mov10( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) ){
		ew->rate_x -- ;
		if( !ew->rate_x ) ew->routine_0 ++ ;
	}
	else ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

static void pls19_mov11( PLAYER_WORK *ew )
{
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 2, his entrance: picture 13 or 17 at random,	*/
/*			32 to his side, held 176 frames while his fight		*/
/*			goes on, then pictures 14 and 15, flying off		*/
/*==============================================================*/
static void pls19_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( Rnd() & 1 ) ef_char_set( ew, tbl, 13 ) ;
	else ef_char_set( ew, tbl, 17 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( int )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 32.0f ) ;
	ew->timer0 = 176 ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
}

static void pls19_mov2( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov20,
		pls19_mov21,
		pls19_mov22
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

static void pls19_mov20( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_1 ++ ;
	else {
		ew->timer0 -- ;
		if( !ew->timer0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, 14 ) ;
		}
	}
	ef_char_move( ew ) ;
}

static void pls19_mov21( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 15 ) ;
	}
	ef_char_move( ew ) ;
}

/* away from him at 3 a frame, gone once off the screen */
static void pls19_mov22( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else {
		if( ew->chr_dir ) ew->xyz.x.w.h -= ( int )( w->scale.x * 3.0f ) ;
		else ew->xyz.x.w.h += ( int )( w->scale.x * 3.0f ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 3, against Sagat: picture 47, as kind 2 but	*/
/*			ending in pictures 16 and 15, with his sound 39		*/
/*==============================================================*/
static void pls19_int3( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 47 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( int )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 32.0f ) ;
	ew->timer0 = 176 ;
	ew->obj_prio = 3 ;
}

static void pls19_mov3( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov30,
		pls19_mov31,
		pls19_mov32
	} ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

static void pls19_mov30( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_1 ++ ;
	else {
		ew->timer0 -- ;
		if( !ew->timer0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, 16 ) ;
		}
	}
	ef_char_move( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, 39 ) ;
	}
}

static void pls19_mov31( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 15 ) ;
	}
	ef_char_move( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, 39 ) ;
	}
}

static void pls19_mov32( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else {
		if( ew->chr_dir ) ew->xyz.x.w.h -= ( int )( w->scale.x * 3.0f ) ;
		else ew->xyz.x.w.h += ( int )( w->scale.x * 3.0f ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Kinds 4 to 6, his special move 8: pictures 44 to 46	*/
/*			on him while his fight goes on, the last two paler	*/
/*==============================================================*/
static void pls19_int4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 44 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls19_mov4( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov40
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* at his place to its animation's end, while it is on the screen and his fight goes on */
static void pls19_mov40( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	if( !screen_lr_ck( ew ) || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

static void pls19_int5( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.75f ;
	ew->draw_type |= OBJ_TRNSL ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 45 ) ;
	ew->obj_prio = 6 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls19_mov5( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov50
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* the same, paler while its frame's cg_type is 1, and left where it is while it is 2 */
static void pls19_mov50( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
	ew->col.a = ew->cg_type == 1 ? 0.5f : 0.75f ;
	if( ew->cg_type != 2 ) ew->xyz = w->xyz ;
}

static void pls19_int6( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.5f ;
	ew->draw_type |= OBJ_TRNSL ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 46 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls19_mov6( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov60
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void pls19_mov60( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	if( !screen_lr_ck( ew ) || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls19_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls19_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

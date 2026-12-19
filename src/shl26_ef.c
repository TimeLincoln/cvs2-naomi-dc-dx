/* Vice's effects: the flashes and dust of her grabs and slams, placed from her opponent, and the
   pictures her frames ask for (43 on), shown while she holds the one asked for. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 no ) ;
static void pls1a_move( PLAYER_WORK *ew ) ;
static void pls1a_mov( PLAYER_WORK *ew ) ;
static void pls1a_int1( PLAYER_WORK *ew ) ;
static void pls1a_mov1( PLAYER_WORK *ew ) ;
static void pls1a_int( PLAYER_WORK *ew ) ;
static void pls1a_die( PLAYER_WORK *ew ) ;
static void pls1a_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers: 0 to 3 kinds 1 to 4, 5 to 8 the	*/
/*			kinds of their number, 43 on her frames' pictures	*/
/****************************************************************/
void pls1a_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 1 ) ;
		break ;
	case 1 :
		free_set( w, 2 ) ;
		break ;
	case 2 :
		free_set( w, 3 ) ;
		break ;
	case 3 :
		free_set( w, 4 ) ;
		break ;
	case 5 :
		free_set( w, 5 ) ;
		break ;
	case 6 :
		free_set( w, 6 ) ;
		break ;
	case 7 :
		free_set( w, 7 ) ;
		break ;
	case 8 :
		free_set( w, 8 ) ;
		break ;
	}
	if( no >= 43 ) free_set( w, no ) ;
}

/* its work of kind no; kind 5's first frame is run at once (even when it got none) */
static void free_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls1a_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->obj_prio = 2 ;
	}
	if( no == 5 ) pls1a_move( ew ) ;
}

/* each frame: drawn as she is; a picture of her frames' unless her opponent is stopped; gone once
   her work is another fighter's */
static void pls1a_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1a_int,
		pls1a_mov,
		pls1a_die,
		pls1a_ers
	} ;
	static void ( *frame_tbl[] )( PLAYER_WORK *ew ) = {
		pls1a_int1,
		pls1a_mov1,
		pls1a_die,
		pls1a_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( ew->type >= 43 ){
		ew->col.a = w->col.a ;
		ew->draw_type = w->draw_type ;
		ew->draw_type |= OBJ_TRNSL ;
		ew->scale = w->scale ;
		if( em->pl_special_req == 0 ) frame_tbl[ew->routine_0]( ew ) ;
	}
	else {
		ew->col.a = w->col.a ;
		ew->draw_type |= OBJ_TRNSL ;
		tbl[ew->routine_0]( ew ) ;
	}
}

/* kind 5 thrown off on its speeds while the game goes on, to its animation's end or her move's;
   kinds 3, 4 and 6 risen at her size to its animation's end; the rest, narrower and taller for
   their last frames, for rate_x frames; all gone off the screen or once her move is over */
static void pls1a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->type == 5 ){
		if( Sys->wait_appear_flag ) return ;
		else if( !screen_lr_ck( ew ) ){
			ew->routine_0 ++ ;
			return ;
		}
		if( w->routine_0 != 1 && w->routine_1 != 1 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		ef_char_move( ew ) ;
		if( ew->cg_type ) pl_rate_add( ew ) ;
		return ;
	}
	else if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else {
		switch( ew->type ){
		case 3 :
		case 6 :
			ew->xyz.y.w.h += ( int )( w->scale.y * 3.0f ) ;
			if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ){
				ew->routine_0 ++ ;
				ew->in_screen = 0 ;
			}
			break ;
		case 4 :
			ew->xyz.y.w.h += ( int )( w->scale.y * 4.0f ) ;
			if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ){
				ew->routine_0 ++ ;
				ew->in_screen = 0 ;
			}
			break ;
		default :
			ew->rate_x -- ;
			if( ew->rate_x < 18 ) ew->scale.x *= 0.8f ;
			if( ew->rate_x < 28 ) ew->scale.y *= 1.2f ;
			break ;
		}
		if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->rate_x == 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Her frames' picture type at her place				*/
/*==============================================================*/
static void pls1a_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->obj_prio = 3 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

/* on her while it is on the screen, her comn_free[2] is still its picture and her fight goes on */
static void pls1a_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Uint8 *p = w->comn_free ;

	ew->xyz = w->xyz ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ew->type != p[2] || ( w->routine_0 != 1 && w->routine_1 != 1 ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kinds 1 to 8, placed from her opponent by her size	*/
/*==============================================================*/
static void pls1a_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PLAYER_WORK *em ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 ofs = 0 ;
	int x ;

	w = ew->master_add ;
	em = w->vs_player ;
	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 1.0f ;
	ew->draw_type = w->draw_type ;
	ew->draw_type |= OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	switch( ew->type ){
	case 0 :
		ofs = 16 ;
		ef_char_set( ew, tbl, w->atck_level + 40 ) ;
		ew->rate_x = 30 ;
		break ;
	case 1 :
		ofs = 16 ;
		ef_char_set( ew, tbl, 32 ) ;
		ew->rate_x = 88 ;
		ew->scale.x *= 1.5f ;
		ew->scale.y *= 1.5f ;
		break ;
	case 2 :
		ofs = 16 ;
		if( w->atck_level == 1 ) ef_char_set( ew, tbl, 32 ) ;
		else ef_char_set( ew, tbl, 36 ) ;
		ew->rate_x = 98 ;
		ew->scale.x *= 1.5f ;
		ew->scale.y *= 1.5f ;
		break ;
	case 3 :
		ofs = 40 ;
		ew->xyz.y.w.h += ( int )( w->scale.y * 16.0f ) ;
		ef_char_set( ew, tbl, 41 ) ;
		ew->rate_x = 30 ;
		break ;
	case 4 :
		ofs = -36 ;
		ew->xyz.y.w.h -= ( int )( w->scale.y * 16.0f ) ;
		ef_char_set( ew, tbl, w->atck_level + 40 ) ;
		ew->rate_x = 30 ;
		break ;
	case 5 :
		x = -( w->scale.x * 58.0f ) ;
		ew->rate_x = 0x70000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x58000 ;
		ew->rate_gy = -0x4000 ;
		ew->obj_prio = 2 ;
		ew->dst_mode = 5 ;
		if( w->chr_dir != 0 ){
			ew->rate_x = -ew->rate_x ;
			x = -x ;
		}
		ew->xyz.x.w.h += x ;
		ef_char_set( ew, tbl, 54 ) ;
		return ;
	case 6 :
		ofs = -36 ;
		ew->xyz.y.w.h -= ( int )( w->scale.y * 16.0f ) ;
		ef_char_set( ew, tbl, 41 ) ;
		ew->rate_x = 30 ;
		break ;
	case 7 :
		ofs = 16 ;
		ef_char_set( ew, tbl, 32 ) ;
		ew->rate_x = 88 ;
		ew->scale.x *= 1.2f ;
		ew->scale.y *= 1.2f ;
		break ;
	case 8 :
		ofs = 16 ;
		if( w->atck_level == 1 ) ef_char_set( ew, tbl, 32 ) ;
		else ef_char_set( ew, tbl, 36 ) ;
		ew->rate_x = 98 ;
		ew->scale.x *= 1.2f ;
		ew->scale.y *= 1.2f ;
		break ;
	}
	if( !ew->chr_dir ) ew->xyz.x.w.h = em->xyz.x.w.h - ofs * w->scale.x ;
	else ew->xyz.x.w.h = em->xyz.x.w.h + ofs * w->scale.x ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls1a_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls1a_ers( ew ) ;
}

static void pls1a_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* Sakura's effects: a loose part, a work drawn from pictures her frames name just behind
   her, following her each frame, and the part her third win pose throws. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void efct0b_move( PLAYER_WORK *ew ) ;
static void efct0b_int( PLAYER_WORK *ew ) ;
static void efct0b_mov( PLAYER_WORK *ew ) ;
static void efct0b_die( PLAYER_WORK *ew ) ;
static void efct0b_ers( PLAYER_WORK *ew ) ;
static void efct0b_char_set( PLAYER_WORK *ew ) ;
static void efct0b_move2( PLAYER_WORK *ew ) ;
static void efct0b_int2( PLAYER_WORK *ew ) ;
static void efct0b_mov2( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her part set up when she comes in, its work			*/
/*			returned											*/
/****************************************************************/
PLAYER_WORK *efct0b_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct0b_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is, just behind her, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void efct0b_move( PLAYER_WORK *ew )
{
	static void ( *efct0b_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		efct0b_int,
		efct0b_mov,
		efct0b_die,
		efct0b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) efct0b_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void efct0b_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct0b_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Following her; gone once her work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void efct0b_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct0b_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct0b_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void efct0b_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void efct0b_char_set( PLAYER_WORK *ew )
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

/****************************************************************/
/*			Her third win pose's part set up, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct0b_set2( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct0b_move2 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: gone once her work is another			*/
/*			fighter's; else drawn as she is, just behind her,	*/
/*			and its step run unless a super stops the screen	*/
/*==============================================================*/
static void efct0b_move2( PLAYER_WORK *ew )
{
	static void ( *efct0b_jmp_tbl2[] )( PLAYER_WORK *ew ) = {
		efct0b_int2,
		efct0b_mov2,
		efct0b_die,
		efct0b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) efct0b_jmp_tbl2[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 17 at her hand, thrown up	*/
/*			and towards her										*/
/*==============================================================*/
static void efct0b_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Float ofs ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 17 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ofs = 59.0f ;
	if( ew->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * ofs ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * ofs ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 99.0f ) ;
	ew->xyz.z.w.h -= 4 ;
	ew->rate_y = 0x20000 ;
	ew->rate_gy = -0x1000 ;
	ew->rate_x = ( w->xyz.x.l - ew->xyz.x.l ) / 64 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Its flight down to 85 above the floor, a wait,		*/
/*			then a hop and a fall to the floor, where it lies	*/
/*			as picture 18										*/
/*==============================================================*/
static void efct0b_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	switch( ew->routine_1 ){
	case 0 :
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
		ew->rate_y += ew->rate_gy ;
		if( ew->xyz.y.w.h <= w->land_pos + ew->scale.y * 85.0f ){
			ew->routine_1 ++ ;
			ew->timer0 = 4 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 > 0 ) break ;
		ew->routine_1 ++ ;
		ew->rate_y = 0x10000 ;
		ew->rate_gy = -0x2000 ;
		break ;
	case 2 :
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
		ew->rate_y += ew->rate_gy ;
		if( ew->xyz.y.w.h <= w->land_pos ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = w->land_pos ;
			ew->xyz.y.w.l = 0 ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, 18 ) ;
		}
		else ef_char_move( ew ) ;
		break ;
	case 3 :
		ef_char_move( ew ) ;
		break ;
	}
}

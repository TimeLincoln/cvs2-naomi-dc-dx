/* Kyo Kusanagi's effects: the flames of his moves, of his super combos, of his win poses and
   entrances, and the fires his Kototsuki You leaves. */
#include "work.h"
#include "pl_char.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void pls10_move( PLAYER_WORK *ew ) ;
static void pls10_fr_1_move( PLAYER_WORK *ew ) ;
static void pls10_fr_2_move( PLAYER_WORK *ew ) ;
static void pls10_fr_3_move( PLAYER_WORK *ew ) ;
static void pls10_fr_5_move( PLAYER_WORK *ew ) ;
static void pls10_fr_6_move( PLAYER_WORK *ew ) ;
static void pls10_fr_7_move( PLAYER_WORK *ew ) ;
static void pls10_fr_8_move( PLAYER_WORK *ew ) ;
static void pls10_bk_1_move( PLAYER_WORK *ew ) ;
static void exp10_move( PLAYER_WORK *ew ) ;
static void pls10_int( PLAYER_WORK *ew ) ;
static void pls10_fr_1_int( PLAYER_WORK *ew ) ;
static void pls10_fr_2_int( PLAYER_WORK *ew ) ;
static void pls10_fr_3_int( PLAYER_WORK *ew ) ;
static void pls10_fr_5_int( PLAYER_WORK *ew ) ;
static void pls10_fr_6_int( PLAYER_WORK *ew ) ;
static void pls10_bk_1_int( PLAYER_WORK *ew ) ;
static void exp10_int( PLAYER_WORK *ew ) ;
static void pls10_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_1_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_2_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_3_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_30_mv( PLAYER_WORK *ew ) ;
static void pls10_fr_31_mv( PLAYER_WORK *ew ) ;
static void pls10_fr_5_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_6_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_7_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_8_mov( PLAYER_WORK *ew ) ;
static void pls10_bk_1_mov( PLAYER_WORK *ew ) ;
static void exp10_mov( PLAYER_WORK *ew ) ;
static void pls10_die( PLAYER_WORK *ew ) ;
static void pls10_fr_5_die( PLAYER_WORK *ew ) ;
static void pls10_ers( PLAYER_WORK *ew ) ;
static void pls10_fr_1_pos_set( PLAYER_WORK *ew ) ;
static void pls10_fr_5_pos_set( PLAYER_WORK *ew ) ;
static void pls10_prio_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls10_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 7, 0 ) ;
		efct_set( w, 8, 0 ) ;
		break ;
	case 1 :
		free_set( w, 12, 1 ) ;
		break ;
	case 2 :
		free_set( w, 15, 2 ) ;
		break ;
	case 3 :
		efct_set( w, 16, 1 ) ;
		break ;
	case 4 :
		free_set( w, 18, 3 ) ;
		break ;
	case 5 :
		free_set( w, 20, 4 ) ;
		break ;
	case 6 :
		free_set( w, 12, 5 ) ;
		break ;
	case 7 :
		free_set( w, 12, 6 ) ;
		break ;
	case 8 :
		free_set( w, 15, 7 ) ;
		break ;
	case 9 :
		free_set( w, 12, 8 ) ;
		break ;
	}
}

/****************************************************************/
/*			A fire of his, x and y from him at his size			*/
/****************************************************************/
void exp10_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y )
{
	switch( type ){
	case 0 :
		exp_fr_set( w, x, y ) ;
		break ;
	case 1 :
		exp_bk_set( w, x, y ) ;
		break ;
	}
}

/*==============================================================*/
/*			A flame's work, behind him: picture no, its kind	*/
/*			by type; kind 8 on a layer of its own				*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls10_move,
		pls10_fr_1_move,
		pls10_fr_2_move,
		pls10_fr_3_move,
		pls10_move,
		pls10_fr_5_move,
		pls10_fr_6_move,
		pls10_fr_7_move,
		pls10_fr_8_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->in_screen = 0 ;
		ew->utimer = 0 ;
		if( type == 8 ){
			ew->obj_prio = 2 ;
			ew->utimer = 2 ;
		}
	}
}

/* one in front of him */
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *efct_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_move,
		pls10_bk_1_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct_mv_tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->utimer = 1 ;
	}
}

/*==============================================================*/
/*			A fire's work, at x and y from him; behind him or	*/
/*			in front											*/
/*==============================================================*/
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = exp10_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
		x = x * w->scale.x ;
		y = y * w->scale.y ;
		if( w->chr_dir == 0 ) ew->xyz.x.w.h += x ;
		else ew->xyz.x.w.h -= x ;
		ew->xyz.y.w.h += y ;
		ew->utimer = 0 ;
	}
}

static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->jmp_addr = exp10_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
		x = x * w->scale.x ;
		y = y * w->scale.y ;
		if( w->chr_dir == 0 ) ew->xyz.x.w.h += x ;
		else ew->xyz.x.w.h -= x ;
		ew->xyz.y.w.h += y ;
		ew->utimer = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is at twice his size, by	*/
/*			its step unless he or his opponent is stopped;		*/
/*			gone once his work is another fighter's				*/
/*==============================================================*/
/* kind 0: on him while his move goes on */
static void pls10_move( PLAYER_WORK *ew )
{
	static void ( *pls10_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_int,
		pls10_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( w->hs_timer2 == 0 && em->pl_special_req == 0 ) pls10_jmp_tbl[ew->routine_0]( ew ) ;
}

/* kind 1: at his hand through a super combo's start */
static void pls10_fr_1_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_1_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_1_int,
		pls10_fr_1_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( w->hs_timer2 == 0 && em->pl_special_req == 0 ) pls10_fr_1_jmp_tbl[ew->routine_0]( ew ) ;
}

/* kind 2: before him through a super combo's rush */
static void pls10_fr_2_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_2_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_2_int,
		pls10_fr_2_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( w->hs_timer2 == 0 && em->pl_special_req == 0 ) pls10_fr_2_jmp_tbl[ew->routine_0]( ew ) ;
}

/* kind 3: before him through a super combo's finish */
static void pls10_fr_3_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_3_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_3_int,
		pls10_fr_3_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( w->hs_timer2 == 0 && em->pl_special_req == 0 ) pls10_fr_3_jmp_tbl[ew->routine_0]( ew ) ;
}

/* kind 4: at his hand in a win pose */
static void pls10_fr_5_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_5_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_5_int,
		pls10_fr_5_mov,
		pls10_fr_5_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( em->pl_special_req == 0 ) pls10_fr_5_jmp_tbl[ew->routine_0]( ew ) ;
}

/* kind 5: on him in an entrance, the next at its end */
static void pls10_fr_6_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_6_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_6_int,
		pls10_fr_6_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( em->pl_special_req == 0 ) pls10_fr_6_jmp_tbl[ew->routine_0]( ew ) ;
}

/* kind 6: before him in an entrance */
static void pls10_fr_7_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_7_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_2_int,
		pls10_fr_7_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( em->pl_special_req == 0 ) pls10_fr_7_jmp_tbl[ew->routine_0]( ew ) ;
}

/* kind 7: at his hand to its animation's end */
static void pls10_fr_8_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_8_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_5_int,
		pls10_fr_8_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( em->pl_special_req == 0 ) pls10_fr_8_jmp_tbl[ew->routine_0]( ew ) ;
}

/* kind 8: on him, fading in, through a super combo's start; drawn its own way */
static void pls10_bk_1_move( PLAYER_WORK *ew )
{
	static void ( *pls10_bk_1_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_bk_1_int,
		pls10_bk_1_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( w->hs_timer2 == 0 && em->pl_special_req == 0 ) pls10_bk_1_jmp_tbl[ew->routine_0]( ew ) ;
}

/* a fire: in its place to its animation's end */
static void exp10_move( PLAYER_WORK *ew )
{
	static void ( *pls10_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		exp10_int,
		exp10_mov,
		pls10_die,
		pls10_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls10_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( em->pl_special_req == 0 ) pls10_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first steps: picture type, as he faces			*/
/*==============================================================*/
/* at his place */
static void pls10_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at his hand */
static void pls10_fr_1_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	pls10_fr_1_pos_set( ew ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* 12 before him and 40 up, at his size */
static void pls10_fr_2_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( int )( w->scale.x * 12.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 12.0f ) ;
	ew->xyz.y.w.h += ( int )( w->scale.y * 40.0f ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* 56 before him, at his size */
static void pls10_fr_3_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( int )( w->scale.x * 56.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 56.0f ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at his hand as his frame says */
static void pls10_fr_5_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = ew->type ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->dir ) ;
	pls10_fr_5_pos_set( ew ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* 33 behind him and 96 up, at his size */
static void pls10_fr_6_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( int )( w->scale.x * 33.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 33.0f ) ;
	ew->xyz.y.w.h += ( int )( w->scale.y * 96.0f ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at his place, see-through and unseen at first */
static void pls10_bk_1_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.0f ;
	ew->draw_type = OBJ_TRNSL ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* where it was set */
static void exp10_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The moves: hidden once his move is over				*/
/*==============================================================*/
/* at his x while its animation and his special move or super combo go on */
static void pls10_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag >= 0 && w->routine_0 == 1 && w->routine_1 == 0
	 && ( w->routine_2 == 7 || w->routine_2 == 8 ) ){
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
	else {
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/* at his hand through his super combo's first 4 steps */
static void pls10_fr_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || w->routine_3 >= 4 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		pls10_fr_1_pos_set( ew ) ;
	}
}

/* at his x through his super combo's step 4, moved while Sys->wait_appear_flag is clear */
static void pls10_fr_2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || w->routine_3 != 4 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( Sys->wait_appear_flag == 0 ){
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
}

/* by its second step */
static void pls10_fr_3_mov( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_3_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_30_mv,
		pls10_fr_31_mv
	} ;

	pls10_fr_3_jmp_tbl[ew->routine_1]( ew ) ;
}

/* through his super combo's step 5; then picture 19 */
static void pls10_fr_30_mv( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || w->routine_3 != 5 ){
		ew->routine_1 ++ ;
		ew->table_bin = w->table_bin ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 19 ) ;
	}
	else ef_char_move( ew ) ;
}

/* to its animation's end */
static void pls10_fr_31_mv( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	else ef_char_move( ew ) ;
}

/* at his hand while his frame has a place for it; then picture 23, hidden in his move 7 */
static void pls10_fr_5_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->cg_type < 0 ){
		ew->routine_0 ++ ;
		ew->table_bin = w->table_bin ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 23 ) ;
		if( w->routine_1 == 7 ) ew->in_screen = 0 ;
	}
	else pls10_fr_5_pos_set( ew ) ;
}

/* through his move 7 until his frame's cg_type is clear, then the next flame (type 8) */
static void pls10_fr_6_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( w->cg_type == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		pls10_set( w, 8 ) ;
	}
	else if( Sys->wait_appear_flag == 0 ) ef_char_move( ew ) ;
}

/* through his move 7, moved while Sys->wait_appear_flag is clear */
static void pls10_fr_7_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( Sys->wait_appear_flag == 0 ) ef_char_move( ew ) ;
}

/* at his hand to its animation's end */
static void pls10_fr_8_mov( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else pls10_fr_5_pos_set( ew ) ;
}

/* fading in at his x through his super combo's first 4 steps; opaque once full */
static void pls10_bk_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || w->routine_3 >= 4 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		if( ew->col.a <= 1.0f ) ew->col.a += 0.01f ;
		else {
			ew->draw_type = 0 ;
			ew->col.a = 1.0f ;
		}
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
}

/* to its animation's end */
static void exp10_mov( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls10_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls10_ers( ew ) ;
}

/* picture 23 to its animation's end */
static void pls10_fr_5_die( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		pls10_ers( ew ) ;
	}
}

static void pls10_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place at his hand, by his frame's cg_type and at	*/
/*			his size											*/
/*==============================================================*/
/* in his super combo's start */
static void pls10_fr_1_pos_set( PLAYER_WORK *ew )
{
	static const Sint16 pos_tbl[] = {
		-48, 81,
		-53, 89,
		-33, 96,
		-34, 95
	} ;
	PLAYER_WORK *w = ew->master_add ;
	Sint32 dx ;

	ew->xyz = w->xyz ;
	dx = ( int )( pos_tbl[w->cg_type * 2] * w->scale.x ) ;
	ew->xyz.y.w.h = ( int )( pos_tbl[w->cg_type * 2 + 1] * w->scale.y ) ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += dx ;
	else ew->xyz.x.w.h -= dx ;
}

/* in his win poses: its picture his frame's pl_free, shown while his frame has a place */
static void pls10_fr_5_pos_set( PLAYER_WORK *ew )
{
	static const Sint16 pos_tbl[] = {
		26, 102,
		25, 102,
		20, 106,
		5, 112,
		-1, 116,
		-17, 117,
		-18, 114,
		-21, 112,
		-21, 109,
		-22, 103,
		-20, 84,
		25, 100,
		-20, 74,
		-39, 86,
		-21, 92,
		-8, 92
	} ;
	PLAYER_WORK *w = ew->master_add ;
	Sint32 dx ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz = w->xyz ;
	dx = ( int )( pos_tbl[w->cg_type * 2] * w->scale.x ) ;
	ew->xyz.y.w.h = ( int )( pos_tbl[w->cg_type * 2 + 1] * w->scale.y ) ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += dx ;
	else ew->xyz.x.w.h -= dx ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->head.b.chr_type1 >= 0 ){
		ew->in_screen = 1 ;
		if( ew->dir == w->code_ptr->pl_free ) ef_char_move( ew ) ;
		else {
			ew->dir = w->code_ptr->pl_free ;
			ef_char_set( ew, tbl, w->code_ptr->pl_free ) ;
		}
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

/* its layer by timer2: 0 just behind him, 1 just in front, 2 its own */
static void pls10_prio_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->utimer ){
	case 0 :
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = w->prio_level - 1 ;
		break ;
	case 1 :
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = w->prio_level + 1 ;
		break ;
	case 2 :
		break ;
	}
}

/* Iori Yagami's effects: the flames of his moves, of his entrance against Kyo and of the Saika,
   the flame where his shot is, and the fires his moves leave. */
#include "pl_char.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void pls11_move( PLAYER_WORK *ew ) ;
static void pls11_fr_1_move( PLAYER_WORK *ew ) ;
static void pls11_fr_2_move( PLAYER_WORK *ew ) ;
static void pls11_fr_3_move( PLAYER_WORK *ew ) ;
static void yami_kasu11_move( PLAYER_WORK *ew ) ;
static void exp11_move( PLAYER_WORK *ew ) ;
static void pls11_int( PLAYER_WORK *ew ) ;
static void pls11_fr_1_int( PLAYER_WORK *ew ) ;
static void pls11_fr_2_int( PLAYER_WORK *ew ) ;
static void pls11_fr_3_int( PLAYER_WORK *ew ) ;
static void exp11_int( PLAYER_WORK *ew ) ;
static void yami_kasu11_int( PLAYER_WORK *ew ) ;
static void pls11_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_1_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_2_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_3_mov( PLAYER_WORK *ew ) ;
static void exp11_mov( PLAYER_WORK *ew ) ;
static void pls11_die( PLAYER_WORK *ew ) ;
static void pls11_ers( PLAYER_WORK *ew ) ;
static void pls11_fr_1_pos_set( PLAYER_WORK *ew ) ;
static void pls11_fr_3_pos_set( PLAYER_WORK *ew ) ;
static void pls11_prio_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls11_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 1, 0 ) ;
		efct_set( w, 2, 0 ) ;
		break ;
	case 1 :
		free_set( w, 5, 1 ) ;
		break ;
	case 2 :
		free_set( w, 4, 2 ) ;
		break ;
	case 3 :
		free_set( w, 6, 3 ) ;
		break ;
	}
}

/****************************************************************/
/*			A fire of his, x and y from him at his size			*/
/****************************************************************/
void exp11_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y )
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

/****************************************************************/
/*			A flame where his shot sw is, facing its way		*/
/****************************************************************/
void yami_kasu11_set( PLAYER_WORK *sw )
{
	PLAYER_WORK *w = sw->master_add ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = yami_kasu11_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->xyz = sw->xyz ;
		ew->chr_dir = sw->chr_dir ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
		ew->utimer = 0 ;
	}
}

/*==============================================================*/
/*			A flame's work, behind him: picture no, its kind	*/
/*			by type												*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *free_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls11_move,
		pls11_fr_1_move,
		pls11_fr_2_move,
		pls11_fr_3_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free_mv_tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->utimer = 0 ;
	}
}

/* one in front of him */
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *efct_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls11_move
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
/*			A fire's work, picture 3 at x and y (rate_x and		*/
/*			rate_y) from him; behind him or in front			*/
/*==============================================================*/
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = exp11_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->rate_x = x ;
		ew->rate_y = y ;
		ew->utimer = 0 ;
	}
}

static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = exp11_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->rate_x = x ;
		ew->rate_y = y ;
		ew->utimer = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is at twice his size, by	*/
/*			its step unless he or his opponent is stopped;		*/
/*			gone once his work is another fighter's				*/
/*==============================================================*/
/* kind 0: on him while his special move goes on */
static void pls11_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_int,
		pls11_mov,
		pls11_die,
		pls11_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls11_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( w->hs_timer2 == 0 && em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* kind 1: at his hand in his entrance against Kyo */
static void pls11_fr_1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_1_int,
		pls11_fr_1_mov,
		pls11_die,
		pls11_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls11_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* kind 2: before him in his entrance against Kyo */
static void pls11_fr_2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_2_int,
		pls11_fr_2_mov,
		pls11_die,
		pls11_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls11_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* kind 3: at his hand through the Saika's start */
static void pls11_fr_3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_3_int,
		pls11_fr_3_mov,
		pls11_die,
		pls11_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls11_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* the flame at his shot, at his own size */
static void yami_kasu11_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		yami_kasu11_int,
		pls11_fr_2_mov,
		pls11_die,
		pls11_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls11_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* a fire: in its place to its animation's end */
static void exp11_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		exp11_int,
		exp11_mov,
		pls11_die,
		pls11_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	pls11_prio_set( ew ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first steps: picture type, as he faces			*/
/*==============================================================*/
/* at his place */
static void pls11_int( PLAYER_WORK *ew )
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

/* at his hand as his frame says */
static void pls11_fr_1_int( PLAYER_WORK *ew )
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
	pls11_fr_1_pos_set( ew ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* 14 behind him and 97 up, at his size */
static void pls11_fr_2_int( PLAYER_WORK *ew )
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
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += ( int )( w->scale.x * 14.0f ) ;
	else ew->xyz.x.w.h -= ( int )( w->scale.x * 14.0f ) ;
	ew->xyz.y.w.h += ( int )( w->scale.y * 97.0f ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at his hand in the Saika */
static void pls11_fr_3_int( PLAYER_WORK *ew )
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
	pls11_fr_3_pos_set( ew ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at rate_x and rate_y from him, at his size */
static void exp11_int( PLAYER_WORK *ew )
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
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += ( int )( ew->rate_x * w->scale.x ) ;
	else ew->xyz.x.w.h -= ( int )( ew->rate_x * w->scale.x ) ;
	ew->xyz.y.w.h += ( int )( ew->rate_y * w->scale.y ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* picture 0, still, where it was set */
static void yami_kasu11_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The moves: hidden once his move is over				*/
/*==============================================================*/
/* at his x while its animation and his special move go on */
static void pls11_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
}

/* at his hand while his frame has a place for it */
static void pls11_fr_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_type < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		pls11_fr_1_pos_set( ew ) ;
	}
}

/* to his animation's end */
static void pls11_fr_2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else ef_char_move( ew ) ;
}

/* at his hand while his frame's cg_prm is set */
static void pls11_fr_3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_prm == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		pls11_fr_3_pos_set( ew ) ;
		ef_char_move( ew ) ;
	}
}

/* to its animation's end */
static void exp11_mov( PLAYER_WORK *ew )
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
static void pls11_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls11_ers( ew ) ;
}

static void pls11_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place at his hand									*/
/*==============================================================*/
/* by his frame's cg_type, at his size: its picture his frame's pl_free, shown while his frame
   has a place */
static void pls11_fr_1_pos_set( PLAYER_WORK *ew )
{
	static const Sint16 pos_tbl[] = {
		9, 94,
		-2, 91,
		-8, 87,
		-13, 81,
		-14, 68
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

/* 25 before him and 83 up, at his size */
static void pls11_fr_3_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += ( int )( w->scale.x * 25.0f ) ;
	else ew->xyz.x.w.h -= ( int )( w->scale.x * 25.0f ) ;
	ew->xyz.y.w.h += ( int )( w->scale.y * 83.0f ) ;
}

/* its layer by timer2: 0 just behind him, 1 just in front, 2 its own */
static void pls11_prio_set( PLAYER_WORK *ew )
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

/* Haohmaru's effects: works drawn from his pictures at his size, each kind by its own steps: one 64
   ahead of him while he is in a move's first part (0), and the next it sets off (1); and one at his
   place (2). */
#include "pl_char.h"
#include "o_sub1.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls2b_move( PLAYER_WORK *ew ) ;
static void pls2b_move00( PLAYER_WORK *ew ) ;
static void pls2b_move01( PLAYER_WORK *ew ) ;
static void pls2b_move02( PLAYER_WORK *ew ) ;
static void pls2b_int( PLAYER_WORK *ew ) ;
static void pls2b_mov( PLAYER_WORK *ew ) ;
static void pls2b_int1( PLAYER_WORK *ew ) ;
static void pls2b_mov1( PLAYER_WORK *ew ) ;
static void pls2b_int2( PLAYER_WORK *ew ) ;
static void pls2b_mov2( PLAYER_WORK *ew ) ;
static void pls2b_die( PLAYER_WORK *ew ) ;
static void pls2b_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind no						*/
/****************************************************************/
void pls2b_set( PLAYER_WORK *w, Uint8 no )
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
	}
}

/* its work, run once at once */
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls2b_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_no ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
	pls2b_move( ew ) ;
}

/* gone with his work; in his colours */
static void pls2b_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2b_move00,
		pls2b_move01,
		pls2b_move02
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	tbl[ew->type]( ew ) ;
}

static void pls2b_move00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2b_int,
		pls2b_mov,
		pls2b_die,
		pls2b_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls2b_move01( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2b_int1,
		pls2b_mov1,
		pls2b_die,
		pls2b_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls2b_move02( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2b_int2,
		pls2b_mov2,
		pls2b_die,
		pls2b_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 51, 64 ahead of him					*/
/*==============================================================*/
static void pls2b_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 51 ) ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 64.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 64.0f ) ;
	ew->col.a = 1.0f ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->obj_prio = 2 ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* while he is in his move's first part and it is on the screen and above his floor; its frame's
   cg_type sets off kind 1 */
static void pls2b_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	if( screen_lr_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->land_pos ){
		ew->routine_0 ++ ;
		return ;
	}
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		pls2b_set( w, 1 ) ;
	}
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
}

/*==============================================================*/
/*			Kind 1: picture 52, 64 ahead of him, a tenth over	*/
/*			his size											*/
/*==============================================================*/
static void pls2b_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 52 ) ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 64.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 64.0f ) ;
	ew->col.a = 1.0f ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->obj_prio = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void pls2b_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	if( screen_lr_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->land_pos ){
		ew->routine_0 ++ ;
		return ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		return ;
	}
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 1.1f ;
	ew->scale.y *= 1.1f ;
}

/*==============================================================*/
/*			Kind 2: picture 87 at his place, held while he		*/
/*			stops												*/
/*==============================================================*/
static void pls2b_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 87 ) ;
	ew->xyz = w->xyz ;
	ew->col.a = 1.0f ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->obj_prio = 2 ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void pls2b_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->hs_timer2 == 0 ) ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls2b_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls2b_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

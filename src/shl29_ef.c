/* King's effects: works drawn from her pictures, each kind by its own routines, set off by her
   frame's cg_prm: one thrown up in three win poses that falls to the floor, one thrown off the
   screen in her entrance, and one held by her in super combo 7. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static void pls1d_int( PLAYER_WORK *ew ) ;
static void pls1d_move( PLAYER_WORK *ew ) ;
static void pls1d_int0( PLAYER_WORK *ew ) ;
static void pls1d_mov0( PLAYER_WORK *ew ) ;
static void pls1d_mv0_00( PLAYER_WORK *ew ) ;
static void pls1d_mv0_01( PLAYER_WORK *ew ) ;
static void pls1d_mv0_02( PLAYER_WORK *ew ) ;
static void pls1d_mv0_03( PLAYER_WORK *ew ) ;
static void pls1d_move1( PLAYER_WORK *ew ) ;
static void pls1d_int1( PLAYER_WORK *ew ) ;
static void pls1d_mov1( PLAYER_WORK *ew ) ;
static void pls1d_move2( PLAYER_WORK *ew ) ;
static void pls1d_int2( PLAYER_WORK *ew ) ;
static void pls1d_mov2( PLAYER_WORK *ew ) ;
static void pls1d_die( PLAYER_WORK *ew ) ;
static void pls1d_ers( PLAYER_WORK *ew ) ;
static void pls1d_pos_set( PLAYER_WORK *ew ) ;

/* where each place puts a work from her, x and y, by her size */
static const Sint16 pos_tbl[6] = {
	-40, 56, -84, 80, 0, 0,
} ;

/****************************************************************/
/*			An effect of hers, by its number					*/
/****************************************************************/
void pls1d_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 5, 0, 0 ) ;
		break ;
	case 1 :
		free_set( w, 6, 1, 1 ) ;
		break ;
	case 2 :
		free_set( w, 7, 2, 2 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A work of kind kind, drawn from her picture no at	*/
/*			place pos											*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_move,
		pls1d_move1,
		pls1d_move2
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = tbl[kind] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->type0 = pos ;
	}
}

/* the first step of each kind: her data and colours, its picture, and its place by her */
static void pls1d_int( PLAYER_WORK *ew )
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
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	pls1d_pos_set( ew ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->timer0 = w->char_index ;
}

/*==============================================================*/
/*			Kind 0: thrown up from her hand, it falls to the	*/
/*			floor and lies there								*/
/*==============================================================*/
static void pls1d_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_int0,
		pls1d_mov0,
		pls1d_die,
		pls1d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* set going by her frame's cg_prm */
static void pls1d_int0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_prm ) pls1d_int( ew ) ;
}

static void pls1d_mov0( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_mv0_00,
		pls1d_mv0_01,
		pls1d_mv0_02,
		pls1d_mv0_03
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* in her hand until its own frame's cg_prm, then thrown up and back */
static void pls1d_mv0_00( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_prm ){
		ew->routine_1 ++ ;
		ew->rate_x = ew->chr_dir ? 0x4400 : -0x4400 ;
		ew->rate_gx = 0 ;
		ew->rate_y = -0x2c00 ;
		ew->rate_gy = -0x580 ;
	}
}

/* falling, till it reaches the floor: then its picture 8 */
static void pls1d_mv0_01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( ew->xyz.y.w.h <= w->land_pos ){
		ew->xyz.y.w.h = w->land_pos ;
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 8 ) ;
	}
}

/* its animation on the floor, till it ends */
static void pls1d_mv0_02( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
}

static void pls1d_mv0_03( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: thrown off the screen, drawn behind her		*/
/*==============================================================*/
static void pls1d_move1( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_int1,
		pls1d_mov1,
		pls1d_die,
		pls1d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = w->prio_level - 1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* set going by her frame's cg_prm, forward and up */
static void pls1d_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_prm ){
		pls1d_int( ew ) ;
		ew->rate_x = w->chr_dir ? -0x6c000 : 0x6c000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x3c000 ;
		ew->rate_gy = -0x3800 ;
	}
}

/* till it leaves the screen */
static void pls1d_mov1( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 2: held by her, no more solid than 0.7 while	*/
/*			its frame's cg_type is set							*/
/*==============================================================*/
static void pls1d_move2( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_int2,
		pls1d_mov2,
		pls1d_die,
		pls1d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
	if( ew->cg_type ){
		if( w->col.a >= 0.7f ){
			ew->col.a = 0.7f ;
			return ;
		}
	}
	ew->col = w->col ;
}

/* set going when her frame's cg_prm is 2 */
static void pls1d_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_prm == 2 ){
		pls1d_int( ew ) ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
	}
}

/* by her till its animation ends */
static void pls1d_mov2( PLAYER_WORK *ew )
{
	pls1d_pos_set( ew ) ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

static void pls1d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls1d_ers( ew ) ;
}

static void pls1d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place by her, at its place's offset				*/
/*==============================================================*/
static void pls1d_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 x ;

	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	x = pos_tbl[ew->type0 * 2] * w->scale.x ;
	ew->xyz.y.w.h += ( Sint16 )( pos_tbl[ew->type0 * 2 + 1] * w->scale.y ) ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += x ;
	else ew->xyz.x.w.h -= x ;
}

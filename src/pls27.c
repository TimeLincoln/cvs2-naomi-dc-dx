/* Chang's effects: works drawn from his pictures at his size and colour, most of them on his iron
   ball (his work's shot_w) while its moves run, and one circling over him. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void pls27_move( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type01_die( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type02_die( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void pls27_die( PLAYER_WORK *ew ) ;
static void pls27_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind type, number no			*/
/****************************************************************/
PLAYER_WORK *pls27_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls27_move ;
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

/* gone with his work or his pl_damage_flag; its steps wait while the opponent's pl_special_req is set */
static void pls27_move( PLAYER_WORK *ew )
{
	static void ( *pls27_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type01_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move,
		type05_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type || w->pl_damage_flag ){
		Push_work( ew ) ;
		return ;
	}
	if( em->pl_special_req == 0 ) pls27_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kinds 0 and 1: picture 2 on his ball while its		*/
/*			dir is 5, then faded over 10 frames					*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		type01_die,
		pls27_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = w->pl_shl_adrs ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 2 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->obj_prio = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = sw->xyz ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = w->pl_shl_adrs ;

	if( sw->dir == 5 && sw->cg_prm ){
		ew->xyz = sw->xyz ;
		ef_char_move( ew ) ;
	}
	else {
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->timer0 = 10 ;
	}
}

static void type01_die( PLAYER_WORK *ew )
{
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else ew->col.a -= 0.1f ;
}

/*==============================================================*/
/*			Kind 2: picture 3 on the floor under his ball,		*/
/*			growing up to 1.2 high while its dir is 6, then		*/
/*			faded over 10 frames								*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		type02_die,
		pls27_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = w->pl_shl_adrs ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 3 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->obj_prio = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = sw->xyz ;
	ew->xyz.y.w.h = w->land_pos ;
	ew->scale.y = 0.0f ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->timer1 = 10 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = w->pl_shl_adrs ;

	ew->xyz = sw->xyz ;
	ew->xyz.y.w.h = w->land_pos ;
	if( sw->dir == 6 && sw->cg_prm ){
		ef_char_move( ew ) ;
		if( ew->scale.y <= 1.2f && ew->cg_type == 0 ) ew->scale.y += 0.05f ;
	}
	else {
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->timer0 = 10 ;
	}
}

static void type02_die( PLAYER_WORK *ew )
{
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else ew->col.a -= 0.1f ;
}

/*==============================================================*/
/*			Kind 3: picture 6 + no on his ball, no * 16 behind	*/
/*			it, till its animation ends							*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pls27_die,
		pls27_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = w->pl_shl_adrs ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type0 + 6 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = sw->xyz ;
	if( !ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( ew->type0 * 16 * ew->scale.x ) ;
	else ew->xyz.x.w.h += ( Sint16 )( ew->type0 * 16 * ew->scale.x ) ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 4: picture 1, 144 over him, circling ahead of	*/
/*			him through his move 8								*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pls27_die,
		pls27_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type04_int( PLAYER_WORK *ew )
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
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 3 ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 144.0f ) ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->timer0 = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/* its angle in timer0, a turn in 16 frames unless his hs_timer is set */
static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->cg_prm < 0 && !w->pl_damage_flag ){
		if( w->hs_timer == 0 ) ew->timer0 += 0x1000 ;
		ew->xyz = w->xyz ;
		if( w->chr_dir ) ew->xyz.x.l += get_sin( ew->timer0 ) * 112 ;
		else ew->xyz.x.l -= get_sin( ew->timer0 ) * 112 ;
		ew->xyz.y.l += ( Sint32 )( get_sin( 0x2000 - ew->timer0 ) * 48 + ew->scale.y * 0x800000 ) ;
	}
	else {
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 5: picture 5 on his ball, facing as it does,	*/
/*			till its animation ends								*/
/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		pls27_die,
		pls27_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = w->pl_shl_adrs ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 5 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = sw->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = sw->xyz ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type05_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

static void pls27_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls27_ers( ew ) ;
}

static void pls27_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

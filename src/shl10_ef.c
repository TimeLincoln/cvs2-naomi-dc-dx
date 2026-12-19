/* M. Bison's effects: the glow on him through one of his moves, the cape he throws off as he
   comes in, and the two shadows his warp leaves. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void pls0a_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void ty01_m00( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void pls0a_die( PLAYER_WORK *ew ) ;
static void pls0a_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *pls0a_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls0a_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = type0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: its type run unless his opponent's		*/
/*			pl_special_req is set; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pls0a_move( PLAYER_WORK *ew )
{
	static void ( *pls0a_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( em->pl_special_req == 0 ) pls0a_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the glow, drawn as he is just behind him,	*/
/*			by its step											*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls0a_die,
		pls0a_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 56; run at once */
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
	ef_char_set( ew, tbl, 56 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type00_mov( ew ) ;
}

/* its moves, by its second step */
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* at his place while his frame's cg_prm is set in his move 1, 0, 7; hidden after */
static void ty00_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
	if( w->cg_prm == 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Type 1: the cape, at his size just in front of him,	*/
/*			by its step											*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pls0a_die,
		pls0a_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 1, see-through, off his shoulders, thrown back and up for 30
   frames; run at once */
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
	ew->draw_type = OBJ_TRNSL ;
	ew->col.a = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h += ( int )( ew->scale.x * 25.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 25.0f ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 92.0f ) ;
	ew->rate_x = 0x30000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = -0x2000 ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->in_screen = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->timer0 = 30 ;
	type01_mov( ew ) ;
}

/* its moves, by its second step */
static void type01_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty01_m00
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* flying off and fading out; hidden at the end */
static void ty01_m00( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	ew->col.a -= 1.0f / 30.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Type 2: a shadow of his warp, at his size just in	*/
/*			front of him, by its step							*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pls0a_die,
		pls0a_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 0, see-through, at his place, sent off for 16 frames, the other
   way for its type0; run at once */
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
	ef_char_set( ew, tbl, 0 ) ;
	ew->draw_type = OBJ_TRNSL ;
	ew->col.a = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->rate_x = 0x30000 ;
	ew->rate_gx = -0x3000 ;
	if( ew->type0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->in_screen = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->timer0 = 16 ;
	type02_mov( ew ) ;
}

/* drifting off and fading out; hidden at the end */
static void type02_mov( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	ew->col.a -= 1.0f / 16.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls0a_die( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	ew->routine_0 ++ ;
}

static void pls0a_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

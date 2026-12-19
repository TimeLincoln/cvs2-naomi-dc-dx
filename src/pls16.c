/* Geese Howard's effects: the flashes of his Shippuken, his Reppuken, his three shots and his
   Raging Storm, and the one of his entrance. */
#include "pl_char.h"
#include "effect.h"
#include "pl16_def.h"

static void pls16_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void ty03_m00( PLAYER_WORK *ew ) ;
static void ty03_m01( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void ty04_m00( PLAYER_WORK *ew ) ;
static void pls16_die( PLAYER_WORK *ew ) ;
static void pls16_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his: type its kind, no 0 behind him or	*/
/*			1 in front											*/
/****************************************************************/
void pls16_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls16_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, by		*/
/*			its kind unless his opponent is stopped; gone once	*/
/*			his work is another fighter's						*/
/*==============================================================*/
static void pls16_move( PLAYER_WORK *ew )
{
	static void ( *pls16_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	if( em->pl_special_req == 0 ) pls16_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: the Shippuken's flash, on him to its		*/
/*			animation's end while his special move goes on		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *type00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls16_die,
		pls16_ers
	} ;

	type00_jmp_tbl[ew->routine_0]( ew ) ;
}

/* picture 1 */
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
	ef_char_set( ew, tbl, 1 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *type00_mov_tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		return ;
	}
	type00_mov_tbl[ew->routine_1]( ew ) ;
}

static void ty00_m00( PLAYER_WORK *ew )
{
	ew->xyz = ew->master_add->xyz ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: the Reppuken's flash, pictures 3 and 2;		*/
/*			kind 2: the three shots', 4 and 5, as kind 1		*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *type01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pls16_die,
		pls16_ers
	} ;

	if( ew->type0 ){
		ew->obj_prio = ew->master_add->obj_prio ;
		ew->prio_level = ew->master_add->prio_level + 1 ;
	}
	type01_jmp_tbl[ew->routine_0]( ew ) ;
}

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
	if( !ew->type0 ) ef_char_set( ew, tbl, 3 ) ;
	else ef_char_set( ew, tbl, 2 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* on him to its animation's end while his special move goes on */
static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		return ;
	}
	ew->xyz = w->xyz ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

static void type02_move( PLAYER_WORK *ew )
{
	static void ( *type02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pls16_die,
		pls16_ers
	} ;

	if( ew->type0 ){
		ew->obj_prio = ew->master_add->obj_prio ;
		ew->prio_level = ew->master_add->prio_level + 1 ;
	}
	type02_jmp_tbl[ew->routine_0]( ew ) ;
}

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
	if( !ew->type0 ) ef_char_set( ew, tbl, 4 ) ;
	else ef_char_set( ew, tbl, 5 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		return ;
	}
	ew->xyz = w->xyz ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 3: the Raging Storm's, pictures 6 and 8, then	*/
/*			7 and 9 for its last part							*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pls16_die,
		pls16_ers
	} ;

	if( ew->type0 ){
		ew->obj_prio = ew->master_add->obj_prio ;
		ew->prio_level = ew->master_add->prio_level + 1 ;
	}
	tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( !ew->type0 ) ef_char_set( ew, tbl, 6 ) ;
	else ef_char_set( ew, tbl, 8 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type03_mov( ew ) ;
}

/* on him while his super combo 3 goes on, unless he is stopped */
static void type03_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty03_m00,
		ty03_m01
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || w->pl_sp_kind != 3 ) ew->routine_0 ++ ;
	else {
		ew->xyz = w->xyz ;
		if( w->hs_timer2 == 0 ) tbl[ew->routine_1]( ew ) ;
	}
}

/* to the start of its last part */
static void ty03_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	if( PL16_LW( w )->storm_end_flag ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		if( !ew->type0 ) ef_char_set( ew, tbl, 7 ) ;
		else ef_char_set( ew, tbl, 9 ) ;
	}
}

/* to its animation's end */
static void ty03_m01( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 4: his entrance's, picture 10 in front of him,	*/
/*			fading out over 30 frames							*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pls16_die,
		pls16_ers
	} ;

	ew->obj_prio = ew->master_add->obj_prio ;
	ew->prio_level = ew->master_add->prio_level + 1 ;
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
	ef_char_set( ew, tbl, 10 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->timer0 = 30 ;
	type04_mov( ew ) ;
}

static void type04_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty04_m00
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void ty04_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	ew->col.a -= 1.0f / 30.0f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls16_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void pls16_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

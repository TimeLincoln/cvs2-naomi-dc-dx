/* Morrigan's other effects, drawn from her pictures: the ones that follow her dash (types 0 to 3),
   the bits that fly off her (4), a picture stepped through by her buttons (5), the Vector Drain's
   (6), one set by a table of places (7) and one held to her opponent (8). */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"

/* the effect's own work, over the fighter's fields from obj_mtx */
typedef struct EF3_WORK {
	Sint32	*tbl ;		/* 000: Morrigan's pictures' table */
	Sint32	x ;		/* 004: its place in x from hers (types 0 to 3) */
} EF3_WORK ;
#define EF3_WK( w )	( ( EF3_WORK * )&( w )->obj_mtx )

static void pl0e_eff_main( PLAYER_WORK *ew ) ;
static void pl0e_eff_init( PLAYER_WORK *ew ) ;
static void pl0e_eff_move( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void pos_set_00( PLAYER_WORK *ew ) ;
static void move_0000( PLAYER_WORK *ew ) ;
static void move_0001( PLAYER_WORK *ew ) ;
static void move_0002( PLAYER_WORK *ew ) ;
static void type_0004( PLAYER_WORK *ew ) ;
static void move_0400( PLAYER_WORK *ew ) ;
static void move_0401( PLAYER_WORK *ew ) ;
static void move_0402( PLAYER_WORK *ew ) ;
static void type_0005( PLAYER_WORK *ew ) ;
static void type_0006( PLAYER_WORK *ew ) ;
static void move_0600( PLAYER_WORK *ew ) ;
static void move_0601( PLAYER_WORK *ew ) ;
static void type_0007( PLAYER_WORK *ew ) ;
static void move_0700( PLAYER_WORK *ew ) ;
static void type_0008( PLAYER_WORK *ew ) ;
static void move_0800( PLAYER_WORK *ew ) ;
static void move_0801( PLAYER_WORK *ew ) ;
static void pl0e_eff_die( PLAYER_WORK *ew ) ;
static void pl0e_eff_erase( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Effect no, with its type; its work returned			*/
/****************************************************************/
PLAYER_WORK *pl0e_eff_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pl0e_eff_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = no ;
		ew->type0 = type ;
		ew->master_id = w->master_id ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is, its step run unless	*/
/*			her opponent's pl_special_req is set; gone once her	*/
/*			work is another fighter's							*/
/*==============================================================*/
static void pl0e_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pl0e_eff_init,
		pl0e_eff_move,
		pl0e_eff_die,
		pl0e_eff_erase
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* the first step: her pictures, unturned; run at once */
static void pl0e_eff_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	ew->routine_0 ++ ;
	w = ew->master_add ;
	ew->table_bin = w->table_bin ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->in_screen = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pl0e_eff_move( ew ) ;
}

/* its moves, by the effect */
static void pl0e_eff_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_0000,
		type_0000,
		type_0000,
		type_0004,
		type_0005,
		type_0006,
		type_0007,
		type_0008
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Effects 0 to 3: following her dash, just in front	*/
/*			of her, by its step; its type set, turned the other	*/
/*			way round her opponent								*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	static void ( *type_0000_jp[] )( PLAYER_WORK *ew ) = {
		move_0000,
		move_0001,
		move_0002
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	type_0000_jp[ew->routine_3]( ew ) ;
}

/* at her place, the effect's distance in front of her and 5 up */
static void pos_set_00( PLAYER_WORK *ew )
{
	static const Sint32 pos_00_tbl[] = { -0x100000, 0x3d0000, -0x100000, 0x3d0000 } ;
	PLAYER_WORK *w = ew->master_add ;
	EF3_WORK *ef = EF3_WK( ew ) ;
	PLAYER_WORK *em ;
	Sint32 x ;

	x = ( int )( pos_00_tbl[ew->type] * ew->scale.x ) ;
	ew->xyz = w->xyz ;
	ew->xyz.y.l += ( int )( ew->scale.y * 327680.0f ) ;
	if( w->chr_dir ) x = -x ;
	ew->xyz.x.l += x ;
	ef->x = x ;
	if( ew->type0 ){
		ew->chr_dir ^= 1 ;
		em = w->vs_player ;
		x = em->xyz.x.l - ew->xyz.x.l ;
		ew->xyz.x.l = em->xyz.x.l + x ;
	}
}

/* the first step: picture 5, her way round */
static void move_0000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;

	ew->routine_3 ++ ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 5 ) ;
	ew->chr_dir = w->chr_dir ^ 1 ;
	pos_set_00( ew ) ;
}

/* with her while she keeps up her dash (special move 7, step 8) */
static void move_0001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	EF3_WORK *ef = EF3_WK( ew ) ;
	PLAYER_WORK *em ;
	Sint16 x ;

	ew->chr_dir = w->chr_dir ^ 1 ;
	if( !ew->type0 && ( w->pl_damage_flag != 0 || w->routine_2 != 8 || w->pl_sp_kind != 7 ) ) goto next ;
	if( w->dir != 0 ){
next :
		ew->routine_3 ++ ;
	}
	else {
		ew->xyz.x.l = w->xyz.x.l + ef->x ;
		if( ew->type0 ){
			em = w->vs_player ;
			x = em->xyz.x.w.h - ew->xyz.x.w.h ;
			ew->xyz.x.w.h = em->xyz.x.w.h + x ;
			ew->xyz.y.w.h = ( int )( ew->scale.x * 5.0f ) + w->xyz.y.w.h ;
		}
	}
}

/* to the end of its picture */
static void move_0002( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Effect 4: a bit flying off her, just in front of	*/
/*			her, by its step									*/
/*==============================================================*/
static void type_0004( PLAYER_WORK *ew )
{
	static void ( *type_0004_jp[] )( PLAYER_WORK *ew ) = {
		move_0400,
		move_0401,
		move_0402
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	type_0004_jp[ew->routine_3]( ew ) ;
}

/* the first step: at her place, 40 up and a little either way, sent back at her speed over
   twice its type, picture 2 or 3 for up to 31 frames */
static void move_0400( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint16 y ;
	Sint16 t ;

	ew->routine_3 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	y = Rnd() & 15 ;
	y -= 8 ;
	ew->xyz.y.w.h += ( int )( y * ew->scale.y ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 40.0f ) ;
	ew->rate_gx = ew->rate_y = ew->rate_gy = 0 ;
	ew->type0 &= 15 ;
	ew->rate_x = w->rate_x / ( ew->type0 * 2 ) ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	t = Rnd() & 31 ;
	if( t > 15 ) ef_char_set( ew, EF3_WK( ew )->tbl, 2 ) ;
	else ef_char_set( ew, EF3_WK( ew )->tbl, 3 ) ;
	ew->timer0 = t ;
}

/* flying; picture 4 once its frames are up */
static void move_0401( PLAYER_WORK *ew )
{
	ew->timer0 -- ;
	if( ew->timer0 <= 0 ){
		ew->routine_3 ++ ;
		ef_char_set( ew, EF3_WK( ew )->tbl, 4 ) ;
	}
	pl_jump_sub( ew ) ;
	ef_char_move( ew ) ;
}

/* flying to the end of its picture */
static void move_0402( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else {
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Effect 5: picture type at her place, 80 in front,	*/
/*			stepped on by her first button, back by her second,	*/
/*			and run while she holds 0x100						*/
/*==============================================================*/
static void type_0005( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->xyz = w->xyz ;
		ew->xyz.x.l += ( int )( ew->scale.x * 5242880.0f ) ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, EF3_WK( ew )->tbl, ew->type0 ) ;
		break ;
	case 1 :
		if( w->pl_sw_buff.on & KEY_UP ){
			ew->type0 ++ ;
			if( ew->type0 > 5 ) ew->type0 = 0 ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, EF3_WK( ew )->tbl, ew->type0 ) ;
		}
		else if( w->pl_sw_buff.on & KEY_DOWN ){
			ew->type0 -- ;
			if( ( Sint8 )ew->type0 < 0 ) ew->type0 = 4 ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, EF3_WK( ew )->tbl, ew->type0 ) ;
		}
		else if( w->pl_sw_buff.new & KEY_LP ) ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Effect 6: the Vector Drain's, just in front of her,	*/
/*			by its step											*/
/*==============================================================*/
static void type_0006( PLAYER_WORK *ew )
{
	static void ( *type_0006_jp[] )( PLAYER_WORK *ew ) = {
		move_0600,
		move_0601
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	type_0006_jp[ew->routine_3]( ew ) ;
}

/* the first step: picture 0 at her place, 32 behind her */
static void move_0600( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;

	ew->routine_3 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h += ( int )-( ew->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( ew->scale.x * 32.0f ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 0 ) ;
}

/* to the end of its picture */
static void move_0601( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Effect 7: at a place its type picks, just in front	*/
/*			of her, by its step									*/
/*==============================================================*/
static void type_0007( PLAYER_WORK *ew )
{
	static void ( *type_0007_jp[] )( PLAYER_WORK *ew ) = {
		move_0700,
		move_0601
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	type_0007_jp[ew->routine_3]( ew ) ;
}

/* the first step: picture 0, moved its type's place her way */
static void move_0700( PLAYER_WORK *ew )
{
	static Sint32 pos_tbl[][2] = {
		{ 0, 0 },
		{ -0x40000, 0x40000 },
		{ -0x150000, 0x30000 },
		{ -0x230000, 0x10000 },
		{ -0x300000, 0x10000 }
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;

	ew->routine_3 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->pos = w->pos ;
	if( ew->chr_dir ) ew->xyz.x.l += ( int )( pos_tbl[ew->type0][0] * ew->scale.x ) ;
	else ew->xyz.x.l -= ( int )( pos_tbl[ew->type0][0] * ew->scale.x ) ;
	ew->xyz.y.l += ( int )( pos_tbl[ew->type0][1] * ew->scale.x ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 0 ) ;
}

/*==============================================================*/
/*			Effect 8: held to her opponent, by its step			*/
/*==============================================================*/
static void type_0008( PLAYER_WORK *ew )
{
	static void ( *type_0008_jp[] )( PLAYER_WORK *ew ) = {
		move_0800,
		move_0801
	} ;

	type_0008_jp[ew->routine_3]( ew ) ;
}

/* the first step: picture 7 at her place, 106 in front and 69 up */
static void move_0800( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;

	ew->routine_3 ++ ;
	ew->dst_mode = 5 ;
	ew->chr_dir = w->chr_dir ;
	ew->pos = w->pos ;
	ew->obj_prio = 1 ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * 106.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 106.0f ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 69.0f ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 7 ) ;
}

/* 34 in front of her opponent and 69 over her once her step is 2, until neither has catch_flag */
static void move_0801( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->catch_flag || em->catch_flag ){
		if( w->routine_3 >= 2 ){
			if( ew->chr_dir ) ew->xyz.x.w.h = ( int )( ew->scale.x * 34.0f ) + em->xyz.x.w.h ;
			else ew->xyz.x.w.h = em->xyz.x.w.h - ( Sint16 )( ew->scale.x * 34.0f ) ;
			ew->xyz.y.w.h = ( int )( ew->scale.y * 69.0f ) + w->xyz.y.w.h ;
		}
	}
	else ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pl0e_eff_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void pl0e_eff_erase( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* Balrog's effects: works drawn from his pictures, each kind by its own steps (routine_1) after
   the first step they share: two thrown up in his win pose that fall to the floor (0, 1), two at
   the screen's x that wait for him (2, 3), one rising from the floor (4), the Gigaton Blow's two
   at his place (5, 6), and one held before him (7). */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"

/* an effect's own data, from base_mtx on */
typedef struct SHL32_EF_WORK {
	Sint32	*tbl ;		/* 000: his pictures' table */
	Sint8	cg_type_keep ;	/* 004: its frame's cg_type, kept; 4 draws it in front of him */
} SHL32_EF_WORK ;
#define EF32_WK( w )	( ( SHL32_EF_WORK * )&( w )->base_mtx )

static void pl20_eff_main( PLAYER_WORK *ew ) ;
static void pl20_eff_init( PLAYER_WORK *ew ) ;
static void pl20_eff_move( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void move_0000( PLAYER_WORK *ew ) ;
static void move_0001( PLAYER_WORK *ew ) ;
static void type_1000( PLAYER_WORK *ew ) ;
static void move_1000( PLAYER_WORK *ew ) ;
static void type_2000( PLAYER_WORK *ew ) ;
static void move_2000( PLAYER_WORK *ew ) ;
static void move_2001( PLAYER_WORK *ew ) ;
static void type_3000( PLAYER_WORK *ew ) ;
static void move_3000( PLAYER_WORK *ew ) ;
static void move_3001( PLAYER_WORK *ew ) ;
static void type_4000( PLAYER_WORK *ew ) ;
static void move_4000( PLAYER_WORK *ew ) ;
static void move_4001( PLAYER_WORK *ew ) ;
static void type_5000( PLAYER_WORK *ew ) ;
static void move_5000( PLAYER_WORK *ew ) ;
static void move_5001( PLAYER_WORK *ew ) ;
static void type_7000( PLAYER_WORK *ew ) ;
static void move_7000( PLAYER_WORK *ew ) ;
static void move_7001( PLAYER_WORK *ew ) ;
static void pl20_eff_die( PLAYER_WORK *ew ) ;
static void pl20_eff_erase( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind type						*/
/****************************************************************/
PLAYER_WORK *pl20_eff_set( PLAYER_WORK *w, Sint8 type, Sint8 no )
{
	PLAYER_WORK *ew ;
	PL_CHAR_HEAD *hd ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pl20_eff_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = -1 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		EF32_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	}
	return ew ;
}

/*==============================================================*/
/*			Drawn at his size and colour; its steps wait while	*/
/*			the opponent's pl_special_req is set					*/
/*==============================================================*/
static void pl20_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pl20_eff_init,
		pl20_eff_move,
		pl20_eff_die,
		pl20_eff_erase
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* his data and colours, then its kind's first step */
static void pl20_eff_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->in_screen = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	pl20_eff_move( ew ) ;
}

static void pl20_eff_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_1000,
		type_2000,
		type_3000,
		type_4000,
		type_5000,
		type_5000,
		type_7000
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kinds 0 and 1: thrown up and back from his hands,	*/
/*			they fall to the floor								*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	static void ( *type_0000_jp[] )( PLAYER_WORK *ew ) = {
		move_0000,
		move_0001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_0000_jp[ew->routine_1]( ew ) ;
}

/* picture 0, 70 behind him and 87 up, by his size */
static void move_0000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_1 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )-( w->scale.x * 70.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )-( w->scale.x * 70.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y * 87.0f ) ;
	ew->rate_x = 0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x10000 ;
	ew->rate_gy = -0x4000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 0 ) ;
}

/* falling till it reaches the floor, then still */
static void move_0001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_2 ){
	case 0 :
		pl_rate_dir( ew ) ;
		if( ew->xyz.y.w.h <= w->land_pos ){
			ew->routine_2 ++ ;
			ew->xyz.y.w.h = w->land_pos ;
			ew->timer0 = 16 ;
		}
		if( ew->cg_type == 0 ) ef_char_move( ew ) ;
		break ;
	case 1 :
		ef_char_move( ew ) ;
		break ;
	}
}

static void type_1000( PLAYER_WORK *ew )
{
	static void ( *type_1000_jp[] )( PLAYER_WORK *ew ) = {
		move_1000,
		move_0001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_1000_jp[ew->routine_1]( ew ) ;
}

/* picture 1, 70 before him and 87 up, by his size */
static void move_1000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_1 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 70.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 70.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y * 87.0f ) ;
	ew->rate_x = -0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x10000 ;
	ew->rate_gy = -0x4000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 1 ) ;
}

/*==============================================================*/
/*			Kind 2: at the screen's x and his height, it runs	*/
/*			off the screen once he is near						*/
/*==============================================================*/
static void type_2000( PLAYER_WORK *ew )
{
	static void ( *type_2000_jp[] )( PLAYER_WORK *ew ) = {
		move_2000,
		move_2001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_2000_jp[ew->routine_1]( ew ) ;
}

static void move_2000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_1 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz.x.w.h = scroll_work.center_x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	if( ew->chr_dir ) ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 8.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 8.0f ) ;
	ew->range_u = ew->range_d = 64 ;
	ew->range_l = ew->range_r = 64 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 2 ) ;
}

/* set going when his frame's cg_type is negative and he is within 0x160 of it, till it leaves the
   screen */
static void move_2001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 x ;

	switch( ew->routine_2 ){
	case 0 :
		if( w->cg_type < 0 ){
			x = w->xyz.x.w.h - ew->xyz.x.w.h - ( Sint16 )( w->scale.x * 176.0f ) ;
			if( x <= 0x160 ) ew->routine_2 ++ ;
		}
		break ;
	case 1 :
		ew->routine_2 ++ ;
		ew->rate_x = 0xc0000 ;
		ew->rate_gx = 0 ;
		ef_char_move( ew ) ;
		break ;
	case 2 :
		pl_rate_dir_x( ew ) ;
		if( screen_in_ck( ew ) == 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: at the screen's x and his height, its		*/
/*			animation, and 32 frames after it ends				*/
/*==============================================================*/
static void type_3000( PLAYER_WORK *ew )
{
	static void ( *type_3000_jp[] )( PLAYER_WORK *ew ) = {
		move_3000,
		move_3001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_3000_jp[ew->routine_1]( ew ) ;
}

static void move_3000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_1 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz.x.w.h = scroll_work.center_x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 70.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 70.0f ) ;
	ew->range_u = ew->range_d = 64 ;
	ew->range_l = ew->range_r = 64 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 3 ) ;
}

static void move_3001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 x ;

	switch( ew->routine_2 ){
	case 0 :
		if( w->cg_type < 0 ){
			x = w->xyz.x.w.h - ew->xyz.x.w.h - ( Sint16 )( w->scale.x * 112.0f ) ;
			if( x <= 0xe0 ) ew->routine_2 ++ ;
		}
		ef_char_move( ew ) ;
		break ;
	case 1 :
		if( ew->cg_end_flag < 0 ){
			ew->routine_2 ++ ;
			ew->timer0 = 32 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ) ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 4: from the floor 48 before him, rising		*/
/*==============================================================*/
static void type_4000( PLAYER_WORK *ew )
{
	static void ( *type_4000_jp[] )( PLAYER_WORK *ew ) = {
		move_4000,
		move_4001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_4000_jp[ew->routine_1]( ew ) ;
}

static void move_4000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_1 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->land_pos ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 48.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 48.0f ) ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0x3000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 4 ) ;
}

/* till its animation ends */
static void move_4001( PLAYER_WORK *ew )
{
	pl_rate_add_y( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kinds 5 and 6: at his place, set off by his frame's	*/
/*			cg_prm in the Gigaton Blow, in front of him or		*/
/*			behind by its frame									*/
/*==============================================================*/
static void type_5000( PLAYER_WORK *ew )
{
	static void ( *type_5000_jp[] )( PLAYER_WORK *ew ) = {
		move_5000,
		move_5001,
		pl20_eff_die,
		pl20_eff_erase
	} ;
	PLAYER_WORK *w = ew->master_add ;

	type_5000_jp[ew->routine_1]( ew ) ;
	ew->obj_prio = w->obj_prio ;
	if( EF32_WK( ew )->cg_type_keep != 4 ) ew->prio_level = -1 ;
	else ew->prio_level = 1 ;
}

/* his picture 4, unseen at first */
static void move_5000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 4 ) ;
	EF32_WK( ew )->cg_type_keep = 0 ;
	ew->in_screen = 0 ;
}

/* shown from his frame's cg_prm, for 120 frames at most of his move 8 */
static void move_5001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_2 ){
	case 0 :
		if( w->cg_prm == 0 ) break ;
		ew->routine_2 ++ ;
		ew->timer0 = 120 ;
		ew->in_screen = 1 ;
	case 1 :
		ef_char_move( ew ) ;
		if( w->cg_prm >= 0 && w->routine_2 == 8 ){
			ew->timer0 -- ;
			if( ew->timer0 > 0 ){
				ef_char_move( ew ) ;
				ew->xyz = w->xyz ;
				EF32_WK( ew )->cg_type_keep = ew->cg_type ;
				break ;
			}
		}
		ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: held 80 before him through his move 8,		*/
/*			flickering											*/
/*==============================================================*/
static void type_7000( PLAYER_WORK *ew )
{
	static void ( *type_7000_jp[] )( PLAYER_WORK *ew ) = {
		move_7000,
		move_7001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_7000_jp[ew->routine_1]( ew ) ;
}

static void move_7000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_1 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	EF32_WK( ew )->cg_type_keep = 0 ;
	ew->timer0 = 0 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 4 ) ;
}

static void move_7001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint8 end = 0 ;

	if( w->rate_x < 0 || w->routine_2 != 8 ) end = 1 ;
	else {
		if( w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 80.0f ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 80.0f ) ;
		ef_char_move( ew ) ;
		ew->timer0 ++ ;
		ew->timer0 &= 1 ;
		ew->in_screen = ew->timer0 ;
	}
	if( end ) ew->routine_0 ++ ;
}

static void pl20_eff_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void pl20_eff_erase( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

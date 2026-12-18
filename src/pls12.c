/* Terry Bogard's effects: his cap thrown in his win and in his entrance against Ken, and the
   flames of the Burn Knuckle, the Buster Wolf and the Power Dunk. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 no ) ;
static void pls12_move( PLAYER_WORK *ew ) ;
static void pls12_move00( PLAYER_WORK *ew ) ;
static void pls12_int( PLAYER_WORK *ew ) ;
static void pls12_mov( PLAYER_WORK *ew ) ;
static void pls12_mov00( PLAYER_WORK *ew ) ;
static void pls12_mov01( PLAYER_WORK *ew ) ;
static void pls12_move01( PLAYER_WORK *ew ) ;
static void pls12_int1( PLAYER_WORK *ew ) ;
static void pls12_mov1( PLAYER_WORK *ew ) ;
static void pls12_mov10( PLAYER_WORK *ew ) ;
static void pls12_mov11( PLAYER_WORK *ew ) ;
static void pls12_move02( PLAYER_WORK *ew ) ;
static void pls12_int2( PLAYER_WORK *ew ) ;
static void pls12_mov2( PLAYER_WORK *ew ) ;
static void pls12_mov20( PLAYER_WORK *ew ) ;
static void pls12_mov21( PLAYER_WORK *ew ) ;
static void pls12_move03( PLAYER_WORK *ew ) ;
static void pls12_int3( PLAYER_WORK *ew ) ;
static void pls12_mov3( PLAYER_WORK *ew ) ;
static void pls12_die( PLAYER_WORK *ew ) ;
static void pls12_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls12_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 0 ) ;
		break ;
	case 1 :
		free_set( w, 1 ) ;
		break ;
	case 2 :
		free_set( w, 2 ) ;
		break ;
	case 3 :
		free_set( w, 3 ) ;
		break ;
	case 4 :
		free_set( w, 4 ) ;
		break ;
	case 5 :
		free_set( w, 5 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its work, of kind no								*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls12_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_no ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, by		*/
/*			its kind unless his opponent is stopped; gone once	*/
/*			his work is another fighter's						*/
/*==============================================================*/
static void pls12_move( PLAYER_WORK *ew )
{
	static void ( *pls12_mvjmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls12_move00,
		pls12_move01,
		pls12_move02,
		pls12_move03,
		pls12_move03,
		pls12_move03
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
	if( em->pl_special_req == 0 ) pls12_mvjmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: his cap, thrown up behind him to fall to	*/
/*			the floor												*/
/*==============================================================*/
static void pls12_move00( PLAYER_WORK *ew )
{
	static void ( *pls12_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls12_int,
		pls12_mov,
		pls12_die,
		pls12_ers
	} ;

	PLAYER_WORK *w = ew->master_add ;

	pls12_jmp_tbl[ew->routine_0]( ew ) ;
}

/* picture 16, 32 behind him and 107 up at his size */
static void pls12_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 16 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( int )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 32.0f ) ;
	ew->xyz.y.w.h += ( int )( w->scale.y * 107.0f ) ;
	ew->rate_x = 0x30000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x50000 ;
	ew->rate_gy = -0x4000 ;
}

static void pls12_mov( PLAYER_WORK *ew )
{
	static void ( *pls12_mjmp_tbl0[] )( PLAYER_WORK *ew ) = {
		pls12_mov00,
		pls12_mov01
	} ;

	PLAYER_WORK *w = ew->master_add ;

	pls12_mjmp_tbl0[ew->routine_1]( ew ) ;
}

/* back from the way he faces, falling; picture 17 on the floor, unless he is no longer fighting
   or it has left the screen */
static void pls12_mov00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->chr_dir == 0 ){
		ew->rate_x += ew->rate_gx ;
		ew->xyz.x.l -= ew->rate_x ;
	}
	else {
		ew->rate_x += ew->rate_gx ;
		ew->xyz.x.l += ew->rate_x ;
	}
	ew->rate_y += ew->rate_gy ;
	ew->xyz.y.l += ew->rate_y ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->land_pos ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 17 ) ;
	}
	ef_char_move( ew ) ;
}

/* there until it leaves the screen */
static void pls12_mov01( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1: thrown to him from his opponent, in his		*/
/*			entrance against Ken									*/
/*==============================================================*/
static void pls12_move01( PLAYER_WORK *ew )
{
	static void ( *pls12_jmp_tbl1[] )( PLAYER_WORK *ew ) = {
		pls12_int1,
		pls12_mov1,
		pls12_die,
		pls12_ers
	} ;

	PLAYER_WORK *w = ew->master_add ;

	if( Sys->wait_appear_flag == 0 ) pls12_jmp_tbl1[ew->routine_0]( ew ) ;
}

/* picture 16, 64 before his opponent and 107 up at his size */
static void pls12_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 16 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = em->xyz.x.w.h + ( Sint16 )( w->scale.x * 64.0f ) ;
	else ew->xyz.x.w.h = em->xyz.x.w.h - ( Sint16 )( w->scale.x * 64.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( w->scale.y * 107.0f ) ;
	ew->rate_x = -0x20000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x40000 ;
	ew->rate_gy = -0x4000 ;
}

static void pls12_mov1( PLAYER_WORK *ew )
{
	static void ( *pls12_mjmp_tbl1[] )( PLAYER_WORK *ew ) = {
		pls12_mov10,
		pls12_mov11
	} ;

	PLAYER_WORK *w = ew->master_add ;

	pls12_mjmp_tbl1[ew->routine_1]( ew ) ;
}

/* to him, falling; gone once it is 72 past him at his size, or he is no longer fighting */
static void pls12_mov10( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->chr_dir == 0 ){
		ew->rate_x += ew->rate_gx ;
		ew->xyz.x.l -= ew->rate_x ;
	}
	else {
		ew->rate_x += ew->rate_gx ;
		ew->xyz.x.l += ew->rate_x ;
	}
	ew->rate_y += ew->rate_gy ;
	ew->xyz.y.l += ew->rate_y ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else if( w->routine_0 == 1 || w->routine_1 == 1 ){
		if( ew->chr_dir ){
			if( w->xyz.x.w.h + w->scale.x * 72.0f < ew->xyz.x.w.h ) ;
			else ew->routine_0 ++ ;
		}
		else if( w->xyz.x.w.h - w->scale.x * 72.0f > ew->xyz.x.w.h ) ;
		else ew->routine_0 ++ ;
	}
	else ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/* there until it leaves the screen */
static void pls12_mov11( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 2: picture 18 on his opponent, in his			*/
/*			entrance against Ken, behind all					*/
/*==============================================================*/
static void pls12_move02( PLAYER_WORK *ew )
{
	static void ( *pls12_jmp_tbl2[] )( PLAYER_WORK *ew ) = {
		pls12_int2,
		pls12_mov2,
		pls12_die,
		pls12_ers
	} ;

	pls12_jmp_tbl2[ew->routine_0]( ew ) ;
}

static void pls12_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->xyz = em->xyz ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->chr_dir = em->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 18 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->chr_dir = em->chr_dir ;
}

static void pls12_mov2( PLAYER_WORK *ew )
{
	static void ( *pls12_mjmp_tbl2[] )( PLAYER_WORK *ew ) = {
		pls12_mov20,
		pls12_mov21
	} ;

	ew->obj_prio = 2 ;
	ew->prio_level = -1 ;
	if( Sys->wait_appear_flag == 0 ) pls12_mjmp_tbl2[ew->routine_1]( ew ) ;
}

/* to its animation's end, or until he is no longer fighting */
static void pls12_mov20( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/* there until it leaves the screen */
static void pls12_mov21( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kinds 3 to 5: the flame of the Burn Knuckle, the	*/
/*			Buster Wolf or the Power Dunk, on him to its		*/
/*			animation's end										*/
/*==============================================================*/
static void pls12_move03( PLAYER_WORK *ew )
{
	static void ( *pls12_jmp_tbl3[] )( PLAYER_WORK *ew ) = {
		pls12_int3,
		pls12_mov3,
		pls12_die,
		pls12_ers
	} ;

	PLAYER_WORK *w = ew->master_add ;

	pls12_jmp_tbl3[ew->routine_0]( ew ) ;
}

static void pls12_int3( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->xyz = w->xyz ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	switch( ew->type ){
	case 3 :
		ef_char_set( ew, tbl, 6 ) ;
		break ;
	case 4 :
		ef_char_set( ew, tbl, 10 ) ;
		break ;
	case 5 :
		ef_char_set( ew, tbl, 8 ) ;
		break ;
	}
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->chr_dir = w->chr_dir ;
}

static void pls12_mov3( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The end: hidden, and its work freed					*/
/*==============================================================*/
static void pls12_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls12_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

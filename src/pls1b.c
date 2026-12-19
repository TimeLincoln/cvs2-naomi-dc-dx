/* Benimaru's effects: works drawn from his pictures, each kind by its own routines, that follow his
   frames or fly from him; and against Kyo on stages 1 and 2, someone watching in the stage, with a
   shadow, who turns to follow the fight. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "chrmove.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static PLAYER_WORK *efct_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static PLAYER_WORK *efct_set_k( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static void pls1b_move( PLAYER_WORK *ew ) ;
static void pls1b_int( PLAYER_WORK *ew ) ;
static void pls1b_mov( PLAYER_WORK *ew ) ;
static void pls1b_move1( PLAYER_WORK *ew ) ;
static void pls1b_int1( PLAYER_WORK *ew ) ;
static void pls1b_move2( PLAYER_WORK *ew ) ;
static void pls1b_mov2( PLAYER_WORK *ew ) ;
static void pls1b_movea( PLAYER_WORK *ew ) ;
static void pls1b_mova( PLAYER_WORK *ew ) ;
static void pls1b_move3( PLAYER_WORK *ew ) ;
static void pls1b_mov3( PLAYER_WORK *ew ) ;
static void pls1b_mov3_00( PLAYER_WORK *ew ) ;
static void pls1b_mov3_01( PLAYER_WORK *ew ) ;
static void pls1b_move4( PLAYER_WORK *ew ) ;
static void pls1b_int4( PLAYER_WORK *ew ) ;
static void pls1b_mov4( PLAYER_WORK *ew ) ;
static void pls1b_move5( PLAYER_WORK *ew ) ;
static void pls1b_int5( PLAYER_WORK *ew ) ;
static void pls1b_move6( PLAYER_WORK *ew ) ;
static void pls1b_int6( PLAYER_WORK *ew ) ;
static void pls1b_mov6( PLAYER_WORK *ew ) ;
static void pls1b_move7( PLAYER_WORK *ew ) ;
static void pls1b_int7( PLAYER_WORK *ew ) ;
static void pls1b_mov7( PLAYER_WORK *ew ) ;
static void pls1b_mov7_00( PLAYER_WORK *ew ) ;
static void pls1b_mov7_01( PLAYER_WORK *ew ) ;
static void pls1b_mov7_02( PLAYER_WORK *ew ) ;
static void pls1b_mov7_03( PLAYER_WORK *ew ) ;
static void pls1b_mov7_04( PLAYER_WORK *ew ) ;
static void pls1b_mov7_05( PLAYER_WORK *ew ) ;
static void pls1b_mov7_sub( PLAYER_WORK *ew, PLAYER_WORK *pw, PLAYER_WORK *ow ) ;
static void daimon_char_set( PLAYER_WORK *ew ) ;
static void s_daimon_char_set( PLAYER_WORK *ew ) ;
static int daimon_rl_set( PLAYER_WORK *ew ) ;
static void pls1b_move8( PLAYER_WORK *ew ) ;
static void pls1b_int8( PLAYER_WORK *ew ) ;
static void pls1b_mov8( PLAYER_WORK *ew ) ;
static void pls1b_move9( PLAYER_WORK *ew ) ;
static void pls1b_int9( PLAYER_WORK *ew ) ;
static void pls1b_mov9( PLAYER_WORK *ew ) ;
static void raijin_pos( PLAYER_WORK *ew ) ;
static void pls1b_die( PLAYER_WORK *ew ) ;
static void pls1b_ers( PLAYER_WORK *ew ) ;
static void pls1b_pos_set( PLAYER_WORK *ew ) ;
static void daimon_pos_init( PLAYER_WORK *ew ) ;
static void daimon_pos_set( PLAYER_WORK *ew ) ;

/* where each place puts a work from him, x and y, by his size */
static const Sint16 pls1b_pos_tbl[22] = {
	0, 16, 0, 54, 0, 22, 0, 26, 56, 60, -24, 256, -48, 0, 0, 22, 80, 16, 0, 0, 16, 0,
} ;

/* the same for kind 7, by his frame's pl_free from the work's place */
static const Sint16 pos2_tbl[24] = {
	46, 87, -98, 78, 9, 85, 53, 78, -71, 115, 11, 83,
	46, 87, -98, 78, 9, 85, 50, 75, -71, 111, 11, 83,
} ;

/****************************************************************/
/*			An effect of his, by its number						*/
/****************************************************************/
void pls1b_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 10, 3, 0 ) ;
		break ;
	case 1 :
		free_set( w, 11, 0, 1 ) ;
		break ;
	case 2 :
		free_set( w, 20, 0, 7 ) ;
		free_set( w, 12, 0, 2 ) ;
		break ;
	case 3 :
		switch( Rnd() & 3 ){
		case 0 :
			free_set( w, 13, 2, 4 ) ;
			break ;
		case 1 :
			free_set( w, 14, 2, 4 ) ;
			break ;
		case 2 :
			free_set( w, 15, 2, 4 ) ;
			break ;
		case 3 :
			free_set( w, 14, 2, 4 ) ;
			break ;
		}
		break ;
	case 4 :
		free_set( w, 1, 4, 5 ) ;
		break ;
	case 5 :
		free_set( w, 9, 5, 10 ) ;
		break ;
	case 6 :
		free_set( w, 2, 2, 6 ) ;
		break ;
	case 7 :
		efct_set_k( w, 21, 1, 8 ) ;
		break ;
	case 8 :
		free_set( w, 3, 6, 9 ) ;
		break ;
	case 9 :
		free_set( w, 54, 7, 0 ) ;
		break ;
	case 10 :
		free_set( w, 54, 7, 3 ) ;
		break ;
	case 11 :
		free_set( w, 55, 7, 6 ) ;
		break ;
	case 12 :
		free_set( w, 55, 7, 6 ) ;
		break ;
	case 13 :
		free_set( w, 56, 8, 6 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A work of kind kind, drawn from his picture no at	*/
/*			place pos; behind him, and in front					*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *free_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_move,
		pls1b_move1,
		pls1b_move2,
		pls1b_move3,
		pls1b_move4,
		pls1b_move5,
		pls1b_move8,
		pls1b_move9,
		pls1b_movea
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free_mv_tbl[kind] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->type0 = pos ;
	}
}

static PLAYER_WORK *efct_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_move,
		pls1b_move6,
		pls1b_move7
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 1, 0 ) ) ){
		ew->jmp_addr = tbl[kind] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->type0 = pos ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = 1 ;
	}
	return ew ;
}

/* the watcher's shadow, with the watcher, each the other's unk_14 */
static PLAYER_WORK *efct_set_k( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *efct_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_move,
		pls1b_move6,
		pls1b_move7
	} ;
	PLAYER_WORK *ew, *hw ;

	if( ( ew = Pull_work( NULL, 1, 0 ) ) ){
		ew->jmp_addr = efct_mv_tbl[kind] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->type0 = pos ;
		if( ( hw = efct_set( w, 21, 2, 8 ) ) ) hw->ef_w = ew ;
		ew->ef_w = hw ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Kind 0: drawn as he is, wider and lower at place 2;	*/
/*			each step run unless the opponent's pl_special_req	*/
/*==============================================================*/
static void pls1b_move( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_int,
		pls1b_mov,
		pls1b_die,
		pls1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	if( ew->type0 == 2 ){
		ew->scale.x = w->scale.x * 1.375f ;
		ew->scale.y = w->scale.y * 0.75f ;
	}
	else {
		ew->scale.x = w->scale.x ;
		ew->scale.y = w->scale.y ;
	}
	ew->scale.z = w->scale.z ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) pls1b_jmp_tbl[ew->routine_0]( ew ) ;
}

/* the first step: his data and colours, its picture, and its place by him */
static void pls1b_int( PLAYER_WORK *ew )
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
	pls1b_pos_set( ew ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = w->char_index ;
}

/* by him while he holds the frame he set it in, in the steps of his move 7 or 8 */
static void pls1b_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->timer0 == w->char_index && w->chrno == 2 && ew->cg_end_flag >= 0 && w->routine_0 == 1
	 && w->routine_1 == 0 && ( w->routine_2 == 7 || w->routine_2 == 8 ) ){
		pls1b_pos_set( ew ) ;
		ef_char_move( ew ) ;
		return ;
	}
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

/*==============================================================*/
/*			Kind 1: as kind 0 at his size, turned the other way	*/
/*==============================================================*/
static void pls1b_move1( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl1[] )( PLAYER_WORK *ew ) = {
		pls1b_int1,
		pls1b_mov,
		pls1b_die,
		pls1b_ers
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
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) pls1b_jmp_tbl1[ew->routine_0]( ew ) ;
}

static void pls1b_int1( PLAYER_WORK *ew )
{
	pls1b_int( ew ) ;
	ew->disp_ang = 180 ;
	ew->chr_dir = ew->chr_dir ^ 1 ;
}

/*==============================================================*/
/*			Kind 2: its animation, while his move 7 or 8 lasts;	*/
/*			still while he stops at a hit						*/
/*==============================================================*/
static void pls1b_move2( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl2[] )( PLAYER_WORK *ew ) = {
		pls1b_int,
		pls1b_mov2,
		pls1b_die,
		pls1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		pls1b_ers( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	if( w->hs_timer2 == 0 && em->pl_special_req == 0 ) pls1b_jmp_tbl2[ew->routine_0]( ew ) ;
}

static void pls1b_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag >= 0 && w->routine_0 == 1 && w->routine_1 == 0 && ( w->routine_2 == 7 || w->routine_2 == 8 ) ){
		ef_char_move( ew ) ;
		return ;
	}
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

/*==============================================================*/
/*			Kind 8: at priority 2, on the opponent's x while	*/
/*			his catch_flag is set									*/
/*==============================================================*/
static void pls1b_movea( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbla[] )( PLAYER_WORK *ew ) = {
		pls1b_int,
		pls1b_mova,
		pls1b_die,
		pls1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		pls1b_ers( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) pls1b_jmp_tbla[ew->routine_0]( ew ) ;
}

static void pls1b_mova( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->catch_flag != 0 ) ef_char_move( ew ) ;
	else {
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	ew->xyz.x.w.h = em->xyz.x.w.h ;
}

/*==============================================================*/
/*			Kind 3: its animation until his cg_prm is set and	*/
/*			cleared again										*/
/*==============================================================*/
static void pls1b_move3( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl3[] )( PLAYER_WORK *ew ) = {
		pls1b_int,
		pls1b_mov3,
		pls1b_die,
		pls1b_ers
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
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) pls1b_jmp_tbl3[ew->routine_0]( ew ) ;
}

static void pls1b_mov3( PLAYER_WORK *ew )
{
	static void ( *pls1b_mov3_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_mov3_00,
		pls1b_mov3_01
	} ;

	pls1b_mov3_tbl[ew->routine_1]( ew ) ;
}

static void pls1b_mov3_00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	if( w->cg_prm ) ew->routine_1 ++ ;
}

static void pls1b_mov3_01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	if( w->cg_prm == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 4: flies from its place to his hand in 20		*/
/*			frames												*/
/*==============================================================*/
static void pls1b_move4( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl4[] )( PLAYER_WORK *ew ) = {
		pls1b_int4,
		pls1b_mov4,
		pls1b_die,
		pls1b_ers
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
	ew->prio_level = -1 ;
	if( em->pl_special_req == 0 ) pls1b_jmp_tbl4[ew->routine_0]( ew ) ;
}

static void pls1b_int4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls1b_int( ew ) ;
	ew->timer1 = 20 ;
	ew->rate_x = w->chr_dir ? ( ( w->xyz.x.l - ew->xyz.x.l - 0x130000 ) / ew->timer1 ) << 16
			: ( ( w->xyz.x.l - ew->xyz.x.l + 0x130000 ) / ew->timer1 ) << 16 ;
	ew->rate_gx = 0 ;
	ew->rate_y = ( ( w->xyz.y.l - ew->xyz.y.l + 0x860000 ) / ew->timer1 ) << 16 ;
	ew->rate_gy = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void pls1b_mov4( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( -- ew->timer1 <= 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 5: set once at its place by him, its			*/
/*			animation while his move 7 or 8 lasts				*/
/*==============================================================*/
static void pls1b_move5( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl5[] )( PLAYER_WORK *ew ) = {
		pls1b_int5,
		pls1b_mov2,
		pls1b_die,
		pls1b_ers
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
	if( em->pl_special_req == 0 ) pls1b_jmp_tbl5[ew->routine_0]( ew ) ;
}

static void pls1b_int5( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	Sint16 x, y ;

	pls1b_int( ew ) ;
	w = ew->master_add ;
	x = pls1b_pos_tbl[ew->type0 * 2] * w->scale.x ;
	y = pls1b_pos_tbl[ew->type0 * 2 + 1] * w->scale.y ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += !w->chr_dir ? x : -x ;
	ew->xyz.y.w.h += y ;
	ew->prio_level = -1 ;
}

/*==============================================================*/
/*			The watcher's shadow: faint, flat, under the		*/
/*			watcher, in its picture								*/
/*==============================================================*/
static void pls1b_move6( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl6[] )( PLAYER_WORK *ew ) = {
		pls1b_int6,
		pls1b_mov6,
		pls1b_die,
		pls1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a * 0.4f ;
	ew->draw_type = w->draw_type | ( OBJ_TRNSL | OBJ_FADE ) ;
	ew->scale.x = 0.74f ;
	ew->scale.y = -0.06f ;
	ew->scale.z = w->scale.z ;
	ew->obj_prio = 7 ;
	ew->prio_level = 1 ;
	if( special_req_ck() == 0 ) pls1b_jmp_tbl6[ew->routine_0]( ew ) ;
}

static void pls1b_int6( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	pls1b_int( ew ) ;
	ew->chr_dir = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->col.r = 0.0f ;
	ew->col.g = 0.0f ;
	ew->col.b = 0.0f ;
	ew->routine_3 = 22 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->routine_3 ) ;
	daimon_pos_init( ew ) ;
	daimon_pos_set( ew ) ;
	ew->in_screen = w->in_screen ;
}

/* gone unless he is against Kyo; the watcher's picture taken when it changes */
static void pls1b_mov6( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *hw ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->pl_type != w->pl_type || em->pl_type != PL_KYO ){
		Push_work( ew ) ;
		return ;
	}
	if( ( hw = ew->ef_w ) ){
		if( ew->routine_3 != hw->routine_3 ){
			ew->routine_3 = hw->routine_3 ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, ew->routine_3 ) ;
		}
		ew->in_screen = w->in_screen ;
		ef_char_move( ew ) ;
		daimon_pos_set( ew ) ;
		ew->in_screen = Sys->akebono_timer == 0 ;
	}
}

/*==============================================================*/
/*			The watcher: at its place in the stage, moved with	*/
/*			the screen; hidden while Sys's akebono_timer is set	*/
/*==============================================================*/
static void pls1b_move7( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl7[] )( PLAYER_WORK *ew ) = {
		pls1b_int7,
		pls1b_mov7,
		pls1b_die,
		pls1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type || em->pl_type != PL_KYO ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale.x = 0.74f ;
	ew->scale.y = 0.74f ;
	ew->scale.z = w->scale.z ;
	ew->in_screen = w->in_screen ;
	ew->obj_prio = 7 ;
	ew->prio_level = 0 ;
	if( special_req_ck() == 0 ) pls1b_jmp_tbl7[ew->routine_0]( ew ) ;
	ew->in_screen = Sys->akebono_timer == 0 ;
}

static void pls1b_int7( PLAYER_WORK *ew )
{
	pls1b_int( ew ) ;
	ew->chr_dir = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->routine_1 = 1 ;
	ew->type0 = 0 ;
	ew->type = 0 ;
	ew->timer0 = 180 ;
	ew->timer1 = 1 ;
	daimon_char_set( ew ) ;
	daimon_pos_init( ew ) ;
	daimon_pos_set( ew ) ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
}

static void pls1b_mov7( PLAYER_WORK *ew )
{
	static void ( *pls1b_mov7_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_mov7_00,
		pls1b_mov7_01,
		pls1b_mov7_02,
		pls1b_mov7_03,
		pls1b_mov7_04,
		pls1b_mov7_02,
		pls1b_mov7_05
	} ;

	daimon_pos_set( ew ) ;
	pls1b_mov7_tbl[ew->routine_1]( ew ) ;
}

/* its pictures 21 to 46 in turn */
static void pls1b_mov7_00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		if( ++ ew->type > 46 ) ew->type = 21 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, ew->type ) ;
	}
	ef_char_move( ew ) ;
}

/* facing right, watching him; facing left (move4), watching the opponent */
static void pls1b_mov7_01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls1b_mov7_sub( ew, w, em ) ;
}

/* a turn's animation ended: back to its look at that side */
static void pls1b_mov7_02( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->type = 0 ;
		if( ew->routine_1 == 2 ) daimon_char_set( ew ) ;
		else s_daimon_char_set( ew ) ;
		ew->routine_1 -- ;
	}
	ef_char_move( ew ) ;
}

/* a turn to the left ended */
static void pls1b_mov7_03( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 = 4 ;
		ew->routine_2 = 0 ;
		ew->type = 0 ;
		s_daimon_char_set( ew ) ;
	}
	ef_char_move( ew ) ;
}

static void pls1b_mov7_04( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls1b_mov7_sub( ew, em, w ) ;
}

/* a turn to the right ended */
static void pls1b_mov7_05( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 = 1 ;
		ew->routine_2 = 0 ;
		ew->type = 0 ;
		daimon_char_set( ew ) ;
	}
	ef_char_move( ew ) ;
}

/* a look 2 when pw starts a move of kind 1, 1 when it starts move 7 while ow is in one, 3 at its
   move 3; else, now and then, a turn (4) to the other side, and every 15 frames its look by
   where the fighters are */
static void pls1b_mov7_sub( PLAYER_WORK *ew, PLAYER_WORK *pw, PLAYER_WORK *ow )
{
	static const Sint16 pls1b_mov7_01_tbl[4] = { 60, 180, 300, 420 } ;

	if( pw->routine_2 == 0 ) ew->routine_2 = 0 ;
	if( pw->routine_1 == 1 ){
		if( ew->routine_2 != pw->routine_1 ){
			ew->routine_2 = pw->routine_1 ;
			ew->type = 2 ;
			if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
			else s_daimon_char_set( ew ) ;
			ew->routine_1 ++ ;
			return ;
		}
	}
	if( pw->routine_1 == 0 ){
		if( pw->routine_2 == 7 ){
			if( ew->routine_2 != pw->routine_2 && ow->routine_1 == 1 ){
				ew->routine_2 = pw->routine_2 ;
				ew->type = 1 ;
				if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
				else s_daimon_char_set( ew ) ;
				ew->routine_1 ++ ;
				return ;
			}
		}
		if( pw->routine_2 == 3 ){
			if( ew->routine_2 != pw->routine_2 ){
				ew->routine_2 = pw->routine_2 ;
				ew->type = 3 ;
				if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
				else s_daimon_char_set( ew ) ;
				ew->routine_1 ++ ;
				return ;
			}
		}
	}
	if( -- ew->timer0 <= 0 ){
		ew->timer0 = pls1b_mov7_01_tbl[Rnd() & 3] ;
		if( Rnd() & 1 ){
			ew->type = 4 ;
			if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
			else s_daimon_char_set( ew ) ;
			ew->routine_1 += 2 ;
		}
		return ;
	}
	if( -- ew->timer1 <= 0 ){
		ew->timer1 = 15 ;
		if( daimon_rl_set( ew ) ){
			ew->type = 0 ;
			if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
			else s_daimon_char_set( ew ) ;
		}
	}
	ef_char_move( ew ) ;
}

/* its picture by its look and side: facing right, and left */
static void daimon_char_set( PLAYER_WORK *ew )
{
	static const Sint32 daimon_tbl[5][3] = {
		{ 22, 23, 21 }, { 28, 29, 27 }, { 42, 43, 41 }, { 36, 37, 35 }, { 33, 33, 33 },
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ew->routine_3 = daimon_tbl[ew->type][ew->type0] ;
	ef_char_set( ew, tbl, ew->routine_3 ) ;
}

static void s_daimon_char_set( PLAYER_WORK *ew )
{
	static const Sint32 s_daimon_tbl[5][3] = {
		{ 25, 26, 24 }, { 31, 32, 30 }, { 45, 46, 44 }, { 39, 40, 38 }, { 34, 34, 34 },
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ew->routine_3 = s_daimon_tbl[ew->type][ew->type0] ;
	ef_char_set( ew, tbl, ew->routine_3 ) ;
}

/* its side of the fighters' middle: 0 near, 1 right of it, 2 left; 1 if that changed */
static int daimon_rl_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;
	Sint16 d ;

	ew->id = ew->type0 ;
	d = ( w->xyz.x.w.h - em->xyz.x.w.h ) / 2 ;
	x = w->xyz.x.w.h - d ;
	ew->type0 = 1 ;
	x = x - ew->xyz.x.w.h ;
	if( x < 0 ){
		x = -x ;
		ew->type0 = 2 ;
	}
	if( x <= 0x400000 ) ew->type0 = 0 ;
	if( ew->type0 == ew->id ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*			Kind 6: by him at priority -20 until its			*/
/*			animation ends										*/
/*==============================================================*/
static void pls1b_move8( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp8_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_int8,
		pls1b_mov8,
		pls1b_die,
		pls1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->obj_prio = w->obj_prio ;
	if( em->pl_special_req == 0 ) pls1b_jmp8_tbl[ew->routine_0]( ew ) ;
}

static void pls1b_int8( PLAYER_WORK *ew )
{
	pls1b_int( ew ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->prio_level = -20 ;
}

static void pls1b_mov8( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	pls1b_pos_set( ew ) ;
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 7: at the place his frames name, while his		*/
/*			move 7 or 8 lasts									*/
/*==============================================================*/
static void pls1b_move9( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl9[] )( PLAYER_WORK *ew ) = {
		pls1b_int9,
		pls1b_mov9,
		pls1b_die,
		pls1b_ers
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
	if( em->pl_special_req == 0 ) pls1b_jmp_tbl9[ew->routine_0]( ew ) ;
}

static void pls1b_int9( PLAYER_WORK *ew )
{
	pls1b_int( ew ) ;
	raijin_pos( ew ) ;
}

static void pls1b_mov9( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 != 0 || w->routine_2 != 7 && w->routine_2 != 8 ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
	}
	else {
		raijin_pos( ew ) ;
		ef_char_move( ew ) ;
	}
}

/* its place by his frame's pl_free: none hides it, 0xff ends it */
static void raijin_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Uint8 no = w->code_ptr->pl_free ;
	Sint16 x, y ;

	if( no == 0xff ){
		ew->routine_0 ++ ;
		ew->timer0 = 8 ;
		return ;
	}
	if( no == 0 ) ew->in_screen = 0 ;
	else {
		x = pos2_tbl[( ew->type0 + no - 1 ) * 2] * w->scale.x ;
		y = pos2_tbl[( ew->type0 + no - 1 ) * 2 + 1] * w->scale.y ;
		ew->xyz = w->xyz ;
		ew->xyz.x.w.h += !w->chr_dir ? x : -x ;
		ew->xyz.y.w.h += y ;
		ew->prio_level = -1 ;
		ew->in_screen = 1 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls1b_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->rot.z = 0.0f ;
	pls1b_ers( ew ) ;
}

static void pls1b_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place by him, at its place's offset				*/
/*==============================================================*/
static void pls1b_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 x, y ;

	ew->xyz = w->xyz ;
	x = pls1b_pos_tbl[ew->type0 * 2] * w->scale.x ;
	y = pls1b_pos_tbl[ew->type0 * 2 + 1] * w->scale.y ;
	ew->xyz.y.w.h += y ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += x ;
	else ew->xyz.x.w.h -= x ;
}

/* the watcher's place in the stage: by his side's start, the stage's offset (stage 2 on the left) */
static void daimon_pos_init( PLAYER_WORK *ew )
{
	static Sint16 stg_tbl[16][2] = {
		{ -80, 16 }, { 28, 16 }, { -29, 9 }, { 160, 16 }, { 80, 16 }, { -80, 16 }, { 80, 8 }, { 80, 16 },
		{ 80, 16 }, { -80, 16 }, { 80, 16 }, { 80, 16 }, { 80, 16 }, { 80, 16 }, { 80, 16 }, { 80, 16 },
	} ;
	PLAYER_WORK *w = ew->master_add ;
	Sint16 x ;

	ew->xyz = w->xyz ;
	x = stg_tbl[stage_type & 15][0] ;
	if( w->pl_id == 0 || stage_type == 2 ) ew->xyz.x.w.h = pl_init_pos_tbl[0].x.w.h - x ;
	else ew->xyz.x.w.h = pl_init_pos_tbl[1].x.w.h + x ;
	ew->spd.x = ew->xyz.x.w.h ;
	ew->xyz.y.w.h += stg_tbl[stage_type & 15][1] ;
}

/* moved with the screen, slower than it: by its edge on stage 1, its left edge elsewhere */
static void daimon_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	SCR_WORK *scr = &scroll_work ;

	if( stage_type == 1 ){
		if( w->pl_id == 0 ) ew->xyz.x.w.h = ew->spd.x + ( ( Float )scr->center_x.w.h - ( Float )scr->limit_l ) / 3.65f ;
		else ew->xyz.x.w.h = ew->spd.x + ( ( Float )scr->center_x.w.h - ( Float )scr->limit_r ) / 3.65f ;
	}
	else ew->xyz.x.w.h = ew->spd.x + ( ( Float )scr->center_x.w.h - ( Float )scr->limit_l ) / 5.81f ;
}

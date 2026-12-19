/* Shin Gouki's effects: works drawn from his pictures, each kind by its own steps: pieces sliding
   off both ways and fading (0, 1 and 4), one growing in and out (2), ones at twice his size (3), one
   at the screen's middle above his floor (7), and ones that follow him (5 and 6). */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;
static void free_set2( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;
static void efct_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls2d_fr1_move( PLAYER_WORK *ew ) ;
static void pls2d_fr2_move( PLAYER_WORK *ew ) ;
static void pls2d_fr3_move( PLAYER_WORK *ew ) ;
static void pls2d_fr4_move( PLAYER_WORK *ew ) ;
static void pls2d_move( PLAYER_WORK *ew ) ;
static void pls2d_fr1_int( PLAYER_WORK *ew ) ;
static void pls2d_fr2_int( PLAYER_WORK *ew ) ;
static void pls2d_fr3_int( PLAYER_WORK *ew ) ;
static void pls2d_fr4_int( PLAYER_WORK *ew ) ;
static void pls2d_int( PLAYER_WORK *ew ) ;
static void pls2d_fr1_mov( PLAYER_WORK *ew ) ;
static void pls2d_fr2_mov( PLAYER_WORK *ew ) ;
static void pls2d_fr2_mov0( PLAYER_WORK *ew ) ;
static void pls2d_fr2_mov1( PLAYER_WORK *ew ) ;
static void pls2d_fr2_mov2( PLAYER_WORK *ew ) ;
static void pls2d_fr3_mov( PLAYER_WORK *ew ) ;
static void pls2d_fr4_mov( PLAYER_WORK *ew ) ;
static void pls2d_mov( PLAYER_WORK *ew ) ;
static void pls2d_die( PLAYER_WORK *ew ) ;
static void pls2d_ers( PLAYER_WORK *ew ) ;
static void pls2d_fr5_move( PLAYER_WORK *ew ) ;
static void pls2d_fr5_int( PLAYER_WORK *ew ) ;
static void pls2d_fr5_mov( PLAYER_WORK *ew ) ;
static void pls2d_fr6_move( PLAYER_WORK *ew ) ;
static void pls2d_fr6_int( PLAYER_WORK *ew ) ;
static void pls2d_fr6_mov( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by type							*/
/****************************************************************/
void pls2d_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		efct_set( w, 2 ) ;
		break ;
	case 1 :
		free_set( w, 0, 0 ) ;
		free_set( w, 0, 1 ) ;
		break ;
	case 2 :
		free_set( w, 1, 0 ) ;
		free_set( w, 1, 1 ) ;
		break ;
	case 3 :
		free_set( w, 2, 0 ) ;
		break ;
	case 4 :
		free_set( w, 3, 0 ) ;
		break ;
	case 5 :
		free_set( w, 3, 1 ) ;
		break ;
	case 6 :
		free_set( w, 4, 0 ) ;
		free_set( w, 4, 1 ) ;
		break ;
	case 7 :
		free_set2( w, 5, 0 ) ;
		break ;
	case 8 :
		free_set( w, 5, 8 ) ;
		break ;
	}
}

/* a work of kind type at his place; no 1 turns a piece the other way */
static void free_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	static void ( *free_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr1_move,
		pls2d_fr1_move,
		pls2d_fr2_move,
		pls2d_fr3_move,
		pls2d_fr4_move,
		pls2d_fr6_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = free_mv_tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->xyz = w->xyz ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
	}
}

/* kind 7's work, in list 2 */
static void free_set2( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls2d_fr5_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->xyz = w->xyz ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
	}
}

/* kind 6's work, its picture type */
static void efct_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls2d_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each kind's main: gone with his work, one below him	*/
/*			in the draw order; its steps wait while the			*/
/*			opponent's pl_special_req is set						*/
/*==============================================================*/
static void pls2d_fr1_move( PLAYER_WORK *ew )
{
	static void ( *pls2d_fr1_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr1_int,
		pls2d_fr1_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) pls2d_fr1_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr2_move( PLAYER_WORK *ew )
{
	static void ( *pls2d_fr2_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr2_int,
		pls2d_fr2_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	if( em->pl_special_req == 0 ) pls2d_fr2_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr3_move( PLAYER_WORK *ew )
{
	static void ( *pls2d_fr3_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr3_int,
		pls2d_fr3_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	if( em->pl_special_req == 0 ) pls2d_fr3_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr4_move( PLAYER_WORK *ew )
{
	static void ( *pls2d_fr4_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr4_int,
		pls2d_fr4_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) pls2d_fr4_jmp_tbl[ew->routine_0]( ew ) ;
}

/* one above him in the draw order, in his colours */
static void pls2d_move( PLAYER_WORK *ew )
{
	static void ( *pls2d_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_int,
		pls2d_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) pls2d_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Each kind's start									*/
/*==============================================================*/
/* kinds 0 and 1: picture 0 or 1, see-through, sliding off and slowing, the other way for no 1 */
static void pls2d_fr1_int( PLAYER_WORK *ew )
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
	ew->draw_type = OBJ_TRNSL ;
	ew->col.a = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->scale = w->scale ;
	ew->chr_dir = w->chr_dir ;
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
}

/* kind 2: picture 3, 80 above him, from nothing */
static void pls2d_fr2_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 3 ) ;
	ew->draw_type = OBJ_TRNSL | OBJ_TRNSL_MODE ;
	ew->col.a = 0.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->scale = w->scale ;
	ew->scale.x = 0.0f ;
	ew->scale.y = 0.0f ;
	ew->xyz.y.w.h += 80 ;
	ew->in_screen = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = 90 ;
}

/* kind 3: picture 4 + no, at twice his size */
static void pls2d_fr3_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type0 + 4 ) ;
	ew->draw_type = 0 ;
	ew->col = w->col ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->in_screen = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* kind 4: picture 6, as kinds 0 and 1 */
static void pls2d_fr4_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 6 ) ;
	ew->draw_type = OBJ_TRNSL ;
	ew->col.a = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->scale = w->scale ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = 0x30000 ;
	ew->rate_gx = -0x3000 ;
	if( ew->type0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->in_screen = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->timer0 = 32 ;
}

/* kind 6: picture type at his place, hidden */
static void pls2d_int( PLAYER_WORK *ew )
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
	ew->xyz = w->xyz ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Each kind's steps									*/
/*==============================================================*/
/* kinds 0 and 1: fading for 16 frames */
static void pls2d_fr1_mov( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	ew->col.a -= 0.0625f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/* kind 2: growing in, held, and going */
static void pls2d_fr2_mov( PLAYER_WORK *ew )
{
	static void ( *pls2d_fr2_mov_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr2_mov0,
		pls2d_fr2_mov1,
		pls2d_fr2_mov2
	} ;

	pls2d_fr2_mov_jmp_tbl[ew->routine_1]( ew ) ;
}

/* fading in and growing over 90 frames, but not while Sys->wait_appear_flag is set */
static void pls2d_fr2_mov0( PLAYER_WORK *ew )
{
	if( Sys->wait_appear_flag == 0 ){
		ew->col.a += 1.0f / 90.0f ;
		ew->scale.x += 1.0f / 90.0f ;
		ew->scale.y += 1.0f / 90.0f ;
		if( -- ew->timer0 <= 0 ){
			ew->timer0 = 45 ;
			ew->routine_1 ++ ;
		}
		ef_char_move( ew ) ;
	}
}

/* growing for 45 more */
static void pls2d_fr2_mov1( PLAYER_WORK *ew )
{
	ew->scale.x += 1.0f / 90.0f ;
	ew->scale.y += 1.0f / 90.0f ;
	if( -- ew->timer0 <= 0 ){
		ew->timer0 = 90 ;
		ew->routine_1 ++ ;
	}
	ef_char_move( ew ) ;
}

/* fading out and shrinking over 90 */
static void pls2d_fr2_mov2( PLAYER_WORK *ew )
{
	ew->col.a -= 1.0f / 90.0f ;
	ew->scale.x -= 1.0f / 90.0f ;
	ew->scale.y -= 1.0f / 90.0f ;
	if( -- ew->timer0 <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/* kind 3: till its animation ends */
static void pls2d_fr3_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/* kind 4: fading for 32 frames */
static void pls2d_fr4_mov( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	ew->col.a -= 0.03125f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/* kind 6: shown at his place while his frame's pl_free is set */
static void pls2d_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->code_ptr->pl_free == 0 ) ew->in_screen = 0 ;
	else {
		ew->in_screen = 1 ;
		ew->xyz = w->xyz ;
		ew->chr_dir = w->chr_dir ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls2d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls2d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 7: picture 7 at the screen's middle, 113		*/
/*			above his floor, at 1.4 times his size				*/
/*==============================================================*/
static void pls2d_fr5_move( PLAYER_WORK *ew )
{
	static void ( *pls2d_fr5_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr5_int,
		pls2d_fr5_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = 7 ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 1.4f ;
	ew->scale.y *= 1.4f ;
	ew->xyz.x.w.h = scroll_work.center_x.w.h ;
	ew->xyz.y.w.h = scroll_work.shake_y / 2 + w->land_pos + 113 ;
	pls2d_fr5_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr5_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->chr_dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 7 ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->timer0 = 10 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	pls2d_fr5_mov( ew ) ;
}

/* 10 frames, then till Sys->akebono_timer is 0 */
static void pls2d_fr5_mov( PLAYER_WORK *ew )
{
	if( ew->timer0 == 0 ){
		if( Sys->akebono_timer == 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
	}
	else ew->timer0 -- ;
}

/*==============================================================*/
/*			Kind 5: picture 8 at his place, 4 to the side		*/
/*			while his chr_dir is set, till its animation ends	*/
/*==============================================================*/
static void pls2d_fr6_move( PLAYER_WORK *ew )
{
	static void ( *pls2d_fr6_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr6_int,
		pls2d_fr6_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) pls2d_fr6_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr6_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 8 ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	if( w->chr_dir ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 4.0f ) ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void pls2d_fr6_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	ew->xyz = w->xyz ;
	if( w->chr_dir ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 4.0f ) ;
	ef_char_move( ew ) ;
}

/* Vega's effects: the loose part of his second win pose, and his mask and claw, drawn over him
   while he has them; a hit can knock either off, to fall, lie on the floor and be picked up. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "pl08_def.h"

static void efct08_move( PLAYER_WORK *ew ) ;
static void efct08_int( PLAYER_WORK *ew ) ;
static void efct08_mov( PLAYER_WORK *ew ) ;
static void efct08_die( PLAYER_WORK *ew ) ;
static void efct08_ers( PLAYER_WORK *ew ) ;
static void efct08_char_set( PLAYER_WORK *ew ) ;
static PLAYER_WORK *mask_set( PLAYER_WORK *w ) ;
static void efct08_mask_move( PLAYER_WORK *ew ) ;
static void efct08_mask_int( PLAYER_WORK *ew ) ;
static void efct08_mask_mov( PLAYER_WORK *ew ) ;
static void mask_char_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mask_remove_ck( PLAYER_WORK *ew ) ;
static void mask_move( PLAYER_WORK *ew ) ;
static void mask_int( PLAYER_WORK *ew ) ;
static void mask_mov( PLAYER_WORK *ew ) ;
static void mask_mv0( PLAYER_WORK *ew ) ;
static void mask_mv1( PLAYER_WORK *ew ) ;
static void mask_char_set2( PLAYER_WORK *ew, Uint16 no ) ;
static PLAYER_WORK *nail_set( PLAYER_WORK *w ) ;
static void efct08_nail_move( PLAYER_WORK *ew ) ;
static void efct08_nail_int( PLAYER_WORK *ew ) ;
static void efct08_nail_mov( PLAYER_WORK *ew ) ;
static void nail_char_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void nail_remove_ck( PLAYER_WORK *ew ) ;
static void nail_move( PLAYER_WORK *ew ) ;
static void nail_int( PLAYER_WORK *ew ) ;
static void nail_mov( PLAYER_WORK *ew ) ;
static void nail_mv0( PLAYER_WORK *ew ) ;
static void nail_mv1( PLAYER_WORK *ew ) ;
static void nail_char_set2( PLAYER_WORK *ew, Uint16 no ) ;

/****************************************************************/
/*			His second win pose's part set up, its work			*/
/*			returned											*/
/****************************************************************/
PLAYER_WORK *efct08_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct08_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void efct08_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct08_int,
		efct08_mov,
		efct08_die,
		efct08_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void efct08_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	efct08_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void efct08_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct08_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end, shared by all his effects					*/
/*==============================================================*/
static void efct08_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct08_ers( ew ) ;
}
static void efct08_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part			*/
/*==============================================================*/
static void efct08_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->head.b.chr_type1 ){
		ew->in_screen = 1 ;
		if( ew->dir == w->code_ptr->head.b.chr_type1 ){
			if( w->hs_timer2 == 0 ) ef_char_move( ew ) ;
		}
		else {
			ew->dir = w->code_ptr->head.b.chr_type1 ;
			ef_char_set( ew, tbl, w->code_ptr->head.b.chr_type1 ) ;
		}
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			His mask set up, its work returned					*/
/****************************************************************/
PLAYER_WORK *efct08_mask_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->jmp_addr = efct08_mask_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			The mask knocked off him, its work returned			*/
/*==============================================================*/
static PLAYER_WORK *mask_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->jmp_addr = mask_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, turned as he is, just	*/
/*			behind him											*/
/*==============================================================*/
static void efct08_mask_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct08_mask_int,
		efct08_mask_mov,
		efct08_die,
		efct08_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->disp_ang = w->disp_ang ;
	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, place, way and colours	*/
/*			taken, and the hits it takes before it can fall		*/
/*==============================================================*/
static void efct08_mask_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->dir = 16 ;
	efct08_mask_mov( ew ) ;
}

/*==============================================================*/
/*			On him while he has it: each hit he takes may knock	*/
/*			it off once it has taken enough						*/
/*==============================================================*/
static void efct08_mask_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->in_screen = 0 ;
	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( PL08_LW( w )->mask_flag != 0 ){
		if( PL08_LW( w )->mask_hit_flag ){
			PL08_LW( w )->mask_hit_flag = 0 ;
			if( ew->dir == 0 ) mask_remove_ck( ew ) ;
			else ew->dir -- ;
		}
		ew->in_screen = w->in_screen ;
		ew->col.r = w->col.r ;
		ew->col.g = w->col.g ;
		ew->col.b = w->col.b ;
	}
	mask_char_set( ew, w ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += w->pl_yure_x ;
}

/*==============================================================*/
/*			The mask's picture for his frame's picture			*/
/*==============================================================*/
static void mask_char_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Sint32 *tbl ;
	Uint16 no ;
	Uint16 pic ;
	Sint32 *p ;

	tbl = ( Sint32 * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( tbl[4] + w->table_bin->bin_tbl ) ;
	tbl = ( Sint32 * )( tbl[1] + w->table_bin->bin_tbl ) ;
	no = w->code_ptr->free_no << 8 ;
	no += w->code_ptr->efct_no ;
	p = ( Sint32 * )ew->table_bin->bin_hit ;
	p = ( Sint32 * )( p[8] + ew->table_bin->bin_hit ) ;
	p = ( Sint32 * )( p[1] + ew->table_bin->bin_hit ) ;
	pic = ( ( Sint16 * )p )[no * 2 + 1] ;
	ef_char_set( ew, tbl, pic ) ;
}

/*==============================================================*/
/*			A hit on the mask: one time in four it is knocked	*/
/*			off													*/
/*==============================================================*/
static void mask_remove_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	if( ( Rnd() & 3 ) == 0 ){
		ew->dir = 16 ;
		CpSnd_pl_vo_Req( w, 2 ) ;
		mask_set( w ) ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, turned as he is, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void mask_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		mask_int,
		mask_mov,
		efct08_die,
		efct08_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: off his face and thrown up,			*/
/*			towards x 0											*/
/*==============================================================*/
static void mask_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;
	Float ofs ;

	ew->routine_0 ++ ;
	PL08_LW( w )->mask_flag = 0 ;
	ew->table_bin = w->table_bin ;
	mask_char_set2( ew, 0 ) ;
	ew->xyz = w->xyz ;
	ofs = 10.0f ;
	if( ew->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * ofs ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * ofs ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 85.0f ) ;
	ew->rate_x = 0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x40000 ;
	ew->rate_gy = -0x2000 ;
	if( w->xyz.x.w.h > 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	mask_mov( ew ) ;
}

/*==============================================================*/
/*			Its fall or its wait on the floor; shown as he is,	*/
/*			unless his elem_disp is 5								*/
/*==============================================================*/
static void mask_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		mask_mv0,
		mask_mv1
	} ;
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
	ew->in_screen = w->in_screen ;
	if( w->elem_disp == 5 ) ew->in_screen = 0 ;
}

/*==============================================================*/
/*			Falling to the floor, where it lies					*/
/*==============================================================*/
static void mask_mv0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	pl_rate_add( ew ) ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		mask_char_set2( ew, 1 ) ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			On the floor until he stands over it, when he takes	*/
/*			it back												*/
/*==============================================================*/
static void mask_mv1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	if( w->pl_stand_flag == 0 && w->jump_flag == 0 && w->routine_0 == 1 && w->routine_1 == 0 ){
		if( w->routine_2 == 0 || w->routine_2 == 2 ){
			d = w->xyz.x.w.h - ew->xyz.x.w.h < 0 ? ew->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - ew->xyz.x.w.h ;
			if( ( Sint16 )d + 24 < 48 ){
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
				PL08_LW( w )->mask_flag = 1 ;
				CpSnd_cm_vo_Req( w, 55 ) ;
				efct08_die( ew ) ;
				return ;
			}
		}
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The knocked off mask's picture no					*/
/*==============================================================*/
static void mask_char_set2( PLAYER_WORK *ew, Uint16 no )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, no ) ;
}

/****************************************************************/
/*			His claw set up, its work returned					*/
/****************************************************************/
PLAYER_WORK *efct08_nail_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct08_nail_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			The claw knocked off him, its work returned			*/
/*==============================================================*/
static PLAYER_WORK *nail_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = nail_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, turned as he is, behind	*/
/*			him and his mask									*/
/*==============================================================*/
static void efct08_nail_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct08_nail_int,
		efct08_nail_mov,
		efct08_die,
		efct08_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 2 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->disp_ang = w->disp_ang ;
	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, place, way and colours	*/
/*			taken, and the hits it takes before it can fall		*/
/*==============================================================*/
static void efct08_nail_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 2 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->dir = 8 ;
	efct08_nail_mov( ew ) ;
}

/*==============================================================*/
/*			On him while he has it: each hit he takes may knock	*/
/*			it off once it has taken enough						*/
/*==============================================================*/
static void efct08_nail_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->in_screen = 0 ;
	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( PL08_LW( w )->claw_flag != 0 ){
		if( PL08_LW( w )->claw_hit_flag ){
			PL08_LW( w )->claw_hit_flag = 0 ;
			if( ew->dir == 0 ) nail_remove_ck( ew ) ;
			else ew->dir -- ;
		}
		ew->in_screen = w->in_screen ;
		ew->col.r = w->col.r ;
		ew->col.g = w->col.g ;
		ew->col.b = w->col.b ;
	}
	nail_char_set( ew, w ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz.x.w.h = w->xyz.x.w.h + w->pl_yure_x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

/*==============================================================*/
/*			The claw's picture for his frame's picture			*/
/*==============================================================*/
static void nail_char_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Sint32 *tbl ;
	Uint16 no ;
	Uint16 pic ;
	Sint32 *p ;

	tbl = ( Sint32 * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( tbl[4] + w->table_bin->bin_tbl ) ;
	tbl = ( Sint32 * )( tbl[0] + w->table_bin->bin_tbl ) ;
	no = w->code_ptr->free_no << 8 ;
	no += w->code_ptr->efct_no ;
	p = ( Sint32 * )ew->table_bin->bin_hit ;
	p = ( Sint32 * )( p[8] + w->table_bin->bin_hit ) ;
	p = ( Sint32 * )( p[1] + ew->table_bin->bin_hit ) ;
	pic = ( ( Sint16 * )p )[no * 2] ;
	ef_char_set( ew, tbl, pic ) ;
}

/*==============================================================*/
/*			A hit on the claw: one time in four it is knocked	*/
/*			off, and his boxes are the clawless ones			*/
/*==============================================================*/
static void nail_remove_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;
	Sint32 *box ;

	if( ( Rnd() & 3 ) == 0 ){
		ew->dir = 8 ;
		CpSnd_pl_vo_Req( w, 2 ) ;
		CpSnd_pl_vo_Req( w, 45 ) ;
		w->blade_use = 0 ;
		nail_set( w ) ;
		box = ( Sint32 * )w->table_bin->bin_hit ;
		box = ( Sint32 * )( box[8] + w->table_bin->bin_hit ) ;
		box = ( Sint32 * )( box[0] + w->table_bin->bin_hit ) ;
		w->head_tbl_ptr = ( void * )( box[0] + w->table_bin->bin_hit ) ;
		w->body_tbl_ptr = ( void * )( box[1] + w->table_bin->bin_hit ) ;
		w->foot_tbl_ptr = ( void * )( box[2] + w->table_bin->bin_hit ) ;
		w->oshi_tbl_ptr = ( void * )( box[3] + w->table_bin->bin_hit ) ;
		w->atck_tbl_ptr = ( void * )( box[4] + w->table_bin->bin_hit ) ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, turned as he is, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void nail_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		nail_int,
		nail_mov,
		efct08_die,
		efct08_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 2 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: off his hand and thrown up,			*/
/*			towards x 0											*/
/*==============================================================*/
static void nail_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;
	Float ofs ;

	ew->routine_0 ++ ;
	PL08_LW( w )->claw_flag = 0 ;
	w->blade_use = 0 ;
	ew->table_bin = w->table_bin ;
	nail_char_set2( ew, 2 ) ;
	ew->xyz = w->xyz ;
	ofs = 10.0f ;
	if( ew->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * ofs ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * ofs ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 85.0f ) ;
	ew->rate_x = 0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x40000 ;
	ew->rate_gy = -0x2000 ;
	if( w->xyz.x.w.h > 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	nail_mov( ew ) ;
}

/*==============================================================*/
/*			Its fall or its wait on the floor; shown as he is,	*/
/*			unless his elem_disp is 5								*/
/*==============================================================*/
static void nail_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		nail_mv0,
		nail_mv1
	} ;
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
	ew->in_screen = w->in_screen ;
	if( w->elem_disp == 5 ) ew->in_screen = 0 ;
}

/*==============================================================*/
/*			Falling to the floor, where it lies					*/
/*==============================================================*/
static void nail_mv0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;

	pl_rate_add( ew ) ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		nail_char_set2( ew, 3 ) ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			On the floor until he stands over it, when he takes	*/
/*			it back with his own boxes							*/
/*==============================================================*/
static void nail_mv1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 *box ;
	int d ;

	if( w->pl_stand_flag == 0 && w->jump_flag == 0 && w->routine_0 == 1 && w->routine_1 == 0 ){
		if( w->routine_2 == 0 || w->routine_2 == 2 ){
			d = w->xyz.x.w.h - ew->xyz.x.w.h < 0 ? ew->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - ew->xyz.x.w.h ;
			if( ( Sint16 )d + 24 < 48 ){
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
				PL08_LW( w )->claw_flag = 1 ;
				w->blade_use = 1 ;
				CpSnd_pl_vo_Req( w, 15 ) ;
				CpSnd_pl_vo_Req( w, 45 ) ;
				efct08_die( ew ) ;
				box = ( Sint32 * )w->table_bin->bin_hit ;
				box = ( Sint32 * )( box[2] + w->table_bin->bin_hit ) ;
				w->head_tbl_ptr = ( void * )( box[0] + w->table_bin->bin_hit ) ;
				w->body_tbl_ptr = ( void * )( box[1] + w->table_bin->bin_hit ) ;
				w->foot_tbl_ptr = ( void * )( box[2] + w->table_bin->bin_hit ) ;
				w->oshi_tbl_ptr = ( void * )( box[3] + w->table_bin->bin_hit ) ;
				w->atck_tbl_ptr = ( void * )( box[4] + w->table_bin->bin_hit ) ;
				return ;
			}
		}
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The knocked off claw's picture no					*/
/*==============================================================*/
static void nail_char_set2( PLAYER_WORK *ew, Uint16 no )
{
	PLAYER_WORK *w = ew->master_add ;
	int d ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, no ) ;
}

/* God Rugal's effects: works drawn from his pictures, each kind by its own steps (0 to 6), and one
   at the screen's middle above his floor (7). */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "effect.h"
#include "se_req.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void free_set2( PLAYER_WORK *w, Uint8 type ) ;
static void pls2e_fr4_move( PLAYER_WORK *ew ) ;
static void pls2e_fr4_int( PLAYER_WORK *ew ) ;
static void pls2e_fr4_mov( PLAYER_WORK *ew ) ;
static void pls2e_move( PLAYER_WORK *ew ) ;
static void pls2e_move00( PLAYER_WORK *ew ) ;
static void pls2e_move01( PLAYER_WORK *ew ) ;
static void pls2e_move02( PLAYER_WORK *ew ) ;
static void pls2e_move03( PLAYER_WORK *ew ) ;
static void pls2e_move04( PLAYER_WORK *ew ) ;
static void pls2e_move05( PLAYER_WORK *ew ) ;
static void pls2e_move06( PLAYER_WORK *ew ) ;
static void pls2e_int( PLAYER_WORK *ew ) ;
static void pls2e_mov( PLAYER_WORK *ew ) ;
static void pls2e_mov00( PLAYER_WORK *ew ) ;
static void pls2e_mov01( PLAYER_WORK *ew ) ;
static void pls2e_int1( PLAYER_WORK *ew ) ;
static void pls2e_mov1( PLAYER_WORK *ew ) ;
static void pls2e_mov10( PLAYER_WORK *ew ) ;
static void pls2e_mov11( PLAYER_WORK *ew ) ;
static void pls2e_int2( PLAYER_WORK *ew ) ;
static void pls2e_mov2( PLAYER_WORK *ew ) ;
static void pls2e_mov20( PLAYER_WORK *ew ) ;
static void pls2e_mov21( PLAYER_WORK *ew ) ;
static void pls2e_mov22( PLAYER_WORK *ew ) ;
static void pls2e_int3( PLAYER_WORK *ew ) ;
static void pls2e_mov3( PLAYER_WORK *ew ) ;
static void pls2e_mov30( PLAYER_WORK *ew ) ;
static void pls2e_mov31( PLAYER_WORK *ew ) ;
static void pls2e_mov32( PLAYER_WORK *ew ) ;
static void pls2e_int4( PLAYER_WORK *ew ) ;
static void pls2e_mov4( PLAYER_WORK *ew ) ;
static void pls2e_mov40( PLAYER_WORK *ew ) ;
static void pls2e_int5( PLAYER_WORK *ew ) ;
static void pls2e_mov5( PLAYER_WORK *ew ) ;
static void pls2e_mov50( PLAYER_WORK *ew ) ;
static void pls2e_int6( PLAYER_WORK *ew ) ;
static void pls2e_mov6( PLAYER_WORK *ew ) ;
static void pls2e_mov60( PLAYER_WORK *ew ) ;
static void pls2e_die( PLAYER_WORK *ew ) ;
static void pls2e_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind no						*/
/****************************************************************/
void pls2e_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set2( w, 0 ) ;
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
	case 6 :
		free_set( w, 6 ) ;
		break ;
	}
}

/* a work of kind type, run once at once */
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls2e_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = type ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->obj_prio = 2 ;
	}
	pls2e_move( ew ) ;
}

/* kind 7's work, in list 2 */
static void free_set2( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls2e_fr4_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Kind 7: picture 0 at the screen's middle, 81 above	*/
/*			his floor, in his colours, one below him in the		*/
/*			draw order											*/
/*==============================================================*/
static void pls2e_fr4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_fr4_int,
		pls2e_fr4_mov,
		pls2e_die,
		pls2e_ers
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
	ew->xyz.x.w.h = scroll_work.center_x.w.h ;
	ew->xyz.y.w.h = scroll_work.shake_y / 2 + w->land_pos + 81 ;
	tbl[ew->routine_0]( ew ) ;
}

static void pls2e_fr4_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->chr_dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 0 ) ;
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
}

/* 10 frames, then till Sys->akebono_timer is 0 */
static void pls2e_fr4_mov( PLAYER_WORK *ew )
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
/*			Kinds 0 to 6: gone with his work, at his size and	*/
/*			see-through as he is (the test for kinds 5 and 6	*/
/*			always passes); their steps wait while the			*/
/*			opponent's pl_special_req is set						*/
/*==============================================================*/
static void pls2e_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_move00,
		pls2e_move01,
		pls2e_move02,
		pls2e_move03,
		pls2e_move04,
		pls2e_move05,
		pls2e_move06
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	if( ew->type != 5 || ew->type != 6 ){
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = w->col.a ;
	}
	if( em->pl_special_req == 0 ) tbl[ew->type]( ew ) ;
}

static void pls2e_move00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_int,
		pls2e_mov,
		pls2e_die,
		pls2e_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls2e_move01( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_int1,
		pls2e_mov1,
		pls2e_die,
		pls2e_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls2e_move02( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_int2,
		pls2e_mov2,
		pls2e_die,
		pls2e_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls2e_move03( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_int3,
		pls2e_mov3,
		pls2e_die,
		pls2e_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls2e_move04( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_int4,
		pls2e_mov4,
		pls2e_die,
		pls2e_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls2e_move05( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_int5,
		pls2e_mov5,
		pls2e_die,
		pls2e_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls2e_move06( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_int6,
		pls2e_mov6,
		pls2e_die,
		pls2e_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 11, 96 to his side and facing him,	*/
/*			till he leaves his move's first part or it is below	*/
/*			his floor or its animation ends, then till it		*/
/*			leaves the screen									*/
/*==============================================================*/
static void pls2e_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 96.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 96.0f ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->chr_dir = ( ew->chr_dir + 1 ) & 1 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 11 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

/* its steps, but not while Sys->wait_appear_flag is set */
static void pls2e_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_mov00,
		pls2e_mov01
	} ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

static void pls2e_mov00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else {
		if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->land_pos ) ew->routine_1 ++ ;
		if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
	}
	ef_char_move( ew ) ;
}

static void pls2e_mov01( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1: picture 12, 32 to his side and facing him,	*/
/*			for 30 frames or till it leaves the screen			*/
/*==============================================================*/
static void pls2e_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 32.0f ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->chr_dir = ( ew->chr_dir + 1 ) & 1 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 12 ) ;
	ew->obj_prio = 5 ;
	ew->rate_x = 30 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls2e_mov1( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_mov10,
		pls2e_mov11
	} ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

static void pls2e_mov10( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else {
		ew->rate_x -- ;
		if( ew->rate_x == 0 ) ew->routine_0 ++ ;
	}
	ef_char_move( ew ) ;
}

static void pls2e_mov11( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 2: picture 13 or 17 at random, 32 ahead of		*/
/*			him; picture 14 once 176 frames are up while he is	*/
/*			in his move's first part, then 15, sliding on till	*/
/*			it leaves the screen								*/
/*==============================================================*/
static void pls2e_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( Rnd() & 1 ) ef_char_set( ew, tbl, 13 ) ;
	else ef_char_set( ew, tbl, 17 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 32.0f ) ;
	ew->timer0 = 176 ;
	ew->obj_prio = 3 ;
}

static void pls2e_mov2( register PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_mov20,
		pls2e_mov21,
		pls2e_mov22
	} ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

static void pls2e_mov20( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_1 ++ ;
	else {
		ew->timer0 -- ;
		if( ew->timer0 == 0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, 14 ) ;
		}
	}
	ef_char_move( ew ) ;
}

static void pls2e_mov21( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 15 ) ;
	}
	ef_char_move( ew ) ;
}

static void pls2e_mov22( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else {
		if( ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 3.0f ) ;
		else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 3.0f ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 3: as kind 2 from picture 47, then 16 and 15,	*/
/*			with his sound 39 at its frames' mark				*/
/*==============================================================*/
static void pls2e_int3( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 47 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 32.0f ) ;
	ew->timer0 = 176 ;
	ew->obj_prio = 3 ;
}

static void pls2e_mov3( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_mov30,
		pls2e_mov31,
		pls2e_mov32
	} ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

static void pls2e_mov30( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_1 ++ ;
	else {
		ew->timer0 -- ;
		if( ew->timer0 == 0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, 16 ) ;
		}
	}
	ef_char_move( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, 39 ) ;
	}
}

static void pls2e_mov31( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 15 ) ;
	}
	ef_char_move( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, 39 ) ;
	}
}

static void pls2e_mov32( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else {
		if( ew->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 3.0f ) ;
		else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 3.0f ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 4: picture 44 at his place, till he leaves his	*/
/*			move's first part or his cg_prm is 1				*/
/*==============================================================*/
static void pls2e_int4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 44 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls2e_mov4( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_mov40
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void pls2e_mov40( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	if( screen_lr_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || w->cg_prm == 1 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 5: picture 45 at his place, see-through, till	*/
/*			he leaves his move's first part or its animation	*/
/*			ends; less solid at its frames' mark 1 and left		*/
/*			behind at mark 2									*/
/*==============================================================*/
static void pls2e_int5( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.75f ;
	ew->draw_type |= OBJ_TRNSL ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 45 ) ;
	ew->obj_prio = 6 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls2e_mov5( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_mov50
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void pls2e_mov50( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
	ew->col.a = ew->cg_type == 1 ? 0.5f : 0.75f ;
	if( ew->cg_type != 2 ) ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			Kind 6: picture 46 at his place, half see-through,	*/
/*			till he leaves his move's first part or its			*/
/*			animation ends										*/
/*==============================================================*/
static void pls2e_int6( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.5f ;
	ew->draw_type |= OBJ_TRNSL ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 46 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls2e_mov6( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2e_mov60
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void pls2e_mov60( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	if( screen_lr_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls2e_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls2e_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

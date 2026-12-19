/* Mamahaha, Nakoruru's hawk: a work that follows her about and does what her moves ask of it, by
   act: flies at the opponent, dives, carries her, perches on her arm and waits by her.  It keeps
   the strength of the move that sent it in its pl_color byte, which picks its speeds and times. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "pl1e_def.h"

static void pet1e_move( PLAYER_WORK *ew ) ;
static void pet1e_int( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mov( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv00_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv00_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv01_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv01_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv02_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv02_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv03_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv03_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv03_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv04( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv04_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv04_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv04_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv05( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv05_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv05_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv05_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv06( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv06_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv06_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv06_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv07( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv08( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv09( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv0a( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv0b( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0b_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0b_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv0c( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0c_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0c_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0c_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0c_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_die( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_ers( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_ere_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_amube_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_etwo_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_tukamaru_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_eye_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_iru_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_siri_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_win_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_win2_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_lose_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_app_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_foot_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_char_set( PLAYER_WORK *ew, Sint8 no ) ;
static void pet1e_char_set2( PLAYER_WORK *ew, Sint8 no ) ;
static void action_set( PLAYER_WORK *ew, Sint8 no ) ;
static int basho_ck( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 no ) ;
static int basho_ck2( PLAYER_WORK *ew, Sint16 x, Sint16 y ) ;
static int basho_ck3( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void prio_sub( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 front ) ;
static void pet1e_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w, XYZ *pos, int no ) ;
static int pet1e_hit_stop_ck( PLAYER_WORK *ew ) ;
static int pet1e_hit_ck( PLAYER_WORK *ew ) ;

/* the places about her it flies to, by the step that asks: x and y from her feet */
static Sint16 hawk_pos_tbl[10] = { 8, 58, -4, 31, 0, 144, 8, 68, 3, 60 } ;

/****************************************************************/
/*			Mamahaha set up to follow her						*/
/****************************************************************/
void pet1e_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pet1e_move ;
		ew->master_add = w ;
		w->ef_w = ew ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = -1 ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = w->prio_level + 1 ;
		ew->draw_type = w->draw_type ;
		ew->col = w->col ;
		ew->scale = w->scale ;
	}
}

/*==============================================================*/
/*			Each frame, drawn as she is; still while the		*/
/*			opponent's hit stops him							*/
/*==============================================================*/
static void pet1e_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		pet1e_int,
		pet1e_mov,
		pet1e_die,
		pet1e_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew, w ) ;
}

/*==============================================================*/
/*			The first step: her data, its picture, and its		*/
/*			place over her head									*/
/*==============================================================*/
static void pet1e_int( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	pet1e_char_set2( ew, 3 ) ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( 128.0f * ew->scale.y ) ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	PL1E_LW( w )->idle_timer = 0 ;
	pet1e_mov( ew, w ) ;
}

/*==============================================================*/
/*			Its act; gone once her work is another fighter's,	*/
/*			still while a super stops the screen				*/
/*==============================================================*/
static void pet1e_mov( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		pet1e_mv00,
		pet1e_mv01,
		pet1e_mv02,
		pet1e_mv03,
		pet1e_mv04,
		pet1e_mv05,
		pet1e_mv06,
		pet1e_mv07,
		pet1e_mv08,
		pet1e_mv09,
		pet1e_mv0a,
		pet1e_mv0b,
		pet1e_mv0c
	} ;

	if( ew->pl_type != w->pl_type ){
		ew->in_screen = 0 ;
		pet1e_ers( ew, w ) ;
		return ;
	}
	if( ew->routine_1 != 6 && special_req_ck() == 1 ) return ;
	ew->in_screen = w->in_screen ;
	if( w->elem_disp == 5 ) ew->in_screen = 0 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->obj_prio = w->obj_prio ;
	tbl[ew->routine_1]( ew, w ) ;
}

/*==============================================================*/
/*			0: by her, waiting for what her moves ask			*/
/*==============================================================*/
static void pet1e_mv00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv00_00,
		mv00_01
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv00_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	PL1E_LW( w )->hawk_flag = 1 ;
	PL1E_LW( w )->hawk_act_no = 0 ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 1 ) ;
	mv00_01( ew, w ) ;
}

static void mv00_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;
	int dx ;

	ew->chr_dir = w->chr_dir ;
	if( w->routine_1 == 4 && w->win_pause_no == 3 ) ew->chr_dir = w->chr_dir ^ 1 ;
	ef_char_move( ew ) ;
	if( pet1e_app_ck( ew, w ) ) return ;
	if( pet1e_win_ck( ew, w ) ) return ;
	if( pet1e_win2_ck( ew, w ) ) return ;
	if( pet1e_lose_ck( ew, w ) ) return ;
	if( pet1e_ere_ck( ew, w ) ) return ;
	if( pet1e_amube_ck( ew, w ) ) return ;
	if( pet1e_etwo_ck( ew, w ) ) return ;
	if( pet1e_tukamaru_ck( ew, w ) ) return ;
	if( pet1e_iru_ck( ew, w ) ) return ;
	if( pet1e_siri_ck( ew, w ) ) return ;
	if( pet1e_foot_ck( ew, w ) ) return ;
	if( basho_ck( ew, w, 4 ) == 0 ){
		pet1e_pos_set( ew, w, &pos, 4 ) ;
		ew->dir = pl1e_get_dir( &ew->xyz, &pos ) ;
		pl1e_rate_sub( ew, 120 ) ;
	}
	dx = ew->xyz.x.w.h - w->xyz.x.w.h ;
	if( dx > ( Sint16 )( ew->scale.x * 96.0f ) || dx < ( Sint16 )-( ew->scale.x * 96.0f ) ){
		action_set( ew, 2 ) ;
		PL1E_LW( w )->hawk_flag = 0 ;
	}
}

/*==============================================================*/
/*			1: flown at the opponent							*/
/*==============================================================*/
static void pet1e_mv01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv01_00,
		mv01_01
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv01_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 2] = {	/* x and y, by the strength */
		-0x40000, -0x40000,
		-0x50000, -0x38000,
		-0x60000, -0x30000
	} ;
	PLAYER_WORK *sw ;

	ew->routine_2 ++ ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 11 ) ;
	sw = pshl1e_set( ew, 0, 0 ) ;
	ew->ef_w = sw ;
	CpSnd_pl_vo_Req( w, 41 ) ;
	pl_rate_clr( ew ) ;
	ew->rate_x = spd_tbl[ew->pl_color * 2] ;
	ew->rate_y = spd_tbl[ew->pl_color * 2 + 1] ;
	if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	mv01_01( ew, w ) ;
}

static void mv01_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( pet1e_hit_stop_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( w->land_pos >= ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->land_pos ;
		action_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			2: back to her										*/
/*==============================================================*/
static void pet1e_mv02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv02_00,
		mv02_01
	} ;

	if( pet1e_ere_ck( ew, w ) == 0 ) tbl[ew->routine_2]( ew, w ) ;
}

static void mv02_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	PL1E_LW( w )->hawk_turn_flag = 0 ;
	mv02_01( ew, w ) ;
}

static void mv02_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;
	int dx ;

	ef_char_move( ew ) ;
	pet1e_pos_set( ew, w, &pos, 4 ) ;
	ew->dir = pl1e_get_dir( &ew->xyz, &pos ) ;
	if( PL1E_LW( w )->hawk_turn_flag == 0 ) pl1e_rate_sub( ew, 120 ) ;
	else pl1e_rate_sub( ew, 300 ) ;
	if( PL1E_LW( w )->hawk_turn_flag == 0 ){
		dx = ew->xyz.x.w.h - w->xyz.x.w.h ;
		if( dx > ( Sint16 )( ew->scale.x * 80.0f ) || dx < ( Sint16 )-( ew->scale.x * 80.0f ) ){
			PL1E_LW( w )->hawk_turn_flag = 1 ;
			pet1e_char_set( ew, 6 ) ;
			if( ew->dir - 16 > 0 ) ew->chr_dir = 0 ;
			else ew->chr_dir = 1 ;
		}
	}
	if( basho_ck( ew, w, 4 ) ) action_set( ew, 0 ) ;
}

/*==============================================================*/
/*			3: flown up at the opponent, then round him,		*/
/*			shooting											*/
/*==============================================================*/
static void pet1e_mv03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv03_00,
		mv03_01,
		mv03_02
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv03_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {	/* x's speed and its change, y's, by the strength */
		-0x90000, 0x2000, -0x50000, 0x2000,
		-0x90000, 0x2000, -0x50000, 0x2000,
		-0x90000, 0x2000, -0x50000, 0x2000
	} ;
	PLAYER_WORK *sw ;

	ew->routine_2 ++ ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 9 ) ;
	ew->rate_x = spd_tbl[ew->pl_color * 4] ;
	ew->rate_gx = spd_tbl[ew->pl_color * 4 + 1] ;
	ew->rate_y = spd_tbl[ew->pl_color * 4 + 2] ;
	ew->rate_gy = spd_tbl[ew->pl_color * 4 + 3] ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->type0 = ew->pl_color ;
	sw = pshl1e_set( ew, 1, 0 ) ;
	ew->ef_w = sw ;
	CpSnd_wk_vo_Req( ew, 42 ) ;
	CpSnd_wk_vo_Req( ew, 43 ) ;
	mv03_01( ew, w ) ;
}

static void mv03_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Uint8 time_tbl[3] = { 40, 60, 80 } ;	/* the frames round him, by the strength */

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( pet1e_hit_ck( ew ) == 1 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 10 ) ;
		pl_rate_clr( ew ) ;
		if( !ew->chr_dir ) ew->dir = 4 ;
		else ew->dir = 28 ;
		ew->timer0 = time_tbl[ew->pl_color] ;
		ew->timer1 = 20 ;
		PL1E_LW( w )->shot_timer = 20 ;
		return ;
	}
	if( pet1e_hit_ck( ew ) == -1 ) action_set( ew, 2 ) ;
	if( ew->rate_y >= 0 ) action_set( ew, 2 ) ;
}

static void mv03_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *sw ;
	Sint8 dir = 0 ;
	Sint8 d ;
	XYZ pos ;

	ef_char_move( ew ) ;
	if( ew->timer1 -- == 0 ){
		ew->timer1 = 1 ;
		pos = em->xyz ;
		pos.y.w.h += ( Sint16 )( 64.0f * ew->scale.y ) ;
		ew->dir = pl1e_get_dir( &ew->xyz, &pos ) ;
		d = ( dir - ew->dir ) & 31 ;
		if( d - 16 < 0 ) ew->dir ++ ;
		else ew->dir -- ;
	}
	pl1e_rate_sub( ew, 120 ) ;
	if( pet1e_hit_ck( ew ) ){
		ew->timer1 = 20 ;
		PL1E_LW( w )->shot_timer = 20 ;
		if( !ew->chr_dir ) ew->dir = 4 ;
		else ew->dir = 28 ;
	}
	switch( PL1E_LW( w )->shot_timer ){
	case 0 :
		break ;
	case 1 :
		if( ew->type0 ){
			if( em->damage_new < 0 ){
				action_set( ew, 2 ) ;
				return ;
			}
			ew->type0 -- ;
			sw = pshl1e_set( ew, 1, 1 ) ;
	ew->ef_w = sw ;
			CpSnd_wk_vo_Req( ew, 43 ) ;
		}
	default :
		PL1E_LW( w )->shot_timer -- ;
	}
	if( ew->timer0 -- == 0 ) action_set( ew, 2 ) ;
}

/*==============================================================*/
/*			4: flown up over her and held there while she		*/
/*			stands												*/
/*==============================================================*/
static void pet1e_mv04( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv04_00,
		mv04_01,
		mv04_02
	} ;

	if( w->routine_0 != 1 || w->routine_1 != 0 ) action_set( ew, 2 ) ;
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv04_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	prio_sub( ew, w, 0 ) ;
	ew->chr_dir = w->chr_dir ;
	mv04_01( ew, w ) ;
}

static void mv04_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	pos = w->xyz ;
	if( !basho_ck2( ew, pos.x.w.h + hawk_pos_tbl[4] * ew->scale.x, w->land_pos + hawk_pos_tbl[5] * ew->scale.x ) ){
		pet1e_pos_set( ew, w, &pos, 4 ) ;
		pos.y.w.h = w->land_pos + ( Sint16 )( hawk_pos_tbl[5] * ew->scale.y ) ;
		ew->dir = pl1e_get_dir( &ew->xyz, &pos ) ;
		pl1e_rate_sub( ew, 380 ) ;
	}
	if( PL1E_LW( w )->ride_flag ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 7 ) ;
	}
}

static void mv04_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	ew->chr_dir = w->pl_chr_dir ;
	if( pet1e_eye_ck( ew, w ) ) return ;
	if( PL1E_LW( w )->ride_flag == 0 ){
		prio_sub( ew, w, 1 ) ;
		action_set( ew, 2 ) ;
		return ;
	}
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 88.0f * ew->scale.y ) ;
}

/*==============================================================*/
/*			5: a dive down to the floor and along it			*/
/*==============================================================*/
static void pet1e_mv05( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv05_00,
		mv05_01,
		mv05_02
	} ;

	if( w->routine_0 != 1 || w->routine_1 != 0 ) action_set( ew, 2 ) ;
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv05_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	prio_sub( ew, w, 0 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->pl_color = w->atck_level ;
	ew->rate_x = 0xc0000 ;
	ew->rate_gx = -0x20000 ;
	ew->rate_y = -0x48000 ;
	ew->rate_gy = 0 ;
	ew->rate_y = -( ( ( ew->xyz.y.w.h - ( Sint16 )( w->land_pos + 64.0f * ew->scale.y ) ) / 10 ) << 16 ) ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	mv05_01( ew, w ) ;
}

static void mv05_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { -0x60000, -0x60000, -0x60000 } ;	/* along the floor, by the strength */
	static Sint16 time_tbl[3] = { 23, 24, 25 } ;	/* and for how long */
	PLAYER_WORK *sw ;

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( ew->xyz.y.w.h <= w->land_pos + 64.0f * ew->scale.y ){
		ew->xyz.y.w.h = w->land_pos + ( Sint16 )( 48.0f * ew->scale.y ) ;
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 15 ) ;
		pl_rate_clr( w ) ;
		ew->rate_x = spd_tbl[ew->pl_color] ;
		if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
		ew->timer0 = time_tbl[ew->pl_color] ;
		sw = pshl1e_set( ew, 2, 0 ) ;
	ew->ef_w = sw ;
		CpSnd_wk_vo_Req( ew, 41 ) ;
		ew->utimer = 0 ;
	}
}

static void mv05_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( pet1e_hit_stop_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->utimer != 0 ){
		ew->utimer -- ;
		return ;
	}
	pl_rate_add_x( ew ) ;
	if( ew->timer0 -- == 0 ){
		pl_rate_clr( ew ) ;
		prio_sub( ew, w, 1 ) ;
		action_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			6: flown up off the screen while her prayer lasts	*/
/*==============================================================*/
static void pet1e_mv06( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv06_00,
		mv06_01,
		mv06_02
	} ;

	if( w->routine_0 != 1 || w->routine_1 != 0 ){
		action_set( ew, 2 ) ;
		ew->in_screen = 1 ;
		return ;
	}
	tbl[ew->routine_2]( ew, w ) ;
}

static void mv06_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 3 ) ;
	pl_rate_clr( ew ) ;
	ew->rate_y = 0x60000 ;
	mv06_01( ew, w ) ;
}

static void mv06_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	pl_rate_add_y( ew ) ;
	if( w->land_pos + 192.0f * ew->scale.y <= ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->land_pos + ( Sint16 )( 208.0f * ew->scale.y ) ;
		ew->routine_2 ++ ;
		ew->in_screen = 0 ;
	}
}

static void mv06_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( PL1E_LW( w )->pray_timer == 0 ){
		action_set( ew, 2 ) ;
		ew->in_screen = 1 ;
	}
}

/*==============================================================*/
/*			7: to her hand, for her to hold on to				*/
/*==============================================================*/
static void pet1e_mv07( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv07_00,
		mv07_01,
		mv07_02,
		mv07_03
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv07_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 0 ) ;
	mv07_01( ew, w ) ;
}

static void mv07_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	pet1e_pos_set( ew, w, &pos, 0 ) ;
	ew->dir = pl1e_get_dir( &ew->xyz, &pos ) ;
	pl1e_rate_sub( ew, 100 ) ;
	if( basho_ck( ew, w, 0 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

static void mv07_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 14 ) ;
	}
}

static void mv07_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			8: to her other hand								*/
/*==============================================================*/
static void pet1e_mv08( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv08_00,
		mv08_01,
		mv08_02,
		mv08_03
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv08_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 1 ) ;
	mv08_01( ew, w ) ;
}

static void mv08_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	pet1e_pos_set( ew, w, &pos, 2 ) ;
	ew->dir = pl1e_get_dir( &ew->xyz, &pos ) ;
	pl1e_rate_sub( ew, 100 ) ;
	if( basho_ck( ew, w, 2 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

static void mv08_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 13 ) ;
	}
}

static void mv08_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			9: held by her, from the start of her move			*/
/*==============================================================*/
static void pet1e_mv09( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *pet1e_mv09_jmp[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv09_00,
		mv09_01,
		mv09_02
	} ;

	pet1e_mv09_jmp[ew->routine_2]( ew, w ) ;
}

static void mv09_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ew->routine_2 ++ ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 14 ) ;
	prio_sub( ew, w, 1 ) ;
	pet1e_pos_set( ew, w, &pos, 6 ) ;
	ew->xyz = pos ;
	mv09_01( ew, w ) ;
}

static void mv09_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		ef_char_move( ew ) ;
		if( !w->cg_type == 1 ){
			ew->routine_2 ++ ;
			pet1e_char_set( ew, 16 ) ;
		}
	}
}

static void mv09_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( w->cg_type == 2 ) action_set( ew, 2 ) ;
}

/*==============================================================*/
/*			10: perched on her arm while she stands idle		*/
/*==============================================================*/
static void pet1e_mv0a( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv0a_00,
		mv0a_01,
		mv0a_02,
		mv0a_03
	} ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 0 || w->pl_stand_flag ){
		PL1E_LW( w )->idle_timer = 0 ;
		action_set( ew, 2 ) ;
	}
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv0a_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 1 ) ;
	mv0a_01( ew, w ) ;
}

static void mv0a_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	pet1e_pos_set( ew, w, &pos, 8 ) ;
	ew->dir = pl1e_get_dir( &ew->xyz, &pos ) ;
	pl1e_rate_sub( ew, 80 ) ;
	if( basho_ck( ew, w, 8 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

/* its place on her arm by her idle frame, x and y */
static Sint8 hawk_arm_tbl[7 * 2] = {
	3, 60, 3, 62, 3, 63, 3, 64, 3, 63, 3, 61, 3, 60
} ;

static void mv0a_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2] * ew->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2] * ew->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2 + 1] * ew->scale.y ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 8 ) ;
	}
}

static void mv0a_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Uint8 rnd_tbl[32] = {	/* the next picture at random: mostly the same, now and then another */
		1, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
		3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	} ;
	Uint8 i ;

	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h += ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2] * ew->scale.x ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2] * ew->scale.x ) ;
	ew->xyz.y.w.h += ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2 + 1] * ew->scale.y ) ;
	if( ew->cg_end_flag < 0 ){
		i = Rnd() & 31 ;
		switch( rnd_tbl[i] ){
		case 0 :
			pet1e_char_set2( ew, 8 ) ;
			break ;
		case 1 :
			pet1e_char_set2( ew, 17 ) ;
			break ;
		case 2 :
			pet1e_char_set2( ew, 14 ) ;
			break ;
		case 3 :
			pet1e_char_set2( ew, 18 ) ;
			break ;
		}
	}
}

/*==============================================================*/
/*			11: flown at the opponent from her super combo 9	*/
/*==============================================================*/
static void pet1e_mv0b( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv0b_00,
		mv0b_01
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv0b_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 2] = {	/* x and y, by the strength */
		-0x90000, -0x50000,
		-0x90000, -0x50000,
		-0x90000, -0x50000
	} ;
	PLAYER_WORK *sw ;

	ew->routine_2 ++ ;
	ew->utimer = 0 ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 11 ) ;
	sw = pshl1e_set( ew, 4, 0 ) ;
	ew->ef_w = sw ;
	CpSnd_pl_vo_Req( w, 41 ) ;
	pl_rate_clr( ew ) ;
	ew->rate_x = spd_tbl[ew->pl_color * 2] ;
	ew->rate_y = spd_tbl[ew->pl_color * 2 + 1] ;
	if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	mv0b_01( ew, w ) ;
}

static void mv0b_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( pet1e_hit_stop_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->utimer != 0 ){
		ew->utimer -- ;
		return ;
	}
	pl_rate_add( ew ) ;
	if( w->land_pos >= ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->land_pos ;
		ew->ef_w = 0 ;
		action_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			12: to the effect of her third win pose				*/
/*==============================================================*/
static void pet1e_mv0c( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv0c_00,
		mv0c_01,
		mv0c_02,
		mv0c_03
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv0c_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 1 ) ;
	mv0c_01( ew, w ) ;
}

static void mv0c_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *ef = PL1E_LW( w )->win_ef_w ;
	XYZ pos ;
	int ck ;

	ef_char_move( ew ) ;
	pos = ef->xyz ;
	if( ef->chr_dir == 0 ) pos.x.w.h += ( Sint16 )( 6.0f * ef->scale.x ) ;
	else pos.x.w.h -= ( Sint16 )( 6.0f * ef->scale.x ) ;
	pos.y.w.h += ( Sint16 )( 52.0f * ef->scale.y ) ;
	ew->dir = pl1e_get_dir( &ew->xyz, &pos ) ;
	pl1e_rate_sub( ew, 200 ) ;
	ck = basho_ck3( ew, w ) ;
	if( ck == 0 ) ew->chr_dir = w->chr_dir ^ 1 ;
	else {
		ew->chr_dir = w->chr_dir ;
		if( ck == 1 ){
			ew->routine_2 ++ ;
			pet1e_char_set( ew, 12 ) ;
		}
	}
}

static void mv0c_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set2( ew, 14 ) ;
	}
}

static void mv0c_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pet1e_die( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
	pet1e_ers( ew, w ) ;
}

static void pet1e_ers( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			What her moves ask of it, each to its act: 1 if		*/
/*			asked												*/
/*==============================================================*/
static int pet1e_ere_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 9 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 11 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_amube_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 1 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 1 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_etwo_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 2 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 3 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_tukamaru_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 3 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 4 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_eye_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 1 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 1 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_iru_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 4 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 5 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_siri_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 5 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 6 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_win_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 6 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 7 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_win2_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PL1E_LOCAL *lw = PL1E_LW( w ) ;

	if( lw->hawk_act_no == 10 && lw->win_ef_w && lw->win_ef_step == 2 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 12 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_lose_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 5 ){
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 8 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_app_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 7 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 9 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_foot_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 0 && !w->pl_stand_flag ){
		if( PL1E_LW( w )->idle_timer ++ > 300 ) PL1E_LW( w )->hawk_act_no = 8 ;
	}
	else PL1E_LW( w )->idle_timer = 0 ;
	if( PL1E_LW( w )->hawk_act_no == 8 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		PL1E_LW( w )->idle_timer = 0 ;
		action_set( ew, 10 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			Its picture of her data started, unless it is the	*/
/*			one on already; and started again whatever			*/
/*==============================================================*/
static void pet1e_char_set( PLAYER_WORK *ew, Sint8 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( PL1E_LW( w )->hawk_char_no != no ){
		PL1E_LW( w )->hawk_char_no = no ;
		ef_char_set( ew, tbl, no ) ;
	}
}

static void pet1e_char_set2( PLAYER_WORK *ew, Sint8 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	PL1E_LW( w )->hawk_char_no = no ;
	ef_char_set( ew, tbl, no ) ;
}

/*==============================================================*/
/*			An act started from its first step					*/
/*==============================================================*/
static void action_set( PLAYER_WORK *ew, Sint8 no )
{
	ew->routine_1 = no ;
	ew->routine_2 = ew->routine_3 = 0 ;
	ew->ef_w = NULL ;
}

/*==============================================================*/
/*			1 once it is at a place about her					*/
/*==============================================================*/
static int basho_ck( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 no )
{
	FIXED x, y ;

	if( w->chr_dir == 0 ) x.w.h = w->xyz.x.w.h + ( Sint16 )( hawk_pos_tbl[no] * ew->scale.x ) ;
	else x.w.h = w->xyz.x.w.h - ( Sint16 )( hawk_pos_tbl[no] * ew->scale.x ) ;
	y.w.h = w->xyz.y.w.h + ( Sint16 )( hawk_pos_tbl[no + 1] * ew->scale.y ) ;
	if( ew->xyz.x.w.h - x.w.h < 3 && ew->xyz.x.w.h - x.w.h > -3 ){
		if( ew->xyz.y.w.h - y.w.h < 3 && ew->xyz.y.w.h - y.w.h > -3 ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			1 once it is at x and y								*/
/*==============================================================*/
static int basho_ck2( PLAYER_WORK *ew, Sint16 x, Sint16 y )
{
	if( ew->xyz.x.w.h - x < 3 && ew->xyz.x.w.h - x > -3 ){
		if( ew->xyz.y.w.h - y < 3 && ew->xyz.y.w.h - y > -3 ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			How near it is to her win pose's effect: 1 there,	*/
/*			2 close, 0 not										*/
/*==============================================================*/
static int basho_ck3( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *ef = PL1E_LW( w )->win_ef_w ;
	FIXED x, y ;

	if( ef->chr_dir == 0 ) x.w.h = ef->xyz.x.w.h + ( Sint16 )( 6.0f * ef->scale.x ) ;
	else x.w.h = ef->xyz.x.w.h - ( Sint16 )( 6.0f * ef->scale.x ) ;
	y.w.h = ef->xyz.y.w.h + ( Sint16 )( 52.0f * ef->scale.y ) ;
	if( ew->xyz.x.w.h - x.w.h < 3 && ew->xyz.x.w.h - x.w.h > -3
	 && ew->xyz.y.w.h - y.w.h < 3 && ew->xyz.y.w.h - y.w.h > -3 ) return 1 ;
	if( ew->xyz.x.w.h - x.w.h < 16 && ew->xyz.x.w.h - x.w.h > -16
	 && ew->xyz.y.w.h - y.w.h < 16 && ew->xyz.y.w.h - y.w.h > -16 ) return 2 ;
	return 0 ;
}

/*==============================================================*/
/*			Drawn in front of her (1) or behind					*/
/*==============================================================*/
static void prio_sub( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 front )
{
	if( front == 0 ) ew->prio_level = -1 ;
	else ew->prio_level = 1 ;
}

/*==============================================================*/
/*			A place about her, no's of hawk_pos_tbl				*/
/*==============================================================*/
static void pet1e_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w, XYZ *pos, int no )
{
	*pos = w->xyz ;
	if( w->chr_dir == 0 ) pos->x.w.h += ( Sint16 )( hawk_pos_tbl[no] * ew->scale.x ) ;
	else pos->x.w.h -= ( Sint16 )( hawk_pos_tbl[no] * ew->scale.x ) ;
	pos->y.w.h += ( Sint16 )( hawk_pos_tbl[++ no] * ew->scale.y ) ;
}

/*==============================================================*/
/*			1 while its shot's hit stops it						*/
/*==============================================================*/
static int pet1e_hit_stop_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	if( sw && sw->be_flag && sw->routine_0 == 1 && sw->pl_type == ew->pl_type && sw->pl_no == ew->pl_no
	 && ew == sw->ef_w && sw->hs_timer2 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*			Its shot: -1 once it has ended, its hit's number	*/
/*			once it hits, 0 else								*/
/*==============================================================*/
static int pet1e_hit_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	if( sw && sw->be_flag && sw->pl_type == ew->pl_type && sw->pl_no == ew->pl_no && ew == sw->ef_w ){
		if( sw->routine_0 >= 2 ) return -1 ;
		if( sw->routine_0 == 1 && sw->hit_flag ) return sw->hit_flag ;
	}
	return 0 ;
}

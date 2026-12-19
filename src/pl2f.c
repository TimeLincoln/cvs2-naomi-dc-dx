/* Rolento (character 47): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl_nml.h"
#include "chrmove.h"
#include "pl2f_def.h"

static void pl2f_win0( PLAYER_WORK *w ) ;
static void pl2f_win1( PLAYER_WORK *w ) ;
static void pl2f_win2( PLAYER_WORK *w ) ;
static void pl2f_win3( PLAYER_WORK *w ) ;
static void pl2f_win30( PLAYER_WORK *w ) ;
static void pl2f_win31( PLAYER_WORK *w ) ;
static void pl2f_win310( PLAYER_WORK *w ) ;
static void pl2f_win311( PLAYER_WORK *w ) ;
static void pl2f_win312( PLAYER_WORK *w ) ;
static void pl2f_win313( PLAYER_WORK *w ) ;
static void pl2f_win314( PLAYER_WORK *w ) ;
static void pl2f_win315( PLAYER_WORK *w ) ;
static void pl2f_win316( PLAYER_WORK *w ) ;
static void pl2f_win35( PLAYER_WORK *w ) ;
static void em_rate_sub( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void pl2f_lose1( PLAYER_WORK *w ) ;
static void pl2f_lose2( PLAYER_WORK *w ) ;
static void pl2f_lose3( PLAYER_WORK *w ) ;
static void pl2f_lose30( PLAYER_WORK *w ) ;
static void pl2f_lose32( PLAYER_WORK *w ) ;
static void pl2f_lose33( PLAYER_WORK *w ) ;
static void pl2f_lose34( PLAYER_WORK *w ) ;
static void pl2f_lose35( PLAYER_WORK *w ) ;
static void pl2f_lose36( PLAYER_WORK *w ) ;
static void pl2f_appear0( PLAYER_WORK *w ) ;
static void pl2f_appear1( PLAYER_WORK *w ) ;
static void pl2f_appear2( PLAYER_WORK *w ) ;
static void pl2f_appear3( PLAYER_WORK *w ) ;
static void vs2a_appear0( PLAYER_WORK *w ) ;
static void vs2a_appear1( PLAYER_WORK *w ) ;
static void vs2a_appear2( PLAYER_WORK *w ) ;
static void vs2a_appear3( PLAYER_WORK *w ) ;
static void vs2a_appear4( PLAYER_WORK *w ) ;
static void vs2a_appear5( PLAYER_WORK *w ) ;
static void vs2a_appear6( PLAYER_WORK *w ) ;
static void pl2f_nml_p00( PLAYER_WORK *w ) ;
static void pl2f_nml_k00( PLAYER_WORK *w ) ;
static void pl2f_nml_k02( PLAYER_WORK *w ) ;
static void pl2f_sit_p00( PLAYER_WORK *w ) ;
static void pl2f_sit_k00( PLAYER_WORK *w ) ;
static void pl2f_sit_k02( PLAYER_WORK *w ) ;
static int cmd_prisoner_ck( PLAYER_WORK *w ) ;
static int cmd_sweeper_ck( PLAYER_WORK *w ) ;
static int cmd_steel_ck( PLAYER_WORK *w ) ;
static int cmd_patriot_ck( PLAYER_WORK *w ) ;
static int cmd_stinger_ck( PLAYER_WORK *w ) ;
static int cmd_delta_atck_ck( PLAYER_WORK *w ) ;
static int cmd_delta_air_ck( PLAYER_WORK *w ) ;
static int cmd_delta_esc_ck( PLAYER_WORK *w ) ;
static int cmd_far_jump_ck( PLAYER_WORK *w ) ;
static int cmd_feint2_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc2f_ck( PLAYER_WORK *w ) ;
static void pl2f_sp0( PLAYER_WORK *w ) ;
static void pl2f_sp00( PLAYER_WORK *w ) ;
static void pl2f_sp01( PLAYER_WORK *w ) ;
static void pl2f_sp02( PLAYER_WORK *w ) ;
static void pl2f_sp02_miss( PLAYER_WORK *w ) ;
static void pl2f_sp03( PLAYER_WORK *w ) ;
static void pl2f_sp000( PLAYER_WORK *w ) ;
static void pl2f_sp001( PLAYER_WORK *w ) ;
static void pl2f_sp002( PLAYER_WORK *w ) ;
static void pl2f_sp003( PLAYER_WORK *w ) ;
static void pl2f_sp004( PLAYER_WORK *w ) ;
static void pl2f_sp005( PLAYER_WORK *w ) ;
static void pl2f_sp006( PLAYER_WORK *w ) ;
static void pl2f_sp007( PLAYER_WORK *w ) ;
static void pl2f_rate_sub2( PLAYER_WORK *w ) ;
static void pl2f_catch_rate( PLAYER_WORK *w ) ;
static void pl2f_sp1( PLAYER_WORK *w ) ;
static void pl2f_sp10( PLAYER_WORK *w ) ;
static void pl2f_sp11( PLAYER_WORK *w ) ;
static void pl2f_sp12( PLAYER_WORK *w ) ;
static void pl2f_bomb_pull( PLAYER_WORK *w ) ;
static void pl2f_sp2( PLAYER_WORK *w ) ;
static void pl2f_sp20( PLAYER_WORK *w ) ;
static void pl2f_sp21( PLAYER_WORK *w ) ;
static void pl2f_sp22( PLAYER_WORK *w ) ;
static void sp2_rain_pull( PLAYER_WORK *w, Sint32 i ) ;
static void pl2f_sp3( PLAYER_WORK *w ) ;
static void pl2f_sp30( PLAYER_WORK *w ) ;
static void pl2f_sp31( PLAYER_WORK *w ) ;
static void pl2f_sp32( PLAYER_WORK *w ) ;
static void pl2f_sp33( PLAYER_WORK *w ) ;
static void pl2f_sp34( PLAYER_WORK *w ) ;
static void sp3_cmd_check( PLAYER_WORK *w ) ;
static void pl2f_sp3_exit( PLAYER_WORK *w, Sint8 no ) ;
static void sp3_rate_set( PLAYER_WORK *w ) ;
static void sp3_rate_sub( PLAYER_WORK *w ) ;
static void sp3_se_set( PLAYER_WORK *w ) ;
static void pl2f_sp4( PLAYER_WORK *w ) ;
static void pl2f_sp40( PLAYER_WORK *w ) ;
static void pl2f_sp41( PLAYER_WORK *w ) ;
static void pl2f_sp42( PLAYER_WORK *w ) ;
static void pl2f_sp43( PLAYER_WORK *w ) ;
static void pl2f_sp44( PLAYER_WORK *w ) ;
static void pl2f_sp45( PLAYER_WORK *w ) ;
static void pl2f_sp45_land( PLAYER_WORK *w ) ;
static void sp4_shot_ck( PLAYER_WORK *w ) ;
static void pl2f_sp5( PLAYER_WORK *w ) ;
static void pl2f_sp50( PLAYER_WORK *w ) ;
static void pl2f_sp51( PLAYER_WORK *w ) ;
static void pl2f_sp52( PLAYER_WORK *w ) ;
static void pl2f_sp53( PLAYER_WORK *w ) ;
static void pl2f_sp53_e1( PLAYER_WORK *w ) ;
static void pl2f_sp53_e3( PLAYER_WORK *w ) ;
static void pl2f_sp54( PLAYER_WORK *w ) ;
static void pl2f_sp54_e( PLAYER_WORK *w ) ;
static void pl2f_sp54_miss( PLAYER_WORK *w ) ;
static void pl2f_sp55( PLAYER_WORK *w ) ;
static void pl2f_sp56( PLAYER_WORK *w ) ;
static void sp5_shot_ck( PLAYER_WORK *w ) ;
static void pl2f_sp6( PLAYER_WORK *w ) ;
static void pl2f_sp60( PLAYER_WORK *w ) ;
static void pl2f_sp61( PLAYER_WORK *w ) ;
static void pl2f_sp62( PLAYER_WORK *w ) ;
static void pl2f_sp63( PLAYER_WORK *w ) ;
static void pl2f_sp64( PLAYER_WORK *w ) ;
static void pl2f_sp65( PLAYER_WORK *w ) ;
static void pl2f_sp66( PLAYER_WORK *w ) ;
static void pl2f_sp6_land( PLAYER_WORK *w ) ;
static void pl2f_lever_sub( PLAYER_WORK *w, Sint16 n ) ;
static void sp6_jatck_sub( PLAYER_WORK *w ) ;
static void sp6_shot_ck( PLAYER_WORK *w ) ;
static void pl2f_sp7( PLAYER_WORK *w ) ;
static void pl2f_sp70( PLAYER_WORK *w ) ;
static void pl2f_sp71( PLAYER_WORK *w ) ;
static void pl2f_sp72( PLAYER_WORK *w ) ;
static void pl2f_sp73( PLAYER_WORK *w ) ;
static void pl2f_sp7_atck_set( PLAYER_WORK *w ) ;
static Uint16 sp7_shot_ck( PLAYER_WORK *w ) ;
static void pl2f_sp8( PLAYER_WORK *w ) ;
static void pl2f_sp80( PLAYER_WORK *w ) ;
static void pl2f_sp81( PLAYER_WORK *w ) ;
static void pl2f_sp82( PLAYER_WORK *w ) ;
static void pl2f_sp83( PLAYER_WORK *w ) ;
static void pl2f_sp84( PLAYER_WORK *w ) ;
static void pl2f_sp9( PLAYER_WORK *w ) ;
static void pl2f_sp90( PLAYER_WORK *w ) ;
static void pl2f_sp91( PLAYER_WORK *w ) ;
static void pl2f_spa( PLAYER_WORK *w ) ;
static void pl2f_spa0( PLAYER_WORK *w ) ;
static void pl2f_spa1( PLAYER_WORK *w ) ;
static void pl2f_spb( PLAYER_WORK *w ) ;
static void pl2f_spb0( PLAYER_WORK *w ) ;
static void pl2f_spb1( PLAYER_WORK *w ) ;
static void pl2f_spc( PLAYER_WORK *w ) ;
static void pl2f_spc0( PLAYER_WORK *w ) ;
static void pl2f_spc1( PLAYER_WORK *w ) ;
static void pl2f_spc2( PLAYER_WORK *w ) ;
static void pl2f_spc3( PLAYER_WORK *w ) ;
static void pl2f_nage00( PLAYER_WORK *w ) ;
static void pl2f_nage01( PLAYER_WORK *w ) ;
static void pl2f_nage02( PLAYER_WORK *w ) ;
static void pl2f_nage10( PLAYER_WORK *w ) ;
static void pl2f_nage11( PLAYER_WORK *w ) ;
static void pl2f_nage12( PLAYER_WORK *w ) ;
static void pl2f_nage13( PLAYER_WORK *w ) ;
static void pl2f_nage14( PLAYER_WORK *w ) ;
static void pl2f_nage15( PLAYER_WORK *w ) ;
static void pl2f_nage16( PLAYER_WORK *w ) ;
static PL2F_BTN pl2f_sp_atck_sub( PLAYER_WORK *w ) ;
static int em2f_sp_move( PLAYER_WORK *w ) ;
static int em2f_sp_move00( PLAYER_WORK *w ) ;
static int em2f_sp_move01( PLAYER_WORK *w ) ;
static int em2f_sp_move02( PLAYER_WORK *w ) ;
static int em2f_sp_move03( PLAYER_WORK *w ) ;
static int em2f_sp_move04( PLAYER_WORK *w ) ;
static int em2f_sp_move05( PLAYER_WORK *w ) ;
static void em2f_sp_set( PLAYER_WORK *w ) ;
static void em2f_sp_set00( PLAYER_WORK *w ) ;
static void em2f_sp_set02( PLAYER_WORK *w ) ;
static void em2f_sp_set04( PLAYER_WORK *w ) ;
static void em2f_sp_set05( PLAYER_WORK *w ) ;
static void em2f_rnd_time( PLAYER_WORK *w ) ;
static void em2f_rnd_atck( PLAYER_WORK *w ) ;
static void pl2f_atck_sub_ck( PLAYER_WORK *w, PL2F_BTN *bt ) ;
static int pl2f_jlv_k1_ck( PLAYER_WORK *w ) ;
static void pl2f_jlv_k1_set( PLAYER_WORK *w ) ;
static int rolent_catch_ck( PLAYER_WORK *w, int no, Sint32 x ) ;
static int hit_range_ck3( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd, HIT_BOX *pb, Sint32 x ) ;
static void catch_hosei4( PLAYER_WORK *w ) ;
static void pl2f_atck_clear( PLAYER_WORK *w ) ;


/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl2f_init( PLAYER_WORK *w )
{
	efct2f_set( w ) ;
	PL2F_LW( w )->ef_cnt = 0 ;
	PL2F_LW( w )->ef_col_flag = 0 ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl2f_win( PLAYER_WORK *w )
{
	static void ( *pl2f_win_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_win0,
		pl2f_win1,
		pl2f_win2,
		pl2f_win3,
	} ;

	pl2f_win_tbl[w->routine_3]( w ) ;
}

static void pl2f_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	PL2F_LW( w )->ef_col_flag = 0 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl2f_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind or at random */
static void pl2f_win2( PLAYER_WORK *w )
{
	static Sint8 pl2f_win_tbl[16] = {
		1, 5, 4, 3, 2, 6, 1, 5, 4, 3, 2, 6, 1, 2, 2, 2,
	} ;
	Sint8 no ;

	w->routine_3 ++ ;
	PL2F_LW( w )->win_step = 0 ;
	w->timer0 = 102 ;
	no = w->win_pause_no - 1 ;
	if( no < 0 ) no = pl2f_win_tbl[Rnd() & 15] - 1 ;
	if( ( Sys->time_over_flag | Sys->here_busy_flag ) && no == 1 ) no = 5 ;
	w->win_pause_no = no ;
	w->type0 = no ;
	if( no != 1 ) pl_speech( w, ( Rnd() & 1 ) + 1 ) ;
	pl_char_set( w, 0, no + 44 ) ;
}

static void pl2f_win3( PLAYER_WORK *w )
{
	static void ( *pl2f_win3_jmp[] )( PLAYER_WORK *w ) = {
		pl2f_win30,
		pl2f_win31,
		pl2f_win30,
		pl2f_win30,
		pl2f_win30,
		pl2f_win35,
	} ;

	if( w->timer0 && -- w->timer0 == 0 ) score_wait_set( w ) ;
	pl2f_win3_jmp[w->type0]( w ) ;
}

/* the grenades going off about him */
static void pl2f_win30( PLAYER_WORK *w )
{
	static Sint16 ef_tbl[12 * 2] = {	/* x, and the effect: its kind low, its sprite high */
		40, 0x5903,	116, 0x5803,	192, 0x5903,	268, 0x5803,
		344, 0x5903,	268, 0x5c04,	268, 0x5d04,	40, 0x5f04,
		116, 0x5e04,	192, 0x5f04,	268, 0x5e04,	344, 0x5f04,
	} ;
	PLAYER_WORK *ew ;
	Sint16 x, no ;

	if( w->cg_type == 1 ){
		x = ef_tbl[( w->cg_prm & 15 ) * 2] ;
		no = ef_tbl[( w->cg_prm & 15 ) * 2 + 1] ;
		ew = pls2f_set( w, no, 0 ) ;
		if( ew != NULL ){
			w->cg_type = 0 ;
			ew->xyz.y.w.h = w->land_pos + 240 ;
			ew->xyz.x.w.h = scroll_work.center_x.w.h + x - 192 ;
			ew->dir = ( Uint16 )no >> 8 ;
		}
	}
	pl_char_move( w ) ;
}

/* the opponent tossed up and dropped, by its steps */
static void pl2f_win31( PLAYER_WORK *w )
{
	static void ( *pl2f_win31_jmp[] )( PLAYER_WORK *w ) = {
		pl2f_win310,
		pl2f_win311,
		pl2f_win312,
		pl2f_win313,
		pl2f_win314,
		pl2f_win315,
		pl2f_win316,
	} ;

	pl2f_win31_jmp[PL2F_LW( w )->win_step]( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		w->timer0 = 114 ;
	}
}

static void pl2f_win310( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		pls2f_set( w, 2, 0 ) ;
		PL2F_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
	}
}

static void pl2f_win311( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		PL2F_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
		PL2F_LW( w )->ef_col_flag = 1 ;
	}
}

static void pl2f_win312( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type == 3 ){
		PL2F_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
		w->rate_y = 0x5c000 ;
		w->rate_gy = -0x5400 ;
		em->jump_flag = 1 ;
		Rolent_fire_pull( em ) ;
		CpSnd_cm_vo_Req( em, 80 ) ;
		pl_char_set( em, 1, 19 ) ;
	}
}

static void pl2f_win313( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	em_rate_sub( w, em ) ;
	if( land_pos_ck( em ) == 1 ){
		PL2F_LW( w )->win_step ++ ;
		em->jump_flag = 0 ;
		land_pos_set( em ) ;
		w->timer1 = 4 ;
		pl_char_set( em, 1, 20 ) ;
		CpSnd_cm_vo_Req( em, 50 ) ;
	}
	else pl_char_move( em ) ;
}

static void pl2f_win314( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( -- w->timer1 == 0 ){
		PL2F_LW( w )->win_step ++ ;
		em->jump_flag = 1 ;
		w->rate_y = 0x28000 ;
		w->rate_gy = -0x4800 ;
		pl_char_set( em, 1, 21 ) ;
	}
	else pl_char_move( em ) ;
}

static void pl2f_win315( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	em_rate_sub( w, em ) ;
	if( land_pos_ck( em ) == 1 ){
		PL2F_LW( w )->win_step ++ ;
		em->jump_flag = 0 ;
		land_pos_set( em ) ;
		pl_char_set( em, 1, 22 ) ;
		CpSnd_cm_vo_Req( em, 51 ) ;
	}
	else pl_char_move( em ) ;
}

static void pl2f_win316( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( em ) ;
}

static void pl2f_win35( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
}

/* the opponent moved up by w's speed */
static void em_rate_sub( PLAYER_WORK *w, PLAYER_WORK *em )
{
	em->xyz.y.l += w->rate_y ;
	w->rate_y += w->rate_gy ;
}

/****************************************************************/
/*			The time over										*/
/****************************************************************/
void pl2f_lost( PLAYER_WORK *w )
{
	static void ( *pl2f_lose_jmp[] )( PLAYER_WORK *w ) = {
		pl2f_win0,
		pl2f_lose1,
		pl2f_lose2,
		pl2f_lose3,
	} ;

	pl2f_lose_jmp[w->routine_3]( w ) ;
}

static void pl2f_lose1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2f_lose2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL2F_LW( w )->win_step = 0 ;
	w->timer0 = 120 ;
	if( w->win_flag == 2 ) pl_char_set( w, 0, 43 ) ;
	else pl_char_set( w, 0, 42 ) ;
}

/* a hop in place, by its steps */
static void pl2f_lose3( PLAYER_WORK *w )
{
	static void ( *pl2f_lose3_jmp[] )( PLAYER_WORK *w ) = {
		pl2f_lose30,
		pl2f_win311,
		pl2f_lose32,
		pl2f_lose33,
		pl2f_lose34,
		pl2f_lose35,
		pl2f_lose36,
	} ;

	if( w->timer0 && -- w->timer0 == 0 ) score_wait_set( w ) ;
	pl2f_lose3_jmp[PL2F_LW( w )->win_step]( w ) ;
	pl_char_move( w ) ;
}

static void pl2f_lose30( PLAYER_WORK *w )
{
	if( w->cg_type == 1 && pls2f_set( w, 7, 0 ) ){
		PL2F_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
	}
}

static void pl2f_lose32( PLAYER_WORK *w )
{
	if( w->cg_type == 3 ){
		PL2F_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		Rolent_fire_pull( w ) ;
		CpSnd_cm_vo_Req( w, 80 ) ;
		w->rate_y = 0x5c000 ;
		w->rate_gy = -0x5400 ;
		w->jump_flag = 1 ;
		pl_char_set( w, 1, 19 ) ;
	}
}

static void pl2f_lose33( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		PL2F_LW( w )->win_step ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->timer1 = 4 ;
		pl_char_set( w, 1, 20 ) ;
		CpSnd_cm_vo_Req( w, 50 ) ;
	}
}

static void pl2f_lose34( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		PL2F_LW( w )->win_step ++ ;
		w->jump_flag = 1 ;
		w->rate_y = 0x28000 ;
		w->rate_gy = -0x4800 ;
		pl_char_set( w, 1, 21 ) ;
	}
}

static void pl2f_lose35( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		PL2F_LW( w )->win_step ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 1, 22 ) ;
		CpSnd_cm_vo_Req( w, 51 ) ;
	}
}

static void pl2f_lose36( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The entrance: his own, and another against Hibiki	*/
/****************************************************************/
void pl2f_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2f_appear0,
		pl2f_appear1,
		pl2f_appear2,
		pl2f_appear3,
	} ;
	static void ( *tbl42[] )( PLAYER_WORK *w ) = {
		vs2a_appear0,
		vs2a_appear1,
		vs2a_appear2,
		vs2a_appear3,
		vs2a_appear4,
		vs2a_appear5,
		vs2a_appear6,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_HIBIKI ) tbl42[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* down from above the screen */
static void pl2f_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	w->xyz.y.w.h = w->land_pos + 240 ;
	pl_char_set( w, 0, 36 ) ;
	w->scr_stop_req = 1 ;
}

static void pl2f_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->rate_y = 0 ;
	w->rate_gy = -0x2000 ;
	pl_char_move( w ) ;
}

static void pl2f_appear2( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->land_pos < w->xyz.y.w.h ) pl_char_move( w ) ;
	else {
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

static void pl2f_appear3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		w->scr_stop_req = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Hibiki: in from the side, a grenade, and down to his place */
static void vs2a_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->xyz.x.w.h += w->pl_id == 0 ? 356 : -356 ;
	w->xyz.y.w.h = w->land_pos + 64 ;
	pl_char_set( w, 0, 80 ) ;
	w->scr_stop_req = 1 ;
	w->out_range_flag = 1 ;
	w->timer0 = 48 ;
}

static void vs2a_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			w->timer0 = 0 ;
			w->rate_x = -0x8e666 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x58000 ;
			w->rate_gy = -0x4000 ;
			CpSnd_pl_vo_Req( w, 13 ) ;
			CpSnd_cm_vo_Req( w, 60 ) ;
			rate_x_dir( w ) ;
		}
	}
}

static void vs2a_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
}

static void vs2a_appear3( PLAYER_WORK *w )
{
	PLAYER_WORK *sw ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		if( ( sw = pshl2f_set( w, 0, 6 ) ) != 0 ) sw->atck_level = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->timer0 = 2 ;
	}
}

static void vs2a_appear4( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

static void vs2a_appear5( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 18 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs2a_appear6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		w->scr_stop_req = 0 ;
		w->out_range_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl2f_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_nml_k00,
		pl_atck_move,
		pl2f_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sit_k00,
		pl_atck_move,
		pl2f_sit_k02,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else {
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
}

/* the punches, near and far */
static void pl2f_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		no = w->em_target_dist < 32 ? 0 : 1 ;
		break ;
	case 1 :
		no = w->em_target_dist < 44 ? 2 : 3 ;
		break ;
	case 2 :
		no = w->em_target_dist < 60 ? 4 : 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the kicks, near and far; forward and medium, a jump in */
static void pl2f_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		no = w->em_target_dist < 48 ? 6 : 7 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->jump_flag = 1 ;
			no = 30 ;
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = w->jp_rate_ptr->way[0].rate_gy ;
		}
		else no = w->em_target_dist < 48 ? 8 : 9 ;
		break ;
	case 2 :
		no = w->em_target_dist < 52 ? 10 : 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl2f_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ) pl_char_move( w ) ;
	else {
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
}

/* the crouching punches */
static void pl2f_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 12 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 13 ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 14 ) ;
		break ;
	}
}

/* the crouching kicks: the heavy one a slide */
static void pl2f_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 16 ) ;
		break ;
	case 2 :
		w->routine_3 = 2 ;
		if( !w->chr_dir ){
			w->rate_x = -0xa0000 ;
			w->rate_gx = 0xa000 ;
		}
		else {
			w->rate_x = 0xa0000 ;
			w->rate_gx = -0xa000 ;
		}
		pl_sliding_sd( w ) ;
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl2f_sit_k02( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/* in the air: down and medium kick, a stomp */
void pl2f_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( !w->atck_kind ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 18 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 19 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 20 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 21 ) ;
				break ;
			case 1 :
				if( w->atck_lever & KEY_DOWN ) pl_char_set( w, 2, 57 ) ;
				else pl_atck_nml( w, 22 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 23 ) ;
				break ;
			}
		}
	}
	else {
		if( !w->atck_kind ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 24 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 25 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 26 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 27 ) ;
				break ;
			case 1 :
				if( w->atck_lever & KEY_DOWN ){
					w->rate_x >>= 1 ;
					pl_char_set( w, 2, 57 ) ;
				}
				else pl_atck_nml( w, 28 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 29 ) ;
				break ;
			}
		}
	}
}

/****************************************************************/
/*			The special moves' commands							*/
/****************************************************************/
void pl2f_special_ck( PLAYER_WORK *w )
{
	if( cmd_prisoner_ck( w ) ) return ;
	if( cmd_sweeper_ck( w ) ) return ;
	if( cmd_steel_ck( w ) ) return ;
	if( cmd_stinger_ck( w ) ) return ;
	if( cmd_patriot_ck( w ) ) return ;
	if( cmd_delta_atck_ck( w ) ) return ;
	if( cmd_delta_air_ck( w ) ) return ;
	if( cmd_delta_esc_ck( w ) ) return ;
	if( cmd_far_jump_ck( w ) ) return ;
	if( cmd_feint2_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc2f_ck( w ) ) return ;
}

/* a super combo, by quarter circles forward twice and a punch */
static int cmd_prisoner_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a super combo, by quarter circles back twice and a punch */
static int cmd_sweeper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_214214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a super combo, by quarter circles forward twice and a kick */
static int cmd_steel_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_236236k_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Patriot Circle, by a quarter circle forward and a punch */
static int cmd_patriot_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_236p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* by forward, down, down-forward and a kick */
static int cmd_stinger_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_623k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* by two punches */
static int cmd_delta_atck_ck( PLAYER_WORK *w )
{
	if( cmd_PPP_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* by a quarter circle back and a punch */
static int cmd_delta_air_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* by a quarter circle back and a kick */
static int cmd_delta_esc_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a roll by two kicks, back while back is held */
static int cmd_far_jump_ck( PLAYER_WORK *w )
{
	if( cmd_KKK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		w->dir = ( w->pl_sw_buff.new & KEY_BACK ) == 0 ? 1 : -1 ;
		pl_special_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* the same falling near the floor */
static int cmd_feint2_ck( PLAYER_WORK *w )
{
	if( cmd_KKK_check( w ) == 1 && pl_sp_ok_ck2( w ) == 1 && w->jump_flag && w->rate_y < 0
	 && ( Uint16 )( w->land_pos + 32 ) >= ( Uint16 )w->xyz.y.w.h ){
		w->dir = ( w->pl_sw_buff.new & KEY_FORWARD ) == 0 ? -1 : 1 ;
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
#ifdef CVS2_REV2
		w->pl_atck_flag = 1 ;	/* the Dreamcast's taunt can be cancelled */
#else
		w->pl_atck_flag = 0 ;
#endif
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

int cmd_gc2f_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int em2f_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
#ifdef CVS2_REV2
	case 11 :
		w->pl_atck_flag = 0 ;
	case 9 :
#else
	case 9 :
	case 11 :
		w->pl_atck_flag = 0 ;
#endif
	case 5 :
	case 6 :
	case 7 :
	case 3 :
		return 1 ;
	default :
		break ;
	case 4 :
		if( w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 2 :
	case 1 :
		if( w->pl_shl_cnt ) break ;
	case 0 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}


/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl2f_special( PLAYER_WORK *w )
{
	static void ( *pl2f_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp0,
		pl2f_sp1,
		pl2f_sp2,
		pl2f_sp3,
		pl2f_sp4,
		pl2f_sp5,
		pl2f_sp6,
		pl2f_sp7,
		pl2f_sp8,
		pl2f_sp9,
		pl2f_spa,
		pl2f_spb,
		pl2f_spc,
	} ;

	pl2f_sp_tbl[w->pl_sp_kind]( w ) ;
}

/****************************************************************/
/*			Take No Prisoner: a dash, a grab, a leap and a slam	*/
/****************************************************************/
static void pl2f_sp0( PLAYER_WORK *w )
{
	static void ( *pl2f_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp00,
		pl2f_sp01,
		pl2f_sp02,
		pl2f_sp03,
		pl_suki_move,
	} ;

	pl2f_sp0_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL2F_LW( w )->dash_x = 0 ;
	PL2F_LW( w )->slam_flag = 0 ;
	w->sit_grd_req = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 50 ) ;
}

/* off at the speed of the punch's strength */
static void pl2f_sp01( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { 0x40000, 0x80000, 0x100000 } ;
	static Uint8 hit_tbl[3] = { 4, 7, 10 } ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->muteki_timer = hit_tbl[w->atck_level] ;
		w->rate_x = spd_tbl[w->atck_level] ;
		if( w->chr_dir == 0 ) w->rate_x = -w->rate_x ;
		pl_char_set( w, 2, w->atck_level + 53 ) ;
		CpSnd_pl_vo_Req( w, 46 ) ;
	}
	else if( w->cg_type != 2 ){
		w->cg_type = 2 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -29, 5 ) ;
	}
}

/* the dash, until it grabs the opponent, is stopped or leaves the screen */
static void pl2f_sp02( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	SCR_WORK *sw = &scroll_work ;
	Sint32 pos ;
	Sint16 x ;
	int rc ;

	if( ( Uint8 )w->cg_type != 0x80 ){
		PL2F_LW( w )->dash_x += w->rate_x ;
		pl2f_wire_efct( w, 0 ) ;
		if( w->cg_end_flag >= 0 ){
			pos = PL2F_LW( w )->dash_x + w->xyz.x.l ;
			if( ( Uint32 )( pos - sw->center_x.l + 0xc00000 ) <= 0x1800000 ){
				rc = rolent_catch_ck( w, w->atck_level + 62, pos ) ;
				if( rc == 0 ){
					pl_char_move( w ) ;
					return ;
				}
				if( rc < 0 ){
					if( rc == -1 ){
						x = PL2F_LW( w )->dash_x >> 16 ;
						if( x >= 0 ) x = -x ;
						ef_pguard_sp_set( w, x, 0 ) ;
						CpSnd_cm_vo_Req( em, 44 ) ;
					}
				}
				else {
					w->routine_3 ++ ;
					pl2f_atck_clear( w ) ;
					w->muteki_timer = -1 ;
					em->scr_stop_req = 0 ;
					w->scr_stop_req = 1 ;
					x = em->xyz.x.w.h - w->xyz.x.w.h ;
					if( x < 0 ) x = -x ;
					x -= 16 ;
					x >>= 3 ;
					if( ( Uint16 )x >= 45 ) x = 44 ;
					pl_char_set( w, 2, 65 ) ;
					w->code_ptr = w->code_ptr + x ;
					char_set3( w, w->code_ptr ) ;
					pls2f_set( w, 0, 0 ) ;
					catch_hosei4( w ) ;
					return ;
				}
			}
		}
		pl2f_sp02_miss( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2f_sp02_miss( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	pl2f_wire_efct( w, 1 ) ;
	pl_char_set( w, 2, 56 ) ;
}

/* the throw, by its steps */
static void pl2f_sp03( PLAYER_WORK *w )
{
	static void ( *pl2f_sp0_lv0_jmp[] )( PLAYER_WORK *w ) = {
		pl2f_sp000,
		pl2f_sp001,
		pl2f_sp002,
		pl2f_sp003,
		pl2f_sp004,
		pl2f_sp005,
		pl2f_sp006,
		pl2f_sp007,
	} ;

	pl2f_sp0_lv0_jmp[PL2F_LW( w )->step_no]( w ) ;
	catch_hosei4( w ) ;
}

static void pl2f_sp000( PLAYER_WORK *w )
{
	Sint16 x ;

	PL2F_LW( w )->step_no ++ ;
	w->timer0 = 32 ;
	x = PL2F_LW( w )->dash_x >> 16 ;
	if( x >= 0 ) x = -x ;
	ef_phit_sup_set( w, x, 0 ) ;
}

static void pl2f_sp001( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		PL2F_LW( w )->step_no ++ ;
		w->muteki_timer = 0 ;
		pl_char_set( w, 2, 51 ) ;
	}
}

static void pl2f_sp002( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		PL2F_LW( w )->step_no ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x90000 ;
		w->rate_gx = -0xc000 ;
		w->rate_y = 0x78000 ;
		w->rate_gy = -0x8000 ;
	}
	pl_char_move( w ) ;
}

static void pl2f_sp003( PLAYER_WORK *w )
{
	pl2f_rate_sub2( w ) ;
	if( w->rate_y < 0 ){
		PL2F_LW( w )->step_no ++ ;
		w->timer0 = 6 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x17000 ;
		CpSnd_pl_vo_Req( w, 47 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2f_sp004( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( -- w->timer0 < 0 ){
		pl2f_rate_sub2( w ) ;
		PL2F_LW( w )->step_no ++ ;
		PL2F_LW( w )->em_rate_y = 0 ;
		PL2F_LW( w )->em_rate_gy = 0xa800 ;
		PL2F_LW( w )->em_rate_gx = 0 ;
		PL2F_LW( w )->em_rate_x = ( w->xyz.x.l - em->xyz.x.l ) >> 4 ;
	}
	pl_char_move( w ) ;
}

static void pl2f_sp005( PLAYER_WORK *w )
{
	w->scr_stop_req = 0 ;
	pl2f_catch_rate( w ) ;
	pl2f_rate_sub2( w ) ;
	if( land_pos_ck( w ) == 1 ){
		PL2F_LW( w )->step_no ++ ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		w->cg_ctr = 1 ;
		w->jump_flag = 0 ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2f_sp006( PLAYER_WORK *w )
{
	pl2f_catch_rate( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		PL2F_LW( w )->step_no ++ ;
		cam_shake_set( 0 ) ;
		w->cg_type = 0 ;
		PL2F_LW( w )->em_rate_x = 0 ;
		PL2F_LW( w )->em_rate_gx = 0 ;
		PL2F_LW( w )->em_rate_y = -0x80000 ;
		PL2F_LW( w )->em_rate_gy = -0x8000 ;
		catch_dm_calc( w, w->atck_level + 62 ) ;
		pl_char_set( w, 2, 52 ) ;
	}
}

static void pl2f_sp007( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl2f_catch_rate( w ) ;
		if( land_pos_ck( em ) == 1 ){
			w->routine_3 ++ ;
			cam_shake_set( 0 ) ;
			PL2F_LW( w )->step_no = 0 ;
			em->xyz.x.w.l = 0 ;
			land_pos_set( em ) ;
			em->down_flag = 1 ;
			ef_sp_gr_hit_set( em, 0, 0 ) ;
			catch_out( w, 67 ) ;
			PL2F_LW( w )->slam_flag = 1 ;
		}
	}
}

/* moved by its speeds, x slowing to a stop */
static void pl2f_rate_sub2( PLAYER_WORK *w )
{
	if( w->rate_x ){
		if( w->chr_dir == 0 ) w->xyz.x.l -= w->rate_x ;
		else w->xyz.x.l += w->rate_x ;
		w->rate_x += w->rate_gx ;
		if( w->rate_x < 0 ) w->rate_x = 0 ;
	}
	w->xyz.y.l += w->rate_y ;
	w->rate_y += w->rate_gy ;
}

/* the held opponent moved by its own speeds */
static void pl2f_catch_rate( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	em->xyz.x.l += PL2F_LW( w )->em_rate_x ;
	em->xyz.y.l += PL2F_LW( w )->em_rate_y ;
	PL2F_LW( w )->em_rate_x += PL2F_LW( w )->em_rate_gx ;
	PL2F_LW( w )->em_rate_y += PL2F_LW( w )->em_rate_gy ;
}

/****************************************************************/
/*			Mine Sweeper: a roll, laying a mine at each turn	*/
/****************************************************************/
static void pl2f_sp1( PLAYER_WORK *w )
{
	static void ( *pl2f_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp10,
		pl2f_sp11,
		pl2f_sp12,
		pl_suki_move,
	} ;

	pl2f_sp1_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 47 ) ;
}

static void pl2f_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
		w->rate_x = w->chr_dir == 0 ? 0x50000 : -0x50000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		w->timer0 = w->atck_level + 1 ;
		w->timer1 = 0 ;
		pl2f_bomb_pull( w ) ;
		pl_char_set( w, 2, 48 ) ;
		CpSnd_cm_vo_Req( w, 63 ) ;
	}
	else if( w->cg_type != 2 ){
		w->cg_type = 2 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -37, 58 ) ;
	}
}

/* a mine at each turn, as many more turns as the punch's strength */
static void pl2f_sp12( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->cg_type == 1 ){
		if( w->timer1 == 2 ) CpSnd_pl_vo_Req( w, 26 ) ;
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 49 ) ;
			return ;
		}
		else {
			w->cg_type = 0 ;
			pl2f_bomb_pull( w ) ;
		}
	}
	pl_char_move( w ) ;
}

/* the next mine, counted in timer1 */
static void pl2f_bomb_pull( PLAYER_WORK *w )
{
	if( pshl2f_set( w, 1, w->timer1 ) ) w->timer1 ++ ;
}

/****************************************************************/
/*			Steel Rain: grenades thrown up in a spread			*/
/****************************************************************/
static void pl2f_sp2( PLAYER_WORK *w )
{
	static void ( *pl2f_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp20,
		pl2f_sp21,
		pl2f_sp22,
	} ;

	PL2F_LW( w )->ef_cnt ++ ;
	pl2f_sp2_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 62 ) ;
}

static void pl2f_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
		pl_char_set( w, 2, 63 ) ;
	}
	else if( w->cg_type != 2 ){
		w->cg_type = 2 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -87, 49 ) ;
	}
}

/* three, five or seven grenades by the kick's strength */
static void pl2f_sp22( PLAYER_WORK *w )
{
	static Uint8 unused_tbl[6] = { 2, 2, 2, 4, 7, 10 } ;	/* not used */
	int i, n ;

	pl_char_move( w ) ;
	if( w->cg_end_flag >= 0 ){
		if( w->cg_type ){
			w->cg_type = 0 ;
			n = w->atck_level * 2 + 3 ;
			for( i = 0 ; i < n ; i ++ ) sp2_rain_pull( w, i ) ;
		}
	}
	else pl_to_normal( w ) ;
}

/* the grenade i of the spread, at its own speed */
static void sp2_rain_pull( PLAYER_WORK *w, Sint32 i )
{
	static Sint32 spd_tbl[9 * 2] = {	/* x and y */
		0, 0,
		-0x100000, 0x100000,
		0x80000, 0x200000,
		-0x140000, 0x300000,
		0x200000, 0x400000,
		0xc0000, 0x500000,
		0x300000, 0x600000,
		-0x380000, 0x700000,
		0, 0x800000,
	} ;
	static Sint8 no_tbl[9] = { 3, 4, 5, 3, 4, 5, 3, 4, 5 } ;
	PLAYER_WORK *ew ;

	if( ( ew = pshl2f_set( w, 0, no_tbl[i] ) ) != NULL ){
		ew->rate_x = spd_tbl[i * 2] ;
		ew->rate_y = spd_tbl[i * 2 + 1] ;
	}
}

/****************************************************************/
/*			The Patriot Circle: three blows, each by another	*/
/*			quarter circle and punch in time					*/
/****************************************************************/
static void pl2f_sp3( PLAYER_WORK *w )
{
	static void ( *pl2f_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp30,
		pl2f_sp31,
		pl2f_sp32,
		pl2f_sp33,
		pl2f_sp34,
	} ;

	PL2F_LW( w )->ef_cnt ++ ;
	pl2f_sp3_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp30( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	w->routine_3 ++ ;
	w->orig_cancel_ng = 1 ;
	w->timer0 = 60 ;
	w->timer1 = 60 ;
	PL2F_LW( w )->next_flag = 0 ;
	PL2F_LW( w )->voice_cnt = 0 ;
	pl_com_clr( cw ) ;
	sp3_rate_set( w ) ;
	super_add( w, 4 ) ;
	em2f_sp_set( w ) ;
	pl_char_set( w, 2, 19 ) ;
}

static void pl2f_sp31( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( -- w->timer0 >= 0 ){
		if( w->cg_prm & 1 && PL2F_LW( w )->next_flag ){
			w->routine_3 ++ ;
			w->timer0 = 60 ;
			w->timer1 = 60 ;
			PL2F_LW( w )->next_flag = 0 ;
			PL2F_LW( w )->voice_cnt = 0 ;
			pl_com_clr( cw ) ;
			cw->pl_sw_flag = 1 ;
			sp3_rate_set( w ) ;
			pl_char_set( w, 2, 20 ) ;
			return ;
		}
		if( -- w->timer1 >= 0 ) sp3_cmd_check( w ) ;
		pl_char_move( w ) ;
		sp3_rate_sub( w ) ;
	}
	else pl2f_sp3_exit( w, 0 ) ;
	sp3_se_set( w ) ;
}

static void pl2f_sp32( PLAYER_WORK *w )
{
	if( -- w->timer0 >= 0 ){
		if( w->cg_prm & 1 && PL2F_LW( w )->next_flag ){
			w->routine_3 ++ ;
			w->timer0 = 40 ;
			PL2F_LW( w )->voice_cnt = 0 ;
			sp3_rate_set( w ) ;
			pl_char_set( w, 2, 21 ) ;
			sp3_rate_sub( w ) ;
			return ;
		}
		if( -- w->timer1 >= 0 ) sp3_cmd_check( w ) ;
		pl_char_move( w ) ;
		sp3_rate_sub( w ) ;
	}
	else pl2f_sp3_exit( w, 1 ) ;
	sp3_se_set( w ) ;
}

static void pl2f_sp33( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->orig_cancel_ng = 0 ;
		pl2f_sp3_exit( w, 2 ) ;
	}
	else {
		pl_char_move( w ) ;
		sp3_rate_sub( w ) ;
		sp3_se_set( w ) ;
	}
}

static void pl2f_sp34( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ){
		pl_char_move( w ) ;
		sp3_rate_sub( w ) ;
	}
	else pl_to_normal( w ) ;
}

/* the next blow's command, the computer's by its own reading */
static void sp3_cmd_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( w->pl_enemy_flag == 0 ){
		cw->pl_sw_flag = 1 ;
		if( !cmd_236p_check( w, cw ) ) return ;
	}
	else if( !em2f_sp_move( w ) ) return ;
	PL2F_LW( w )->next_flag = -1 ;
	pl_com_clr( cw ) ;
	cw->pl_sw_flag = 1 ;
}

/* the last blow's end, no for the blow */
static void pl2f_sp3_exit( PLAYER_WORK *w, Sint8 no )
{
	w->routine_3 = 4 ;
	pl_char_set( w, 2, no + 22 ) ;
	sp3_rate_sub( w ) ;
}

/* a blow's step forward, by the punch's strength */
static void sp3_rate_set( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 2] = {
		0x40000, -0x800,
		0x50000, -0xa00,
		0x60000, -0xc00,
	} ;

	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	if( w->chr_dir == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/* moved by the frame's step, or by its speed until that stops */
static void sp3_rate_sub( PLAYER_WORK *w )
{
	if( w->cg_type ){
		if( w->cg_type >= 0 ){
			if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_type ;
			else w->xyz.x.w.h += w->cg_type ;
			w->cg_type = 0 ;
		}
		if( w->rate_x ){
			pl_rate_add_x( w ) ;
			if( ( w->rate_x ^ w->rate_gx ) >= 0 ){
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
			}
		}
	}
}

/* his cry, again every sixteen frames while it lasts */
static void sp3_se_set( PLAYER_WORK *w )
{
	if( PL2F_LW( w )->voice_cnt == 0 ){
		if( w->cg_prm & 2 ) PL2F_LW( w )->voice_cnt = 2 ;
		else return ;
	}
	else {
		if( -- w->utimer ) return ;
		if( PL2F_LW( w )->voice_cnt == 0 ) return ;
		PL2F_LW( w )->voice_cnt -- ;
	}
	w->utimer = 16 ;
	CpSnd_pl_vo_Req( w, 41 ) ;
}

/****************************************************************/
/*			The Stinger: a leap and a knife thrown from it		*/
/****************************************************************/
static void pl2f_sp4( PLAYER_WORK *w )
{
	static void ( *pl2f_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp40,
		pl2f_sp41,
		pl2f_sp42,
		pl2f_sp43,
		pl2f_sp44,
		pl2f_sp45,
		pl_suki_move,
	} ;

	PL2F_LW( w )->ef_cnt ++ ;
	pl2f_sp4_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
	PL2F_LW( w )->next_flag = 0 ;
	super_add( w, 4 ) ;
	em2f_sp_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl2f_sp41( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[2 * 3] = {
		0x88000, 0x98000, 0xa8000,
		-0x6800, -0x7800, -0x8800,
	} ;

	if( PL2F_LW( w )->next_flag == 0 ) sp4_shot_ck( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = spd_tbl[w->atck_level] ;
		w->rate_gy = spd_tbl[w->atck_level + 3] ;
		CpSnd_pl_vo_Req( w, 8 ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2f_sp42( PLAYER_WORK *w )
{
	if( PL2F_LW( w )->next_flag == 0 ) sp4_shot_ck( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl2f_sp45_land( w ) ;
	}
	else {
		if( ( Uint16 )( w->land_pos + 24 ) < ( Uint16 )w->xyz.y.w.h && PL2F_LW( w )->next_flag ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 15 ) ;
			return ;
		}
		pl_char_move( w ) ;
	}
}

static void pl2f_sp43( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( w->cg_type == 1 ){
		if( ( ew = pshl2f_set( w, 0, w->dir ) ) != NULL ){
			ew->atck_level = w->dir ;
			w->rate_x = 0 ;
			w->rate_y = 0 ;
		}
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->timer0 = 2 ;
	}
	pl_char_move( w ) ;
}

static void pl2f_sp44( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

static void pl2f_sp45( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl2f_sp45_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl2f_sp45_land( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	w->jump_flag = 0 ;
	land_pos_set( w ) ;
	pl_land_sd( w ) ;
	pl_char_set( w, 2, 18 ) ;
}

/* any button, the knife's strength; the computer's by its own reading */
static void sp4_shot_ck( PLAYER_WORK *w )
{
	PL2F_BTN bt ;

	if( w->pl_enemy_flag ){
		if( em2f_sp_move( w ) ){
			bt = pl2f_sp_atck_sub( w ) ;
			w->dir = bt.no ;
		}
	}
	else if( w->pl_sw_buff.trg & w->pl_sw_buff.on & KEY_BUTTON ){
		bt = pl2f_sp_atck_sub( w ) ;
		w->dir = bt.no ;
	}
}

/****************************************************************/
/*			The Mekong Delta Escape: a roll back, and a punch	*/
/*			in it for the Mekong Delta Attack					*/
/****************************************************************/
static void pl2f_sp5( PLAYER_WORK *w )
{
	static void ( *pl2f_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp50,
		pl2f_sp51,
		pl2f_sp52,
		pl2f_sp53,
		pl2f_sp54,
		pl2f_sp55,
		pl2f_sp56,
		pl_suki_move,
	} ;

	pl2f_sp6_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL2F_LW( w )->next_flag = 0 ;
	em2f_sp_set( w ) ;
	pl_char_set( w, 2, 32 ) ;
}

static void pl2f_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->chr_dir == 0 ){
			w->rate_x = 0x50000 ;
			w->rate_gx = -0x1800 ;
		}
		else {
			w->rate_x = -0x50000 ;
			w->rate_gx = 0x1800 ;
		}
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		CpSnd_pl_vo_Req( w, 8 ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2f_sp52( PLAYER_WORK *w )
{
	if( !w->cg_type && PL2F_LW( w )->next_flag == 0 ) sp5_shot_ck( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->hit_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 33 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2f_sp53( PLAYER_WORK *w )
{
	if( !w->cg_type && PL2F_LW( w )->next_flag == 0 ) sp5_shot_ck( w ) ;
	if( w->cg_end_flag < 0 ){
		if( PL2F_LW( w )->next_flag == 0 ) pl_to_sit( w ) ;
		else if( PL2F_LW( w )->next_flag < 0 ) pl2f_sp53_e3( w ) ;
		else pl2f_sp53_e1( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the Mekong Delta Attack: a dive forward, its length by the punch */
static void pl2f_sp53_e1( PLAYER_WORK *w )
{
	static Sint8 sp53_time_tbl[4] = { 16, 20, 24, 0 } ;

	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_sliding_sd( w ) ;
	CpSnd_pl_vo_Req( w, 29 ) ;
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
	w->timer1 = 7 ;
	w->timer0 = sp53_time_tbl[w->dir & 3] ;
	if( !w->chr_dir ){
		w->rate_x = -0x30000 ;
		w->rate_gx = -0x8000 ;
	}
	else {
		w->rate_x = 0x30000 ;
		w->rate_gx = 0x8000 ;
	}
	pl_char_set( w, 2, w->dir + 34 ) ;
}

/* another roll, unless the round's play has stopped */
static void pl2f_sp53_e3( PLAYER_WORK *w )
{
	if( !( Sys->round_clr_flag | Sys->time_over_flag ) ){
		w->routine_3 ++ ;
		PL2F_LW( w )->next_flag = 0 ;
		super_add( w, 4 ) ;
		pl_char_set( w, 2, 32 ) ;
	}
	else pl_to_sit( w ) ;
}

static void pl2f_sp54( PLAYER_WORK *w )
{
	Sint8 dir ;

	pl_rate_add( w ) ;
	if( w->hit_flag == 0 ){
		if( -- w->timer0 >= 0 ){
			dir = w->chr_dir == 0 ? 1 : 2 ;
			if( w->kabe_flag != dir ){
				w->timer1 ++ ;
				w->timer1 &= 7 ;
				if( w->timer1 == 0 ) ;	/* an empty test, there in the arcade's code */
				pl_char_move( w ) ;
				return ;
			}
		}
		else {
			pl2f_sp54_miss( w ) ;
			return ;
		}
	}
	pl2f_sp54_e( w ) ;
}

/* a hop up off the dive */
static void pl2f_sp54_e( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0x8000 ;
	if( w->chr_dir == 0 ){
		w->rate_x = 0x20000 ;
		w->rate_gx = 0x1000 ;
	}
	else {
		w->rate_x = -0x20000 ;
		w->rate_gx = -0x1000 ;
	}
	pl_char_move( w ) ;
}

static void pl2f_sp54_miss( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->jump_flag = 0 ;
	w->xyz.x.w.l = 0 ;
	land_pos_set( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl2f_sp55( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 37 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2f_sp56( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		w->xyz.x.w.l = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 38 ) ;
	}
	else pl_char_move( w ) ;
}

/* a punch for the attack; the computer's by its own reading */
static void sp5_shot_ck( PLAYER_WORK *w )
{
	PL2F_BTN bt ;

	if( w->pl_enemy_flag ){
		if( em2f_sp_move( w ) ){
			bt = pl2f_sp_atck_sub( w ) ;
			w->dir = bt.no ;
			PL2F_LW( w )->next_flag = 1 ;
		}
	}
	else if( w->pl_sw_buff.trg & w->pl_sw_buff.on & KEY_PUNCH ){
		bt = pl2f_sp_atck_sub( w ) ;
		w->dir = bt.no ;
		PL2F_LW( w )->next_flag = 1 ;
	}
}

/****************************************************************/
/*			The Mekong Delta Air Raid: a leap at the opponent,	*/
/*			steered, and a blow from it							*/
/****************************************************************/
static void pl2f_sp6( PLAYER_WORK *w )
{
	static void ( *pl2f_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp60,
		pl2f_sp61,
		pl2f_sp62,
		pl2f_sp63,
		pl2f_sp64,
		pl2f_sp65,
		pl2f_sp66,
	} ;

	pl2f_sp6_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL2F_LW( w )->next_flag = 0 ;
	super_add( w, 4 ) ;
	em2f_sp_set( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

/* the leap, longer the nearer the opponent */
static void pl2f_sp61( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint32 x ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x4800 ;
		x = em->xyz.x.l - w->xyz.x.l ;
		if( x >= 0 ) x = -x ;
		x += 0x1800000 ;
		if( w->chr_dir ) x = -x ;
		w->rate_x = x >> 5 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, 40 ) ;
		CpSnd_pl_vo_Req( w, 6 ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
	}
	else pl_char_move( w ) ;
}

/* back held high in the leap: he clings to the wall */
static void pl2f_sp62( PLAYER_WORK *w )
{
	Sint8 dir ;
	Sint16 h ;

	pl_rate_add( w ) ;
	h = w->land_pos ;
	if( w->xyz.y.w.h >= h ){
		if( ( Uint16 )w->xyz.y.w.h >= ( Uint16 )( h + 48 ) ){
			dir = w->chr_dir == 0 ? 2 : 1 ;
			if( w->kabe_flag == dir ){
				w->routine_3 ++ ;
				w->rate_y = 0 ;
				w->rate_gy = 0 ;
				pl_char_set( w, 2, 41 ) ;
				pl_trijump_sd( w ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
	}
	else pl2f_sp6_land( w ) ;
}

static void pl2f_sp63( PLAYER_WORK *w )
{
	if( PL2F_LW( w )->next_flag == 0 ) sp6_shot_ck( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x8000 ;
		w->rate_x = w->chr_dir == 0 ? -0x60000 : 0x60000 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2f_sp64( PLAYER_WORK *w )
{
	if( PL2F_LW( w )->next_flag == 0 ) sp6_shot_ck( w ) ;
	pl_rate_add( w ) ;
	pl2f_lever_sub( w, 3 ) ;
	if( cmd_KKK_check( w ) == 1 && w->jump_flag && w->rate_y < 0 && ( Uint16 )( w->land_pos + 32 ) >= ( Uint16 )w->xyz.y.w.h ){
		w->dir = ( w->pl_sw_buff.new & KEY_FORWARD ) == 0 ? -1 : 1 ;
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		return ;
	}
	if( PL2F_LW( w )->next_flag ){
		w->routine_3 ++ ;
		if( pl2f_jlv_k1_ck( w ) ) pl2f_jlv_k1_set( w ) ;
		else sp6_jatck_sub( w ) ;
	}
	else {
		if( land_pos_ck( w ) == 1 ) pl2f_sp6_land( w ) ;
		else pl_char_move( w ) ;
	}
}

static void pl2f_sp65( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl2f_lever_sub( w, 5 ) ;
	if( land_pos_ck( w ) == 1 ) pl2f_sp6_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl2f_sp66( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl2f_sp6_land( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	w->jump_flag = 0 ;
	land_pos_set( w ) ;
	pl_land_sd( w ) ;
	pl_char_set( w, 2, 43 ) ;
}

/* steered by the stick, n dots a frame */
static void pl2f_lever_sub( PLAYER_WORK *w, Sint16 n )
{
	if( w->pl_enemy_flag == 0 && w->pl_sw_buff.new & ( KEY_FORWARD | KEY_BACK ) ){
		if( ( w->chr_dir == 0 && w->pl_sw_buff.new & KEY_FORWARD ) || ( w->chr_dir != 0 && w->pl_sw_buff.new & KEY_BACK ) ) n = -n ;
		w->xyz.x.w.h += n ;
	}
}

/* the blow: a jumping attack of the button read */
static void sp6_jatck_sub( PLAYER_WORK *w )
{
	int no ;

	if( w->atck_kind == 0 ) no = w->atck_level + 24 ;
	else no = w->atck_level + 27 ;
	pl_char_set( w, 3, no ) ;
	w->dir = 1 ;
}

/* any button, the blow's */
static void sp6_shot_ck( PLAYER_WORK *w )
{
	PL2F_BTN bt ;

	if( w->pl_enemy_flag ){
		if( em2f_sp_move( w ) ){
			bt = pl2f_sp_atck_sub( w ) ;
			w->atck_level = bt.no ;
			w->atck_kind = bt.kick ;
		}
	}
	else if( w->pl_sw_buff.trg & w->pl_sw_buff.on & KEY_BUTTON ){
		bt = pl2f_sp_atck_sub( w ) ;
		w->atck_level = bt.no ;
		w->atck_kind = bt.kick ;
	}
}

/****************************************************************/
/*			A run forward, and a leaping blow by a punch in it	*/
/****************************************************************/
static void pl2f_sp7( PLAYER_WORK *w )
{
	static void ( *pl2f_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp70,
		pl2f_sp71,
		pl2f_sp72,
		pl2f_sp73,
		pl2f_sp34,
	} ;

	pl2f_sp7_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	em2f_sp_set( w ) ;
	w->timer0 = 8 ;
	w->rate_x = w->chr_dir == 0 ? 0x50000 : -0x50000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
	pl_char_set( w, 2, w->atck_level + 25 ) ;
	CpSnd_cm_vo_Req( w, 63 ) ;
	CpSnd_pl_vo_Req( w, 13 ) ;
}

static void pl2f_sp71( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PL2F_BTN bt ;

	if( w->cg_type == 0 && sp7_shot_ck( w ) ){
		pl2f_atck_sub_ck( w, &bt ) ;
		w->dir = bt.no ;
		pl2f_sp7_atck_set( w ) ;
		return ;
	}
	pl_rate_add( w ) ;
	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_sit( w ) ;
		pl_land_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the leap, by the punch's strength */
static void pl2f_sp72( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {
		-0x30000, -0x1000, 0x98000, -0xa000,
		-0x48000, -0x1000, 0x98000, -0xa000,
		-0x60000, -0x1000, 0x98000, -0xa000,
	} ;

	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->dir * 4] ;
		w->rate_gx = spd_tbl[w->dir * 4 + 1] ;
		w->rate_y = spd_tbl[w->dir * 4 + 2] ;
		w->rate_gy = spd_tbl[w->dir * 4 + 3] ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl2f_sp73( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 31 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2f_sp7_atck_set( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->dir + 28 ) ;
}

/* a punch just pressed; the computer's by its own reading */
static Uint16 sp7_shot_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 ) return w->pl_sw_buff.trg & w->pl_sw_buff.on & KEY_PUNCH ;
	return em2f_sp_move( w ) ;
}

/****************************************************************/
/*			The dive: down and a medium kick in the air, and	*/
/*			a bounce off the floor								*/
/****************************************************************/
static void pl2f_sp8( PLAYER_WORK *w )
{
	static void ( *pl2f_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp80,
		pl2f_sp81,
		pl2f_sp82,
		pl2f_sp83,
		pl2f_sp84,
	} ;

	pl2f_sp8_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x >>= 1 ;
	pl_char_set( w, 2, 57 ) ;
	pl2f_sp81( w ) ;
	PL2F_LW( w )->dive_flag = 1 ;
	w->hit_flag = 0 ;
}

static void pl2f_sp81( PLAYER_WORK *w )
{
	if( pl_jump_sub( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		if( w->hit_flag == 0 ){
			pl_char_set( w, 2, 2 ) ;
			CpSnd_pl_vo_Req( w, 43 ) ;
		}
		else {
			pl_land_sd( w ) ;
			pl_to_sit( w ) ;
		}
	}
	else pl_char_move( w ) ;
}

/* the bounce, back or forward */
static void pl2f_sp82( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
		if( w->dir < 0 ){
			no = 4 ;
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x500 ;
		}
		else {
			no = 3 ;
			w->rate_x = -0x38000 ;
			w->rate_gx = 0x500 ;
		}
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, no ) ;
	}
	else pl_char_move( w ) ;
}

/* falling from the bounce: an ordinary jump's fall */
static void pl2f_sp83( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl2f_sp84( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		w->xyz.x.w.l = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_to_sit( w ) ;
	}
	else pl_char_move( w ) ;
}

/* down and a medium kick pressed (not used) */
int pl2f_dive_com_ck( PLAYER_WORK *w )
{
	if( w->pl_sw_buff.new & KEY_DOWN && w->pl_sw_buff.on & KEY_MK ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			The taunt: a grenade thrown up						*/
/****************************************************************/
static void pl2f_sp9( PLAYER_WORK *w )
{
	static void ( *pl2f_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_sp90,
		pl2f_sp91,
		pl_suki_move,
	} ;

	pl2f_sp9_tbl[w->routine_3]( w ) ;
}

static void pl2f_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
#ifndef CVS2_REV2
	w->pl_atck_flag = 0 ;
#endif
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 16 ) ;
	pl_char_set( w, 2, 46 ) ;
}

static void pl2f_sp91( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *sw ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( ( ew = pls2f_set( w, 6, 0 ) ) != NULL ){
			if( ( sw = pshl2f_set( w, 2, 0 ) ) != NULL ) sw->ef_w = ew ;
		}
	}
}

/****************************************************************/
/*			A slide forward										*/
/****************************************************************/
static void pl2f_spa( PLAYER_WORK *w )
{
	static void ( *pl2f_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl2f_spa0,
		pl2f_spa1,
	} ;

	pl2f_sp3_tbl[w->routine_3]( w ) ;
}

static void pl2f_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->chr_dir ){
		w->rate_x = -0xa0000 ;
		w->rate_gx = 0xa000 ;
	}
	else {
		w->rate_x = 0xa0000 ;
		w->rate_gx = -0xa000 ;
	}
	pl_sliding_sd( w ) ;
	pl_char_set( w, 2, 44 ) ;
}

static void pl2f_spa1( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			A hop, back or forward								*/
/****************************************************************/
static void pl2f_spb( PLAYER_WORK *w )
{
	if( w->routine_3 == 0 ) pl2f_spb0( w ) ;
	else pl2f_spb1( w ) ;
}

static void pl2f_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_enemy_flag ) w->dir = w->em_dir ;
	pl_char_set( w, 2, 8 ) ;
}

static void pl2f_spb1( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_end_flag < 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
		w->jump_flag = 1 ;
		w->pl_stand_flag = 0 ;
		if( w->dir < 0 ){
			w->rate_x = 0x78000 ;
			w->rate_y = 0x74000 ;
			w->rate_gx = -0x500 ;
			w->rate_gy = -0x5a00 ;
			no = 11 ;
		}
		else {
			no = 10 ;
			w->rate_x = -0x78000 ;
			w->rate_y = 0x70000 ;
			w->rate_gx = 0x500 ;
			w->rate_gy = -0x5a00 ;
		}
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, no ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			Both kicks in the air: a drop to the floor and a	*/
/*			bounce off it										*/
/****************************************************************/
static void pl2f_spc( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2f_spc0,
		pl2f_spc1,
		pl2f_spc2,
		pl2f_spc3,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2f_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gy = -0x6000 ;
	super_add( w, 4 ) ;
	pl2f_spc1( w ) ;
}

static void pl2f_spc1( PLAYER_WORK *w )
{
	Uint16 h ;

	if( pl_jump_sub( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, 2 ) ;
		return ;
	}
	h = w->xyz.y.w.h - w->land_pos ;
	if( h <= 16 ) pl_char_set( w, 2, 7 ) ;
	else if( h <= 32 ) pl_char_set( w, 2, 6 ) ;
	else pl_char_move( w ) ;
}

/* the bounce, back or forward */
static void pl2f_spc2( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
		if( w->dir < 0 ){
			no = 4 ;
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x500 ;
		}
		else {
			no = 3 ;
			w->rate_x = -0x38000 ;
			w->rate_gx = 0x500 ;
		}
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, no ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2f_spc3( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
		return ;
	}
	if( pl_jump_sub( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 5 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: a toss, and a leap with the opponent	*/
/*			to slam them down									*/
/****************************************************************/
void pl2f_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl2f_nage00,
		pl2f_nage01,
		pl2f_nage02,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl2f_nage10,
		pl2f_nage11,
		pl2f_nage12,
		pl2f_nage13,
		pl2f_nage14,
		pl2f_nage15,
		pl2f_nage16,
	} ;

	if( w->nage_status == 0 ){
		tbl0[w->routine_3]( w ) ;
		catch_hosei0( w ) ;
	}
	else tbl1[w->routine_3]( w ) ;
}

/* turned round; the computer's toward the screen's middle */
static void pl2f_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	if( w->pl_enemy_flag != 0 ){
		w->chr_dir = 0 ;
		if( scroll_work.center_x.w.h < w->xyz.x.w.h ) w->chr_dir ++ ;
	}
	pl_char_set( w, 2, 0 ) ;
}

static void pl2f_nage01( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 38 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2f_nage02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2f_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	PL2F_LW( w )->ef_col_flag = 0 ;
	if( w->pl_enemy_flag ){
		w->chr_dir = 0 ;
		if( scroll_work.center_x.w.h < w->xyz.x.w.h ) w->chr_dir ++ ;
	}
	pl_char_set( w, 2, 1 ) ;
	catch_hosei1( w ) ;
}

static void pl2f_nage11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		em->scr_stop_req = 0 ;
		pls2f_set( w, 5, 0 ) ;
		pls2f_set( w, 5, 1 ) ;
		pls2f_set( w, 5, 2 ) ;
	}
	else catch_hosei1( w ) ;
}

/* the leap */
static void pl2f_nage12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->rate_y = 0x28000 ;
		w->rate_gy = -0x4000 ;
		if( w->chr_dir == 0 ){
			w->rate_x = -0xa0000 ;
			w->rate_gx = 0x2000 ;
		}
		else {
			w->rate_x = 0xa0000 ;
			w->rate_gx = -0x2000 ;
		}
	}
	catch_hosei4( w ) ;
}

static void pl2f_nage13( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( em->down_flag != 0 ){
			PL2F_LW( w )->ef_col_flag = 1 ;
			CpSnd_pl_vo_Req( w, 26 ) ;
		}
	}
	catch_hosei4( w ) ;
}

/* the slam */
static void pl2f_nage14( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		em->xyz.x.w.l = 0 ;
		if( em->down_flag == 0 ) catch_out( w, 40 ) ;
		else catch_out( w, 39 ) ;
	}
	else catch_hosei4( w ) ;
}

static void pl2f_nage15( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->xyz.x.w.l = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else catch_hosei4( w ) ;
}

static void pl2f_nage16( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the button read for a move's next blow; the computer's from its own choice */
static PL2F_BTN pl2f_sp_atck_sub( PLAYER_WORK *w )
{
	PL2F_BTN bt ;

	PL2F_LW( w )->next_flag = -1 ;
	if( !w->pl_enemy_flag ) pl2f_atck_sub_ck( w, &bt ) ;
	else {
		bt.no = PL2F_LW( w )->cpu_btn ;
		bt.kick = PL2F_LW( w )->cpu_kick ;
	}
	return bt ;
}

/* whether the computer presses its next button now, by its way of play */
static int em2f_sp_move( PLAYER_WORK *w )
{
	static int ( *em2f_sp_move_jmp[16] )( PLAYER_WORK *w ) = {
		em2f_sp_move00,
		em2f_sp_move01,
		em2f_sp_move02,
		em2f_sp_move03,
		em2f_sp_move04,
		em2f_sp_move05,
		em2f_sp_move00,
		em2f_sp_move00,
		em2f_sp_move00,
		em2f_sp_move00,
		em2f_sp_move00,
		em2f_sp_move00,
		em2f_sp_move00,
		em2f_sp_move00,
		em2f_sp_move00,
		em2f_sp_move00,
	} ;

	return em2f_sp_move_jmp[w->atck_lever & KEY_LEVER]( w ) ;
}

static int em2f_sp_move00( PLAYER_WORK *w )
{
	if( -- PL2F_LW( w )->cpu_wait < 0 ) return 1 ;
	return 0 ;
}

static int em2f_sp_move01( PLAYER_WORK *w )
{
	return 0 ;
}

static int em2f_sp_move02( PLAYER_WORK *w )
{
	return 1 ;
}

static int em2f_sp_move03( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) return 1 ;
	return 0 ;
}

/* after the wait, with the opponent far enough; the strength by the distance */
static int em2f_sp_move04( PLAYER_WORK *w )
{
	Sint8 no ;

	if( -- PL2F_LW( w )->cpu_wait < 0 ){
		if( ( Uint16 )w->em_target_dist >= 88 ){
			no = 0 ;
			if( ( Uint16 )w->em_target_dist >= 144 ){
				no = 1 ;
				if( ( Uint16 )w->em_target_dist >= 192 ) no = 2 ;
			}
			PL2F_LW( w )->cpu_btn = no ;
			return 1 ;
		}
	}
	return 0 ;
}

/* after the wait, as many times as its count */
static int em2f_sp_move05( PLAYER_WORK *w )
{
	if( PL2F_LW( w )->next_flag == 0 ){
		if( -- PL2F_LW( w )->cpu_wait >= 0 ) return 0 ;
		else if( -- PL2F_LW( w )->cpu_btn >= 0 ) em2f_rnd_time( w ) ;
		else return 0 ;
	}
	return 1 ;
}

/* the computer's choices made as a move starts */
static void em2f_sp_set( PLAYER_WORK *w )
{
	static void ( *em2f_sp_set_jmp[16] )( PLAYER_WORK *w ) = {
		em2f_sp_set00,
		pl2f_lose36,
		em2f_sp_set02,
		em2f_sp_set02,
		em2f_sp_set04,
		em2f_sp_set05,
		em2f_sp_set00,
		em2f_sp_set00,
		em2f_sp_set00,
		em2f_sp_set00,
		em2f_sp_set00,
		em2f_sp_set00,
		em2f_sp_set00,
		em2f_sp_set00,
		em2f_sp_set00,
		em2f_sp_set00,
	} ;

	if( w->pl_enemy_flag ) em2f_sp_set_jmp[w->atck_lever & KEY_LEVER]( w ) ;
}

static void em2f_sp_set00( PLAYER_WORK *w )
{
	em2f_rnd_time( w ) ;
	em2f_rnd_atck( w ) ;
}

static void em2f_sp_set02( PLAYER_WORK *w )
{
	PL2F_LW( w )->cpu_btn = w->atck_level ;
	PL2F_LW( w )->cpu_kick = 0 ;
}

static void em2f_sp_set04( PLAYER_WORK *w )
{
	em2f_rnd_time( w ) ;
}

static void em2f_sp_set05( PLAYER_WORK *w )
{
	Sint16 n ;

	PL2F_LW( w )->cpu_btn = w->atck_level ;
	PL2F_LW( w )->cpu_kick = 0 ;
	em2f_rnd_time( w ) ;
	n = PL2F_LW( w )->cpu_wait ;
	n += n >> 1 ;	/* half as long again */
	PL2F_LW( w )->cpu_wait = n ;
}

/* the computer's wait, shorter the higher its level, and a little at random */
static void em2f_rnd_time( PLAYER_WORK *w )
{
	static Sint16 rnd_time_tbl[32] = {
		30, 26, 24, 22, 20, 18, 16, 15, 14, 13, 12, 11, 10, 10, 9, 9,
		8, 7, 6, 5, 4, 4, 3, 3, 2, 2, 2, 2, 1, 1, 1, 1,
	} ;

	PL2F_LW( w )->cpu_wait = rnd_time_tbl[w->pl_nando] + ( Rnd() & 31 ) ;
}

/* the computer's button at random */
static void em2f_rnd_atck( PLAYER_WORK *w )
{
	static Sint8 rnd_atck_tbl[3] = { 0, 1, 2 } ;

	PL2F_LW( w )->cpu_btn = rnd_atck_tbl[Rnd() % 3] ;
	PL2F_LW( w )->cpu_kick = Rnd() & 1 ;
}

/* the button just pressed, kicks first */
static void pl2f_atck_sub_ck( PLAYER_WORK *w, PL2F_BTN *bt )
{
	Uint16 sw = w->pl_sw_buff.trg ;

	if( sw & KEY_LP ){
		bt->no = 0 ;
		bt->kick = 0 ;
	}
	else if( sw & KEY_MP ){
		bt->no = 1 ;
		bt->kick = 0 ;
	}
	else if( sw & KEY_HP ){
		bt->no = 2 ;
		bt->kick = 0 ;
	}
	else if( sw & KEY_LK ){
		bt->no = 0 ;
		bt->kick = 1 ;
	}
	else if( sw & KEY_MK ){
		bt->no = 1 ;
		bt->kick = 1 ;
	}
	else if( sw & KEY_HK ){
		bt->no = 2 ;
		bt->kick = 1 ;
	}
	else {
		bt->no = 0 ;
		bt->kick = 0 ;
	}
}

/* a medium kick with the stick down: his dive instead */
static int pl2f_jlv_k1_ck( PLAYER_WORK *w )
{
	if( w->atck_kind && w->atck_level == 1 && w->atck_lever & KEY_DOWN ) return 1 ;
	return 0 ;
}

static void pl2f_jlv_k1_set( PLAYER_WORK *w )
{
	w->rate_x >>= 1 ;
	pl_char_set( w, 2, 57 ) ;
}

/* the dash's grab, its attack no struck at x: 1 grabbed, 0 missed, -1 guarded, -2 parried */
static int rolent_catch_ck( PLAYER_WORK *w, int no, Sint32 x )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *hd ;
	FRAME_DATA *cg ;
	Uint8 rc ;
	int act ;
	HIT_DATA *hb ;
	HIT_BOX *pb ;

	if( em->no_catch_cnt || em->muteki_flag || em->muteki_timer || em->hit_muteki_timer || em->ori_muteki_timer ) return 0 ;
	if( !( em->routine_0 == 1 && em->routine_1 == 2 ) ){
		if( !( em->routine_0 == 1 && !em->routine_1 ) ){
			if( !em->grd_disable ){
				if( em->routine_0 != 1 ) return 0 ;
				if( em->routine_1 != 1 ) return 0 ;
				if( em->dam_r_no != 6 && em->dam_r_no != 0 && em->dam_r_no != 1 ) return 0 ;
			}
		}
	}
	if( Sys->game_demo_flag || em->jump_flag || em->catch_flag ) return 0 ;
	if( em->pat_tbl_ptr->head == 0 && em->pat_tbl_ptr->body == 0 && em->pat_tbl_ptr->foot == 0 ) return 0 ;
	hb = &w->atck_tbl_ptr[no] ;
	pb = &em->oshi_tbl_ptr[em->pat_tbl_ptr->catch] ;
	if( hit_range_ck3( w, em, hb, pb, x ) == 0 ) return 0 ;
	hd = &w->atck_tbl_ptr[no] ;
	rc = blocking_ok_ck( em, hd ) ;
	if( rc != 0 ){
		blocking_set( em, w, rc ) ;
		return -2 ;
	}
	rc = jd_ok_ck( em, hd ) ;
	if( rc != 0 ){
#ifdef CVS2_REV2
		em->hit_adrs_buff = hd ;
#endif
		jd_set( em, w, rc, hd ) ;
		return -2 ;
	}
#ifdef CVS2_REV2
	w->gc_1st = 0 ;
#endif
	if( Sys->guard_type[em->pl_id] && em->jump_flag == 0 ){
		if( ( ( act = em->routine_1 ) == 0 && ( em->routine_2 == 0 || em->routine_2 == 1 || em->routine_2 == 2
		     || em->routine_2 == 4 || em->routine_2 == 13 || em->routine_2 == 6 ) )
		 || ( act == 1 && em->dam_type == -1 ) || ( act == 1 && em->routine_2 == 2 ) ){
			switch( Sys->guard_type[em->pl_id] ){
#ifdef CVS2_REV2
			case 0 :	/* on the Dreamcast, a setting that doesn't escape lets the grab go on */
			case 4 :
			case 5 :
			case 6 :
			case 7 :
				break ;
			case 3 :
				if( Rnd() & 1 ) break ;
			case 8 :
			case 9 :
			case 10 :
			case 11 :
			case 12 :
				auto_guard[em->pl_id] = 1 ;
			case 1 :
			case 2 :
				break ;
#else
			case 0 :
			case 4 :
			case 5 :
			case 6 :
			case 7 :
				return 0 ;
				break ;
			case 3 :
				if( Rnd() & 1 ) return 0 ;
				else auto_guard[em->pl_id] = 1 ;
				break ;
			case 1 :
			case 2 :
				break ;
			case 8 :
			case 9 :
			case 10 :
			case 11 :
				auto_guard[em->pl_id] = 1 ;
				break ;
#endif
			}
		}
	}
#ifdef CVS2_REV2
	if( em->grd_disable || em->guard_break_flag || em->oricom_flag || Sys->guard_type[em->pl_id] == 13 || em->pl_damage_flag ){
#else
	if( em->grd_disable || em->guard_break_flag || em->oricom_flag || Sys->guard_type[em->pl_id] == 12 || em->pl_damage_flag ){
#endif
		auto_guard[em->pl_id] = 0 ;
	}
	if( em->code_ptr->guard != 2 ){
		if( !( cg = em->code_ptr )->guard || cg->guard >= 4 || !em->pl_stand_flag ){
			if( auto_guard[em->master_id] ){
				em->pl_stand_flag = 1 ;
				pl_char_set( em, 1, 15 ) ;
				em->chr_dir = em->pl_chr_dir ;
				em->routine_0 = 1 ;
				em->routine_1 = 0 ;
				em->routine_2 = 6 ;
				em->routine_3 = 2 ;
			}
			else {
				ok_catch( w ) ;
				pl_punch2_sd( em ) ;
				return 1 ;
			}
		}
		em->hs_timer = 14 ;
		em->no_catch_cnt = 20 ;
		return -1 ;
	}
	em->hs_timer = 14 ;
	em->no_catch_cnt = 20 ;
	return -1 ;
}

/* whether the attack's box at x meets the opponent's push box */
static int hit_range_ck3( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd, HIT_BOX *pb, Sint32 x )
{
	Sint16 ax, bx, px ;
	Uint16 len, size ;

	px = x >> 16 ;
	if( !w->chr_dir ) ax = hd->box.atari_dx + px ;
	else ax = -hd->box.atari_dx + px ;
	if( !em->chr_dir ) bx = pb->atari_dx + em->xyz.x.w.h ;
	else bx = -pb->atari_dx + em->xyz.x.w.h ;
	len = bx - ax ;
	if( ( Sint16 )len < 0 ) len = -len ;
	size = hd->box.atari_lx + pb->atari_lx ;
	if( size < len ) return 0 ;
	size = hd->box.atari_dy + w->xyz.y.w.h ;
	len = pb->atari_dy + em->xyz.y.w.h ;
	len -= size ;
	if( ( Sint16 )len < 0 ) len = -len ;
	size = hd->box.atari_ly + pb->atari_ly ;
	if( size >= len ) return 1 ;
	return 0 ;
}

/* the held opponent turned and posed by his frame's hold */
static void catch_hosei4( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	PL_DATA_HEAD *hd ;
	Sint32 *tbl ;
	CATCH_POS *cp ;

	hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	em = w->vs_player ;
	tbl = ( Sint32 * )( hd->catch_pos_tbl + w->table_bin->bin_hit ) ;
	cp = ( CATCH_POS * )( tbl[em->pl_type] + w->table_bin->bin_hit ) ;
	cp += w->code_ptr->catch_no ;
	if( w->catch_flag ){
		em->chr_dir = w->chr_dir ^ cp->rl_flag ;
		em->catch_ang = cp->angle << 8 ;
		em->disp_ang = em->catch_ang ;
		if( cp->front_flag == 0 ) em->pl_catch_prio = 0 ;
		else em->pl_catch_prio = 1 ;
		catch_char_set( em, cp->no ) ;
	}
}

static void pl2f_atck_clear( PLAYER_WORK *w )
{
	PL2F_LW( w )->step_no = 0 ;
	PL2F_LW( w )->unk_3dd = 0 ;
	PL2F_LW( w )->unk_3de = 0 ;
	PL2F_LW( w )->unk_3df = 0 ;
}

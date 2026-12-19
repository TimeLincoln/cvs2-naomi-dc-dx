/* Balrog (character 32): his win pose, entrance, normal attacks, special moves, super combos and
   throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl20_def.h"

static void pl20_win0( PLAYER_WORK *w ) ;
static void pl20_win1( PLAYER_WORK *w ) ;
static void pl20_win2( PLAYER_WORK *w ) ;
static void pl20_win3( PLAYER_WORK *w ) ;
static void pl20_appear0( PLAYER_WORK *w ) ;
static void pl20_appear1( PLAYER_WORK *w ) ;
static void pl20_nml_p00( PLAYER_WORK *w ) ;
static void pl20_nml_k00( PLAYER_WORK *w ) ;
static void pl20_sit_p00( PLAYER_WORK *w ) ;
static void pl20_sit_k00( PLAYER_WORK *w ) ;
static void pl20_jatck00( PLAYER_WORK *w ) ;
int cmd_gc20_ck( PLAYER_WORK *w ) ;
static int com_ex_turn_ck( PLAYER_WORK *w ) ;
static int cmd_crzyb_ck( PLAYER_WORK *w ) ;
static int cmd_dshs_ck( PLAYER_WORK *w ) ;
static int cmd_dshu_ck( PLAYER_WORK *w ) ;
static int cmd_gdss_ck( PLAYER_WORK *w ) ;
static int cmd_gdsu_ck( PLAYER_WORK *w ) ;
static int cmd_head_ck( PLAYER_WORK *w ) ;
static int cmd_trnp_lmp( PLAYER_WORK *w ) ;
static int cmd_trnp_lhp( PLAYER_WORK *w ) ;
static int cmd_trnp_mhp( PLAYER_WORK *w ) ;
static int cmd_trnp_lmk( PLAYER_WORK *w ) ;
static int cmd_trnp_lhk( PLAYER_WORK *w ) ;
static int cmd_trnp_mhk( PLAYER_WORK *w ) ;
static int cmd_provoke_hk( PLAYER_WORK *w ) ;
static void pl20_sp0( PLAYER_WORK *w ) ;
static void pl20_sp00( PLAYER_WORK *w ) ;
static void pl20_sp01( PLAYER_WORK *w ) ;
static void pl20_sp02( PLAYER_WORK *w ) ;
static void pl20_sp03( PLAYER_WORK *w ) ;
static void pl20_sp4( PLAYER_WORK *w ) ;
static void pl20_sp40( PLAYER_WORK *w ) ;
static void pl20_sp41( PLAYER_WORK *w ) ;
static void pl20_sp42( PLAYER_WORK *w ) ;
static void pl20_sp43( PLAYER_WORK *w ) ;
static void pl20_sp5( PLAYER_WORK *w ) ;
static void pl20_sp50( PLAYER_WORK *w ) ;
static void pl20_sp51( PLAYER_WORK *w ) ;
static void pl20_sp52( PLAYER_WORK *w ) ;
static void pl20_sp6( PLAYER_WORK *w ) ;
static void pl20_sp60( PLAYER_WORK *w ) ;
static void pl20_sp61( PLAYER_WORK *w ) ;
static void pl20_sp62( PLAYER_WORK *w ) ;
static void pl20_sp63( PLAYER_WORK *w ) ;
static void pl20_sp7( PLAYER_WORK *w ) ;
static void pl20_sp70( PLAYER_WORK *w ) ;
static void pl20_sp71( PLAYER_WORK *w ) ;
static void pl20_sp72( PLAYER_WORK *w ) ;
static void pl20_sp73( PLAYER_WORK *w ) ;
static void pl20_sp74( PLAYER_WORK *w ) ;
static void pl20_sp8( PLAYER_WORK *w ) ;
static void pl20_sp80( PLAYER_WORK *w ) ;
static void pl20_sp81( PLAYER_WORK *w ) ;
static void pl20_sp82( PLAYER_WORK *w ) ;
static void pl20_sp83( PLAYER_WORK *w ) ;
static void pl20_sp84( PLAYER_WORK *w ) ;
static void pl20_sp85( PLAYER_WORK *w ) ;
static void pl20_ratex_sub( PLAYER_WORK *w ) ;
static void smoke_sub( PLAYER_WORK *w ) ;
static void pl20_spc( PLAYER_WORK *w ) ;
static void pl20_spc0( PLAYER_WORK *w ) ;
static void pl20_spc1( PLAYER_WORK *w ) ;
static void pl20_spc2( PLAYER_WORK *w ) ;
static void pl20_spc3( PLAYER_WORK *w ) ;
static void pl20_nage0( PLAYER_WORK *w ) ;
static void pl20_nage1( PLAYER_WORK *w ) ;
static void pl20_catch0_2( PLAYER_WORK *w ) ;
static void pl20_catch0_3( PLAYER_WORK *w ) ;
static void pl20_catch0_4( PLAYER_WORK *w ) ;
static void pl20_nage10( PLAYER_WORK *w ) ;
static void pl20_nage11( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl20_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl20_win( PLAYER_WORK *w )
{
	static void ( *pl20_win_tbl[] )( PLAYER_WORK *w ) = {
		pl20_win0,
		pl20_win1,
		pl20_win2,
		pl20_win3,
	} ;

	pl20_win_tbl[w->routine_3]( w ) ;
}

static void pl20_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl20_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no */
static void pl20_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	w->timer0 = 30 ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

/* two effects at the pose's mark; the end 30 frames after it */
static void pl20_win3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->timer0 ){
			if( -- w->timer0 == 0 ) score_wait_set( w ) ;
		}
	}
	else if( w->cg_type == 9 ){
		w->cg_type = 0 ;
		pl20_eff_set( w, 0, 0 ) ;
		pl20_eff_set( w, 1, 0 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl20_appear( PLAYER_WORK *w )
{
	static void ( *pl20_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl20_appear0,
		pl20_appear1,
	} ;

	pl20_appear_tbl[w->routine_3]( w ) ;
}

static void pl20_appear0( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl20_appear1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl20_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl20_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl20_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sit_k00,
		pl_atck_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl20_jatck00,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 1 ){
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else j_tbl[w->routine_3]( w ) ;
}

/* the punches, near and far */
static void pl20_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 48 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the kicks, near and far */
static void pl20_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl20_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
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

static void pl20_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 16 ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

/* the jumping attacks; the heavy punch straight up is a normal attack of its own */
void pl20_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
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
				w->atck_status = 2 ;
				w->routine_0 = 1 ;
				w->routine_1 = 0 ;
				w->routine_2 = 5 ;
				w->routine_3 = 0 ;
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
				pl_atck_nml( w, 22 ) ;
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
				pl_atck_nml( w, 28 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 29 ) ;
				break ;
			}
		}
	}
}

/* the heavy punch straight up: the stick steers him */
static void pl20_jatck00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->atck_lever & KEY_FORWARD ){
			switch( w->sjump_flag ){
			case -1 :
				w->rate_x = -0x10000 ;
				break ;
			case 0 :
				w->rate_x = -0x18000 ;
				break ;
			case 1 :
				w->rate_x = -0x28000 ;
				break ;
			}
			if( w->chr_dir ) w->rate_x = -w->rate_x ;
		}
		else if( w->atck_lever & KEY_BACK ){
			switch( w->sjump_flag ){
			case -1 :
				w->rate_x = 0x10000 ;
				break ;
			case 0 :
				w->rate_x = 0x18000 ;
				break ;
			case 1 :
				w->rate_x = 0x28000 ;
				break ;
			}
			if( w->chr_dir ) w->rate_x = -w->rate_x ;
		}
		else w->rate_x = 0 ;
	}
	else w->rate_x = 0 ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl20_special_ck( PLAYER_WORK *w )
{
	if( com_ex_turn_ck( w ) ) return ;
	if( cmd_crzyb_ck( w ) ) return ;
	if( cmd_dshs_ck( w ) ) return ;
	if( cmd_dshu_ck( w ) ) return ;
	if( cmd_gdss_ck( w ) ) return ;
	if( cmd_gdsu_ck( w ) ) return ;
	if( cmd_head_ck( w ) ) return ;
	if( cmd_trnp_lmp( w ) ) return ;
	if( cmd_trnp_lhp( w ) ) return ;
	if( cmd_trnp_mhp( w ) ) return ;
	if( cmd_trnp_lmk( w ) ) return ;
	if( cmd_trnp_lhk( w ) ) return ;
	if( cmd_trnp_mhk( w ) ) return ;
	if( cmd_provoke_hk( w ) ) return ;
	if( cmd_gc20_ck( w ) ) return ;
}

/* the EX move */
int cmd_gc20_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Gigaton Blow: back held, forward, back, forward and a kick, level 3 only */
static int com_ex_turn_ck( PLAYER_WORK *w )
{
	if( chg_4646k_check( w, &w->com_w[7] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Crazy Buffalo: back held, forward, back, forward and a punch */
static int cmd_crzyb_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( chg_4646p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Straight: back held, then forward and a punch */
static int cmd_dshs_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( chg_46p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Upper: back held, then forward and a kick */
static int cmd_dshu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( chg_46k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Ground Straight: back held, then down-forward and a punch */
static int cmd_gdss_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( chg_43p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Ground Upper: back held, then down-forward and a kick */
static int cmd_gdsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( chg_43k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Buffalo Headbutt: down held, then up and a punch */
static int cmd_head_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( chg_28p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Turn Punch: two buttons held and let go, its level by the time held */
static int cmd_trnp_lmp( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;
	int lv ;

	lv = schg_LMP_check( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_trnp_lhp( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;
	int lv ;

	lv = schg_LHP_check( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_trnp_mhp( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;
	int lv ;

	lv = schg_MHP_check( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_trnp_lmk( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;
	int lv ;

	lv = schg_LMK_check( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* this one's command is in com_w[13], but it sets move 14 as the next does */
static int cmd_trnp_lhk( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[13] ;
	int lv ;

	lv = schg_LHK_check( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_trnp_mhk( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[14] ;
	int lv ;

	lv = schg_MHK_check( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_hk( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* which moves a normal attack can be cancelled into */
int em20_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 7 :
		return em_super3_ck( w ) ;
		break ;
	case 8 :
		return em_super_ck( w ) ;
		break ;
	case 6 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
	case 9 :
	case 10 :
	case 11 :
		return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl20_special( PLAYER_WORK *w )
{
	static void ( *pl20_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp0,
		pl20_sp0,
		pl20_sp0,
		pl20_sp0,
		pl20_sp4,
		pl20_sp5,
		pl20_sp6,
		pl20_sp7,
		pl20_sp8,
		pl20_sp5,
		pl20_sp5,
		pl20_sp5,
		pl20_spc,
		pl20_sp5,
		pl20_sp5,
	} ;

	pl20_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void em20_special( PLAYER_WORK *w )
{
	pl20_special( w ) ;
}

/****************************************************************/
/*			The dashes: Straight, Upper and the Ground ones		*/
/****************************************************************/
static void pl20_sp0( PLAYER_WORK *w )
{
	static void ( *pl20_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp00,
		pl20_sp01,
		pl20_sp02,
		pl20_sp03,
	} ;

	pl20_sp0_tbl[w->routine_3]( w ) ;
}

/* the distance by the strength, the blow by the move */
static void pl20_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_y = 0x400000 ;
		break ;
	case 1 :
		w->rate_y = 0x800000 ;
		break ;
	case 2 :
		w->rate_y = 0xc00000 ;
		break ;
	}
	super_add( w, 4 ) ;
	w->rate_gy = 64 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = 0 ;
	w->timer0 = 255 ;
	if( w->pl_sp_kind >= 2 ) w->pl_stand_flag = 1 ;
	else w->pl_stand_flag = 0 ;
	w->rate_x = 0x80000 ;
	switch( w->pl_sp_kind ){
	case 0 :
		pl_char_set( w, 2, w->atck_level + 11 ) ;
		break ;
	case 1 :
		pl_char_set( w, 2, w->atck_level + 14 ) ;
		break ;
	case 2 :
		pl_char_set( w, 2, w->atck_level + 17 ) ;
		break ;
	case 3 :
		pl_char_set( w, 2, w->atck_level + 20 ) ;
		break ;
	}
	CpSnd_cm_vo_Req( w, 61 ) ;
	ef_smoke_attack_set( w, 16 ) ;
}

/* the run in: it ends at its distance, near the opponent or at a wall */
static void pl20_sp01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint8 end = 0 ;
	Sint16 len ;

	w->rate_y -= w->rate_x ;
	if( w->rate_y < 0 || w->pl_oshi_flag ) end = 1 ;
	else {
		len = w->xyz.x.w.h - em->xyz.x.w.h ;
		if( len < 0 ) len = -len ;
		if( w->rate_gy > len ) end = 1 ;
		else if( w->kabe_flag & ( 1 << w->chr_dir ) ) end = 1 ;
		else {
			smoke_sub( w ) ;
			pl20_ratex_sub( w ) ;
			if( !w->cg_type ) pl_char_move( w ) ;
		}
	}
	if( end ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		w->rate_gx = -0xa000 ;
		pl_char_move( w ) ;
	}
}

static void pl20_sp02( PLAYER_WORK *w )
{
	pl20_ratex_sub( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		CpSnd_cm_vo_Req( w, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the low ones end crouching */
static void pl20_sp03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->pl_sp_kind >= 2 ) pl_to_sit( w ) ;
		else pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The Buffalo Headbutt								*/
/****************************************************************/
static void pl20_sp4( PLAYER_WORK *w )
{
	static void ( *pl20_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp40,
		pl20_sp41,
		pl20_sp42,
		pl20_sp43,
		pl_suki_move,
	} ;

	pl20_sp4_tbl[w->routine_3]( w ) ;
}

static void pl20_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x68000 ;
		w->rate_gx = -0x5800 ;
		break ;
	case 1 :
		w->rate_x = 0x88000 ;
		w->rate_gx = -0x2800 ;
		break ;
	case 2 :
		w->rate_x = 0xa8000 ;
		w->rate_gx = 0 ;
		break ;
	}
	w->rate_y = 0xc0000 ;
	w->rate_gy = -0x12000 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 34 ) ;
}

static void pl20_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		CpSnd_pl_vo_Req( w, 38 ) ;
		ef_jmp_set( w ) ;
	}
}

/* up, then a fall straight down */
static void pl20_sp42( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x7000 ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl20_sp43( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The Turn Punch										*/
/****************************************************************/
static void pl20_sp5( PLAYER_WORK *w )
{
	static void ( *pl20_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp50,
		pl20_sp51,
		pl20_sp52,
		pl_suki_move,
	} ;

	pl20_sp5_tbl[w->routine_3]( w ) ;
}

static void pl20_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL20_LW( w )->punch_cnt = w->atck_level ;
	w->timer0 = 24 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 23 ) ;
}

/* the step in, faster by the level */
static void pl20_sp51( PLAYER_WORK *w )
{
	static Sint32 sp51_tbl[] = {
		0x70000, 0x80000, 0x90000, 0xa0000, 0xb0000,
		0xc0000, 0xd0000, 0xe0000, 0xf0000, 0x100000,
	} ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = sp51_tbl[w->atck_level] ;
		w->rate_gx = -0x6000 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp52( PLAYER_WORK *w )
{
	smoke_sub( w ) ;
	pl20_ratex_sub( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The taunt											*/
/****************************************************************/
static void pl20_sp6( PLAYER_WORK *w )
{
	static void ( *pl20_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp60,
		pl20_sp61,
		pl20_sp62,
		pl20_sp63,
		pl_suki_move,
	} ;

	pl20_sp6_tbl[w->routine_3]( w ) ;
}

static void pl20_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 50 ) ;
	provoke_gauge_up( w ) ;
	if( Rnd() & 1 ) CpSnd_pl_vo_Req( w, 16 ) ;
	else CpSnd_pl_vo_Req( w, 17 ) ;
}

static void pl20_sp61( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 51 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp62( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 52 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp63( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 55 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The Gigaton Blow									*/
/****************************************************************/
static void pl20_sp7( PLAYER_WORK *w )
{
	static void ( *pl20_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp70,
		pl20_sp71,
		pl20_sp72,
		pl20_sp73,
		pl20_sp74,
		pl_suki_move,
	} ;

	pl20_sp7_tbl[w->routine_3]( w ) ;
}

static void pl20_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_special_req = 0 ;
	w->timer0 = 255 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl20_eff_set( w, 5, 0 ) ;
	pl20_eff_set( w, 6, 0 ) ;
	pl_char_set( w, 2, 49 ) ;
}

static void pl20_sp71( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 50, 68 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the step in, with his shot */
static void pl20_sp73( PLAYER_WORK *w )
{
	static Sint32 sp73_tbl[] = {
		0xd0000, 0xe0000, 0xf0000,
	} ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		pshl20_00_set( w, 0 ) ;
		w->rate_x = sp73_tbl[w->atck_level] ;
		w->rate_gx = -0x6000 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		CpSnd_pl_vo_Req( w, 22 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp74( PLAYER_WORK *w )
{
	pl20_ratex_sub( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The Crazy Buffalo									*/
/****************************************************************/
static void pl20_sp8( PLAYER_WORK *w )
{
	static void ( *pl20_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp80,
		pl20_sp81,
		pl20_sp82,
		pl20_sp83,
		pl20_sp84,
		pl20_sp85,
		pl_suki_move,
	} ;

	pl20_sp8_tbl[w->routine_3]( w ) ;
}

/* a punch more for each level */
static void pl20_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_special_req = 0 ;
	w->timer0 = 12 ;
	combo_calc( w ) ;
	PL20_LW( w )->punch_max = w->atck_level + 1 ;
	PL20_LW( w )->punch_cnt = w->atck_level + 1 ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl20_sp81( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -21, 84 ) ;
	}
	pl_char_move( w ) ;
}

/* the first punch: an upper while a kick is held */
static void pl20_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->rate_gy = 0x400000 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0xa000 ;
		w->timer0 = 12 ;
		if( w->pl_sp_buff.new & KEY_KICK ) pl_char_set( w, 2, w->atck_level + 43 ) ;
		else pl_char_set( w, 2, w->atck_level + 40 ) ;
		CpSnd_pl_vo_Req( w, 39 ) ;
		ef_smoke_attack_set( w, 20 ) ;
	}
}

/* the punches after: each a straight or an upper, the last its own */
static void pl20_sp83( PLAYER_WORK *w )
{
	int no ;

	if( !w->cg_type ){
		if( w->rate_x ){
			smoke_sub( w ) ;
			pl20_ratex_sub( w ) ;
			if( w->rate_x < 0 ) w->rate_x = 0 ;
		}
		if( w->cg_end_flag < 0 ){
			w->rate_x = 0x80000 ;
			w->rate_gx = -0xa000 ;
			w->timer0 = 12 ;
			if( !w->pl_enemy_flag ){
				if( w->pl_sp_buff.new & KEY_KICK ) no = 43 ;
				else no = 40 ;
			}
			else if( w->jump_flag ) no = 40 ;
			else no = 43 ;
			PL20_LW( w )->punch_cnt -- ;
			if( PL20_LW( w )->punch_cnt < 0 ){
				w->routine_3 ++ ;
				no = w->atck_level + 46 ;
			}
			pl_char_set( w, 2, no ) ;
			CpSnd_cm_vo_Req( w, 61 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl20_sp84( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl20_sp85( PLAYER_WORK *w )
{
	smoke_sub( w ) ;
	pl20_ratex_sub( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/* pl_rate_dir_x's own copy */
static void pl20_ratex_sub( PLAYER_WORK *w )
{
	if( w->chr_dir ) w->xyz.x.l += w->rate_x ;
	else w->xyz.x.l -= w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/* does nothing; called before each of his steps forward */
static void smoke_sub( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The EX move: a Buffalo Headbutt						*/
/****************************************************************/
static void pl20_spc( PLAYER_WORK *w )
{
	static void ( *pl20_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl20_spc0,
		pl20_spc1,
		pl20_spc2,
		pl20_spc3,
		pl_suki_move,
	} ;

	pl20_spc_tbl[w->routine_3]( w ) ;
}

static void pl20_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	w->rate_x = 0x68000 ;
	w->rate_gx = -0x5800 ;
	w->rate_y = 0xc0000 ;
	w->rate_gy = -0x12000 ;
	pl_char_set( w, 2, 7 ) ;
}

static void pl20_spc1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		CpSnd_pl_vo_Req( w, 38 ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl20_spc2( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x7000 ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl20_spc3( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl20_nage( PLAYER_WORK *w )
{
	static void ( *pl20_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl20_nage0,
		pl20_nage1,
		pl20_catch0_2,
		pl20_catch0_3,
		pl20_catch0_4,
		pl_suki_move,
	} ;
	static void ( *pl20_nage_tbl1[] )( PLAYER_WORK *w ) = {
		pl20_nage10,
		pl20_nage11,
	} ;

	if( !w->nage_status ) pl20_nage_tbl[w->routine_3]( w ) ;
	else pl20_nage_tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the throw forward: a blow at the mark; from step 2, held and punched */
static void pl20_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 1 ) ;
}

static void pl20_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, -72, 56 ) ;
		catch_out( w, 92 ) ;
		CpSnd_cm_vo_Req( w->vs_player, 2 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl20_catch0_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 2, 60 ) ;
	pl20_catch0_3( w ) ;
}

/* a punch at each mark, until the opponent is beaten or breaks free */
static void pl20_catch0_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		ef_phit_set( w, -46, 70 ) ;
		if( w->timer0 == 0 ){
			w->timer0 ++ ;
			catch_dm_calc( w, 100 ) ;
		}
		else catch_dm_calc( w, 101 ) ;
		if( em->damage_new < 0 ){
			w->routine_3 ++ ;
			catch_out( w, 99 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 != 0 && pl_nige_check( w, em ) == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 99 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl20_catch0_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
}

/* the throw behind: turned round, and slammed down at the mark */
static void pl20_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	pl_char_set( w, 2, 5 ) ;
}

static void pl20_nage11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 98 ) ;
		CpSnd_cm_vo_Req( em, 5 ) ;
#ifdef CVS2_REV2
		Vib_req( w->pl_id, 3 ) ;
#endif
		ef_sp_gr_hit_set( em, 0, 0 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* his commands cleared, all but the buttons held for the Turn Punch */
void pl20_command_clr( PLAYER_WORK *w )
{
	pl_com_clr( &w->com_w[0] ) ;
	pl_com_clr( &w->com_w[1] ) ;
	pl_com_clr( &w->com_w[2] ) ;
	pl_com_clr( &w->com_w[3] ) ;
	pl_com_clr( &w->com_w[4] ) ;
	pl_com_clr( &w->com_w[6] ) ;
	pl_com_clr( &w->com_w[7] ) ;
	pl_com_clr( &w->com_w[8] ) ;
}

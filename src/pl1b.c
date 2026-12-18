/* Benimaru (character 27): his win poses, entrance, normal attacks, special moves, super combos and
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
#include "pl_sub.h"
#include "pl1b_def.h"

static void pl1b_win0( PLAYER_WORK *w ) ;
static void pl1b_win1( PLAYER_WORK *w ) ;
static void pl1b_win2( PLAYER_WORK *w ) ;
static void pl1b_win3( PLAYER_WORK *w ) ;
static void pl1b_appear0( PLAYER_WORK *w ) ;
static void pl1b_appear1( PLAYER_WORK *w ) ;
static void pl1b_nml_p00( PLAYER_WORK *w ) ;
static void pl1b_nml_k00( PLAYER_WORK *w ) ;
static void pl1b_nml_k02( PLAYER_WORK *w ) ;
static void pl1b_nml_k03( PLAYER_WORK *w ) ;
static void pl1b_sit_p00( PLAYER_WORK *w ) ;
static void pl1b_sit_k00( PLAYER_WORK *w ) ;
static void pl1b_jatck00( PLAYER_WORK *w ) ;
static void pl1b_jatck01( PLAYER_WORK *w ) ;
static void pl1b_jatck02( PLAYER_WORK *w ) ;
int cmd_gc1b_ck( PLAYER_WORK *w ) ;
static int com_sp_denei_ck( PLAYER_WORK *w ) ;
static int com_sp_raikou1_ck( PLAYER_WORK *w ) ;
static int com_sp_raijin2_ck( PLAYER_WORK *w ) ;
static int com_sp_raijin1_ck( PLAYER_WORK *w ) ;
static int com_sp_koma_ck( PLAYER_WORK *w ) ;
static int com_sp_iaigeri_ck( PLAYER_WORK *w ) ;
static int com_3dan_ck( PLAYER_WORK *w ) ;
static int com_sp_inazuma_ck( PLAYER_WORK *w ) ;
static int com_sp_core_ck( PLAYER_WORK *w ) ;
static int com_sp_elect_ck( PLAYER_WORK *w ) ;
static int com_sp_provoke_ck( PLAYER_WORK *w ) ;
static void pl1b_sp0( PLAYER_WORK *w ) ;
static void pl1b_sp00( PLAYER_WORK *w ) ;
static void pl1b_sp01( PLAYER_WORK *w ) ;
static void pl1b_sp02( PLAYER_WORK *w ) ;
static void pl1b_sp1( PLAYER_WORK *w ) ;
static void pl1b_sp10( PLAYER_WORK *w ) ;
static void pl1b_sp11( PLAYER_WORK *w ) ;
static void pl1b_sp12( PLAYER_WORK *w ) ;
static void pl1b_sp2( PLAYER_WORK *w ) ;
static void pl1b_sp20( PLAYER_WORK *w ) ;
static void pl1b_sp21( PLAYER_WORK *w ) ;
static void pl1b_sp22( PLAYER_WORK *w ) ;
static void pl1b_sp23( PLAYER_WORK *w ) ;
static void pl1b_sp24( PLAYER_WORK *w ) ;
static void pl1b_sp3( PLAYER_WORK *w ) ;
static void pl1b_sp30( PLAYER_WORK *w ) ;
static void pl1b_sp31( PLAYER_WORK *w ) ;
static void pl1b_sp32( PLAYER_WORK *w ) ;
static void pl1b_sp33( PLAYER_WORK *w ) ;
static void pl1b_sp34( PLAYER_WORK *w ) ;
static void pl1b_sp4( PLAYER_WORK *w ) ;
static void pl1b_sp40( PLAYER_WORK *w ) ;
static void pl1b_sp41( PLAYER_WORK *w ) ;
static void pl1b_sp42( PLAYER_WORK *w ) ;
static void pl1b_sp43( PLAYER_WORK *w ) ;
static void pl1b_sp44( PLAYER_WORK *w ) ;
static void pl1b_sp5( PLAYER_WORK *w ) ;
static void pl1b_sp50( PLAYER_WORK *w ) ;
static void pl1b_sp6( PLAYER_WORK *w ) ;
static void pl1b_sp60( PLAYER_WORK *w ) ;
static void pl1b_sp61( PLAYER_WORK *w ) ;
static void pl1b_sp62( PLAYER_WORK *w ) ;
static void pl1b_sp7( PLAYER_WORK *w ) ;
static void pl1b_sp70( PLAYER_WORK *w ) ;
static void pl1b_sp71( PLAYER_WORK *w ) ;
static void pl1b_sp72( PLAYER_WORK *w ) ;
static void pl1b_sp73( PLAYER_WORK *w ) ;
static void pl1b_sp74( PLAYER_WORK *w ) ;
static void pl1b_sp75( PLAYER_WORK *w ) ;
static void pl1b_sp76( PLAYER_WORK *w ) ;
static void pl1b_sp8( PLAYER_WORK *w ) ;
static void pl1b_sp80( PLAYER_WORK *w ) ;
static void pl1b_sp81( PLAYER_WORK *w ) ;
static void pl1b_sp82( PLAYER_WORK *w ) ;
static void pl1b_sp9( PLAYER_WORK *w ) ;
static void pl1b_sp90( PLAYER_WORK *w ) ;
static void pl1b_sp91( PLAYER_WORK *w ) ;
static void pl1b_sp92( PLAYER_WORK *w ) ;
static void pl1b_spa( PLAYER_WORK *w ) ;
static void pl1b_spa0( PLAYER_WORK *w ) ;
static void pl1b_spa1( PLAYER_WORK *w ) ;
static void pl1b_spa2( PLAYER_WORK *w ) ;
static void pl1b_spa3( PLAYER_WORK *w ) ;
static void pl1b_spa4( PLAYER_WORK *w ) ;
static void pl1b_spb( PLAYER_WORK *w ) ;
static void pl1b_spb0( PLAYER_WORK *w ) ;
static void pl1b_spb1( PLAYER_WORK *w ) ;
static void pl1b_spb2( PLAYER_WORK *w ) ;
static void pl1b_nage0( PLAYER_WORK *w ) ;
static void pl1b_nage2( PLAYER_WORK *w ) ;
static void pl1b_nage3( PLAYER_WORK *w ) ;
static void pl1b_nage4( PLAYER_WORK *w ) ;
static void pl1b_nage5( PLAYER_WORK *w ) ;
static void pl1b_nage6( PLAYER_WORK *w ) ;
static void pl1b_jnage0( PLAYER_WORK *w ) ;
static void pl1b_jnage1( PLAYER_WORK *w ) ;
static void pl1b_jnage2( PLAYER_WORK *w ) ;
static void pl1b_jnage3( PLAYER_WORK *w ) ;
static void pl1b_jnage4( PLAYER_WORK *w ) ;
static void pl1b_jnage5( PLAYER_WORK *w ) ;
static void pl1b_jnage6( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects: against Kyo on stages 1 and 2, one more	*/
/****************************************************************/
void pl1b_init( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	efct1b_set( w ) ;
	if( em->pl_type == PL_KYO && ( stage_type == 1 || stage_type == 2 ) ) pls1b_set( w, 7 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl1b_win( PLAYER_WORK *w )
{
	static void ( *pl1b_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_win0,
		pl1b_win1,
		pl1b_win2,
		pl1b_win3,
	} ;

	pl1b_win_tbl[w->routine_3]( w ) ;
}

static void pl1b_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1b_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind: its own against Kyosuke, and pose 3 against an opponent flagged in pl_sex */
static void pl1b_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	if( em->pl_sex == 1 ) w->win_pause_no = 3 ;
	else if( w->win_pause_no == 3 ) w->win_pause_no = 0 ;
	if( em->pl_type == PL_KYOSUKE ){
		w->win_pause_no = 1 ;
		pl_speech( w, 6 ) ;
	}
	else if( win_chr_tbl[w->win_pause_no] == 1 || win_chr_tbl[w->win_pause_no] == 4 ) CpSnd_pl_vo_Req( w, 19 ) ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
	if( win_chr_tbl[w->win_pause_no] == 2 || win_chr_tbl[w->win_pause_no] == 5 ) pls1b_set( w, 4 ) ;
}

static void pl1b_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: its own against Kyo and Kyosuke		*/
/****************************************************************/
void pl1b_appear( PLAYER_WORK *w )
{
	static void ( *pl1b_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_appear0,
		pl1b_appear1,
	} ;

	pl1b_appear_tbl[w->routine_3]( w ) ;
}

static void pl1b_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_KYO || em->pl_type == PL_KYOSUKE ){
		pl_char_set( w, 0, 80 ) ;
		w->timer0 = 62 ;
	}
	else if( em->pl_sex == 1 ) pl_char_set( w, 0, 81 ) ;
	else {
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl1b_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( Sys->wait_appear_flag == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->timer0 = 0 ;
			w->pl_appear_end = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
		else if( em->pl_type == PL_KYOSUKE ){
			if( w->timer0 == 0 ){
				pl_char_move( w ) ;
				if( w->cg_type == 1 ){
					w->cg_type = 0 ;
					pl_speech( w, 5 ) ;
				}
			}
			else w->timer0 -- ;
		}
		else {
			pl_char_move( w ) ;
			if( w->cg_type == 1 ){
				w->cg_type = 0 ;
				pl_speech( w, 0 ) ;
			}
		}
	}
}

/****************************************************************/
/*			The normal attacks, and the kick down from the air	*/
/****************************************************************/
void pl1b_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_nml_k00,
		pl_atck_move,
		pl1b_nml_k02,
		pl1b_nml_k03,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sit_k00,
		pl_atck_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_jatck00,
		pl1b_jatck01,
		pl1b_jatck02,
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
	else if( w->atck_status == 2 ) j_tbl[w->routine_3]( w ) ;
}

/* the punches, near and far */
static void pl1b_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) chr_no = 0 ;
		else chr_no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 44 ) chr_no = 2 ;
		else chr_no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) chr_no = 4 ;
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* the kicks, near and far: forward with the middle one a stepping kick, and the far heavy one
   moving by the stick */
static void pl1b_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 3 ;
			w->rate_x = 0x30000 ;
			if( 0 ) w->rate_x = 0x30000 ;	/* left out of the build */
			w->rate_gx = -0x1800 ;
			rate_x_dir( w ) ;
			chr_no = 32 ;
		}
		else if( w->em_target_dist < 50 ) chr_no = 8 ;
		else chr_no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) chr_no = 10 ;
		else {
			w->routine_3 = 2 ;
			chr_no = 11 ;
			if( w->atck_lever & KEY_BACK ){
				w->rate_x = -0x30000 ;
				w->rate_gx = 0x1800 ;
			}
			else if( w->atck_lever & KEY_FORWARD ){
				w->rate_x = 0x30000 ;
				w->rate_gx = -0x1800 ;
			}
			else {
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
			}
			rate_x_dir( w ) ;
		}
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl1b_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type == 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl1b_nml_k03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type != 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

static void pl1b_sit_p00( PLAYER_WORK *w )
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

static void pl1b_sit_k00( PLAYER_WORK *w )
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

/* the kick down from the air: straight down and forward */
static void pl1b_jatck00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = -0x40000 ;
	w->rate_gy = 0 ;
	w->rate_gx = 0 ;
	if( w->chr_dir ) w->rate_x = 0x40000 ;
	else w->rate_x = -0x40000 ;
	pl1b_jatck01( w ) ;
}

static void pl1b_jatck01( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->pl_stand_flag = 0 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->pl_touroku_flag = 0 ;
		pl_com_clr( &w->sys_com_w[2] ) ;
		pl_to_clr( w ) ;
		if( w->sjump_flag == -1 ){
			w->sjump_flag = 0 ;
			w->timer = 7 ;
		}
		else {
			w->sjump_flag = 0 ;
			w->timer = 0 ;
		}
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, 31 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* the landing, held a while after a hit */
static void pl1b_jatck02( PLAYER_WORK *w )
{
	if( w->timer ) w->timer -- ;
	else if( w->cg_end_flag < 0 ){
		if( pl_sit_ck( w ) == 1 ) pl_to_sit( w ) ;
		else pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* in the air: down with the heavy kick held high enough, the kick down */
void pl1b_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 2 && w->atck_kind && w->atck_lever & KEY_DOWN && w->land_pos + 80 < w->xyz.y.w.h ){
		w->atck_status = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		if( !w->chr_dir ) w->xyz.x.w.h -= 32 ;
		else w->xyz.x.w.h += 32 ;
		pl_atck_nml( w, 30 ) ;
		return ;
	}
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl1b_special_ck( PLAYER_WORK *w )
{
	if( com_sp_elect_ck( w ) ) return ;
	if( com_sp_denei_ck( w ) ) return ;
	if( com_sp_raikou1_ck( w ) ) return ;
	if( com_sp_core_ck( w ) ) return ;
	if( com_sp_raijin2_ck( w ) ) return ;
	if( com_sp_inazuma_ck( w ) ) return ;
	if( com_sp_koma_ck( w ) ) return ;
	if( com_sp_raijin1_ck( w ) ) return ;
	if( com_sp_iaigeri_ck( w ) ) return ;
	if( com_3dan_ck( w ) ) return ;
	if( com_sp_provoke_ck( w ) ) return ;
	if( cmd_gc1b_ck( w ) ) return ;
}

int cmd_gc1b_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_denei_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_raikou1_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_236236p_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_raijin2_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_623p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_raijin1_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_koma_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_iaigeri_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the command for move 2's follow-up, once it has hit: its strength kept for it */
static int com_3dan_ck( PLAYER_WORK *w )
{
	PL1B_LOCAL *lw = PL1B_LW( w ) ;
	COM_WORK *cw = &w->com_w[12] ;
	Uint8 lv ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 2
	 && cmd_28k_check( w, cw ) == 1 && w->hit_flag != 0 ){
		lw->follow_flag = 1 ;
		lv = w->atck_level ;
		pl_sp_kick( w, cw ) ;
		lw->follow_level = w->atck_level ;
		w->atck_level = lv ;
	}
	return 0 ;
}

static int com_sp_inazuma_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_core_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_632146p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_elect_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( cmd_632163214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another: super combo 4 as super combo 3 */
int em1b_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 5 :
	case 9 :
		w->pl_atck_flag = 0 ;
	case 8 :
	case 1 :
	case 0 :
	case 2 :
	case 6 :
		return 1 ;
	default :
		break ;
	case 4 :
		w->pl_sp_kind = 3 ;
		return em_super_ck( w ) ;
	case 10 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 7 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl1b_special( PLAYER_WORK *w )
{
	static void ( *pl1b_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp0,
		pl1b_sp1,
		pl1b_sp2,
		pl1b_sp3,
		pl1b_sp4,
		pl1b_sp5,
		pl1b_sp6,
		pl1b_sp7,
		pl1b_sp8,
		pl1b_sp9,
		pl1b_spa,
		pl1b_spb,
	} ;

	pl1b_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: a shot								*/
/*==============================================================*/
static void pl1b_sp0( PLAYER_WORK *w )
{
	static void ( *pl1b_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp00,
		pl1b_sp01,
		pl1b_sp02,
		pl_suki_move,
	} ;

	pl1b_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl1b_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		pshl1b_set( w, 0 ) ;
	}
}

/* held till the shot is gone */
static void pl1b_sp02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 66 ) ;
	}
}

/*==============================================================*/
/*			Special move 1: a shot upward						*/
/*==============================================================*/
static void pl1b_sp1( PLAYER_WORK *w )
{
	static void ( *pl1b_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp10,
		pl1b_sp11,
		pl1b_sp12,
		pl_suki_move,
	} ;

	pl1b_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 5 ) ;
	pls1b_set( w, 10 ) ;
}

static void pl1b_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		pshl1b_set( w, 1 ) ;
	}
}

static void pl1b_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 69 ) ;
	}
}

/*==============================================================*/
/*			Special move 2: a kick, and its follow-up, a leap	*/
/*==============================================================*/
static void pl1b_sp2( PLAYER_WORK *w )
{
	static void ( *pl1b_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp20,
		pl1b_sp21,
		pl1b_sp22,
		pl1b_sp23,
		pl1b_sp24,
		pl_suki_move,
	} ;

	pl1b_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp20( PLAYER_WORK *w )
{
	PL1B_LOCAL *lw = PL1B_LW( w ) ;

	w->routine_3 ++ ;
	lw->follow_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

/* the kick: the follow-up, if asked for, at its own strength */
static void pl1b_sp21( PLAYER_WORK *w )
{
	PL1B_LOCAL *lw = PL1B_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( lw->follow_flag ){
			w->routine_3 ++ ;
			w->atck_level = lw->follow_level ;
			switch( w->atck_level ){
			case 0 :
				w->rate_x = 0x38000 ;
				break ;
			case 1 :
				w->rate_x = 0x38000 ;
				break ;
			case 2 :
				w->rate_x = 0x38000 ;
				break ;
			}
			w->rate_gx = 0 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 2, w->atck_level + 60 ) ;
		}
	}
}

static void pl1b_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->dir = w->chr_dir ;
		pl_char_set( w, 2, w->atck_level + 63 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x48000 ;
			w->rate_gy = -0x4800 ;
			break ;
		case 1 :
			w->rate_y = 0x58000 ;
			w->rate_gy = -0x4800 ;
			break ;
		case 2 :
			w->rate_y = 0x68000 ;
			w->rate_gy = -0x4800 ;
			break ;
		}
		pls1b_set( w, 6 ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl1b_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_pl_vo_Req( w, 40 ) ;
		pl_rate_add_y( w ) ;
	}
}

static void pl1b_sp24( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = w->rate_gy = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 75 ) ;
	}
}

/*==============================================================*/
/*			Super combo 3: a shot								*/
/*==============================================================*/
static void pl1b_sp3( PLAYER_WORK *w )
{
	static void ( *pl1b_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp30,
		pl1b_sp31,
		pl1b_sp32,
		pl1b_sp33,
		pl1b_sp34,
		pl_suki_move,
	} ;

	pl1b_sp3_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
	pls1b_set( w, 11 ) ;
}

static void pl1b_sp31( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 37, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1b_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer = ( w->atck_level + 1 ) * 4 ;
	}
}

static void pl1b_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		pshl1b_set( w, 2 ) ;
	}
}

static void pl1b_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 14 ) ;
	}
}

/*==============================================================*/
/*			Super combo 4: another shot							*/
/*==============================================================*/
static void pl1b_sp4( PLAYER_WORK *w )
{
	static void ( *pl1b_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp40,
		pl1b_sp41,
		pl1b_sp42,
		pl1b_sp43,
		pl1b_sp44,
		pl_suki_move,
	} ;

	pl1b_sp4_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
	pls1b_set( w, 12 ) ;
}

static void pl1b_sp41( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 45, 78 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1b_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer = ( w->atck_level + 1 ) * 4 ;
	}
}

static void pl1b_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		pshl1b_set( w, 3 ) ;
	}
}

static void pl1b_sp44( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 18 ) ;
	}
}

/*==============================================================*/
/*			The taunt: another against a flagged opponent		*/
/*==============================================================*/
static void pl1b_sp5( PLAYER_WORK *w )
{
	static void ( *pl1b_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp50,
		pl_suki_move,
	} ;

	pl1b_sp5_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp50( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( !em->pl_sex ) pl_char_set( w, 2, 19 ) ;
	else pl_char_set( w, 2, 20 ) ;
}

/*==============================================================*/
/*			Special move 6: kicks, kept up by the kicks pressed	*/
/*==============================================================*/
static void pl1b_sp6( PLAYER_WORK *w )
{
	static void ( *pl1b_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp60,
		pl1b_sp61,
		pl1b_sp62,
	} ;

	pl1b_sp6_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->timer = ( w->atck_level + 1 ) * 2 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl1b_sp61( PLAYER_WORK *w )
{
	if( cmd_KKK_check( w ) == 1 ) w->timer = 1 ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1b_sp62( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*			Super combo 7: a rush that catches, the opponent	*/
/*			hit as he fades out									*/
/*==============================================================*/
static void pl1b_sp7( PLAYER_WORK *w )
{
	static void ( *pl1b_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp70,
		pl1b_sp71,
		pl1b_sp72,
		pl1b_sp73,
		pl1b_sp74,
		pl1b_sp75,
		pl1b_sp76,
		pl_suki_move,
	} ;

	w->pl_oshi_prio = 1 ;
	pl1b_sp7_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 27 ) ;
}

static void pl1b_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 7, 35 ) ;
		if( w->chr_dir == 0 ) w->rate_x = -0x80000 ;
		else w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		CpSnd_pl_vo_Req( w, 43 ) ;
	}
}

static void pl1b_sp72( PLAYER_WORK *w )
{
	static const Sint16 pl1b_sp72_tbl[3] = {
		28, 32, 36,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->timer1 = w->atck_level + 2 ;
		w->timer = pl1b_sp72_tbl[w->atck_level] ;
		super_time_set( w ) ;
		pls1b_set( w, 1 ) ;
	}
}

/* the rush, till it catches or its time is out */
static void pl1b_sp73( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->hit_flag ){
		w->routine_3 ++ ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = 1.0f ;
		if( w->hit_flag == 1 ){
			w->timer0 = 3 ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->pl_stand_flag = 0 ;
			w->muteki_flag = 1 ;
			w->dm_chr_dir_fix = 1 ;
			ok_catch( w ) ;
			catch_hosei0( w ) ;
		}
		pl_char_set( w, 2, 28 ) ;
		return ;
	}
	if( -- w->timer <= 0 ){
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 29 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
	}
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( !( Rnd() & 7 ) ) pls1b_set( w, 3 ) ;
}

/* fading out, the opponent hit every 3 frames */
static void pl1b_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->draw_type = OBJ_TRNSL ;
	w->col.a -= 0.05f ;
	if( w->hit_flag == 1 && -- w->timer0 <= 0 ){
		if( -- w->timer1 <= 0 ) w->timer0 = 100 ;
		else {
			w->timer0 = 3 ;
			catch_dm_calc( w, w->atck_level + 75 ) ;
			ef_phit_sup_set( w, -43, 43 ) ;
		}
	}
	if( w->col.a < 0.0f ){
		w->routine_3 ++ ;
		w->draw_type = 0 ;
		w->col.a = 1.0f ;
		pl_char_set( w, 2, 30 ) ;
		if( w->hit_flag == 1 ){
			pls1b_set( w, 2 ) ;
			CpSnd_pl_vo_Req( w, 33 ) ;
			CpSnd_pl_vo_Req( w, 44 ) ;
		}
	}
	else pl_rate_add_x( w ) ;
}

static void pl1b_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->hit_flag == 1 ){
			pl_char_set( w, 2, 30 ) ;
			catch_out( w, w->atck_level + 78 ) ;
		}
		else pl_char_set( w, 2, 31 ) ;
	}
}

static void pl1b_sp76( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 32 ) ;
	}
}

/*==============================================================*/
/*			Special move 8: a leaping kick						*/
/*==============================================================*/
static void pl1b_sp8( PLAYER_WORK *w )
{
	static void ( *pl1b_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp80,
		pl1b_sp81,
		pl1b_sp82,
		pl_suki_move,
	} ;

	pl1b_sp8_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x4800 ;
		break ;
	case 1 :
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x4800 ;
		break ;
	case 2 :
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x4800 ;
		break ;
	}
	pls1b_set( w, 6 ) ;
}

static void pl1b_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_rate_add_y( w ) ;
	}
}

static void pl1b_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = w->rate_gy = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 72 ) ;
	}
}

/*==============================================================*/
/*			Special move 9: a grab, the opponent held and		*/
/*			hit a while											*/
/*==============================================================*/
static void pl1b_sp9( PLAYER_WORK *w )
{
	static void ( *pl1b_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp90,
		pl1b_sp91,
		pl1b_sp92,
		pl_suki_move,
		pl_suki_move,
	} ;

	pl1b_sp9_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp90( PLAYER_WORK *w )
{
	w->routine_3 = 1 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 36 ) ;
}

static void pl1b_sp91( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
#ifdef CVS2_REV2
	PL1B_LOCAL *lw = PL1B_LW( w ) ;
#endif

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( catch_check( w, w->atck_level + 52 ) == 1 ){
			w->routine_3 = 2 ;
			w->timer0 = 60 ;
			super_add( w, 4 ) ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			catch_hosei0( w ) ;
			em->elem_disp = 3 ;
			pls1b_set( w, 6 ) ;
			pls1b_set( w, 13 ) ;
			CpSnd_pl_vo_Req( w, 42 ) ;
			w->timer1 = 64 ;
#ifdef CVS2_REV2
			lw->grab_hit_flag = 0 ;
#endif
		}
		else {
			w->routine_3 = 4 ;
			pl_char_set( w, 2, w->atck_level + 42 ) ;
			CpSnd_pl_vo_Req( w, 14 ) ;
		}
	}
}

static void pl1b_sp92( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
#ifdef CVS2_REV2
	PL1B_LOCAL *lw = PL1B_LW( w ) ;
#endif

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	em->elem_disp = 3 ;
	if( w->cg_type ){
		w->cg_type = 0 ;
#ifdef CVS2_REV2
		if( lw->grab_hit_flag == 0 ){
			lw->grab_hit_flag ++ ;
			catch_dm_calc( w, w->atck_level + 81 ) ;
		}
		else catch_dm_calc2( w, w->atck_level + 81 ) ;
#else
		catch_dm_calc2( w, w->atck_level + 81 ) ;
#endif
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 = 3 ;
		catch_out( w, w->atck_level + 39 ) ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
		em->elem_disp = 0 ;
	}
	else if( -- w->timer1 <= 0 ){
		w->timer1 = 64 ;
		CpSnd_pl_vo_Req( w, 42 ) ;
	}
}

/*==============================================================*/
/*			Super combo 10: a grab, the opponent hit a while	*/
/*==============================================================*/
static void pl1b_spa( PLAYER_WORK *w )
{
	static void ( *pl1b_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_spa0,
		pl1b_spa1,
		pl1b_spa2,
		pl1b_spa3,
		pl1b_spa4,
		pl_suki_move,
	} ;

	pl1b_spa_tbl[w->routine_3]( w ) ;
}

static void pl1b_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
}

static void pl1b_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->atck_level == 2 ) pl_spcom_ef( w, 0, 65 ) ;
		else pl_spcom_ef( w, 23, 76 ) ;
	}
}

static void pl1b_spa2( PLAYER_WORK *w )
{
	static Sint16 pl1b_spa2_tbl[3] = {
		60, 90, 102,
	} ;
	PLAYER_WORK *em = w->vs_player ;
#ifdef CVS2_REV2
	PL1B_LOCAL *lw = PL1B_LW( w ) ;
#endif

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type ){
		if( catch_check( w, w->atck_level + 48 ) == 1 ){
			w->routine_3 ++ ;
			w->timer0 = pl1b_spa2_tbl[w->atck_level] ;
			w->timer1 = 1 ;
			w->type = 15 ;
			w->type0 = 0 ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			catch_hosei0( w ) ;
			em->elem_disp = 3 ;
			pls1b_set( w, 13 ) ;
			pls1b_set( w, 6 ) ;
			CpSnd_pl_vo_Req( w, 44 ) ;
#ifdef CVS2_REV2
			lw->grab_hit_flag = 0 ;
#endif
		}
		else {
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 51 ) ;
			CpSnd_pl_vo_Req( w, 14 ) ;
		}
	}
}

/* the opponent held and hit, its sound three times */
static void pl1b_spa3( PLAYER_WORK *w )
{
	static Sint16 pl1b_spa3_tbl[3] = {
		3, 3, 3,
	} ;
	PLAYER_WORK *em = w->vs_player ;
#ifdef CVS2_REV2
	PL1B_LOCAL *lw = PL1B_LW( w ) ;
#endif

	em->elem_disp = 3 ;
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( -- w->timer1 <= 0 ){
		w->timer1 = pl1b_spa3_tbl[w->atck_level] ;
#ifdef CVS2_REV2
		if( lw->grab_hit_flag == 0 ){
			lw->grab_hit_flag ++ ;
			catch_dm_calc( w, w->atck_level + 66 ) ;
		}
		else catch_dm_calc2( w, w->atck_level + 66 ) ;
#else
		catch_dm_calc2( w, w->atck_level + 66 ) ;
#endif
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
	}
	if( -- w->type == 0 ){
		w->type = 15 ;
		if( ++ w->type0 == 3 ) w->type = 100 ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

static void pl1b_spa4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, w->atck_level + 60 ) ;
		em->elem_disp = 0 ;
	}
}

/*==============================================================*/
/*			The EX move: special move 8's leap					*/
/*==============================================================*/
static void pl1b_spb( PLAYER_WORK *w )
{
	static void ( *pl1b_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_spb0,
		pl1b_spb1,
		pl1b_spb2,
		pl_suki_move,
	} ;

	pl1b_spb_tbl[w->routine_3]( w ) ;
}

static void pl1b_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	pl_char_set( w, 2, 59 ) ;
	w->rate_y = 0x58000 ;
	w->rate_gy = -0x4800 ;
	pls1b_set( w, 6 ) ;
	ef_jmp_set( w ) ;
}

static void pl1b_spb1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_rate_add_y( w ) ;
	}
}

static void pl1b_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = w->rate_gy = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 78 ) ;
	}
}

/****************************************************************/
/*			The throws: on the ground, forward or behind, and	*/
/*			in the air											*/
/****************************************************************/
void pl1b_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1b_nage0,
		pl_suki_move,
		pl1b_nage2,
		pl1b_nage3,
		pl1b_nage4,
		pl1b_nage5,
		pl1b_nage6,
		pl_suki_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_jnage0,
		pl1b_jnage1,
		pl1b_jnage2,
		pl1b_jnage3,
		pl1b_jnage4,
		pl1b_jnage5,
		pl1b_jnage6,
		pl_suki_move,
	} ;

	if( w->atck_status ){
		if( !w->nage_status ) j_tbl[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1b_nage0( PLAYER_WORK *w )
{
	if( !w->nage_status ){
		w->routine_3 = 2 ;
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 55 ) ;
	}
	else {
		w->routine_3 = 6 ;
		pl_char_set( w, 2, 54 ) ;
	}
}

static void pl1b_nage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pls1b_set( w, 8 ) ;
	}
}

static void pl1b_nage3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
	}
	if( w->cg_prm ){
		w->xyz.x.w.h += w->chr_dir ? -w->cg_prm : w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

static void pl1b_nage4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		ef_gr_set( w, 0, 0 ) ;
		ef_sp_gr_hit_set( w, 32, 0 ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 56 ) ;
	}
}

static void pl1b_nage5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 = 7 ;
		w->chr_dir ^= 1 ;
	}
}

static void pl1b_nage6( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_phit_set( w, -62, 76 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 55 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1b_jnage0( PLAYER_WORK *w )
{
	ok_catch( w ) ;
	w->routine_3 = 2 ;
	pl_char_set( w, 2, 56 ) ;
}

static void pl1b_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1b_jnage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->rate_y > 0 ) w->rate_y = 0 ;
	}
}

/* down with the opponent, slammed */
static void pl1b_jnage3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add_y( w ) ;
	if( land_pos_ck2( w, -12 ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->xyz.y.w.h += 12 ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, -12 ) ;
		ef_sp_gr_hit_set( w, -16, -12 ) ;
		pl_down3_sd( w ) ;
		pl_kick1_sd( em ) ;
		pl_char_set( w, 2, 57 ) ;
		catch_dm_calc( w, 63 ) ;
		cam_shake_set( 1 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1b_jnage4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 58 ) ;
		em->muteki_flag = 1 ;
	}
}

/* a leap back off the opponent */
static void pl1b_jnage5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->jump_flag = 1 ;
		land_pos_set( w ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = w->chr_dir ? -0x30000 : 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x95555 ;
		w->rate_gy = -0xc71c ;
	}
}

static void pl1b_jnage6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 16, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		pl_char_set( w, 2, 58 ) ;
	}
}

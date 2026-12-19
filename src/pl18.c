/* Raiden (character 24): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "pl18_def.h"

static void pl18_win0( PLAYER_WORK *w ) ;
static void pl18_win1( PLAYER_WORK *w ) ;
static void pl18_win2( PLAYER_WORK *w ) ;
static void pl18_win3( PLAYER_WORK *w ) ;
static void pl18_appear0( PLAYER_WORK *w ) ;
static void pl18_appear1( PLAYER_WORK *w ) ;
static void vs04_appear0( PLAYER_WORK *w ) ;
static void vs04_appear1( PLAYER_WORK *w ) ;
static void vs04_appear2( PLAYER_WORK *w ) ;
static void vs04_appear3( PLAYER_WORK *w ) ;
static void pl18_nml_p00( PLAYER_WORK *w ) ;
static void pl18_nml_k00( PLAYER_WORK *w ) ;
static void pl18_nml_k02( PLAYER_WORK *w ) ;
static void pl18_sit_p00( PLAYER_WORK *w ) ;
static void pl18_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc18_ck( PLAYER_WORK *w ) ;
static int cmd_crazy_ck( PLAYER_WORK *w ) ;
static int cmd_f_breath_ck( PLAYER_WORK *w ) ;
static int cmd_death_dp_ck( PLAYER_WORK *w ) ;
static int cmd_dr_bomb_ck( PLAYER_WORK *w ) ;
static int cmd_g_bomb_ck( PLAYER_WORK *w ) ;
static int cmd_sdrop_k_ck( PLAYER_WORK *w ) ;
static int sdropK_lv_ck( int lv ) ;
static int cmd_poison_ck( PLAYER_WORK *w ) ;
static int cmd_rally_ck( PLAYER_WORK *w ) ;
static int cmd_combi_ck( PLAYER_WORK *w ) ;
static int cmd_combi_ck1( PLAYER_WORK *w ) ;
static int cmd_combi_ck2( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl18_sp0( PLAYER_WORK *w ) ;
static void pl18_sp00( PLAYER_WORK *w ) ;
static void pl18_sp01( PLAYER_WORK *w ) ;
static void pl18_sp02( PLAYER_WORK *w ) ;
static void pl18_sp1( PLAYER_WORK *w ) ;
static void pl18_sp10( PLAYER_WORK *w ) ;
static void pl18_sp11( PLAYER_WORK *w ) ;
static void pl18_sp12( PLAYER_WORK *w ) ;
static void pl18_sp13( PLAYER_WORK *w ) ;
static void pl18_sp14( PLAYER_WORK *w ) ;
static void pl18_sp2( PLAYER_WORK *w ) ;
static void pl18_sp20( PLAYER_WORK *w ) ;
static void pl18_sp3( PLAYER_WORK *w ) ;
static void pl18_sp30( PLAYER_WORK *w ) ;
static void pl18_sp31( PLAYER_WORK *w ) ;
static void pl18_sp32( PLAYER_WORK *w ) ;
static void pl18_sp4( PLAYER_WORK *w ) ;
static void pl18_sp40( PLAYER_WORK *w ) ;
static void pl18_sp41( PLAYER_WORK *w ) ;
static void pl18_sp42( PLAYER_WORK *w ) ;
static void pl18_sp43( PLAYER_WORK *w ) ;
static void pl18_sp4_em( PLAYER_WORK *w ) ;
static void pl18_sp40_em( PLAYER_WORK *w ) ;
static void pl18_sp5( PLAYER_WORK *w ) ;
static void pl18_sp50( PLAYER_WORK *w ) ;
static void pl18_sp51( PLAYER_WORK *w ) ;
static void pl18_sp52( PLAYER_WORK *w ) ;
static void pl18_sp53( PLAYER_WORK *w ) ;
static void pl18_sp54( PLAYER_WORK *w ) ;
static void pl18_sp55( PLAYER_WORK *w ) ;
static void pl18_sp6( PLAYER_WORK *w ) ;
static void pl18_sp60( PLAYER_WORK *w ) ;
static void pl18_sp61( PLAYER_WORK *w ) ;
static void pl18_sp63( PLAYER_WORK *w ) ;
static void pl18_sp64( PLAYER_WORK *w ) ;
static void pl18_sp65( PLAYER_WORK *w ) ;
static void pl18_sp66_em( PLAYER_WORK *w ) ;
static void pl18_sp66( PLAYER_WORK *w ) ;
static void pl18_sp67( PLAYER_WORK *w ) ;
static void pl18_sp68( PLAYER_WORK *w ) ;
static void pl18_sp7( PLAYER_WORK *w ) ;
static void pl18_sp70( PLAYER_WORK *w ) ;
static void pl18_sp71( PLAYER_WORK *w ) ;
static void pl18_sp72( PLAYER_WORK *w ) ;
static void pl18_sp73( PLAYER_WORK *w ) ;
static void pl18_sp8( PLAYER_WORK *w ) ;
static void pl18_sp80( PLAYER_WORK *w ) ;
static void pl18_sp81( PLAYER_WORK *w ) ;
static void pl18_sp82( PLAYER_WORK *w ) ;
static void pl18_sp8_em( PLAYER_WORK *w ) ;
static void pl18_sp73_em( PLAYER_WORK *w ) ;
static void pl18_sp9( PLAYER_WORK *w ) ;
static void pl18_sp90( PLAYER_WORK *w ) ;
static void pl18_sp91( PLAYER_WORK *w ) ;
static void pl18_sp92( PLAYER_WORK *w ) ;
static void pl18_sp93( PLAYER_WORK *w ) ;
static void pl18_sp95( PLAYER_WORK *w ) ;
static void pl18_sp96( PLAYER_WORK *w ) ;
static void pl18_sp9_em( PLAYER_WORK *w ) ;
static void pl18_spa( PLAYER_WORK *w ) ;
static void pl18_spa0( PLAYER_WORK *w ) ;
static void pl18_spa1( PLAYER_WORK *w ) ;
static void pl18_spa2( PLAYER_WORK *w ) ;
static void pl18_spa3( PLAYER_WORK *w ) ;
static void pl18_spa5( PLAYER_WORK *w ) ;
static void pl18_spa6( PLAYER_WORK *w ) ;
static void pl18_spa7( PLAYER_WORK *w ) ;
static void pl18_spa8( PLAYER_WORK *w ) ;
static void pl18_spa9( PLAYER_WORK *w ) ;
static void pl18_spaa( PLAYER_WORK *w ) ;
static void pl18_spc( PLAYER_WORK *w ) ;
static void pl18_spc0( PLAYER_WORK *w ) ;
static void pl18_spc1( PLAYER_WORK *w ) ;
static void pl18_spc2( PLAYER_WORK *w ) ;
static void pl18_spc3( PLAYER_WORK *w ) ;
static void pl18_spc4( PLAYER_WORK *w ) ;
static void spc_level0( PLAYER_WORK *w ) ;
static void spc_level1( PLAYER_WORK *w ) ;
static void spc_level2( PLAYER_WORK *w ) ;
static void pl18_spe( PLAYER_WORK *w ) ;
static void pl18_spe0( PLAYER_WORK *w ) ;
static void pl18_nage0( PLAYER_WORK *w ) ;
static void pl18_nage1( PLAYER_WORK *w ) ;
static void pl18_K_nage0( PLAYER_WORK *w ) ;
static void pl18_K_nage1( PLAYER_WORK *w ) ;
static void pl18_K_nage2( PLAYER_WORK *w ) ;

void pl18_init( PLAYER_WORK *w )
{
	efct18_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl18_win( PLAYER_WORK *w )
{
	static void ( *pl18_win_tbl[] )( PLAYER_WORK *w ) = {
		pl18_win0,
		pl18_win1,
		pl18_win2,
		pl18_win3,
	} ;

	pl18_win_tbl[w->routine_3]( w ) ;
}

static void pl18_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl18_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl18_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl18_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and a jump in against		*/
/*			Zangief, who holds him								*/
/****************************************************************/
void pl18_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_appear0,
		pl18_appear1,
	} ;
	static void ( *tbl04[] )( PLAYER_WORK *w ) = {
		vs04_appear0,
		vs04_appear1,
		vs04_appear2,
		vs04_appear3,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_ZANGIEF ){
		tbl04[w->routine_3]( w ) ;
		catch_hosei0( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
}

static void pl18_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
	switch( Rnd() & 1 ){
	case 0 :
		pl_char_set( w, 0, 36 ) ;
		break ;
	case 1 :
		pl_char_set( w, 0, 80 ) ;
		break ;
	}
}

static void pl18_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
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

/* against Zangief: a wait, then the jump into his hold */
static void vs04_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	w->yusen_flag = -1 ;
	PL18_LW( w )->air_timer = 156 ;
	w->xyz.x.w.h += w->pl_id == 0 ? 37 : -37 ;
	w->timer0 = 0 ;
	pl_char_set( w, 0, 81 ) ;
}

static void vs04_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		if( -- PL18_LW( w )->air_timer <= 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			w->rate_x = -0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x48000 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 0, 33 ) ;
		}
		else {
#ifdef CVS2_REV2
			Vib_req( w->pl_id, 3 ) ;
#endif
			pl_char_move( w ) ;
		}
	}
}

static void vs04_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_bstepe_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 35 ) ;
		w->xyz = pl_init_pos_tbl[w->pl_id] ;
		w->yusen_flag = 0 ;
	}
	else pl_char_move( w ) ;
}

static void vs04_appear3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->scr_stop_req = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl18_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl18_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl18_nml_k00,
		pl_atck_move,
		pl18_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sit_k00,
		pl_atck_move,
	} ;

	if( !w->atck_status ){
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
static void pl18_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) chr_no = 0 ;
		else chr_no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 50 ) chr_no = 2 ;
		else chr_no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) chr_no = 4 ;
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* the kicks, near and far; the heavy ones leave the ground */
static void pl18_nml_k00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 52 ){
			w->routine_3 = 2 ;
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = w->jp_rate_ptr->way[0].rate_gy ;
			no = 10 ;
		}
		else {
			w->routine_3 = 2 ;
			no = 11 ;
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = w->jp_rate_ptr->way[0].rate_gy ;
		}
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl18_nml_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	w->jump_flag = w->cg_type ;
}

/* the crouching punches */
static void pl18_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks: the heavy one forward a slide */
static void pl18_sit_k00( PLAYER_WORK *w )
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
		if( w->atck_lever & KEY_FORWARD ) pl_atck_nml( w, 31 ) ;
		else pl_atck_nml( w, 17 ) ;
		break ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl18_jatck_set( PLAYER_WORK *w )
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
				if( w->atck_lever & KEY_DOWN ) pl_atck_nml( w, 30 ) ;
				else pl_atck_nml( w, 26 ) ;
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
void pl18_special_ck( PLAYER_WORK *w )
{
	if( cmd_death_dp_ck( w ) ) return ;
	if( cmd_f_breath_ck( w ) ) return ;
	if( cmd_crazy_ck( w ) ) return ;
	if( cmd_dr_bomb_ck( w ) ) return ;
	if( cmd_poison_ck( w ) ) return ;
	if( cmd_rally_ck( w ) ) return ;
	if( cmd_combi_ck( w ) ) return ;
	if( cmd_combi_ck1( w ) ) return ;
	if( cmd_combi_ck2( w ) ) return ;
	if( cmd_g_bomb_ck( w ) ) return ;
	if( cmd_sdrop_k_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc18_ck( w ) ) return ;
}

int cmd_gc18_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int em18_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 5 :
	case 6 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 4 :
	case 7 :
	case 8 :
	case 9 :
	case 11 :
	case 13 :
	case 15 :
	case 16 :
	case 17 :
		return 1 ;
		break ;
	case 0 :
		if( w->pl_shl_cnt ) return 0 ;
		return 1 ;
		break ;
	case 10 :
		w->pl_atck_flag = 0 ;
	case 1 :
	case 12 :
		return em_super_ck( w ) ;
		break ;
	}
	return 0 ;
}

static int cmd_crazy_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_f_breath_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_632163214p_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_death_dp_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( round2_k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_dr_bomb_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( round1_k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_g_bomb_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( chg_46p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* two kicks held and let go: their pair picks the move, the time held its strength */
static int cmd_sdrop_k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw4 = &w->com_w[4] ;
	COM_WORK *cw11 = &w->com_w[11] ;
	COM_WORK *cw13 = &w->com_w[13] ;
	COM_WORK *cw15 = &w->com_w[15], *cw16 = &w->com_w[16], *cw17 = &w->com_w[17] ;	/* moves 15 to 17, drop kicks with no command: left out of the build */
	int lv ;

	lv = schg_MHK_check( w, cw13 ) ;
	if( lv ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 13 ;
			w->chr_dir = w->pl_chr_dir ;
			w->atck_level = sdropK_lv_ck( lv ) ;
			w->pl_atck_flag = 1 ;
			pl_com_clr( cw13 ) ;
			return 1 ;
		}
	}
	lv = schg_LHK_check( w, cw11 ) ;
	if( lv ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 11 ;
			w->chr_dir = w->pl_chr_dir ;
			w->atck_level = sdropK_lv_ck( lv ) ;
			w->pl_atck_flag = 1 ;
			pl_com_clr( cw11 ) ;
			return 1 ;
		}
	}
	lv = schg_LMK_check( w, cw4 ) ;
	if( lv ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->chr_dir = w->pl_chr_dir ;
			w->atck_level = sdropK_lv_ck( lv ) ;
			w->pl_atck_flag = 1 ;
			pl_com_clr( cw4 ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the strength by the time held */
static int sdropK_lv_ck( int lv )
{
	switch( lv ){
	case 1 :
	case 2 :
		return 0 ;
	case 3 :
	case 4 :
		return 1 ;
	case 5 :
	case 6 :
	case 7 :
	case 8 :
		return 2 ;
	case 9 :
	case 10 :
		return 3 ;
	}
	return 0 ;
}

static int cmd_poison_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_63214p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_rally_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_combi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_421p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* during special move 7: its follow-up by a punch */
static int cmd_combi_ck1( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 7 && w->cg_type ){
		cw->pl_sw_flag = 1 ;
		if( cmd_214p_check( w, cw ) == 1 ){
			PL18_LW( w )->rush_follow = 1 ;
			pl_sp_punch( w, cw ) ;
			pl_com_clr( cw ) ;
		}
	}
	return 0 ;
}

/* and by a kick */
static int cmd_combi_ck2( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 7 && w->cg_type ){
		cw->pl_sw_flag = 1 ;
		if( cmd_214k_check( w, cw ) == 1 ){
			PL18_LW( w )->rush_follow = 2 ;
			pl_sp_kick( w, cw ) ;
			pl_com_clr( cw ) ;
		}
	}
	return 0 ;
}

static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 2 ;
			w->pl_atck_flag = 0 ;
			w->chr_dir = w->pl_chr_dir ;
		}
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
/* the computer's: its drop kick's strength is its own pick, and its moves 8 and 9 start with move 7 */
void em18_special( PLAYER_WORK *w )
{
	static void ( *pl18_emsp_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp0,
		pl18_sp1,
		pl18_sp2,
		pl18_sp3,
		pl18_sp4_em,
		pl18_sp5,
		pl18_sp6,
		pl18_sp7,
		pl18_sp8_em,
		pl18_sp9_em,
		pl18_spa,
		pl18_sp4_em,
		pl18_spc,
		pl18_sp4_em,
		pl18_spe,
		pl18_sp4_em,
		pl18_sp4_em,
	} ;

	pl18_emsp_tbl[w->pl_sp_kind]( w ) ;
}

void pl18_special( PLAYER_WORK *w )
{
	static void ( *pl18_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp0,
		pl18_sp1,
		pl18_sp2,
		pl18_sp3,
		pl18_sp4,
		pl18_sp5,
		pl18_sp6,
		pl18_sp7,
		pl18_sp8,
		pl18_sp9,
		pl18_spa,
		pl18_sp4,
		pl18_spc,
		pl18_sp4,
		pl18_spe,
		pl18_sp4,
		pl18_sp4,
		pl18_sp4,
	} ;

	pl18_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Dokugiri: the poison mist							*/
/*==============================================================*/
static void pl18_sp0( PLAYER_WORK *w )
{
	static void ( *pl18_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp00,
		pl18_sp01,
		pl18_sp02,
		pl_suki_move,
	} ;

	pl18_sp0_tbl[w->routine_3]( w ) ;
}

static void pl18_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl18_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		pshl18_00_set( w, 0 ) ;
		w->routine_3 ++ ;
	}
}

static void pl18_sp02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 59 ) ;
	}
}

/*==============================================================*/
/*			Super combo 1: a bigger mist						*/
/*==============================================================*/
static void pl18_sp1( PLAYER_WORK *w )
{
	static void ( *pl18_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp10,
		pl18_sp11,
		pl18_sp12,
		pl18_sp13,
		pl18_sp14,
		pl_suki_move,
	} ;

	pl18_sp1_tbl[w->routine_3]( w ) ;
}

static void pl18_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atemi_disable = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl18_sp11( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 96 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl18_sp13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		pshl18_00_set( w, 1 ) ;
		w->routine_3 ++ ;
		w->no_hit_back = 1 ;
	}
}

static void pl18_sp14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 56 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl18_sp2( PLAYER_WORK *w )
{
	static void ( *pl18_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp20,
		pl_suki_move,
	} ;

	pl18_sp2_tbl[w->routine_3]( w ) ;
}

static void pl18_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 6 ) ;
}

/*==============================================================*/
/*			Giant Bomb: a charge, body first					*/
/*==============================================================*/
static void pl18_sp3( PLAYER_WORK *w )
{
	static void ( *pl18_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp30,
		pl18_sp31,
		pl18_sp32,
		pl_suki_move,
	} ;

	pl18_sp3_tbl[w->routine_3]( w ) ;
}

static void pl18_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0xc8000 ;
		break ;
	case 1 :
		w->rate_x = 0xd8000 ;
		break ;
	case 2 :
		w->rate_x = 0xe8000 ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

static void pl18_sp31( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_sp32( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The drop kick: a leap, feet first, as far as the	*/
/*			kicks were held										*/
/*==============================================================*/
static void pl18_sp4( PLAYER_WORK *w )
{
	static void ( *pl18_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp40,
		pl18_sp41,
		pl18_sp42,
		pl18_sp43,
	} ;

	pl18_sp4_tbl[w->routine_3]( w ) ;
}

static void pl18_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x18000 ;
		PL18_LW( w )->air_timer = 8 ;
		break ;
	case 1 :
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x16000 ;
		PL18_LW( w )->air_timer = 10 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x14000 ;
		PL18_LW( w )->air_timer = 12 ;
		break ;
	case 3 :
		w->rate_x = 0xe0000 ;
		w->rate_y = 0x12000 ;
		PL18_LW( w )->air_timer = 14 ;
		break ;
	}
	w->rate_gx = -0x6000 ;
	w->rate_gy = -0x1000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 13 ) ;
	super_add( w, 4 ) ;
}

static void pl18_sp41( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 14 ) ;
	}
	else pl_char_move( w ) ;
}

/* the flight: it falls faster once its time is up */
static void pl18_sp42( PLAYER_WORK *w )
{
	PL18_LW( w )->air_timer -- ;
	if( PL18_LW( w )->air_timer <= 0 ) w->rate_gy = -0x8000 ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->xyz.y.w.h += 32 ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
		cam_shake_set( 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_sp43( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		pl_rate_add( w ) ;
		if( land_pos_ck( w ) == 1 ){
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			ef_gr_hit_set( w, 0, 0 ) ;
		}
	}
	else if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
	}
	pl_suki_move( w ) ;
}

/* the computer's: its strength from its own pick */
static void pl18_sp4_em( PLAYER_WORK *w )
{
	static void ( *pl18_sp4_em_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp40_em,
		pl18_sp41,
		pl18_sp42,
		pl18_sp43,
	} ;

	pl18_sp4_em_tbl[w->routine_3]( w ) ;
}

static void pl18_sp40_em( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->em_r_buff2 & 15 ){
	case 0 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x18000 ;
		PL18_LW( w )->air_timer = 8 ;
		break ;
	case 1 :
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x16000 ;
		PL18_LW( w )->air_timer = 10 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x14000 ;
		PL18_LW( w )->air_timer = 12 ;
		break ;
	case 3 :
		w->rate_x = 0xe0000 ;
		w->rate_y = 0x12000 ;
		PL18_LW( w )->air_timer = 14 ;
		break ;
	}
	w->rate_gx = -0x6000 ;
	w->rate_gy = -0x1000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 13 ) ;
	super_add( w, 4 ) ;
}

/*==============================================================*/
/*			Special move 5: a leap that grabs the opponent		*/
/*			as it falls, then slams it							*/
/*==============================================================*/
static void pl18_sp5( PLAYER_WORK *w )
{
	static void ( *pl18_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp50,
		pl18_sp51,
		pl18_sp52,
		pl18_sp53,
		pl18_sp54,
		pl18_sp55,
		pl_suki_move,
	} ;

	pl18_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl18_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x48000 ;
		break ;
	case 1 :
		w->rate_x = 0x68000 ;
		break ;
	case 2 :
		w->rate_x = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = 0x60000 ;
	w->rate_gy = -0x8000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 22 ) ;
}

static void pl18_sp51( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 24 ) ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
	else pl_char_move( w ) ;
}

/* falling: the grab, or a landing without it */
static void pl18_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y > 0 ) return ;
	if( jp_catch_check2( w, 25 ) == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CpSnd_pl_vo_Req( w, 31 ) ;
		pl_char_set( w, 2, 25 ) ;
	}
	else w->routine_3 = 5 ;
}

static void pl18_sp53( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		ef_sp_gr_hit_set( w, 0, -10 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
	}
}

static void pl18_sp54( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		catch_out( w, w->atck_level + 85 ) ;
		w->cg_type = 0 ;
	}
	pl_suki_move( w ) ;
}

static void pl18_sp55( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 23 ) ;
		CpSnd_cm_vo_Req( w, 51 ) ;
	}
}

/*==============================================================*/
/*			Special move 6: a throw high into the air, and		*/
/*			a fall onto the opponent							*/
/*==============================================================*/
static void pl18_sp6( PLAYER_WORK *w )
{
	static void ( *pl18_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp60,
		pl18_sp61,
		pl_suki_move,
		pl18_sp63,
		pl18_sp64,
		pl18_sp65,
		pl18_sp66,
		pl18_sp67,
		pl18_sp68,
	} ;

	pl18_sp6_tbl[w->routine_3]( w ) ;
}

static void pl18_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 26 ) ;
}

/* the grab: on to step 3 if it takes */
static void pl18_sp61( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( catch_check( w, w->atck_level + 43 ) == 1 ){
			super_add( w, 4 ) ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 28 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 40 ) ;
		}
	}
	else pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl18_sp63( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_sp_gr_hit_set( w, -64, -8 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		catch_dm_calc( w, w->atck_level + 67 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x90000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x8000 ;
			break ;
		}
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	else pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl18_sp64( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ) w->routine_3 ++ ;
	if( !w->cg_type ) pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

/* the opponent let go, thrown up and away */
static void pl18_sp65( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		catch_out( w, 89 ) ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x4000 ;
		PL18_LW( w )->em_land_flag = 0 ;
		if( w->chr_dir ) em->rate_x = 0x50000 ;
		else em->rate_x = -0x50000 ;
		em->rate_gx = 0 ;
		em->rate_y = -0x20000 ;
		em->rate_gy = -0x8000 ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

/* the opponent's fall, and the hit as it lands */
static void pl18_sp66_em( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	switch( PL18_LW( w )->em_land_flag ){
	case 0 :
		pl_jump_sub( em ) ;
		if( land_pos_ck( em ) == 1 ){
			PL18_LW( w )->em_land_flag ++ ;
			catch_out( w, w->atck_level + 43 ) ;
		}
		break ;
	case 1 :
		break ;
	}
}

static void pl18_sp66( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	pl18_sp66_em( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl18_sp67( PLAYER_WORK *w )
{
	pl18_sp66_em( w ) ;
	if( w->cg_end_flag < 0 ){
		if( PL18_LW( w )->em_land_flag ) pl_to_normal( w ) ;
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 0, 0 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl18_sp68( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL18_LW( w )->em_land_flag ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Special move 7: a rush forward, which a punch or	*/
/*			a kick follows up (moves 8 and 9)					*/
/*==============================================================*/
static void pl18_sp7( PLAYER_WORK *w )
{
	static void ( *pl18_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp70,
		pl18_sp71,
		pl18_sp72,
		pl18_sp73,
		pl_suki_move,
	} ;

	pl18_sp7_tbl[w->routine_3]( w ) ;
}

static void pl18_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
	super_add( w, 4 ) ;
}

static void pl18_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ) return ;
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x300000 ;
		break ;
	case 1 :
		w->rate_x = 0x380000 ;
		break ;
	case 2 :
		w->rate_x = 0x400000 ;
		break ;
	}
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	w->rate_x /= 9 ;
	pl_rate_add_x( w ) ;
}

static void pl18_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ) w->routine_3 ++ ;
	else pl_rate_add_x( w ) ;
}

/* the follow-up asked for starts now */
static void pl18_sp73( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 33 ) ;
		return ;
	}
	if( w->cg_type == 2 && PL18_LW( w )->rush_follow ){
		pl_special_set( w ) ;
		if( PL18_LW( w )->rush_follow == 1 ) w->pl_sp_kind = 8 ;
		else w->pl_sp_kind = 9 ;
		PL18_LW( w )->rush_follow = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 8: the punch after it, a dash			*/
/*==============================================================*/
static void pl18_sp8( PLAYER_WORK *w )
{
	static void ( *pl18_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp80,
		pl18_sp81,
		pl18_sp82,
		pl_suki_move,
	} ;

	pl18_sp8_tbl[w->routine_3]( w ) ;
}

static void pl18_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL18_LW( w )->rush_follow = 0 ;
	pl_char_set( w, 2, w->atck_level + 34 ) ;
	if( w->chr_dir ) w->rate_x = 0x480000 ;
	else w->rate_x = -0x480000 ;
	w->rate_gx = 0 ;
	w->rate_x /= 6 ;
}

static void pl18_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		pl_rate_add_x( w ) ;
	}
}

static void pl18_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ) w->routine_3 ++ ;
	else pl_rate_add_x( w ) ;
}

/* the computer's: move 7 and its punch in one */
static void pl18_sp8_em( PLAYER_WORK *w )
{
	static void ( *pl18_sp8_em_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp70,
		pl18_sp71,
		pl18_sp72,
		pl18_sp73_em,
		pl18_sp80,
		pl18_sp81,
		pl18_sp82,
		pl_suki_move,
	} ;

	pl18_sp8_em_tbl[w->routine_3]( w ) ;
}

static void pl18_sp73_em( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 9: the kick after it, a dash that		*/
/*			grabs and slams										*/
/*==============================================================*/
static void pl18_sp9( PLAYER_WORK *w )
{
	static void ( *pl18_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp90,
		pl18_sp91,
		pl18_sp92,
		pl18_sp93,
		pl_suki_move,
		pl18_sp95,
		pl18_sp96,
	} ;

	pl18_sp9_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl18_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	PL18_LW( w )->rush_follow = 0 ;
	w->timer0 = 0 ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl18_sp91( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		if( w->chr_dir ) w->rate_x = 0x400000 ;
		else w->rate_x = -0x400000 ;
		w->rate_gx = 0 ;
		w->rate_x /= 14 ;
	}
	pl_char_move( w ) ;
}

static void pl18_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ) w->routine_3 ++ ;
	else pl_rate_add_x( w ) ;
}

/* the grab, tried once */
static void pl18_sp93( PLAYER_WORK *w )
{
	if( catch_check( w, 40 ) == 1 && !w->timer0 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		pl_char_set( w, 2, 38 ) ;
		w->routine_3 += 2 ;
	}
	else {
		PL18_LW( w )->rush_follow = 0 ;
		w->timer0 = 1 ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 27 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl18_sp95( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		catch_out( w, 29 ) ;
		ef_sp_gr_hit_set( w, 160, -16 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
	}
}

static void pl18_sp96( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
	}
	if( w->cg_end_flag < 0 ){
		PL18_LW( w )->rush_follow = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the computer's: move 7 and its kick in one */
static void pl18_sp9_em( PLAYER_WORK *w )
{
	static void ( *pl18_sp9_em_tbl[] )( PLAYER_WORK *w ) = {
		pl18_sp70,
		pl18_sp71,
		pl18_sp72,
		pl18_sp73_em,
		pl18_sp90,
		pl18_sp91,
		pl18_sp92,
		pl18_sp93,
		pl_suki_move,
		pl18_sp95,
		pl18_sp96,
	} ;

	pl18_sp9_em_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/*==============================================================*/
/*			Super combo 10: the grab, a leap with the			*/
/*			opponent and a fall onto it							*/
/*==============================================================*/
static void pl18_spa( PLAYER_WORK *w )
{
	static void ( *pl18_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl18_spa0,
		pl18_spa1,
		pl18_spa2,
		pl18_spa3,
		pl_suki_move,
		pl18_spa5,
		pl18_spa6,
		pl18_spa7,
		pl18_spa8,
		pl18_spa9,
		pl18_spaa,
	} ;

	pl18_spa_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl18_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

static void pl18_spa1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -16, 90 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the grab: on to step 5 if it takes */
static void pl18_spa3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( catch_check( w, w->atck_level + 55 ) == 1 ){
			pl_catch_sd( w ) ;
			ok_catch( w ) ;
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 41 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 40 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl18_spa5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x90000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x8000 ;
			break ;
		}
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->cg_prm = 0 ;
			ef_sp_gr_hit_set( w, -64, 0 ) ;
			catch_dm_calc( w, w->atck_level + 58 ) ;
			w->scr_stop_req = 0 ;
			cam_shake_set( 1 ) ;
		}
	}
}

static void pl18_spa6( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ) w->routine_3 ++ ;
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl18_spa7( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->rate_x = 0x58000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl18_spa8( PLAYER_WORK *w )
{
	if( w->cg_type != 3 ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->xyz.y.w.h += 24 ;
		pl_char_set( w, 2, 45 ) ;
#ifndef CVS2_REV2
		ef_sp_gr_hit_set( w, 32, -10 ) ;
#endif
		w->scr_stop_req = 0 ;
		cam_shake_set( 1 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl18_spa9( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
#ifdef CVS2_REV2
		ef_sp_gr_hit_set( w, 32, 0 ) ;
#else
		ef_sp_gr_hit_set( w, 0, -10 ) ;
#endif
		w->scr_stop_req = 0 ;
		cam_shake_set( 1 ) ;
	}
}

static void pl18_spaa( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		catch_out( w, w->atck_level + 55 ) ;
		w->cg_type = 0 ;
	}
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Super combo 12: a walk in, and three charges		*/
/*==============================================================*/
static void pl18_spc( PLAYER_WORK *w )
{
	static void ( *pl18_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl18_spc0,
		pl18_spc1,
		pl18_spc2,
		pl18_spc3,
		pl18_spc4,
	} ;

	pl18_spc_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl18_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 46 ) ;
}

static void pl18_spc1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -24, 122 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_spc2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl18_spc3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_type == 9 ){
		w->routine_3 ++ ;
		PL18_LW( w )->charge_step = 0 ;
		w->cg_type = 0 ;
	}
}

/* the charges, by the level */
static void pl18_spc4( PLAYER_WORK *w )
{
	static void ( *pl18_spc_each_tbl[] )( PLAYER_WORK *w ) = {
		spc_level0,
		spc_level1,
		spc_level2,
	} ;

	pl18_spc_each_tbl[w->atck_level]( w ) ;
}

static void spc_level0( PLAYER_WORK *w )
{
	switch( PL18_LW( w )->charge_step ){
	case 0 :
		PL18_LW( w )->charge_step ++ ;
		w->rate_x = 0x100000 ;
		w->rate_gx = -0x10000 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 1 :
		if( w->cg_type ){
			PL18_LW( w )->charge_step ++ ;
			CpSnd_cm_vo_Req( w, 61 ) ;
			ef_smoke_attack_set( w, 16 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 2 :
		pl_rate_dir( w ) ;
		if( w->rate_x < 0 ){
			PL18_LW( w )->charge_step ++ ;
			pl_char_set( w, 2, 49 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 3 :
		pl_suki_move( w ) ;
		break ;
	}
}

static void spc_level1( PLAYER_WORK *w )
{
	switch( PL18_LW( w )->charge_step ){
	case 0 :
		PL18_LW( w )->charge_step ++ ;
		w->rate_x = 0x100000 ;
		w->rate_gx = -0x10000 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 1 :
		if( w->cg_type ){
			PL18_LW( w )->charge_step ++ ;
			CpSnd_cm_vo_Req( w, 61 ) ;
			ef_smoke_attack_set( w, 16 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 2 :
		pl_rate_dir( w ) ;
		if( w->rate_x < 0 ){
			PL18_LW( w )->charge_step ++ ;
			pl_char_set( w, 2, 49 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 3 :
		pl_suki_move( w ) ;
		break ;
	}
}

static void spc_level2( PLAYER_WORK *w )
{
	switch( PL18_LW( w )->charge_step ){
	case 0 :
		PL18_LW( w )->charge_step ++ ;
		w->rate_x = 0x100000 ;
		w->rate_gx = -0x10000 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 1 :
		if( w->cg_type ){
			PL18_LW( w )->charge_step ++ ;
			CpSnd_cm_vo_Req( w, 61 ) ;
			ef_smoke_attack_set( w, 16 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 2 :
		pl_rate_dir( w ) ;
		if( w->rate_x < 0 ){
			PL18_LW( w )->charge_step ++ ;
			pl_char_set( w, 2, 49 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 3 :
		pl_suki_move( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl18_spe( PLAYER_WORK *w )
{
	static void ( *pl18_spe_tbl[] )( PLAYER_WORK *w ) = {
		pl18_spe0,
		pl_suki_move,
	} ;

	pl18_spe_tbl[w->routine_3]( w ) ;
}

static void pl18_spe0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 54 ) ;
}

/****************************************************************/
/*			The throws: a slam, and a hold he strikes			*/
/****************************************************************/
void pl18_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl18_nage0,
		pl18_nage1,
		pl_suki_move,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl18_K_nage0,
		pl18_K_nage1,
		pl18_K_nage2,
		pl_suki_move,
	} ;

	if( !w->nage_status ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl18_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 50 ) ;
}

static void pl18_nage1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_sp_gr_hit_set( w, -40, -10 ) ;
		catch_dm_calc( w, 74 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 24 ) ;
		pl_char_set( w, 2, 51 ) ;
	}
	else pl_char_move( w ) ;
}

/* the hold: blows till the opponent breaks free or has no more strength */
static void pl18_K_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 120 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	pl_char_set( w, 2, 52 ) ;
	pl18_K_nage1( w ) ;
}

static void pl18_K_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		ef_phit_set( w, -55, 108 ) ;
		pl_tight_sd( em ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			catch_dm_calc3( w, 33 ) ;
		}
		else catch_dm_calc3( w, 34 ) ;
		if( em->damage_new <= 0 || w->timer1 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 53 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 && pl_nige_check( w, em ) == 1 ) w->timer1 = 1 ;
	pl_char_move( w ) ;
}

static void pl18_K_nage2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		ef_phit_set( w, -55, 108 ) ;
		pl_tight_sd( em ) ;
		catch_out( w, 108 ) ;
	}
}

/* his commands cleared, all but the kicks held for the drop kick */
void pl18_command_clr( PLAYER_WORK *w )
{
	pl_com_clr( &w->com_w[0] ) ;
	pl_com_clr( &w->com_w[1] ) ;
	pl_com_clr( &w->com_w[2] ) ;
	pl_com_clr( &w->com_w[3] ) ;
	pl_com_clr( &w->com_w[5] ) ;
	pl_com_clr( &w->com_w[6] ) ;
	pl_com_clr( &w->com_w[7] ) ;
	pl_com_clr( &w->com_w[8] ) ;
	pl_com_clr( &w->com_w[9] ) ;
	pl_com_clr( &w->com_w[10] ) ;
	pl_com_clr( &w->com_w[12] ) ;
	pl_com_clr( &w->com_w[14] ) ;
}

/*NEXT*/

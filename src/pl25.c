/* Kyosuke (character 37): his win poses, entrance, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"

static void pl25_win0( PLAYER_WORK *w ) ;
static void pl25_win1( PLAYER_WORK *w ) ;
static void pl25_win2( PLAYER_WORK *w ) ;
static void pl25_win3( PLAYER_WORK *w ) ;
static void pl25_appear0( PLAYER_WORK *w ) ;
static void pl25_appear1( PLAYER_WORK *w ) ;
static void pl25_appear2( PLAYER_WORK *w ) ;
static void pl25_nml_p00( PLAYER_WORK *w ) ;
static void pl25_nml_p01( PLAYER_WORK *w ) ;
static void pl25_nml_k00( PLAYER_WORK *w ) ;
static void pl25_nml_k01( PLAYER_WORK *w ) ;
static void pl25_nml_k02( PLAYER_WORK *w ) ;
static void pl25_sit_p00( PLAYER_WORK *w ) ;
static void pl25_sit_p01( PLAYER_WORK *w ) ;
static void pl25_sit_k00( PLAYER_WORK *w ) ;
static void pl25_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sp_three_ck( PLAYER_WORK *w ) ;
static int cmd_sp_kick_ck( PLAYER_WORK *w ) ;
static int cmd_sp_upper_ck( PLAYER_WORK *w ) ;
static int cmd_sp_cross_ck( PLAYER_WORK *w ) ;
static int cmd_upper_ck( PLAYER_WORK *w ) ;
static int cmd_cross_ck( PLAYER_WORK *w ) ;
static int cmd_break_ck( PLAYER_WORK *w ) ;
static int cmd_kick_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc25_ck( PLAYER_WORK *w ) ;
static void pl25_sp0( PLAYER_WORK *w ) ;
static void pl25_sp1( PLAYER_WORK *w ) ;
static void pl25_sp2( PLAYER_WORK *w ) ;
static void pl25_sp3( PLAYER_WORK *w ) ;
static void pl25_sp4( PLAYER_WORK *w ) ;
static void pl25_sp5( PLAYER_WORK *w ) ;
static void pl25_sp6( PLAYER_WORK *w ) ;
static void pl25_sp7( PLAYER_WORK *w ) ;
static void pl25_sp8( PLAYER_WORK *w ) ;
static void pl25_sp9( PLAYER_WORK *w ) ;
static void pl25_spa( PLAYER_WORK *w ) ;
static void pl25_spb( PLAYER_WORK *w ) ;
static void pl25_sp00( PLAYER_WORK *w ) ;
static void pl25_sp01( PLAYER_WORK *w ) ;
static void pl25_sp10( PLAYER_WORK *w ) ;
static void pl25_sp11( PLAYER_WORK *w ) ;
static void pl25_sp12( PLAYER_WORK *w ) ;
static void pl25_sp20( PLAYER_WORK *w ) ;
static void pl25_sp21( PLAYER_WORK *w ) ;
static void pl25_sp22( PLAYER_WORK *w ) ;
static void pl25_sp30( PLAYER_WORK *w ) ;
static void pl25_sp31( PLAYER_WORK *w ) ;
static void pl25_sp32( PLAYER_WORK *w ) ;
static void pl25_sp40( PLAYER_WORK *w ) ;
static void pl25_sp41( PLAYER_WORK *w ) ;
static void pl25_sp42( PLAYER_WORK *w ) ;
static void pl25_sp44( PLAYER_WORK *w ) ;
static void pl25_sp50( PLAYER_WORK *w ) ;
static void pl25_sp51( PLAYER_WORK *w ) ;
static void pl25_sp52( PLAYER_WORK *w ) ;
static void pl25_sp53( PLAYER_WORK *w ) ;
static void pl25_sp60( PLAYER_WORK *w ) ;
static void pl25_sp61( PLAYER_WORK *w ) ;
static void pl25_sp62( PLAYER_WORK *w ) ;
static void pl25_sp63( PLAYER_WORK *w ) ;
static void pl25_sp64( PLAYER_WORK *w ) ;
static void pl25_sp65( PLAYER_WORK *w ) ;
static void pl25_sp66( PLAYER_WORK *w ) ;
static void pl25_sp70( PLAYER_WORK *w ) ;
static void pl25_sp71( PLAYER_WORK *w ) ;
static void pl25_sp72( PLAYER_WORK *w ) ;
static void pl25_sp73( PLAYER_WORK *w ) ;
static void pl25_sp74( PLAYER_WORK *w ) ;
static void pl25_sp75( PLAYER_WORK *w ) ;
static void pl25_sp76( PLAYER_WORK *w ) ;
static void pl25_sp77( PLAYER_WORK *w ) ;
static void pl25_sp78( PLAYER_WORK *w ) ;
static void pl25_sp80( PLAYER_WORK *w ) ;
static void pl25_sp81( PLAYER_WORK *w ) ;
static void pl25_sp90( PLAYER_WORK *w ) ;
static void pl25_sp91( PLAYER_WORK *w ) ;
static void pl25_sp92( PLAYER_WORK *w ) ;
static void pl25_sp93( PLAYER_WORK *w ) ;
static void pl25_sp94( PLAYER_WORK *w ) ;
static void pl25_spa0( PLAYER_WORK *w ) ;
static void pl25_spa1( PLAYER_WORK *w ) ;
static void pl25_spa2( PLAYER_WORK *w ) ;
static void pl25_spb0( PLAYER_WORK *w ) ;
static void pl25_spb1( PLAYER_WORK *w ) ;
static void pl25_spb2( PLAYER_WORK *w ) ;
static void pl25_spb3( PLAYER_WORK *w ) ;
static void pl25_spb4( PLAYER_WORK *w ) ;
static void pl25_spb5( PLAYER_WORK *w ) ;
static void pl25_nage0( PLAYER_WORK *w ) ;
static void pl25_nage1( PLAYER_WORK *w ) ;
static void pl25_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl25_init( PLAYER_WORK *w )
{
	efct25_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl25_win( PLAYER_WORK *w )
{
	static void ( *pl25_win_tbl[] )( PLAYER_WORK *w ) = {
		pl25_win0,
		pl25_win1,
		pl25_win2,
		pl25_win3,
	} ;

	pl25_win_tbl[w->routine_3]( w ) ;
}

static void pl25_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl25_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* one of two lines, and the pose by the win */
static void pl25_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	if( Rnd() & 1 ){
		pl_speech( w, 1 ) ;
		w->timer0 = 186 ;
	}
	else {
		pl_speech( w, 2 ) ;
		w->timer0 = 162 ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl25_win3( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ){
		score_wait_wait( w ) ;
		return ;
	}
	w->timer0 -- ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl25_appear( PLAYER_WORK *w )
{
	static void ( *pl25_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl25_appear0,
		pl25_appear1,
		pl25_appear2,
	} ;

	pl25_appear_tbl[w->routine_3]( w ) ;
}

static void pl25_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_id == Sys->win_player && em->pl_type != PL_BENIMARU ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl25_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		pl_speech( w, 0 ) ;
		pl_char_move( w ) ;
	}
}

static void pl25_appear2( PLAYER_WORK *w )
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
void pl25_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl25_nml_p00,
		pl25_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl25_nml_k00,
		pl25_nml_k01,
		pl25_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sit_p00,
		pl25_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sit_k00,
		pl25_sit_k01,
		pl25_nml_k02,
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
static void pl25_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 46 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl25_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far */
static void pl25_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 50 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl25_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the launching kicks: a jump after them once they hit */
static void pl25_nml_k02( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_atck_move( w ) ;
	if( w->hit_flag == 1 ){
		if( w->sjump_flag == +1 || w->atck_lever & KEY_UP ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			w->sjump_flag = +1 ;
			w->ex_chain_flag = 1 ;
			pl_jump_set( w ) ;
		}
	}
}

/* the crouching punches */
static void pl25_sit_p00( PLAYER_WORK *w )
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

static void pl25_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks: the heavy one with forward launches */
static void pl25_sit_k00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 16 ) ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->hit_flag = 0 ;
			w->sjump_flag = 0 ;
			em->aerial_timer = 0 ;
			pl_atck_nml( w, 10 ) ;
		}
		else pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl25_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl25_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( !w->dir ){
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl25_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_three_ck( w ) ) return ;
	if( cmd_sp_upper_ck( w ) ) return ;
	if( cmd_sp_kick_ck( w ) ) return ;
	if( cmd_sp_cross_ck( w ) ) return ;
	if( cmd_upper_ck( w ) ) return ;
	if( cmd_cross_ck( w ) ) return ;
	if( cmd_break_ck( w ) ) return ;
	if( cmd_kick_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc25_ck( w ) ) return ;
}

/* the level 3 super combo */
static int cmd_sp_three_ck( PLAYER_WORK *w )
{
	if( cmd_6321463214k_check( w, &w->com_w[7] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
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

/* the super combo by kicks, on the ground or in the air */
static int cmd_sp_kick_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 ){
		if( w->jump_flag ){
			if( super_ok_ck2( w ) == 1 ){
				pl_super_set( w ) ;
				w->pl_sp_kind = 11 ;
			}
			else return 0 ;
		}
		else {
			if( super_ok_ck( w ) != 1 ) return 0 ;
			else {
				pl_super_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->chr_dir = w->pl_chr_dir ;
			}
		}
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_sp_upper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_214214p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_sp_cross_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_upper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_623p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->shl_hit_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Cross Cutter, on the ground or high enough in the air */
static int cmd_cross_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236p_check( w, cw ) == 1 && w->pl_shl_cnt == 0 ){
		if( w->jump_flag == 0 ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 0 ;
				w->chr_dir = w->pl_chr_dir ;
			}
			else return 0 ;
		}
		else {
			if( w->xyz.y.w.h <= w->land_pos + 48 || pl_sp_ok_ck2( w ) != 1 ) return 0 ;
			else {
				pl_special_set( w ) ;
				w->pl_sp_kind = 2 ;
			}
		}
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_break_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the kick: also out of the rising cutter and the super combo by kicks once they hit */
static int cmd_kick_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;
	PLAYER_WORK *em = w->vs_player ;

	if( cmd_236k_check( w, cw ) != 1 ) return 0 ;
	if( w->routine_0 == 1 && w->routine_1 == 0 ){
		if( w->routine_2 == 7 && w->shl_hit_flag != 0 && w->cg_prm && w->pl_sp_kind == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->pl_atck_flag = 1 ;
			em->tobi_cnt = 0 ;
			w->timer0 = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->shl_hit_flag != 0 && w->jump_flag != 0 && w->cg_prm && w->pl_sp_kind == 6 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->pl_atck_flag = 1 ;
			em->tobi_cnt = 0 ;
			w->timer0 = 2 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->shl_hit_flag != 0 && w->jump_flag != 0 && w->cg_prm && w->pl_sp_kind == 11 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->pl_atck_flag = 1 ;
			em->tobi_cnt = 0 ;
			w->timer0 = 2 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	if( w->jump_flag ){
		if( w->xyz.y.w.h > w->land_pos + 48 && pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->pl_atck_flag = 1 ;
			w->timer0 = 3 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	else if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->timer0 = 0 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

int cmd_gc25_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em25_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 8 :
		w->pl_atck_flag = 0 ;
	case 4 :
		w->timer0 = 0 ;
		return 1 ;
		break ;
	case 3 :
		return 1 ;
	case 2 :
	case 1 :
	case 0 :
		if( !w->pl_shl_cnt ) return 1 ;
		return 0 ;
	case 5 :
	case 9 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	case 6 :
		return em_super_ck( w ) ;
		break ;
	case 7 :
		return em_super3_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl25_special( PLAYER_WORK *w )
{
	static void ( *pl25_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp0,
		pl25_sp1,
		pl25_sp2,
		pl25_sp3,
		pl25_sp4,
		pl25_sp5,
		pl25_sp6,
		pl25_sp7,
		pl25_sp8,
		pl25_sp9,
		pl25_spa,
		pl25_spb,
	} ;

	pl25_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Cross Cutter										*/
/*==============================================================*/
static void pl25_sp0( PLAYER_WORK *w )
{
	static void ( *pl25_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp00,
		pl25_sp01,
		pl_suki_move,
	} ;

	pl25_sp0_tbl[w->routine_3]( w ) ;
}

static void pl25_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl25_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl25_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			The rising cutter									*/
/*==============================================================*/
static void pl25_sp1( PLAYER_WORK *w )
{
	static void ( *pl25_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp10,
		pl25_sp11,
		pl25_sp12,
		pl_suki_move,
	} ;

	pl25_sp1_tbl[w->routine_3]( w ) ;
}

static void pl25_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl25_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl25_set( w, 1, 0 ) ;
	}
}

static void pl25_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The cutter in the air								*/
/*==============================================================*/
static void pl25_sp2( PLAYER_WORK *w )
{
	static void ( *pl25_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp20,
		pl25_sp21,
		pl25_sp22,
		pl_suki_move,
	} ;

	pl25_sp2_tbl[w->routine_3]( w ) ;
}

static void pl25_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl25_sp21( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
		return ;
	}
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pshl25_set( w, 2, 0 ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
	}
}

static void pl25_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
}

/*==============================================================*/
/*			The hop												*/
/*==============================================================*/
static void pl25_sp3( PLAYER_WORK *w )
{
	static void ( *pl25_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp30,
		pl25_sp31,
		pl25_sp32,
		pl_suki_move,
	} ;

	pl25_sp3_tbl[w->routine_3]( w ) ;
}

static void pl25_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl25_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->hit_flag = 0 ;
		w->jump_flag = 1 ;
		pls25_set( w, 2, 0 ) ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x5800 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			break ;
		case 2 :
			w->rate_x = 0x40000 ;
			break ;
		}
	}
}

static void pl25_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
}

/*==============================================================*/
/*			The kick, and its follow-ups						*/
/*==============================================================*/
static void pl25_sp4( PLAYER_WORK *w )
{
	static void ( *pl25_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp40,
		pl25_sp41,
		pl25_sp42,
		pl_suki_move,
		pl25_sp44,
	} ;

	pl25_sp4_tbl[w->routine_3]( w ) ;
}

/* by where it started: on the ground, after the cutter, after the super combo, in the air */
static void pl25_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	switch( w->timer0 ){
	case 0 :
		pl_char_set( w, 2, w->atck_level + 18 ) ;
		break ;
	case 1 :
		pl_char_set( w, 2, 43 ) ;
		break ;
	case 2 :
		pl_char_set( w, 2, 44 ) ;
		break ;
	case 3 :
		w->routine_3 = 4 ;
		pl_char_set( w, 2, w->atck_level + 45 ) ;
		break ;
	}
}

static void pl25_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->rate_x = 0x280000 ;
		w->rate_gx = 0 ;
		pl_rate_dir_x( w ) ;
	}
	if( w->cg_type ) return ;
	w->routine_3 ++ ;
	w->cg_type = 0 ;
	w->jump_flag = 1 ;
	w->rate_gx = 0 ;
	if( !w->timer0 ){
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0 ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 1 :
			w->rate_x = 0x8000 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 2 :
			w->rate_x = 0x10000 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x6000 ;
			break ;
		}
	}
	else if( w->timer0 == 1 ){
		w->rate_x = 0x8000 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
	}
	else if( w->timer0 == 2 ){
		w->rate_x = 0x8000 ;
		w->rate_y = 0x20000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl25_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ){
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
	}
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pls25_set( w, 1, 20 ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
	}
}

/* in the air: down, then up again */
static void pl25_sp44( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
		return ;
	}
	if( w->cg_type ) return ;
	w->routine_3 = 2 ;
	w->cg_type = 0 ;
	w->jump_flag = 1 ;
	w->rate_gx = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = 0 ;
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
		break ;
	}
}

/*==============================================================*/
/*			The super combo of cutters							*/
/*==============================================================*/
static void pl25_sp5( PLAYER_WORK *w )
{
	static void ( *pl25_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp50,
		pl25_sp51,
		pl25_sp52,
		pl25_sp53,
		pl_suki_move,
	} ;

	pl25_sp5_tbl[w->routine_3]( w ) ;
}

static void pl25_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 27 ) ;
}

static void pl25_sp51( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -34, 54 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the cutters, one more for each level */
static void pl25_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			pshl25_set( w, 7, 0 ) ;
			pshl25_set( w, 7, 1 ) ;
			pshl25_set( w, 7, 2 ) ;
			pshl25_set( w, 7, 3 ) ;
			break ;
		case 1 :
			pshl25_set( w, 7, 0 ) ;
			pshl25_set( w, 7, 1 ) ;
			pshl25_set( w, 7, 2 ) ;
			pshl25_set( w, 7, 3 ) ;
			pshl25_set( w, 7, 4 ) ;
			break ;
		case 2 :
			pshl25_set( w, 7, 0 ) ;
			pshl25_set( w, 7, 1 ) ;
			pshl25_set( w, 7, 2 ) ;
			pshl25_set( w, 7, 3 ) ;
			pshl25_set( w, 7, 4 ) ;
			pshl25_set( w, 7, 5 ) ;
			break ;
		}
	}
}

/*==============================================================*/
/*			The super combo by kicks							*/
/*==============================================================*/
static void pl25_sp6( PLAYER_WORK *w )
{
	static void ( *pl25_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp60,
		pl25_sp61,
		pl25_sp62,
		pl25_sp63,
		pl25_sp64,
		pl25_sp65,
		pl25_sp66,
		pl_suki_move,
	} ;

	pl25_sp6_tbl[w->routine_3]( w ) ;
}

static void pl25_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
}

static void pl25_sp61( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->shl_hit_flag = 0 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 24, 14 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl25_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->shl_hit_flag = 0 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x8000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pls25_set( w, 1, 27 ) ;
	}
}

static void pl25_sp64( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->cg_type = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
}

static void pl25_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->rate_x = 0x280000 ;
		w->rate_gx = 0 ;
		pl_rate_dir_x( w ) ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x4000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pls25_set( w, 1, 36 ) ;
	}
}

static void pl25_sp66( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pshl25_set( w, 6, 0 ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
	}
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 36 ) ;
	}
}

/*==============================================================*/
/*			The level 3 super combo								*/
/*==============================================================*/
static void pl25_sp7( PLAYER_WORK *w )
{
	static void ( *pl25_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp70,
		pl25_sp71,
		pl25_sp72,
		pl25_sp73,
		pl25_sp74,
		pl25_sp75,
		pl25_sp76,
		pl25_sp77,
		pl25_sp78,
		pl_suki_move,
	} ;

	pl25_sp7_tbl[w->routine_3]( w ) ;
}

static void pl25_sp70( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->atck_level = 2 ;
	if( em->aerial_timer ){
		em->aerial_timer = 0 ;
		em->tobi_cnt = 1 ;
	}
	combo_calc( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

static void pl25_sp71( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 32, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the grab */
static void pl25_sp73( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type && w->hit_flag == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		w->scr_stop_req = 1 ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		em->tobi_cnt = 0 ;
		land_pos_set( em ) ;
		pl_char_set( w, 2, 40 ) ;
		w->rate_x = 0x20000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

/* up with the one caught, toward the middle of the screen */
static void pl25_sp74( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->chr_dir == 0 ) w->rate_x = ( scroll_work.center_x.l - w->xyz.x.l + 0x800000 ) / 32 ;
		else w->rate_x = ( scroll_work.center_x.l - w->xyz.x.l - 0x800000 ) / 32 ;
		w->rate_gx = 0 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0xa000 ;
		ef_phit_sup_set( w, -104, 110 ) ;
		pl_kick0_sd( em ) ;
		catch_out( w, 31 ) ;
	}
}

/* the one caught thrown higher, then brought down by the middle */
static void pl25_sp75( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( w->chr_dir ) em->rate_x = ( scroll_work.center_x.l - em->xyz.x.l + 0x500000 ) / 64 ;
		else em->rate_x = ( scroll_work.center_x.l - em->xyz.x.l - 0x500000 ) / 64 ;
		em->rate_y = 0xc0000 ;
		em->rate_gy = -0x5000 ;
		em->rate_gx = 0 ;
	}
	if( w->cg_type ){
		pl_jump_sub( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	land_pos_set( w ) ;
	land_pos_set( em ) ;
	em->xyz.y.l += 0xd00000 ;
	em->xyz.x.l = scroll_work.center_x.l ;
	if( w->chr_dir ) em->xyz.x.l += 0x500000 ;
	else em->xyz.x.l -= 0x500000 ;
	em->rate_y = 0 ;
	em->rate_gy = -0x6000 ;
	em->rate_x = 0 ;
	em->rate_gx = 0 ;
	pshl25_set( w, 3, 0 ) ;
}

static void pl25_sp76( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pshl25_set( w, 4, 0 ) ;
	}
}

/* down after the one thrown */
static void pl25_sp77( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->cg_type = 0 ;
		if( w->chr_dir ) w->rate_x = ( Sint32 )( ( em->xyz.x.l - w->xyz.x.l ) - w->scale.x * 0x400000 ) / 34 ;
		else w->rate_x = ( Sint32 )( ( em->xyz.x.l - w->xyz.x.l ) + w->scale.x * 0x400000 ) / 34 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl25_sp78( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl25_sp8( PLAYER_WORK *w )
{
	static void ( *pl25_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp80,
		pl25_sp81,
	} ;

	pl25_sp8_tbl[w->routine_3]( w ) ;
}

static void pl25_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	if( ( Rnd() & 1 ) == 0 ){
		CpSnd_pl_vo_Req( w, 16 ) ;
		w->timer0 = 96 ;
	}
	else {
		CpSnd_pl_vo_Req( w, 17 ) ;
		w->timer0 = 78 ;
	}
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl25_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 <= 0 ){
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
	else w->timer0 -- ;
}

/*==============================================================*/
/*			The super combo by punches							*/
/*==============================================================*/
static void pl25_sp9( PLAYER_WORK *w )
{
	static void ( *pl25_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp90,
		pl25_sp91,
		pl25_sp92,
		pl25_sp93,
		pl25_sp94,
		pl_suki_move,
	} ;

	pl25_sp9_tbl[w->routine_3]( w ) ;
}

static void pl25_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->shl_hit_flag = 0 ;
	w->sjump_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 30 ) ;
}

static void pl25_sp91( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -10, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl25_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl25_set( w, 5, 0 ) ;
	}
}

/* a jump after it once it hits */
static void pl25_sp94( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->shl_hit_flag == 2 ){
		if( w->sjump_flag == +1 || w->atck_lever & KEY_UP ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			w->sjump_flag = +1 ;
			w->ex_chain_flag = 1 ;
			pl_jump_set( w ) ;
		}
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl25_spa( PLAYER_WORK *w )
{
	static void ( *pl25_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl25_spa0,
		pl25_spa1,
		pl25_spa2,
		pl_suki_move,
	} ;

	pl25_spa_tbl[w->routine_3]( w ) ;
}

static void pl25_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl25_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->rate_x = 0x280000 ;
		w->rate_gx = 0 ;
		pl_rate_dir_x( w ) ;
	}
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = 0x8000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl25_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ){
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
	}
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pls25_set( w, 1, 20 ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 42 ) ;
	}
}

/*==============================================================*/
/*			The super combo by kicks in the air					*/
/*==============================================================*/
static void pl25_spb( PLAYER_WORK *w )
{
	static void ( *pl25_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl25_spb0,
		pl25_spb1,
		pl25_spb2,
		pl25_spb3,
		pl25_spb4,
		pl25_spb5,
		pl_suki_move,
	} ;

	pl25_spb_tbl[w->routine_3]( w ) ;
}

static void pl25_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 48 ) ;
}

static void pl25_spb1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->shl_hit_flag = 0 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -24, 80 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl25_spb3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->shl_hit_flag = 0 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x30000 ;
		w->rate_gy = -0x3000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pls25_set( w, 1, 27 ) ;
	}
}

static void pl25_spb4( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 0 ) return ;
	w->routine_3 ++ ;
	w->cg_type = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x3000 ;
		break ;
	case 1 :
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x3000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x3000 ;
		break ;
	}
	if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	pls25_set( w, 1, 36 ) ;
}

static void pl25_spb5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pshl25_set( w, 6, 0 ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
	}
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 36 ) ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl25_nage( PLAYER_WORK *w )
{
	static void ( *pl25_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl25_nage0,
		pl25_nage1,
		pl25_nage2,
	} ;

	pl25_nage_tbl[w->routine_3]( w ) ;
	if( w->cg_prm == 0 ) catch_hosei0( w ) ;
	else catch_hosei1( w ) ;
}

/* back over his head, or forward */
static void pl25_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 0 ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl25_nage1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->cg_prm = 0 ;
		ef_phit_set( w, -94, 78 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->nage_status == 0 ) catch_out( w, 34 ) ;
		else catch_out( w, 35 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl25_nage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

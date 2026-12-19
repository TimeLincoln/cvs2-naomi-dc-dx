/* Ryo Sakazaki (character 19): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "pl13_def.h"

static void pl13_win0( PLAYER_WORK *w ) ;
static void pl13_win1( PLAYER_WORK *w ) ;
static void pl13_win2( PLAYER_WORK *w ) ;
static void pl13_win3( PLAYER_WORK *w ) ;
static void pl13_appear0( PLAYER_WORK *w ) ;
static void pl13_appear1( PLAYER_WORK *w ) ;
static void vs00_appear0( PLAYER_WORK *w ) ;
static void vs00_appear1( PLAYER_WORK *w ) ;
static void vs00_appear2( PLAYER_WORK *w ) ;
static void vs00_appear3( PLAYER_WORK *w ) ;
static void vs00_appear4( PLAYER_WORK *w ) ;
static void pl13_nml_p00( PLAYER_WORK *w ) ;
static void pl13_nml_k00( PLAYER_WORK *w ) ;
static void pl13_sit_p00( PLAYER_WORK *w ) ;
static void pl13_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc13_ck( PLAYER_WORK *w ) ;
static int com_sp_haou_ck( PLAYER_WORK *w ) ;
static int com_sp_ryuko_ck( PLAYER_WORK *w ) ;
static int com_sp_tenchi_ck( PLAYER_WORK *w ) ;
static int com_kyoku_ck( PLAYER_WORK *w ) ;
static int com_raijin_ck( PLAYER_WORK *w ) ;
static int com_kohou_ck( PLAYER_WORK *w ) ;
static int com_zanretu_ck( PLAYER_WORK *w ) ;
static int com_hien_ck( PLAYER_WORK *w ) ;
static int com_koou_ck2( PLAYER_WORK *w ) ;
static int com_provoke_ck( PLAYER_WORK *w ) ;
static void pl13_sp0( PLAYER_WORK *w ) ;
static void pl13_sp00( PLAYER_WORK *w ) ;
static void pl13_sp01( PLAYER_WORK *w ) ;
static void pl13_sp02( PLAYER_WORK *w ) ;
static void pl13_sp03( PLAYER_WORK *w ) ;
static void pl13_sp1( PLAYER_WORK *w ) ;
static void pl13_sp10( PLAYER_WORK *w ) ;
static void pl13_sp11( PLAYER_WORK *w ) ;
static void pl13_sp13( PLAYER_WORK *w ) ;
static void pl13_sp14( PLAYER_WORK *w ) ;
static void pl13_sp15( PLAYER_WORK *w ) ;
static void pl13_sp2( PLAYER_WORK *w ) ;
static void pl13_sp20( PLAYER_WORK *w ) ;
static void pl13_sp21( PLAYER_WORK *w ) ;
static void pl13_sp23( PLAYER_WORK *w ) ;
static void pl13_sp24( PLAYER_WORK *w ) ;
static void pl13_sp3( PLAYER_WORK *w ) ;
static void pl13_sp30( PLAYER_WORK *w ) ;
static void pl13_sp31( PLAYER_WORK *w ) ;
static void pl13_sp32( PLAYER_WORK *w ) ;
static void pl13_sp33( PLAYER_WORK *w ) ;
static void pl13_sp4( PLAYER_WORK *w ) ;
static void pl13_sp40( PLAYER_WORK *w ) ;
static void pl13_sp41( PLAYER_WORK *w ) ;
static void pl13_sp42( PLAYER_WORK *w ) ;
static void pl13_sp43( PLAYER_WORK *w ) ;
static void pl13_sp44( PLAYER_WORK *w ) ;
static void pl13_sp45( PLAYER_WORK *w ) ;
static void pl13_sp5( PLAYER_WORK *w ) ;
static void pl13_sp50( PLAYER_WORK *w ) ;
static void pl13_sp51( PLAYER_WORK *w ) ;
static void pl13_sp52( PLAYER_WORK *w ) ;
static void pl13_sp53( PLAYER_WORK *w ) ;
static void pl13_sp6( PLAYER_WORK *w ) ;
static void pl13_sp60( PLAYER_WORK *w ) ;
static void pl13_sp61( PLAYER_WORK *w ) ;
static void pl13_sp7( PLAYER_WORK *w ) ;
static void pl13_sp70( PLAYER_WORK *w ) ;
static void pl13_sp71( PLAYER_WORK *w ) ;
static void pl13_sp72( PLAYER_WORK *w ) ;
static void pl13_sp73( PLAYER_WORK *w ) ;
static void pl13_sp74( PLAYER_WORK *w ) ;
static void pl13_sp75( PLAYER_WORK *w ) ;
static void pl13_sp76( PLAYER_WORK *w ) ;
static void pl13_sp77( PLAYER_WORK *w ) ;
static void pl13_sp78( PLAYER_WORK *w ) ;
static void pl13_sp79( PLAYER_WORK *w ) ;
static void pl13_sp7a( PLAYER_WORK *w ) ;
static void pl13_sp7b( PLAYER_WORK *w ) ;
static void pl13_sp7c( PLAYER_WORK *w ) ;
static void pl13_sp8( PLAYER_WORK *w ) ;
static void pl13_sp80( PLAYER_WORK *w ) ;
static void pl13_sp81( PLAYER_WORK *w ) ;
static void pl13_sp82( PLAYER_WORK *w ) ;
static void pl13_sp83( PLAYER_WORK *w ) ;
static void pl13_sp84( PLAYER_WORK *w ) ;
static void pl13_sp9( PLAYER_WORK *w ) ;
static void pl13_sp90( PLAYER_WORK *w ) ;
static void pl13_sp91( PLAYER_WORK *w ) ;
static void pl13_sp92( PLAYER_WORK *w ) ;
static void pl13_sp93( PLAYER_WORK *w ) ;
static void pl13_sp94( PLAYER_WORK *w ) ;
static void pl13_sp95( PLAYER_WORK *w ) ;
static void pl13_sp96( PLAYER_WORK *w ) ;
static void pl13_spa( PLAYER_WORK *w ) ;
static void pl13_spa0( PLAYER_WORK *w ) ;
static void pl13_spa1( PLAYER_WORK *w ) ;
static void pl13_spa2( PLAYER_WORK *w ) ;
static void pl13_spb( PLAYER_WORK *w ) ;
static void pl13_spb0( PLAYER_WORK *w ) ;
static void pl13_spb1( PLAYER_WORK *w ) ;
static void pl13_spb2( PLAYER_WORK *w ) ;
static void pl13_spb3( PLAYER_WORK *w ) ;
static void pl13_nage0( PLAYER_WORK *w ) ;
static void pl13_nage1( PLAYER_WORK *w ) ;
static void pl13_nage2( PLAYER_WORK *w ) ;

void pl13_init( PLAYER_WORK *w )
{
	efct13_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl13_win( PLAYER_WORK *w )
{
	static void ( *pl13_win_tbl[] )( PLAYER_WORK *w ) = {
		pl13_win0,
		pl13_win1,
		pl13_win2,
		pl13_win3,
	} ;

	pl13_win_tbl[w->routine_3]( w ) ;
}

static void pl13_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl13_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no */
static void pl13_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl13_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances: against Ryu his own					*/
/****************************************************************/
void pl13_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_appear0,
		pl13_appear1,
	} ;
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		vs00_appear0,
		vs00_appear1,
		vs00_appear2,
		vs00_appear3,
		vs00_appear4,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_RYU ) tbl0[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* against Yuri a pose of his own */
static void pl13_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_YURI ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 80 ) ;
	}
	else if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl13_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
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
}

/* against Ryu: he waits near the middle, then jumps back to his place */
static void vs00_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 10 ;
	if( w->pl_id == 0 ) w->xyz.x.w.h = -18 ;
	else w->xyz.x.w.h = 18 ;
	pl_char_set( w, 0, 0 ) ;
}

static void vs00_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		if( w->timer -- < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 16 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void vs00_appear2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = -0x20000 ;
		w->rate_y = 0x74000 ;
		w->rate_gx = 0x500 ;
		w->rate_gy = -0x5000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 0, 20 ) ;
		pl_jump_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

static void vs00_appear3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
#ifdef CVS2_REV2
		w->xyz = pl_init_pos_tbl[w->pl_id] ;
#else
		w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
		w->xyz.y.l = pl_init_pos_tbl[w->pl_id].y.l ;
		w->xyz.z.l = pl_init_pos_tbl[w->pl_id].z.l ;
#endif
		pl_char_set( w, 0, 17 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs00_appear4( PLAYER_WORK *w )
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
void pl13_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl13_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl13_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sit_k00,
		pl_atck_move,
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

/* the punches, near or far; forward and the medium punch, its own */
static void pl13_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) chr_no = 0 ;
		else chr_no = 1 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ) chr_no = 30 ;
		else if( w->em_target_dist < 44 ) chr_no = 2 ;
		else chr_no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) chr_no = 4 ;
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* the kicks, near or far */
static void pl13_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 56 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl13_sit_p00( PLAYER_WORK *w )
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

static void pl13_sit_k00( PLAYER_WORK *w )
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

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl13_jatck_set( PLAYER_WORK *w )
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
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em13_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 0 :
		if( w->pl_shl_cnt != 0 ) break ;
	case 7 :
		return em_super_ck( w ) ;
		break ;
	case 8 :
		return em_super3_ck( w ) ;
		break ;
	case 1 :
		if( !w->pl_shl_cnt ) return 1 ;
		break ;
	case 6 :
		w->pl_atck_flag = 0 ;
	case 2 :
	case 9 :
	case 4 :
	case 3 :
	case 5 :
		return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl13_special_ck( PLAYER_WORK *w )
{
	if( com_sp_ryuko_ck( w ) ) return ;
	if( com_sp_tenchi_ck( w ) ) return ;
	if( com_sp_haou_ck( w ) ) return ;
	if( com_kohou_ck( w ) ) return ;
	if( com_zanretu_ck( w ) ) return ;
	if( com_kyoku_ck( w ) ) return ;
	if( com_hien_ck( w ) ) return ;
	if( com_raijin_ck( w ) ) return ;
	if( com_koou_ck2( w ) ) return ;
	if( com_provoke_ck( w ) ) return ;
	if( cmd_gc13_ck( w ) ) return ;
}

int cmd_gc13_ck( PLAYER_WORK *w )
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

/* Haoh Shoukou Ken */
static int com_sp_haou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_641236p_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ryuuko Ranbu */
static int com_sp_ryuko_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_2363214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tenchi Haoh Ken, at level 3 only */
static int com_sp_tenchi_ck( PLAYER_WORK *w )
{
	if( cmd_236236p_check( w, &w->com_w[8] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Gekiheki Haisui Shou */
static int com_kyoku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_63214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Mouko Raijin Setsu */
static int com_raijin_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_421p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kohou */
static int com_kohou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Zanretsu Ken */
static int com_zanretu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_646p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hien Shippuu Kyaku */
static int com_hien_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( chg_16k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ko-Ou Ken, not while shot_out_cnt is set; in the air too, rising or high enough */
static int com_koou_ck2( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->pl_shl_cnt ){
		if( w->jump_flag ){
			if( w->rate_y < 0 && w->xyz.y.w.h - w->land_pos > 32 || w->rate_y >= 0.0f ){
				if( pl_sp_ok_ck2( w ) == 1 ){
					pl_special_set( w ) ;
					w->pl_sp_kind = 1 ;
					w->pl_atck_flag = 1 ;
					pl_sp_punch( w, cw ) ;
					return 1 ;
				}
			}
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			pl_sp_punch( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the taunt */
static int com_provoke_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl13_special( PLAYER_WORK *w )
{
	static void ( *pl13_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp0,
		pl13_sp1,
		pl13_sp2,
		pl13_sp3,
		pl13_sp4,
		pl13_sp5,
		pl13_sp6,
		pl13_sp7,
		pl13_sp8,
		pl13_sp9,
		pl13_spa,
		pl13_spb,
	} ;

	pl13_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void em13_special( PLAYER_WORK *w )
{
	pl13_special( w ) ;
}

/*==============================================================*/
/*			Haoh Shoukou Ken									*/
/*==============================================================*/
static void pl13_sp0( PLAYER_WORK *w )
{
	static void ( *pl13_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp00,
		pl13_sp01,
		pl13_sp02,
		pl13_sp03,
	} ;

	pl13_sp0_tbl[w->routine_3]( w ) ;
}

static void pl13_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL13_LW( w )->unk_3c4 = 0 ;
	PL13_LW( w )->unk_3c6 = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl13_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 68 ) ;
		w->timer0 = 50 ;
	}
}

/* the shot, once the time is up */
static void pl13_sp02( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 1 ) ;
		CpSnd_pl_vo_Req( w, 30 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_sp03( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		pshl13_00_set( w, 2 ) ;
	}
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Ko-Ou Ken; in the air from step 3					*/
/*==============================================================*/
static void pl13_sp1( PLAYER_WORK *w )
{
	static void ( *pl13_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp10,
		pl13_sp11,
		pl_suki_move,
		pl13_sp13,
		pl13_sp14,
		pl13_sp15,
		pl_suki_move,
	} ;

	pl13_sp1_tbl[w->routine_3]( w ) ;
}

static void pl13_sp10( PLAYER_WORK *w )
{
	if( w->jump_flag ){
		w->routine_3 = 3 ;
		pl13_sp13( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
	super_add( w, 4 ) ;
}

static void pl13_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl13_00_set( w, 0 ) ;
	}
}

static void pl13_sp13( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

/* the shot holds him in the air a moment */
static void pl13_sp14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 8 ;
		pshl13_00_set( w, 1 ) ;
		w->rate_gx = 0 ;
	}
}

static void pl13_sp15( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	else {
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 2, 10 ) ;
		}
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Zanretsu Ken: the opponent held for the blows		*/
/*==============================================================*/
static void pl13_sp2( PLAYER_WORK *w )
{
	static void ( *pl13_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp20,
		pl13_sp21,
		pl_suki_move,
		pl13_sp23,
		pl13_sp24,
		pl_suki_move,
	} ;

	pl13_sp2_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl13_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
}

/* a hit holds the opponent (step 3); else he stops */
static void pl13_sp21( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		PLAYER_WORK *em = w->vs_player ;

		w->routine_3 = 3 ;
		ok_catch( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		w->orig_cancel_ng = 1 ;
		pl_char_set( w, 2, w->atck_level + 17 ) ;
	}
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 14 ) ;
	}
	else char_move( w ) ;
}

static void pl13_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 21 ) ;
	}
}

static void pl13_sp24( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type == 2 ){
			w->routine_3 ++ ;
			w->orig_cancel_ng = 0 ;
		}
		else {
			PLAYER_WORK *em = w->vs_player ;

			em->xyz.y.w.h += 3 ;
			w->cg_type = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kohou												*/
/*==============================================================*/
static void pl13_sp3( PLAYER_WORK *w )
{
	static void ( *pl13_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp30,
		pl13_sp31,
		pl13_sp32,
		pl13_sp33,
		pl_suki_move,
	} ;

	pl13_sp3_tbl[w->routine_3]( w ) ;
}

static void pl13_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x18000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x20000 ;
		w->rate_y = 0x68000 ;
		break ;
	case 2 :
		w->rate_x = 0x28000 ;
		w->rate_y = 0x80000 ;
		break ;
	}
	w->rate_gx = -0x1000 ;
	w->rate_gy = -0x6000 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 20 ) ;
}

static void pl13_sp31( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 23 ) ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp32( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp33( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hien Shippuu Kyaku									*/
/*==============================================================*/
static void pl13_sp4( PLAYER_WORK *w )
{
	static void ( *pl13_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp40,
		pl13_sp41,
		pl13_sp42,
		pl13_sp43,
		pl13_sp44,
		pl13_sp45,
	} ;

	pl13_sp4_tbl[w->routine_3]( w ) ;
}

static void pl13_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x1d000 ;
		w->rate_gy = -0x1f00 ;
		break ;
	case 1 :
		w->rate_x = 0x64000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x1e800 ;
		w->rate_gy = -0x1f80 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x20000 ;
		w->rate_gy = -0x2000 ;
		break ;
	}
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
}

static void pl13_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
		CpSnd_cm_vo_Req( w, 84 ) ;
	}
}

/* a hit halves his speed and goes on to step 4 */
static void pl13_sp42( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->hit_flag ){
		w->routine_3 = 4 ;
		w->rate_x /= 2 ;
		if( w->hit_flag == 1 ) pl_char_set( w, 2, w->atck_level + 36 ) ;
	}
	else {
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 2, w->atck_level + 42 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl13_sp43( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_suki_move( w ) ;
}

static void pl13_sp44( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			pl_rate_clr( w ) ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 2, 45 ) ;
		}
	}
	else pl_rate_add_x( w ) ;
}

static void pl13_sp45( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Mouko Raijin Setsu									*/
/*==============================================================*/
static void pl13_sp5( PLAYER_WORK *w )
{
	static void ( *pl13_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp50,
		pl13_sp51,
		pl13_sp52,
		pl13_sp53,
	} ;

	pl13_sp5_tbl[w->routine_3]( w ) ;
}

static void pl13_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x8000 ;
		break ;
	case 1 :
		w->rate_x = 0x3e000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x6c000 ;
		w->rate_gy = -0x7800 ;
		break ;
	case 2 :
		w->rate_x = 0x4c000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x7000 ;
		break ;
	}
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 46 ) ;
}

static void pl13_sp51( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ) pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ) w->routine_3 ++ ;
	else if( w->cg_type != 2 ) pl_char_move( w ) ;
}

static void pl13_sp52( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_sp53( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl13_sp6( PLAYER_WORK *w )
{
	static void ( *pl13_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp60,
		pl13_sp61,
	} ;

	pl13_sp6_tbl[w->routine_3]( w ) ;
}

static void pl13_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 52 ) ;
}

/* one of his two words */
static void pl13_sp61( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( Rnd() & 1 ) CpSnd_pl_vo_Req( w, 16 ) ;
		else CpSnd_pl_vo_Req( w, 17 ) ;
	}
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Ryuuko Ranbu										*/
/*==============================================================*/
static void pl13_sp7( PLAYER_WORK *w )
{
	static void ( *pl13_sp7_jp[] )( PLAYER_WORK *w ) = {
		pl13_sp70,
		pl13_sp71,
		pl13_sp72,
		pl13_sp73,
		pl13_sp74,
		pl13_sp75,
		pl13_sp76,
		pl13_sp77,
		pl13_sp78,
		pl13_sp79,
		pl13_sp7a,
		pl13_sp7b,
		pl13_sp7c,
		pl_suki_move,
	} ;

	pl13_sp7_jp[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl13_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 53 ) ;
}

static void pl13_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -8, 76 ) ;
	}
}

static void pl13_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the dash, for a time by strength */
static void pl13_sp73( PLAYER_WORK *w )
{
	static Sint16 time_tbl[] = { 26, 48, 60 } ;
	static Sint32 spd_tbl[][2] = { { 0x30000, -0x6000 }, { 0x1d89d, -0x245a }, { 0x15555, -0x12f6 } } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 54 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x80000 ;
			break ;
		case 1 :
			w->rate_x = 0x9c000 ;
			break ;
		case 2 :
			w->rate_x = 0xb8000 ;
			break ;
		}
		w->rate_gx = -0x3000 ;
		w->rate_y = spd_tbl[w->atck_level][0] ;
		w->rate_gy = spd_tbl[w->atck_level][1] ;
		rate_x_dir( w ) ;
		w->timer0 = time_tbl[w->atck_level] ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 84 ) ;
	}
}

/* a hit (157 1 or -2) holds the opponent; else at the time's end, or by kabe_flag, he stops */
static void pl13_sp74( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 || w->hit_flag == -2 ){
		PLAYER_WORK *em = w->vs_player ;

		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 57 ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		land_pos_set( w ) ;
		if( w->hit_flag != -2 ) ok_catch( w ) ;
		else land_pos_set( em ) ;
	}
	else {
		w->timer0 -- ;
		if( w->timer0 <= 0 || w->kabe_flag - w->chr_dir == 1 ){
			w->routine_3 = 13 ;
			pl_char_set( w, 2, 92 ) ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			CpSnd_cm_vo_Req( w, 54 ) ;
		}
		else {
			pl_rate_add( w ) ;
			if( land_pos_ck( w ) == 1 ){
				w->jump_flag = 0 ;
				land_pos_set( w ) ;
				pl_char_set( w, 2, 58 ) ;
			}
			pl_char_move( w ) ;
		}
	}
}

static void pl13_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->hit_flag != -2 ) catch_out( w, 50 ) ;
	}
}

static void pl13_sp76( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x6000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, w->atck_level + 59 ) ;
	}
}

static void pl13_sp77( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
		pl_char_set( w, 2, w->atck_level + 62 ) ;
		if( w->atck_level == 0 ){
			CpSnd_pl_vo_Req( w, 33 ) ;
			CpSnd_pl_vo_Req( w, 42 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl13_sp78( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, 26 ) ;
	}
	pl_char_move( w ) ;
}

/* landed: the light one ends here, the others go on to the last blow */
static void pl13_sp79( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		if( w->atck_level == 0 ){
			w->routine_3 = 13 ;
			pl_char_set( w, 2, 65 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 0, 17 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl13_sp7a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
		CpSnd_cm_vo_Req( w, 17 ) ;
		w->rate_x = 0x28000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
		if( w->atck_level == 1 ){
			w->rate_y = 0x80000 ;
			pl_char_set( w, 2, 68 ) ;
		}
		else {
			w->rate_y = 0xa0000 ;
			pl_char_set( w, 2, 69 ) ;
		}
		CpSnd_pl_vo_Req( w, 42 ) ;
	}
}

static void pl13_sp7b( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		if( w->atck_level == 1 ) pl_char_set( w, 2, 26 ) ;
		else pl_char_set( w, 2, 70 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp7c( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 65 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tenchi Haoh Ken										*/
/*==============================================================*/
static void pl13_sp8( PLAYER_WORK *w )
{
	static void ( *pl13_sp8_jp[] )( PLAYER_WORK *w ) = {
		pl13_sp80,
		pl13_sp81,
		pl13_sp82,
		pl13_sp83,
		pl13_sp84,
	} ;

	pl13_sp8_jp[w->routine_3]( w ) ;
}

static void pl13_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 71 ) ;
}

static void pl13_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 64 ) ;
	}
}

static void pl13_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* on a hit the blow's end; else he moves 16 and stops */
static void pl13_sp83( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->hit_flag == 1 ) pl_char_set( w, 2, 74 ) ;
		else {
			w->xyz.x.w.h += w->chr_dir ? 16 : -16 ;
			pl_to_normal( w ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type && w->hit_flag == 1 ){
			w->cg_type = 0 ;
			pl_down4_sd( w ) ;
		}
	}
}

static void pl13_sp84( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Gekiheki Haisui Shou								*/
/*==============================================================*/
static void pl13_sp9( PLAYER_WORK *w )
{
	static void ( *pl13_sp9_jp[] )( PLAYER_WORK *w ) = {
		pl13_sp90,
		pl13_sp91,
		pl13_sp92,
		pl13_sp93,
		pl13_sp94,
		pl13_sp95,
		pl13_sp96,
	} ;

	pl13_sp9_jp[w->routine_3]( w ) ;
}

static void pl13_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 75 ) ;
}

/* a step forward at cg_type; both ends go on to step 6 */
static void pl13_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->xyz.x.l += w->chr_dir ? 0x28000 : -0x28000 ;
	if( w->cg_end_flag < 0 ){
		if( w->hit_flag == 1 ){
			w->routine_3 = 6 ;
			pl_char_set( w, 2, w->atck_level + 81 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 2, w->atck_level + 78 ) ;
		}
	}
}

/* steps 2 to 5, a Kohou, which no step here goes on to */
static void pl13_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x18000 ;
			w->rate_y = 0x50000 ;
			break ;
		case 1 :
			w->rate_x = 0x20000 ;
			w->rate_y = 0x68000 ;
			break ;
		case 2 :
			w->rate_x = 0x28000 ;
			w->rate_y = 0x80000 ;
			break ;
		}
		w->rate_gx = -0x1000 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 84 ) ;
	}
}

static void pl13_sp93( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 87 ) ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp94( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp95( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	pl_char_move( w ) ;
}

/* the palm's end: on its hit he can jump from it */
static void pl13_sp96( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_prm == 1 ){
			w->cg_prm = 0 ;
			w->hit_flag = 0 ;
			w->sjump_flag = 0 ;
			pl_com_clr( &w->sys_com_w[2] ) ;
		}
		if( w->cg_type == 1 && w->hit_flag ){
			if( w->sjump_flag == +1 ){	/* -1 a short hop, 0 a jump, +1 a super jump */
				em->tobi_cnt = 0 ;
				w->jump_flag = 1 ;
				pl_jump_set( w ) ;
			}
		}
	}
}

/*==============================================================*/
/*			Move 10, which no command sets						*/
/*==============================================================*/
static void pl13_spa( PLAYER_WORK *w )
{
	static void ( *pl13_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl13_spa0,
		pl13_spa1,
		pl13_spa2,
		pl_suki_move,
	} ;

	pl13_spa_tbl[w->routine_3]( w ) ;
}

static void pl13_spa0( PLAYER_WORK *w )
{
	pl_to_normal( w ) ;
}

static void pl13_spa1( PLAYER_WORK *w )
{
	pl_to_normal( w ) ;
}

static void pl13_spa2( PLAYER_WORK *w )
{
	pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The EX move, a lesser Kohou							*/
/*==============================================================*/
static void pl13_spb( PLAYER_WORK *w )
{
	static void ( *pl13_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl13_spb0,
		pl13_spb1,
		pl13_spb2,
		pl13_spb3,
		pl_suki_move,
	} ;

	pl13_spb_tbl[w->routine_3]( w ) ;
}

static void pl13_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x20000 ;
	w->rate_y = 0x68000 ;
	w->rate_gx = -0x1000 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 93 ) ;
}

static void pl13_spb1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_char_set( w, 2, 94 ) ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_spb2( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, 95 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_spb3( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 96 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throw: forward or back							*/
/****************************************************************/
void pl13_nage( PLAYER_WORK *w )
{
	static void ( *pl13_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl13_nage0,
		pl13_nage1,
		pl13_nage2,
	} ;

	pl13_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl13_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 0 ) pl_char_set( w, 2, 90 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 2, 91 ) ;
	}
}

static void pl13_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->nage_status == 0 ){
			ef_phit_set( w, -64, 64 ) ;
			catch_out( w, 39 ) ;
		}
		else catch_out( w, 40 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

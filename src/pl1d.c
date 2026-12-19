/* King (character 29): her win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"

static void pl1d_win0( PLAYER_WORK *w ) ;
static void pl1d_win1( PLAYER_WORK *w ) ;
static void pl1d_win2( PLAYER_WORK *w ) ;
static void pl1d_win3( PLAYER_WORK *w ) ;
static void pl1d_win4( PLAYER_WORK *w ) ;
static void pl1d_appear0( PLAYER_WORK *w ) ;
static void pl1d_appear1( PLAYER_WORK *w ) ;
static void pl1d_nml_p00( PLAYER_WORK *w ) ;
static void pl1d_nml_k00( PLAYER_WORK *w ) ;
static void pl1d_sit_p00( PLAYER_WORK *w ) ;
static void pl1d_sit_k00( PLAYER_WORK *w ) ;
static void pl1d_sliding0( PLAYER_WORK *w ) ;
static void pl1d_sliding1( PLAYER_WORK *w ) ;
static void pl1d_sliding2( PLAYER_WORK *w ) ;
static void pl1d_sliding3( PLAYER_WORK *w ) ;
int cmd_gc1d_ck( PLAYER_WORK *w ) ;
static int com_sp_wstrike_ck( PLAYER_WORK *w ) ;
static int com_sp_dance_ck( PLAYER_WORK *w ) ;
static int com_sp_tr_kick_ck( PLAYER_WORK *w ) ;
static int com_sp_rose_ck( PLAYER_WORK *w ) ;
static int com_sp_flash_ck( PLAYER_WORK *w ) ;
static int com_sp_trap_ck( PLAYER_WORK *w ) ;
static int com_sp_strike_ck( PLAYER_WORK *w ) ;
static int com_sp_mousyuu_ck( PLAYER_WORK *w ) ;
static int com_sp_provoke_ck( PLAYER_WORK *w ) ;
static void pl1d_sp0( PLAYER_WORK *w ) ;
static void pl1d_sp00( PLAYER_WORK *w ) ;
static void pl1d_sp01( PLAYER_WORK *w ) ;
static void pl1d_sp02( PLAYER_WORK *w ) ;
static void pl1d_sp1( PLAYER_WORK *w ) ;
static void pl1d_sp10( PLAYER_WORK *w ) ;
static void pl1d_sp11( PLAYER_WORK *w ) ;
static void pl1d_sp12( PLAYER_WORK *w ) ;
static void pl1d_sp13( PLAYER_WORK *w ) ;
static void pl1d_sp14( PLAYER_WORK *w ) ;
static void pl1d_sp2( PLAYER_WORK *w ) ;
static void pl1d_sp20( PLAYER_WORK *w ) ;
static void pl1d_sp21( PLAYER_WORK *w ) ;
static void pl1d_sp22( PLAYER_WORK *w ) ;
static void pl1d_sp23( PLAYER_WORK *w ) ;
static void pl1d_sp25( PLAYER_WORK *w ) ;
static void pl1d_sp3( PLAYER_WORK *w ) ;
static void pl1d_sp30( PLAYER_WORK *w ) ;
static void pl1d_sp31( PLAYER_WORK *w ) ;
static void pl1d_sp4( PLAYER_WORK *w ) ;
static void pl1d_sp40( PLAYER_WORK *w ) ;
static void pl1d_sp41( PLAYER_WORK *w ) ;
static void pl1d_sp42( PLAYER_WORK *w ) ;
static void pl1d_sp5( PLAYER_WORK *w ) ;
static void pl1d_sp50( PLAYER_WORK *w ) ;
static void pl1d_sp51( PLAYER_WORK *w ) ;
static void pl1d_sp52( PLAYER_WORK *w ) ;
static void pl1d_sp53( PLAYER_WORK *w ) ;
static void pl1d_sp6( PLAYER_WORK *w ) ;
static void pl1d_sp60( PLAYER_WORK *w ) ;
static void pl1d_sp61( PLAYER_WORK *w ) ;
static void pl1d_sp62( PLAYER_WORK *w ) ;
static void pl1d_sp63( PLAYER_WORK *w ) ;
static void pl1d_sp65( PLAYER_WORK *w ) ;
static void pl1d_sp66( PLAYER_WORK *w ) ;
static void pl1d_sp7( PLAYER_WORK *w ) ;
static void pl1d_sp70( PLAYER_WORK *w ) ;
static void pl1d_sp71( PLAYER_WORK *w ) ;
static void pl1d_sp72( PLAYER_WORK *w ) ;
static void pl1d_sp73( PLAYER_WORK *w ) ;
static void pl1d_sp74( PLAYER_WORK *w ) ;
static void pl1d_sp8( PLAYER_WORK *w ) ;
static void pl1d_sp80( PLAYER_WORK *w ) ;
static void pl1d_sp81( PLAYER_WORK *w ) ;
static void pl1d_sp82( PLAYER_WORK *w ) ;
static void pl1d_sp83( PLAYER_WORK *w ) ;
static void pl1d_sp84( PLAYER_WORK *w ) ;
static void pl1d_sp85( PLAYER_WORK *w ) ;
static void pl1d_sp86( PLAYER_WORK *w ) ;
static void pl1d_sp87( PLAYER_WORK *w ) ;
static void pl1d_sp9( PLAYER_WORK *w ) ;
static void pl1d_sp90( PLAYER_WORK *w ) ;
static void pl1d_sp91( PLAYER_WORK *w ) ;
static void pl1d_sp92( PLAYER_WORK *w ) ;
static void pl1d_sp93( PLAYER_WORK *w ) ;
static void pl1d_sp94( PLAYER_WORK *w ) ;
static void pl1d_sp95( PLAYER_WORK *w ) ;
static void pl1d_spa( PLAYER_WORK *w ) ;
static void pl1d_spa0( PLAYER_WORK *w ) ;
static void pl1d_spb( PLAYER_WORK *w ) ;
static void pl1d_spb0( PLAYER_WORK *w ) ;
static void pl1d_spb1( PLAYER_WORK *w ) ;
static void pl1d_spb2( PLAYER_WORK *w ) ;
static void pl1d_spb3( PLAYER_WORK *w ) ;
static void pl1d_spb5( PLAYER_WORK *w ) ;
static void pl1d_nage0( PLAYER_WORK *w ) ;
static void pl1d_nage1( PLAYER_WORK *w ) ;
static void pl1d_nage2( PLAYER_WORK *w ) ;
static void pl1d_jnage0( PLAYER_WORK *w ) ;
static void pl1d_jnage1( PLAYER_WORK *w ) ;
static void pl1d_sp_exit( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl1d_init( PLAYER_WORK *w )
{
	efct1d_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl1d_win( PLAYER_WORK *w )
{
	static void ( *pl1d_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_win0,
		pl1d_win1,
		pl1d_win2,
		pl1d_win3,
		pl1d_win4,
	} ;

	pl1d_win_tbl[w->routine_3]( w ) ;
}

static void pl1d_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1d_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind; poses 1, 3 and 5 with her effect */
static void pl1d_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
	if( win_chr_tbl[w->win_pause_no] == 1 || win_chr_tbl[w->win_pause_no] == 3 || win_chr_tbl[w->win_pause_no] == 5 ) pls1d_set( w, 0 ) ;
}

/* held from the pose's frame mark, by the win's kind */
static void pl1d_win3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		switch( w->win_pause_no ){
		case 0 :
		case 2 :
		case 4 :
			w->timer = 96 ;
			break ;
		case 1 :
		case 3 :
		case 5 :
			w->timer = 70 ;
			break ;
		}
	}
}

static void pl1d_win4( PLAYER_WORK *w )
{
	if( w->timer == 0 ) score_wait_wait( w ) ;
	else w->timer -- ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance: its own against Sagat and Joe			*/
/****************************************************************/
void pl1d_appear( PLAYER_WORK *w )
{
	static void ( *pl1d_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_appear0,
		pl1d_appear1,
	} ;

	pl1d_appear_tbl[w->routine_3]( w ) ;
}

static void pl1d_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_SAGAT || em->pl_type == PL_JOE ){
		pl_char_set( w, 0, 36 ) ;
		return ;
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	pl_char_set( w, 0, 80 ) ;
	pls1d_set( w, 1 ) ;
}

static void pl1d_appear1( PLAYER_WORK *w )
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

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl1d_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sit_k00,
		pl_atck_move,
		pl1d_sliding0,
		pl1d_sliding1,
		pl1d_sliding2,
		pl1d_sliding3,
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
static void pl1d_nml_p00( PLAYER_WORK *w )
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

/* the kicks, near and far */
static void pl1d_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 52 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 48 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl1d_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks; forward and the heavy kick, a slide */
static void pl1d_sit_k00( PLAYER_WORK *w )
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
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 2 ;
			pl_atck_nml( w, 30 ) ;
		}
		else pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl1d_sliding0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->chr_dir == 0 ){
		w->rate_x = -0xc0000 ;
		w->rate_gx = 0x10000 ;
	}
	else {
		w->rate_x = 0xc0000 ;
		w->rate_gx = -0x10000 ;
	}
	ef_smoke_dash_set( w, w->chr_dir ) ;
	pl_char_move( w ) ;
}

static void pl1d_sliding1( PLAYER_WORK *w )
{
	if( w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* sliding till she stops */
static void pl1d_sliding2( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl1d_sliding3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/* in the air */
void pl1d_jatck_set( PLAYER_WORK *w )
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
/*			The commands										*/
/****************************************************************/
void pl1d_special_ck( PLAYER_WORK *w )
{
	if( com_sp_flash_ck( w ) ) return ;
	if( com_sp_dance_ck( w ) ) return ;
	if( com_sp_wstrike_ck( w ) ) return ;
	if( com_sp_tr_kick_ck( w ) ) return ;
	if( com_sp_rose_ck( w ) ) return ;
	if( com_sp_trap_ck( w ) ) return ;
	if( com_sp_mousyuu_ck( w ) ) return ;
	if( com_sp_strike_ck( w ) ) return ;
	if( com_sp_provoke_ck( w ) ) return ;
	if( cmd_gc1d_ck( w ) ) return ;
}

int cmd_gc1d_ck( PLAYER_WORK *w )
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

static int com_sp_wstrike_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236236k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_dance_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_2363214k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_tr_kick_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_rose_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_flash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_214214k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_trap_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_421k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_strike_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_mousyuu_ck( PLAYER_WORK *w )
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

static int com_sp_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another: moves 0 and 5 only while no shot is out */
int em1d_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 10 :
		w->pl_atck_flag = 0 ;
	case 1 :
	case 3 :
	case 4 :
	case 6 :
		return 1 ;
	default :
		break ;
	case 0 :
	case 5 :
		if( w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 7 :
	case 8 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl1d_special( PLAYER_WORK *w )
{
	static void ( *pl1d_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp0,
		pl1d_sp1,
		pl1d_sp2,
		pl1d_sp3,
		pl1d_sp4,
		pl1d_sp5,
		pl1d_sp6,
		pl1d_sp7,
		pl1d_sp8,
		pl1d_sp9,
		pl1d_spa,
		pl1d_spb,
	} ;

	pl1d_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: a kicked shot						*/
/*==============================================================*/
static void pl1d_sp0( PLAYER_WORK *w )
{
	static void ( *pl1d_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp00,
		pl1d_sp01,
		pl1d_sp02,
	} ;

	pl1d_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl1d_sp01( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl1d_set( w, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp02( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 1: a leaping kick						*/
/*==============================================================*/
static void pl1d_sp1( PLAYER_WORK *w )
{
	static void ( *pl1d_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp10,
		pl1d_sp11,
		pl1d_sp12,
		pl1d_sp13,
		pl1d_sp14,
	} ;

	pl1d_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl1d_sp11( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x28000 ;
			w->rate_gx = 0x200 ;
			break ;
		case 1 :
			w->rate_x = 0x36000 ;
			w->rate_gx = 0x220 ;
			break ;
		case 2 :
			w->rate_x = 0x44000 ;
			w->rate_gx = 0x240 ;
			break ;
		}
		rate_x_dir( w ) ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x4000 ;
		pl_char_set( w, 2, w->atck_level + 6 ) ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* the kick's frames over, a fast fall */
static void pl1d_sp12( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x28000 ;
	}
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
}

static void pl1d_sp13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck2( w, -24 ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp14( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 2: a hop and a kick that rebounds		*/
/*			off a hit (no command calls it)						*/
/*==============================================================*/
static void pl1d_sp2( PLAYER_WORK *w )
{
	static void ( *pl1d_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp20,
		pl1d_sp21,
		pl1d_sp22,
		pl1d_sp23,
		pl_suki_move,
		pl1d_sp25,
	} ;

	pl1d_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp20( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 15 ;
	else no = 16 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, no ) ;
}

static void pl1d_sp21( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			no = 17 ;
			w->rate_x = 0x24000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x78000 ;
		}
		else {
			no = 18 ;
			w->rate_x = 0x3a000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x80000 ;
		}
		rate_x_dir( w ) ;
		w->rate_gy = -0x5800 ;
		pl_char_set( w, 2, no ) ;
		w->jump_flag = 1 ;
		CpSnd_pl_vo_Req( w, 31 ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* the kick: a hit rebounds her */
static void pl1d_sp22( PLAYER_WORK *w )
{
	int no ;

	pl_rate_add( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->hit_flag == 1 ){
			w->routine_3 = 5 ;
			w->hit_flag = 0 ;
			w->rate_x = 0x20000 ;
			rate_x_dir( w ) ;
			if( w->atck_level == 0 ) no = 19 ;
			else no = 20 ;
			pl_char_set( w, 2, no ) ;
			CpSnd_cm_vo_Req( w, 37 ) ;
		}
	}
	else pl_char_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_y = -0x10000 ;
		if( w->cg_end_flag < 0 ) return ;
	}
	else return ;
	if( w->atck_level == 0 ) no = 21 ;
	else no = 22 ;
	pl_char_set( w, 2, no ) ;
}

static void pl1d_sp23( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->hit_flag == 1 ){
		w->hit_flag = 0 ;
		w->rate_x = 0x4000 ;
		rate_x_dir( w ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( !w->atck_level ) pl_char_set( w, 2, 21 ) ;
		else pl_char_set( w, 2, 22 ) ;
	}
	pl_char_move( w ) ;
}

/* the rebound, falling back to step 3 */
static void pl1d_sp25( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 = 3 ;
		w->rate_y = -0x10000 ;
		if( !w->atck_level ) pl_char_set( w, 2, 21 ) ;
		else pl_char_set( w, 2, 22 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 3: a dash								*/
/*==============================================================*/
static void pl1d_sp3( PLAYER_WORK *w )
{
	static void ( *pl1d_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp30,
		pl1d_sp31,
		pl_suki_move,
	} ;

	pl1d_sp3_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = w->chr_dir ? 0x40000 : -0x40000 ;
		w->rate_gx = 0 ;
		break ;
	case 1 :
		w->rate_x = w->chr_dir ? 0x50000 : -0x50000 ;
		w->rate_gx = 0 ;
		break ;
	case 2 :
		w->rate_x = w->chr_dir ? 0x60000 : -0x60000 ;
		w->rate_gx = 0 ;
		break ;
	}
	w->orig_cancel_ng = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl1d_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	if( w->cg_type ) pl_rate_add_x( w ) ;
}

/*==============================================================*/
/*			Special move 4: a dash that catches					*/
/*==============================================================*/
static void pl1d_sp4( PLAYER_WORK *w )
{
	static void ( *pl1d_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp40,
		pl1d_sp41,
		pl1d_sp42,
		pl_suki_move,
	} ;

	pl1d_sp4_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = w->chr_dir ? 0 : 0 ;
		break ;
	case 1 :
		w->rate_x = w->chr_dir ? 0x24000 : -0x24000 ;
		break ;
	case 2 :
		w->rate_x = w->chr_dir ? 0x48000 : -0x48000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->orig_cancel_ng = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

static void pl1d_sp41( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( w->cg_type ) pl_rate_add_x( w ) ;
	if( w->hit_flag == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		catch_hosei0( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		w->muteki_flag = 1 ;
		w->no_piyo_flag = 1 ;
	}
	pl_suki_move( w ) ;
}

static void pl1d_sp42( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		catch_out( w, 88 ) ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 5: two kicked shots					*/
/*==============================================================*/
static void pl1d_sp5( PLAYER_WORK *w )
{
	static void ( *pl1d_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp50,
		pl1d_sp51,
		pl1d_sp52,
		pl1d_sp53,
		pl1d_sp52,
		pl_suki_move,
	} ;

	pl1d_sp5_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl1d_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl1d_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp52( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->routine_3 ++ ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp53( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl1d_set( w, 2 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 6: a rising kick, rebounding off a hit	*/
/*==============================================================*/
static void pl1d_sp6( PLAYER_WORK *w )
{
	static void ( *pl1d_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp60,
		pl1d_sp61,
		pl1d_sp62,
		pl1d_sp63,
		pl_suki_move,
		pl1d_sp65,
		pl1d_sp66,
		pl_suki_move,
	} ;

	pl1d_sp6_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl1d_sp61( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xb0000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xb8000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xc0000 ;
			w->rate_gy = -0x8000 ;
			break ;
		}
		rate_x_dir( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* at the top, a turn over and a fast fall */
static void pl1d_sp62( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x30000 ;
			break ;
		case 1 :
			w->rate_x = 0x48000 ;
			break ;
		case 2 :
			w->rate_x = 0x60000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_y = -0x50000 ;
		w->rate_gy = -0x4700 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1d_sp63( PLAYER_WORK *w )
{
	if( w->hit_flag ){
		w->routine_3 = 5 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->cg_type = 0 ;
	}
	else {
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 30 ) ;
			ef_gr_set( w, 0, 0 ) ;
			return ;
		}
		if( !w->cg_type ) pl_char_move( w ) ;
		pl_rate_add( w ) ;
	}
}

/* the rebound, at a frame mark or unless the kick has hit */
static void pl1d_sp65( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = -0x32000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
		rate_x_dir( w ) ;
		pl_rate_add_y( w ) ;
	}
	else if( w->hit_flag < 0 || w->hit_flag == 0 ){
		w->routine_3 ++ ;
		w->rate_x = -0x12000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
		rate_x_dir( w ) ;
		pl_rate_add_y( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1d_sp66( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Super combo 7: a slide that kicks the opponent up	*/
/*==============================================================*/
static void pl1d_sp7( PLAYER_WORK *w )
{
	static void ( *pl1d_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp70,
		pl1d_sp71,
		pl1d_sp72,
		pl1d_sp73,
		pl1d_sp74,
		pl_suki_move,
	} ;

	pl1d_sp7_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	w->rate_x = w->chr_dir ? -0x34000 : 0x34000 ;
	w->rate_gx = 0 ;
	w->hit_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 36 ) ;
	w->jump_flag = 1 ;
}

static void pl1d_sp71( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -23, 77 ) ;
	}
	pl_char_move( w ) ;
}

/* the slide: on a hit, a leap after the opponent */
static void pl1d_sp72( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3][2] = {
		{ 0x6db6d, -0x5397 },
		{ 0x92492, -0x6f74 },
		{ 0xc30c3, -0x949b },
	} ;

	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
	}
	if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	w->rate_x += w->rate_gx ;
	if( w->cg_end_flag < 0 ){
		if( w->hit_flag != 1 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 39 ) ;
		}
		else {
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			w->rate_y = spd_tbl[w->atck_level][0] ;
			w->rate_gy = spd_tbl[w->atck_level][1] ;
			pl_char_set( w, 2, w->atck_level + 42 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl1d_sp73( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pls1d_set( w, 2 ) ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 84 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp74( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		w->xyz.x.w.h += w->chr_dir ? 0xc0000 : -0xc0000 ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		ef_gr_set( w, 0, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Super combo 8: a leap that catches, and a run of	*/
/*			kicks by a table									*/
/*==============================================================*/
/* step 5's pictures, by the strength: one kick after another till the leap off (61) */
static const Sint32 dancing_tbl[3][10] = {
	{ 53, 54, 56, 57, 61, 0, 0, 0, 0, 0 },
	{ 62, 64, 66, 68, 70, 58, 61, 0, 0, 0 },
	{ 63, 65, 67, 69, 71, 72, 59, 60, 61, 0 },
} ;

static void pl1d_sp8( PLAYER_WORK *w )
{
	static void ( *pl1d_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp80,
		pl1d_sp81,
		pl1d_sp82,
		pl1d_sp83,
		pl1d_sp84,
		pl1d_sp85,
		pl1d_sp86,
		pl1d_sp87,
		pl1d_sp_exit,
	} ;

	pl1d_sp8_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 45 ) ;
}

static void pl1d_sp81( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -23, 77 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp82( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->hit_flag = 0 ;
		w->rate_x = w->chr_dir ? -0x60000 : 0x60000 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}

/* the leap, by the strength */
static void pl1d_sp83( PLAYER_WORK *w )
{
	Sint32 spd_tbl[3][2] = {
		{ 0x64000, 0 },
		{ 0x74000, 0 },
		{ 0x84000, 0 },
	} ;

	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( w->cg_type ) pl_rate_add_x( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = w->chr_dir ? spd_tbl[w->atck_level][0] : -spd_tbl[w->atck_level][0] ;
		w->rate_y = 0x49249 ;
		w->rate_gy = -0x5397 ;
		CpSnd_pl_vo_Req( w, 10 ) ;
		ef_jmp_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* a catch brings both down; a landing or the screen's side ends it */
static void pl1d_sp84( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( w->cg_type ) pl_rate_add( w ) ;
	if( w->hit_flag == 1 ){
		em = w->vs_player ;
		w->routine_3 ++ ;
		ok_catch( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		land_pos_set( em ) ;
		w->muteki_flag = 1 ;
		w->timer0 = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 46 ) ;
		ef_gr_set( w, 0, 0 ) ;
		catch_hosei0( w ) ;
		catch_out( w, 108 ) ;
		return ;
	}
	if( land_pos_ck( w ) == 1 || ( !w->chr_dir && w->kabe_flag == 1 ) || ( w->chr_dir == 1 && w->kabe_flag == 2 ) ){
		w->routine_3 = 8 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 47 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* the kicks, one picture after another from the table */
static void pl1d_sp85( PLAYER_WORK *w )
{
	Sint32 no ;

	if( w->cg_end_flag < 0 ){
		if( ( no = dancing_tbl[w->atck_level][w->timer0] ) == 61 ){
			w->routine_3 ++ ;
			w->rate_x = w->chr_dir ? 0x38000 : -0x38000 ;
			w->rate_gx = w->chr_dir ? -0x240 : 0x240 ;
			w->rate_y = 0x48000 ;
			w->rate_gy = -0x4000 ;
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
			w->timer0 ++ ;
			if( w->atck_level ) pl_char_set( w, 2, w->atck_level + 72 ) ;
			else pl_char_set( w, 2, no ) ;
		}
		else {
			w->timer0 ++ ;
			pl_char_set( w, 2, no ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1d_sp86( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x28000 ;
	}
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
}

static void pl1d_sp87( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck2( w, 24 ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 50 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Super combo 9: two great kicked shots (no command	*/
/*			calls it)											*/
/*==============================================================*/
static void pl1d_sp9( PLAYER_WORK *w )
{
	static void ( *pl1d_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_sp90,
		pl1d_sp91,
		pl1d_sp92,
		pl1d_sp93,
		pl1d_sp94,
		pl1d_sp95,
		pl1d_sp94,
		pl_suki_move,
	} ;

	pl1d_sp9_tbl[w->routine_3]( w ) ;
}

static void pl1d_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 50 ) ;
}

static void pl1d_sp91( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -19, 43 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp92( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp93( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl1d_set( w, 3 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp94( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->routine_3 ++ ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_sp95( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl1d_set( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl1d_spa( PLAYER_WORK *w )
{
	static void ( *pl1d_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_spa0,
		pl_suki_move,
	} ;

	pl1d_spa_tbl[w->routine_3]( w ) ;
}

static void pl1d_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 75 ) ;
}

/*==============================================================*/
/*			The EX move: move 2's hop and kick					*/
/*==============================================================*/
static void pl1d_spb( PLAYER_WORK *w )
{
	static void ( *pl1d_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_spb0,
		pl1d_spb1,
		pl1d_spb2,
		pl1d_spb3,
		pl_suki_move,
		pl1d_spb5,
	} ;

	pl1d_spb_tbl[w->routine_3]( w ) ;
}

static void pl1d_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 78 ) ;
}

static void pl1d_spb1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		w->rate_x = 0x24000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x78000 ;
		rate_x_dir( w ) ;
		w->rate_gy = -0x5800 ;
		pl_char_set( w, 2, 79 ) ;
		w->jump_flag = 1 ;
		CpSnd_pl_vo_Req( w, 31 ) ;
		ef_jmp_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1d_spb2( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->hit_flag == 1 ){
			w->routine_3 = 5 ;
			w->hit_flag = 0 ;
			w->rate_x = 0x20000 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 2, 80 ) ;
			CpSnd_cm_vo_Req( w, 37 ) ;
		}
	}
	else pl_char_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_y = -0x10000 ;
		if( w->cg_end_flag < 0 ) return ;
	}
	else return ;
	pl_char_set( w, 2, 81 ) ;
}

static void pl1d_spb3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->hit_flag == 1 ){
		w->hit_flag = 0 ;
		w->rate_x = 0x4000 ;
		rate_x_dir( w ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_char_set( w, 2, 81 ) ;
	pl_char_move( w ) ;
}

static void pl1d_spb5( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 = 3 ;
		w->rate_y = -0x10000 ;
		pl_char_set( w, 2, 81 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: on the ground, forward or behind, and	*/
/*			in the air											*/
/****************************************************************/
void pl1d_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1d_nage0,
		pl1d_nage1,
		pl1d_nage2,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl1d_jnage0,
		pl1d_jnage1,
	} ;

	if( w->atck_status ){
		if( !w->nage_status ) j_tbl[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1d_nage0( PLAYER_WORK *w )
{
	if( !w->nage_status ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 76 ) ;
	}
	else {
		w->routine_3 = 2 ;
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 77 ) ;
	}
}

/* the hits, one at each frame mark */
static void pl1d_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ) catch_out( w, 68 ) ;
		else if( w->cg_type == 3 ) em->muteki_flag = 1 ;
		else {
			ef_phit_set( w, -45, 81 ) ;
			if( w->cg_type == 1 ) catch_dm_calc( w, 109 ) ;
		}
		w->cg_type = 0 ;
	}
	if( w->cg_prm ){
		w->xyz.x.w.h += w->chr_dir ? w->cg_prm : -w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the throw behind */
static void pl1d_nage2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 72 ) ;
	}
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->xyz.x.w.h += w->chr_dir ? -w->cg_prm : w->cg_prm ;
		if( w->cg_prm == 24 ) ef_gr_set( w, 0, 0 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl1d_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1d_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* super combo 8's last step */
static void pl1d_sp_exit( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
}

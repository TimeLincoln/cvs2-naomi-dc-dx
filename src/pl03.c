/* Guile (character 03): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"

static void pl03_win0( PLAYER_WORK *w ) ;
static void pl03_win1( PLAYER_WORK *w ) ;
static void pl03_win2( PLAYER_WORK *w ) ;
static void pl03_win3( PLAYER_WORK *w ) ;
static void pl03_appear0( PLAYER_WORK *w ) ;
static void pl03_appear1( PLAYER_WORK *w ) ;
static void pl03_appear2( PLAYER_WORK *w ) ;
static void pl03_appear190( PLAYER_WORK *w ) ;
static void pl03_appear191( PLAYER_WORK *w ) ;
static void pl03_nml_p00( PLAYER_WORK *w ) ;
static void pl03_nml_k00( PLAYER_WORK *w ) ;
static void pl03_nml_k02( PLAYER_WORK *w ) ;
static void pl03_nml_k03( PLAYER_WORK *w ) ;
static void pl03_nml_k05( PLAYER_WORK *w ) ;
static void pl03_nml_k06( PLAYER_WORK *w ) ;
static void pl03_sit_p00( PLAYER_WORK *w ) ;
static void pl03_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc03_ck( PLAYER_WORK *w ) ;
static int com_sss_ck( PLAYER_WORK *w ) ;
static int com_cfb_ck( PLAYER_WORK *w ) ;
static int com_sp_sonic_ck( PLAYER_WORK *w ) ;
static int com_ssk_ck( PLAYER_WORK *w ) ;
static int com_snc_ck( PLAYER_WORK *w ) ;
static int com_prv_ck( PLAYER_WORK *w ) ;
static void pl03_sp0( PLAYER_WORK *w ) ;
static void pl03_sp00( PLAYER_WORK *w ) ;
static void pl03_sp01( PLAYER_WORK *w ) ;
static void pl03_sp02( PLAYER_WORK *w ) ;
static void pl03_sp03( PLAYER_WORK *w ) ;
static void pl03_sp1( PLAYER_WORK *w ) ;
static void pl03_sp10( PLAYER_WORK *w ) ;
static void pl03_sp11( PLAYER_WORK *w ) ;
static void pl03_sp2( PLAYER_WORK *w ) ;
static void pl03_sp20( PLAYER_WORK *w ) ;
static void pl03_sp21( PLAYER_WORK *w ) ;
static void pl03_sp22( PLAYER_WORK *w ) ;
static void pl03_sp23( PLAYER_WORK *w ) ;
static void pl03_sp24( PLAYER_WORK *w ) ;
static void pl03_sp25( PLAYER_WORK *w ) ;
static void pl03_sp26( PLAYER_WORK *w ) ;
static void pl03_sp27( PLAYER_WORK *w ) ;
static void pl03_sp28( PLAYER_WORK *w ) ;
static void pl03_sp29( PLAYER_WORK *w ) ;
static void pl03_sp2_rate( PLAYER_WORK *w ) ;
static void pl03_sp3( PLAYER_WORK *w ) ;
static void pl03_sp30( PLAYER_WORK *w ) ;
static void pl03_sp31( PLAYER_WORK *w ) ;
static void pl03_sp32( PLAYER_WORK *w ) ;
static void pl03_sp33( PLAYER_WORK *w ) ;
static void pl03_sp34( PLAYER_WORK *w ) ;
static void pl03_sp4( PLAYER_WORK *w ) ;
static void pl03_sp40( PLAYER_WORK *w ) ;
static void pl03_sp5( PLAYER_WORK *w ) ;
static void pl03_sp50( PLAYER_WORK *w ) ;
static void pl03_sp51( PLAYER_WORK *w ) ;
static void pl03_sp52( PLAYER_WORK *w ) ;
static void pl03_sp53( PLAYER_WORK *w ) ;
static void pl03_sp54( PLAYER_WORK *w ) ;
static void pl03_sp6( PLAYER_WORK *w ) ;
static void pl03_sp60( PLAYER_WORK *w ) ;
static void pl03_nage0( PLAYER_WORK *w ) ;
static void pl03_nage1( PLAYER_WORK *w ) ;
static void pl03_nage2( PLAYER_WORK *w ) ;
static void pl03_nage3( PLAYER_WORK *w ) ;
static void pl03_nage4( PLAYER_WORK *w ) ;
static void pl03_nage5( PLAYER_WORK *w ) ;
static void pl03_jnage0( PLAYER_WORK *w ) ;
static void pl03_jnage1( PLAYER_WORK *w ) ;
static void pl03_jnage2( PLAYER_WORK *w ) ;
static void pl03_jnagek1( PLAYER_WORK *w ) ;
static void pl03_jnagek2( PLAYER_WORK *w ) ;
static void pl03_jnagek3( PLAYER_WORK *w ) ;

/****************************************************************/
void pl03_init( PLAYER_WORK *w )
{
	efct03_set( w ) ;
}

/****************************************************************/
void pl03_win( PLAYER_WORK *w )
{
	static void ( *pl03_win_tbl[] )( PLAYER_WORK *w ) = {
		pl03_win0,
		pl03_win1,
		pl03_win2,
		pl03_win3,
	} ;

	pl03_win_tbl[w->routine_3]( w ) ;
}

static void pl03_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl03_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl03_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_pause_no + 44 ) ;
}

static void pl03_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance, his own against character 25			*/
/****************************************************************/
void pl03_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_appear0,
		pl03_appear1,
		pl03_appear2,
	} ;
	static void ( *tbl25[] )( PLAYER_WORK *w ) = {
		pl03_appear190,
		pl03_appear191,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_RUGAL && stage_type != 8 ) tbl25[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl03_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl03_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	switch( Rnd() % 3 ){
	case 0 :
		pl_speech( w, 0 ) ;
		break ;
	case 1 :
		pl_speech( w, 1 ) ;
		break ;
	case 2 :
		pl_speech( w, 2 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl03_appear2( PLAYER_WORK *w )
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

static void pl03_appear190( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl03_appear191( PLAYER_WORK *w )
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
		else {
			pl_char_move( w ) ;
			if( w->cg_type != 0 ){
				pshl03_00_set( w, 2 ) ;
				w->cg_type = 0 ;
			}
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl03_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl03_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl03_nml_k00,
		pl_atck_move,
		pl03_nml_k02,
		pl03_nml_k03,
		pl_suki_move,
		pl03_nml_k05,
		pl03_nml_k06,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl03_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl03_sit_k00,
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

/* the punches, near and far, and forward with the heavy */
static void pl03_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) chr_no = 0 ;
		else chr_no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 46 ) chr_no = 2 ;
		else chr_no = 3 ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_FORWARD ) chr_no = 30 ;
		else if( w->em_target_dist < 58 ) chr_no = 4 ;
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* the kicks, near and far, and with the stick forward or back: hops and a flip kick */
static void pl03_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_lever & ( KEY_FORWARD | KEY_BACK ) && !w->pl_rensya_flag ){
			w->routine_3 = 5 ;
			chr_no = 33 ;
		}
		else if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
		break ;
	case 1 :
		if( w->atck_lever & ( KEY_FORWARD | KEY_BACK ) ){
			w->routine_3 = 2 ;
			chr_no = 31 ;
			ef_jmp_set( w ) ;
			if( w->atck_lever & KEY_FORWARD ){
				w->rate_x = 0x30000 ;
				w->rate_gx = -0x1800 ;
			}
			else {
				w->rate_x = -0x30000 ;
				w->rate_gx = 0x1800 ;
			}
			rate_x_dir( w ) ;
			pl_rate_add_x( w ) ;
		}
		else if( w->em_target_dist < 46 ) chr_no = 8 ;
		else chr_no = 9 ;
		break ;
	case 2 :
		if( w->atck_lever & ( KEY_FORWARD | KEY_BACK ) && w->em_target_dist < 72 ){
			chr_no = 32 ;
			ef_jmp_set( w ) ;
		}
		else if( w->em_target_dist < 54 ) chr_no = 10 ;
		else {
			w->routine_3 = 3 ;
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x1000 ;
			w->rate_y = 0x20000 ;
			w->rate_gy = -0x9c00 ;
			rate_x_dir( w ) ;
			pl_rate_add_x( w ) ;
			chr_no = 11 ;
		}
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl03_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type == 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl03_nml_k03( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl03_nml_k05( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x30000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
}

static void pl03_nml_k06( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 34 ) ;
	}
}

static void pl03_sit_p00( PLAYER_WORK *w )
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

static void pl03_sit_k00( PLAYER_WORK *w )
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
/*			The jumping attacks									*/
/****************************************************************/
void pl03_jatck_set( PLAYER_WORK *w )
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
void pl03_special_ck( PLAYER_WORK *w )
{
	if( com_sss_ck( w ) ) return ;
	if( com_cfb_ck( w ) ) return ;
	if( com_sp_sonic_ck( w ) ) return ;
	if( com_ssk_ck( w ) ) return ;
	if( com_snc_ck( w ) ) return ;
	if( com_prv_ck( w ) ) return ;
	if( cmd_gc03_ck( w ) ) return ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em03_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 3 :
		if( !w->jump_flag ) return em_super_ck( w ) ;
		break ;
	case 4 :
		w->pl_atck_flag = 0 ;
	case 0 :
		if( !w->jump_flag ) return 1 ;
		break ;
	case 1 :
		if( w->jump_flag == 0 && !w->pl_shl_cnt ) return 1 ;
		else break ;
	case 5 :
		if( w->jump_flag == 0 && w->pl_shl_cnt == 0 ) return em_super3_ck( w ) ;
		break ;
	}
	return 0 ;
}

int cmd_gc03_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Somersault Strike: it starts the move but lets the other checks run on */
static int com_sss_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( chg_1318k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
	}
	return 0 ;
}

/* the kicks' super combo */
static int com_cfb_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( chg_4646k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Sonic Hurricane, level 3 only */
static int com_sp_sonic_ck( PLAYER_WORK *w )
{
	if( chg_4646p_check( w, &w->com_w[5] ) == 1 && !w->pl_shl_cnt && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Somersault Kick */
static int com_ssk_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( chg_28k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Sonic Boom */
static int com_snc_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( chg_46p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int com_prv_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl03_special( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp0,
		pl03_sp1,
		pl03_sp2,
		pl03_sp3,
		pl03_sp4,
		pl03_sp5,
		pl03_sp6,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the Somersault Kick */
static void pl03_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp00,
		pl03_sp01,
		pl03_sp02,
		pl03_sp03,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level * 2 + 11 ) ;
}

static void pl03_sp01( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x80000 ;
			break ;
		case 1 :
			w->rate_y = 0x90000 ;
			break ;
		case 2 :
			w->rate_y = 0xa0000 ;
			break ;
		}
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp02( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level * 2 + 12 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_sp03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	pl_char_move( w ) ;
}

/* the Sonic Boom */
static void pl03_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp10,
		pl03_sp11,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_guard_req = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl03_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl03_00_set( w, 0 ) ;
	}
}

/* the Somersault Strike: a run of somersaults, two at the heavy level */
static void pl03_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp20,
		pl03_sp21,
		pl03_sp22,
		pl03_sp23,
		pl03_sp24,
		pl03_sp25,
		pl03_sp26,
		pl03_sp27,
		pl03_sp28,
		pl03_sp29,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 23 ) ;
}

static void pl03_sp21( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -10, 101 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl03_sp23( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->atck_level != 2 ) w->routine_3 = 6 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		pl_rate_add_x( w ) ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp24( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 26 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_sp25( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		pl_rate_add_x( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp26( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp27( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x18000 ;
			break ;
		case 1 :
			w->rate_x = 0x20000 ;
			break ;
		case 2 :
			w->rate_x = 0x28000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x6000 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp28( PLAYER_WORK *w )
{
	pl03_sp2_rate( w ) ;
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp29( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	pl_char_move( w ) ;
}

/* the last somersault's move in x, slowing it while it rises */
static void pl03_sp2_rate( PLAYER_WORK *w )
{
	if( w->rate_y > 0 ) w->rate_gy = -0x8000 ;
	pl_rate_add_x( w ) ;
}

/* the kicks' super combo: a rush forward */
static void pl03_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp30,
		pl03_sp31,
		pl03_sp32,
		pl03_sp33,
		pl03_sp34,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 37 ) ;
}

static void pl03_sp31( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -6, 91 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		if( w->chr_dir != 0 ) w->rate_x = 0x30000 ;
		else w->rate_x = -0x30000 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

static void pl03_sp33( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_jump_sub( w ) ;
	}
}

static void pl03_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
}

/* the taunt */
static void pl03_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp40,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( ( Rnd() & 1 ) == 0 ) CpSnd_pl_vo_Req( w, 16 ) ;
	else CpSnd_pl_vo_Req( w, 17 ) ;
	pl_char_set( w, 2, 17 ) ;
}

/* the Sonic Hurricane */
static void pl03_sp5( PLAYER_WORK *w )
{
	static void ( *pl03_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp50,
		pl03_sp51,
		pl03_sp52,
		pl03_sp53,
		pl03_sp54,
		pl_suki_move,
	} ;

	pl03_sp5_tbl[w->routine_3]( w ) ;
}

static void pl03_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_guard_req = 1 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 20 ) ;
}

static void pl03_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -12, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

static void pl03_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl03_00_set( w, 1 ) ;
	}
}

/* on until the shot has gone */
static void pl03_sp54( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->pl_shl_adrs ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 40 ) ;
	}
}

/* the move with the medium punch and kick */
static void pl03_sp6( PLAYER_WORK *w )
{
	static void ( *pl03_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp60,
		pl_suki_move,
	} ;

	pl03_sp6_tbl[w->routine_3]( w ) ;
}

static void pl03_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 33 ) ;
}

/****************************************************************/
/*			The throws: on the ground forward or back, and two	*/
/*			in the air											*/
/****************************************************************/
void pl03_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_nage0,
		pl03_nage1,
		pl03_nage2,
		pl03_nage3,
		pl03_nage4,
		pl03_nage5,
		pl_suki_move,
	} ;
	static void ( *jtbl0[] )( PLAYER_WORK *w ) = {
		pl03_jnage0,
		pl03_jnage1,
		pl03_jnage2,
	} ;
	static void ( *jtbl1[] )( PLAYER_WORK *w ) = {
		pl03_jnage0,
		pl03_jnagek1,
		pl03_jnagek2,
		pl03_jnagek3,
		pl_suki_move,
	} ;

	if( w->atck_status ){
		if( !w->nage_status ) jtbl0[w->routine_3]( w ) ;
		else jtbl1[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl03_nage0( PLAYER_WORK *w )
{
	if( !w->nage_status ){
		w->routine_3 = 2 ;
		pl_char_set( w, 2, 0 ) ;
		w->chr_dir ^= 1 ;
	}
	else if( w->nage_status == 1 ){
		w->routine_3 = 4 ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl03_nage1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl03_nage2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 80 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_nage3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the slam: the screen shakes */
static void pl03_nage4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_dm_calc( w, 82 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, -112, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_nage5( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		catch_out( w, 81 ) ;
	}
	pl_char_move( w ) ;
}

/* in the air, turned to face the middle of the screen */
static void pl03_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ) pl_char_set( w, 2, 2 ) ;
	else pl_char_set( w, 2, 3 ) ;
	if( w->pl_enemy_flag ){
		if( w->chr_dir ){
			if( w->xyz.x.w.h > scroll_work.center_x.w.h ) w->chr_dir = 0 ;
		}
		else if( w->xyz.x.w.h < scroll_work.center_x.w.h ) w->chr_dir = 1 ;
	}
	else if( w->pl_sp_buff.new & KEY_BACK ) w->chr_dir ^= 1 ;
	pl_char_move( w ) ;
}

static void pl03_jnage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 83 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_jnage2( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_to_sit( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_jnagek1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
	}
	pl_char_move( w ) ;
}

/* down together onto the floor */
static void pl03_jnagek2( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		catch_dm_calc( w, 86 ) ;
		catch_dm_calc( w, 85 ) ;
		pl_char_set( w, 2, 4 ) ;
		ef_phit_set( w, -21, 72 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_jnagek3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 84 ) ;
	}
	pl_char_move( w ) ;
}

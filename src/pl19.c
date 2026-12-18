/* Rugal (character 25): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl19_def.h"

static void pl19_win0( PLAYER_WORK *w ) ;
static void pl19_win1( PLAYER_WORK *w ) ;
static void pl19_win2( PLAYER_WORK *w ) ;
static void pl19_win3( PLAYER_WORK *w ) ;
static void pl19_appear0( PLAYER_WORK *w ) ;
static void pl19_appear1( PLAYER_WORK *w ) ;
static void vs03_appear0( PLAYER_WORK *w ) ;
static void vs03_appear1( PLAYER_WORK *w ) ;
static void vs0a_appear0( PLAYER_WORK *w ) ;
static void vs0a_appear1( PLAYER_WORK *w ) ;
static void vs1a_appear0( PLAYER_WORK *w ) ;
static void vs1a_appear1( PLAYER_WORK *w ) ;
static void pl19_nml_p00( PLAYER_WORK *w ) ;
static void pl19_nml_k00( PLAYER_WORK *w ) ;
static void pl19_sit_p00( PLAYER_WORK *w ) ;
static void pl19_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc19_ck( PLAYER_WORK *w ) ;
static int cmd_kwave_ck( PLAYER_WORK *w ) ;
static int cmd_jheaven_ck( PLAYER_WORK *w ) ;
static int cmd_gigpress_ck( PLAYER_WORK *w ) ;
static int cmd_jcut_ck( PLAYER_WORK *w ) ;
static int cmd_darkb_ck( PLAYER_WORK *w ) ;
static int cmd_jdsmash_ck( PLAYER_WORK *w ) ;
static int cmd_gpress_ck( PLAYER_WORK *w ) ;
static int cmd_reppu_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl19_sp0( PLAYER_WORK *w ) ;
static void pl19_sp00( PLAYER_WORK *w ) ;
static void pl19_sp01( PLAYER_WORK *w ) ;
static void pl19_sp1( PLAYER_WORK *w ) ;
static void pl19_sp10( PLAYER_WORK *w ) ;
static void pl19_sp11( PLAYER_WORK *w ) ;
static void pl19_sp12( PLAYER_WORK *w ) ;
static void pl19_sp13( PLAYER_WORK *w ) ;
static void pl19_sp2( PLAYER_WORK *w ) ;
static void pl19_sp20( PLAYER_WORK *w ) ;
static void pl19_sp21( PLAYER_WORK *w ) ;
static void pl19_sp22( PLAYER_WORK *w ) ;
static void pl19_sp3( PLAYER_WORK *w ) ;
static void pl19_sp30( PLAYER_WORK *w ) ;
static void pl19_sp31( PLAYER_WORK *w ) ;
static void pl19_sp32( PLAYER_WORK *w ) ;
static void pl19_sp4( PLAYER_WORK *w ) ;
static void pl19_sp40( PLAYER_WORK *w ) ;
static void pl19_sp41( PLAYER_WORK *w ) ;
static void pl19_sp42( PLAYER_WORK *w ) ;
static void pl19_sp45( PLAYER_WORK *w ) ;
static void pl19_sp46( PLAYER_WORK *w ) ;
static void pl19_sp5( PLAYER_WORK *w ) ;
static void pl19_sp50( PLAYER_WORK *w ) ;
static void pl19_sp51( PLAYER_WORK *w ) ;
static void pl19_sp52( PLAYER_WORK *w ) ;
static void pl19_sp53( PLAYER_WORK *w ) ;
static void pl19_sp6( PLAYER_WORK *w ) ;
static void pl19_sp60( PLAYER_WORK *w ) ;
static void pl19_sp61( PLAYER_WORK *w ) ;
static void pl19_sp62( PLAYER_WORK *w ) ;
static void pl19_sp7( PLAYER_WORK *w ) ;
static void pl19_sp70( PLAYER_WORK *w ) ;
static void pl19_sp71( PLAYER_WORK *w ) ;
static void pl19_sp72( PLAYER_WORK *w ) ;
static void pl19_sp73( PLAYER_WORK *w ) ;
static void pl19_sp74( PLAYER_WORK *w ) ;
static void pl19_sp77( PLAYER_WORK *w ) ;
static void pl19_sp78( PLAYER_WORK *w ) ;
static void pl19_sp79( PLAYER_WORK *w ) ;
static void pl19_sp7a( PLAYER_WORK *w ) ;
static void pl19_sp7b( PLAYER_WORK *w ) ;
static void pl19_sp8( PLAYER_WORK *w ) ;
static void pl19_sp80( PLAYER_WORK *w ) ;
static void pl19_sp81( PLAYER_WORK *w ) ;
static void pl19_sp82( PLAYER_WORK *w ) ;
static void pl19_sp84( PLAYER_WORK *w ) ;
static void pl19_sp9( PLAYER_WORK *w ) ;
static void pl19_sp90( PLAYER_WORK *w ) ;
static void pl19_sp91( PLAYER_WORK *w ) ;
static void pl19_sp92( PLAYER_WORK *w ) ;
static void pl19_sp93( PLAYER_WORK *w ) ;
static void pl19_sp94( PLAYER_WORK *w ) ;
static void pl19_sp95( PLAYER_WORK *w ) ;
static void pl19_sp97( PLAYER_WORK *w ) ;
static void pl19_spa( PLAYER_WORK *w ) ;
static void pl19_spa0( PLAYER_WORK *w ) ;
static void pl19_spb( PLAYER_WORK *w ) ;
static void pl19_spb0( PLAYER_WORK *w ) ;
static void pl19_spb1( PLAYER_WORK *w ) ;
static void pl19_spb2( PLAYER_WORK *w ) ;
static void pl19_nage0( PLAYER_WORK *w ) ;
static void pl19_nage1( PLAYER_WORK *w ) ;
static void pl19_nage2( PLAYER_WORK *w ) ;
static void pl19_jnage0( PLAYER_WORK *w ) ;
static void pl19_jnage1( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl19_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct19_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl19_win( PLAYER_WORK *w )
{
	static void ( *pl19_win_tbl[] )( PLAYER_WORK *w ) = {
		pl19_win0,
		pl19_win1,
		pl19_win2,
		pl19_win3,
	} ;

	pl19_win_tbl[w->routine_3]( w ) ;
}

static void pl19_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl19_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl19_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl19_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and others against Guile		*/
/*			(but on stage 8), Sagat and Vice					*/
/****************************************************************/
void pl19_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_appear0,
		pl19_appear1,
	} ;
	static void ( *tbl03[] )( PLAYER_WORK *w ) = {
		vs03_appear0,
		vs03_appear1,
	} ;
	static void ( *tbl10[] )( PLAYER_WORK *w ) = {
		vs0a_appear0,
		vs0a_appear1,
	} ;
	static void ( *tbl26[] )( PLAYER_WORK *w ) = {
		vs1a_appear0,
		vs1a_appear1,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	switch( em->pl_type ){
	case PL_BISON :
		tbl10[w->routine_3]( w ) ;
		break ;
	case PL_VICE :
		tbl26[w->routine_3]( w ) ;
		break ;
	case PL_GUILE :
		if( stage_type != 8 ){
			tbl03[w->routine_3]( w ) ;
			break ;
		}
	default :
		if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl19_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	pls19_set( w, 2 ) ;
	if( ( Rnd() & 1 ) == 1 || em->pl_sex == 1 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 81 ) ;
}

static void pl19_appear1( PLAYER_WORK *w )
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

/* against Guile: blows into the air */
static void vs03_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls19_set( w, 0 ) ;
	pl_char_set( w, 0, 82 ) ;
}

static void vs03_appear1( PLAYER_WORK *w )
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
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ) w->cg_type = 0 ;
		if( w->cg_type == 2 ){
			ef_bomb_set( w, -96, 0 ) ;
			ef_bomb_set( w, -80, 80 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 3 ){
			ef_bomb_set( w, -96, 48 ) ;
			ef_bomb_set( w, -112, 32 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 4 ){
			ef_bomb_set( w, -96, 80 ) ;
			ef_bomb_set( w, -80, 32 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 5 ){
			ef_pguard_sp_set( w, -8, 64 ) ;
			w->cg_type = 0 ;
			pl_guard_sd( w ) ;
		}
	}
}

/* against Sagat */
static void vs0a_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls19_set( w, 3 ) ;
	pl_char_set( w, 0, 83 ) ;
	w->timer1 = 0 ;
}

static void vs0a_appear1( PLAYER_WORK *w )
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
	else {
		pl_char_move( w ) ;
		if( w->cg_type ) w->timer1 = 1 ;
	}
}

/* against Vice */
static void vs1a_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void vs1a_appear1( PLAYER_WORK *w )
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

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl19_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl19_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl19_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sit_k00,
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

/* the punches, near and far */
static void pl19_nml_p00( PLAYER_WORK *w )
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
static void pl19_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 48 ) chr_no = 8 ;
		else chr_no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 46 ) chr_no = 10 ;
		else chr_no = 11 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl19_sit_p00( PLAYER_WORK *w )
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

static void pl19_sit_k00( PLAYER_WORK *w )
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

/* in the air */
void pl19_jatck_set( PLAYER_WORK *w )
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
void pl19_special_ck( PLAYER_WORK *w )
{
	if( cmd_kwave_ck( w ) ) return ;
	if( cmd_gigpress_ck( w ) ) return ;
	if( cmd_jheaven_ck( w ) ) return ;
	if( cmd_jcut_ck( w ) ) return ;
	if( cmd_darkb_ck( w ) ) return ;
	if( cmd_gpress_ck( w ) ) return ;
	if( cmd_jdsmash_ck( w ) ) return ;
	if( cmd_reppu_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc19_ck( w ) ) return ;
}

int cmd_gc19_ck( PLAYER_WORK *w )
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

/* the Kaiser Wave */
static int cmd_kwave_ck( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_641236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		lw->unk_3ca = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_jheaven_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Gigantic Pressure */
static int cmd_gigpress_ck( PLAYER_WORK *w )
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

/* the Genocide Cutter */
static int cmd_jcut_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dark Barrier */
static int cmd_darkb_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_41236k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* in the air */
static int cmd_jdsmash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( w->jump_flag && cmd_236p_check( w, cw ) == 1 && !land_pos_ck2( w, -24 ) && !w->pl_shl_cnt
	 && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the God Press */
static int cmd_gpress_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_63214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Reppuken */
static int cmd_reppu_ck( PLAYER_WORK *w )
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

static int cmd_provoke_ck( PLAYER_WORK *w )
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

/* whether a move can be cancelled into another */
int em19_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 10 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 4 :
		return 1 ;
	default :
		break ;
	case 1 :
	case 0 :
	case 2 :
		if( w->pl_shl_cnt != 0 ) break ;
		return 1 ;
	case 8 :
	case 5 :
		break ;
	case 6 :
		if( w->jump_flag != 0 ) return 1 ;
		break ;
	case 9 :
	case 7 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl19_special( PLAYER_WORK *w )
{
	static void ( *pl19_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp0,
		pl19_sp1,
		pl19_sp2,
		pl19_sp3,
		pl19_sp4,
		pl19_sp5,
		pl19_sp6,
		pl19_sp7,
		pl19_sp8,
		pl19_sp9,
		pl19_spa,
		pl19_spb,
	} ;

	pl19_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The Reppuken										*/
/*==============================================================*/
static void pl19_sp0( PLAYER_WORK *w )
{
	static void ( *pl19_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp00,
		pl19_sp01,
	} ;

	pl19_sp0_tbl[w->routine_3]( w ) ;
}

static void pl19_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl19_sp01( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pshl19_set( w, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Kaiser Wave: charged while its button is held	*/
/*==============================================================*/
static void pl19_sp1( PLAYER_WORK *w )
{
	static void ( *pl19_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp10,
		pl19_sp11,
		pl19_sp12,
		pl19_sp13,
		pl_suki_move,
	} ;

	pl19_sp0_tbl[w->routine_3]( w ) ;
}

static void pl19_sp10( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	w->routine_3 ++ ;
	w->pl_rensya_flag = 1 ;
	lw->sp_timer = 0 ;
	lw->kaiser_level = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 3 ) ;
}

static void pl19_sp11( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 4 ) ;
	}
	else pl_char_move( w ) ;
}

/* the charge: a level every 50 frames, up to 2, till the button is let go */
static void pl19_sp12( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	int end = 0 ;

	if( !w->pl_enemy_flag ){
		lw->sp_timer ++ ;
		if( lw->sp_timer == 50 ){
			lw->kaiser_level ++ ;
			lw->sp_timer = 0 ;
			if( lw->kaiser_level >= 3 ){
				lw->kaiser_level = 2 ;
				end = 1 ;
			}
			pl_char_set( w, 2, lw->kaiser_level + 4 ) ;
		}
		switch( w->atck_level ){
		case 0 :
			if( w->pl_sp_buff.new & KEY_LP ) break ;
			end = 1 ;
			break ;
		case 1 :
			if( w->pl_sp_buff.new & KEY_MP ) break ;
			else end = 1 ;
			break ;
		case 2 :
			if( w->pl_sp_buff.new & KEY_HP ) break ;
			end = 1 ;
			break ;
		}
	}
	else end = 1 ;
	if( end ){
		w->routine_3 ++ ;
		w->atck_level = lw->kaiser_level ;
		w->pl_rensya_flag = 0 ;
		w->pl_atck_flag = 1 ;
		pl_char_set( w, 2, 7 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp13( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pshl19_set( w, 1 ) ;
		}
	}
}

/*==============================================================*/
/*			The Dark Barrier: a shot, held till it is gone		*/
/*==============================================================*/
static void pl19_sp2( PLAYER_WORK *w )
{
	static void ( *pl19_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp20,
		pl19_sp21,
		pl19_sp22,
		pl_suki_move,
	} ;

	pl19_sp2_tbl[w->routine_3]( w ) ;
}

static void pl19_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl19_sp21( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pshl19_set( w, 2 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 11 ) ;
	}
}

/*==============================================================*/
/*			The Genocide Cutter									*/
/*==============================================================*/
static void pl19_sp3( PLAYER_WORK *w )
{
	static void ( *pl19_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp30,
		pl19_sp31,
		pl19_sp32,
		pl_suki_move,
	} ;

	pl19_sp3_tbl[w->routine_3]( w ) ;
}

static void pl19_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x8000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0xc000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl19_sp31( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_rate_dir( w ) ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			pl_char_set( w, 2, w->atck_level + 17 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl19_sp32( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 20 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The God Press: a rush that grabs and carries the	*/
/*			opponent into the screen's side						*/
/*==============================================================*/
static void pl19_sp4( PLAYER_WORK *w )
{
	static void ( *pl19_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp40,
		pl19_sp41,
		pl19_sp42,
		pl_suki_move,
		pl_suki_move,
		pl19_sp45,
		pl19_sp46,
	} ;

	pl19_sp4_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl19_sp40( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		lw->sp_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		lw->sp_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		lw->sp_timer = 60 ;
		break ;
	}
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 23 ) ;
}

static void pl19_sp41( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 24 ) ;
		pl_rate_add_x( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the rush: the grab (on to step 5), or a stop at the end of its time, a wall or
   when it is blocked (on to step 6) */
static void pl19_sp42( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	pl_rate_add_x( w ) ;
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 || w->kabe_flag || w->pl_oshi_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 25 ) ;
	}
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		w->scr_stop_req = 0 ;
		lw->sp_timer = 120 ;
		w->jump_flag = 1 ;
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x3000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 26 ) ;
		w->routine_3 = 5 ;
		pl_catch_sd( w ) ;
	}
	if( w->hit_flag < 0 ){
		pl_char_set( w, 2, 27 ) ;
		w->routine_3 = 6 ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

/* carried till the screen's side or the end of its time */
static void pl19_sp45( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;
	int wall ;
	Sint16 x ;

	w->scr_stop_req = 0 ;
	em->scr_stop_req = 0 ;
	wall = 0 ;
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 29 ) ;
		ef_smoke_attack_set( w, 16 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( x = scroll_work.center_x.w.h, !w->chr_dir ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 28 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		w->routine_3 = 6 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 28 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp46( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			catch_out( w, w->atck_level + 25 ) ;
			ef_bomb_set( w, -112, 80 ) ;
			cam_shake_set( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 5: a shot, slid back from				*/
/*==============================================================*/
static void pl19_sp5( PLAYER_WORK *w )
{
	static void ( *pl19_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp50,
		pl19_sp51,
		pl19_sp52,
		pl19_sp53,
	} ;

	pl19_sp5_tbl[w->routine_3]( w ) ;
}

static void pl19_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
	if( !w->atck_level ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else {
		w->rate_x = 0x54000 ;
		w->rate_gx = -0x4000 ;
	}
}

static void pl19_sp51( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 47 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ) w->cg_type = 0 ;
	}
}

static void pl19_sp52( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 1 ;
			pshl19_set( w, 3 ) ;
		}
		if( w->cg_type ){
			pl_rate_dir_x( w ) ;
			if( w->rate_x <= 0 ){
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
			}
		}
	}
}

static void pl19_sp53( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->rate_x <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Special move 6: a shot from the air					*/
/*==============================================================*/
static void pl19_sp6( PLAYER_WORK *w )
{
	static void ( *pl19_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp60,
		pl19_sp61,
		pl19_sp62,
		pl_suki_move,
	} ;

	pl19_sp6_tbl[w->routine_3]( w ) ;
}

static void pl19_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
}

static void pl19_sp61( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		w->rate_y = -0x30000 ;
		w->rate_gy = -0x1000 ;
		rate_x_dir( w ) ;
	}
	else {
		if( w->cg_type == 1 ) w->cg_type = 0 ;
		pl_char_move( w ) ;
	}
}

static void pl19_sp62( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pshl19_set( w, 4 ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 33 ) ;
	}
}

/*==============================================================*/
/*			The Gigantic Pressure: the God Press as a super		*/
/*			combo, the opponent carried into both sides			*/
/*==============================================================*/
static void pl19_sp7( PLAYER_WORK *w )
{
	static void ( *pl19_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp70,
		pl19_sp71,
		pl19_sp72,
		pl19_sp73,
		pl19_sp74,
		pl_suki_move,
		pl_suki_move,
		pl19_sp77,
		pl19_sp78,
		pl19_sp79,
		pl19_sp7a,
		pl19_sp7b,
	} ;

	pl19_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl19_sp70( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		lw->sp_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		lw->sp_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		lw->sp_timer = 60 ;
		break ;
	}
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 34 ) ;
}

static void pl19_sp71( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 48, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl19_sp73( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 35 ) ;
		pl_rate_add_x( w ) ;
		w->kabe_flag = 0 ;
	}
	else pl_char_move( w ) ;
}

/* the rush: the grab (on to step 7, or 10 for the light one), or a stop */
static void pl19_sp74( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	pl_rate_add_x( w ) ;
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 || w->kabe_flag || w->pl_oshi_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 36 ) ;
	}
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		w->scr_stop_req = 0 ;
		lw->sp_timer = 120 ;
		lw->bounce_flag = 4 ;
		w->jump_flag = 1 ;
		w->rate_x = 0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x3000 ;
		rate_x_dir( w ) ;
		if( !w->atck_level ){
			w->routine_3 = 10 ;
			pl_char_set( w, 2, 37 ) ;
		}
		else {
			w->routine_3 = 7 ;
			pl_char_set( w, 2, 38 ) ;
		}
		pl_catch_sd( w ) ;
	}
	if( w->hit_flag < 0 ){
		pl_char_set( w, 2, 39 ) ;
		w->routine_3 = 6 ;
	}
	pl_char_move( w ) ;
}

/* carried into the side ahead, bounced back off it */
static void pl19_sp77( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	int wall ;
	Sint16 x ;

	wall = 0 ;
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( !w->rate_y ){
			if( lw->bounce_flag ){
				lw->bounce_flag = 0 ;
				land_pos_set( w ) ;
				w->xyz.y.w.h += 2 ;
			}
			else {
				lw->bounce_flag = 1 ;
				land_pos_set( w ) ;
			}
		}
	}
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 40 ) ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( x = scroll_work.center_x.w.h, !w->chr_dir ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x = x + 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		lw->sp_timer = 120 ;
		w->kabe_flag = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = -0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x2000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 41 ) ;
		cam_shake_set( 2 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
		ef_bomb_set( w, -112, 80 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		lw->sp_timer = 120 ;
		w->routine_3 = 8 ;
		w->kabe_flag = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = 0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x2000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 41 ) ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

static void pl19_sp78( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 42 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			if( w->atck_level == 2 ){
				pshl19_set( w, 5 ) ;
				catch_dm_calc( w, 70 ) ;
			}
			else catch_dm_calc( w, 69 ) ;
		}
	}
}

/* turned round to carry the opponent back */
static void pl19_sp79( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 2, 43 ) ;
	}
	else pl_char_move( w ) ;
}

/* carried into the other side */
static void pl19_sp7a( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	int wall ;
	Sint16 x ;

	wall = 0 ;
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( !w->rate_y ){
			if( lw->bounce_flag ){
				lw->bounce_flag = 0 ;
				land_pos_set( w ) ;
				w->xyz.y.w.h += 2 ;
			}
			else {
				lw->bounce_flag = 1 ;
				land_pos_set( w ) ;
			}
		}
	}
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 40 ) ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( x = scroll_work.center_x.w.h, !w->chr_dir ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 44 ) ;
		cam_shake_set( 2 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
		ef_bomb_set( w, -112, 80 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		w->routine_3 = 11 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

static void pl19_sp7b( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			catch_out( w, w->atck_level + 31 ) ;
			pshl19_set( w, 5 ) ;
			cam_shake_set( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 8: a leap that grabs					*/
/*==============================================================*/
static void pl19_sp8( PLAYER_WORK *w )
{
	static void ( *pl19_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp80,
		pl19_sp81,
		pl19_sp82,
		pl_suki_move,
		pl19_sp84,
	} ;

	pl19_sp8_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl19_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 53 ) ;
}

/* nearer the opponent if it is in the air or far off */
static void pl19_sp81( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			lw->sp_timer = 10 ;
			w->rate_x = 0x70000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
		}
		else {
			lw->sp_timer = 30 ;
			w->rate_x = 0xa0000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
		}
		rate_x_dir( w ) ;
		pl_char_set( w, 2, w->atck_level + 55 ) ;
		if( em->jump_flag || w->em_target_dist >= 64 ){
			if( w->chr_dir == 0 ) w->xyz.x.w.h -= 63 ;
			else w->xyz.x.w.h += 63 ;
		}
		pls19_set( w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_sp82( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	pl_rate_add_x( w ) ;
	lw->sp_timer -- ;
	if( !lw->sp_timer ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 58 ) ;
	}
	else {
		if( w->hit_flag == 1 ){
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 4 ;
			pl_char_set( w, 2, 57 ) ;
		}
		else if( w->hit_flag ){
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 58 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pls19_set( w, 6 ) ;
		}
	}
}

static void pl19_sp84( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pls19_set( w, 4 ) ;
		}
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			catch_out( w, w->atck_level + 67 ) ;
			ef_bomb_set( w, -66, 131 ) ;
		}
	}
}

/*==============================================================*/
/*			Super combo 9: a leap								*/
/*==============================================================*/
static void pl19_sp9( PLAYER_WORK *w )
{
	static void ( *pl19_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp90,
		pl19_sp91,
		pl19_sp92,
		pl19_sp93,
		pl19_sp94,
		pl19_sp95,
		pl_suki_move,
		pl19_sp97,
	} ;

	pl19_sp9_tbl[w->routine_3]( w ) ;
}

static void pl19_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
}

static void pl19_sp91( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -42, 118 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type == 3 ) w->cg_type = 2 ;
}

static void pl19_sp93( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x10000 ;
		w->rate_y = 0x60000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x4000 ;
		if( w->atck_level == 2 ) w->rate_y = 0x50000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
	}
	else pl_char_move( w ) ;
}

/* the top of the leap: the heavy one leaps again */
static void pl19_sp94( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_rate_add( w ) ;
		if( w->rate_y <= 0 ){
			if( w->atck_level == 2 ){
				w->routine_3 = 7 ;
				pl_char_set( w, 2, 53 ) ;
				w->rate_x = 0x38000 ;
				w->rate_y = 0x48000 ;
				w->rate_gx = 0 ;
				w->rate_gy = -0x4000 ;
			}
			else {
				w->routine_3 ++ ;
				w->rate_x = 0x10000 ;
				w->rate_gx = 0 ;
				pl_char_set( w, 2, 51 ) ;
			}
			rate_x_dir( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl19_sp95( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 52 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp97( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 = 5 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl19_spa( PLAYER_WORK *w )
{
	static void ( *pl19_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl19_spa0,
		pl_suki_move,
	} ;

	pl19_spa_tbl[w->routine_3]( w ) ;
}

static void pl19_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 54 ) ;
}

/*==============================================================*/
/*			The EX move: a jump								*/
/*==============================================================*/
static void pl19_spb( PLAYER_WORK *w )
{
	static void ( *pl19_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl19_spb0,
		pl19_spb1,
		pl19_spb2,
		pl_suki_move,
	} ;

	pl19_spb_tbl[w->routine_3]( w ) ;
}

static void pl19_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xc000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 57 ) ;
}

static void pl19_spb1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_rate_dir( w ) ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			pl_char_set( w, 2, 58 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl19_spb2( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 59 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: on the ground, and in the air			*/
/****************************************************************/
void pl19_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl19_nage0,
		pl19_nage1,
		pl19_nage2,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl19_jnage0,
		pl19_jnage1,
	} ;

	if( w->nage_status != 2 ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* forward, or turned round to throw behind */
static void pl19_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ) pl_char_set( w, 2, 55 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 2, 56 ) ;
	}
}

static void pl19_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_prm != 0 ){
		w->cg_prm = 0 ;
		pl_tight_sd( em ) ;
		pl_bone_sd( em ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 65 ) ;
		else catch_out( w, 66 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status ) w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

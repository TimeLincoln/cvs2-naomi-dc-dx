/* Terry Bogard (character 18): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "hit.h"
#include "pl12_def.h"

static void pl12_win0( PLAYER_WORK *w ) ;
static void pl12_win1( PLAYER_WORK *w ) ;
static void pl12_win2( PLAYER_WORK *w ) ;
static void pl12_win3( PLAYER_WORK *w ) ;
static void pl12_appear0( PLAYER_WORK *w ) ;
static void pl12_appear1( PLAYER_WORK *w ) ;
static void vs01_appear0( PLAYER_WORK *w ) ;
static void vs01_appear1( PLAYER_WORK *w ) ;
static void vs16_appear0( PLAYER_WORK *w ) ;
static void vs16_appear1( PLAYER_WORK *w ) ;
static void vs17_appear0( PLAYER_WORK *w ) ;
static void vs17_appear1( PLAYER_WORK *w ) ;
static void vs17_appear2( PLAYER_WORK *w ) ;
static void vs17_appear3( PLAYER_WORK *w ) ;
static void vs29_appear0( PLAYER_WORK *w ) ;
static void vs29_appear1( PLAYER_WORK *w ) ;
static void pl12_nml_p00( PLAYER_WORK *w ) ;
static void pl12_nml_p02( PLAYER_WORK *w ) ;
static void pl12_nml_k00( PLAYER_WORK *w ) ;
static void pl12_sit_p00( PLAYER_WORK *w ) ;
static void pl12_sit_p02( PLAYER_WORK *w ) ;
static void pl12_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc12_ck( PLAYER_WORK *w ) ;
static int cmd_rtackle_ck( PLAYER_WORK *w ) ;
static int cmd_powerg_ck( PLAYER_WORK *w ) ;
static int cmd_bwolf_ck( PLAYER_WORK *w ) ;
static int cmd_pdunk_ck( PLAYER_WORK *w ) ;
static int cmd_pwave_ck( PLAYER_WORK *w ) ;
static int cmd_barn_ck( PLAYER_WORK *w ) ;
static int cmd_cshoot_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl12_sp0( PLAYER_WORK *w ) ;
static void pl12_sp00( PLAYER_WORK *w ) ;
static void pl12_sp01( PLAYER_WORK *w ) ;
static void pl12_sp1( PLAYER_WORK *w ) ;
static void pl12_sp10( PLAYER_WORK *w ) ;
static void pl12_sp11( PLAYER_WORK *w ) ;
static void pl12_sp12( PLAYER_WORK *w ) ;
static void pl12_sp2( PLAYER_WORK *w ) ;
static void pl12_sp20( PLAYER_WORK *w ) ;
static void pl12_sp21( PLAYER_WORK *w ) ;
static void pl12_sp22( PLAYER_WORK *w ) ;
static void pl12_sp23( PLAYER_WORK *w ) ;
static void pl12_sp3( PLAYER_WORK *w ) ;
static void pl12_sp30( PLAYER_WORK *w ) ;
static void pl12_sp31( PLAYER_WORK *w ) ;
static void pl12_sp32( PLAYER_WORK *w ) ;
static void pl12_sp4( PLAYER_WORK *w ) ;
static void pl12_sp40( PLAYER_WORK *w ) ;
static void pl12_sp5( PLAYER_WORK *w ) ;
static void pl12_sp50( PLAYER_WORK *w ) ;
static void pl12_sp51( PLAYER_WORK *w ) ;
static void pl12_sp52( PLAYER_WORK *w ) ;
static void pl12_sp53( PLAYER_WORK *w ) ;
static void pl12_sp6( PLAYER_WORK *w ) ;
static void pl12_sp60( PLAYER_WORK *w ) ;
static void pl12_sp61( PLAYER_WORK *w ) ;
static void pl12_sp62( PLAYER_WORK *w ) ;
static void pl12_sp63( PLAYER_WORK *w ) ;
static void pl12_sp64( PLAYER_WORK *w ) ;
static void pl12_sp66( PLAYER_WORK *w ) ;
static void pl12_sp67( PLAYER_WORK *w ) ;
static void pl12_sp7( PLAYER_WORK *w ) ;
static void pl12_sp70( PLAYER_WORK *w ) ;
static void pl12_sp71( PLAYER_WORK *w ) ;
static void pl12_sp72( PLAYER_WORK *w ) ;
static void pl12_sp73( PLAYER_WORK *w ) ;
static void pl12_sp74( PLAYER_WORK *w ) ;
static void pl12_sp8( PLAYER_WORK *w ) ;
static void pl12_sp80( PLAYER_WORK *w ) ;
static void pl12_sp81( PLAYER_WORK *w ) ;
static void pl12_sp9( PLAYER_WORK *w ) ;
static void pl12_sp90( PLAYER_WORK *w ) ;
static void pl12_sp91( PLAYER_WORK *w ) ;
static void pl12_sp92( PLAYER_WORK *w ) ;
static void pl12_sp93( PLAYER_WORK *w ) ;
static void pl12_nage0( PLAYER_WORK *w ) ;
static void pl12_nage1( PLAYER_WORK *w ) ;
static void pl12_nage2( PLAYER_WORK *w ) ;
static void pl12_jnage0( PLAYER_WORK *w ) ;
static void pl12_jnage1( PLAYER_WORK *w ) ;

void pl12_init( PLAYER_WORK *w )
{
	efct12_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl12_win( PLAYER_WORK *w )
{
	static void ( *pl12_win_tbl[] )( PLAYER_WORK *w ) = {
		pl12_win0,
		pl12_win1,
		pl12_win2,
		pl12_win3,
	} ;

	pl12_win_tbl[w->routine_3]( w ) ;
}

static void pl12_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl12_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no; his own against Rock */
static void pl12_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_ROCK ) pl_char_set( w, 0, 86 ) ;
	else pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl12_win3( PLAYER_WORK *w )
{
	if( w->cg_type == 5 ){
		w->cg_type = 0 ;
		pls12_set( w, 0 ) ;
	}
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances: against Ken, Geese, Yamazaki and Rock	*/
/****************************************************************/
void pl12_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_appear0,
		pl12_appear1,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		vs01_appear0,
		vs01_appear1,
	} ;
	static void ( *tbl22[] )( PLAYER_WORK *w ) = {
		vs16_appear0,
		vs16_appear1,
	} ;
	static void ( *tbl23[] )( PLAYER_WORK *w ) = {
		vs17_appear0,
		vs17_appear1,
		vs17_appear2,
		vs17_appear3,
	} ;
	static void ( *tbl41[] )( PLAYER_WORK *w ) = {
		vs29_appear0,
		vs29_appear1,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	switch( em->pl_type ){
	case PL_KEN :
		tbl1[w->routine_3]( w ) ;
		break ;
	case PL_GEESE :
		tbl22[w->routine_3]( w ) ;
		break ;
	case PL_YAMAZAKI :
		tbl23[w->routine_3]( w ) ;
		break ;
	case PL_ROCK :
		tbl41[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl12_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl12_appear1( PLAYER_WORK *w )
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

/* against Ken */
static void vs01_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
	pls12_set( w, 2 ) ;
}

static void vs01_appear1( PLAYER_WORK *w )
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
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pls12_set( w, 1 ) ;
		}
	}
}

/* against Geese */
static void vs16_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void vs16_appear1( PLAYER_WORK *w )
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

/* against Yamazaki: he waits for Yamazaki's step */
static void vs17_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 82 ) ;
}

static void vs17_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 83 ) ;
	}
}

static void vs17_appear2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( em->cg_type == 2 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 84 ) ;
	}
}

static void vs17_appear3( PLAYER_WORK *w )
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

/* against Rock */
static void vs29_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 85 ) ;
}

static void vs29_appear1( PLAYER_WORK *w )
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
void pl12_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl12_nml_p00,
		pl_atck_move,
		pl12_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl12_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sit_p00,
		pl_atck_move,
		pl12_sit_p02,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sit_k00,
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

/* the punches, near or far; the heavy punch near, its own */
static void pl12_nml_p00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 58 ){
			w->routine_3 = 2 ;
			chr_no = 4 ;
		}
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* the heavy punch near: the heavy kick with down forward goes on to the crouching heavy punch */
static void pl12_nml_p02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->hit_flag && w->pl_enemy_flag == 0 && ( w->chain_sw & KEY_PUNCH ) == KEY_HP && ( w->pl_sw_buff.new & KEY_LEVER ) == ( KEY_DOWN | KEY_FORWARD ) ){
		w->pl_stand_flag = 0 ;
		w->atck_status = 1 ;
		w->atck_kind = 0 ;
		w->atck_level = 2 ;
		w->routine_3 = 2 ;
		pl_atck_nml( w, 30 ) ;
	}
}

/* the kicks, near or far */
static void pl12_nml_k00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 52 ) chr_no = 10 ;
		else chr_no = 11 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* crouching; forward and the heavy punch, the standing one's next */
static void pl12_sit_p00( PLAYER_WORK *w )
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
		if( w->atck_lever & KEY_FORWARD ){
			w->pl_stand_flag = 0 ;
			w->routine_3 = 2 ;
			pl_atck_nml( w, 30 ) ;
		}
		else pl_atck_nml( w, 14 ) ;
		break ;
	}
}

static void pl12_sit_p02( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	pl_atck_move( w ) ;
}

static void pl12_sit_k00( PLAYER_WORK *w )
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
void pl12_jatck_set( PLAYER_WORK *w )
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
void pl12_special_ck( PLAYER_WORK *w )
{
	if( cmd_rtackle_ck( w ) ) return ;
	if( cmd_powerg_ck( w ) ) return ;
	if( cmd_bwolf_ck( w ) ) return ;
	if( cmd_pwave_ck( w ) ) return ;
	if( cmd_pdunk_ck( w ) ) return ;
	if( cmd_barn_ck( w ) ) return ;
	if( cmd_cshoot_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc12_ck( w ) ) return ;
}

int cmd_gc12_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Rising Tackle */
static int cmd_rtackle_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( chg_28p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Geyser */
static int cmd_powerg_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_21416p_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Buster Wolf */
static int cmd_bwolf_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_236236k_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Dunk */
static int cmd_pdunk_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Wave, one at a time */
static int cmd_pwave_ck( PLAYER_WORK *w )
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

/* Burn Knuckle */
static int cmd_barn_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Crack Shoot */
static int cmd_cshoot_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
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
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em12_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 1 :
	case 2 :
	case 7 :
		return 1 ;
	default :
		break ;
	case 0 :
		if( w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 5 :
	case 6 :
		if( w->pl_shl_cnt == 0 ) return em_super_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl12_special( PLAYER_WORK *w )
{
	static void ( *pl12_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp0,
		pl12_sp1,
		pl12_sp2,
		pl12_sp3,
		pl12_sp4,
		pl12_sp5,
		pl12_sp6,
		pl12_sp7,
		pl12_sp8,
		pl12_sp9,
	} ;

	pl12_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Power Wave											*/
/*==============================================================*/
static void pl12_sp0( PLAYER_WORK *w )
{
	static void ( *pl12_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp00,
		pl12_sp01,
		pl_suki_move,
	} ;

	pl12_sp0_tbl[w->routine_3]( w ) ;
}

static void pl12_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 2 ) ;
}

static void pl12_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl12_00_set( w, w->atck_level + 6 ) ;
	}
}

/*==============================================================*/
/*			Burn Knuckle										*/
/*==============================================================*/
static void pl12_sp1( PLAYER_WORK *w )
{
	static void ( *pl12_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp10,
		pl12_sp11,
		pl12_sp12,
		pl_suki_move,
	} ;

	pl12_sp1_tbl[w->routine_3]( w ) ;
}

static void pl12_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x5000 ;
		break ;
	case 1 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x7800 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0xa000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 5 ) ;
}

static void pl12_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pls12_set( w, 3 ) ;
	}
}

static void pl12_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 8 ) ;
	}
}

/*==============================================================*/
/*			Rising Tackle										*/
/*==============================================================*/
static void pl12_sp2( PLAYER_WORK *w )
{
	static void ( *pl12_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp20,
		pl12_sp21,
		pl12_sp22,
		pl12_sp23,
		pl_suki_move,
	} ;

	pl12_sp2_tbl[w->routine_3]( w ) ;
}

static void pl12_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x8000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
}

static void pl12_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
	}
}

static void pl12_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 14 ) ;
	}
}

static void pl12_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, 15 ) ;
	}
}

/*==============================================================*/
/*			Crack Shoot											*/
/*==============================================================*/
static void pl12_sp3( PLAYER_WORK *w )
{
	static void ( *pl12_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp30,
		pl12_sp31,
		pl12_sp32,
		pl_suki_move,
	} ;

	pl12_sp3_tbl[w->routine_3]( w ) ;
}

static void pl12_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x60000 ;
		break ;
	case 1 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x80000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x8000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl12_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl12_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, 19 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl12_sp4( PLAYER_WORK *w )
{
	static void ( *pl12_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp40,
		pl_suki_move,
	} ;

	pl12_sp4_tbl[w->routine_3]( w ) ;
}

static void pl12_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 20 ) ;
}

/*==============================================================*/
/*			Power Geyser										*/
/*==============================================================*/
static void pl12_sp5( PLAYER_WORK *w )
{
	static void ( *pl12_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp50,
		pl12_sp51,
		pl12_sp52,
		pl12_sp53,
		pl_suki_move,
	} ;

	pl12_sp5_tbl[w->routine_3]( w ) ;
}

static void pl12_sp50( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;

	w->routine_3 ++ ;
	combo_calc( w ) ;
	lw->geyser_cnt = 0 ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl12_sp51( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 112 ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* a blast at each of cg_type; the first one nearer */
static void pl12_sp53( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl12_00_set( w, w->atck_level ) ;
		if( lw->geyser_cnt == 1 ) ef_bomb_set( w, -16, 0 ) ;
		else ef_bomb_set( w, -80, 0 ) ;
		cam_shake_set( 1 ) ;
		lw->geyser_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

/*==============================================================*/
/*			Buster Wolf											*/
/*==============================================================*/
static void pl12_sp6( PLAYER_WORK *w )
{
	static void ( *pl12_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp60,
		pl12_sp61,
		pl12_sp62,
		pl12_sp63,
		pl12_sp64,
		pl_suki_move,
		pl12_sp66,
		pl12_sp67,
	} ;

	pl12_sp6_tbl[w->routine_3]( w ) ;
}

static void pl12_sp60( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;

	w->routine_3 ++ ;
	combo_calc( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x5000 ;
		break ;
	case 1 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x8000 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0xa000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	rate_x_dir( w ) ;
	lw->wolf_cnt = 0 ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl12_sp61( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 52 ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl12_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pls12_set( w, 5 ) ;
	}
}

/* the dash: on a hit he stops for the blast (step 6), else lands */
static void pl12_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->hit_flag ){
		w->routine_3 = 6 ;
		w->hit_flag = 0 ;
		w->jump_flag = 0 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		rate_x_dir( w ) ;
		land_pos_set( w ) ;
		cam_shake_set( 2 ) ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
	}
}

static void pl12_sp66( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;

	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		cam_shake_set( 1 ) ;
		lw->wolf_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
	}
}

static void pl12_sp67( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		if( w->hit_flag ) em->tobi_cnt = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Power Dunk											*/
/*==============================================================*/
static void pl12_sp7( PLAYER_WORK *w )
{
	static void ( *pl12_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp70,
		pl12_sp71,
		pl12_sp72,
		pl12_sp73,
		pl12_sp74,
		pl_suki_move,
	} ;
	PL12_LOCAL *lw = PL12_LW( w ) ;

	pl12_sp7_tbl[w->routine_3]( w ) ;
}

static void pl12_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 36 ) ;
}

static void pl12_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x4000 ;
			break ;
		case 1 :
			w->rate_y = 0x6c000 ;
			w->rate_gy = -0x4000 ;
			break ;
		case 2 :
			w->rate_y = 0x78000 ;
			w->rate_gy = -0x4000 ;
			break ;
		}
		rate_x_dir( w ) ;
	}
}

static void pl12_sp72( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0x5a000 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_sp73( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0x24000 ){
		w->routine_3 ++ ;
		w->rate_x = 0x50000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_sp74( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 42 ) ;
	}
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pls12_set( w, 4 ) ;
	}
}

/*==============================================================*/
/*			A Power Wave no command here sets					*/
/*==============================================================*/
static void pl12_sp8( PLAYER_WORK *w )
{
	static void ( *pl12_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp80,
		pl12_sp81,
		pl_suki_move,
	} ;

	pl12_sp8_tbl[w->routine_3]( w ) ;
}

static void pl12_sp80( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 2 ;
	else no = 3 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, no ) ;
}

static void pl12_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl12_00_set( w, w->atck_level + 6 ) ;
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl12_sp9( PLAYER_WORK *w )
{
	static void ( *pl12_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp90,
		pl12_sp91,
		pl12_sp92,
		pl12_sp93,
		pl_suki_move,
	} ;

	pl12_sp9_tbl[w->routine_3]( w ) ;
}

static void pl12_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_y = 0x50000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 45 ) ;
}

static void pl12_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl12_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 14 ) ;
	}
}

static void pl12_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, 15 ) ;
	}
}

/****************************************************************/
/*			The throws: forward or back, and in the air			*/
/****************************************************************/
void pl12_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_nage0,
		pl12_nage1,
		pl12_nage2,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl12_jnage0,
		pl12_jnage1,
	} ;

	if( w->nage_status != 2 ) tbl[w->routine_3]( w ) ;
	else jtbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl12_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 0 ) pl_char_set( w, 2, 0 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl12_nage1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		if( w->nage_status == 0 ){
			ef_phit_set( w, -53, 72 ) ;
			catch_out( w, 35 ) ;
		}
		else catch_out( w, 36 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl12_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status ){
			w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
			w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		}
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl12_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

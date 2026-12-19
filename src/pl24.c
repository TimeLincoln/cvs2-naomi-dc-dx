/* Maki (character 36): her win poses, entrances, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl_nml.h"

static void pl24_win0( PLAYER_WORK *w ) ;
static void pl24_win1( PLAYER_WORK *w ) ;
static void pl24_win2( PLAYER_WORK *w ) ;
static void pl24_win3( PLAYER_WORK *w ) ;
static void pl24_win4( PLAYER_WORK *w ) ;
static void pl24_appear0( PLAYER_WORK *w ) ;
static void pl24_appear1( PLAYER_WORK *w ) ;
static void pl24_appear2( PLAYER_WORK *w ) ;
static void vs17_appear0( PLAYER_WORK *w ) ;
static void vs17_appear1( PLAYER_WORK *w ) ;
static void vs28_appear0( PLAYER_WORK *w ) ;
static void vs28_appear1( PLAYER_WORK *w ) ;
static void vs28_appear2( PLAYER_WORK *w ) ;
static void vs28_appear3( PLAYER_WORK *w ) ;
static void pl24_nml_p00( PLAYER_WORK *w ) ;
static void pl24_nml_p01( PLAYER_WORK *w ) ;
static void pl24_nml_p02( PLAYER_WORK *w ) ;
static void pl24_nml_p03( PLAYER_WORK *w ) ;
static void pl24_nml_p04( PLAYER_WORK *w ) ;
static void pl24_nml_p05( PLAYER_WORK *w ) ;
static void pl24_nml_p06( PLAYER_WORK *w ) ;
static void pl24_nml_k00( PLAYER_WORK *w ) ;
static void pl24_nml_k01( PLAYER_WORK *w ) ;
static void pl24_nml_k02( PLAYER_WORK *w ) ;
static void pl24_sit_p00( PLAYER_WORK *w ) ;
static void pl24_sit_p01( PLAYER_WORK *w ) ;
static void pl24_sit_k00( PLAYER_WORK *w ) ;
static void pl24_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sp_ranbu_ck( PLAYER_WORK *w ) ;
static int cmd_sp_kick_ck( PLAYER_WORK *w ) ;
static int cmd_sp_izuna_ck( PLAYER_WORK *w ) ;
static int cmd_hayagake_ck( PLAYER_WORK *w ) ;
static int cmd_tonfa_ck( PLAYER_WORK *w ) ;
static int cmd_izuna_ck( PLAYER_WORK *w ) ;
static int cmd_delta_ck( PLAYER_WORK *w ) ;
static int cmd_delta2_ck( PLAYER_WORK *w ) ;
static int cmd_reppu_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc24_ck( PLAYER_WORK *w ) ;
static void pl24_sp0( PLAYER_WORK *w ) ;
static void pl24_sp1( PLAYER_WORK *w ) ;
static void pl24_sp2( PLAYER_WORK *w ) ;
static void pl24_sp3( PLAYER_WORK *w ) ;
static void pl24_sp4( PLAYER_WORK *w ) ;
static void pl24_sp5( PLAYER_WORK *w ) ;
static void pl24_sp6( PLAYER_WORK *w ) ;
static void pl24_sp7( PLAYER_WORK *w ) ;
static void pl24_sp8( PLAYER_WORK *w ) ;
static void pl24_sp9( PLAYER_WORK *w ) ;
static void pl24_spa( PLAYER_WORK *w ) ;
static void pl24_sp00( PLAYER_WORK *w ) ;
static void pl24_sp01( PLAYER_WORK *w ) ;
static void pl24_sp10( PLAYER_WORK *w ) ;
static void pl24_sp11( PLAYER_WORK *w ) ;
static void pl24_sp12( PLAYER_WORK *w ) ;
static void pl24_sp13( PLAYER_WORK *w ) ;
static void pl24_sp14( PLAYER_WORK *w ) ;
static void pl24_sp15( PLAYER_WORK *w ) ;
static void pl24_sp16( PLAYER_WORK *w ) ;
static void pl24_sp17( PLAYER_WORK *w ) ;
static void pl24_sp18( PLAYER_WORK *w ) ;
static void pl24_sp19( PLAYER_WORK *w ) ;
static void pl24_sp1a( PLAYER_WORK *w ) ;
static void pl24_sp1b( PLAYER_WORK *w ) ;
static void pl24_sp1c( PLAYER_WORK *w ) ;
static void pl24_sp1e( PLAYER_WORK *w ) ;
static void pl24_sp1_set0( PLAYER_WORK *w ) ;
static void pl24_sp1_set1( PLAYER_WORK *w ) ;
static void pl24_sp1_set2( PLAYER_WORK *w ) ;
static void pl24_sp20( PLAYER_WORK *w ) ;
static void pl24_sp21( PLAYER_WORK *w ) ;
static void pl24_sp22( PLAYER_WORK *w ) ;
static void pl24_sp23( PLAYER_WORK *w ) ;
static void pl24_sp24( PLAYER_WORK *w ) ;
static void pl24_sp25( PLAYER_WORK *w ) ;
static void pl24_sp26( PLAYER_WORK *w ) ;
static void pl24_sp27( PLAYER_WORK *w ) ;
static void pl24_sp28( PLAYER_WORK *w ) ;
static void kabe_jmp_set_R( PLAYER_WORK *w ) ;
static void kabe_jmp_set_L( PLAYER_WORK *w ) ;
static void kabe_jmp_set( PLAYER_WORK *w, Sint32 x ) ;
static void pl24_sp30( PLAYER_WORK *w ) ;
static void pl24_sp31( PLAYER_WORK *w ) ;
static void pl24_sp32( PLAYER_WORK *w ) ;
static void pl24_sp33( PLAYER_WORK *w ) ;
static void pl24_sp34( PLAYER_WORK *w ) ;
static void pl24_sp35( PLAYER_WORK *w ) ;
static void pl24_sp36( PLAYER_WORK *w ) ;
static void pl24_sp37( PLAYER_WORK *w ) ;
static void pl24_sp38( PLAYER_WORK *w ) ;
static void pl24_sp40( PLAYER_WORK *w ) ;
static void pl24_sp41( PLAYER_WORK *w ) ;
static void pl24_sp42( PLAYER_WORK *w ) ;
static void pl24_sp43( PLAYER_WORK *w ) ;
static void pl24_sp50( PLAYER_WORK *w ) ;
static void pl24_sp51( PLAYER_WORK *w ) ;
static void pl24_sp52( PLAYER_WORK *w ) ;
static void pl24_sp53( PLAYER_WORK *w ) ;
static void pl24_sp54( PLAYER_WORK *w ) ;
static void pl24_sp60( PLAYER_WORK *w ) ;
static void pl24_sp61( PLAYER_WORK *w ) ;
static void pl24_sp62( PLAYER_WORK *w ) ;
static void pl24_sp63( PLAYER_WORK *w ) ;
static void pl24_sp64( PLAYER_WORK *w ) ;
static void pl24_sp65( PLAYER_WORK *w ) ;
static void pl24_sp66( PLAYER_WORK *w ) ;
static void pl24_sp67( PLAYER_WORK *w ) ;
static void pl24_sp68( PLAYER_WORK *w ) ;
static void pl24_sp69( PLAYER_WORK *w ) ;
static void pl24_sp6a( PLAYER_WORK *w ) ;
static void pl24_sp6b( PLAYER_WORK *w ) ;
static void pl24_sp70( PLAYER_WORK *w ) ;
static void pl24_sp71( PLAYER_WORK *w ) ;
static void pl24_sp72( PLAYER_WORK *w ) ;
static void pl24_sp73( PLAYER_WORK *w ) ;
static void pl24_sp74( PLAYER_WORK *w ) ;
static void pl24_sp75( PLAYER_WORK *w ) ;
static void pl24_sp76( PLAYER_WORK *w ) ;
static void pl24_sp80( PLAYER_WORK *w ) ;
static void pl24_sp81( PLAYER_WORK *w ) ;
static void pl24_sp90( PLAYER_WORK *w ) ;
static void pl24_sp91( PLAYER_WORK *w ) ;
static void pl24_sp92( PLAYER_WORK *w ) ;
static void pl24_sp93( PLAYER_WORK *w ) ;
static void pl24_spa0( PLAYER_WORK *w ) ;
static void pl24_spa1( PLAYER_WORK *w ) ;
static void pl24_spa2( PLAYER_WORK *w ) ;
static void pl24_spa3( PLAYER_WORK *w ) ;
static void pl24_spa4( PLAYER_WORK *w ) ;
static void pl24_spa6( PLAYER_WORK *w ) ;
static void pl24_spa_set0( PLAYER_WORK *w ) ;
static void pl24_spa_set1( PLAYER_WORK *w ) ;
static void pl24_spa_set2( PLAYER_WORK *w ) ;
static void pl24_nage00( PLAYER_WORK *w ) ;
static void pl24_nage01( PLAYER_WORK *w ) ;
static void pl24_nage10( PLAYER_WORK *w ) ;
static void pl24_nage11( PLAYER_WORK *w ) ;
static void pl24_nage12( PLAYER_WORK *w ) ;
static void pl24_nage13( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl24_init( PLAYER_WORK *w )
{
	efct24_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl24_win( PLAYER_WORK *w )
{
	static void ( *pl24_win_tbl[] )( PLAYER_WORK *w ) = {
		pl24_win0,
		pl24_win1,
		pl24_win2,
		pl24_win3,
		pl24_win4,
	} ;

	pl24_win_tbl[w->routine_3]( w ) ;
}

static void pl24_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl24_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl24_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_pause_no + 44 ) ;
}

/* her line, one of two by the pose, and how long she holds it */
static void pl24_win3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_move( w ) ;
	switch( w->win_pause_no ){
	case 0 :
	case 2 :
	case 4 :
		switch( Rnd() & 1 ){
		case 0 :
			pl_speech( w, 3 ) ;
			break ;
		case 1 :
			pl_speech( w, 6 ) ;
			break ;
		}
		w->timer0 = 78 ;
		break ;
	case 1 :
	case 3 :
	case 5 :
		switch( Rnd() & 1 ){
		case 0 :
			pl_speech( w, 4 ) ;
			w->timer0 = 78 ;
			break ;
		case 1 :
			pl_speech( w, 5 ) ;
			w->timer0 = 60 ;
			break ;
		}
		break ;
	}
}

static void pl24_win4( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ){
		score_wait_wait( w ) ;
		return ;
	}
	w->timer0 -- ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance: against Yamazaki, Todoh, and her own	*/
/****************************************************************/
void pl24_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_appear0,
		pl24_appear1,
		pl24_appear2,
	} ;
	static void ( *tbl23[] )( PLAYER_WORK *w ) = {
		vs17_appear0,
		vs17_appear1,
	} ;
	static void ( *tbl40[] )( PLAYER_WORK *w ) = {
		vs28_appear0,
		vs28_appear1,
		vs28_appear2,
		vs28_appear3,
		pl24_appear2,
	} ;

	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_TODOH ) tbl40[w->routine_3]( w ) ;
	else if( em->pl_type == PL_YAMAZAKI ) tbl23[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl24_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl24_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	pl_speech( w, 2 ) ;
	pl_char_move( w ) ;
}

static void pl24_appear2( PLAYER_WORK *w )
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

/* against Yamazaki */
static void vs17_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 82 ) ;
}

static void vs17_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	else {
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

/* against Todoh: she waits for his entrance */
static void vs28_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void vs28_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->routine_3 > 1 && em->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void vs28_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = pl_speech( w, 1 ) ;
	}
}

static void vs28_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl24_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl24_nml_p00,
		pl24_nml_p01,
		pl24_nml_p02,
		pl24_nml_p03,
		pl24_nml_p04,
		pl24_nml_p05,
		pl24_nml_p06,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl24_nml_k00,
		pl24_nml_k01,
		pl24_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sit_p00,
		pl24_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sit_k00,
		pl24_sit_k01,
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

/* the punches, near and far; the light one chains into more */
static void pl24_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->routine_3 = 2 ;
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

static void pl24_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the light punch: a medium punch after it carries on the chain */
static void pl24_nml_p02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type < 0 && pl_rensya( w ) == 1 ){
			w->routine_3 = 0 ;
			w->chain_flag = 0 ;
			return ;
		}
		if( !w->pl_enemy_flag && w->hit_flag && ( w->pl_sw_buff.on & KEY_PUNCH ) == KEY_MP && ( w->pl_sw_buff.new & KEY_LEVER ) == 0 ){
			w->routine_3 ++ ;
			w->hit_flag = 0 ;
			w->atck_level = 1 ;
			w->rate_x = 0x100000 ;
			w->rate_gx = 0 ;
			pl_rate_dir_x( w ) ;
			pl_char_set( w, 3, 31 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the chain's second blow: a heavy punch after it carries on */
static void pl24_nml_p03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->pl_enemy_flag && w->hit_flag && ( w->pl_sw_buff.on & KEY_PUNCH ) == KEY_HP && ( w->pl_sw_buff.new & KEY_LEVER ) == 0 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		w->atck_level = 2 ;
		w->rate_x = 0x100000 ;
		w->rate_gx = 0 ;
		pl_rate_dir_x( w ) ;
		pl_char_set( w, 3, 32 ) ;
	}
}

/* the chain's third blow: a heavy kick goes on to a kick, down and a heavy punch to a throw */
static void pl24_nml_p04( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->pl_enemy_flag && w->hit_flag ){
		if( ( w->pl_sw_buff.on & KEY_KICK ) == KEY_HK && ( w->pl_sw_buff.new & KEY_LEVER ) == 0 ){
			w->routine_3 = 2 ;
			w->hit_flag = 0 ;
			w->atck_kind = 1 ;
			w->rate_x = 0x80000 ;
			w->rate_gx = 0 ;
			if( !w->chr_dir ) w->rate_x = -w->rate_x ;
			pl_rate_add_x( w ) ;
			pl_char_set( w, 3, 33 ) ;
		}
		else if( ( w->pl_sw_buff.on & KEY_PUNCH ) == KEY_HP && ( w->pl_sw_buff.new & KEY_LEVER ) == KEY_DOWN ){
			if( dm_catch_check( w, 40 ) == 1 && w->hit_flag == 1 ){
				w->routine_3 ++ ;
				ok_catch( w ) ;
				pl_catch_sd( w ) ;
				pl_char_set( w, 2, 1 ) ;
				catch_hosei1( w ) ;
			}
			else {
				w->routine_3 = 6 ;
				pl_char_set( w, 0, 56 ) ;
			}
			w->hit_flag = 0 ;
		}
	}
}

static void pl24_nml_p05( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 40 ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl24_nml_p06( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/* the kicks, near and far; the far heavy one steps in */
static void pl24_nml_k00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 42 ) no = 10 ;
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x80000 ;
			w->rate_gx = 0 ;
			if( !w->chr_dir ) w->rate_x = -w->rate_x ;
			no = 11 ;
		}
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl24_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl24_nml_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_rate_add_x( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the crouching punches */
static void pl24_sit_p00( PLAYER_WORK *w )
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

static void pl24_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks */
static void pl24_sit_k00( PLAYER_WORK *w )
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

static void pl24_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air: down with the medium punch	*/
/*			is her elbow drop									*/
/****************************************************************/
void pl24_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( !w->dir ){
		if( !w->atck_kind ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 18 ) ;
				break ;
			case 1 :
				if( w->atck_lever & KEY_DOWN ) pl_atck_nml( w, 30 ) ;
				else pl_atck_nml( w, 19 ) ;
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
				if( w->atck_lever & KEY_DOWN ){
					w->rate_x /= 2 ;
					pl_atck_nml( w, 30 ) ;
				}
				else pl_atck_nml( w, 25 ) ;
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
void pl24_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_izuna_ck( w ) ) return ;
	if( cmd_sp_ranbu_ck( w ) ) return ;
	if( cmd_sp_kick_ck( w ) ) return ;
	if( cmd_hayagake_ck( w ) ) return ;
	if( cmd_tonfa_ck( w ) ) return ;
	if( cmd_delta2_ck( w ) ) return ;
	if( cmd_izuna_ck( w ) ) return ;
	if( cmd_delta_ck( w ) ) return ;
	if( cmd_reppu_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc24_ck( w ) ) return ;
}

/* the Ajisai */
static int cmd_sp_ranbu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo by kicks */
static int cmd_sp_kick_ck( PLAYER_WORK *w )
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

/* the Rakuyo, on the ground or in the air */
static int cmd_sp_izuna_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( round2_p_check( w, cw ) == 1 ){
		if( w->jump_flag == 1 ){
			if( super_ck( w ) == 1 && super_ok_ck2( w ) == 1 ){
				pl_super_set( w ) ;
				w->pl_sp_kind = 6 ;
			}
			else return 0 ;
		}
		else if( super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 6 ;
			w->chr_dir = w->pl_chr_dir ;
		}
		else return 0 ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hayagake: also out of the run back */
static int cmd_hayagake_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236k_check( w, cw ) == 1 ){
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 == 1 && w->pl_sp_kind == 10 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->pl_atck_flag = 1 ;
			w->dir = 1 ;
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			w->dir = 0 ;
		}
		else return 0 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Genkou */
static int cmd_tonfa_ck( PLAYER_WORK *w )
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

/* the throw in the air */
static int cmd_izuna_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_41236p_check( w, cw ) == 1 && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the run back: also out of the Hayagake, and by a wall in the air the kick off it */
static int cmd_delta_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_214k_check( w, cw ) == 1 ){
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 == 1 && w->pl_sp_kind == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 10 ;
			w->pl_atck_flag = 0 ;
			w->dir = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
		if( w->kabe_flag && pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->pl_atck_flag = 1 ;
			w->atck_kind = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 10 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 0 ;
			w->dir = 0 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* off a wall in the air, by a punch */
static int cmd_delta2_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( cmd_214p_check( w, cw ) == 1 && w->kabe_flag && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->pl_atck_flag = 1 ;
		w->atck_kind = 0 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* both kicks: paid for with her vitality */
static int cmd_reppu_ck( PLAYER_WORK *w )
{
	if( cmd_KKK_check( w ) == 1 && w->damage_new > 0 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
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

int cmd_gc24_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em24_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
		w->dir = 0 ;
	case 8 :
		w->pl_atck_flag = 0 ;
		return 1 ;
	case 0 :
		return 1 ;
	case 4 :
		if( w->damage_new > 0 ) return 1 ;
		break ;
	case 3 :
		if( !w->jump_flag ) break ;
		if( w->kabe_flag ){
			w->atck_kind = 1 ;
			return 1 ;
		}
		break ;
	case 11 :
		if( w->jump_flag && w->kabe_flag ){
			w->atck_kind = 0 ;
			return 1 ;
		}
		break ;
	case 2 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 6 :
		if( w->jump_flag == 0 ) break ;
		return em_super_ck( w ) ;
	case 5 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl24_special( PLAYER_WORK *w )
{
	static void ( *pl24_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp0,
		pl24_sp1,
		pl24_sp2,
		pl24_sp3,
		pl24_sp4,
		pl24_sp5,
		pl24_sp6,
		pl24_sp7,
		pl24_sp8,
		pl24_sp9,
		pl24_spa,
	} ;

	pl24_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Genkou												*/
/*==============================================================*/
static void pl24_sp0( PLAYER_WORK *w )
{
	static void ( *pl24_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp00,
		pl24_sp01,
		pl_suki_move,
	} ;

	pl24_sp0_tbl[w->routine_3]( w ) ;
}

static void pl24_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x4000 ;
		break ;
	case 1 :
		w->rate_x = 0x60000 ;
		w->rate_gx = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
		break ;
	}
	w->timer0 = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 5 ) ;
}

static void pl24_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type ){
		pl_rate_dir_x( w ) ;
		if( w->timer0 == 0 ){
			w->timer0 ++ ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
	}
}

/*==============================================================*/
/*			Hayagake: the run, and its kicks					*/
/*==============================================================*/
static void pl24_sp1( PLAYER_WORK *w )
{
	static void ( *pl24_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp10,
		pl24_sp11,
		pl24_sp12,
		pl24_sp13,
		pl24_sp14,
		pl24_sp15,
		pl24_sp16,
		pl24_sp17,
		pl24_sp18,
		pl24_sp19,
		pl24_sp1a,
		pl24_sp1b,
		pl24_sp1c,
		pl_suki_move,
		pl24_sp1e,
	} ;

	pl24_sp1_tbl[w->routine_3]( w ) ;
}

static void pl24_sp10( PLAYER_WORK *w )
{
	if( w->dir ){
		w->routine_3 = 14 ;
		w->rate_gx = 0x8000 ;
		if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 2, 62 ) ;
		return ;
	}
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->timer0 = 60 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = 0 ;
	if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	pl_char_set( w, 2, 11 ) ;
	pl_fstep_sd( w ) ;
}

/* running: a kick picks one of three; the computer picks by its distance */
static void pl24_sp11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_enemy_flag == 0 ){
		if( w->pl_sw_buff.on & KEY_LK ){
			pl24_sp1_set0( w ) ;
			return ;
		}
		if( w->pl_sw_buff.on & KEY_MK ){
			pl24_sp1_set1( w ) ;
			return ;
		}
		if( w->pl_sw_buff.on & KEY_HK ){
			pl24_sp1_set2( w ) ;
			return ;
		}
	}
	else {
		switch( w->em_r_buff2 & 15 ){
		case 0 :
		case 1 :
			if( w->em_target_dist < 48 ){
				pl24_sp1_set0( w ) ;
				return ;
			}
			break ;
		case 2 :
			if( w->em_target_dist < 112 ){
				pl24_sp1_set1( w ) ;
				return ;
			}
			break ;
		case 3 :
			if( w->em_target_dist < 96 ){
				pl24_sp1_set2( w ) ;
				return ;
			}
			break ;
		case 4 :
		case 5 :
		case 6 :
			if( w->em_target_dist < 64 ){
				w->pl_sp_kind = 10 ;
				w->pl_atck_flag = 0 ;
				w->dir = 1 ;
				w->routine_3 = 0 ;
				w->em_r_buff2 -= 3 ;
				return ;
			}
			break ;
		}
	}
	if( w->pl_enemy_flag == 0 ){
		if( -- w->timer0 == 0 ) pl24_sp1_set0( w ) ;
		else {
			pl_rate_add_x( w ) ;
			pl_char_move( w ) ;
		}
	}
	else {
		if( -- w->timer0 == 0 || ( w->chr_dir == em->chr_dir && w->em_target_dist >= 128 ) ) pl24_sp1_set0( w ) ;
		else {
			pl_rate_add_x( w ) ;
			pl_char_move( w ) ;
		}
	}
}

static void pl24_sp12( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the slide: it throws what it meets */
static void pl24_sp13( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->hit_flag == 1 ){
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 19 ) ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		catch_hosei1( w ) ;
	}
	else {
		if( w->cg_type ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the hop: it throws what it meets */
static void pl24_sp14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 13 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 15 ) ;
	}
	if( w->hit_flag == 1 ){
		w->routine_3 = 9 ;
		pl_char_set( w, 2, 16 ) ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		catch_hosei1( w ) ;
	}
}

/* the slide's throw */
static void pl24_sp15( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		catch_hosei0( w ) ;
	}
	else catch_hosei1( w ) ;
}

static void pl24_sp16( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 20 ) ;
		ef_gr_set( w, 0, 0 ) ;
		ef_sp_gr_hit_set( w, -28, 0 ) ;
		pl_down3_sd( w ) ;
		pl_kick2_sd( em ) ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp17( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 42 ) ;
	}
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp18( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 13 ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 21 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the hop's throw */
static void pl24_sp19( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		catch_hosei0( w ) ;
	}
	else catch_hosei1( w ) ;
}

static void pl24_sp1a( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 17 ) ;
		catch_hosei0( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		ef_sp_gr_hit_set( w, -46, 0 ) ;
		pl_down3_sd( w ) ;
		pl_kick2_sd( em ) ;
		catch_dm_calc( w, 41 ) ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp1b( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 83 ) ;
	}
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp1c( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 18 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* out of the run back: the turn into the run */
static void pl24_sp1e( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 = 1 ;
		super_add( w, 4 ) ;
		w->timer0 = 60 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_fstep_sd( w ) ;
	}
}

/* the light kick: a stop with a low kick */
static void pl24_sp1_set0( PLAYER_WORK *w )
{
	w->routine_3 = 2 ;
	w->rate_gx = -0x8000 ;
	if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
	pl_char_set( w, 2, 12 ) ;
	pl_rune_sd( w ) ;
}

/* the medium kick: the slide */
static void pl24_sp1_set1( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->sit_grd_req = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x4000 ;
	if( !w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 13 ) ;
}

/* the heavy kick: the hop */
static void pl24_sp1_set2( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	w->jump_flag = 1 ;
	w->rate_x = 0x40000 ;
	w->rate_gx = -0x1000 ;
	w->rate_y = 0x78000 ;
	w->rate_gy = -0x8000 ;
	if( !w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 14 ) ;
}

/*==============================================================*/
/*			The throw in the air								*/
/*==============================================================*/
static void pl24_sp2( PLAYER_WORK *w )
{
	static void ( *pl24_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp20,
		pl24_sp21,
		pl24_sp22,
		pl24_sp23,
		pl24_sp24,
		pl24_sp25,
		pl24_sp26,
		pl24_sp27,
		pl24_sp28,
		pl_suki_move,
	} ;

	pl24_sp2_tbl[w->routine_3]( w ) ;
}

static void pl24_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 4 ) ;
}

/* her reach, by the strength, at each try */
static void pl24_sp21( PLAYER_WORK *w )
{
	Sint16 dx ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			dx = 4 ;
			break ;
		case 1 :
			dx = 8 ;
			break ;
		case 2 :
			dx = 12 ;
			break ;
		}
		if( w->chr_dir ) w->xyz.x.w.h += dx ;
		else w->xyz.x.w.h -= dx ;
		if( jp_catch_check( w, w->atck_level + 77 ) == 1 ){
			w->routine_3 ++ ;
			super_add( w, 4 ) ;
			pl_char_set( w, 2, 22 ) ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			catch_hosei0( w ) ;
		}
	}
}

/* away to the screen's side behind her */
static void pl24_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->scr_stop_req = 1 ;
		if( !w->chr_dir ) kabe_jmp_set_L( w ) ;
		else kabe_jmp_set_R( w ) ;
		CpSnd_pl_vo_Req( w, 8 ) ;
		CpSnd_cm_vo_Req( w, 84 ) ;
	}
	catch_hosei0( w ) ;
}

/* off the screen's side */
static void pl24_sp23( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type == 0 ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->kabe_flag == w->chr_dir + 1 || em->kabe_flag == w->chr_dir + 1 ){
		w->routine_3 ++ ;
		catch_dm_calc( w, w->atck_level + 71 ) ;
		ef_sp_wall_hit_set( w, -32, 62 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		pl_kick2_sd( em ) ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp24( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x8000 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_trijump_sd( w ) ;
		CpSnd_pl_vo_Req( w, 25 ) ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp25( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->scr_stop_req = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 23 ) ;
		catch_dm_calc( w, w->atck_level + 77 ) ;
		ef_sp_gr_hit_set( w, -24, 0 ) ;
		pl_down3_sd( w ) ;
		pl_kick2_sd( em ) ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp26( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = -1 ;
		catch_out( w, 45 ) ;
	}
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp27( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 24 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl24_sp28( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/* her leap to the screen's right or left side */
static void kabe_jmp_set_R( PLAYER_WORK *w )
{
	Sint32 x = scroll_work.center_x.l + 0x3400000 ;

	kabe_jmp_set( w, x ) ;
}

static void kabe_jmp_set_L( PLAYER_WORK *w )
{
	Sint32 x = scroll_work.center_x.l + 0x1c00000 ;

	kabe_jmp_set( w, x ) ;
}

static void kabe_jmp_set( PLAYER_WORK *w, Sint32 x )
{
	x -= w->xyz.x.l + 0x2800000 ;
	w->rate_x = x / 256 * 12 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x30000 ;
	w->rate_gy = -0x2000 ;
}

/*==============================================================*/
/*			Off a wall											*/
/*==============================================================*/
static void pl24_sp3( PLAYER_WORK *w )
{
	static void ( *pl24_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp30,
		pl24_sp31,
		pl24_sp32,
		pl24_sp33,
		pl24_sp34,
		pl24_sp35,
		pl24_sp36,
		pl24_sp37,
		pl24_sp38,
		pl_suki_move,
	} ;

	pl24_sp3_tbl[w->routine_3]( w ) ;
}

/* away from the wall: a punch, a kick, and the light ones */
static void pl24_sp30( PLAYER_WORK *w )
{
	if( w->kabe_flag != 1 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	if( w->atck_kind ){
		switch( w->atck_level ){
		case 0 :
			w->routine_3 ++ ;
			pl_char_set( w, 2, 29 ) ;
			break ;
		case 1 :
			w->routine_3 = 4 ;
			super_add( w, 4 ) ;
			pl_char_set( w, 2, 25 ) ;
			break ;
		case 2 :
			w->routine_3 = 4 ;
			super_add( w, 4 ) ;
			pl_char_set( w, 2, 25 ) ;
			break ;
		}
	}
	else {
		switch( w->atck_level ){
		case 0 :
			w->routine_3 ++ ;
			pl_char_set( w, 2, 29 ) ;
			break ;
		case 1 :
			w->routine_3 = 6 ;
			super_add( w, 4 ) ;
			pl_char_set( w, 2, 27 ) ;
			break ;
		case 2 :
			w->routine_3 = 6 ;
			super_add( w, 4 ) ;
			pl_char_set( w, 2, 27 ) ;
			break ;
		}
	}
}

/* the light one: a jump off the wall */
static void pl24_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
	}
	if( !w->atck_kind && w->cg_prm ){
		w->jump_flag = 1 ;
		w->sjump_flag = 0 ;
		pl_jump_set( w ) ;
		w->dir = 1 ;
		w->routine_3 = 1 ;
		w->rate_x = -0x78000 ;
		w->rate_y = w->jp_rate_ptr->way[1].rate_y >> 1 ;
		w->rate_gx = w->jp_rate_ptr->way[1].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[1].rate_gy ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 0, 19 ) ;
		pl_trijump_sd( w ) ;
	}
}

static void pl24_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 30 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl24_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the kick off the wall */
static void pl24_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 1 ){
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x20000 ;
			w->rate_gy = -0x8000 ;
		}
		else {
			w->rate_x = 0x80000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x10000 ;
			w->rate_gy = -0x8000 ;
		}
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

static void pl24_sp35( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 26 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the punch off the wall: a dive, that throws who it meets on the ground */
static void pl24_sp36( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 1 ){
			w->rate_x = 0x40000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = -0x6000 ;
		}
		else {
			w->rate_x = 0x80000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = -0x6000 ;
		}
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

static void pl24_sp37( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->rate_x = 0x60000 ;
		w->rate_gx = -0x6000 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, 28 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else if( w->cg_prm && jp_catch_check3( w, 47 ) == 1 ){
		w->pl_sp_kind = 1 ;
		w->routine_3 = 9 ;
		pl_char_set( w, 2, 16 ) ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CpSnd_pl_vo_Req( w, 38 ) ;
		catch_hosei1( w ) ;
	}
}

static void pl24_sp38( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Both kicks											*/
/*==============================================================*/
static void pl24_sp4( PLAYER_WORK *w )
{
	static void ( *pl24_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp40,
		pl24_sp41,
		pl24_sp42,
		pl24_sp43,
		pl_suki_move,
	} ;

	pl24_sp4_tbl[w->routine_3]( w ) ;
}

static void pl24_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 3 ;
	w->type0 = 1 ;
	w->hit_flag = 0 ;
#ifdef CVS2_REV2
	if( Sys->life_type[w->pl_id] != 3 ){
		w->damage_new -= 600 ;
		if( w->damage_new < 0 ) w->damage_new = 0 ;
	}
#else
	w->damage_new -= 600 ;
	if( w->damage_new < 0 ) w->damage_new = 0 ;
#endif
	pl_char_set( w, 2, 8 ) ;
}

static void pl24_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 9 ) ;
		}
		if( w->type0 == 1 ){
			w->type0 = 0 ;
			pls24_set( w, 1 ) ;
		}
	}
}

static void pl24_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		w->jump_flag = 1 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

static void pl24_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 10 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			Ajisai												*/
/*==============================================================*/
static void pl24_sp5( PLAYER_WORK *w )
{
	static void ( *pl24_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp50,
		pl24_sp51,
		pl24_sp52,
		pl24_sp53,
		pl24_sp54,
		pl_suki_move,
	} ;

	pl24_sp5_tbl[w->routine_3]( w ) ;
}

static void pl24_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 49 ) ;
}

static void pl24_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 32, 80 ) ;
	}
	pl_char_move( w ) ;
}

static void pl24_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->rate_gx = 0 ;
		w->rate_x = 0x100000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		super_time_set( w ) ;
	}
}

/* the blows, then the rise by the level */
static void pl24_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pl_rate_add_x( w ) ;
	}
	if( w->cg_type != 2 ) return ;
	w->cg_type = 0 ;
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x6000 ;
		break ;
	}
	w->jump_flag = 1 ;
}

static void pl24_sp54( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 52 ) ;
	}
}

/*==============================================================*/
/*			Rakuyo												*/
/*==============================================================*/
static void pl24_sp6( PLAYER_WORK *w )
{
	static void ( *pl24_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp60,
		pl24_sp61,
		pl24_sp62,
		pl24_sp63,
		pl24_sp64,
		pl24_sp65,
		pl24_sp66,
		pl24_sp67,
		pl24_sp68,
		pl24_sp69,
		pl24_sp6a,
		pl24_sp6b,
		pl_suki_move,
	} ;

	pl24_sp6_tbl[w->routine_3]( w ) ;
}

static void pl24_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 1 ;
	w->type0 = 0 ;
	combo_calc( w ) ;
	if( !w->jump_flag ){
		w->utimer = 0 ;
		pl_char_set( w, 2, 3 ) ;
	}
	else {
		w->utimer = 1 ;
		pl_char_set( w, 2, 38 ) ;
	}
}

static void pl24_sp61( PLAYER_WORK *w )
{
	Sint16 x, y ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->jump_flag == 0 ){
			y = 48 ;
			x = 32 ;
		}
		else {
			pl_rate_clr( w ) ;
			w->rate_gy = -0x6000 ;
			y = 64 ;
			x = 30 ;
		}
		pl_spcom_ef( w, x, y ) ;
	}
	pl_char_move( w ) ;
}

static void pl24_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the grab, on the ground or in the air, its reach by the strength */
static void pl24_sp63( PLAYER_WORK *w )
{
	Sint16 dx ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 && !w->jump_flag ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->jump_flag && w->cg_type ){
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->jump_flag = 0 ;
			pl_land_sd( w ) ;
			land_pos_set( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_to_normal( w ) ;
			return ;
		}
	}
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( w->jump_flag == 0 ){
			if( catch_check( w, w->atck_level + 74 ) == 1 ){
				w->routine_3 ++ ;
				ok_catch( w ) ;
				pl_char_set( w, 2, 31 ) ;
				pl_catch_sd( w ) ;
				catch_hosei1( w ) ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				dx = 4 ;
				break ;
			case 1 :
				dx = 8 ;
				break ;
			case 2 :
				dx = 12 ;
				break ;
			}
			if( w->chr_dir ) w->xyz.x.w.h += dx ;
			else w->xyz.x.w.h -= dx ;
			if( jp_catch_check( w, w->atck_level + 48 ) == 1 ){
				w->routine_3 ++ ;
				ok_catch( w ) ;
				pl_char_set( w, 2, 39 ) ;
				pl_catch_sd( w ) ;
				catch_hosei0( w ) ;
			}
		}
	}
}

/* up and away to a side of the screen */
static void pl24_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->scr_stop_req = 1 ;
		if( w->timer1 ){
			if( w->chr_dir == 0 ){
				w->dir = 1 ;
				kabe_jmp_set_L( w ) ;
			}
			else {
				w->dir = 2 ;
				kabe_jmp_set_R( w ) ;
			}
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x6000 ;
		}
		else {
			w->rate_x = 0xc0000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x40000 ;
			w->rate_gy = -0x4000 ;
			w->dir = 2 ;
			if( w->chr_dir == 0 ){
				w->dir = 1 ;
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			CpSnd_pl_vo_Req( w, 35 ) ;
			CpSnd_cm_vo_Req( w, 84 ) ;
		}
	}
	if( w->cg_prm == 0 ) catch_hosei0( w ) ;
	else catch_hosei1( w ) ;
}

/* against the screen's side */
static void pl24_sp65( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->kabe_flag == w->dir || em->kabe_flag == w->dir ){
		w->routine_3 ++ ;
		catch_dm_calc( w, w->atck_level + 80 ) ;
		ef_sp_wall_hit_set( w, -32, 62 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		pl_kick2_sd( em ) ;
		pl_char_set( w, 2, 32 ) ;
	}
	catch_hosei0( w ) ;
}

/* across to the other side */
static void pl24_sp66( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0xc0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x4000 ;
		w->dir = 2 ;
		if( w->chr_dir ){
			w->dir = 1 ;
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		if( w->atck_level == 2 && w->timer1 == 0 ) CpSnd_pl_vo_Req( w, 36 ) ;
		else CpSnd_pl_vo_Req( w, 34 ) ;
		CpSnd_cm_vo_Req( w, 84 ) ;
	}
	catch_hosei0( w ) ;
}

/* against the other side: the level 3 goes back across once more */
static void pl24_sp67( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->kabe_flag == w->dir || em->kabe_flag == w->dir ){
		w->chr_dir ^= 1 ;
		ef_sp_wall_hit_set( w, -32, 62 ) ;
		w->chr_dir ^= 1 ;
		catch_dm_calc( w, w->atck_level + 80 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		pl_kick2_sd( em ) ;
		switch( w->atck_level ){
		case 0 :
			w->routine_3 ++ ;
			pl_char_set( w, 2, 33 ) ;
			break ;
		case 1 :
			w->routine_3 ++ ;
			pl_char_set( w, 2, 36 ) ;
			break ;
		case 2 :
			if( w->timer1 ){
				w->routine_3 = 4 ;
				w->timer1 -- ;
				pl_char_set( w, 2, 37 ) ;
			}
			else {
				w->routine_3 ++ ;
				pl_char_set( w, 2, 36 ) ;
			}
			break ;
		}
	}
	catch_hosei0( w ) ;
}

/* up high */
static void pl24_sp68( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x60000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = 0 ;
		w->timer0 = 24 ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		CpSnd_cm_vo_Req( w, 84 ) ;
	}
	catch_hosei0( w ) ;
}

/* and down */
static void pl24_sp69( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( -- w->timer0 == 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = -0x10000 ;
		w->rate_gy = -0x8000 ;
		w->scr_stop_req = 0 ;
		switch( w->atck_level ){
		case 0 :
			CpSnd_pl_vo_Req( w, 37 ) ;
			break ;
		case 1 :
			CpSnd_pl_vo_Req( w, 37 ) ;
			w->type0 = 1 ;
			break ;
		case 2 :
			CpSnd_pl_vo_Req( w, 39 ) ;
			w->type0 = 1 ;
			break ;
		}
	}
	if( w->rate_y < 0 && w->type0 == 1 && w->xyz.y.w.h < 96 ){
		pls24_set( w, 0 ) ;
		w->type0 = 0 ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 34 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		ef_sp_gr_hit_set( w, -28, 0 ) ;
		pl_kick2_sd( em ) ;
	}
	catch_hosei0( w ) ;
}

static void pl24_sp6a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( w->utimer == 0 ) catch_out( w, w->atck_level + 74 ) ;
		else catch_out( w, w->atck_level + 48 ) ;
	}
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	catch_hosei0( w ) ;
}

static void pl24_sp6b( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 35 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			The super combo by kicks							*/
/*==============================================================*/
static void pl24_sp7( PLAYER_WORK *w )
{
	static void ( *pl24_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp70,
		pl24_sp71,
		pl24_sp72,
		pl24_sp73,
		pl24_sp74,
		pl24_sp75,
		pl24_sp76,
		pl_suki_move,
	} ;

	pl24_sp7_tbl[w->routine_3]( w ) ;
}

static void pl24_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 40 ) ;
}

static void pl24_sp71( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 10, 53 ) ;
	}
	pl_char_move( w ) ;
}

static void pl24_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl24_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 60 ;
		w->rate_x = 0x60000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
}

/* the dash: a kick on it goes on to the kicks */
static void pl24_sp74( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		w->rate_gx = -0x4000 ;
		if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 2, 65 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_rate_add_x( w ) ;
		if( w->pl_sw_buff.on & KEY_KICK ){
			w->routine_3 ++ ;
			w->timer0 = 24 ;
			w->rate_x = 0x80000 ;
			if( !w->chr_dir ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, w->atck_level + 43 ) ;
		}
	}
}

static void pl24_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_rate_add_x( w ) ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			w->rate_gx = -0x4000 ;
			if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
			pl_char_set( w, 2, w->atck_level + 46 ) ;
		}
	}
}

static void pl24_sp76( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( w->cg_type ) pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl24_sp8( PLAYER_WORK *w )
{
	static void ( *pl24_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp80,
		pl24_sp81,
		pl_suki_move,
	} ;

	pl24_sp8_tbl[w->routine_3]( w ) ;
}

static void pl24_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	CpSnd_pl_vo_Req( w, 17 ) ;
	w->timer0 = 84 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl24_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 <= 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 58 ) ;
		}
	}
	else w->timer0 -- ;
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl24_sp9( PLAYER_WORK *w )
{
	static void ( *pl24_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp90,
		pl24_sp91,
		pl24_sp92,
		pl24_sp93,
		pl_suki_move,
	} ;

	pl24_sp9_tbl[w->routine_3]( w ) ;
}

static void pl24_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 3 ;
	w->type0 = 1 ;
	pl_char_set( w, 2, 55 ) ;
}

static void pl24_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 56 ) ;
		}
		if( w->type0 == 1 ){
			pls24_set( w, 1 ) ;
			w->type0 = 0 ;
		}
	}
}

static void pl24_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		w->jump_flag = 1 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

static void pl24_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 57 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			The run back, and its kicks							*/
/*==============================================================*/
static void pl24_spa( PLAYER_WORK *w )
{
	static void ( *pl24_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl24_spa0,
		pl24_spa1,
		pl24_spa2,
		pl24_spa3,
		pl24_spa4,
		pl_suki_move,
		pl24_spa6,
	} ;

	pl24_spa_tbl[w->routine_3]( w ) ;
}

static void pl24_spa0( PLAYER_WORK *w )
{
	if( w->dir ){
		w->routine_3 = 6 ;
		w->rate_gx = -0x8000 ;
		if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
	}
	else {
		w->routine_3 ++ ;
		w->timer0 = 60 ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
	pl_char_set( w, 2, 61 ) ;
}

/* running back: a kick picks one of three */
static void pl24_spa1( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 ){
		if( w->pl_sw_buff.on & KEY_LK ){
			pl24_spa_set0( w ) ;
			return ;
		}
		if( w->pl_sw_buff.on & KEY_MK ){
			pl24_spa_set1( w ) ;
			return ;
		}
		if( w->pl_sw_buff.on & KEY_HK ){
			pl24_spa_set2( w ) ;
			return ;
		}
	}
	else {
		switch( w->em_r_buff2 & 15 ){
		case 0 :
			if( w->timer0 < 20 ){
				pl24_spa_set0( w ) ;
				return ;
			}
			break ;
		case 1 :
			if( w->timer0 < 20 ){
				pl24_spa_set1( w ) ;
				return ;
			}
			break ;
		case 2 :
			if( w->timer0 < 20 ){
				pl24_spa_set2( w ) ;
				return ;
			}
			break ;
		}
	}
	if( -- w->timer0 == 0 ) pl24_spa_set0( w ) ;
	else {
		pl_char_move( w ) ;
		if( !w->cg_type ) pl_rate_add_x( w ) ;
	}
}

static void pl24_spa2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the medium kick: up and forward */
static void pl24_spa3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->sjump_flag = 1 ;
		w->jump_flag = 1 ;
		pl_jump_set( w ) ;
		w->dir = 1 ;
		pl_jump_rate( w ) ;
	}
	else {
		if( w->cg_type ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the heavy kick: up and back */
static void pl24_spa4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->sjump_flag = 1 ;
		w->jump_flag = 1 ;
		pl_jump_set( w ) ;
		w->dir = -1 ;
		pl_jump_rate( w ) ;
	}
	else {
		if( w->cg_type ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* out of the Hayagake: the turn into the run back */
static void pl24_spa6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 = 1 ;
		w->timer0 = 60 ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_fstep_sd( w ) ;
	}
}

static void pl24_spa_set0( PLAYER_WORK *w )
{
	w->routine_3 = 2 ;
	w->rate_gx = 0x8000 ;
	if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
	pl_char_set( w, 2, 60 ) ;
	pl_rune_sd( w ) ;
}

static void pl24_spa_set1( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->rate_gx = 0x8000 ;
	if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
	pl_char_set( w, 2, 63 ) ;
	pl_rune_sd( w ) ;
}

static void pl24_spa_set2( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	w->rate_gx = 0x8000 ;
	if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
	pl_char_set( w, 2, 64 ) ;
	pl_rune_sd( w ) ;
}

/****************************************************************/
/*			The throws: a toss, and a hold with knees			*/
/****************************************************************/
void pl24_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl24_nage00,
		pl24_nage01,
		pl_suki_move,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl24_nage10,
		pl24_nage11,
		pl24_nage12,
		pl24_nage13,
	} ;

	if( !w->nage_status ) t_tbl[w->routine_3]( w ) ;
	else h_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl24_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 2 ) ;
}

static void pl24_nage01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 39 ) ;
		em->catch_out_flag = 0 ;
	}
	else pl_char_move( w ) ;
}

static void pl24_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 2, 53 ) ;
	pl24_nage11( w ) ;
}

/* the knees, sped by the buttons, until the hold ends or is broken */
static void pl24_nage11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, -56, 68 ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			catch_dm_calc3( w, 69 ) ;
		}
		else catch_dm_calc3( w, 70 ) ;
		if( em->damage_new <= 0 ){
			w->routine_3 ++ ;
			pl24_nage12( w ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 != 0 && pl_nige_check( w, em ) == 1 ){
		w->routine_3 ++ ;
		pl24_nage12( w ) ;
	}
}

static void pl24_nage12( PLAYER_WORK *w )
{
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 54 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl24_nage13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		catch_out( w, 68 ) ;
		ef_phit_set( w, -72, 80 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

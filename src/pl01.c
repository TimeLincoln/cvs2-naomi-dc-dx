/* Ken (character 01): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"

static void pl01_win0( PLAYER_WORK *w ) ;
static void pl01_win1( PLAYER_WORK *w ) ;
static void pl01_win2( PLAYER_WORK *w ) ;
static void pl01_win3( PLAYER_WORK *w ) ;
static void pl01_appear0( PLAYER_WORK *w ) ;
static void pl01_appear1( PLAYER_WORK *w ) ;
static void pl01_appear2( PLAYER_WORK *w ) ;
static void vs00_appear0( PLAYER_WORK *w ) ;
static void vs00_appear1( PLAYER_WORK *w ) ;
static void vs00_appear2( PLAYER_WORK *w ) ;
static void vs00_appear3( PLAYER_WORK *w ) ;
static void vs00_appear4( PLAYER_WORK *w ) ;
static void vs12_appear0( PLAYER_WORK *w ) ;
static void vs12_appear1( PLAYER_WORK *w ) ;
static void pl01_nml_p00( PLAYER_WORK *w ) ;
static void pl01_nml_k00( PLAYER_WORK *w ) ;
static void pl01_sit_p00( PLAYER_WORK *w ) ;
static void pl01_sit_k00( PLAYER_WORK *w ) ;
static int cmd_sippu_ck( PLAYER_WORK *w ) ;
static int cmd_sinryu_ck( PLAYER_WORK *w ) ;
static int cmd_reppa_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_abise_ck( PLAYER_WORK *w ) ;
static int cmd_soto_ck( PLAYER_WORK *w ) ;
static int cmd_zenten_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc01_ck( PLAYER_WORK *w ) ;
static void pl01_sp0( PLAYER_WORK *w ) ;
static void pl01_sp00( PLAYER_WORK *w ) ;
static void pl01_sp01( PLAYER_WORK *w ) ;
static void pl01_sp02( PLAYER_WORK *w ) ;
static void pl01_sp03( PLAYER_WORK *w ) ;
static void pl01_sp1( PLAYER_WORK *w ) ;
static void pl01_sp10( PLAYER_WORK *w ) ;
static void pl01_sp11( PLAYER_WORK *w ) ;
static void pl01_sp2( PLAYER_WORK *w ) ;
static void pl01_sp20( PLAYER_WORK *w ) ;
static void pl01_sp21( PLAYER_WORK *w ) ;
static void pl01_sp22( PLAYER_WORK *w ) ;
static void pl01_sp23( PLAYER_WORK *w ) ;
static void pl01_sp3( PLAYER_WORK *w ) ;
static void pl01_sp30( PLAYER_WORK *w ) ;
static void pl01_sp31( PLAYER_WORK *w ) ;
static void pl01_sp32( PLAYER_WORK *w ) ;
static void pl01_sp33( PLAYER_WORK *w ) ;
static void pl01_sp34( PLAYER_WORK *w ) ;
static void pl01_sp3_e( PLAYER_WORK *w ) ;
static void pl01_sp4( PLAYER_WORK *w ) ;
static void pl01_sp40( PLAYER_WORK *w ) ;
static void pl01_sp41( PLAYER_WORK *w ) ;
static void pl01_sp42( PLAYER_WORK *w ) ;
static void pl01_sp42_1( PLAYER_WORK *w ) ;
static void pl01_sp43( PLAYER_WORK *w ) ;
static void pl01_sp44( PLAYER_WORK *w ) ;
static void pl01_sp45( PLAYER_WORK *w ) ;
static void pl01_sp5( PLAYER_WORK *w ) ;
static void pl01_sp50( PLAYER_WORK *w ) ;
static void pl01_sp51( PLAYER_WORK *w ) ;
static void pl01_sp52( PLAYER_WORK *w ) ;
static void pl01_sp53( PLAYER_WORK *w ) ;
static void pl01_sp54( PLAYER_WORK *w ) ;
static void pl01_sp55( PLAYER_WORK *w ) ;
static void pl01_sp6( PLAYER_WORK *w ) ;
static void pl01_sp60( PLAYER_WORK *w ) ;
static void pl01_sp61( PLAYER_WORK *w ) ;
static void pl01_sp7( PLAYER_WORK *w ) ;
static void pl01_sp70( PLAYER_WORK *w ) ;
static void pl01_sp8( PLAYER_WORK *w ) ;
static void pl01_sp80( PLAYER_WORK *w ) ;
static void pl01_sp81( PLAYER_WORK *w ) ;
static void pl01_sp82( PLAYER_WORK *w ) ;
static void pl01_sp83( PLAYER_WORK *w ) ;
static void pl01_sp9( PLAYER_WORK *w ) ;
static void pl01_sp90( PLAYER_WORK *w ) ;
static void pl01_sp91( PLAYER_WORK *w ) ;
static void pl01_sp92( PLAYER_WORK *w ) ;
static void pl01_sp93( PLAYER_WORK *w ) ;
static void pl01_sp94( PLAYER_WORK *w ) ;
static void pl01_sp95( PLAYER_WORK *w ) ;
static void pl01_sp96( PLAYER_WORK *w ) ;
static void pl01_sp97( PLAYER_WORK *w ) ;
static void hosei_x( PLAYER_WORK *w ) ;
static void pl01_spa( PLAYER_WORK *w ) ;
static void pl01_spa0( PLAYER_WORK *w ) ;
static void pl01_spa1( PLAYER_WORK *w ) ;
static void pl01_spa2( PLAYER_WORK *w ) ;
static void pl01_spa3( PLAYER_WORK *w ) ;
static void pl01_spb( PLAYER_WORK *w ) ;
static void pl01_spb0( PLAYER_WORK *w ) ;
static void pl01_spb1( PLAYER_WORK *w ) ;
static void pl01_spb2( PLAYER_WORK *w ) ;
static void pl01_spe( PLAYER_WORK *w ) ;
static void pl01_spe0( PLAYER_WORK *w ) ;
static void pl01_spe1( PLAYER_WORK *w ) ;
static void pl01_spe2( PLAYER_WORK *w ) ;
static void pl01_spe3( PLAYER_WORK *w ) ;
static void pl01_nage00( PLAYER_WORK *w ) ;
static void pl01_nage01( PLAYER_WORK *w ) ;
static void pl01_nage02( PLAYER_WORK *w ) ;
static void pl01_nage10( PLAYER_WORK *w ) ;
static void pl01_nage11( PLAYER_WORK *w ) ;
static void pl01_jnage0( PLAYER_WORK *w ) ;
static void pl01_jnage1( PLAYER_WORK *w ) ;
static void pl01_jnage2( PLAYER_WORK *w ) ;
static void pl01_jnage3( PLAYER_WORK *w ) ;
static void pl01_jnage4( PLAYER_WORK *w ) ;

/****************************************************************/
void pl01_init( PLAYER_WORK *w )
{
	efct01_set( w ) ;
}

/****************************************************************/
void pl01_win( PLAYER_WORK *w )
{
	static void ( *pl01_win_tbl[] )( PLAYER_WORK *w ) = {
		pl01_win0,
		pl01_win1,
		pl01_win2,
		pl01_win3,
	} ;

	pl01_win_tbl[w->routine_3]( w ) ;
}

static void pl01_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl01_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl01_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->win_pause_no ){
	case 0 :
	case 3 :
		pl_speech( w, 4 ) ;
		break ;
	case 2 :
	case 5 :
		pl_speech( w, 5 ) ;
		break ;
	}
	pl_char_set( w, 0, w->win_pause_no + 44 ) ;
}

static void pl01_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: against Ryu and character 18 his own	*/
/****************************************************************/
void pl01_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl01_appear0,
		pl01_appear1,
		pl01_appear2,
	} ;
	static void ( *appear00_tbl[] )( PLAYER_WORK *w ) = {
		vs00_appear0,
		vs00_appear1,
		vs00_appear2,
		vs00_appear3,
		vs00_appear4,
	} ;
	static void ( *appear18_tbl[] )( PLAYER_WORK *w ) = {
		vs12_appear0,
		vs12_appear1,
	} ;

	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_RYU ) appear00_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_TERRY ) appear18_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl01_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl01_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	switch( Rnd() & 1 ){
	case 0 :
		pl_speech( w, 0 ) ;
		break ;
	case 1 :
		pl_speech( w, 1 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl01_appear2( PLAYER_WORK *w )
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

/* against Ryu: he jumps in from off the screen */
static void vs00_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( w->pl_id == 0 ) w->xyz.x.w.h = -30 ;
	else w->xyz.x.w.h = 30 ;
	pl_char_set( w, 0, 80 ) ;
}

static void vs00_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			CpSnd_pl_vo_Req( w, 59 ) ;
			pl_char_set( w, 0, 33 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void vs00_appear2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x58000 ;
		w->rate_y = 0x68000 ;
		w->rate_gx = -0x1000 ;
		w->rate_gy = -0x8000 ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_bstep_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

static void vs00_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->scr_stop_req = 0 ;
		if( w->pl_id == 0 ) w->xyz.x.l = -0x640000 ;
		else w->xyz.x.l = 0x640000 ;
		land_pos_set( w ) ;
		pl_bstepe_sd( w ) ;
		pl_char_set( w, 0, 35 ) ;
	}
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

static void vs12_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void vs12_appear1( PLAYER_WORK *w )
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
/*			The normal attacks, standing and crouching			*/
/****************************************************************/
void pl01_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl01_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl01_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sit_k00,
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
static void pl01_nml_p00( PLAYER_WORK *w )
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

/* the kicks, near and far, and forward with the medium and heavy */
static void pl01_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ) no = 30 ;
		else if( w->em_target_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_FORWARD ) no = 31 ;
		else if( w->em_target_dist < 56 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl01_sit_p00( PLAYER_WORK *w )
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

static void pl01_sit_k00( PLAYER_WORK *w )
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
/*			The normal attacks in a jump						*/
/****************************************************************/
void pl01_jatck_set( PLAYER_WORK *w )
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
void pl01_special_ck( PLAYER_WORK *w )
{
	if( cmd_sippu_ck( w ) ) return ;
	if( cmd_sinryu_ck( w ) ) return ;
	if( cmd_reppa_ck( w ) ) return ;
	if( cmd_syoryu_ck( w ) ) return ;
	if( cmd_abise_ck( w ) ) return ;
	if( cmd_soto_ck( w ) ) return ;
	if( cmd_zenten_ck( w ) ) return ;
	if( cmd_hadou_ck( w ) ) return ;
	if( cmd_senpu_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc01_ck( w ) ) return ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em01_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
	case 5 :
		if( !w->jump_flag ) return em_super_ck( w ) ;
		break ;
	case 9 :
		if( !w->jump_flag ) return em_super3_ck( w ) ;
		break ;
	case 6 :
	case 7 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
	case 10 :
		if( w->jump_flag == 0 ) return 1 ;
		break ;
	case 13 :
		if( !w->jump_flag ){
			w->atck_level = 0 ;
			return 1 ;
		}
		break ;
	case 12 :
		if( w->jump_flag == 0 ){
			w->atck_level = 1 ;
			return 1 ;
		}
		break ;
	case 11 :
		if( w->jump_flag == 0 ){
			w->atck_level = 2 ;
			return 1 ;
		}
		else break ;
	case 8 :
		break ;
	case 1 :
		if( w->jump_flag == 0 && w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		break ;
	}
	return 0 ;
}

int cmd_gc01_ck( PLAYER_WORK *w )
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

/* Shippuu Jinraikyaku, level 3 only */
static int cmd_sippu_ck( PLAYER_WORK *w )
{
	if( cmd_214214k_check( w, &w->com_w[9] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinryuken */
static int cmd_sinryu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_23623k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shoryureppa */
static int cmd_reppa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_23623p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shoryuken */
static int cmd_syoryu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* move 10, read from back, down, down-back and a kick */
static int cmd_abise_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( cmd_421k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Zenpou Tenshin, the roll */
static int cmd_zenten_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hadouken */
static int cmd_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tatsumaki Senpuukyaku, on the ground or in the air */
static int cmd_senpu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_214k_check( w, cw ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 2 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->pl_atck_flag = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* move 11, from a half circle forward from the back and a kick */
static int cmd_soto_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( cmd_41236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 11 ;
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
		w->pl_sp_kind = 7 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl01_special( PLAYER_WORK *w )
{
	static void ( *pl01_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp0,
		pl01_sp1,
		pl01_sp2,
		pl01_sp3,
		pl01_sp4,
		pl01_sp5,
		pl01_sp6,
		pl01_sp7,
		pl01_sp8,
		pl01_sp9,
		pl01_spa,
		pl01_spb,
		pl01_spb,
		pl01_spb,
		pl01_spe,
	} ;

	pl01_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl01_sp0( PLAYER_WORK *w )
{
	static void ( *pl01_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp00,
		pl01_sp01,
		pl01_sp02,
		pl01_sp03,
		pl_suki_move,
	} ;

	pl01_sp0_tbl[w->routine_3]( w ) ;
}

static void pl01_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x78000 ;
		w->rate_y = 0x78000 ;
		break ;
	case 2 :
		w->rate_x = 0xb0000 ;
		w->rate_y = 0xa0000 ;
		pls01_set( w, 0 ) ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl01_sp01( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_sp02( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ){
		w->routine_3 ++ ;
		if( w->atck_level == 2 ) pls01_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hadouken											*/
/*==============================================================*/
static void pl01_sp1( PLAYER_WORK *w )
{
	static void ( *pl01_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp10,
		pl01_sp11,
		pl_suki_move,
	} ;

	pl01_sp1_tbl[w->routine_3]( w ) ;
}

static void pl01_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl01_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl01_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl01_sp2( PLAYER_WORK *w )
{
	static void ( *pl01_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp20,
		pl01_sp21,
		pl01_sp22,
		pl01_sp23,
		pl_suki_move,
	} ;

	pl01_sp2_tbl[w->routine_3]( w ) ;
}

static void pl01_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	w->rate_y = 0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x28000 ;
		w->timer0 = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x32000 ;
		w->timer0 = 3 ;
		break ;
	case 2 :
		w->rate_x = 0x3c000 ;
		w->timer0 = 4 ;
		break ;
	}
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 9 ) ;
}

static void pl01_sp21( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp22( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 13 ) ;
		return ;
	}
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
}

static void pl01_sp23( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku in the air					*/
/*==============================================================*/
static void pl01_sp3( PLAYER_WORK *w )
{
	static void ( *pl01_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp30,
		pl01_sp31,
		pl01_sp32,
		pl01_sp33,
		pl01_sp34,
	} ;

	pl01_sp3_tbl[w->routine_3]( w ) ;
}

static void pl01_sp30( PLAYER_WORK *w )
{
	Sint32 spd = 0 ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->rate_y >= 0 && w->xyz.y.w.h - w->land_pos > 40 ) w->rate_gy = -0x2000 ;
	if( w->rate_y >= 0 ){
		switch( w->atck_level ){
		case 0 :
			spd = 0x10000 ;
			break ;
		case 1 :
			spd = 0x18000 ;
			break ;
		case 2 :
			spd = 0x20000 ;
			break ;
		}
	}
	if( !w->rate_x ){
		if( w->chr_dir == 0 ) spd = -spd ;
	}
	else if( w->rate_x < 0 ) spd = -spd ;
	w->rate_x += spd ;
	w->rate_gx = 0 ;
	super_add( w, 4 ) ;
	w->timer0 = 2 ;
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl01_sp31( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl01_sp3_e( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( -- w->timer0 == 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, 13 ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl01_sp32( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl01_sp3_e( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp33( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl01_sp3_e( w ) ;
	else pl_char_move( w ) ;
}

static void pl01_sp34( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

static void pl01_sp3_e( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	pl_char_set( w, 2, 17 ) ;
}

/*==============================================================*/
/*			Shinryuken											*/
/*==============================================================*/
static void pl01_sp4( PLAYER_WORK *w )
{
	static void ( *pl01_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp40,
		pl01_sp41,
		pl01_sp42,
		pl01_sp43,
		pl01_sp44,
		pl01_sp45,
		pl_suki_move,
	} ;

	pl01_sp4_tbl[w->routine_3]( w ) ;
}

static void pl01_sp40( PLAYER_WORK *w )
{
	static Sint32 pl01_sp40_tbl[] = { 0x70000, 0x80000, 0x90000 } ;

	w->routine_3 ++ ;
	w->rate_y = pl01_sp40_tbl[w->atck_level] ;
	w->rate_gy = -0x6000 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 18 ) ;
}

static void pl01_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 9 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -14, 26 ) ;
		pl01_sp42_1( w ) ;
	}
}

static void pl01_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 19 ) ;
	}
	else pl01_sp42_1( w ) ;
}

/* his height off the floor by the animation's frame */
static void pl01_sp42_1( PLAYER_WORK *w )
{
	static Sint16 pl01_sp42_1_tbl[] = { 0, 0, 16, 36 } ;

	w->xyz.y.w.h = w->land_pos - pl01_sp42_1_tbl[w->cg_type] ;
}

static void pl01_sp43( PLAYER_WORK *w )
{
	if( w->oricom_flag && w->atck_level == 0 && w->hit_flag ){
		w->hit_flag = 0 ;
		if( -- w->timer0 == 0 ) w->no_hit_flag = 1 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_sp44( PLAYER_WORK *w )
{
	if( w->oricom_flag && w->atck_level == 0 && w->hit_flag ){
		w->hit_flag = 0 ;
		if( -- w->timer0 == 0 ) w->no_hit_flag = 1 ;
	}
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 22 ) ;
	}
	else if( w->pl_enemy_flag ){
		if( ( Rnd() & 31 ) < w->pl_nando ) w->cg_ctr = 1 ;
	}
	else if( w->pl_sw_buff.trg != 0 ) w->cg_ctr = 1 ;
	pl_char_move( w ) ;
}

static void pl01_sp45( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 23 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shoryureppa										*/
/*==============================================================*/
static void pl01_sp5( PLAYER_WORK *w )
{
	static void ( *pl01_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp50,
		pl01_sp51,
		pl01_sp52,
		pl01_sp53,
		pl01_sp54,
		pl01_sp55,
		pl_suki_move,
	} ;

	pl01_sp5_tbl[w->routine_3]( w ) ;
}

static void pl01_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 26 ) ;
}

static void pl01_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -14, 26 ) ;
	}
	pl_char_move( w ) ;
}

/* the last Shoryuken's speeds in x and y, by the level */
static void pl01_sp52( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0x80000, 0x80000,
		0xc0000, 0xa0000,
		0xc0000, 0xa0000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		rate_x_dir( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
		rate_x_dir( w ) ;
	}
	if( w->cg_type == 0 ){
		if( w->pl_special_req ){
			w->pl_special_req = 0 ;
			super_time_set( w ) ;
			ef_smoke_attack_set( w, 16 ) ;
		}
		pl_rate_add_x( w ) ;
		if( !w->rate_x ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl01_sp53( PLAYER_WORK *w )
{
	if( !w->rate_x ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else {
		if( w->cg_type == 0 ){
			if( w->jump_flag == 0 ){
				w->jump_flag = 1 ;
				ef_jmp_set( w ) ;
			}
			pl_rate_add_y( w ) ;
		}
		pl_rate_add_x( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_sp54( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl01_sp55( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 29 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Zenpou Tenshin, the roll							*/
/*==============================================================*/
static void pl01_sp6( PLAYER_WORK *w )
{
	static void ( *pl01_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp60,
		pl01_sp61,
	} ;

	pl01_sp6_tbl[w->routine_3]( w ) ;
}

static void pl01_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	if( w->chr_dir == 0 ) w->rate_x = -0x40000 ;
	else w->rate_x = 0x40000 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, w->atck_level + 32 ) ;
}

static void pl01_sp61( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type == 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl01_sp7( PLAYER_WORK *w )
{
	static void ( *pl01_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp70,
		pl_suki_move,
	} ;

	pl01_sp7_tbl[w->routine_3]( w ) ;
}

static void pl01_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( ( Rnd() & 1 ) == 0 ) CpSnd_pl_vo_Req( w, 16 ) ;
	else CpSnd_pl_vo_Req( w, 17 ) ;
	pl_char_set( w, 2, 35 ) ;
}

/*==============================================================*/
/*			Move 8, a hop										*/
/*==============================================================*/
static void pl01_sp8( PLAYER_WORK *w )
{
	static void ( *pl01_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp80,
		pl01_sp81,
		pl01_sp82,
		pl01_sp83,
	} ;

	pl01_sp8_tbl[w->routine_3]( w ) ;
}

static void pl01_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 36 ) ;
}

static void pl01_sp81( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 13 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp82( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 6 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp83( PLAYER_WORK *w )
{
	pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Shippuu Jinraikyaku									*/
/*==============================================================*/
static void pl01_sp9( PLAYER_WORK *w )
{
	static void ( *pl01_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp90,
		pl01_sp91,
		pl01_sp92,
		pl01_sp93,
		pl01_sp94,
		pl01_sp95,
		pl01_sp96,
		pl01_sp97,
		pl_suki_move,
	} ;

	pl01_sp9_tbl[w->routine_3]( w ) ;
}

static void pl01_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl01_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 1, 25 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

static void pl01_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->timer = 0 ;
		super_time_set( w ) ;
	}
}

static void pl01_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		if( w->cg_type < 0 ) w->routine_3 ++ ;
		w->cg_type = 0 ;
		hosei_x( w ) ;
	}
}

static void pl01_sp94( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->rate_x = 0x60000 ;
	w->rate_gx = -0x5000 ;
	w->rate_y = 0x78000 ;
	w->rate_gy = -0x3000 ;
	pl_jump_sd( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl01_sp95( PLAYER_WORK *w )
{
	hosei_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_rate_dir( w ) ;
		pl_char_set( w, 2, 39 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp96( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x3800 ;
		pl_char_set( w, 2, 40 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp97( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

/* a step forward by the animation's */
static void hosei_x( PLAYER_WORK *w )
{
	if( !w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
	else w->xyz.x.w.h += w->cg_prm ;
}

/*==============================================================*/
/*			Move 10, a jumping kick								*/
/*==============================================================*/
static void pl01_spa( PLAYER_WORK *w )
{
	static void ( *pl01_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl01_spa0,
		pl01_spa1,
		pl01_spa2,
		pl01_spa3,
	} ;

	pl01_spa_tbl[w->routine_3]( w ) ;
}

static void pl01_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
	pl_jump_sd( w ) ;
}

static void pl01_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gx = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x28000 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			w->rate_y = 0x88000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x38000 ;
			w->rate_y = 0x90000 ;
			w->rate_gy = -0x8000 ;
			break ;
		}
		rate_x_dir( w ) ;
	}
}

static void pl01_spa2( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 44 ) ;
	}
	else {
		pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl01_spa3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Move 11, a kick that goes on while a kick is held	*/
/*==============================================================*/
static void pl01_spb( PLAYER_WORK *w )
{
	static void ( *pl01_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl01_spb0,
		pl01_spb1,
		pl01_spb2,
		pl_suki_move,
	} ;

	pl01_spb_tbl[w->routine_3]( w ) ;
}

static void pl01_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	super_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		pl_char_set( w, 2, 47 ) ;
		break ;
	case 1 :
		pl_char_set( w, 2, 50 ) ;
		break ;
	case 2 :
		pl_char_set( w, 2, 53 ) ;
		break ;
	}
	if( w->chr_dir == 0 ) w->xyz.x.w.h -= 8 ;
	else w->xyz.x.w.h += 8 ;
}

static void pl01_spb1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( w->atck_lever & KEY_KICK ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, 56 ) ;
			}
		}
	}
}

static void pl01_spb2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Move 14, with the medium punch and kick				*/
/*==============================================================*/
static void pl01_spe( PLAYER_WORK *w )
{
	static void ( *pl01_spe_tbl[] )( PLAYER_WORK *w ) = {
		pl01_spe0,
		pl01_spe1,
		pl01_spe2,
		pl01_spe3,
		pl_suki_move,
	} ;

	pl01_spe_tbl[w->routine_3]( w ) ;
}

static void pl01_spe0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x78000 ;
	w->rate_y = 0x78000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 64 ) ;
}

static void pl01_spe1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_spe2( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl01_spe3( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 65 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: two on the ground, and one in the air	*/
/****************************************************************/
void pl01_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl01_nage00,
		pl01_nage01,
		pl01_nage02,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl01_nage10,
		pl01_nage11,
		pl01_nage02,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl01_jnage0,
		pl01_jnage1,
		pl01_jnage2,
		pl01_jnage3,
		pl01_jnage4,
		pl_suki_move,
	} ;

	if( w->atck_status ) jtbl[w->routine_3]( w ) ;
	else if( !w->nage_status ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl01_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	pl_char_set( w, 2, 57 ) ;
}

static void pl01_nage01( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 48 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_nage02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	if( w->chr_dir ) w->rate_x = -0x30000 ;
	else w->rate_x = 0x30000 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, 58 ) ;
}

static void pl01_nage11( PLAYER_WORK *w )
{
	if( w->cg_prm ) pl_rate_add_x( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 49 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 59 ) ;
	w->scr_stop_req = 1 ;
	if( w->rate_x ){
		if( w->rate_x < 0 ) w->chr_dir = 1 ;
		else w->chr_dir = 0 ;
	}
	w->timer0 = 10 ;
}

static void pl01_jnage1( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	w->rate_gx = 0 ;
	pl_char_move( w ) ;
}

static void pl01_jnage2( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->scr_stop_req = 0 ;
		pl_down1_sd( w ) ;
		if( w->chr_dir ) w->rate_x = -0x60000 ;
		else w->rate_x = 0x60000 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl01_jnage3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 60 ) ;
	}
}

static void pl01_jnage4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 113 ) ;
	}
}

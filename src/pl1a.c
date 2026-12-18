/* Vice (character 26): her win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl1a_def.h"

static void pl1a_win0( PLAYER_WORK *w ) ;
static void pl1a_win1( PLAYER_WORK *w ) ;
static void pl1a_win2( PLAYER_WORK *w ) ;
static void pl1a_win3( PLAYER_WORK *w ) ;
static void pl1a_win4( PLAYER_WORK *w ) ;
static void pl1a_appear00( PLAYER_WORK *w ) ;
static void pl1a_appear01( PLAYER_WORK *w ) ;
static void pl1a_appear0c0( PLAYER_WORK *w ) ;
static void pl1a_appear0c1( PLAYER_WORK *w ) ;
static void pl1a_appear0f0( PLAYER_WORK *w ) ;
static void pl1a_appear0f1( PLAYER_WORK *w ) ;
static void pl1a_appear190( PLAYER_WORK *w ) ;
static void pl1a_appear191( PLAYER_WORK *w ) ;
static void pl1a_nml_p00( PLAYER_WORK *w ) ;
static void pl1a_nml_k00( PLAYER_WORK *w ) ;
static void pl1a_sit_p00( PLAYER_WORK *w ) ;
static void pl1a_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc1a_ck( PLAYER_WORK *w ) ;
static int cmd_wizaring_ck( PLAYER_WORK *w ) ;
static int cmd_nega_ck( PLAYER_WORK *w ) ;
static int cmd_goa_ck( PLAYER_WORK *w ) ;
static int cmd_black_ck( PLAYER_WORK *w ) ;
static int cmd_out_ck( PLAYER_WORK *w ) ;
static int cmd_meihem_ck( PLAYER_WORK *w ) ;
static int cmd_dee_ck( PLAYER_WORK *w ) ;
static int cmd_taidee_ck( PLAYER_WORK *w ) ;
static int cmd_cmtaidee_ck( PLAYER_WORK *w ) ;
static int cmd_cmtrans_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl1a_sp0( PLAYER_WORK *w ) ;
static void pl1a_sp00( PLAYER_WORK *w ) ;
static void pl1a_sp01( PLAYER_WORK *w ) ;
static void pl1a_sp02( PLAYER_WORK *w ) ;
static void pl1a_sp03( PLAYER_WORK *w ) ;
static void pl1a_sp1( PLAYER_WORK *w ) ;
static void pl1a_sp10( PLAYER_WORK *w ) ;
static void pl1a_sp11( PLAYER_WORK *w ) ;
static void pl1a_sp12( PLAYER_WORK *w ) ;
static void pl1a_sp2( PLAYER_WORK *w ) ;
static void pl1a_sp20( PLAYER_WORK *w ) ;
static void pl1a_sp3( PLAYER_WORK *w ) ;
static void pl1a_sp30( PLAYER_WORK *w ) ;
static void pl1a_sp31( PLAYER_WORK *w ) ;
static void pl1a_sp32( PLAYER_WORK *w ) ;
static void pl1a_sp33( PLAYER_WORK *w ) ;
static void pl1a_sp34( PLAYER_WORK *w ) ;
static void pl1a_sp35( PLAYER_WORK *w ) ;
static void pl1a_sp351( PLAYER_WORK *w ) ;
static void pl1a_sp36( PLAYER_WORK *w ) ;
static void pl1a_sp37( PLAYER_WORK *w ) ;
static void pl1a_sp38( PLAYER_WORK *w ) ;
static void pl1a_sp4( PLAYER_WORK *w ) ;
static void pl1a_sp40( PLAYER_WORK *w ) ;
static void pl1a_sp41( PLAYER_WORK *w ) ;
static void pl1a_sp42( PLAYER_WORK *w ) ;
static void pl1a_sp5( PLAYER_WORK *w ) ;
static void pl1a_sp50( PLAYER_WORK *w ) ;
static void pl1a_sp51( PLAYER_WORK *w ) ;
static void pl1a_sp53( PLAYER_WORK *w ) ;
static void pl1a_sp54( PLAYER_WORK *w ) ;
static void pl1a_sp6( PLAYER_WORK *w ) ;
static void pl1a_sp60( PLAYER_WORK *w ) ;
static void pl1a_sp61( PLAYER_WORK *w ) ;
static void pl1a_sp63( PLAYER_WORK *w ) ;
static void pl1a_sp7( PLAYER_WORK *w ) ;
static void pl1a_sp70( PLAYER_WORK *w ) ;
static void pl1a_sp71( PLAYER_WORK *w ) ;
static void pl1a_sp72( PLAYER_WORK *w ) ;
static void pl1a_sp73( PLAYER_WORK *w ) ;
static void pl1a_sp74( PLAYER_WORK *w ) ;
static void pl1a_sp75( PLAYER_WORK *w ) ;
static void pl1a_sp8( PLAYER_WORK *w ) ;
static void pl1a_sp80( PLAYER_WORK *w ) ;
static void pl1a_sp81( PLAYER_WORK *w ) ;
static void pl1a_sp83( PLAYER_WORK *w ) ;
static void pl1a_sp84( PLAYER_WORK *w ) ;
static void pl1a_sp9( PLAYER_WORK *w ) ;
static void pl1a_sp90( PLAYER_WORK *w ) ;
static void pl1a_sp91( PLAYER_WORK *w ) ;
static void pl1a_sp93( PLAYER_WORK *w ) ;
static void pl1a_sp94( PLAYER_WORK *w ) ;
static void pl1a_spa( PLAYER_WORK *w ) ;
static void pl1a_spa0( PLAYER_WORK *w ) ;
static void pl1a_spa1( PLAYER_WORK *w ) ;
static void pl1a_spa2( PLAYER_WORK *w ) ;
static void pl1a_spa3( PLAYER_WORK *w ) ;
static void pl1a_spa4( PLAYER_WORK *w ) ;
static void pl1a_spa6( PLAYER_WORK *w ) ;
static void pl1a_spa7( PLAYER_WORK *w ) ;
static void pl1a_spa8( PLAYER_WORK *w ) ;
static void pl1a_spa9( PLAYER_WORK *w ) ;
static void pl1a_spa91( PLAYER_WORK *w ) ;
static void pl1a_spaa( PLAYER_WORK *w ) ;
static void pl1a_spab( PLAYER_WORK *w ) ;
static void pl1a_spb( PLAYER_WORK *w ) ;
static void pl1a_spb0( PLAYER_WORK *w ) ;
static void pl1a_spb1( PLAYER_WORK *w ) ;
static void pl1a_spb3( PLAYER_WORK *w ) ;
static void pl1a_spb4( PLAYER_WORK *w ) ;
static void pl1a_spc( PLAYER_WORK *w ) ;
static void pl1a_spc0( PLAYER_WORK *w ) ;
static void pl1a_spc1( PLAYER_WORK *w ) ;
static void pl1a_spc2( PLAYER_WORK *w ) ;
static void pl1a_spc3( PLAYER_WORK *w ) ;
static void pl1a_spc4( PLAYER_WORK *w ) ;
static void pl1a_spc5( PLAYER_WORK *w ) ;
static void pl1a_spd( PLAYER_WORK *w ) ;
static void pl1a_spd0( PLAYER_WORK *w ) ;
static void pl1a_spd1( PLAYER_WORK *w ) ;
static void pl1a_spd2( PLAYER_WORK *w ) ;
static void pl1a_nage0( PLAYER_WORK *w ) ;
static void pl1a_nage1( PLAYER_WORK *w ) ;
static void pl1a_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl1a_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct1a_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl1a_win( PLAYER_WORK *w )
{
	static void ( *pl1a_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_win0,
		pl1a_win1,
		pl1a_win2,
		pl1a_win3,
		pl1a_win4,
	} ;

	pl1a_win_tbl[w->routine_3]( w ) ;
}

static void pl1a_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1a_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind: for some she walks up to the opponent first */
static void pl1a_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	if( !Sys->time_over_flag ){
		if( win_chr_tbl[w->win_pause_no] == 0 || win_chr_tbl[w->win_pause_no] == 2 || win_chr_tbl[w->win_pause_no] == 4 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 2 ) ;
			return ;
		}
	}
	else w->win_pause_no = 1 ;
	w->routine_3 = 4 ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

/* the walk, till she is near */
static void pl1a_win3( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl2[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->chr_dir ){
		w->xyz.x.w.h += 3 ;
		if( w->xyz.x.w.h >= em->xyz.x.w.h - 56 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, win_chr_tbl2[w->win_pause_no] + 44 ) ;
		}
	}
	else {
		w->xyz.x.w.h -= 3 ;
		if( w->xyz.x.w.h <= em->xyz.x.w.h + 56 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, win_chr_tbl2[w->win_pause_no] + 44 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1a_win4( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: her own, and others against Cammy,	*/
/*			Rugal, Akuma and Evil Ryu						*/
/****************************************************************/
void pl1a_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1a_appear00,
		pl1a_appear01,
	} ;
	static void ( *tbl12[] )( PLAYER_WORK *w ) = {
		pl1a_appear0c0,
		pl1a_appear0c1,
	} ;
	static void ( *tbl13[] )( PLAYER_WORK *w ) = {
		pl1a_appear0f0,
		pl1a_appear0f1,
	} ;
	static void ( *tbl15[] )( PLAYER_WORK *w ) = {
		pl1a_appear0f0,
		pl1a_appear0f1,
	} ;
	static void ( *tbl25[] )( PLAYER_WORK *w ) = {
		pl1a_appear190,
		pl1a_appear191,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	switch( em->pl_type ){
	case PL_CAMMY :
		tbl12[w->routine_3]( w ) ;
		break ;
	case PL_RUGAL :
		tbl25[w->routine_3]( w ) ;
		break ;
	case PL_AKUMA :
		tbl13[w->routine_3]( w ) ;
		break ;
	case PL_EVIL_RYU :
		tbl15[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl1a_appear00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl1a_appear01( PLAYER_WORK *w )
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

/* against Cammy: nearer, and moved on by her frames */
static void pl1a_appear0c0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( !w->chr_dir ) w->xyz.x.w.h -= 48 ;
	else w->xyz.x.w.h += 48 ;
	pl_char_set( w, 0, 85 ) ;
}

static void pl1a_appear0c1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		w->scr_stop_req = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			if( w->chr_dir ) w->xyz.x.w.h -= w->cg_type ;
			else w->xyz.x.w.h += w->cg_type ;
			w->cg_type = 0 ;
		}
	}
}

/* against Akuma and Evil Ryu */
static void pl1a_appear0f0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( !w->chr_dir ) w->xyz.x.w.h -= 45 ;
	else w->xyz.x.w.h += 45 ;
	pl_char_set( w, 0, 82 ) ;
}

static void pl1a_appear0f1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->scr_stop_req = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			if( w->chr_dir ) w->xyz.x.w.h -= 47 ;
			else w->xyz.x.w.h += 47 ;
			w->cg_type = 0 ;
		}
	}
}

/* against Rugal */
static void pl1a_appear190( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls1a_set( w, 5 ) ;
	pl_char_set( w, 0, 83 ) ;
}

static void pl1a_appear191( PLAYER_WORK *w )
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
void pl1a_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sit_k00,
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
static void pl1a_nml_p00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 56 ) chr_no = 4 ;
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* the kicks, near and far */
static void pl1a_nml_k00( PLAYER_WORK *w )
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

static void pl1a_sit_p00( PLAYER_WORK *w )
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

static void pl1a_sit_k00( PLAYER_WORK *w )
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
void pl1a_jatck_set( PLAYER_WORK *w )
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
void pl1a_special_ck( PLAYER_WORK *w )
{
	if( cmd_wizaring_ck( w ) ) return ;
	if( cmd_nega_ck( w ) ) return ;
	if( cmd_goa_ck( w ) ) return ;
	if( cmd_black_ck( w ) ) return ;
	if( cmd_taidee_ck( w ) ) return ;
	if( cmd_out_ck( w ) ) return ;
	if( cmd_dee_ck( w ) ) return ;
	if( cmd_meihem_ck( w ) ) return ;
	if( cmd_cmtrans_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_cmtaidee_ck( w ) ) return ;
	if( cmd_gc1a_ck( w ) ) return ;
}

int cmd_gc1a_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 13 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_wizaring_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_nega_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_632163214k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_goa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_632146p_check( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_black_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_41236p_check( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* on the ground move 0, in the air move 1 */
static int cmd_out_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_214k_check( w, cw ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 0 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->pl_atck_flag = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

static int cmd_meihem_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_214p_check( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_dee_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_41236k_check( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_taidee_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_623k_check( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the command again during move 4, once it has caught: move 11 follows */
static int cmd_cmtaidee_ck( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;
	COM_WORK *cw = &w->com_w[11] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 4
	 && cmd_623k_check( w, cw ) == 1 && w->hit_flag == 1 ) lw->follow_flag = 1 ;
	return 0 ;
}

/* the same during move 5: move 12 follows */
static int cmd_cmtrans_ck( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;
	COM_WORK *cw = &w->com_w[12] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 5
	 && cmd_623p_check( w, cw ) == 1 && w->hit_flag == 1 ) lw->follow_flag = 1 ;
	return 0 ;
}

static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int em1a_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
		w->pl_atck_flag = 0 ;
	case 8 :
	case 6 :
	case 0 :
	case 5 :
	case 4 :
	case 9 :
		return 1 ;
	default :
		break ;
	case 1 :
		if( w->jump_flag != 0 ) return 1 ;
		break ;
	case 10 :
	case 3 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl1a_special( PLAYER_WORK *w )
{
	static void ( *pl1a_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp0,
		pl1a_sp1,
		pl1a_sp2,
		pl1a_sp3,
		pl1a_sp4,
		pl1a_sp5,
		pl1a_sp6,
		pl1a_sp7,
		pl1a_sp8,
		pl1a_sp9,
		pl1a_spa,
		pl1a_spb,
		pl1a_spc,
		pl1a_spd,
	} ;

	pl1a_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: the heavy one leaps first			*/
/*==============================================================*/
static void pl1a_sp0( PLAYER_WORK *w )
{
	static void ( *pl1a_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp00,
		pl1a_sp01,
		pl1a_sp02,
		pl1a_sp03,
		pl_suki_move,
	} ;

	pl1a_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1a_sp00( PLAYER_WORK *w )
{
	if( w->atck_level == 2 ) w->routine_3 ++ ;
	else w->routine_3 = 3 ;
	super_add( w, 4 ) ;
	w->timer0 = w->atck_level + 1 ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl1a_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_y = 0x40000 ;
		w->rate_gx = -0x1000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
}

static void pl1a_sp02( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		if( w->chr_dir ) w->xyz.x.w.h += 18 ;
		else w->xyz.x.w.h -= 18 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* its frames played over once for each strength */
static void pl1a_sp03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 1: special move 0 in the air			*/
/*==============================================================*/
static void pl1a_sp1( PLAYER_WORK *w )
{
	static void ( *pl1a_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp10,
		pl1a_sp11,
		pl1a_sp12,
		pl_suki_move,
	} ;

	pl1a_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1a_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl1a_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl1a_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl1a_sp2( PLAYER_WORK *w )
{
	static void ( *pl1a_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp20,
		pl_suki_move,
	} ;

	pl1a_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1a_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 15 ) ;
}

/*==============================================================*/
/*			Super combo 3: a grab, the opponent thrown up and	*/
/*			slammed down										*/
/*==============================================================*/
static void pl1a_sp3( PLAYER_WORK *w )
{
	static void ( *pl1a_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp30,
		pl1a_sp31,
		pl1a_sp32,
		pl1a_sp33,
		pl1a_sp34,
		pl1a_sp35,
		pl1a_sp351,
		pl1a_sp36,
		pl1a_sp37,
		pl1a_sp38,
		pl_suki_move,
	} ;

	pl1a_sp3_tbl[w->routine_3]( w ) ;
	if( w->cg_type == 7 ) catch_hosei1( w ) ;
	else catch_hosei0( w ) ;
}

static void pl1a_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl1a_sp31( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1a_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the grab (on to step 5), or a leap back if it misses */
static void pl1a_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( catch_check( w, 39 ) == 1 ){
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 5 ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 19 ) ;
			w->rate_x = -0x60000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x44000 ;
			w->rate_gy = -0x8000 ;
			w->jump_flag = 1 ;
			rate_x_dir( w ) ;
		}
	}
}

static void pl1a_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ){
		pl_rate_add( w ) ;
		w->jump_flag = 1 ;
	}
	else {
		if( w->cg_prm ){
			if( w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
}

static void pl1a_sp35( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		cam_shake_set( 0 ) ;
		catch_dm_calc( w, w->atck_level + 65 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 10 ){
		w->cg_type = 0 ;
#ifndef CVS2_REV2
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
#endif
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x4000 ;
		rate_x_dir( w ) ;
	}
	if( w->cg_prm ){
		if( w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 8 ){
		w->cg_type = 0 ;
		land_pos_set( w ) ;
	}
}

static void pl1a_sp351( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		cam_shake_set( 0 ) ;
		catch_dm_calc( w, w->atck_level + 65 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x88000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
	if( w->cg_type == 8 ){
		w->cg_type = 0 ;
		land_pos_set( w ) ;
		cam_shake_set( 0 ) ;
		catch_dm_calc( w, w->atck_level + 65 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
}

static void pl1a_sp36( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
		cam_shake_set( 1 ) ;
		catch_dm_calc( w, w->atck_level + 71 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl1a_sp37( PLAYER_WORK *w )
{
	if( w->cg_type == 5 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		catch_out( w, w->atck_level + 82 ) ;
	}
	pl_char_move( w ) ;
}

/* the opponent let go: down with the effects her frames ask for */
static void pl1a_sp38( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	if( !w->cg_type ) pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 99 ){
			pls1a_set( w, w->cg_prm ) ;
			lw->ef_no = w->cg_prm ;
		}
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		lw->ef_no = 0 ;
	}
}

/*==============================================================*/
/*			Special move 4: a dive along the ground, which a	*/
/*			catch and the command again turn into move 11		*/
/*==============================================================*/
static void pl1a_sp4( PLAYER_WORK *w )
{
	static void ( *pl1a_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp40,
		pl1a_sp41,
		pl1a_sp42,
	} ;

	pl1a_sp4_tbl[w->routine_3]( w ) ;
}

static void pl1a_sp40( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	w->routine_3 ++ ;
	lw->move_cnt = 0 ;
	lw->dust_flag = 0 ;
	lw->follow_flag = 0 ;
	super_add( w, 4 ) ;
	/* rate_gx and rate_y are cleared with a zero of their own (+0) */
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x80000 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = 0 ;
		lw->move_timer = 20 ;
		break ;
	case 1 :
		w->rate_x = 0x90000 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = 0 ;
		lw->move_timer = 23 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = 0 ;
		lw->move_timer = 26 ;
		break ;
	}
	rate_x_dir( w ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

/* the dive, slowed for its last frames, till its time is out or it meets the opponent */
static void pl1a_sp41( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( !lw->dust_flag ){
			ef_smoke_attack_set( w, 8 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
		lw->dust_flag = 1 ;
		lw->move_cnt ++ ;
		lw->move_timer -- ;
		if( lw->move_timer == 6 ){
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x4000 ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
			rate_x_dir( w ) ;
			ef_smoke_attack_set( w, 8 ) ;
		}
		if( !lw->move_timer || lw->move_cnt > 5 && w->kabe_flag || lw->move_cnt > 5 && w->pl_oshi_flag ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
	if( lw->follow_flag && w->hit_flag == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
	}
}

static void pl1a_sp42( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	if( w->cg_end_flag < 0 ){
		lw->follow_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( lw->follow_flag && w->hit_flag == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 11 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			w->atck_level = 1 ;
		}
	}
}

/*==============================================================*/
/*			Special move 5: a grab and a slide, which the		*/
/*			command again turns into move 12					*/
/*==============================================================*/
static void pl1a_sp5( PLAYER_WORK *w )
{
	static void ( *pl1a_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp50,
		pl1a_sp51,
		pl_suki_move,
		pl1a_sp53,
		pl1a_sp54,
	} ;

	pl1a_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp50( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	lw->follow_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 27 ) ;
}

/* the grab (on to step 3), or a miss */
static void pl1a_sp51( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;
	Sint32 spd ;

	lw->move_timer = 0 ;
	lw->move_cnt = 0 ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( catch_check( w, w->atck_level + 96 ) == 1 ){
			w->routine_3 = 3 ;
			super_add( w, 4 ) ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			spd = 0 ;
			switch( w->atck_level ){
			case 0 :
				w->rate_x = 0x70000 ;
				w->rate_gx = 0 ;
				w->rate_y = spd ;
				w->rate_gy = 0 ;
				lw->move_timer = 52 ;
				break ;
			case 1 :
				w->rate_x = 0x78000 ;
				w->rate_gx = 0 ;
				w->rate_y = spd ;
				w->rate_gy = 0 ;
				lw->move_timer = 55 ;
				break ;
			case 2 :
				w->rate_x = 0x80000 ;
				w->rate_gx = 0 ;
				w->rate_y = spd ;
				w->rate_gy = 0 ;
				lw->move_timer = 58 ;
				break ;
			}
			pl_char_set( w, 2, w->atck_level + 30 ) ;
		}
		else w->routine_3 ++ ;
	}
}

/* the slide with the opponent, its dust every 12 frames */
static void pl1a_sp53( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
		ef_smoke_attack_set( w, 16 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( w->cg_type == 2 ){
		pl_rate_dir_x( w ) ;
		lw->move_cnt ++ ;
		if( lw->move_cnt == 12 ){
			lw->move_cnt = 0 ;
			ef_smoke_attack_set( w, 16 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
		if( lw->move_timer != 0 ) lw->move_timer -- ;
		if( !lw->move_timer || w->kabe_flag ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 33 ) ;
			w->rate_x = 0x50000 ;
			w->rate_gx = -0x4000 ;
		}
	}
}

static void pl1a_sp54( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->rate_x < 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_rate_dir_x( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->hit_flag = 1 ;
		catch_out( w, w->atck_level + 96 ) ;
		em->muteki_flag = 1 ;
	}
	if( w->cg_end_flag < 0 ){
		lw->follow_flag = 0 ;
		pl_to_normal( w ) ;
	}
	if( lw->follow_flag && w->hit_flag == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
	}
}

/*==============================================================*/
/*			Special move 6: a grab								*/
/*==============================================================*/
static void pl1a_sp6( PLAYER_WORK *w )
{
	static void ( *pl1a_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp60,
		pl1a_sp61,
		pl_suki_move,
		pl1a_sp63,
		pl_suki_move,
	} ;

	pl1a_sp6_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 36 ) ;
}

static void pl1a_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( catch_check( w, w->atck_level + 44 ) == 1 ){
			super_add( w, 4 ) ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 37 ) ;
		}
		else w->routine_3 ++ ;
	}
}

static void pl1a_sp63( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_prm = 99 ;
#ifdef CVS2_REV2
		Vib_req( w->pl_id, 4 ) ;
#endif
		catch_out( w, w->atck_level + 44 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pls1a_set( w, 7 ) ;
	}
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		pls1a_set( w, 2 ) ;
		pls1a_set( w, 6 ) ;
	}
	if( w->cg_prm ){
		if( w->cg_prm != 99 ) lw->ef_no = w->cg_prm ;
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
}

/*==============================================================*/
/*			Special move 7: a leap that grabs a standing		*/
/*			opponent and slams it down							*/
/*==============================================================*/
static void pl1a_sp7( PLAYER_WORK *w )
{
	static void ( *pl1a_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp70,
		pl1a_sp71,
		pl1a_sp72,
		pl1a_sp73,
		pl1a_sp74,
		pl1a_sp75,
	} ;

	pl1a_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp70( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	super_add( w, 4 ) ;
	spd = 0 ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x30000 ;
		w->rate_gx = spd ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
	}
	else {
		w->rate_x = 0x40000 ;
		w->rate_gx = spd ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0x8000 ;
	}
	if( w->chr_dir == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	w->jump_flag = 1 ;
	pl_char_set( w, 2, 25 ) ;
}

static void pl1a_sp71( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ){
		pl_rate_add( w ) ;
		w->jump_flag = 1 ;
	}
	if( w->cg_type == 2 && jp_catch_check2( w, w->atck_level + 107 ) == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x8000 ;
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, 26 ) ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 27 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_sp72( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_sp73( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		cam_shake_set( 1 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type != 1 ) pl_char_move( w ) ;
}

static void pl1a_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->rate_x = -0x60000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x44000 ;
		w->rate_gy = -0x8000 ;
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		catch_out( w, w->atck_level + 108 ) ;
		pl_char_set( w, 2, 52 ) ;
	}
}

static void pl1a_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ) pl_rate_add( w ) ;
	else {
		if( w->cg_prm ){
			if( w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
		land_pos_set( w ) ;
	}
	if( w->cg_type == 3 ) pl_rate_add( w ) ;
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			Special move 8: a grab								*/
/*==============================================================*/
static void pl1a_sp8( PLAYER_WORK *w )
{
	static void ( *pl1a_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp80,
		pl1a_sp81,
		pl_suki_move,
		pl1a_sp83,
		pl1a_sp84,
	} ;

	pl1a_sp8_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->sit_grd_req = 1 ;
	pl_char_set( w, 2, w->atck_level + 38 ) ;
}

static void pl1a_sp81( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 2, 41 ) ;
	}
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 42 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->chr_dir ) w->xyz.x.w.h += w->cg_prm ;
			else w->xyz.x.w.h -= w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1a_sp83( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, w->atck_level + 49 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl1a_sp84( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->chr_dir ) w->chr_dir = 0 ;
			else w->chr_dir = 1 ;
		}
	}
}

/*==============================================================*/
/*			Special move 9: a grab								*/
/*==============================================================*/
static void pl1a_sp9( PLAYER_WORK *w )
{
	static void ( *pl1a_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp90,
		pl1a_sp91,
		pl_suki_move,
		pl1a_sp93,
		pl1a_sp94,
	} ;

	pl1a_sp9_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 43 ) ;
}

static void pl1a_sp91( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 46 ) ;
	}
	else {
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 49 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->chr_dir ) w->xyz.x.w.h += w->cg_prm ;
			else w->xyz.x.w.h -= w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1a_sp93( PLAYER_WORK *w )
{
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 105 ) ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl1a_sp94( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->chr_dir ) w->chr_dir = 0 ;
			else w->chr_dir = 1 ;
		}
		if( w->cg_prm ){
			if( w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/*==============================================================*/
/*			Super combo 10: a leap that grabs on landing, the	*/
/*			opponent carried up and slammed down				*/
/*==============================================================*/
static void pl1a_spa( PLAYER_WORK *w )
{
	static void ( *pl1a_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_spa0,
		pl1a_spa1,
		pl1a_spa2,
		pl1a_spa3,
		pl1a_spa4,
		pl_suki_move,
		pl1a_spa6,
		pl1a_spa7,
		pl1a_spa8,
		pl1a_spa9,
		pl1a_spa91,
		pl1a_spaa,
		pl1a_spab,
	} ;

	pl1a_spa_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 52 ) ;
}

static void pl1a_spa1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1a_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl1a_spa3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x50000 ;
		w->rate_gx = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		break ;
	case 2 :
		w->rate_x = 0x90000 ;
		w->rate_gx = 0 ;
		break ;
	}
	rate_x_dir( w ) ;
	w->rate_y = 0x60000 ;
	w->rate_gy = -0x8000 ;
}

/* the landing: the grab (on to step 6), or a miss */
static void pl1a_spa4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			if( catch_check( w, w->atck_level + 57 ) == 1 ){
				ok_catch( w ) ;
				pl_catch_sd( w ) ;
				w->routine_3 = 6 ;
				pl_char_set( w, 2, w->atck_level + 54 ) ;
			}
			else {
				w->routine_3 ++ ;
				pl_char_set( w, 2, 53 ) ;
			}
		}
	}
}

static void pl1a_spa6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 57 ) ;
	}
	else {
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			cam_shake_set( 0 ) ;
			catch_dm_calc( w, w->atck_level + 68 ) ;
			ef_sp_gr_hit_set( w, -64, 0 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl1a_spa7( PLAYER_WORK *w )
{
	if( w->cg_type ) catch_out( w, w->atck_level + 74 ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 58 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_spa8( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the top of the leap: the opponent caught again */
static void pl1a_spa9( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->scr_stop_req = 0 ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x20000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
}

static void pl1a_spa91( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
}

/* down with the effects her frames ask for */
static void pl1a_spaa( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 99 ){
			pls1a_set( w, w->cg_prm ) ;
			lw->ef_no = w->cg_prm ;
		}
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
	if( w->cg_type != 3 ){
		w->scr_stop_req = 0 ;
		pl_jump_sub( w ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 61 ) ;
		lw->ef_no = 0 ;
	}
}

static void pl1a_spab( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		catch_out( w, w->atck_level + 79 ) ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->atck_level >= 1 ){
			pls1a_set( w, 1 ) ;
			pls1a_set( w, 2 ) ;
		}
		cam_shake_set( 1 ) ;
		ef_bomb_set( w, -72, 0 ) ;
		ef_sp_gr_hit_set( w, -72, 0 ) ;
		catch_dm_calc( w, w->atck_level + 60 ) ;
	}
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		pls1a_set( w, 4 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 11: move 4's follow-up, a grab			*/
/*==============================================================*/
static void pl1a_spb( PLAYER_WORK *w )
{
	static void ( *pl1a_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_spb0,
		pl1a_spb1,
		pl_suki_move,
		pl1a_spb3,
		pl1a_spb4,
	} ;

	pl1a_spb_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 0 ;
	w->hit_flag = 0 ;
	land_pos_set( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 64 ) ;
}

static void pl1a_spb1( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 67 ) ;
	}
	else {
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 70 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->chr_dir ) w->xyz.x.w.h += w->cg_prm ;
			else w->xyz.x.w.h -= w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1a_spb3( PLAYER_WORK *w )
{
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
		catch_dm_calc( w, 86 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl1a_spb4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->chr_dir ) w->chr_dir = 0 ;
			else w->chr_dir = 1 ;
		}
		if( w->cg_prm ){
			if( w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/*==============================================================*/
/*			Special move 12: move 5's follow-up, a leap that	*/
/*			grabs from the air and slams down					*/
/*==============================================================*/
static void pl1a_spc( PLAYER_WORK *w )
{
	static void ( *pl1a_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_spc0,
		pl1a_spc1,
		pl1a_spc2,
		pl1a_spc3,
		pl1a_spc4,
		pl1a_spc5,
	} ;

	pl1a_spc_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	super_add( w, 4 ) ;
	w->rate_x = 0x40000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x8000 ;
	rate_x_dir( w ) ;
	w->jump_flag = 1 ;
	pl_char_set( w, 2, 73 ) ;
}

static void pl1a_spc1( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ){
		pl_rate_add( w ) ;
		w->jump_flag = 1 ;
	}
	if( w->cg_type == 2 && dm_catch_check1( w, 87 ) == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 74 ) ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 75 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_spc2( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_spc3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		cam_shake_set( 1 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type != 1 ) pl_char_move( w ) ;
}

static void pl1a_spc4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->rate_x = -0x60000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x44000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		catch_out( w, 87 ) ;
		pl_char_set( w, 2, 76 ) ;
	}
}

static void pl1a_spc5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ) pl_rate_add( w ) ;
	else {
		if( w->cg_prm ){
			if( w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
		land_pos_set( w ) ;
	}
	if( w->cg_type == 3 ) pl_rate_add( w ) ;
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			The EX move: move 4's dive							*/
/*==============================================================*/
static void pl1a_spd( PLAYER_WORK *w )
{
	static void ( *pl1a_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_spd0,
		pl1a_spd1,
		pl1a_spd2,
	} ;

	pl1a_spd_tbl[w->routine_3]( w ) ;
}

static void pl1a_spd0( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;
	Sint32 spd ;

	w->routine_3 ++ ;
	lw->move_cnt = 0 ;
	lw->dust_flag = 0 ;
	w->rate_x = 0x80000 ;
	spd = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = spd ;
	w->rate_gy = spd ;
	lw->move_timer = 20 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 79 ) ;
}

static void pl1a_spd1( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->chr_dir ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( !lw->dust_flag ){
			ef_smoke_attack_set( w, 8 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
		lw->dust_flag = 1 ;
		lw->move_cnt ++ ;
		lw->move_timer -- ;
		if( lw->move_timer == 6 ){
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x4000 ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
			rate_x_dir( w ) ;
			ef_smoke_attack_set( w, 8 ) ;
		}
		if( !lw->move_timer || lw->move_cnt > 5 && w->kabe_flag || lw->move_cnt > 5 && w->pl_oshi_flag ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			pl_char_set( w, 2, 80 ) ;
		}
	}
}

static void pl1a_spd2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throw: forward, or turned round to throw behind	*/
/****************************************************************/
void pl1a_nage( PLAYER_WORK *w )
{
	static void ( *pl1a_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_nage0,
		pl1a_nage1,
		pl1a_nage2,
	} ;

	pl1a_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ) pl_char_set( w, 2, 77 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		pl_char_set( w, 2, 78 ) ;
	}
}

static void pl1a_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ){
			ef_phit_set( w, -50, 82 ) ;
			catch_out( w, 63 ) ;
		}
		else catch_out( w, 64 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status != 0 ) ;	/* nothing more for a throw behind */
		pl_to_normal( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 && w->nage_status == 1 ){
			w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
			w->cg_type = 0 ;
		}
	}
}

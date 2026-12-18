/* Chang Koehan (character 39): his win poses, entrances, normal attacks, special moves and super combos,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"

static void pl27_win0( PLAYER_WORK *w ) ;
static void pl27_win1( PLAYER_WORK *w ) ;
static void pl27_win2( PLAYER_WORK *w ) ;
static void pl27_win3( PLAYER_WORK *w ) ;
static void pl27_appear0( PLAYER_WORK *w ) ;
static void pl27_appear1( PLAYER_WORK *w ) ;
static void pl27_appear2( PLAYER_WORK *w ) ;
static void pl27_appear3( PLAYER_WORK *w ) ;
static void pl27_appear4( PLAYER_WORK *w ) ;
static void pl27_appear5( PLAYER_WORK *w ) ;
static void vs15_appear0( PLAYER_WORK *w ) ;
static void vs15_appear1( PLAYER_WORK *w ) ;
static void vs15_appear2( PLAYER_WORK *w ) ;
static void vs23_appear0( PLAYER_WORK *w ) ;
static void vs23_appear1( PLAYER_WORK *w ) ;
static void vs23_appear2( PLAYER_WORK *w ) ;
static void vs23_appear3( PLAYER_WORK *w ) ;
static void pl27_nml_p00( PLAYER_WORK *w ) ;
static void pl27_nml_p01( PLAYER_WORK *w ) ;
static void pl27_nml_p02( PLAYER_WORK *w ) ;
static void pl27_nml_k00( PLAYER_WORK *w ) ;
static void pl27_nml_k01( PLAYER_WORK *w ) ;
static void pl27_nml_k02( PLAYER_WORK *w ) ;
static void pl27_sit_p00( PLAYER_WORK *w ) ;
static void pl27_sit_p01( PLAYER_WORK *w ) ;
static void pl27_sit_p02( PLAYER_WORK *w ) ;
static void pl27_sit_k00( PLAYER_WORK *w ) ;
static void pl27_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sp_sinku_ck( PLAYER_WORK *w ) ;
static int cmd_sp_bousou_ck( PLAYER_WORK *w ) ;
static int cmd_kaiten_ck( PLAYER_WORK *w ) ;
static int cmd_funsai_ck( PLAYER_WORK *w ) ;
static int cmd_hakai_ck( PLAYER_WORK *w ) ;
static int cmd_sippu_ck( PLAYER_WORK *w ) ;
static int cmd_hisyo_ck( PLAYER_WORK *w ) ;
static int cmd_kuretu_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc27_ck( PLAYER_WORK *w ) ;
static void pl27_sp0( PLAYER_WORK *w ) ;
static void pl27_sp00( PLAYER_WORK *w ) ;
static void pl27_sp01( PLAYER_WORK *w ) ;
static void pl27_sp02( PLAYER_WORK *w ) ;
static void pl27_sp1( PLAYER_WORK *w ) ;
static void pl27_sp10( PLAYER_WORK *w ) ;
static void pl27_sp11( PLAYER_WORK *w ) ;
static void pl27_sp2( PLAYER_WORK *w ) ;
static void pl27_sp20( PLAYER_WORK *w ) ;
static void pl27_sp21( PLAYER_WORK *w ) ;
static void pl27_sp22( PLAYER_WORK *w ) ;
static void pl27_sp23( PLAYER_WORK *w ) ;
static void pl27_sp3( PLAYER_WORK *w ) ;
static void pl27_sp30( PLAYER_WORK *w ) ;
static void pl27_sp4( PLAYER_WORK *w ) ;
static void pl27_sp40( PLAYER_WORK *w ) ;
static void pl27_sp5( PLAYER_WORK *w ) ;
static void pl27_sp50( PLAYER_WORK *w ) ;
static void pl27_sp6( PLAYER_WORK *w ) ;
static void pl27_sp60( PLAYER_WORK *w ) ;
static void pl27_sp61( PLAYER_WORK *w ) ;
static void pl27_sp62( PLAYER_WORK *w ) ;
static void pl27_sp63( PLAYER_WORK *w ) ;
static void pl27_sp64( PLAYER_WORK *w ) ;
static void pl27_sp65( PLAYER_WORK *w ) ;
static void pl27_sp66( PLAYER_WORK *w ) ;
static void pl27_sp67( PLAYER_WORK *w ) ;
static void pl27_sp68( PLAYER_WORK *w ) ;
static void pl27_sp69( PLAYER_WORK *w ) ;
static void pl27_sp6a( PLAYER_WORK *w ) ;
static void pl27_sp6b( PLAYER_WORK *w ) ;
static void pl27_sp6c( PLAYER_WORK *w ) ;
static void pl27_sp7( PLAYER_WORK *w ) ;
static void pl27_sp70( PLAYER_WORK *w ) ;
static void pl27_sp71( PLAYER_WORK *w ) ;
static void pl27_sp72( PLAYER_WORK *w ) ;
static void pl27_sp73( PLAYER_WORK *w ) ;
static void pl27_sp8( PLAYER_WORK *w ) ;
static void pl27_sp80( PLAYER_WORK *w ) ;
static void pl27_sp9( PLAYER_WORK *w ) ;
static void pl27_sp90( PLAYER_WORK *w ) ;
static void pl27_sp91( PLAYER_WORK *w ) ;
static void pl27_nage0( PLAYER_WORK *w ) ;
static void pl27_nage1( PLAYER_WORK *w ) ;
static void pl27_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl27_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	pshl27_set( w, 0 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl27_win( PLAYER_WORK *w )
{
	static void ( *pl27_win_tbl[] )( PLAYER_WORK *w ) = {
		pl27_win0,
		pl27_win1,
		pl27_win2,
		pl27_win3,
	} ;

	pl27_win_tbl[w->routine_3]( w ) ;
}

static void pl27_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl27_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win */
static void pl27_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl27_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances, his own against Kim and Eagle		*/
/****************************************************************/
void pl27_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl27_appear0,
		pl27_appear1,
		pl27_appear2,
		pl27_appear3,
		pl27_appear4,
		pl27_appear5,
	} ;
	static void ( *appear21_tbl[] )( PLAYER_WORK *w ) = {
		vs15_appear0,
		vs15_appear1,
		vs15_appear2,
	} ;
	static void ( *appear35_tbl[] )( PLAYER_WORK *w ) = {
		vs23_appear0,
		vs23_appear1,
		vs23_appear2,
		vs23_appear3,
		pl27_appear5,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_KIM ) appear21_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_EAGLE ) appear35_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl27_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	if( em->pl_sex != 1 ){
		w->routine_3 = 4 ;
		w->timer0 = 72 ;
		pl_char_set( w, 0, 81 ) ;
	}
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl27_appear1( PLAYER_WORK *w )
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

static void pl27_appear2( PLAYER_WORK *w )
{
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
		if( w->cg_type ){
			w->cg_type = 0 ;
			w->timer = 90 ;
			switch( Rnd() & 1 ){
			case 0 :
				pl_speech( w, 5 ) ;
				break ;
			case 1 :
				pl_speech( w, 6 ) ;
				break ;
			}
		}
	}
}

static void pl27_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
}

static void pl27_appear4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 82 ) ;
	}
}

static void pl27_appear5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
}

/* against Kim */
static void vs15_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void vs15_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void vs15_appear2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		if( w->cg_type ){
			w->cg_type = 0 ;
			pl_speech( w, 4 ) ;
		}
		pl_char_move( w ) ;
	}
}

/* against Eagle */
static void vs23_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 83 ) ;
}

static void vs23_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		pl_speech( w, 0 ) ;
		pl_char_move( w ) ;
	}
}

static void vs23_appear2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs23_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 0 ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl27_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl27_nml_p00,
		pl27_nml_p01,
		pl27_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl27_nml_k00,
		pl27_nml_k01,
		pl27_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sit_p00,
		pl27_sit_p01,
		pl27_sit_p02,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sit_k00,
		pl27_sit_k01,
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

/* the punches, near and far; the medium ones step forward */
static void pl27_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 38 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 44 ){
			w->routine_3 = 2 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x6000 ;
			if( !w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			no = 2 ;
		}
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x6000 ;
			if( !w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			no = 3 ;
		}
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl27_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl27_nml_p02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ) pl_rate_add_x( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the kicks, near and far; the medium ones step forward */
static void pl27_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 48 ){
			w->routine_3 = 2 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x6000 ;
			if( !w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			no = 8 ;
		}
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x6000 ;
			if( !w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			no = 9 ;
		}
		break ;
	case 2 :
		if( w->em_target_dist < 56 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl27_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl27_nml_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ) pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the crouching punches; forward and the heavy one is a slide */
static void pl27_sit_p00( PLAYER_WORK *w )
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
			w->routine_3 = 2 ;
			w->rate_x = 0xb0000 ;
			w->rate_gx = -0x10000 ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
			pl_atck_nml( w, 30 ) ;
		}
		else pl_atck_nml( w, 14 ) ;
		break ;
	}
}

static void pl27_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl27_sit_p02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

static void pl27_sit_k00( PLAYER_WORK *w )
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

static void pl27_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The jumping attacks									*/
/****************************************************************/
void pl27_jatck_set( PLAYER_WORK *w )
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
/*			The commands										*/
/****************************************************************/
void pl27_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_sinku_ck( w ) ) return ;
	if( cmd_sp_bousou_ck( w ) ) return ;
	if( cmd_hakai_ck( w ) ) return ;
	if( cmd_funsai_ck( w ) ) return ;
	if( cmd_sippu_ck( w ) ) return ;
	if( cmd_hisyo_ck( w ) ) return ;
	if( cmd_kuretu_ck( w ) ) return ;
	if( cmd_kaiten_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc27_ck( w ) ) return ;
}

/* 6321463214k, while his iron ball's dir is below 2 */
static int cmd_sp_sinku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;
	PLAYER_WORK *sw = w->pl_shl_adrs ;

	if( cmd_6321463214k_check( w, cw ) == 1 && super_ck( w ) == 1 && sw->dir < 2 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236321p */
static int cmd_sp_bousou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_2363214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the punches pressed fast */
static int cmd_kaiten_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( rapid_p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* back held, then forward with a punch */
static int cmd_funsai_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( chg_46p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 632146p */
static int cmd_hakai_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_632146p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 63214k, while his iron ball's dir is below 2 */
static int cmd_sippu_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *sw = w->pl_shl_adrs ;
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_63214k_check( w, cw ) == 1 && sw->dir < 2 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623k, the same */
static int cmd_hisyo_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *sw = w->pl_shl_adrs ;
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_623k_check( w, cw ) == 1 && sw->dir < 2 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 41236k, the same */
static int cmd_kuretu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;
	PLAYER_WORK *sw = w->pl_shl_adrs ;

	if( cmd_41236k_check( w, cw ) == 1 && sw->dir < 2 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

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

int cmd_gc27_ck( PLAYER_WORK *w )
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

/* whether a move can be cut short by another */
int em27_special_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *sw = w->pl_shl_adrs ;

	switch( w->pl_sp_kind ){
	case 8 :
		w->pl_atck_flag = 0 ;
	case 2 :
	case 1 :
	case 0 :
		return 1 ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		if( sw->dir < 2 ) return 1 ;
		break ;
	case 6 :
		return em_super_ck( w ) ;
		break ;
	case 7 :
		if( sw->dir < 2 ) return em_super_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl27_special( PLAYER_WORK *w )
{
	static void ( *pl27_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp0,
		pl27_sp1,
		pl27_sp2,
		pl27_sp3,
		pl27_sp4,
		pl27_sp5,
		pl27_sp6,
		pl27_sp7,
		pl27_sp8,
		pl27_sp9,
	} ;

	pl27_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The punches pressed fast: his shot, steered			*/
/*==============================================================*/
static void pl27_sp0( PLAYER_WORK *w )
{
	static void ( *pl27_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp00,
		pl27_sp01,
		pl27_sp02,
		pl_suki_move,
	} ;

	pl27_sp0_tbl[w->routine_3]( w ) ;
}

static void pl27_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = w->atck_level * 2 + 4 ;
	w->timer1 = 31 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl27_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0x8000 ;
		pshl27_set( w, 1 ) ;
	}
}

/* led left and right with the stick until both punches are pressed */
static void pl27_sp02( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 6 ) ;
		}
		else w->timer1 = 31 ;
	}
	else {
		if( !w->pl_enemy_flag ){
			if( cmd_PPP_check( w ) == 1 ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, w->atck_level + 6 ) ;
				CpSnd_pl_vo_Req( w, 52 ) ;
				return ;
			}
			if( w->pl_io_buff.new & KEY_LEFT ) w->xyz.x.l -= w->rate_x ;
			if( w->pl_io_buff.new & KEY_RIGHT ) w->xyz.x.l += w->rate_x ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The rolling dash (back held, then forward)			*/
/*==============================================================*/
static void pl27_sp1( PLAYER_WORK *w )
{
	static void ( *pl27_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp10,
		pl27_sp11,
	} ;

	pl27_sp1_tbl[w->routine_3]( w ) ;
}

static void pl27_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x10000 ;
		break ;
	case 2 :
		w->rate_x = 0x100000 ;
		w->rate_gx = -0x20000 ;
		break ;
	}
	if( !w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl27_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type ) pl_rate_add_x( w ) ;
}

/*==============================================================*/
/*			The throw by command (632146p)						*/
/*==============================================================*/
static void pl27_sp2( PLAYER_WORK *w )
{
	static void ( *pl27_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp20,
		pl27_sp21,
		pl27_sp22,
		pl27_sp23,
		pl_suki_move,
	} ;

	pl27_sp2_tbl[w->routine_3]( w ) ;
}

static void pl27_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 11 ) ;
}

static void pl27_sp21( PLAYER_WORK *w )
{
	if( w->cg_type ){
		if( catch_check( w, w->atck_level + 34 ) == 1 ){
			w->routine_3 ++ ;
			w->cg_type = 0 ;
			super_add( w, 4 ) ;
			w->timer0 = 8 ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			CpSnd_pl_vo_Req( w, 8 ) ;
			pl_char_set( w, 2, 9 ) ;
			catch_hosei0( w ) ;
			return ;
		}
		w->routine_3 = 4 ;
	}
	pl_char_move( w ) ;
}

/* the opponent slammed from side to side, then thrown */
static void pl27_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type ){
		if( -- w->timer0 ){
			if( w->cg_type == 2 ) ef_sp_gr_hit_set( w, -48, 0 ) ;
			else ef_sp_gr_hit_set( w, 48, 0 ) ;
			w->cg_type = 0 ;
			catch_dm_calc( w, w->atck_level + 34 ) ;
			CpSnd_cm_vo_Req( w, 53 ) ;
			CpSnd_cm_vo_Req( w, 5 ) ;
		}
		else {
			w->routine_3 ++ ;
			CpSnd_cm_vo_Req( w, 53 ) ;
			CpSnd_cm_vo_Req( w, 5 ) ;
			ef_sp_gr_hit_set( w, -48, 0 ) ;
			pl_char_set( w, 2, 10 ) ;
			catch_out( w, w->atck_level + 37 ) ;
		}
	}
}

static void pl27_sp23( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The kicks by 63214k, 623k and 41236k				*/
/*==============================================================*/
static void pl27_sp3( PLAYER_WORK *w )
{
	static void ( *pl27_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp30,
		pl_suki_move,
	} ;

	pl27_sp3_tbl[w->routine_3]( w ) ;
}

static void pl27_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 19 ) ;
}

static void pl27_sp4( PLAYER_WORK *w )
{
	static void ( *pl27_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp40,
		pl_suki_move,
	} ;

	pl27_sp4_tbl[w->routine_3]( w ) ;
}

static void pl27_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 17 ) ;
}

static void pl27_sp5( PLAYER_WORK *w )
{
	static void ( *pl27_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp50,
		pl_suki_move,
	} ;

	pl27_sp5_tbl[w->routine_3]( w ) ;
}

static void pl27_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 18 ) ;
}

/*==============================================================*/
/*			The super combo by 236321p: a dash that grabs		*/
/*==============================================================*/
static void pl27_sp6( PLAYER_WORK *w )
{
	static void ( *pl27_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp60,
		pl27_sp61,
		pl27_sp62,
		pl27_sp63,
		pl27_sp64,
		pl27_sp65,
		pl27_sp66,
		pl27_sp67,
		pl27_sp68,
		pl27_sp69,
		pl27_sp6a,
		pl27_sp6b,
		pl27_sp6c,
		pl_suki_move,
	} ;

	pl27_sp6_tbl[w->routine_3]( w ) ;
}

static void pl27_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 20 ) ;
}

static void pl27_sp61( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 146 ) ;
	}
	pl_char_move( w ) ;
}

/* the dash, longer by the level */
static void pl27_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 10 ;
			break ;
		case 1 :
			w->timer0 = 20 ;
			break ;
		case 2 :
			w->timer0 = 30 ;
			break ;
		}
		w->rate_x = 0x60000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

/* the opponent caught, or a hop at the dash's end */
static void pl27_sp63( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		w->routine_3 = 6 ;
		pl_char_set( w, 2, w->atck_level + 24 ) ;
		ok_catch( w ) ;
		catch_hosei0( w ) ;
	}
	else if( w->hit_flag < 0 || -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 21 ) ;
	}
	else {
		pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl27_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 22 ) ;
	}
}

static void pl27_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the opponent held: at level 3 a throw, else one of four blows by chance */
static void pl27_sp66( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->catch_flag ) catch_out( w, 76 ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->timer1 = 0 ;
		pls27_set( w, 4, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( w->atck_level != 2 ){
			switch( Rnd() & 3 ){
			case 0 :
				w->routine_3 = 7 ;
				w->rate_x = 0xb0000 ;
				w->rate_gx = -0x10000 ;
				ef_smoke_dash_set( w, w->chr_dir ) ;
				pl_char_set( w, 2, w->atck_level + 27 ) ;
				break ;
			case 1 :
				w->routine_3 = 8 ;
				w->rate_y = 0x80000 ;
				w->rate_gy = -0x6000 ;
				w->rate_x = 0x40000 ;
				w->rate_gx = 0 ;
				if( !w->chr_dir ) w->rate_x = -w->rate_x ;
				w->jump_flag = 1 ;
				pl_char_set( w, 2, w->atck_level + 29 ) ;
				break ;
			case 2 :
				w->routine_3 = 9 ;
				pl_char_set( w, 2, w->atck_level + 31 ) ;
				break ;
			case 3 :
				w->routine_3 = 10 ;
				w->rate_x = 0x80000 ;
				w->rate_gx = 0 ;
				pl_char_set( w, 2, w->atck_level + 33 ) ;
				break ;
			}
		}
		else {
			if( em->damage_new < 0 ) goto miss ;
			if( dm_catch_check( w, 78 ) == 1 ){
				w->routine_3 = 11 ;
				w->timer0 = 4 ;
				ok_catch( w ) ;
				pl_char_set( w, 2, 35 ) ;
				catch_hosei0( w ) ;
				return ;
			}
miss : ;
			w->routine_3 = 9 ;
			pl_char_set( w, 2, 38 ) ;
		}
	}
}

static void pl27_sp67( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl27_sp68( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 23 ) ;
	}
}

static void pl27_sp69( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl27_sp6a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the level 3's throw, as the throw by command */
static void pl27_sp6b( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type ){
		if( -- w->timer0 ){
			if( w->cg_type == 2 ) ef_sp_gr_hit_set( w, -48, 0 ) ;
			else ef_sp_gr_hit_set( w, 48, 0 ) ;
			w->cg_type = 0 ;
			catch_dm_calc( w, 73 ) ;
			CpSnd_cm_vo_Req( w, 53 ) ;
			CpSnd_cm_vo_Req( w, 5 ) ;
		}
		else {
			w->routine_3 ++ ;
			CpSnd_cm_vo_Req( w, 53 ) ;
			CpSnd_cm_vo_Req( w, 5 ) ;
			ef_sp_gr_hit_set( w, -48, 0 ) ;
			pl_char_set( w, 2, 36 ) ;
			catch_out( w, 74 ) ;
		}
	}
}

static void pl27_sp6c( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The super combo by 6321463214k						*/
/*==============================================================*/
static void pl27_sp7( PLAYER_WORK *w )
{
	static void ( *pl27_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp70,
		pl27_sp71,
		pl27_sp72,
		pl27_sp73,
		pl_suki_move,
	} ;

	pl27_sp7_tbl[w->routine_3]( w ) ;
}

static void pl27_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 15 ) ;
}

static void pl27_sp71( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 64 ) ;
	}
	pl_char_move( w ) ;
}

static void pl27_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer0 = 120 ;
	}
}

static void pl27_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 16 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl27_sp8( PLAYER_WORK *w )
{
	static void ( *pl27_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp80,
		pl_suki_move,
	} ;

	pl27_sp8_tbl[w->routine_3]( w ) ;
}

static void pl27_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The move with the medium punch and kick				*/
/*==============================================================*/
static void pl27_sp9( PLAYER_WORK *w )
{
	static void ( *pl27_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp90,
		pl27_sp91,
	} ;

	pl27_sp9_tbl[w->routine_3]( w ) ;
}

static void pl27_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xb0000 ;
	w->rate_gx = -0x10000 ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl27_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl27_nage( PLAYER_WORK *w )
{
	static void ( *pl27_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl27_nage0,
		pl27_nage1,
		pl27_nage2,
	} ;

	pl27_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl27_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ) pl_char_set( w, 2, 1 ) ;
	else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 2, 2 ) ;
	}
}

static void pl27_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ){
			catch_out( w, 32 ) ;
			ef_phit_set( w, -80, 76 ) ;
		}
		else {
			w->yusen_flag = -1 ;
			catch_out( w, 33 ) ;
			em->catch_out_flag = 0 ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl27_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

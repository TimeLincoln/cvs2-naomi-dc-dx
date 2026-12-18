/* Zangief (character 04): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "pl04_def.h"

static void pl04_win0( PLAYER_WORK *w ) ;
static void pl04_win1( PLAYER_WORK *w ) ;
static void pl04_win2( PLAYER_WORK *w ) ;
static void pl04_win3( PLAYER_WORK *w ) ;
static void pl04_app_int( PLAYER_WORK *w ) ;
static void pl04_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void ty01_app00( PLAYER_WORK *w ) ;
static void ty01_app01( PLAYER_WORK *w ) ;
static void ty01_app02( PLAYER_WORK *w ) ;
static void ty01_app03( PLAYER_WORK *w ) ;
static void type02_app( PLAYER_WORK *w ) ;
static void ty02_app00( PLAYER_WORK *w ) ;
static void ty02_app01( PLAYER_WORK *w ) ;
static void ty02_app02( PLAYER_WORK *w ) ;
static void ty02_app03( PLAYER_WORK *w ) ;
static void ty02_app04( PLAYER_WORK *w ) ;
static void pl04_nml_p00( PLAYER_WORK *w ) ;
static void pl04_nml_k00( PLAYER_WORK *w ) ;
static void pl04_sit_p00( PLAYER_WORK *w ) ;
static void pl04_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc04_ck( PLAYER_WORK *w ) ;
static int com_f_atmic( PLAYER_WORK *w ) ;
static int com_atmic( PLAYER_WORK *w ) ;
static int com_screw( PLAYER_WORK *w ) ;
static int com_flat( PLAYER_WORK *w ) ;
static int com_rally( PLAYER_WORK *w ) ;
static int com_qrally( PLAYER_WORK *w ) ;
static int com_aerial( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl04_sp0( PLAYER_WORK *w ) ;
static void pl04_sp00( PLAYER_WORK *w ) ;
static void pl04_sp01( PLAYER_WORK *w ) ;
static void pl04_sp1( PLAYER_WORK *w ) ;
static void pl04_sp10( PLAYER_WORK *w ) ;
static void pl04_sp11( PLAYER_WORK *w ) ;
static void pl04_sp12( PLAYER_WORK *w ) ;
static void pl04_sp13( PLAYER_WORK *w ) ;
static void pl04_sp14( PLAYER_WORK *w ) ;
static void pl04_sp15( PLAYER_WORK *w ) ;
static void pl04_sp16( PLAYER_WORK *w ) ;
static void pl04_sp2( PLAYER_WORK *w ) ;
static void pl04_sp20( PLAYER_WORK *w ) ;
static void pl04_sp21( PLAYER_WORK *w ) ;
static void pl04_sp22( PLAYER_WORK *w ) ;
static void sp6_pos_sub( PLAYER_WORK *w ) ;
static void pl04_sp3( PLAYER_WORK *w ) ;
static void pl04_sp30( PLAYER_WORK *w ) ;
static void pl04_sp31( PLAYER_WORK *w ) ;
static void pl04_sp32( PLAYER_WORK *w ) ;
static void pl04_sp4( PLAYER_WORK *w ) ;
static void pl04_sp40( PLAYER_WORK *w ) ;
static void pl04_sp5( PLAYER_WORK *w ) ;
static void pl04_sp50( PLAYER_WORK *w ) ;
static void pl04_sp51( PLAYER_WORK *w ) ;
static void pl04_sp52( PLAYER_WORK *w ) ;
static void pl04_sp53( PLAYER_WORK *w ) ;
static void pl04_sp54( PLAYER_WORK *w ) ;
static void pl04_sp55( PLAYER_WORK *w ) ;
static void pl04_sp56( PLAYER_WORK *w ) ;
static void pl04_sp57( PLAYER_WORK *w ) ;
static void pl04_sp58( PLAYER_WORK *w ) ;
static void pl04_sp59( PLAYER_WORK *w ) ;
static void pl04_sp5a( PLAYER_WORK *w ) ;
static void pl04_sp6( PLAYER_WORK *w ) ;
static void pl04_sp60( PLAYER_WORK *w ) ;
static void pl04_sp61( PLAYER_WORK *w ) ;
static void pl04_sp62( PLAYER_WORK *w ) ;
static void pl04_sp63( PLAYER_WORK *w ) ;
static void pl04_sp64( PLAYER_WORK *w ) ;
static void pl04_sp65( PLAYER_WORK *w ) ;
static void pl04_sp66( PLAYER_WORK *w ) ;
static void pl04_sp67( PLAYER_WORK *w ) ;
static void pl04_sp68( PLAYER_WORK *w ) ;
static void pl04_sp7( PLAYER_WORK *w ) ;
static void pl04_sp70( PLAYER_WORK *w ) ;
static void pl04_sp71( PLAYER_WORK *w ) ;
static void pl04_sp72( PLAYER_WORK *w ) ;
static void pl04_sp73( PLAYER_WORK *w ) ;
static void pl04_sp74( PLAYER_WORK *w ) ;
static void pl04_sp75( PLAYER_WORK *w ) ;
static void pl04_sp76( PLAYER_WORK *w ) ;
static void pl04_sp77( PLAYER_WORK *w ) ;
static void pl04_sp78( PLAYER_WORK *w ) ;
static void pl04_sp8( PLAYER_WORK *w ) ;
static void pl04_sp9( PLAYER_WORK *w ) ;
static void pl04_sp80( PLAYER_WORK *w ) ;
static void pl04_sp81( PLAYER_WORK *w ) ;
static void pl04_sp82( PLAYER_WORK *w ) ;
static void pl04_sp83( PLAYER_WORK *w ) ;
static void pl04_sp84( PLAYER_WORK *w ) ;
static void pl04_sp85( PLAYER_WORK *w ) ;
static void pl04_sp86( PLAYER_WORK *w ) ;
static void pl04_sp87( PLAYER_WORK *w ) ;
static void pl04_sp88( PLAYER_WORK *w ) ;
static void pl04_sp89( PLAYER_WORK *w ) ;
static void pl04_sp8a( PLAYER_WORK *w ) ;
static void pl04_sp8b( PLAYER_WORK *w ) ;
static void pl04_sp8c( PLAYER_WORK *w ) ;
static void pl04_sp8d( PLAYER_WORK *w ) ;
static void pl04_sp8e( PLAYER_WORK *w ) ;
static void pl04_sp8f( PLAYER_WORK *w ) ;
static void pl04_sp90( PLAYER_WORK *w ) ;
static void pl04_sp91( PLAYER_WORK *w ) ;
static void pl04_sp92( PLAYER_WORK *w ) ;
static void pl04_nage_int( PLAYER_WORK *w ) ;
static void pl04_nage_mov( PLAYER_WORK *w ) ;
static void nage_jman( PLAYER_WORK *w ) ;
static void nage_pdrive( PLAYER_WORK *w ) ;
static void nage_pdrive00( PLAYER_WORK *w ) ;
static void nage_pdrive01( PLAYER_WORK *w ) ;
static void nage_pdrive02( PLAYER_WORK *w ) ;
static void nage_pdrive03( PLAYER_WORK *w ) ;
static void nage_kami( PLAYER_WORK *w ) ;
static void nage_kami00( PLAYER_WORK *w ) ;
static void nage_kami01( PLAYER_WORK *w ) ;

/****************************************************************/
void pl04_init( PLAYER_WORK *w )
{
	efct04_set( w ) ;
}

/****************************************************************/
void pl04_win( PLAYER_WORK *w )
{
	static void ( *pl04_win_tbl[] )( PLAYER_WORK *w ) = {
		pl04_win0,
		pl04_win1,
		pl04_win2,
		pl04_win3,
	} ;

	pl04_win_tbl[w->routine_3]( w ) ;
}

static void pl04_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl04_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl04_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 0, 1, 2 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl04_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: his own against characters 24 and 35	*/
/****************************************************************/
void pl04_appear( PLAYER_WORK *w )
{
	static void ( *pl04_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl04_app_int,
		pl04_app_mov,
	} ;

	pl04_appear_tbl[w->routine_3]( w ) ;
}

static void pl04_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	PL04_LW( w )->move_step = 0 ;
	w->type = 0 ;
	if( em->pl_type == PL_RAIDEN ) w->type = 1 ;
	else if( em->pl_type == PL_EAGLE ) w->type = 2 ;
	else if( Sys->win_player == w->pl_id ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl04_app_mov( w ) ;
}

static void pl04_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

static void type00_app( PLAYER_WORK *w )
{
	if( !PL04_LW( w )->move_step ){
		PL04_LW( w )->move_step ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
	else {
		if( Sys->wait_appear_flag ) return ;
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

/* against character 24: in with a jump */
static void type01_app( PLAYER_WORK *w )
{
	static void ( *type01_app_tbl[] )( PLAYER_WORK *w ) = {
		ty01_app00,
		ty01_app01,
		ty01_app02,
		ty01_app03,
	} ;

	type01_app_tbl[PL04_LW( w )->move_step]( w ) ;
}

static void ty01_app00( PLAYER_WORK *w )
{
	PL04_LW( w )->move_step ++ ;
	w->scr_stop_req = 1 ;
	w->timer0 = 156 ;
	w->timer1 = 1 ;
	w->xyz.x.w.h += w->pl_id == 0 ? 37 : -37 ;
	pl_char_set( w, 0, 80 ) ;
}

static void ty01_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( -- w->timer0 <= 0 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 1 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 0, 33 ) ;
	}
	else {
#ifdef CVS2_REV2
		Vib_req( w->pl_id, 3 ) ;
#endif
		pl_char_move( w ) ;
		if( w->cg_type == 1 && w->timer1 == 1 ){
			w->timer1 = 0 ;
			w->cg_type = 1 ;
			pl_speech( w, 1 ) ;
		}
	}
}

static void ty01_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_bstepe_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 35 ) ;
		w->xyz = pl_init_pos_tbl[w->pl_id] ;
	}
	else pl_char_move( w ) ;
}

static void ty01_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->scr_stop_req = 0 ;
		pl_to_normal( w ) ;
	}
}

/* against character 35: a run in, with a stamp of the floor */
static void type02_app( PLAYER_WORK *w )
{
	static void ( *type01_app_tbl[] )( PLAYER_WORK *w ) = {
		ty02_app00,
		ty02_app01,
		ty02_app02,
		ty02_app03,
		ty02_app04,
	} ;

	type01_app_tbl[PL04_LW( w )->move_step]( w ) ;
}

static void ty02_app00( PLAYER_WORK *w )
{
	PL04_LW( w )->move_step ++ ;
	w->scr_stop_req = 1 ;
	w->rate_x = 0x18000 ;
	w->rate_gx = 0 ;
	w->timer0 = 22 ;
	w->timer1 = 0 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 0, 81 ) ;
}

static void ty02_app01( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->vs_player ;

#endif
	if( Sys->wait_appear_flag ) return ;
	else if( w->timer0 <= 0 ){
		switch( w->timer1 ){
		case 0 :
			w->rate_x = -( w->rate_x * 4 ) ;
			w->timer0 = 5 ;
			w->timer1 ++ ;
			ef_phit_spe_ctr_set( w, -67, 88 ) ;
#ifdef CVS2_REV2
			Vib_req( em->pl_id, 4 ) ;
#endif
			CpSnd_cm_vo_Req( w, 42 ) ;
			break ;
		case 1 :
			w->rate_x = w->rate_x / -4 ;
			w->timer0 = 20 ;
			w->timer1 ++ ;
			break ;
		case 2 :
			PL04_LW( w )->move_step ++ ;
			pl_char_set( w, 1, 2 ) ;
			w->rate_x = !w->chr_dir ? 0x30000 : -0x30000 ;
			w->timer0 = 7 ;
			ef_phit_spe_ctr_set( w, -67, 88 ) ;
#ifdef CVS2_REV2
			Vib_req( em->pl_id, 4 ) ;
#endif
			CpSnd_cm_vo_Req( w, 42 ) ;
			break ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->timer0 -- ;
			pl_rate_add_x( w ) ;
		}
		if( w->cg_type & 1 ){
			w->cg_type &= 0xfe ;
			pls04_set( w, 0 ) ;
		}
	}
}

static void ty02_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 > 0 ){
		w->timer0 -- ;
		pl_rate_add_x( w ) ;
	}
	if( w->cg_end_flag < 0 ){
		PL04_LW( w )->move_step ++ ;
		w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
		w->scr_stop_req = 0 ;
		pl_char_set( w, 2, 0 ) ;
		CpSnd_pl_vo_Req( w, 16 ) ;
		w->timer0 = 49 ;
	}
}

static void ty02_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 < 0 ){
		PL04_LW( w )->move_step ++ ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void ty02_app04( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl04_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl04_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl04_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sit_k00,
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

static void pl04_nml_p00( PLAYER_WORK *w )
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

static void pl04_nml_k00( PLAYER_WORK *w )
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

static void pl04_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks; the medium and heavy with the stick back are others */
static void pl04_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 15 ) ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 34 ) ;
		else pl_atck_nml( w, 16 ) ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 35 ) ;
		else pl_atck_nml( w, 17 ) ;
		break ;
	}
}

/****************************************************************/
/*			The jumping attacks: down with the light and		*/
/*			medium kick are others								*/
/****************************************************************/
void pl04_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_kind == 1 ){
		if( w->atck_lever & KEY_DOWN ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 32 ) ;
				return ;
			case 1 :
				pl_atck_nml( w, 33 ) ;
				return ;
			default :
				break ;
			}
		}
	}
	if( w->dir == 0 ){
		if( !w->atck_kind ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 18 ) ;
				break ;
			case 1 :
				if( w->atck_lever & KEY_UP ) pl_atck_nml( w, 36 ) ;
				else pl_atck_nml( w, 19 ) ;
				break ;
			case 2 :
				if( w->atck_lever & KEY_UP ) pl_atck_nml( w, 30 ) ;
				else pl_atck_nml( w, 20 ) ;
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
				if( w->atck_lever & KEY_DOWN ) pl_atck_nml( w, 31 ) ;
				else pl_atck_nml( w, 26 ) ;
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
void pl04_special_ck( PLAYER_WORK *w )
{
	if( com_f_atmic( w ) ) return ;
	if( com_aerial( w ) ) return ;
	if( com_atmic( w ) ) return ;
	if( com_screw( w ) ) return ;
	if( com_flat( w ) ) return ;
	if( com_rally( w ) ) return ;
	if( com_qrally( w ) ) return ;
	if( com_provoke( w ) ) return ;
	if( cmd_gc04_ck( w ) ) return ;
}

int cmd_gc04_ck( PLAYER_WORK *w )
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

/* the Final Atomic Buster */
static int com_f_atmic( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( round2_p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Atomic Suplex, which out of reach becomes the Flying Powerbomb */
static int com_atmic( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( round1_k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Spinning Pile Driver */
static int com_screw( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( round1_p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Banishing Flat */
static int com_flat( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Double Lariat, with two punches */
static int com_rally( PLAYER_WORK *w )
{
	if( cmd_PPP_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Quick Double Lariat, with two kicks */
static int com_qrally( PLAYER_WORK *w )
{
	if( cmd_KKK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Aerial Russian Slam */
static int com_aerial( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_23623k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em04_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
	case 0 :
	case 6 :
	case 7 :
		w->pl_atck_flag = 0 ;
	case 2 :
	case 3 :
	case 4 :
		if( !w->jump_flag ) return 1 ;
		break ;
	case 5 :
	case 8 :
		if( !w->jump_flag ){
			w->pl_atck_flag = 0 ;
			return em_super_ck( w ) ;
		}
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl04_special( PLAYER_WORK *w )
{
	static void ( *pl04_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp0,
		pl04_sp1,
		pl04_sp2,
		pl04_sp3,
		pl04_sp4,
		pl04_sp5,
		pl04_sp6,
		pl04_sp7,
		pl04_sp8,
		pl04_sp9,
	} ;

	pl04_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the taunt */
static void pl04_sp0( PLAYER_WORK *w )
{
	static void ( *pl04_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp00,
		pl04_sp01,
		pl_suki_move,
	} ;

	pl04_sp0_tbl[w->routine_3]( w ) ;
}

static void pl04_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
	CpSnd_pl_vo_Req( w, 16 ) ;
	w->timer0 = 49 ;
}

static void pl04_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 1 ) ;
	}
}

/* the Spinning Pile Driver: the grab, the jump up, the slam and the jump away */
static void pl04_sp1( PLAYER_WORK *w )
{
	static void ( *pl04_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp10,
		pl04_sp11,
		pl04_sp12,
		pl04_sp13,
		pl04_sp14,
		pl04_sp15,
		pl04_sp16,
	} ;

	pl04_sp1_tbl[w->routine_3]( w ) ;
}

static void pl04_sp10( PLAYER_WORK *w )
{
	int nage_hani ;

	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 2 ) ;
	nage_hani = w->atck_level + 74 ;
	if( w->no_catch_cnt ) nage_hani += 3 ;
	if( catch_check( w, nage_hani ) == 1 ){
		super_add( w, 4 ) ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CpSnd_pl_vo_Req( w, 8 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, 5 ) ;
		catch_hosei0( w ) ;
	}
	else w->routine_3 = 6 ;
}

static void pl04_sp11( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, 27 ) ;
		pl_jump_sd( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x11000 ;
			w->rate_gx = 0x2000 ;
			w->rate_y = 0x98000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x12800 ;
			w->rate_gx = 0x1800 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 2 :
			w->rate_x = 0x14000 ;
			w->rate_gx = 0x1000 ;
			w->rate_y = 0xa8000 ;
			w->rate_gy = -0x4000 ;
			break ;
		}
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		catch_hosei0( w ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl04_sp12( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_gy = -0x9000 ;
			break ;
		case 1 :
			w->rate_gy = -0xa800 ;
			break ;
		case 2 :
			w->rate_gy = -0xc000 ;
			break ;
		}
	}
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp13( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 6 ) ;
		catch_hosei0( w ) ;
		catch_dm_calc( w, w->atck_level + 74 ) ;
		CpSnd_cm_vo_Req( w, 53 ) ;
		CpSnd_cm_vo_Req( w, 5 ) ;
		ef_sp_gr_hit_set( w, -32, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl04_sp14( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	else if( w->cg_type == 15 ){
		w->cg_type = 0 ;
		pl_char_move( w ) ;
	}
	else {
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		catch_out( w, 57 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = -0x38000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = -0x40000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x8400 ;
			break ;
		case 2 :
			w->rate_x = -0x48000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x8800 ;
			break ;
		}
		rate_x_dir( w ) ;
	}
	catch_hosei0( w ) ;
}

static void pl04_sp15( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 7 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		catch_hosei0( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl04_sp16( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
}

/* the Banishing Flat */
static void pl04_sp2( PLAYER_WORK *w )
{
	static void ( *pl04_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp20,
		pl04_sp21,
		pl04_sp22,
		pl_suki_move,
	} ;

	pl04_sp2_tbl[w->routine_3]( w ) ;
}

static void pl04_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl04_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		pshl04_set( w, 0, 0 ) ;
	}
	sp6_pos_sub( w ) ;
}

static void pl04_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 4 ) w->routine_3 ++ ;
	sp6_pos_sub( w ) ;
}

/* the step forward by the animation's mark and the strength */
static void sp6_pos_sub( PLAYER_WORK *w )
{
	static Sint16 sp6_pos_t[] = {
		0, -1, -3, -22, -8,
		0, -3, -5, -24, -16,
		0, -7, -9, -28, -24,
	} ;
	Sint16 dx = sp6_pos_t[w->atck_level * 5 + w->cg_type] ;

	if( w->chr_dir ) dx = -dx ;
	w->xyz.x.w.h += dx ;
	w->cg_type = 0 ;
}

/* the Double Lariat */
static void pl04_sp3( PLAYER_WORK *w )
{
	static void ( *pl04_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp30,
		pl04_sp31,
		pl04_sp32,
		pl_suki_move,
	} ;

	pl04_sp3_tbl[w->routine_3]( w ) ;
}

static void pl04_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	super_add( w, 4 ) ;
	w->rate_x = -0x18000 ;
	pl_char_set( w, 2, 11 ) ;
}

/* the spin starts: the computer picks its way at random */
static void pl04_sp31( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pls04_set( w, 0 ) ;
		if( w->pl_enemy_flag != 0 ) w->timer0 = Rnd() & 1 ;
	}
	else pl_char_move( w ) ;
}

/* the spin, moved by the stick (or the computer's pick) */
static void pl04_sp32( PLAYER_WORK *w )
{
	Sint32 rate_sp = 0 ;

	if( !w->cg_type ){
		if( !w->pl_enemy_flag ){
			if( w->pl_io_buff.new & KEY_LEFT ) rate_sp = w->rate_x ;
			if( w->pl_io_buff.new & KEY_RIGHT ) rate_sp = -w->rate_x ;
		}
		else if( w->timer0 ) rate_sp = w->rate_x ;
		else rate_sp = -w->rate_x ;
		w->xyz.x.l += rate_sp ;
		pl_char_move( w ) ;
	}
	else w->routine_3 ++ ;
}

/* the Quick Double Lariat */
static void pl04_sp4( PLAYER_WORK *w )
{
	static void ( *pl04_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp40,
		pl04_sp31,
		pl04_sp32,
		pl_suki_move,
	} ;

	pl04_sp4_tbl[w->routine_3]( w ) ;
}

static void pl04_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	super_add( w, 4 ) ;
	w->rate_x = -0x10000 ;
	pl_char_set( w, 2, 12 ) ;
}

/* the Final Atomic Buster: the grab, then slams, more at the higher levels */
static void pl04_sp5( PLAYER_WORK *w )
{
	static void ( *pl04_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp50,
		pl04_sp51,
		pl04_sp52,
		pl04_sp53,
		pl04_sp54,
		pl04_sp55,
		pl04_sp56,
		pl04_sp57,
		pl04_sp58,
		pl04_sp59,
		pl04_sp5a,
		pl_suki_move,
	} ;

	pl04_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	pl_rate_clr( w ) ;
	pl_char_set( w, 2, 13 ) ;
	combo_calc( w ) ;
	PL04_LW( w )->fall_se_flag = 0 ;
}

static void pl04_sp51( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -19, 90 ) ;
		if( !w->atck_level ) CpSnd_pl_vo_Req( w, 30 ) ;
		else CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl04_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		if( catch_check( w, 68 ) == 1 ){
			ok_catch( w ) ;
			w->routine_3 ++ ;
			pl_char_set( w, 2, 14 ) ;
			pl_catch_sd( w ) ;
		}
		else {
			pl_char_set( w, 2, 21 ) ;
			w->routine_3 = 11 ;
		}
	}
}

/* the jumps' speeds and the slams' throws, by the level */
static Sint32 fab_spd_tbl[] = {
	0x98000, -0x8000,
	0xac000, -0x6000,
	0xac000, -0x6000,
} ;
static Uint8 fab_hit_tbl[3][4] = {
	{ 99, 0, 0, 104 },
	{ 100, 102, 0, 105 },
	{ 101, 103, 107, 106 },
} ;

static void pl04_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->xyz.x.w.h += 88 ;
		else w->xyz.x.w.h += -88 ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, fab_hit_tbl[w->atck_level][0] ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 5 ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		if( w->atck_level == 0 ) CpSnd_pl_vo_Req( w, 31 ) ;
		else CpSnd_pl_vo_Req( w, 30 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->rate_y = fab_spd_tbl[w->atck_level * 2] ;
		w->rate_gy = fab_spd_tbl[w->atck_level * 2 + 1] ;
		rate_x_dir( w ) ;
		if( w->atck_level == 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 2, 16 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 15 ) ;
		}
	}
}

static void pl04_sp54( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->xyz.x.w.h += 88 ;
		else w->xyz.x.w.h += -88 ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, fab_hit_tbl[w->atck_level][1] ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 5 ) ;
		CpSnd_pl_vo_Req( w, 31 ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 16 ) ;
		w->rate_y = fab_spd_tbl[w->atck_level * 2] ;
		w->rate_gy = fab_spd_tbl[w->atck_level * 2 + 1] ;
		rate_x_dir( w ) ;
		pl_jump_sd( w ) ;
	}
}

static void pl04_sp55( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->atck_level != 2 && !PL04_LW( w )->fall_se_flag && w->rate_y < 0 ){
		CpSnd_pl_vo_Req( w, 33 ) ;
		PL04_LW( w )->fall_se_flag = 1 ;
	}
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		ef_sp_gr_hit_set( w, -32, 0 ) ;
		if( w->atck_level != 2 ){
			w->routine_3 = 8 ;
			pl_char_set( w, 2, 18 ) ;
			catch_dm_calc( w, fab_hit_tbl[w->atck_level][3] ) ;
			CpSnd_cm_vo_Req( w, 53 ) ;
			CpSnd_cm_vo_Req( w, 5 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 17 ) ;
			catch_dm_calc( w, fab_hit_tbl[w->atck_level][2] ) ;
			CpSnd_cm_vo_Req( w, 53 ) ;
			CpSnd_cm_vo_Req( w, 5 ) ;
			CpSnd_pl_vo_Req( w, 32 ) ;
		}
	}
}

static void pl04_sp56( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 16 ) ;
		w->rate_y = 0xa8000 ;
		w->rate_gy = -0x4000 ;
		pl_jump_sd( w ) ;
	}
}

static void pl04_sp57( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( !PL04_LW( w )->fall_se_flag && w->rate_y < 0 ){
		CpSnd_pl_vo_Req( w, 33 ) ;
		PL04_LW( w )->fall_se_flag = 1 ;
	}
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		catch_dm_calc( w, fab_hit_tbl[w->atck_level][3] ) ;
		CpSnd_cm_vo_Req( w, 53 ) ;
		CpSnd_cm_vo_Req( w, 5 ) ;
		ef_sp_gr_hit_set( w, -32, 0 ) ;
		if( w->atck_level == 2 ){
			cam_shake_set( 1 ) ;
			pl_char_set( w, 2, 20 ) ;
		}
		else pl_char_set( w, 2, 18 ) ;
	}
}

/* the opponent thrown away */
static void pl04_sp58( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		catch_out( w, 98 ) ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
}

static void pl04_sp59( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 19 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp5a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/* the Flying Powerbomb: a hop forward to grab, then the jump and the slam */
static void pl04_sp6( PLAYER_WORK *w )
{
	static void ( *pl04_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp60,
		pl04_sp61,
		pl04_sp62,
		pl04_sp63,
		pl04_sp64,
		pl04_sp65,
		pl04_sp66,
		pl04_sp67,
		pl04_sp68,
	} ;

	pl04_sp6_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

/* the hop's speeds and how long it reaches, by the level */
static Sint32 hop_spd_tbl[] = {
	0x30000, -0x800,
	0x38000, -0x800,
	0x40000, -0x800,
} ;
static Uint8 hop_time_tbl[] = { 24, 25, 32 } ;

static void pl04_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = hop_spd_tbl[w->atck_level * 2] ;
		w->rate_gx = hop_spd_tbl[w->atck_level * 2 + 1] ;
		rate_x_dir( w ) ;
		w->timer0 = hop_time_tbl[w->atck_level] ;
	}
}

static void pl04_sp62( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( catch_check( w, 88 ) == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CpSnd_pl_vo_Req( w, 8 ) ;
		pl_char_set( w, 2, 28 ) ;
	}
	else if( w->timer0 -- == 0 ){
		w->routine_3 = 8 ;
		pl_rate_clr_x( w ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
}

/* the jump's speeds, by the level */
static Sint32 powerbomb_spd_tbl[] = {
	0x38000, 0, 0x80000, -0x6c00,
	0x40000, 0, 0x88000, -0x6e00,
	0x48000, 0, 0x90000, -0x7000,
} ;
static Sint32 powerbomb_fall_tbl[] = { -0x12000, -0x15000, -0x18000 } ;

static void pl04_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_pl_vo_Req( w, 29 ) ;
		pl_jump_sd( w ) ;
		w->rate_x = powerbomb_spd_tbl[w->atck_level * 4] ;
		w->rate_gx = powerbomb_spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = powerbomb_spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = powerbomb_spd_tbl[w->atck_level * 4 + 3] ;
		rate_x_dir( w ) ;
	}
}

static void pl04_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = powerbomb_fall_tbl[w->atck_level] ;
	}
}

static void pl04_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 29 ) ;
		catch_dm_calc( w, w->atck_level + 89 ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		pl_down3_sd( w ) ;
	}
}

/* the opponent thrown away */
static Sint32 powerbomb_away_tbl[] = {
	-0x38000, 0, 0x80000, -0x8000,
	-0x40000, 0, 0x80000, -0x8000,
	-0x48000, 0, 0x80000, -0x8800,
} ;

static void pl04_sp66( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		catch_out( w, 88 ) ;
		w->rate_x = powerbomb_away_tbl[w->atck_level * 4] ;
		w->rate_gx = powerbomb_away_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = powerbomb_away_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = powerbomb_away_tbl[w->atck_level * 4 + 3] ;
		rate_x_dir( w ) ;
	}
}

static void pl04_sp67( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 30 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp68( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the Atomic Suplex: the grab, a knee, the jump and the slam */
static void pl04_sp7( PLAYER_WORK *w )
{
	static void ( *pl04_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp70,
		pl04_sp71,
		pl04_sp72,
		pl04_sp73,
		pl04_sp74,
		pl04_sp75,
		pl04_sp76,
		pl04_sp77,
		pl04_sp78,
	} ;

	pl04_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

/* out of reach, it becomes the Flying Powerbomb */
static void pl04_sp71( PLAYER_WORK *w )
{
	int hani_x = 80 ;

	if( w->no_catch_cnt ) hani_x = 81 ;
	if( catch_check( w, hani_x ) == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CpSnd_pl_vo_Req( w, 8 ) ;
		pl_char_set( w, 2, 31 ) ;
	}
	else {
		w->routine_3 = 0 ;
		w->pl_sp_kind = 6 ;
	}
}

static void pl04_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 82 ) ;
		pl_down3_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( !w->pl_chr_dir ) w->xyz.x.w.h += -96 ;
		else w->xyz.x.w.h += 96 ;
	}
}

/* the jump's speeds, by the level */
static Sint32 suplex_spd_tbl[] = {
	0x24000, 0, 0x90000, -0x8000,
	0x24000, 0, 0xa0000, -0x8000,
	0x24000, 0, 0xb0000, -0x8800,
} ;
static Sint32 sp74_rate_t[] = { -0x9000, -0x10800, -0x18000 } ;

static void pl04_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		CpSnd_pl_vo_Req( w, 28 ) ;
		w->rate_x = suplex_spd_tbl[w->atck_level * 4] ;
		w->rate_gx = suplex_spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = suplex_spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = suplex_spd_tbl[w->atck_level * 4 + 3] ;
		rate_x_dir( w ) ;
	}
}

static void pl04_sp74( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = sp74_rate_t[w->atck_level] ;
		pl_char_set( w, 2, 32 ) ;
	}
}

static void pl04_sp75( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 33 ) ;
		catch_dm_calc( w, w->atck_level + 85 ) ;
		pl_down4_sd( w ) ;
		ef_sp_gr_hit_set( w, -48, 0 ) ;
	}
}

/* the opponent thrown away */
static Sint32 suplex_away_tbl[] = {
	0x40000, 0, 0x70000, -0x8000,
	0x44000, 0, 0x70000, -0x8000,
	0x48000, 0, 0x70000, -0x8000,
} ;

static void pl04_sp76( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		catch_out( w, 80 ) ;
		w->rate_x = suplex_away_tbl[w->atck_level * 4] ;
		w->rate_gx = suplex_away_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = suplex_away_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = suplex_away_tbl[w->atck_level * 4 + 3] ;
		rate_x_dir( w ) ;
	}
}

static void pl04_sp77( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 34 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp78( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/* the Aerial Russian Slam: a jump to grab in the air, then slams, more at the higher levels */
static void pl04_sp8( PLAYER_WORK *w )
{
	static void ( *pl04_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp80,
		pl04_sp81,
		pl04_sp82,
		pl04_sp83,
		pl04_sp84,
		pl04_sp85,
		pl04_sp86,
		pl04_sp87,
		pl04_sp88,
		pl04_sp89,
		pl04_sp8a,
		pl04_sp8b,
		pl04_sp8c,
		pl04_sp8d,
		pl04_sp8e,
		pl04_sp8f,
	} ;

	pl04_sp8_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp80( PLAYER_WORK *w )
{
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 35 ) ;
	combo_calc( w ) ;
	w->routine_3 ++ ;
}

static void pl04_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 1 ){
		w->routine_3 = 15 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -71, 59 ) ;
	}
}

/* the jump's speeds, by the level */
static Sint32 russian_spd_tbl[] = {
	0x30000, -0x1000, 0x78000, -0x5000,
	0x60000, -0x2000, 0x78000, -0x5000,
	0xa0000, -0x4000, 0x78000, -0x5000,
} ;

/* the jump, once the freeze has ended */
static void pl04_sp8f( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->pl_special_req == 1 && w->cg_prm == 0 ){
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 = 2 ;
		w->jump_flag = 1 ;
		CpSnd_pl_vo_Req( w, 34 ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = russian_spd_tbl[w->atck_level * 4] ;
		w->rate_gx = russian_spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = russian_spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = russian_spd_tbl[w->atck_level * 4 + 3] ;
		rate_x_dir( w ) ;
	}
}

/* the grab in the air: the level decides how many slams follow */
static void pl04_sp82( PLAYER_WORK *w )
{
	int char_no ;

	pl_jump_sub( w ) ;
	if( jp_catch_check( w, 32 ) ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		w->chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		switch( w->atck_level ){
		case 0 :
			w->routine_3 = 5 ;
			char_no = 36 ;
			break ;
		case 1 :
			w->routine_3 = 7 ;
			char_no = 39 ;
			break ;
		case 2 :
			w->routine_3 = 12 ;
			pl_kiai_vc( w ) ;
			char_no = 42 ;
			break ;
		default :
			break ;
		}
		pl_char_set( w, 2, char_no ) ;
		return ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 37 ) ;
		w->rate_gx = 0 ;
	}
}

/* missed: the fall */
static void pl04_sp83( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 49 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp84( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* level 1: the opponent thrown off in the air */
static void pl04_sp85( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 93 ) ;
		CpSnd_pl_vo_Req( w, 35 ) ;
	}
}

static void pl04_sp86( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 3 ;
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 37 ) ;
		pl_rate_clr( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = -0x5000 ;
	}
}

/* level 2: down with the opponent, slammed, and thrown away */
static void pl04_sp87( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_rate_clr( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = -0x5000 ;
	}
}

static void pl04_sp88( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 40 ) ;
		catch_dm_calc( w, 94 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 5 ) ;
		CpSnd_pl_vo_Req( w, 35 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
}

static void pl04_sp89( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 95 ) ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0x1000 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		rate_x_dir( w ) ;
	}
}

static void pl04_sp8a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 41 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp8b( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/* level 3: slammed, then thrown off from the slam */
static void pl04_sp8c( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

static void pl04_sp8d( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 43 ) ;
		catch_dm_calc( w, 96 ) ;
		CpSnd_cm_vo_Req( w, 53 ) ;
		CpSnd_cm_vo_Req( w, 5 ) ;
		CpSnd_pl_vo_Req( w, 35 ) ;
		ef_sp_gr_hit_set( w, -64, 0 ) ;
	}
}

static void pl04_sp8e( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 = 3 ;
		catch_out( w, 97 ) ;
		w->rate_x = -0x40000 ;
		w->rate_gx = 0x1000 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		rate_x_dir( w ) ;
	}
}

/* the EX Banishing Flat */
static void pl04_sp9( PLAYER_WORK *w )
{
	static void ( *pl04_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp90,
		pl04_sp91,
		pl04_sp92,
		pl_suki_move,
	} ;

	pl04_sp9_tbl[w->routine_3]( w ) ;
}

static void pl04_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 0 ;
	pl_char_set( w, 2, 48 ) ;
}

static void pl04_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		pshl04_set( w, 0, 0 ) ;
	}
	sp6_pos_sub( w ) ;
}

static void pl04_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 4 ) w->routine_3 ++ ;
	sp6_pos_sub( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl04_nage( PLAYER_WORK *w )
{
	static void ( *pl04_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl04_nage_int,
		pl04_nage_mov,
	} ;

	pl04_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the throw chosen by the stick: 0 the slam behind, 1 the leap forward, 2 the hold */
static void pl04_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL04_LW( w )->move_step = 0 ;
	CpSnd_pl_vo_Req( w, 8 ) ;
	if( !w->nage_status ){
		w->chr_dir = w->pl_chr_dir ;
		if( w->atck_lever & KEY_FORWARD ){
			w->type = 1 ;
			pl_char_set( w, 2, 44 ) ;
		}
		else {
			w->chr_dir ^= 1 ;
			w->type = 0 ;
			pl_char_set( w, 2, 45 ) ;
		}
	}
	else {
		w->type = 2 ;
		pl_char_set( w, 2, 46 ) ;
		w->timer = 180 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
}

static void pl04_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl04_nage_mov_tbl[] )( PLAYER_WORK *w ) = {
		nage_jman,
		nage_pdrive,
		nage_kami,
	} ;

	pl04_nage_mov_tbl[w->type]( w ) ;
}

/* the slam behind */
static void nage_jman( PLAYER_WORK *w )
{
	if( !PL04_LW( w )->move_step ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			PL04_LW( w )->move_step ++ ;
			catch_out( w, 70 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			catch_dm_calc( w, 108 ) ;
			CpSnd_cm_vo_Req( w, 52 ) ;
			CpSnd_cm_vo_Req( w, 5 ) ;
			ef_sp_gr_hit_set( w, -128, 0 ) ;
		}
	}
	else pl_suki_move( w ) ;
}

/* the leap forward and the slam */
static void nage_pdrive( PLAYER_WORK *w )
{
	static void ( *nage_pdrive_tbl[] )( PLAYER_WORK *w ) = {
		nage_pdrive00,
		nage_pdrive01,
		nage_pdrive02,
		nage_pdrive03,
		pl_suki_move,
	} ;

	nage_pdrive_tbl[PL04_LW( w )->move_step]( w ) ;
}

static void nage_pdrive00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		rate_x_dir( w ) ;
		pl_jump_sd( w ) ;
	}
}

static void nage_pdrive01( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 6 ) ;
		catch_dm_calc( w, 114 ) ;
		CpSnd_pl_vo_Req( w, 9 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 5 ) ;
		ef_sp_gr_hit_set( w, -48, 0 ) ;
	}
}

static void nage_pdrive02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		PL04_LW( w )->move_step ++ ;
		catch_out( w, 70 ) ;
		pl_jump_sd( w ) ;
		w->jump_flag = 1 ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0x1000 ;
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x5000 ;
		rate_x_dir( w ) ;
	}
}

static void nage_pdrive03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 7 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the hold: a hit each time, until it ends or the opponent breaks out */
static void nage_kami( PLAYER_WORK *w )
{
	static void ( *nage_kami_tbl[] )( PLAYER_WORK *w ) = {
		nage_kami00,
		nage_kami01,
	} ;

	nage_kami_tbl[PL04_LW( w )->move_step]( w ) ;
}

static void nage_kami00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, -68, 89 ) ;
		CpSnd_cm_vo_Req( w, 20 ) ;
		if( !w->timer0 ){
			w->timer0 = 1 ;
			catch_dm_calc3( w, 109 ) ;
		}
		else catch_dm_calc3( w, 110 ) ;
		if( em->damage_new <= 0 || w->timer1 != 0 ){
			PL04_LW( w )->move_step ++ ;
			pl_char_set( w, 2, 47 ) ;
		}
	}
	pl_furi_check( w ) ;
	if( pl_nige_check( w, em ) == 1 ) w->timer1 = 1 ;
}

static void nage_kami01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 117 ) ;
		CpSnd_cm_vo_Req( w, 20 ) ;
		ef_phit_set( w, -68, 89 ) ;
	}
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		em->muteki_flag = 1 ;
	}
}

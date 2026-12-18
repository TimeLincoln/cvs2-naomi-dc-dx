/* M. Bison (character 10): his win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "pl0a_def.h"

static void pl0a_win0( PLAYER_WORK *w ) ;
static void pl0a_win1( PLAYER_WORK *w ) ;
static void pl0a_win2( PLAYER_WORK *w ) ;
static void pl0a_win3( PLAYER_WORK *w ) ;
static void pl0a_app_int( PLAYER_WORK *w ) ;
static void pl0a_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void ty00_app00( PLAYER_WORK *w ) ;
static void ty00_app01( PLAYER_WORK *w ) ;
static void ty00_app02( PLAYER_WORK *w ) ;
static void ty00_app03( PLAYER_WORK *w ) ;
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
static void ty02_app05( PLAYER_WORK *w ) ;
static void ty02_app06( PLAYER_WORK *w ) ;
static void pl0a_nml_p00( PLAYER_WORK *w ) ;
static void pl0a_nml_k00( PLAYER_WORK *w ) ;
static void pl0a_sit_p00( PLAYER_WORK *w ) ;
static void pl0a_sit_k00( PLAYER_WORK *w ) ;
static void pl0a_sit_k02( PLAYER_WORK *w ) ;
static void pl0a_sit_k03( PLAYER_WORK *w ) ;
static void pl0a_jatck00( PLAYER_WORK *w ) ;
static void pl0a_jatck01( PLAYER_WORK *w ) ;
int cmd_gc0a_ck( PLAYER_WORK *w ) ;
static int cmd_warp_LL_ck( PLAYER_WORK *w ) ;
static int cmd_warp_CL_ck( PLAYER_WORK *w ) ;
static int cmd_warp_CR_ck( PLAYER_WORK *w ) ;
static int cmd_warp_RR_ck( PLAYER_WORK *w ) ;
static int cmd_night( PLAYER_WORK *w ) ;
static int cmd_psyco( PLAYER_WORK *w ) ;
static int cmd_psy_hand( PLAYER_WORK *w ) ;
static int cmd_crush( PLAYER_WORK *w ) ;
static int cmd_devil( PLAYER_WORK *w ) ;
static int cmd_press( PLAYER_WORK *w ) ;
static int cmd_wnee( PLAYER_WORK *w ) ;
static int cmd_provoke( PLAYER_WORK *w ) ;
static void pl0a_sp00( PLAYER_WORK *w ) ;
static void pl0a_sp03( PLAYER_WORK *w ) ;
static void pl0a_sp02( PLAYER_WORK *w ) ;
static void pl0a_sp05( PLAYER_WORK *w ) ;
static void pl0a_sp06( PLAYER_WORK *w ) ;
static void pl0a_sp07( PLAYER_WORK *w ) ;
static void pl0a_sp08( PLAYER_WORK *w ) ;
static void pl0a_sp09( PLAYER_WORK *w ) ;
static void pl0a_sp0a( PLAYER_WORK *w ) ;
static void pl0a_sp0b( PLAYER_WORK *w ) ;
static void pl0a_sp0c( PLAYER_WORK *w ) ;
static void pl0a_sp0e( PLAYER_WORK *w ) ;
static void pl0a_sp000( PLAYER_WORK *w ) ;
static void pl0a_sp001( PLAYER_WORK *w ) ;
static void pl0a_sp002( PLAYER_WORK *w ) ;
static void pl0a_unused( PLAYER_WORK *w ) ;
static void pl0a_unused0( PLAYER_WORK *w ) ;
static void pl0a_unused1( PLAYER_WORK *w ) ;
static void pl0a_sp020( PLAYER_WORK *w ) ;
static void pl0a_sp030( PLAYER_WORK *w ) ;
static void pl0a_sp031( PLAYER_WORK *w ) ;
static void pl0a_sp032( PLAYER_WORK *w ) ;
static void pl0a_sp033( PLAYER_WORK *w ) ;
static void pl0a_sp034( PLAYER_WORK *w ) ;
static void pl0a_sp035( PLAYER_WORK *w ) ;
static void pl0a_sp050( PLAYER_WORK *w ) ;
static void pl0a_sp051( PLAYER_WORK *w ) ;
static void pl0a_sp052( PLAYER_WORK *w ) ;
static void pl0a_sp053( PLAYER_WORK *w ) ;
static void pl0a_sp060( PLAYER_WORK *w ) ;
static void pl0a_sp061( PLAYER_WORK *w ) ;
static void pl0a_sp062( PLAYER_WORK *w ) ;
static void pl0a_sp063( PLAYER_WORK *w ) ;
static void pl0a_sp064( PLAYER_WORK *w ) ;
static void pl0a_sp065( PLAYER_WORK *w ) ;
static void pl0a_sp066( PLAYER_WORK *w ) ;
static void pl0a_sp067( PLAYER_WORK *w ) ;
static void pl0a_sp068( PLAYER_WORK *w ) ;
static void pl0a_sp069( PLAYER_WORK *w ) ;
static void pl0a_sp070( PLAYER_WORK *w ) ;
static void pl0a_sp071( PLAYER_WORK *w ) ;
static void pl0a_sp072( PLAYER_WORK *w ) ;
static void pl0a_sp073( PLAYER_WORK *w ) ;
static void pl0a_sp080( PLAYER_WORK *w ) ;
static void pl0a_sp081( PLAYER_WORK *w ) ;
static void pl0a_sp082( PLAYER_WORK *w ) ;
static void pl0a_sp083( PLAYER_WORK *w ) ;
static void pl0a_sp084( PLAYER_WORK *w ) ;
static void pl0a_sp085( PLAYER_WORK *w ) ;
static void pl0a_sp086( PLAYER_WORK *w ) ;
static void pl0a_sp090( PLAYER_WORK *w ) ;
static void pl0a_sp091( PLAYER_WORK *w ) ;
static void pl0a_sp0a0( PLAYER_WORK *w ) ;
static void pl0a_sp0a1( PLAYER_WORK *w ) ;
static void pl0a_sp0a2( PLAYER_WORK *w ) ;
static void pl0a_sp0a3( PLAYER_WORK *w ) ;
static void pl0a_sp0b0( PLAYER_WORK *w ) ;
static void pl0a_sp0b1( PLAYER_WORK *w ) ;
static void pl0a_sp0b2( PLAYER_WORK *w ) ;
static void pl0a_sp0b3( PLAYER_WORK *w ) ;
static void pl0a_sp0b4( PLAYER_WORK *w ) ;
static void pl0a_sp0b5( PLAYER_WORK *w ) ;
static void pl0a_sp0b6( PLAYER_WORK *w ) ;
static void pl0a_sp0b7( PLAYER_WORK *w ) ;
static void pl0a_sp0b9( PLAYER_WORK *w ) ;
static void pl0a_sp0c0( PLAYER_WORK *w ) ;
static void pl0a_sp0c1( PLAYER_WORK *w ) ;
static void pl0a_sp0c2( PLAYER_WORK *w ) ;
static void pl0a_sp0c3( PLAYER_WORK *w ) ;
static void pl0a_sp0e0( PLAYER_WORK *w ) ;
static void pl0a_sp0e1( PLAYER_WORK *w ) ;
static void pl0a_sp0e2( PLAYER_WORK *w ) ;
static void pl0a_sp0e3( PLAYER_WORK *w ) ;
static void pl0a_sp0e4( PLAYER_WORK *w ) ;
static void pl0a_sp0e5( PLAYER_WORK *w ) ;
static void pl0a_nage_int( PLAYER_WORK *w ) ;
static void pl0a_nage_mov( PLAYER_WORK *w ) ;
static void nage_dead( PLAYER_WORK *w ) ;
static void dead_mv00( PLAYER_WORK *w ) ;
static void nage_death( PLAYER_WORK *w ) ;
static void death_mv00( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl0a_init( PLAYER_WORK *w )
{
	efct0a_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0a_win( PLAYER_WORK *w )
{
	static void ( *pl0a_win_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_win0,
		pl0a_win1,
		pl0a_win2,
		pl0a_win3,
	} ;

	pl0a_win_tbl[w->routine_3]( w ) ;
}

static void pl0a_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0a_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
}

/* the pose, by the win's kind */
static void pl0a_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 0, 1, 2 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
	pl_at_mv_x( w ) ;
}

static void pl0a_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
	pl_at_mv_x( w ) ;
}

/****************************************************************/
/*			The entrances: his own, and against three others	*/
/****************************************************************/
void pl0a_appear( PLAYER_WORK *w )
{
	static void ( *pl0a_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_app_int,
		pl0a_app_mov,
	} ;

	pl0a_appear_tbl[w->routine_3]( w ) ;
}

/* which one, by the opponent */
static void pl0a_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	PL0A_LW( w )->entry_step = 0 ;
	if( em->pl_type == PL_GEESE ){
		w->type = 1 ;
		pl0a_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_IORI ){
		w->type = 2 ;
		pl0a_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_RUGAL ){
		w->type = 3 ;
		pl0a_app_mov( w ) ;
		return ;
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->type = 0 ;
	pl0a_app_mov( w ) ;
}

static void pl0a_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
		type00_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

/* his own: a voice, and his cape thrown off */
static void type00_app( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ty00_app00,
		ty00_app01,
		ty00_app02,
		ty00_app03,
	} ;

	tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void ty00_app00( PLAYER_WORK *w )
{
	PL0A_LW( w )->entry_step ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* against character 25, only once it is ready */
static void ty00_app01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	if( em->pl_type == PL_RUGAL && !em->timer1 ) return ;
	PL0A_LW( w )->entry_step ++ ;
	if( Rnd() & 1 ){
		pl_speech( w, 0 ) ;
		w->timer0 = 84 ;
	}
	else {
		pl_speech( w, 1 ) ;
		w->timer0 = 138 ;
	}
}

static void ty00_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL0A_LW( w )->entry_step ++ ;
		pl_char_set( w, 0, 84 ) ;
	}
}

static void ty00_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pls0a_set( w, 1, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* against character 22: effects in a row as he waits for the other */
static void type01_app( PLAYER_WORK *w )
{
	static void ( *type01_app_tbl[] )( PLAYER_WORK *w ) = {
		ty01_app00,
		ty01_app01,
		ty01_app02,
		ty01_app03,
	} ;

	type01_app_tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void ty01_app00( PLAYER_WORK *w )
{
	PL0A_LW( w )->entry_step ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void ty01_app01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL0A_LW( w )->entry_step ++ ;
}

static void ty01_app02( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( em->timer1 ){
		ef_phit_spe_set( w, 26, 0 ) ;
#ifdef CVS2_REV2
		Vib_req( w->pl_id, 4 ) ;
#endif
		pl_char_set( w, 0, 82 ) ;
		PL0A_LW( w )->entry_step ++ ;
		w->timer0 = 8 ;
	}
}

static void ty01_app03( PLAYER_WORK *w )
{
	static Sint16 pos_tbl[8 * 2] = {
		14, 89,
		45, 85,
		28, 74,
		17, 54,
		35, 40,
		18, 61,
		47, 59,
		29, 82,
	} ;

	if( w->timer0 ){
		w->timer0 -- ;
		ef_phit_spe_set( w, pos_tbl[w->timer0 * 2], pos_tbl[w->timer0 * 2 + 1] ) ;
	}
	pl_suki_move( w ) ;
}

/* against character 17: he comes in from the side and leaps to his place */
static void type02_app( PLAYER_WORK *w )
{
	static void ( *type02_app_tbl[] )( PLAYER_WORK *w ) = {
		ty02_app00,
		ty02_app01,
		ty02_app02,
		ty02_app03,
		ty02_app04,
		ty02_app05,
		ty02_app06,
	} ;

	type02_app_tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void ty02_app00( PLAYER_WORK *w )
{
	PL0A_LW( w )->entry_step ++ ;
	w->scr_stop_req = 1 ;
	pl_char_set( w, 0, 83 ) ;
	if( !w->pl_id ) w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l + 0xb00000 ;
	else w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l - 0xb00000 ;
	w->chr_dir ^= 1 ;
	w->timer1 = 0 ;
}

static void ty02_app01( PLAYER_WORK *w )
{
	if( !w->pl_id ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL0A_LW( w )->entry_step ++ ;
	w->timer0 = pl_speech( w, 0 ) ;
}

static void ty02_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL0A_LW( w )->entry_step ++ ;
		w->timer1 = 1 ;
		w->timer0 = 30 ;
	}
}

static void ty02_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL0A_LW( w )->entry_step ++ ;
		pl_char_set( w, 2, 21 ) ;
	}
}

static void ty02_app04( PLAYER_WORK *w )
{
	int x ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		PL0A_LW( w )->entry_step ++ ;
		pl_char_set( w, 2, 22 ) ;
		x = pl_init_pos_tbl[w->pl_id].x.l - w->xyz.x.l ;
		x = x / 48 ;
		w->rate_x = x ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void ty02_app05( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
		PL0A_LW( w )->entry_step ++ ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 23 ) ;
		w->scr_stop_req = 0 ;
	}
}

static void ty02_app06( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl0a_atck( PLAYER_WORK *w )
{
	static void ( *pl0a_np_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_nml_p00,
		pl_atck_move,
	} ;
	static void ( *pl0a_nk_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_nml_k00,
		pl_atck_move,
	} ;
	static void ( *pl0a_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sit_p00,
		pl_atck_move,
	} ;
	static void ( *pl0a_sk_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sit_k00,
		pl_atck_move,
		pl0a_sit_k02,
		pl0a_sit_k03,
		pl_atck_move,
	} ;
	static void ( *pl0a_jatck_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_jatck00,
		pl0a_jatck01,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) pl0a_np_tbl[w->routine_3]( w ) ;
		else pl0a_nk_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 1 ){
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) pl0a_sp_tbl[w->routine_3]( w ) ;
		else pl0a_sk_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 2 ) pl0a_jatck_tbl[w->routine_3]( w ) ;
}

/* the punches, near or far */
static void pl0a_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 40 ) chr_no = 0 ;
		else chr_no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 48 ) chr_no = 2 ;
		else chr_no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 56 ) chr_no = 4 ;
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* the kicks, near or far */
static void pl0a_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 50 ) chr_no = 6 ;
		else chr_no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 50 ) chr_no = 8 ;
		else chr_no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 50 ) chr_no = 10 ;
		else chr_no = 11 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl0a_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks: the heavy one slides */
static void pl0a_sit_k00( PLAYER_WORK *w )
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
		w->routine_3 = 2 ;
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl0a_sit_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = -0xe0000 ;
		w->rate_gx = 0x8000 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0a_sit_k03( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( !w->rate_x ){
		w->routine_3 ++ ;
		pl_rate_clr_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* a second attack in the same jump, once the button is pressed */
static void pl0a_jatck00( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->pl_enemy_flag == 0 && w->cg_type == 0 ){
		if( w->chain_sw & KEY_MP || w->pl_sw_buff.on & KEY_MP ){
			w->routine_3 ++ ;
			pl_atck_nml( w, 30 ) ;
			return ;
		}
	}
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl0a_jatck01( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl0a_jatck_set( PLAYER_WORK *w )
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
				w->atck_status = 2 ;
				w->routine_0 = PL_FIGHT ;
				w->routine_1 = 0 ;
				w->routine_2 = 5 ;
				w->routine_3 = 0 ;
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
void pl0a_special_ck( PLAYER_WORK *w )
{
	if( cmd_psyco( w ) ) return ;
	if( cmd_night( w ) ) return ;
	if( cmd_warp_LL_ck( w ) ) return ;
	if( cmd_warp_CL_ck( w ) ) return ;
	if( cmd_warp_CR_ck( w ) ) return ;
	if( cmd_warp_RR_ck( w ) ) return ;
	if( cmd_psy_hand( w ) ) return ;
	if( cmd_devil( w ) ) return ;
	if( cmd_press( w ) ) return ;
	if( cmd_crush( w ) ) return ;
	if( cmd_wnee( w ) ) return ;
	if( cmd_provoke( w ) ) return ;
	if( cmd_gc0a_ck( w ) ) return ;
}

/* the EX move */
int cmd_gc0a_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Bison Warp, before or behind, by three buttons */
static int cmd_warp_LL_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_421k_check( w, cw ) != 1 || cmd_KK_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_warp_CL_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_421p_check( w, cw ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_warp_CR_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_623p_check( w, cw ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_warp_RR_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[13] ;

	if( cmd_623k_check( w, cw ) != 1 || cmd_KK_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Knee Press Nightmare */
static int cmd_night( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( chg_4646k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Final Psycho Crusher, level 3 only */
static int cmd_psyco( PLAYER_WORK *w )
{
	if( chg_4646p_check( w, &w->com_w[14] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Shot */
static int cmd_psy_hand( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Crusher */
static int cmd_crush( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( chg_46p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Somersault Skull Diver */
static int cmd_devil( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( chg_28p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Head Press */
static int cmd_press( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( chg_28k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Double Knee Press */
static int cmd_wnee( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( chg_46k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether a move can be cancelled						*/
/****************************************************************/
int em0a_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 1 :
	case 3 :
	case 4 :
	case 5 :
	case 7 :
	case 8 :
	case 9 :
	case 13 :
		if( w->jump_flag == 0 ) return 1 ;
	case 10 :
	case 11 :
		break ;
	case 6 :
		if( w->jump_flag == 0 ) return em_super_ck( w ) ;
		break ;
	case 14 :
		if( w->jump_flag == 0 ) return em_super3_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves, the computer's the same			*/
/****************************************************************/
void pl0a_special( PLAYER_WORK *w )
{
	static void ( *pl0a_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp00,
		pl0a_sp03,
		pl0a_sp02,
		pl0a_sp03,
		pl0a_sp03,
		pl0a_sp05,
		pl0a_sp06,
		pl0a_sp07,
		pl0a_sp08,
		pl0a_sp09,
		pl0a_sp0a,
		pl0a_sp0b,
		pl0a_sp0c,
		pl0a_sp03,
		pl0a_sp0e,
	} ;

	pl0a_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Double Knee Press									*/
/*==============================================================*/
static void pl0a_sp00( PLAYER_WORK *w )
{
	static void ( *pl0a_sp00_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp000,
		pl0a_sp001,
		pl0a_sp002,
		pl_suki_move,
	} ;

	pl0a_sp00_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp000( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

/* off the ground, by the button's strength */
static void pl0a_sp001( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0x60000, -0x1800, 0x18000, -0x3000,
		0x90000, -0x2000, 0x20000, -0x3000,
		0xb0000, -0x2800, 0x28000, -0x3000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		rate_x_dir( w ) ;
	}
}

static void pl0a_sp002( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			A move no command starts							*/
/*==============================================================*/
static void pl0a_unused( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0a_unused0,
		pl0a_unused1,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0a_unused0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	if( w->atck_level == 0 ) no = 2 ;
	else no = 4 ;
	pl_char_set( w, 2, no ) ;
}

static void pl0a_unused1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0a_sp02( PLAYER_WORK *w )
{
	static void ( *pl0a_sp02_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp020,
		pl_suki_move,
	} ;

	pl0a_sp02_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 6 ) ;
}

/*==============================================================*/
/*			Bison Warp: he fades out, and back in by the other	*/
/*==============================================================*/
static void pl0a_sp03( PLAYER_WORK *w )
{
	static void ( *pl0a_sp03_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp030,
		pl0a_sp031,
		pl0a_sp032,
		pl0a_sp033,
		pl0a_sp034,
		pl0a_sp035,
	} ;

	w->pl_oshi_prio = 1 ;
	pl0a_sp03_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp030( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
#ifdef CVS2_REV2
	PL0A_LW( w )->warp_alpha = 10 ;
#else
	PL0A_LW( w )->warp_alpha = 1.0f ;
#endif
	pl_char_set( w, 2, 59 ) ;
	pl_at_mv_x( w ) ;
}

static void pl0a_sp031( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		pls0a_set( w, 2, 0 ) ;
		pls0a_set( w, 2, 1 ) ;
	}
}

/* fading out, then to his new place: by the screen's edge, or past the opponent */
static void pl0a_sp032( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
#ifdef CVS2_REV2
	if( PL0A_LW( w )->warp_alpha > 0 ){
		PL0A_LW( w )->warp_alpha = PL0A_LW( w )->warp_alpha - 1 ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL0A_LW( w )->warp_alpha / 10.0f ;
	}
#else
	if( PL0A_LW( w )->warp_alpha > 0.0f ){
		PL0A_LW( w )->warp_alpha = PL0A_LW( w )->warp_alpha - 0.1f ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL0A_LW( w )->warp_alpha ;
	}
#endif
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 16 ;
		w->col.a = 0.0f ;
		switch( w->pl_sp_kind ){
		case 1 :
			if( w->chr_dir ) w->xyz.x.w.h = scroll_work.pl_limit_l - 64 ;
			else w->xyz.x.w.h = scroll_work.pl_limit_r + 64 ;
			break ;
		case 3 :
			if( w->chr_dir ) w->xyz.x.w.h -= 96 ;
			else w->xyz.x.w.h += 96 ;
			break ;
		case 4 :
			if( w->chr_dir ) w->xyz.x.w.h += 96 ;
			else w->xyz.x.w.h -= 96 ;
			break ;
		case 13 :
			if( w->chr_dir ) w->xyz.x.w.h = scroll_work.pl_limit_r + 64 ;
			else w->xyz.x.w.h = scroll_work.pl_limit_l - 64 ;
			break ;
		default :
			break ;
		}
		if( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) w->chr_dir = 1 ;
		else w->chr_dir = 0 ;
		pl_char_set( w, 2, 60 ) ;
		pl_at_mv_x( w ) ;
	}
}

static void pl0a_sp033( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_3 ++ ;
}

static void pl0a_sp034( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	if( PL0A_LW( w )->warp_alpha < 10 ){
		PL0A_LW( w )->warp_alpha = PL0A_LW( w )->warp_alpha + 1 ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL0A_LW( w )->warp_alpha / 10.0f ;
	}
	else {
		w->routine_3 ++ ;
		w->draw_type = 0 ;
		w->col.a = 1.0f ;
	}
#else
	if( PL0A_LW( w )->warp_alpha < 1.0f ){
		PL0A_LW( w )->warp_alpha = PL0A_LW( w )->warp_alpha + 0.1f ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL0A_LW( w )->warp_alpha ;
	}
	else {
		w->routine_3 ++ ;
		w->draw_type = 0 ;
	}
#endif
}

static void pl0a_sp035( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Psycho Crusher										*/
/*==============================================================*/
static void pl0a_sp05( PLAYER_WORK *w )
{
	static void ( *pl0a_sp05_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp050,
		pl0a_sp051,
		pl0a_sp052,
		pl0a_sp053,
	} ;

	pl0a_sp05_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp050( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_rate_clr( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

/* off, with its speed, time and hits by the button's strength */
static void pl0a_sp051( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { -0x50000, -0x70000, -0x90000 } ;
	static Sint16 time_tbl[3] = { 32, 64, 96 } ;
	static Sint16 hit_tbl[3] = { 3, 3, 3 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->no_hit_back = 1 ;
		w->pl_oshi_flag = 0 ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = 0 ;
		w->timer0 = time_tbl[w->atck_level] ;
		w->timer1 = hit_tbl[w->atck_level] ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

/* till its hits are done, it reaches the opponent or its time runs out */
static void pl0a_sp052( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		if( -- w->timer1 == 0 ) w->no_hit_flag = 1 ;
	}
	if( w->kabe_flag - w->chr_dir == 1 || w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		w->pl_oshi_flag = 1 ;
		pl_char_set( w, 2, 10 ) ;
		if( w->chr_dir ) w->rate_gx = -w->rate_gx ;
	}
}

static void pl0a_sp053( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_rate_clr( w ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Knee Press Nightmare								*/
/*==============================================================*/
static void pl0a_sp06( PLAYER_WORK *w )
{
	static void ( *pl0a_sp06_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp060,
		pl0a_sp061,
		pl0a_sp062,
		pl0a_sp063,
		pl0a_sp064,
		pl0a_sp065,
		pl0a_sp066,
		pl0a_sp067,
		pl0a_sp068,
		pl0a_sp069,
		pl_suki_move,
	} ;

	pl0a_sp06_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp060( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
	combo_calc( w ) ;
}

static void pl0a_sp061( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -28, 53 ) ;
	}
}

static void pl0a_sp062( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the first knee */
static void pl0a_sp063( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x70000, 0x4000, 0x20000, -0x4000,
		-0x70000, 0x4000, 0x20000, -0x4000,
		-0x70000, 0x4000, 0x20000, -0x4000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* the second, as he lands */
static void pl0a_sp064( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x90000, 0x1000, 0x20000, -0x4000,
		-0x90000, 0x1000, 0x20000, -0x4000,
		-0x90000, 0x1000, 0x20000, -0x4000,
	} ;

	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, w->atck_level + 14 ) ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* landed: what follows, by the button's strength */
static void pl0a_sp065( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( land_pos_ck( w ) == 1 ){
			land_pos_set( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_land_sd( w ) ;
			w->jump_flag = 0 ;
			switch( w->atck_level ){
			case 0 :
				w->routine_3 = 10 ;
				pl_char_set( w, 2, 17 ) ;
				break ;
			case 1 :
				w->routine_3 ++ ;
				w->sit_grd_req = 1 ;
				pl_char_set( w, 2, 18 ) ;
				break ;
			case 2 :
				w->routine_3 = 8 ;
				w->jump_flag = 1 ;
				pl_char_set( w, 2, 19 ) ;
				w->rate_x = -0x8000 ;
				if( w->chr_dir ) w->rate_x = -w->rate_x ;
				break ;
			}
		}
	}
}

static void pl0a_sp066( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0x4000 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0a_sp067( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 = 10 ;
	}
}

/* the heavy one's last leap */
static void pl0a_sp068( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = 0x24000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x5000 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0a_sp069( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			Somersault Skull Diver								*/
/*==============================================================*/
static void pl0a_sp07( PLAYER_WORK *w )
{
	static void ( *pl0a_sp07_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp070,
		pl0a_sp071,
		pl0a_sp072,
		pl0a_sp073,
		pl_suki_move,
	} ;

	pl0a_sp07_tbl[w->routine_3]( w ) ;
}

/* the computer comes down after a time by its level */
static void pl0a_sp070( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 21 ) ;
	PL0A_LW( w )->diver_drop_flag = 0 ;
	PL0A_LW( w )->turn_flag = 0 ;
	if( w->pl_enemy_flag ){
		switch( w->em_r_buff2 & 15 ){
		case 1 :
			w->timer0 = 10 ;
			break ;
		case 2 :
			w->timer0 = 24 ;
			break ;
		default :
			w->timer0 = 0xff ;
			break ;
		}
	}
}

/* the leap, to above the opponent */
static void pl0a_sp071( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	int rate ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 22 ) ;
		pl_jump_sd( w ) ;
		rate = em->xyz.x.l - w->xyz.x.l ;
		rate = rate / 80 * 24 / 16 ;
		w->rate_x = rate ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
	}
}

/* up, till a button (or the computer's time) sends him down at the opponent */
static void pl0a_sp072( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		return ;
	}
	pl_char_move( w ) ;
	if( w->xyz.y.w.h >= w->land_pos + 64 ){
		if( !w->pl_enemy_flag ){
			if( w->pl_sw_buff.trg & KEY_PUNCH ) PL0A_LW( w )->diver_drop_flag = 1 ;
		}
		else if( !w->timer0 -- ) PL0A_LW( w )->diver_drop_flag = 1 ;
	}
	if( PL0A_LW( w )->diver_drop_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 24 ) ;
		if( w->xyz.x.w.h < em->xyz.x.w.h ) w->chr_dir = 0 ;
		else w->chr_dir = 1 ;
		w->rate_x = -0x50000 ;
		w->rate_gx = 0x2000 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* down, steered by the stick, turning to the opponent once near the floor */
static void pl0a_sp073( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->chr_dir ^= 1 ;
	}
	if( !w->cg_type ){
		if( w->atck_lever & KEY_FORWARD ){
			if( !w->chr_dir ) w->rate_x = -0x30000 ;
			else w->rate_x = 0x30000 ;
		}
		if( w->atck_lever & KEY_BACK ){
			if( !w->chr_dir ) w->rate_x = 0x30000 ;
			else w->rate_x = -0x30000 ;
		}
	}
	if( !PL0A_LW( w )->turn_flag && w->xyz.y.w.h < w->land_pos + 64 ){
		PL0A_LW( w )->turn_flag = 1 ;
		if( w->xyz.x.w.h < em->xyz.x.w.h ) w->chr_dir = 0 ;
		else w->chr_dir = 1 ;
	}
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		w->chr_dir ^= 1 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			Head Press: a leap onto the opponent's head			*/
/*==============================================================*/
static void pl0a_sp08( PLAYER_WORK *w )
{
	static void ( *pl0a_sp08_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp080,
		pl0a_sp081,
		pl0a_sp082,
		pl0a_sp083,
		pl0a_sp084,
		pl0a_sp085,
		pl0a_sp086,
		pl_suki_move,
	} ;

	pl0a_sp08_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp080( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 21 ) ;
	PL0A_LW( w )->press_drop_flag = 0 ;
	PL0A_LW( w )->unk_3d3 = 0 ;
	if( w->pl_enemy_flag ){
		if( ( w->em_r_buff2 & 15 ) == 1 ) w->timer0 = 32 ;
		else w->timer0 = 0xff ;
	}
}

static void pl0a_sp081( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	int rate ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 22 ) ;
		pl_jump_sd( w ) ;
		rate = em->xyz.x.l - w->xyz.x.l ;
		rate = rate / 40 * 15 / 16 ;
		w->rate_x = rate ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl0a_sp082( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		return ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
}

/* coming down, till it lands on the opponent */
static void pl0a_sp083( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		return ;
	}
	if( w->hit_flag ){
		w->routine_3 ++ ;
		em->hs_timer = 16 ;
		pl_char_set( w, 2, 30 ) ;
	}
}

/* the bounce off the head, back or forward by the stick */
static void pl0a_sp084( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x5000 ;
		if( w->atck_lever & KEY_FORWARD ){
			w->rate_x = 0x80000 ;
			w->rate_gx = -0x5000 ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		if( w->atck_lever & KEY_BACK ){
			w->rate_x = -0x80000 ;
			w->rate_gx = 0x5000 ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		pl_char_set( w, 2, 31 ) ;
	}
}

/* up again, steered, till a button (or the computer's time) sends him down at the opponent */
static void pl0a_sp085( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->atck_lever & KEY_FORWARD ){
		if( !w->chr_dir ) w->rate_x = -0x40000 ;
		else w->rate_x = 0x40000 ;
	}
	if( w->atck_lever & KEY_BACK ){
		if( !w->chr_dir ) w->rate_x = 0x40000 ;
		else w->rate_x = -0x40000 ;
	}
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		return ;
	}
	pl_char_move( w ) ;
	if( w->xyz.y.w.h >= w->land_pos + 64 ){
		if( !w->pl_enemy_flag ){
			if( w->pl_sw_buff.trg & KEY_PUNCH ) PL0A_LW( w )->press_drop_flag = 1 ;
		}
		else if( !w->timer0 -- ) PL0A_LW( w )->press_drop_flag = 1 ;
	}
	if( PL0A_LW( w )->press_drop_flag && !w->cg_type ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 32 ) ;
		w->chr_dir = em->chr_dir ^ 1 ;
	}
}

static void pl0a_sp086( PLAYER_WORK *w )
{
	if( w->atck_lever & KEY_FORWARD ){
		if( !w->chr_dir ) w->rate_x = -0x40000 ;
		else w->rate_x = 0x40000 ;
	}
	if( w->atck_lever & KEY_BACK ){
		if( !w->chr_dir ) w->rate_x = 0x40000 ;
		else w->rate_x = -0x40000 ;
	}
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			Psycho Shot											*/
/*==============================================================*/
static void pl0a_sp09( PLAYER_WORK *w )
{
	static void ( *pl0a_sp09_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp090,
		pl0a_sp091,
		pl_suki_move,
	} ;

	pl0a_sp09_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp090( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 35 ) ;
}

static void pl0a_sp091( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl0a_set( w ) ;
	}
}

/*==============================================================*/
/*			A dash and a blow, no command starts it				*/
/*==============================================================*/
static void pl0a_sp0a( PLAYER_WORK *w )
{
	static void ( *pl0a_sp0a_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp0a0,
		pl0a_sp0a1,
		pl0a_sp0a2,
		pl0a_sp0a3,
	} ;

	pl0a_sp0a_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp0a0( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x80000, 0x3800,
		-0xa0000, 0x4000,
		-0xc0000, 0x4800,
	} ;
	static Uint8 time_tbl[] = { 12, 19, 26 } ;

	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	w->timer0 = time_tbl[w->atck_level] ;
	pl_char_set( w, 2, w->atck_level + 38 ) ;
	CpSnd_pl_vo_Req( w, 6 ) ;
	CpSnd_cm_vo_Req( w, 61 ) ;
}

/* till its time runs out or it nears the opponent */
static void pl0a_sp0a1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x40000, 0x1000,
		-0x40000, 0x1000,
		-0x40000, 0x1000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ) return ;
	pl_rate_add_x( w ) ;
	if( w->timer0 -- != 0 && w->em_target_dist >= 56 ) return ;
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl0a_sp0a2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 44 ) ;
	}
}

static void pl0a_sp0a3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type & 2 ){
			w->cg_type &= 0xfd ;
			if( !w->chr_dir ) w->xyz.x.w.h -= 32 ;
			else w->xyz.x.w.h += 32 ;
		}
		else if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			A super combo: a dash that grabs, no command		*/
/*			starts it											*/
/*==============================================================*/
static void pl0a_sp0b( PLAYER_WORK *w )
{
	static void ( *pl0a_sp0b_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp0b0,
		pl0a_sp0b1,
		pl0a_sp0b2,
		pl0a_sp0b3,
		pl0a_sp0b4,
		pl0a_sp0b5,
		pl0a_sp0b6,
		pl0a_sp0b7,
		pl_suki_move,
		pl0a_sp0b9,
	} ;

	pl0a_sp0b_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp0b0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->pl_oshi_flag = 0 ;
	pl_rate_clr_x( w ) ;
	pl_char_set( w, 2, 47 ) ;
	combo_calc( w ) ;
}

static void pl0a_sp0b1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 19, 63 ) ;
	}
}

static void pl0a_sp0b2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static Sint32 sa_spd_tbl[] = {
	-0x60000, 0x6000,
	-0x78000, 0x7800,
	-0x90000, 0x9000,
} ;

static void pl0a_sp0b3( PLAYER_WORK *w )
{
	static Uint8 time_tbl[] = { 24, 26, 28 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = sa_spd_tbl[w->atck_level * 2] ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		w->timer0 = time_tbl[w->atck_level] ;
	}
}

/* the dash: a grab if it hits, a leap back if it is blocked, a stop as its time runs out */
static void pl0a_sp0b4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->hit_flag ){
		if( w->hit_flag < 0 ){
			w->routine_3 = 7 ;
			pl_char_set( w, 2, 53 ) ;
			w->jump_flag = 1 ;
			w->rate_x = 0x14000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x5000 ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_sd_stop( w ) ;
		}
		else {
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_char_set( w, 2, w->atck_level + 48 ) ;
			land_pos_set( em ) ;
			ok_catch( w ) ;
			CpSnd_pl_vo_Req( w, 29 ) ;
			pl_tight_sd( em ) ;
			pl_down4_sd( w ) ;
			CpSnd_cm_vo_Req( em, 21 ) ;
			catch_hosei1( w ) ;
			em->rate_x = -0x8000 ;
			em->rate_gx = 0 ;
			if( w->chr_dir ) em->rate_x = -em->rate_x ;
		}
	}
	else if( w->timer0 -- == 0 || w->kabe_flag - w->chr_dir == 1 ){
		w->routine_3 = 9 ;
		pl_char_set( w, 2, 52 ) ;
		w->rate_gx = sa_spd_tbl[w->atck_level * 2 + 1] ;
		if( w->chr_dir ) w->rate_gx = -w->rate_gx ;
		pl_sd_stop( w ) ;
	}
}

/* the one grabbed shaken and hit */
static void pl0a_sp0b5( PLAYER_WORK *w )
{
	static Sint16 heart_buru_t[] = { 4, -4, 2, -2 } ;
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add_x( em ) ;
	w->timer0 ++ ;
	w->timer0 &= 3 ;
	em->xyz.x.w.h += heart_buru_t[w->timer0] ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 33 ) ;
		ef_phit_sup_set( w, -79, 54 ) ;
		pl_tight_sd( em ) ;
		CpSnd_cm_vo_Req( em, 21 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 51 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
	pl_char_move( w ) ;
	catch_hosei1( w ) ;
}

static void pl0a_sp0b6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		catch_out( w, w->atck_level + 75 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->chr_dir ^= 1 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl0a_sp0b7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl0a_sp0b9( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The EX move: a dash and a blow						*/
/*==============================================================*/
static void pl0a_sp0c( PLAYER_WORK *w )
{
	static void ( *pl0a_sp0c_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp0c0,
		pl0a_sp0c1,
		pl0a_sp0c2,
		pl0a_sp0c3,
	} ;

	pl0a_sp0c_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp0c0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = -0x80000 ;
	w->rate_gx = 0x3800 ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	w->timer0 = 12 ;
	pl_char_set( w, 2, 56 ) ;
	CpSnd_pl_vo_Req( w, 6 ) ;
	CpSnd_cm_vo_Req( w, 61 ) ;
}

static void pl0a_sp0c1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ) return ;
	pl_rate_add_x( w ) ;
	if( w->timer0 -- != 0 && w->em_target_dist >= 56 ) return ;
	w->routine_3 ++ ;
	pl_char_set( w, 2, 57 ) ;
	w->rate_x = -0x40000 ;
	w->rate_gx = 0x1000 ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl0a_sp0c2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 58 ) ;
	}
}

static void pl0a_sp0c3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type & 2 ){
			w->cg_type &= 0xfd ;
			if( !w->chr_dir ) w->xyz.x.w.h -= 32 ;
			else w->xyz.x.w.h += 32 ;
		}
		else if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Final Psycho Crusher								*/
/*==============================================================*/
static void pl0a_sp0e( PLAYER_WORK *w )
{
	static void ( *pl0a_sp0e_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp0e0,
		pl0a_sp0e1,
		pl0a_sp0e2,
		pl0a_sp0e3,
		pl0a_sp0e4,
		pl0a_sp0e5,
	} ;

	pl0a_sp0e_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp0e0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	w->jump_flag = 0 ;
	pl_char_set( w, 2, 61 ) ;
	combo_calc( w ) ;
}

static void pl0a_sp0e1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 21, 61 ) ;
	}
}

static void pl0a_sp0e2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl0a_sp0e3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->no_hit_back = 1 ;
		w->pl_oshi_flag = 0 ;
		w->rate_x = -0x90000 ;
		w->rate_gx = 0 ;
		w->timer0 = 96 ;
		w->timer1 = 9 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

static void pl0a_sp0e4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		if( -- w->timer1 == 0 ) w->no_hit_flag = 1 ;
	}
	if( w->kabe_flag - w->chr_dir == 1 || w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		w->pl_oshi_flag = 1 ;
		pl_char_set( w, 2, 62 ) ;
	}
}

static void pl0a_sp0e5( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_rate_clr( w ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/****************************************************************/
/*			The throws, the computer's the same: one thrown,	*/
/*			and a hold he hits									*/
/****************************************************************/
void pl0a_nage( PLAYER_WORK *w )
{
	static void ( *pl0a_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_nage_int,
		pl0a_nage_mov,
	} ;

	pl0a_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl0a_nage_int( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	PL0A_LW( w )->entry_step = 0 ;
	if( !w->nage_status ){
		w->type = 0 ;
		no = 54 ;
	}
	else {
		w->type = 1 ;
		no = 55 ;
	}
	pl_char_set( w, 2, no ) ;
	w->chr_dir ^= 1 ;
}

static void pl0a_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl0a_nage_mov_tbl[] )( PLAYER_WORK *w ) = {
		nage_dead,
		nage_death,
	} ;

	pl0a_nage_mov_tbl[w->type]( w ) ;
}

static void nage_dead( PLAYER_WORK *w )
{
	static void ( *nage_dead_tbl[] )( PLAYER_WORK *w ) = {
		dead_mv00,
	} ;

	nage_dead_tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void dead_mv00( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		catch_out( w, 22 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->chr_dir ^= 1 ;
	}
	pl_suki_move( w ) ;
}

static void nage_death( PLAYER_WORK *w )
{
	static void ( *nage_death_tbl[] )( PLAYER_WORK *w ) = {
		death_mv00,
	} ;

	nage_death_tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void death_mv00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		catch_out( w, 23 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->chr_dir ^= 1 ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		ef_phit_set( w, -87, 23 ) ;
		catch_dm_calc( w, 73 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		ef_phit_set( w, -61, 122 ) ;
		catch_dm_calc( w, 74 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

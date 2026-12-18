/* Vega (character 08): his win poses, entrances, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. His claw and mask can be lost. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl08_def.h"

static void pl08_win0( PLAYER_WORK *w ) ;
static void pl08_win1( PLAYER_WORK *w ) ;
static void pl08_win2( PLAYER_WORK *w ) ;
static void type0_win( PLAYER_WORK *w ) ;
static void type3_win( PLAYER_WORK *w ) ;
static void type4_win( PLAYER_WORK *w ) ;
static void type3_win00( PLAYER_WORK *w ) ;
static void type3_win01( PLAYER_WORK *w ) ;
static void type3_win02( PLAYER_WORK *w ) ;
static void type3_win03( PLAYER_WORK *w ) ;
static void pl08_app_int( PLAYER_WORK *w ) ;
void pl08_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void type02_app( PLAYER_WORK *w ) ;
static void type03_app( PLAYER_WORK *w ) ;
static void ty00_app00( PLAYER_WORK *w ) ;
static void ty00_app01( PLAYER_WORK *w ) ;
static void pl08_nml_p00( PLAYER_WORK *w ) ;
static void pl08_nml_k00( PLAYER_WORK *w ) ;
static void pl08_nml_k02( PLAYER_WORK *w ) ;
static void pl08_nml_k03( PLAYER_WORK *w ) ;
static void pl08_nml_k05( PLAYER_WORK *w ) ;
static void pl08_nml_k06( PLAYER_WORK *w ) ;
static void pl08_sit_p00( PLAYER_WORK *w ) ;
static void pl08_sit_k00( PLAYER_WORK *w ) ;
static void pl08_sit_k02( PLAYER_WORK *w ) ;
int cmd_gc08_ck( PLAYER_WORK *w ) ;
static int com_lv3red( PLAYER_WORK *w ) ;
static int com_r_izuna( PLAYER_WORK *w ) ;
static int com_s_scarlet( PLAYER_WORK *w ) ;
static int com_barcelona( PLAYER_WORK *w ) ;
static int com_skyhi( PLAYER_WORK *w ) ;
static int com_rolling( PLAYER_WORK *w ) ;
static int com_scarlet( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static int com_bakuten( PLAYER_WORK *w ) ;
static int com_bakuchu( PLAYER_WORK *w ) ;
static void pl08_sp0( PLAYER_WORK *w ) ;
static void pl08_sp1( PLAYER_WORK *w ) ;
static void pl08_sp2( PLAYER_WORK *w ) ;
static void pl08_sp3( PLAYER_WORK *w ) ;
static void pl08_sp4( PLAYER_WORK *w ) ;
static void pl08_sp5( PLAYER_WORK *w ) ;
static void pl08_sp6( PLAYER_WORK *w ) ;
static void pl08_sp7( PLAYER_WORK *w ) ;
static void pl08_sp8( PLAYER_WORK *w ) ;
static void pl08_sp9( PLAYER_WORK *w ) ;
static void pl08_spa( PLAYER_WORK *w ) ;
static void pl08_spb( PLAYER_WORK *w ) ;
static void pl08_spc( PLAYER_WORK *w ) ;
static void pl08_spe( PLAYER_WORK *w ) ;
static void pl08_suki_sit( PLAYER_WORK *w ) ;
static void r_izuna_set( PLAYER_WORK *w ) ;
static void kabe_jmp_set( PLAYER_WORK *w, Sint32 x ) ;
static void pl08_sp00( PLAYER_WORK *w ) ;
static void pl08_sp10( PLAYER_WORK *w ) ;
static void pl08_sp11( PLAYER_WORK *w ) ;
static void pl08_sp12( PLAYER_WORK *w ) ;
static void kabe_jmp0( PLAYER_WORK *w ) ;
static void kabe_jmp1( PLAYER_WORK *w ) ;
static void kabe_jmp_set_R( PLAYER_WORK *w ) ;
static void kabe_jmp_set_L( PLAYER_WORK *w ) ;
static void kabe_jmp2( PLAYER_WORK *w ) ;
static void kabe_jmp3( PLAYER_WORK *w ) ;
static void pl08_sp20( PLAYER_WORK *w ) ;
static void pl08_sp21( PLAYER_WORK *w ) ;
static void pl08_sp22( PLAYER_WORK *w ) ;
static void pl08_sp23( PLAYER_WORK *w ) ;
static void pl08_sp24( PLAYER_WORK *w ) ;
static void pl08_sp25( PLAYER_WORK *w ) ;
static void pl08_sp2_to_land( PLAYER_WORK *w ) ;
static void izuna_set( PLAYER_WORK *w ) ;
static void barcelona_set( PLAYER_WORK *w ) ;
static void balrog_lever( PLAYER_WORK *w ) ;
static void pl08_sp30( PLAYER_WORK *w ) ;
static void pl08_sp31( PLAYER_WORK *w ) ;
static void pl08_sp32( PLAYER_WORK *w ) ;
static void pl08_sp33( PLAYER_WORK *w ) ;
static void pl08_sp34( PLAYER_WORK *w ) ;
static void pl08_sp35( PLAYER_WORK *w ) ;
static void pl08_sp40( PLAYER_WORK *w ) ;
static void pl08_sp41( PLAYER_WORK *w ) ;
static void pl08_sp42( PLAYER_WORK *w ) ;
static void pl08_sp50( PLAYER_WORK *w ) ;
static void pl08_sp51( PLAYER_WORK *w ) ;
static void pl08_sp52( PLAYER_WORK *w ) ;
static void pl08_sp60( PLAYER_WORK *w ) ;
static void pl08_sp61( PLAYER_WORK *w ) ;
static void pl08_sp62( PLAYER_WORK *w ) ;
static void pl08_sp63( PLAYER_WORK *w ) ;
static void pl08_sp64( PLAYER_WORK *w ) ;
static void pl08_sp65( PLAYER_WORK *w ) ;
static void pl08_sp66( PLAYER_WORK *w ) ;
static void pl08_sp67( PLAYER_WORK *w ) ;
static void pl08_sp68( PLAYER_WORK *w ) ;
static void pl08_sp6_to_land( PLAYER_WORK *w ) ;
static void s_barcelona_set( PLAYER_WORK *w ) ;
static void pl08_sp70( PLAYER_WORK *w ) ;
static void pl08_sp71( PLAYER_WORK *w ) ;
static void pl08_sp72( PLAYER_WORK *w ) ;
static void pl08_sp73( PLAYER_WORK *w ) ;
static void pl08_sp74( PLAYER_WORK *w ) ;
static void pl08_sp75( PLAYER_WORK *w ) ;
static void pl08_sp76( PLAYER_WORK *w ) ;
static void pl08_sp77( PLAYER_WORK *w ) ;
static void pl08_sp78( PLAYER_WORK *w ) ;
static void pl08_sp79( PLAYER_WORK *w ) ;
static void pl08_sp7a( PLAYER_WORK *w ) ;
static void pl08_sp7b( PLAYER_WORK *w ) ;
static void pl08_sp7d( PLAYER_WORK *w ) ;
static void pl08_sp7e( PLAYER_WORK *w ) ;
static void pl08_sp80( PLAYER_WORK *w ) ;
static void pl08_sp81( PLAYER_WORK *w ) ;
static void pl08_sp82( PLAYER_WORK *w ) ;
static void pl08_sp83( PLAYER_WORK *w ) ;
static void pl08_sp84( PLAYER_WORK *w ) ;
static void pl08_sp90( PLAYER_WORK *w ) ;
static void pl08_sp91( PLAYER_WORK *w ) ;
static void pl08_sp92( PLAYER_WORK *w ) ;
static void pl08_sp93( PLAYER_WORK *w ) ;
static void pl08_sp94( PLAYER_WORK *w ) ;
static void pl08_sp95( PLAYER_WORK *w ) ;
static void pl08_sp96( PLAYER_WORK *w ) ;
static void pl08_spa0( PLAYER_WORK *w ) ;
static void pl08_spa1( PLAYER_WORK *w ) ;
static void pl08_spa2( PLAYER_WORK *w ) ;
static void pl08_spa3( PLAYER_WORK *w ) ;
static void pl08_spa4( PLAYER_WORK *w ) ;
static void pl08_spa5( PLAYER_WORK *w ) ;
static void pl08_spa6( PLAYER_WORK *w ) ;
static void pl08_spa7( PLAYER_WORK *w ) ;
static void pl08_spb0( PLAYER_WORK *w ) ;
static void pl08_spb1( PLAYER_WORK *w ) ;
static void pl08_spb2( PLAYER_WORK *w ) ;
static void pl08_spb3( PLAYER_WORK *w ) ;
static void pl08_spb4( PLAYER_WORK *w ) ;
static void pl08_spb5( PLAYER_WORK *w ) ;
static void pl08_spc0( PLAYER_WORK *w ) ;
static void pl08_spc1( PLAYER_WORK *w ) ;
static void pl08_spc2( PLAYER_WORK *w ) ;
static void pl08_spe0( PLAYER_WORK *w ) ;
static void pl08_spe1( PLAYER_WORK *w ) ;
static void pl08_spe2( PLAYER_WORK *w ) ;
static void pl08_nage_int( PLAYER_WORK *w ) ;
static void pl08_nage_mov( PLAYER_WORK *w ) ;
static void nage_bdrop( PLAYER_WORK *w ) ;
static void bdrop_mv00( PLAYER_WORK *w ) ;
static void bdrop_mv01( PLAYER_WORK *w ) ;
static void nage_star( PLAYER_WORK *w ) ;
static void star_mv00( PLAYER_WORK *w ) ;
static void star_mv01( PLAYER_WORK *w ) ;
static void nage_kure( PLAYER_WORK *w ) ;
static void kure_mv00( PLAYER_WORK *w ) ;
static void kure_mv01( PLAYER_WORK *w ) ;
static void nage_kure2( PLAYER_WORK *w ) ;
static void kure2_mv00( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl08_win( PLAYER_WORK *w )
{
	static void ( *pl08_win_tbl[] )( PLAYER_WORK *w ) = {
		pl08_win0,
		pl08_win1,
		pl08_win2,
	} ;

	pl08_win_tbl[w->routine_3]( w ) ;
}

static void pl08_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

/* chooses the pose: one by chance, the second only with his mask on, or the one for a fifth */
static void pl08_win1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( !Sys->slow_timer0 ){
		w->routine_3 ++ ;
		PL08_LW( w )->pose_step = 0 ;
		if( em->pl_sex == 1 ){
			w->type = 4 ;
			return ;
		}
		w->type = Rnd() & 3 ;
		if( w->type == 2 && PL08_LW( w )->mask_flag == 0 ) w->type = 1 ;
		if( w->type == 1 ) efct08_set( w ) ;
	}
}

static void pl08_win2( PLAYER_WORK *w )
{
	static void ( *win_move_tbl[] )( PLAYER_WORK *w ) = {
		type0_win,
		type0_win,
		type0_win,
		type3_win,
		type4_win,
	} ;

	win_move_tbl[w->type]( w ) ;
}

static void type0_win( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL08_LW( w )->pose_step ++ ;
	}
	else score_wait_wait( w ) ;
}

/* the fourth: he leaps at the place the opponent fell */
static void type3_win( PLAYER_WORK *w )
{
	static void ( *type3_win_tbl[] )( PLAYER_WORK *w ) = {
		type3_win00,
		type3_win01,
		type3_win02,
		type3_win03,
	} ;

	type3_win_tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void type3_win00( PLAYER_WORK *w )
{
	PL08_LW( w )->pose_step ++ ;
	pl_char_set( w, 0, 47 ) ;
}

static void type3_win01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint32 dx ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		PL08_LW( w )->pose_step ++ ;
		dx = em->xyz.x.w.h - w->xyz.x.w.h ;
		dx = dx * 0x8000 ;
		dx = dx / 50 ;
		w->rate_x = dx ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x5000 ;
	}
}

static void type3_win02( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		PL08_LW( w )->pose_step ++ ;
	}
}

static void type3_win03( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

static void type4_win( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_set( w, 0, 48 ) ;
		PL08_LW( w )->pose_step ++ ;
	}
	else {
		score_wait_wait( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			pls08_set( w, 0, 0 ) ;
		}
	}
}

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl08_init( PLAYER_WORK *w )
{
	PL08_LW( w )->claw_flag = 1 ;
	PL08_LW( w )->mask_flag = 1 ;
	w->blade_use = 1 ;
	efct08_mask_set( w ) ;
	efct08_nail_set( w ) ;
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl08_appear( PLAYER_WORK *w )
{
	static void ( *pl08_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl08_app_int,
		pl08_app_mov,
	} ;

	pl08_appear_tbl[w->routine_3]( w ) ;
}

/* chooses the entrance by the opponent */
static void pl08_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	PL08_LW( w )->pose_step = 0 ;
	if( em->pl_sex == 1 ){
		w->type = 1 ;
		pl08_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_VEGA || em->pl_type == PL_BISON || em->pl_type == PL_BENIMARU || em->pl_type == PL_KYOSUKE ){
		w->type = 2 ;
		pl08_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_ZANGIEF || em->pl_type == PL_DHALSIM || em->pl_type == PL_HONDA || em->pl_type == PL_BLANKA
	 || em->pl_type == PL_BALROG || em->pl_type == PL_YAMAZAKI || em->pl_type == PL_RAIDEN || em->pl_type == PL_CHANG ){
		w->type = 3 ;
		pl08_app_mov( w ) ;
		return ;
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->type = 0 ;
	pl08_app_mov( w ) ;
}

void pl08_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
		type03_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

static void type00_app( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ty00_app00,
		ty00_app01,
		pl_suki_move,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void ty00_app00( PLAYER_WORK *w )
{
	PL08_LW( w )->pose_step ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void ty00_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	PL08_LW( w )->pose_step ++ ;
	pls08_set( w, 1, 0 ) ;
}

static void type01_app( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_move( w ) ;
		if( Sys->wait_appear_flag ) return ;
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 80 ) ;
	}
	else pl_suki_move( w ) ;
}

static void type02_app( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_move( w ) ;
		if( Sys->wait_appear_flag ) return ;
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			pls08_set( w, 0, 0 ) ;
		}
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

static void type03_app( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 82 ) ;
	}
	else if( !Sys->wait_appear_flag ) pl_suki_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl08_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl08_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl08_nml_k00,
		pl_atck_move,
		pl08_nml_k02,
		pl08_nml_k03,
		pl_suki_move,
		pl08_nml_k05,
		pl08_nml_k06,
		pl_suki_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sit_k00,
		pl_atck_move,
		pl08_sit_k02,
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

/* the punches, near and far; the light ones are others without his claw */
static void pl08_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ){
			no = 0 ;
			if( PL08_LW( w )->claw_flag == 0 ) no = 32 ;
		}
		else {
			no = 1 ;
			if( PL08_LW( w )->claw_flag == 0 ) no = 33 ;
		}
		break ;
	case 1 :
		if( w->em_target_dist < 44 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the kicks, near and far; forward with the middle or heavy, he flips */
static void pl08_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 2 ;
			no = 31 ;
		}
		else if( w->em_target_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 5 ;
			no = 30 ;
		}
		else {
			w->routine_3 = 2 ;
			if( w->em_target_dist < 52 ) no = 10 ;
			else no = 11 ;
		}
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl08_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0xa800 ;
		rate_x_dir( w ) ;
	}
	pl_atck_move( w ) ;
}

static void pl08_nml_k03( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl08_nml_k05( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = 0x50000 ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0x2e000 ;
		w->rate_gy = -0x5400 ;
		rate_x_dir( w ) ;
		if( !w->chr_dir ) w->xyz.x.w.h -= 24 ;
		else w->xyz.x.w.h += 24 ;
	}
}

static void pl08_nml_k06( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* the crouching punches; the light one is another without his claw */
static void pl08_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( !PL08_LW( w )->claw_flag ) pl_atck_nml( w, 34 ) ;
		else pl_atck_nml( w, 12 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 13 ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 14 ) ;
		break ;
	}
}

/* the crouching kicks; the heavy one slides him on */
static void pl08_sit_k00( PLAYER_WORK *w )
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
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x2000 ;
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl08_sit_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type && w->rate_x > 0 ) pl_rate_dir_x( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl08_jatck_set( PLAYER_WORK *w )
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl08_special_ck( PLAYER_WORK *w )
{
	if( com_lv3red( w ) ) return ;
	if( com_r_izuna( w ) ) return ;
	if( com_s_scarlet( w ) ) return ;
	if( com_barcelona( w ) ) return ;
	if( com_skyhi( w ) ) return ;
	if( com_rolling( w ) ) return ;
	if( com_scarlet( w ) ) return ;
	if( com_provoke( w ) ) return ;
	if( com_bakuten( w ) ) return ;
	if( com_bakuchu( w ) ) return ;
	if( cmd_gc08_ck( w ) ) return ;
}

int cmd_gc08_ck( PLAYER_WORK *w )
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

/* the Bloody High Claw, a level 3 only: back held, then forward, back, forward and a punch */
static int com_lv3red( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( !w->blade_use ) return 0 ;
	if( chg_4646p_check( w, cw ) == 1 ){
		if( super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 9 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			w->atck_level = 2 ;
			pl_com_all_clr( w ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Rolling Izuna Drop: down-back held, down-forward, down-back, up and a kick */
static int com_r_izuna( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( chg_1318k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Scarlet Mirage: back held, then forward, back, forward and a kick */
static int com_s_scarlet( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( chg_4646k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Flying Barcelona Attack: down held, then up and a kick */
static int com_barcelona( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( chg_28k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Sky High Claw: down held, then up and a punch */
static int com_skyhi( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( chg_28p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Rolling Crystal Flash: back held, then forward and a punch */
static int com_rolling( PLAYER_WORK *w )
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

/* the Scarlet Terror: down-back held, then forward and a kick */
static int com_scarlet( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( chg_16k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* the Back Slash, two punches together */
static int com_bakuten( PLAYER_WORK *w )
{
	if( cmd_PPP_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Short Back Slash, two kicks together */
static int com_bakuchu( PLAYER_WORK *w )
{
	if( cmd_KKK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Which moves can be cancelled into a super combo		*/
/****************************************************************/
int em08_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 0 :
	case 2 :
	case 3 :
	case 4 :
	case 11 :
	case 12 :
		w->pl_atck_flag = 0 ;
	case 1 :
	case 5 :
		return 1 ;
	case 10 :
		break ;
	case 13 :
		w->pl_sp_kind = 7 ;
	case 6 :
	case 7 :
		w->pl_atck_flag = 0 ;
	case 8 :
		if( w->jump_flag == 0 ) return em_super_ck( w ) ;
		break ;
	case 9 :
#ifdef CVS2_REV2
		if( w->jump_flag == 0 && w->blade_use ) return em_super3_ck( w ) ;
#else
		if( w->jump_flag == 0 ) return em_super3_ck( w ) ;
#endif
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl08_special( PLAYER_WORK *w )
{
	static void ( *pl08_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp0,
		pl08_sp1,
		pl08_sp2,
		pl08_sp3,
		pl08_sp4,
		pl08_sp5,
		pl08_sp6,
		pl08_sp7,
		pl08_sp8,
		pl08_sp9,
		pl08_spa,
		pl08_spb,
		pl08_spc,
		pl08_sp2,
		pl08_spe,
	} ;

	pl08_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the taunt */
static void pl08_sp0( PLAYER_WORK *w )
{
	static void ( *pl08_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp00,
		pl_suki_move,
	} ;

	pl08_sp0_tbl[w->routine_3]( w ) ;
}

static void pl08_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/* the Rolling Crystal Flash: he rolls forward in hops, more by the punch's strength */
static void pl08_sp1( PLAYER_WORK *w )
{
	static void ( *pl08_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp10,
		pl08_sp11,
		pl08_sp12,
		pl08_suki_sit,
	} ;

	pl08_sp1_tbl[w->routine_3]( w ) ;
}

static void pl08_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->timer1 = w->atck_level ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 1 ) ;
}

static void pl08_sp11( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x50000 ;
		w->rate_y = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x10000 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

/* a hop lands: another, till the count is out */
static void pl08_sp12( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) != 1 ){
			pl_char_move( w ) ;
			return ;
		}
	}
	w->routine_3 = 1 ;
	if( -- w->timer1 < 0 ) w->routine_3 = 3 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	pl_char_move( w ) ;
}

/* the Flying Barcelona Attack: he leaps to a wall, then off it at the opponent, to claw or catch him */
static void pl08_sp2( PLAYER_WORK *w )
{
	static void ( *pl08_sp2_tbl[] )( PLAYER_WORK *w ) = {
		kabe_jmp0,
		kabe_jmp1,
		kabe_jmp2,
		kabe_jmp3,
		pl08_sp20,
		pl08_sp21,
		pl08_sp22,
		pl08_sp23,
		pl08_sp24,
		pl08_sp25,
	} ;

	pl08_sp2_tbl[w->routine_3]( w ) ;
}

/* also the Sky High Claw's */
static void kabe_jmp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_rensya_flag = 1 ;
	if( w->pl_sp_kind == 2 ) pl_char_set( w, 2, 4 ) ;
	else pl_char_set( w, 2, 6 ) ;
}

/* the leap, to the wall the stick leans to, or else the nearer */
static void kabe_jmp1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 59 ) ;
		if( !w->pl_enemy_flag && ( w->pl_io_buff.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
			if( w->pl_io_buff.new & KEY_LEFT ) kabe_jmp_set_L( w ) ;
			else kabe_jmp_set_R( w ) ;
		}
		else if( w->xyz.x.w.h > scroll_work.center_x.w.h ) kabe_jmp_set_R( w ) ;
		else kabe_jmp_set_L( w ) ;
	}
}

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

/* the speeds to reach a wall at x */
static void kabe_jmp_set( PLAYER_WORK *w, Sint32 x )
{
	x -= w->xyz.x.l + 0x2800000 ;
	w->rate_x = x / 256 * 12 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x4e666 ;
	w->rate_gy = -0x3000 ;
	if( w->rate_x < 0 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
}

/* in the air: down on the floor, or onto the wall it meets */
static void kabe_jmp2( PLAYER_WORK *w )
{
	int side ;

	pl_jump_sub( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_sit( w ) ;
		return ;
	}
	if( land_pos_ck2( w, -24 ) != 1 ){
		side = w->rate_x < 0 ? 1 : 2 ;
		if( w->kabe_flag == side ){
			w->routine_3 ++ ;
			w->timer = 4 ;
			w->scr_stop_req = 1 ;
			pl_char_set( w, 2, 7 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on the wall */
static void kabe_jmp3( PLAYER_WORK *w )
{
	if( w->chr_dir ) w->xyz.x.w.h = scroll_work.center_x.w.h + 160 ;
	else w->xyz.x.w.h = scroll_work.center_x.w.h - 160 ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->scr_stop_req = 0 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
}

/* off the wall, at the opponent */
static void pl08_sp20( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 dx, dy ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 1 ;
	super_add( w, 4 ) ;
	dx = ( em->xyz.x.w.h - w->xyz.x.w.h ) * 4 ;
	w->rate_x = ( dx << 16 ) / 256 ;
	dy = ( em->xyz.y.w.h - w->xyz.y.w.h ) * 6 ;
	w->rate_y = ( dy << 16 ) / 256 + 0x8c000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x7000 ;
	w->xyz.y.w.h += 19 ;
	if( w->rate_x < 0 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_char_set( w, 2, 5 ) ;
}

/* falling at him: a punch claws, or catches him with the stick held; the computer's by its distance */
static void pl08_sp21( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ){
		if( !w->pl_enemy_flag ){
			if( w->pl_sw_buff.on & KEY_PUNCH ){
				w->routine_3 ++ ;
				if( ( w->atck_lever & ( KEY_DOWN | KEY_FORWARD | KEY_BACK ) ) && jp_catch_check4( w, 46 ) == 1 ){
					izuna_set( w ) ;
					return ;
				}
				barcelona_set( w ) ;
				return ;
			}
		}
		else if( jp_catch_check4( w, 46 ) == 1 ){
			izuna_set( w ) ;
			return ;
		}
		else if( land_pos_ck2( w, -40 ) == 1 ){
			w->routine_3 ++ ;
			barcelona_set( w ) ;
			return ;
		}
	}
	balrog_lever( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck2( w, 32 ) == 1 ) pl08_sp2_to_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_sp22( PLAYER_WORK *w )
{
	balrog_lever( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck2( w, 32 ) == 1 ) pl08_sp2_to_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_sp23( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl08_sp24( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 && land_pos_ck2( w, 32 ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_stand_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_sp25( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
}

/* down without a hit: he flips back off the floor */
static void pl08_sp2_to_land( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	w->rate_x = -0x30000 ;
	w->rate_y = 0xc0000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x1c000 ;
	w->chr_dir = 1 ;
	if( !w->pl_chr_dir ){
		w->chr_dir = 0 ;
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 11 ) ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
}

/* the catch: the Izuna Drop, or the super's from its own Barcelona */
static void izuna_set( PLAYER_WORK *w )
{
	if( w->pl_sp_kind == 13 ){
		r_izuna_set( w ) ;
		w->routine_3 = 13 ;
	}
	else {
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
	}
}

static void barcelona_set( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

/* steered in x: the player's by the stick, the computer's at the opponent */
static void balrog_lever( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_enemy_flag ){
		if( em->xyz.x.w.h - w->xyz.x.w.h > 8 ) w->xyz.x.w.h += 4 ;
		else if( em->xyz.x.w.h - w->xyz.x.w.h < 8 ) w->xyz.x.w.h -= 4 ;
	}
	else if( w->pl_io_buff.new & ( KEY_LEFT | KEY_RIGHT ) ){
		if( w->pl_io_buff.new & KEY_LEFT ) w->xyz.x.w.h -= 4 ;
		else w->xyz.x.w.h += 4 ;
	}
}

/* the Izuna Drop: the one caught in the air is carried up and slammed down */
static void pl08_sp3( PLAYER_WORK *w )
{
	static void ( *pl08_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp30,
		pl08_sp31,
		pl08_sp32,
		pl08_sp33,
		pl08_sp34,
		pl08_sp35,
		pl_suki_move,
	} ;

	pl08_sp3_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* faces the way the stick leans, or else the middle; caught low, he hops first */
static void pl08_sp30( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->chr_dir = 0 ;
	if( !w->pl_enemy_flag && ( w->pl_io_buff.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->pl_io_buff.new & KEY_LEFT ) w->chr_dir = 1 ;
	}
	else if( w->xyz.x.w.h > scroll_work.center_x.w.h ) w->chr_dir = 1 ;
	if( land_pos_ck2( w, -24 ) == 1 ){
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->routine_3 = 1 ;
		w->rate_x = -0x1000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x8000 ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 2, 12 ) ;
}

static void pl08_sp31( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) w->routine_3 ++ ;
}

static void pl08_sp32( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl08_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = -0x8000 ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->xyz.y.w.h += 72 ;
	}
}

/* down: the slam */
static void pl08_sp34( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		em->down_flag = 1 ;
		catch_dm_calc( w, w->atck_level + 92 ) ;
		pl_down3_sd( w ) ;
		pl_kick1_sd( em ) ;
		ef_sp_gr_hit_set( w, 48, 0 ) ;
	}
}

static void pl08_sp35( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		catch_out( w, 46 ) ;
	}
	pl_char_move( w ) ;
}

/* the Sky High Claw: he leaps to a wall as the Barcelona does, then dives off it, clawing */
static void pl08_sp4( PLAYER_WORK *w )
{
	static void ( *pl08_sp4_tbl[] )( PLAYER_WORK *w ) = {
		kabe_jmp0,
		kabe_jmp1,
		kabe_jmp2,
		kabe_jmp3,
		pl08_sp40,
		pl08_sp41,
		pl08_sp42,
		pl08_suki_sit,
	} ;

	pl08_sp4_tbl[w->routine_3]( w ) ;
}

/* off the wall, by the punch's strength: its four speeds, and the height he dives to */
static void pl08_sp40( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {
		0x100000, 0x5800, -0x20000, 0x1000,
		0x100000, 0x5800, -0x40000, 0x2100,
		0x100000, 0x5800, -0x60000, 0x3200,
	} ;

	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	PL08_LW( w )->swipe_flag = 0 ;
	w->pl_atck_flag = 1 ;
	w->rate_x = spd_tbl[w->atck_level * 4] ;
	w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
	w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
	w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
	rate_x_dir( w ) ;
	switch( w->atck_level ){
	case 0 :
		PL08_LW( w )->dive_y = 56 ;
		break ;
	case 1 :
		PL08_LW( w )->dive_y = 24 ;
		break ;
	case 2 :
		PL08_LW( w )->dive_y = 8 ;
		break ;
	}
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 13 ) ;
}

/* the dive: level at its height; a punch swipes; it ends on a hit, at the far wall or slowed */
static void pl08_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL08_LW( w )->dive_y > w->xyz.y.w.h ) pl_rate_clr_y( w ) ;
	if( PL08_LW( w )->swipe_flag == 0 ){
		if( w->pl_enemy_flag || ( w->pl_sw_buff.on & KEY_PUNCH ) ) PL08_LW( w )->swipe_flag = 1 ;
		if( PL08_LW( w )->swipe_flag ) pl_char_set( w, 2, w->atck_level + 14 ) ;
	}
	pl_rate_add( w ) ;
	if( w->hit_flag ){
		w->routine_3 ++ ;
		w->rate_x = 0x10000 ;
		w->rate_gx = +0 ;	/* +0 in a register of its own */
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x4800 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, 17 ) ;
		return ;
	}
	if( w->pl_oshi_flag || w->kabe_flag == w->chr_dir + 1 ){
		w->routine_3 ++ ;
		w->rate_x = +0 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = -0x4800 ;
		pl_char_set( w, 2, 18 ) ;
	}
	else if( w->rate_x < 0x50000 && w->rate_x > -0x50000 ){
		w->routine_3 ++ ;
		w->rate_x = -0x30000 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = -0x4800 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, 17 ) ;
	}
}

static void pl08_sp42( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 19 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* the Scarlet Terror: a flipping kick up and back, by the kick's strength */
static void pl08_sp5( PLAYER_WORK *w )
{
	static void ( *pl08_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp50,
		pl08_sp51,
		pl08_sp52,
		pl08_suki_sit,
	} ;

	pl08_sp5_tbl[w->routine_3]( w ) ;
}

static void pl08_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 20 ) ;
}

/* off the floor, with four speeds by the kick's strength */
static void pl08_sp51( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {
		-0x20000, 0x800, 0x60000, -0x6000,
		-0x30000, 0xe00, 0x70000, -0x7000,
		-0x40000, 0x1400, 0x80000, -0x8000,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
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

static void pl08_sp52( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 23 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* the Rolling Izuna Drop: the Barcelona's leap and fall as a super combo, its catch the super's */
static void pl08_sp6( PLAYER_WORK *w )
{
	static void ( *pl08_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp60,
		pl08_sp61,
		pl08_sp62,
		pl08_sp63,
		pl08_sp64,
		pl08_sp65,
		pl08_sp66,
		pl08_sp67,
		pl08_sp68,
	} ;

	pl08_sp6_tbl[w->routine_3]( w ) ;
}

static void pl08_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_rensya_flag = 1 ;
	pl_char_set( w, 2, 4 ) ;
}

static void pl08_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 59 ) ;
		if( !w->pl_enemy_flag && ( w->pl_io_buff.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
			if( w->pl_io_buff.new & KEY_LEFT ) kabe_jmp_set_L( w ) ;
			else kabe_jmp_set_R( w ) ;
		}
		else if( w->xyz.x.w.h > scroll_work.center_x.w.h ) kabe_jmp_set_R( w ) ;
		else kabe_jmp_set_L( w ) ;
	}
}

static void pl08_sp62( PLAYER_WORK *w )
{
	int side ;

	pl_jump_sub( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		pl_land_sd( w ) ;
		pl_to_sit( w ) ;
		return ;
	}
	if( land_pos_ck2( w, -24 ) != 1 ){
		side = w->rate_x < 0 ? 1 : 2 ;
		if( w->kabe_flag == side ){
			w->routine_3 ++ ;
			w->timer = 4 ;
			w->scr_stop_req = 1 ;
			pl_char_set( w, 2, 26 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on the wall: the super's flash */
static void pl08_sp63( PLAYER_WORK *w )
{
	if( w->chr_dir ) w->xyz.x.l = scroll_work.center_x.l + 0xa00000 ;
	else w->xyz.x.l = scroll_work.center_x.l - 0xa00000 ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 35, 96 ) ;
		combo_calc( w ) ;
		CpSnd_pl_vo_Req( w, 18 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->scr_stop_req = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
}

static void pl08_sp64( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint32 dx, dy ;

	w->routine_3 ++ ;
	dx = ( em->xyz.x.l - w->xyz.x.l ) * 4 ;
	w->rate_x = dx / 256 ;
	dy = ( em->xyz.y.l - w->xyz.y.l ) * 6 ;
	w->rate_y = dy / 256 + 0x8c000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x7000 ;
	w->xyz.y.w.h += 19 ;
	if( w->rate_x < 0 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_char_set( w, 2, 5 ) ;
}

static void pl08_sp65( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ){
		if( !w->pl_enemy_flag ){
			if( w->pl_sw_buff.on & KEY_PUNCH ){
				w->routine_3 ++ ;
				if( ( w->atck_lever & ( KEY_DOWN | KEY_FORWARD | KEY_BACK ) ) && jp_catch_check4( w, 46 ) == 1 ){
					r_izuna_set( w ) ;
					return ;
				}
				s_barcelona_set( w ) ;
				return ;
			}
		}
		else if( jp_catch_check4( w, 46 ) == 1 ){
			r_izuna_set( w ) ;
			return ;
		}
		else if( land_pos_ck2( w, -40 ) == 1 ){
			w->routine_3 ++ ;
			s_barcelona_set( w ) ;
			return ;
		}
	}
	balrog_lever( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck2( w, 32 ) == 1 ) pl08_sp6_to_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_sp66( PLAYER_WORK *w )
{
	balrog_lever( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck2( w, 32 ) == 1 ) pl08_sp6_to_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_sp67( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl08_sp68( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 && land_pos_ck2( w, 32 ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_stand_flag = 0 ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_sp6_to_land( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	w->rate_x = -0x30000 ;
	w->rate_y = 0xc0000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x1c000 ;
	w->chr_dir = 1 ;
	if( !w->pl_chr_dir ){
		w->chr_dir = 0 ;
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 11 ) ;
	pl_land_sd( w ) ;
}

/* the catch: the super's own throw */
static void r_izuna_set( PLAYER_WORK *w )
{
	pl_super_set( w ) ;
	w->pl_sp_kind = 7 ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
	CpSnd_pl_vo_Req( w, 19 ) ;
}

static void s_barcelona_set( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	w->pl_atck_flag = 1 ;
	pl_char_set( w, 2, w->atck_level + 29 ) ;
}

/* the Rolling Izuna Drop's throw: carried up and slammed down, more times by the kick's strength */
static void pl08_sp7( PLAYER_WORK *w )
{
	static void ( *pl08_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp70,
		pl08_sp71,
		pl08_sp72,
		pl08_sp73,
		pl08_sp74,
		pl08_sp75,
		pl08_sp76,
		pl08_sp77,
		pl08_sp78,
		pl08_sp79,
		pl08_sp7a,
		pl08_sp7b,
		pl_suki_move,
		pl08_sp7d,
		pl08_sp7e,
	} ;

	pl08_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* each slam's hit, by the kick's strength */
static Uint8 sp7_hit_dt_t[3][4] = {
	{ 57, 0, 0, 58 },
	{ 59, 59, 0, 60 },
	{ 61, 61, 61, 62 },
} ;

static void pl08_sp70( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->chr_dir = 0 ;
	if( !w->pl_enemy_flag && ( w->pl_io_buff.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->pl_io_buff.new & KEY_LEFT ) w->chr_dir = 1 ;
	}
	else if( w->xyz.x.w.h > scroll_work.center_x.w.h ) w->chr_dir = 1 ;
	if( land_pos_ck2( w, -24 ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 = 1 ;
		w->rate_x = -0x1000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x8000 ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 2, 27 ) ;
}

static void pl08_sp71( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) w->routine_3 ++ ;
}

static void pl08_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
}

static void pl08_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->xyz.y.w.h += 72 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
	}
}

/* the first slam; the light kick's goes on to the last */
static void pl08_sp74( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		catch_dm_calc( w, sp7_hit_dt_t[w->atck_level][0] ) ;
		pl_down3_sd( w ) ;
		pl_kick1_sd( em ) ;
		catch_hosei0( w ) ;
		ef_sp_gr_hit_set( w, 48, 0 ) ;
	}
}

static void pl08_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( !w->atck_level ) w->routine_3 = 8 ;
		else pl_char_set( w, 2, 27 ) ;
	}
}

static void pl08_sp76( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, sp7_hit_dt_t[w->atck_level][1] ) ;
		pl_down3_sd( w ) ;
		pl_kick1_sd( em ) ;
		ef_sp_gr_hit_set( w, 48, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 1 ) w->routine_3 = 8 ;
		else pl_char_set( w, 2, 27 ) ;
	}
}

static void pl08_sp77( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, sp7_hit_dt_t[w->atck_level][2] ) ;
		pl_down3_sd( w ) ;
		catch_hosei0( w ) ;
		pl_kick1_sd( em ) ;
		ef_sp_gr_hit_set( w, 48, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

/* up again for the last */
static void pl08_sp78( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 28 ) ;
	w->rate_x = 0x10000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x6800 ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	CpSnd_cm_vo_Req( w, 61 ) ;
}

static void pl08_sp79( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
	}
}

static void pl08_sp7a( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_dm_calc( w, sp7_hit_dt_t[w->atck_level][3] ) ;
		pl_down4_sd( w ) ;
		catch_hosei0( w ) ;
		pl_kick1_sd( em ) ;
		ef_sp_gr_hit_set( w, 48, 0 ) ;
	}
}

static void pl08_sp7b( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		catch_out( w, 63 ) ;
	}
}

/* caught by its own Barcelona: the super's flash first, then the step it goes on to */
static void pl08_sp7d( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->type = 3 ;
	w->chr_dir = 0 ;
	w->timer0 = 50 ;
	if( !w->pl_enemy_flag && ( w->pl_io_buff.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->pl_io_buff.new & KEY_LEFT ) w->chr_dir = 1 ;
	}
	else if( w->xyz.x.w.h > scroll_work.center_x.w.h ) w->chr_dir = 1 ;
	if( land_pos_ck2( w, -24 ) == 1 ){
		land_pos_set( w ) ;
		w->type = 1 ;
		w->rate_x = -0x1000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x8000 ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 2, 27 ) ;
	catch_hosei0( w ) ;
	w->pl_special_req = 1 ;
	pl_spcom_ef( w, -37, 114 ) ;
	combo_calc( w ) ;
	CpSnd_pl_vo_Req( w, 18 ) ;
}

static void pl08_sp7e( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_3 = w->type ;
		w->pl_special_req = 0 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
}

/* the Scarlet Mirage: a super combo of flipping kicks, up and back */
static void pl08_sp8( PLAYER_WORK *w )
{
	static void ( *pl08_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp80,
		pl08_sp81,
		pl08_sp82,
		pl08_sp83,
		pl08_sp84,
		pl08_suki_sit,
	} ;

	pl08_sp8_tbl[w->routine_3]( w ) ;
}

static void pl08_sp80( PLAYER_WORK *w )
{
	static Uint8 unk_tbl[] = { 4, 13, 27 } ;	/* not used */

	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 32 ) ;
}

static void pl08_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 12, 55 ) ;
	}
}

/* the run in, by the kick's strength */
static void pl08_sp82( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 2] = {
		-0x20000, 0x800,
		-0x30000, 0xc00,
		-0x40000, 0x1400,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* off the floor, with four speeds by the kick's strength */
static void pl08_sp83( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {
		-0x20000, 0x800, 0x60000, -0x6000,
		-0x30000, 0xc00, 0x70000, -0x7000,
		-0x40000, 0x1400, 0x80000, -0x8000,
	} ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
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

static void pl08_sp84( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 35 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the Bloody High Claw: a claw that catches, and a throw that ends it */
static void pl08_sp9( PLAYER_WORK *w )
{
	static void ( *pl08_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp90,
		pl08_sp91,
		pl08_sp92,
		pl08_sp93,
		pl08_sp94,
		pl08_sp95,
		pl08_sp96,
	} ;

	pl08_sp9_tbl[w->routine_3]( w ) ;
}

static void pl08_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl08_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 13, 66 ) ;
	}
}

static void pl08_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the claw: on a hit it holds him */
static void pl08_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->hit_flag > 0 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_char_set( w, 2, 39 ) ;
		catch_hosei0( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl08_sp94( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 97 ) ;
		em->catch_out_flag = 0 ;
	}
	else catch_hosei0( w ) ;
}

static void pl08_sp95( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( !w->chr_dir ) w->xyz.x.w.h += 28 ;
		else w->xyz.x.w.h -= 28 ;
	}
}

static void pl08_sp96( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_rate_clr( w ) ;
		pl_to_normal( w ) ;
	}
}

/* the Rolling Crystal Flash as a super combo, which none of his commands sets: hops by the strength */
static void pl08_spa( PLAYER_WORK *w )
{
	static void ( *pl08_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl08_spa0,
		pl08_spa1,
		pl08_spa2,
		pl08_spa3,
		pl08_spa4,
		pl08_spa5,
		pl08_spa6,
		pl08_spa7,
	} ;

	pl08_spa_tbl[w->routine_3]( w ) ;
}

static void pl08_spa0( PLAYER_WORK *w )
{
	static Uint8 korogari_t[] = { 1, 2, 3 } ;

	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->timer1 = korogari_t[w->atck_level] ;
	pl_char_set( w, 2, w->atck_level + 40 ) ;
	combo_calc( w ) ;
}

static void pl08_spa1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 14, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl08_spa3( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x50000 ;
		w->rate_y = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x10000 ;
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl08_spa4( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( !land_pos_ck( w ) ){
			pl_char_move( w ) ;
			return ;
		}
	}
	w->routine_3 = 3 ;
	if( -- w->timer1 < 0 ) w->routine_3 = 5 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	pl_char_move( w ) ;
}

/* the hops out: past the heavy's strength, a flip back to finish */
static void pl08_spa5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->atck_level <= 2 ) pl_to_normal( w ) ;
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 43 ) ;
			w->rate_x = -0x30000 ;
			w->rate_gx = 0x100 ;
			w->rate_y = 0xe0000 ;
			w->rate_gy = -0x10000 ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
	}
}

/* in the air: x moves only till its speed turns */
static void pl08_spa6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
		pl_rate_add_y( w ) ;
		if( land_pos_ck( w ) == 1 ){
			land_pos_set( w ) ;
			w->routine_3 ++ ;
			pl_char_set( w, 2, 44 ) ;
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x100 ;
			w->rate_y = 0x50000 ;
			w->rate_gy = -0x5000 ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
	}
}

static void pl08_spa7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
		pl_rate_add_y( w ) ;
		if( land_pos_ck( w ) == 1 ){
			land_pos_set( w ) ;
			pl_to_normal( w ) ;
		}
	}
}

/* the Back Slash: a back flip, and a second if the motion asks for it */
static void pl08_spb( PLAYER_WORK *w )
{
	static void ( *pl08_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl08_spb0,
		pl08_spb1,
		pl08_spb2,
		pl08_spb3,
		pl08_spb4,
		pl08_spb5,
		pl_suki_move,
	} ;

	pl08_spb_tbl[w->routine_3]( w ) ;
}

static void pl08_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 45 ) ;
	w->rate_x = 0x30000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0xa000 ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl08_spb1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl08_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl08_spb3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl08_spb4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_y = 0x50000 ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl08_spb5( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/* the Short Back Slash: one low flip back */
static void pl08_spc( PLAYER_WORK *w )
{
	static void ( *pl08_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl08_spc0,
		pl08_spc1,
		pl08_spc2,
		pl_suki_move,
	} ;

	pl08_spc_tbl[w->routine_3]( w ) ;
}

static void pl08_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 46 ) ;
	w->rate_x = 0x1c000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x8c000 ;
	w->rate_gy = -0xa000 ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl08_spc1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_spc2( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		pl_rate_clr( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 47 ) ;
	}
}

/* the EX move: a hop back */
static void pl08_spe( PLAYER_WORK *w )
{
	static void ( *pl08_spe_tbl[] )( PLAYER_WORK *w ) = {
		pl08_spe0,
		pl08_spe1,
		pl08_spe2,
		pl08_suki_sit,
	} ;

	pl08_spe_tbl[w->routine_3]( w ) ;
}

static void pl08_spe0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 2, 52 ) ;
}

static void pl08_spe1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0xe00 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x7000 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl08_spe2( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 53 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: two on the ground, and two in the air	*/
/****************************************************************/
void pl08_nage( PLAYER_WORK *w )
{
	static void ( *pl08_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl08_nage_int,
		pl08_nage_mov,
	} ;

	pl08_nage_tbl[w->routine_3]( w ) ;
	if( !w->nage_status || w->cg_prm != 2 ) catch_hosei0( w ) ;
	else catch_hosei1( w ) ;
}

/* which throw, by where he is and its way */
static void pl08_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL08_LW( w )->pose_step = 0 ;
	if( !w->atck_status ){
		if( !w->nage_status ){
			w->type = 0 ;
			pl_char_set( w, 2, 48 ) ;
			w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
			w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		}
		else {
			w->type = 3 ;
			pl_char_set( w, 2, 49 ) ;
		}
	}
	else {
		if( !w->nage_status ){
			w->type = 1 ;
			pl_char_set( w, 2, 50 ) ;
		}
		else {
			w->type = 2 ;
			pl_char_set( w, 2, 51 ) ;
		}
	}
}

static void pl08_nage_mov( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		nage_bdrop,
		nage_star,
		nage_kure,
		nage_kure2,
	} ;

	tbl[w->type]( w ) ;
}

/* the throw on the ground that turns him around */
static void nage_bdrop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		bdrop_mv00,
		bdrop_mv01,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void bdrop_mv00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		catch_dm_calc( w, 95 ) ;
		pl_down2_sd( w ) ;
		pl_kick1_sd( em ) ;
		ef_sp_gr_hit_set( w, 64, 0 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL08_LW( w )->pose_step ++ ;
		catch_out( w, 45 ) ;
	}
}

static void bdrop_mv01( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
			w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		}
	}
}

/* the throw in the air */
static void nage_star( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		star_mv00,
		star_mv01,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void star_mv00( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		PL08_LW( w )->pose_step ++ ;
		catch_out( w, 47 ) ;
	}
	pl_char_move( w ) ;
}

static void star_mv01( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the other throw in the air */
static void nage_kure( PLAYER_WORK *w )
{
	static void ( *nage_kure_tbl[] )( PLAYER_WORK *w ) = {
		kure_mv00,
		kure_mv01,
	} ;

	nage_kure_tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void kure_mv00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		PL08_LW( w )->pose_step ++ ;
		catch_out( w, 64 ) ;
		em->muteki_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void kure_mv01( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the other throw on the ground */
static void nage_kure2( PLAYER_WORK *w )
{
	static void ( *nage_kure2_tbl[] )( PLAYER_WORK *w ) = {
		kure2_mv00,
	} ;

	nage_kure2_tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void kure2_mv00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		catch_out( w, 139 ) ;
#ifdef CVS2_REV2
		ef_sp_gr_hit_set( w, -80, 0 ) ;
#endif
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the end of a move landing crouched */
static void pl08_suki_sit( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

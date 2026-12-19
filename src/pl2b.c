/* Haohmaru (character 43): his win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"

static void pl2b_win0( PLAYER_WORK *w ) ;
static void pl2b_win1( PLAYER_WORK *w ) ;
static void pl2b_win2( PLAYER_WORK *w ) ;
static void pl2b_win3( PLAYER_WORK *w ) ;
static void pl2b_win4( PLAYER_WORK *w ) ;
static void pl2b_appear0( PLAYER_WORK *w ) ;
static void pl2b_appear1( PLAYER_WORK *w ) ;
static void pl2b_appear2( PLAYER_WORK *w ) ;
static void pl2b_appear3( PLAYER_WORK *w ) ;
static void pl2b_appear4( PLAYER_WORK *w ) ;
static void pl2b_appear10( PLAYER_WORK *w ) ;
static void pl2b_appear11( PLAYER_WORK *w ) ;
static void pl2b_appear12( PLAYER_WORK *w ) ;
static void pl2b_nml_p00( PLAYER_WORK *w ) ;
static void pl2b_nml_p02( PLAYER_WORK *w ) ;
static void pl2b_nml_k00( PLAYER_WORK *w ) ;
static void pl2b_nml_k02( PLAYER_WORK *w ) ;
static void pl2b_nml_k03( PLAYER_WORK *w ) ;
static void pl2b_sit_p00( PLAYER_WORK *w ) ;
static void pl2b_sit_k00( PLAYER_WORK *w ) ;
static void pl2b_sit_k02( PLAYER_WORK *w ) ;
static int cmd_sp_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_sp_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_retu_ck( PLAYER_WORK *w ) ;
static int cmd_nise_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc2b_ck( PLAYER_WORK *w ) ;
static void pl2b_sp0( PLAYER_WORK *w ) ;
static void pl2b_sp00( PLAYER_WORK *w ) ;
static void pl2b_sp01( PLAYER_WORK *w ) ;
static void pl2b_sp02( PLAYER_WORK *w ) ;
static void pl2b_sp03( PLAYER_WORK *w ) ;
static void pl2b_sp1( PLAYER_WORK *w ) ;
static void pl2b_sp10( PLAYER_WORK *w ) ;
static void pl2b_sp11( PLAYER_WORK *w ) ;
static void pl2b_sp2( PLAYER_WORK *w ) ;
static void pl2b_sp20( PLAYER_WORK *w ) ;
static void pl2b_sp21( PLAYER_WORK *w ) ;
static void pl2b_sp22( PLAYER_WORK *w ) ;
static void pl2b_sp3( PLAYER_WORK *w ) ;
static void pl2b_sp30( PLAYER_WORK *w ) ;
static void pl2b_sp4( PLAYER_WORK *w ) ;
static void pl2b_sp40( PLAYER_WORK *w ) ;
static void pl2b_sp41( PLAYER_WORK *w ) ;
static void pl2b_sp42( PLAYER_WORK *w ) ;
static void pl2b_sp43( PLAYER_WORK *w ) ;
static void pl2b_sp44( PLAYER_WORK *w ) ;
static void pl2b_sp45( PLAYER_WORK *w ) ;
static void pl2b_sp46( PLAYER_WORK *w ) ;
static void pl2b_sp5( PLAYER_WORK *w ) ;
static void pl2b_sp50( PLAYER_WORK *w ) ;
static void pl2b_sp51( PLAYER_WORK *w ) ;
static void pl2b_sp52( PLAYER_WORK *w ) ;
static void pl2b_sp53( PLAYER_WORK *w ) ;
static void pl2b_sp54( PLAYER_WORK *w ) ;
static void pl2b_sp6( PLAYER_WORK *w ) ;
static void pl2b_sp60( PLAYER_WORK *w ) ;
static void pl2b_sp7( PLAYER_WORK *w ) ;
static void pl2b_sp70( PLAYER_WORK *w ) ;
static void pl2b_sp71( PLAYER_WORK *w ) ;
static void pl2b_sp72( PLAYER_WORK *w ) ;
static void pl2b_sp73( PLAYER_WORK *w ) ;
static void pl2b_nage0( PLAYER_WORK *w ) ;
static void pl2b_nage1( PLAYER_WORK *w ) ;
static void pl2b_nage2( PLAYER_WORK *w ) ;
/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl2b_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct2b_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl2b_win( PLAYER_WORK *w )
{
	static void ( *pl2b_win_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_win0,
		pl2b_win1,
		pl2b_win2,
		pl2b_win3,
		pl2b_win4,
	} ;

	pl2b_win_tbl[w->routine_3]( w ) ;
}

static void pl2b_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl2b_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win; the first, third and fifth face the screen's middle */
static void pl2b_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_pause_no + 44 ) ;
	if( w->win_pause_no == 0 || w->win_pause_no == 2 || w->win_pause_no == 4 ){
		if( w->xyz.x.w.h < scroll_work.center_x.w.h ) w->chr_dir = 0 ;
		else w->chr_dir = 1 ;
	}
}

static void pl2b_win3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	switch( w->win_pause_no ){
	case 0 :
	case 2 :
	case 4 :
		if( w->cg_type ){
			w->routine_3 ++ ;
			pl_speech( w, 5 ) ;
			w->timer0 = 66 ;
		}
		break ;
	case 1 :
	case 3 :
	case 5 :
		w->routine_3 ++ ;
		w->timer0 = 0 ;
		break ;
	}
}

static void pl2b_win4( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ) score_wait_wait( w ) ;
	else {
		w->timer0 -- ;
		pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The entrances, his own against Gouki, Shin Gouki,	*/
/*			Hibiki and Nakoruru									*/
/****************************************************************/
void pl2b_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2b_appear0,
		pl2b_appear1,
		pl2b_appear2,
		pl2b_appear3,
		pl2b_appear4,
	} ;
	static void ( *tbl13[] )( PLAYER_WORK *w ) = {
		pl2b_appear10,
		pl2b_appear11,
		pl2b_appear12,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_AKUMA || em->pl_type == PL_SHIN_GOUKI || em->pl_type == PL_HIBIKI || em->pl_type == PL_NAKORURU ) tbl13[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* the second side's own entrance, one of two at random */
static void pl2b_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	if( Rnd() & 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
	else {
		w->routine_3 = 4 ;
		w->timer = 0 ;
		pl_char_set( w, 0, 81 ) ;
	}
}

static void pl2b_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl2b_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = 120 ;
		pl_speech( w, 1 ) ;
	}
}

static void pl2b_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		w->timer = 12 ;
		pl_char_set( w, 0, 82 ) ;
	}
}

static void pl2b_appear4( PLAYER_WORK *w )
{
	if( w->timer ) w->timer -- ;
	if( w->cg_end_flag < 0 ){
		if( !w->timer ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->pl_appear_end = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
	}
	else pl_char_move( w ) ;
}

/* against Gouki, Shin Gouki, Hibiki and Nakoruru */
static void pl2b_appear10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl2b_appear11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( !Sys->wait_appear_flag ){
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->routine_3 ++ ;
			if( em->pl_type == PL_AKUMA || em->pl_type == PL_SHIN_GOUKI ) pl_speech( w, 3 ) ;
			else pl_speech( w, 2 ) ;
		}
	}
}

static void pl2b_appear12( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->timer ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->pl_appear_end = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl2b_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_nml_p00,
		pl_atck_move,
		pl2b_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_nml_k00,
		pl_atck_move,
		pl2b_nml_k02,
		pl2b_nml_k03,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sit_k00,
		pl_atck_move,
		pl2b_sit_k02,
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

/* the slashes, near and far; the far heavy one steps in */
static void pl2b_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 68 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 72 ){
			if( w->oricom_flag ) no = 31 ;
			else no = 4 ;
		}
		else {
			w->routine_3 = 2 ;
			w->rate_gx = 0 ;
			if( w->oricom_flag ) no = 30 ;
			else no = 5 ;
		}
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl2b_nml_p02( PLAYER_WORK *w )
{
	static Sint32 pl2b_p02_tbl[] = { 0, 0x1a0000, 0x180000, 0xf0000, 0x160000, -0x120000, -0x190000, -0xe0000, -0x1e0000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = pl2b_p02_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

/* the kicks, near and far; the far medium and heavy ones step in */
static void pl2b_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 54 ) no = 8 ;
		else {
			no = 9 ;
			w->routine_3 = 3 ;
			w->rate_gx = 0 ;
		}
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) no = 10 ;
		else {
			no = 11 ;
			w->routine_3 = 2 ;
			w->rate_gx = 0 ;
		}
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl2b_nml_k02( PLAYER_WORK *w )
{
	static Sint32 pl2b_k02_tbl[] = { 0, 0x90000, 0x70000, 0xa0000, 0x70000, 0x100000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = pl2b_k02_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

static void pl2b_nml_k03( PLAYER_WORK *w )
{
	static Sint32 pl2b_k03_tbl[] = { 0, 0x70000, 0x120000, 0x80000, -0xa0000, -0xd0000, -0x90000, -0x10000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = pl2b_k03_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

/* the crouching slashes */
static void pl2b_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks; the heavy one slides */
static void pl2b_sit_k00( PLAYER_WORK *w )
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
		w->rate_gx = -0x6000 ;
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl2b_sit_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type && w->rate_x > 0 ) pl_rate_dir_x( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl2b_jatck_set( PLAYER_WORK *w )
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
	else if( !w->atck_kind ){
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl2b_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_senpu_ck( w ) ) return ;
	if( cmd_sp_hadou_ck( w ) ) return ;
	if( cmd_syoryu_ck( w ) ) return ;
	if( cmd_hadou_ck( w ) ) return ;
	if( cmd_retu_ck( w ) ) return ;
	if( cmd_nise_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc2b_ck( w ) ) return ;
}

/* 632146p, level 3: always at full strength */
static int cmd_sp_senpu_ck( PLAYER_WORK *w )
{
	if( cmd_632146p_check( w, &w->com_w[5] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* 236236p */
static int cmd_sp_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_23623p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623p */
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

/* 236p, while no tornado of his is out */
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

/* 214p */
static int cmd_retu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236k, the same */
static int cmd_nise_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_236k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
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
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* forward with the medium punch and kick */
int cmd_gc2b_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* 1 when a move may be cancelled */
int em2b_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
	case 3 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 1 :
		if( !w->pl_shl_cnt ) return 1 ;
		else break ;
	case 4 :
		return em_super_ck( w ) ;
		break ;
	case 5 :
		return em_super3_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl2b_special( PLAYER_WORK *w )
{
	static void ( *pl2b_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp0,
		pl2b_sp1,
		pl2b_sp2,
		pl2b_sp3,
		pl2b_sp4,
		pl2b_sp5,
		pl2b_sp6,
		pl2b_sp7,
	} ;

	pl2b_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The rising slash, 623p								*/
/*==============================================================*/
static void pl2b_sp0( PLAYER_WORK *w )
{
	static void ( *pl2b_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp00,
		pl2b_sp01,
		pl2b_sp02,
		pl2b_sp03,
		pl_suki_move,
	} ;

	pl2b_sp0_tbl[w->routine_3]( w ) ;
}

static void pl2b_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x4000 ;
		break ;
	case 1 :
		w->rate_x = 0x8000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		break ;
	}
	w->rate_gx = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

/* in along the ground, then up as the frames' mark ends */
static void pl2b_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pls2b_set( w, 2 ) ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x40000 ;
			w->rate_y = 0x70000 ;
			break ;
		case 1 :
			w->rate_x = 0x60000 ;
			w->rate_y = 0x90000 ;
			break ;
		case 2 :
			w->rate_x = 0x80000 ;
			w->rate_y = 0xb0000 ;
			break ;
		}
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
	}
	else pl_rate_dir_x( w ) ;
}

static void pl2b_sp02( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2b_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The tornado, 236p									*/
/*==============================================================*/
static void pl2b_sp1( PLAYER_WORK *w )
{
	static void ( *pl2b_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp10,
		pl2b_sp11,
	} ;

	pl2b_sp1_tbl[w->routine_3]( w ) ;
}

static void pl2b_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl2b_sp11( PLAYER_WORK *w )
{
	static Sint32 pl2b_sp11_tbl[] = { 0, 0x130000, 0x30000, 0x110000, 0x100000, 0xa0000, -0xd0000, -0x1a0000, -0x1a0000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = pl2b_sp11_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			pshl2b_set( w, 0 ) ;
			w->pl_shl_cnt ++ ;
		}
	}
}

/*==============================================================*/
/*			The leaping slash, 214p								*/
/*==============================================================*/
static void pl2b_sp2( PLAYER_WORK *w )
{
	static void ( *pl2b_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp20,
		pl2b_sp21,
		pl2b_sp22,
		pl_suki_move,
	} ;

	pl2b_sp2_tbl[w->routine_3]( w ) ;
}

static void pl2b_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x30000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 1 :
		w->rate_x = 0x48000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 2 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x60000 ;
		break ;
	}
	if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl2b_sp21( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl2b_sp22( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pls2b_set( w, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The sake, 236k										*/
/*==============================================================*/
static void pl2b_sp3( PLAYER_WORK *w )
{
	static void ( *pl2b_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp30,
		pl_suki_move,
	} ;

	pl2b_sp3_tbl[w->routine_3]( w ) ;
}

static void pl2b_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

/*==============================================================*/
/*			The rushing super combo, 236236p: cuts on the way	*/
/*			in, then a leap										*/
/*==============================================================*/
static void pl2b_sp4( PLAYER_WORK *w )
{
	static void ( *pl2b_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp40,
		pl2b_sp41,
		pl2b_sp42,
		pl2b_sp43,
		pl2b_sp44,
		pl2b_sp45,
		pl2b_sp46,
		pl_suki_move,
	} ;

	pl2b_sp4_tbl[w->routine_3]( w ) ;
}

static void pl2b_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl2b_sp41( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 48, 68 ) ;
	}
	pl_char_move( w ) ;
}

/* the rush, its cuts by the strength */
static void pl2b_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 1 ;
			w->rate_x = -0x10000 ;
			break ;
		case 1 :
			w->timer0 = 2 ;
			w->rate_x = -0x18000 ;
			break ;
		case 2 :
			w->timer0 = 3 ;
			w->rate_x = -0x20000 ;
			break ;
		}
		w->rate_gx = 0 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

static void pl2b_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
}

/* the leap */
static void pl2b_sp44( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pls2b_set( w, 2 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x90000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 1 :
			w->rate_y = 0xb0000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 2 :
			w->rate_y = 0xd0000 ;
			w->rate_gy = -0x6000 ;
			break ;
		}
		w->rate_x = -0x80000 ;
		w->rate_gx = 0x8000 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_jump_sd( w ) ;
	}
}

static void pl2b_sp45( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2b_sp46( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The level 3 super combo, 632146p					*/
/*==============================================================*/
static void pl2b_sp5( PLAYER_WORK *w )
{
	static void ( *pl2b_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp50,
		pl2b_sp51,
		pl2b_sp52,
		pl2b_sp53,
		pl2b_sp54,
	} ;

	pl2b_sp5_tbl[w->routine_3]( w ) ;
}

static void pl2b_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 30 ) ;
}

static void pl2b_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -32, 60 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2b_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->routine_3 = w->routine_3 + 1 ;
}

static void pl2b_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the cut, with a cry as it hits */
static void pl2b_sp54( PLAYER_WORK *w )
{
	static Sint32 pl2b_sp54_tbl[] = { 0, 0x1a0000, 0x180000, 0xf0000, 0x160000, -0x120000, -0x190000, -0xe0000, -0x1e0000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = pl2b_sp54_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
		if( w->hit_flag == 1 ){
			w->hit_flag = 0 ;
			CpSnd_pl_vo_Req( w, 48 ) ;
		}
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl2b_sp6( PLAYER_WORK *w )
{
	static void ( *pl2b_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp60,
		pl_suki_move,
	} ;

	pl2b_sp6_tbl[w->routine_3]( w ) ;
}

static void pl2b_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The EX move: the rising slash at its medium			*/
/*			strength											*/
/*==============================================================*/
static void pl2b_sp7( PLAYER_WORK *w )
{
	static void ( *pl2b_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_sp70,
		pl2b_sp71,
		pl2b_sp72,
		pl2b_sp73,
		pl_suki_move,
	} ;

	pl2b_sp7_tbl[w->routine_3]( w ) ;
}

static void pl2b_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x8000 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, 31 ) ;
}

static void pl2b_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pls2b_set( w, 2 ) ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		w->rate_x = 0x60000 ;
		w->rate_y = 0x90000 ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
	}
	else pl_rate_dir_x( w ) ;
}

static void pl2b_sp72( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2b_sp73( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 32 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl2b_nage( PLAYER_WORK *w )
{
	static void ( *pl2b_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl2b_nage0,
		pl2b_nage1,
		pl2b_nage2,
	} ;

	pl2b_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2b_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl2b_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ){
			ef_sp_gr_hit_set( w, 96, 0 ) ;
#ifdef CVS2_REV2
			Vib_req( w->pl_id, 3 ) ;
#endif
			catch_out( w, 31 ) ;
		}
		else {
			catch_out( w, 32 ) ;
			ef_phit_set( w, -32, 32 ) ;
#ifdef CVS2_REV2
			Vib_req( w->pl_id, 3 ) ;
#endif
			pl_kick0_sd( em ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl2b_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->nage_status ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

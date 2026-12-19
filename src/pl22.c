/* Joe Higashi (character 34): his win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl22_def.h"

static void pl22_win0( PLAYER_WORK *w ) ;
static void pl22_win1( PLAYER_WORK *w ) ;
static void pl22_win2( PLAYER_WORK *w ) ;
static void pl22_win3( PLAYER_WORK *w ) ;
static void pl22_appear0( PLAYER_WORK *w ) ;
static void pl22_appear1( PLAYER_WORK *w ) ;
static void pl22_appear2( PLAYER_WORK *w ) ;
static void pl22_appear3( PLAYER_WORK *w ) ;
static void vs14_appear0( PLAYER_WORK *w ) ;
static void vs14_appear1( PLAYER_WORK *w ) ;
static void pl22_nml_p00( PLAYER_WORK *w ) ;
static void pl22_nml_k00( PLAYER_WORK *w ) ;
static void pl22_nml_k02( PLAYER_WORK *w ) ;
static void pl22_nml_k03( PLAYER_WORK *w ) ;
static void pl22_sit_p00( PLAYER_WORK *w ) ;
static void pl22_sit_k00( PLAYER_WORK *w ) ;
static void pl22_sit_k02( PLAYER_WORK *w ) ;
static int cmd_sp_upper_ck( PLAYER_WORK *w ) ;
static int cmd_sp_ranbu_ck( PLAYER_WORK *w ) ;
static int cmd_sp_cyclone_ck( PLAYER_WORK *w ) ;
static int cmd_tiger_ck( PLAYER_WORK *w ) ;
static int cmd_upper_ck( PLAYER_WORK *w ) ;
static int cmd_slash_ck( PLAYER_WORK *w ) ;
static int cmd_kakato_ck( PLAYER_WORK *w ) ;
static int cmd_baku_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc22_ck( PLAYER_WORK *w ) ;
static void pl22_sp0( PLAYER_WORK *w ) ;
static void pl22_sp1( PLAYER_WORK *w ) ;
static void pl22_sp2( PLAYER_WORK *w ) ;
static void pl22_sp3( PLAYER_WORK *w ) ;
static void pl22_sp4( PLAYER_WORK *w ) ;
static void pl22_sp5( PLAYER_WORK *w ) ;
static void pl22_sp6( PLAYER_WORK *w ) ;
static void pl22_sp7( PLAYER_WORK *w ) ;
static void pl22_sp8( PLAYER_WORK *w ) ;
static void pl22_sp9( PLAYER_WORK *w ) ;
static void pl22_sp00( PLAYER_WORK *w ) ;
static void pl22_sp01( PLAYER_WORK *w ) ;
static void pl22_sp02( PLAYER_WORK *w ) ;
static void pl22_sp03( PLAYER_WORK *w ) ;
static void pl22_sp10( PLAYER_WORK *w ) ;
static void pl22_sp11( PLAYER_WORK *w ) ;
static void pl22_sp20( PLAYER_WORK *w ) ;
static void pl22_sp21( PLAYER_WORK *w ) ;
static void pl22_sp22( PLAYER_WORK *w ) ;
static void pl22_sp23( PLAYER_WORK *w ) ;
static void pl22_sp30( PLAYER_WORK *w ) ;
static void pl22_sp31( PLAYER_WORK *w ) ;
static void pl22_sp32( PLAYER_WORK *w ) ;
static void pl22_sp33( PLAYER_WORK *w ) ;
static void pl22_sp40( PLAYER_WORK *w ) ;
static void pl22_sp41( PLAYER_WORK *w ) ;
static void pl22_sp42( PLAYER_WORK *w ) ;
static void pl22_sp43( PLAYER_WORK *w ) ;
static void pl22_sp44( PLAYER_WORK *w ) ;
static void pl22_sp45( PLAYER_WORK *w ) ;
static void pl22_sp46( PLAYER_WORK *w ) ;
static void pl22_sp47( PLAYER_WORK *w ) ;
static void pl22_sp50( PLAYER_WORK *w ) ;
static void pl22_sp60( PLAYER_WORK *w ) ;
static void pl22_sp61( PLAYER_WORK *w ) ;
static void pl22_sp62( PLAYER_WORK *w ) ;
static void pl22_sp63( PLAYER_WORK *w ) ;
static void pl22_sp70( PLAYER_WORK *w ) ;
static void pl22_sp71( PLAYER_WORK *w ) ;
static void pl22_sp72( PLAYER_WORK *w ) ;
static void pl22_sp80( PLAYER_WORK *w ) ;
static void pl22_sp81( PLAYER_WORK *w ) ;
static void pl22_sp82( PLAYER_WORK *w ) ;
static void pl22_sp83( PLAYER_WORK *w ) ;
static void pl22_sp84( PLAYER_WORK *w ) ;
static void pl22_sp90( PLAYER_WORK *w ) ;
static void pl22_sp91( PLAYER_WORK *w ) ;
static void pl22_sp92( PLAYER_WORK *w ) ;
static void pl22_sp93( PLAYER_WORK *w ) ;
static void pl22_nage0( PLAYER_WORK *w ) ;
static void pl22_nage1( PLAYER_WORK *w ) ;
static void pl22_nage2( PLAYER_WORK *w ) ;
static void pl22_K_nage0( PLAYER_WORK *w ) ;
static void pl22_K_nage1( PLAYER_WORK *w ) ;
static void pl22_K_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl22_init( PLAYER_WORK *w )
{
	efct22_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl22_win( PLAYER_WORK *w )
{
	static void ( *pl22_win_tbl[] )( PLAYER_WORK *w ) = {
		pl22_win0,
		pl22_win1,
		pl22_win2,
		pl22_win3,
	} ;

	pl22_win_tbl[w->routine_3]( w ) ;
}

static void pl22_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl22_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl22_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl22_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: against Mai, and his own				*/
/****************************************************************/
void pl22_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear0,
		pl22_appear1,
		pl22_appear2,
		pl22_appear3,
	} ;
	static void ( *tbl20[] )( PLAYER_WORK *w ) = {
		vs14_appear0,
		vs14_appear1,
		pl22_appear1,
		pl22_appear2,
		pl22_appear3,
	} ;

	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_MAI ) tbl20[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* one of three, at random but against Dan, Sagat and Kim */
static void pl22_appear0( PLAYER_WORK *w )
{
	static Uint8 pl22_ap_tbl[16] = {
		1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 3, 2, 3,
	} ;

	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_DAN ) w->type0 = 0 ;
	else if( em->pl_type == PL_SAGAT || em->pl_type == PL_KING ) w->type0 = 2 ;
	else {
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		w->type0 = pl22_ap_tbl[Rnd() & 15] ;
	}
	w->routine_3 ++ ;
	if( w->type0 > 2 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 81 ) ;
}

/* his line, and how long he waits after it */
static void pl22_appear1( PLAYER_WORK *w )
{
	static Sint8 voice_tbl[3] = { 57, 56, 59 } ;
	static Sint16 time_tbl[3] = { 180, 78, 156 } ;

	if( Sys->wait_appear_flag ) return ;
	pl_char_move( w ) ;
	if( w->type0 > 2 ) w->routine_3 = 3 ;
	else if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->timer0 = time_tbl[w->type0] ;
		CpSnd_pl_vo_Req( w, voice_tbl[w->type0] ) ;
	}
}

static void pl22_appear2( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 82 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl22_appear3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
		w->type0 = 0 ;
	}
	else pl_char_move( w ) ;
}

static void vs14_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void vs14_appear1( PLAYER_WORK *w )
{
	int no ;

	if( Sys->wait_appear_flag ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 4 ;
		pl_char_set( w, 0, 36 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			no = ( w->cg_type == 1 ) ? 0 : 0x80 ;
			pls22_set( w, 3, no ++ ) ;
			pls22_set( w, 3, no ) ;
			w->cg_type = 0 ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl22_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl22_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl22_nml_k00,
		pl_atck_move,
		pl22_nml_k02,
		pl22_nml_k03,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sit_k00,
		pl_atck_move,
		pl22_sit_k02,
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
static void pl22_nml_p00( PLAYER_WORK *w )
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

/* the kicks, near and far; the medium and the far heavy go on to a second */
static void pl22_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		w->routine_3 = 3 ;
		if( w->em_target_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 56 ) no = 10 ;
		else {
			w->routine_3 = 2 ;
			no = 11 ;
		}
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the second kick, once the first has hit */
static void pl22_nml_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type && w->hit_flag ){
		pl_char_set( w, 3, 30 ) ;
		w->cg_type = 0 ;
	}
}

static void pl22_nml_k03( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type && w->hit_flag ){
		pl_char_set( w, 3, 31 ) ;
		w->cg_type = 0 ;
	}
}

/* the crouching punches */
static void pl22_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 12 ) ;
	else if( w->atck_level == 1 ) pl_atck_nml( w, 13 ) ;
	else pl_atck_nml( w, 14 ) ;
}

/* the crouching kicks: the heavy slides */
static void pl22_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 15 ) ;
	else if( w->atck_level == 1 ) pl_atck_nml( w, 16 ) ;
	else {
		pl_atck_nml( w, 17 ) ;
		w->routine_3 = 2 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x6000 ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
}

static void pl22_sit_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type && w->rate_x > 0 ) pl_rate_dir_x( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl22_jatck_set( PLAYER_WORK *w )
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
void pl22_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_upper_ck( w ) ) return ;
	if( cmd_sp_ranbu_ck( w ) ) return ;
	if( cmd_sp_cyclone_ck( w ) ) return ;
	if( cmd_tiger_ck( w ) ) return ;
	if( cmd_upper_ck( w ) ) return ;
	if( cmd_slash_ck( w ) ) return ;
	if( cmd_kakato_ck( w ) ) return ;
	if( cmd_baku_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc22_ck( w ) ) return ;
}

/* the Screw Upper */
static int cmd_sp_upper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the punches and Tiger Kick of his second super combo */
static int cmd_sp_ranbu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_2363214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* his level 3 super combo */
static int cmd_sp_cyclone_ck( PLAYER_WORK *w )
{
	if( cmd_214214p_check( w, &w->com_w[8] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Kick */
static int cmd_tiger_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hurricane Upper */
static int cmd_upper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_41236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Slash Kick */
static int cmd_slash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_16k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Ougon no Kakato */
static int cmd_kakato_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Bakuretsu Ken */
static int cmd_baku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( rapid_p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

int cmd_gc22_ck( PLAYER_WORK *w )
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
int em22_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 5 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 1 :
		if( !w->pl_shl_cnt ) return 1 ;
		break ;
	case 3 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	case 4 :
		return em_super_ck( w ) ;
		break ;
	case 8 :
		if( !w->pl_shl_cnt ) return em_super3_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl22_special( PLAYER_WORK *w )
{
	static void ( *pl22_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp0,
		pl22_sp1,
		pl22_sp2,
		pl22_sp3,
		pl22_sp4,
		pl22_sp5,
		pl22_sp6,
		pl22_sp7,
		pl22_sp8,
		pl22_sp9,
	} ;

	pl22_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Tiger Kick											*/
/*==============================================================*/
static void pl22_sp0( PLAYER_WORK *w )
{
	static void ( *pl22_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp00,
		pl22_sp01,
		pl22_sp02,
		pl22_sp03,
		pl_suki_move,
	} ;

	pl22_sp0_tbl[w->routine_3]( w ) ;
}

static void pl22_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x40000 ;
		w->rate_y = 0x50000 ;
	}
	else if( w->atck_level == 1 ){
		w->rate_x = 0x60000 ;
		w->rate_y = 0x70000 ;
	}
	else {
		w->rate_x = 0x80000 ;
		w->rate_y = 0x90000 ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 5 ) ;
}

static void pl22_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

/* up till x's speed runs out */
static void pl22_sp02( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_x <= 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl22_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 && w->rate_y < 0 ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hurricane Upper										*/
/*==============================================================*/
static void pl22_sp1( PLAYER_WORK *w )
{
	static void ( *pl22_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp10,
		pl22_sp11,
	} ;

	pl22_sp1_tbl[w->routine_3]( w ) ;
}

static void pl22_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 2 ) ;
}

static void pl22_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pshl22_set( w, 7 ) ;
		}
		else {
			w->cg_type = 0 ;
			pshl22_set( w, 0 ) ;
		}
		w->pl_shl_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Slash Kick											*/
/*==============================================================*/
static void pl22_sp2( PLAYER_WORK *w )
{
	static void ( *pl22_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp20,
		pl22_sp21,
		pl22_sp22,
		pl22_sp23,
		pl_suki_move,
	} ;

	pl22_sp2_tbl[w->routine_3]( w ) ;
}

static void pl22_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->sit_grd_req = 1 ;
	ef_jmp_set( w ) ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x70000 ;
		w->rate_y = 0xa000 ;
	}
	else if( w->atck_level == 1 ){
		w->rate_x = 0x80000 ;
		w->rate_y = 0xb000 ;
	}
	else {
		w->rate_x = 0x90000 ;
		w->rate_y = 0x10000 ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl22_sp21( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

/* in flight till he is near the opponent */
static void pl22_sp22( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;

	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
		return ;
	}
	x = ( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) ? em->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - em->xyz.x.w.h ;
	if( x < 112 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl22_sp23( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Screw Upper											*/
/*==============================================================*/
static void pl22_sp3( PLAYER_WORK *w )
{
	static void ( *pl22_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp30,
		pl22_sp31,
		pl22_sp32,
		pl22_sp33,
	} ;

	pl22_sp3_tbl[w->routine_3]( w ) ;
}

static void pl22_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
}

static void pl22_sp31( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl22_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
	}
}

/* the tornados, by the level */
static void pl22_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->cg_end_flag && w->cg_type ){
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pshl22_set( w, w->atck_level + 1 ) ;
		}
		else {
			w->cg_type = 0 ;
			pshl22_set( w, w->atck_level + 4 ) ;
		}
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			The punches and Tiger Kick of his second super		*/
/*==============================================================*/
static void pl22_sp4( PLAYER_WORK *w )
{
	static void ( *pl22_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp40,
		pl22_sp41,
		pl22_sp42,
		pl22_sp43,
		pl22_sp44,
		pl22_sp45,
		pl22_sp46,
		pl22_sp47,
		pl_suki_move,
	} ;

	pl22_sp4_tbl[w->routine_3]( w ) ;
}

static void pl22_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 34 ) ;
}

static void pl22_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -48, 48 ) ;
	}
}

static void pl22_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer0 = w->atck_level + 1 ;
		w->rate_x = ( !w->chr_dir ) ? -0x28000 : 0x28000 ;
		w->rate_gx = 0 ;
	}
}

/* the punches, one run for each level */
static void pl22_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 37 ) ;
		}
	}
	else pl_rate_add_x( w ) ;
}

static void pl22_sp44( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
	}
	if( w->cg_type ){
		if( w->cg_type == 2 ) pshl22_set( w, 9 ) ;
		else pshl22_set( w, 8 ) ;
		w->cg_type = 0 ;
		w->pl_shl_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->atck_level == 0 ){
			w->rate_x = 0x50000 ;
			w->rate_y = 0x60000 ;
		}
		else if( w->atck_level == 1 ){
			w->rate_x = 0x68000 ;
			w->rate_y = 0x78000 ;
		}
		else {
			w->rate_x = 0x80000 ;
			w->rate_y = 0x90000 ;
		}
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 43 ) ;
	}
}

static void pl22_sp45( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl22_sp46( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_x <= 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 46 ) ;
		em->tobi_cnt = 0 ;
	}
}

static void pl22_sp47( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pls22_set( w, 4, 0 ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->pl_atck_flag = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 53 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl22_sp5( PLAYER_WORK *w )
{
	static void ( *pl22_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp50,
		pl_suki_move,
	} ;

	pl22_sp5_tbl[w->routine_3]( w ) ;
}

static void pl22_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 14 ) ;
}

/*==============================================================*/
/*			Bakuretsu Ken: kept going by the punches pressed	*/
/*==============================================================*/
static void pl22_sp6( PLAYER_WORK *w )
{
	static void ( *pl22_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp60,
		pl22_sp61,
		pl22_sp62,
		pl22_sp63,
	} ;

	pl22_sp6_tbl[w->routine_3]( w ) ;
}

static void pl22_sp60( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0, 0,
		0x54000, -0x6000,
		0x84000, -0x8000,
	} ;

	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	pl_char_set( w, 2, w->atck_level + 25 ) ;
}

static void pl22_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) return ;
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->timer0 = 16 ;
		PL22_LW( w )->bakuretsu_btn = 0x100 ;
		break ;
	case 1 :
		w->timer0 = 14 ;
		PL22_LW( w )->bakuretsu_btn = 0x200 ;
		break ;
	case 2 :
		w->timer0 = 12 ;
		PL22_LW( w )->bakuretsu_btn = 0x400 ;
		break ;
	}
	PL22_LW( w )->keep_flag = 0 ;
	PL22_LW( w )->keep_cnt = 6 ;
}

/* the punches: each one pressed keeps it going, at its own speed */
static void pl22_sp62( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->rate_x > 0 ) pl_rate_dir_x( w ) ;
	else pl_rate_clr_x( w ) ;
	if( w->pl_enemy_flag ){
		if( ( Rnd() & 31 ) < w->pl_nando ) PL22_LW( w )->punch_on = 0x400 ;
		else PL22_LW( w )->punch_on = 0 ;
	}
	else PL22_LW( w )->punch_on = w->pl_sp_buff.on & KEY_PUNCH ;
	if( em->damage_new < 0 ) PL22_LW( w )->punch_on = 0 ;
	if( !PL22_LW( w )->punch_on ){
		if( w->timer0 -- == 0 ){
			w->routine_3 ++ ;
			switch( PL22_LW( w )->bakuretsu_btn ){
			case 0x100 :
				pl_char_set( w, 2, 31 ) ;
				break ;
			case 0x200 :
				pl_char_set( w, 2, 32 ) ;
				break ;
			case 0x400 :
				pl_char_set( w, 2, 33 ) ;
				break ;
			}
		}
	}
	else if( PL22_LW( w )->keep_cnt ){
		switch( PL22_LW( w )->punch_on ){
		case 0x100 :
			w->timer0 = 16 ;
			break ;
		case 0x200 :
			w->timer0 = 14 ;
			break ;
		case 0x400 :
			w->timer0 = 12 ;
			break ;
		}
		PL22_LW( w )->keep_flag = 1 ;
		PL22_LW( w )->bakuretsu_btn = PL22_LW( w )->punch_on ;
	}
	if( w->cg_end_flag < 0 && PL22_LW( w )->keep_flag ){
		PL22_LW( w )->keep_flag = 0 ;
		if( PL22_LW( w )->keep_cnt ) PL22_LW( w )->keep_cnt -- ;
		switch( PL22_LW( w )->bakuretsu_btn ){
		case 0x100 :
			pl_char_set( w, 2, 28 ) ;
			break ;
		case 0x200 :
			pl_char_set( w, 2, 29 ) ;
			break ;
		case 0x400 :
			pl_char_set( w, 2, 30 ) ;
			break ;
		}
	}
}

static void pl22_sp63( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Ougon no Kakato										*/
/*==============================================================*/
static void pl22_sp7( PLAYER_WORK *w )
{
	static void ( *pl22_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp70,
		pl22_sp71,
		pl22_sp72,
		pl_suki_move,
	} ;

	pl22_sp7_tbl[w->routine_3]( w ) ;
}

static void pl22_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 19 ) ;
}

static void pl22_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) return ;
	w->routine_3 ++ ;
	w->cg_type = 0 ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x6c000 ;
		w->rate_gy = -0x7000 ;
		break ;
	case 1 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x8000 ;
		break ;
	case 2 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x78000 ;
		w->rate_gy = -0x8000 ;
		break ;
	}
	w->rate_gx = 0 ;
	if( !w->chr_dir ) w->rate_x = -w->rate_x ;
}

static void pl22_sp72( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 22 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pls22_set( w, 4, 0 ) ;
		}
	}
}

/*==============================================================*/
/*			His level 3 super combo								*/
/*==============================================================*/
static void pl22_sp8( PLAYER_WORK *w )
{
	static void ( *pl22_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp80,
		pl22_sp81,
		pl22_sp82,
		pl22_sp83,
		pl22_sp84,
		pl_suki_move,
	} ;

	pl22_sp8_tbl[w->routine_3]( w ) ;
}

static void pl22_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 49 ) ;
}

static void pl22_sp81( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl22_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
		w->muteki_timer += 4 ;
	}
}

static void pl22_sp83( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->timer0 = 88 ;
		if( pshl22_set( w, 11 ) ) w->pl_shl_cnt ++ ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pls22_cyc_set( w, 0 ) ;
	}
}

/* waits on the shot while it stops at a hit */
static void pl22_sp84( PLAYER_WORK *w )
{
	PLAYER_WORK *sw = w->pl_shl_adrs ;

	if( sw == NULL || sw->hs_timer2 == 0 ){
		pl_char_move( w ) ;
#ifdef CVS2_REV2
		if( -- w->timer0 <= 0 && !w->pl_shl_adrs ){
#else
		if( -- w->timer0 <= 0 ){
#endif
			w->routine_3 ++ ;
			pl_char_set( w, 2, 50 ) ;
		}
	}
}

/*==============================================================*/
/*			The EX move: a Tiger Kick							*/
/*==============================================================*/
static void pl22_sp9( PLAYER_WORK *w )
{
	static void ( *pl22_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp90,
		pl22_sp91,
		pl22_sp92,
		pl22_sp93,
		pl_suki_move,
	} ;

	pl22_sp9_tbl[w->routine_3]( w ) ;
}

static void pl22_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
#ifndef CVS2_REV2
	w->jump_flag = 1 ;
#endif
	w->rate_x = 0x60000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 51 ) ;
}

static void pl22_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
#ifdef CVS2_REV2
		w->jump_flag = 1 ;
#endif
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl22_sp92( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_x <= 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl22_sp93( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The throws: one thrown, and a hold he knees			*/
/****************************************************************/
void pl22_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl22_nage0,
		pl22_nage1,
		pl22_nage2,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl22_K_nage0,
		pl22_K_nage1,
		pl22_K_nage2,
		pl_suki_move,
	} ;

	if( !w->nage_status ) t_tbl[w->routine_3]( w ) ;
	else h_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl22_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl22_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 21 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl22_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl22_K_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	pl_char_set( w, 2, 1 ) ;
	pl22_K_nage1( w ) ;
}

/* the knees, sped by the buttons, till he lets go or the one held breaks out */
static void pl22_K_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, -80, 64 ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			catch_dm_calc3( w, 33 ) ;
		}
		else catch_dm_calc3( w, 34 ) ;
		if( em->damage_new <= 0 || w->timer1 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 18 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 != 0 && pl_nige_check( w, em ) == 1 ) w->timer1 = 1 ;
}

static void pl22_K_nage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		catch_out( w, 22 ) ;
		ef_phit_set( w, -103, 70 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->xyz.x.w.h += ( w->chr_dir == 0 ) ? -32 : 32 ;
		pl_to_normal( w ) ;
	}
}

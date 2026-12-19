/* Mai Shiranui (character 20): her win poses, entrances, normal attacks, special moves, super combos
   and throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "hit.h"
#include "pl14_def.h"

static void pl14_win0( PLAYER_WORK *w ) ;
static void pl14_win1( PLAYER_WORK *w ) ;
static void pl14_win2( PLAYER_WORK *w ) ;
static void pl14_win3( PLAYER_WORK *w ) ;
static void pl14_appear0( PLAYER_WORK *w ) ;
static void pl14_appear1( PLAYER_WORK *w ) ;
static void pl14_appear020( PLAYER_WORK *w ) ;
static void pl14_appear021( PLAYER_WORK *w ) ;
static void pl14_appear220( PLAYER_WORK *w ) ;
static void pl14_appear221( PLAYER_WORK *w ) ;
static void pl14_nml_p00( PLAYER_WORK *w ) ;
static void pl14_nml_k00( PLAYER_WORK *w ) ;
static void pl14_nml_k02( PLAYER_WORK *w ) ;
static void pl14_sit_p00( PLAYER_WORK *w ) ;
static void pl14_sit_k00( PLAYER_WORK *w ) ;
static void pl14_sit_k02( PLAYER_WORK *w ) ;
int cmd_gc14_ck( PLAYER_WORK *w ) ;
static int cmd_kacyou_ck( PLAYER_WORK *w ) ;
static int cmd_ryuuen_ck( PLAYER_WORK *w ) ;
static int cmd_jmusasa_ck( PLAYER_WORK *w ) ;
static int cmd_musasa_ck( PLAYER_WORK *w ) ;
static int cmd_shinobi_ck( PLAYER_WORK *w ) ;
static int cmd_kagerou_ck( PLAYER_WORK *w ) ;
static int cmd_mizudori_ck( PLAYER_WORK *w ) ;
static int cmd_spshinobi_ck( PLAYER_WORK *w ) ;
static int cmd_benisuzaku_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl14_sp0( PLAYER_WORK *w ) ;
static void pl14_sp00( PLAYER_WORK *w ) ;
static void pl14_sp01( PLAYER_WORK *w ) ;
static void pl14_sp1( PLAYER_WORK *w ) ;
static void pl14_sp10( PLAYER_WORK *w ) ;
static void pl14_sp2( PLAYER_WORK *w ) ;
static void pl14_sp20( PLAYER_WORK *w ) ;
static void pl14_sp21( PLAYER_WORK *w ) ;
static void pl14_sp3( PLAYER_WORK *w ) ;
static void pl14_sp30( PLAYER_WORK *w ) ;
static void pl14_sp31( PLAYER_WORK *w ) ;
static void pl14_sp32( PLAYER_WORK *w ) ;
static void pl14_sp33( PLAYER_WORK *w ) ;
static void pl14_sp4( PLAYER_WORK *w ) ;
static void pl14_sp40( PLAYER_WORK *w ) ;
static void pl14_sp41( PLAYER_WORK *w ) ;
static void pl14_sp42( PLAYER_WORK *w ) ;
static void pl14_sp5( PLAYER_WORK *w ) ;
static void pl14_sp50( PLAYER_WORK *w ) ;
static void pl14_sp51( PLAYER_WORK *w ) ;
static void pl14_sp52( PLAYER_WORK *w ) ;
static void pl14_sp53( PLAYER_WORK *w ) ;
static void pl14_sp54( PLAYER_WORK *w ) ;
static void pl14_sp6( PLAYER_WORK *w ) ;
static void pl14_sp60( PLAYER_WORK *w ) ;
static void pl14_sp61( PLAYER_WORK *w ) ;
static void pl14_sp62( PLAYER_WORK *w ) ;
static void pl14_sp63( PLAYER_WORK *w ) ;
static void pl14_sp7( PLAYER_WORK *w ) ;
static void pl14_sp70( PLAYER_WORK *w ) ;
static void pl14_sp71( PLAYER_WORK *w ) ;
static void pl14_sp8( PLAYER_WORK *w ) ;
static void pl14_sp80( PLAYER_WORK *w ) ;
static void pl14_sp81( PLAYER_WORK *w ) ;
static void pl14_sp82( PLAYER_WORK *w ) ;
static void pl14_sp84( PLAYER_WORK *w ) ;
static void kabe_jmp_set_R( PLAYER_WORK *w ) ;
static void kabe_jmp_set_L( PLAYER_WORK *w ) ;
static void kabe_jmp_set( PLAYER_WORK *w, Sint32 x ) ;
static void pl14_sp9( PLAYER_WORK *w ) ;
static void pl14_sp90( PLAYER_WORK *w ) ;
static void pl14_sp91( PLAYER_WORK *w ) ;
static void pl14_sp92( PLAYER_WORK *w ) ;
static void pl14_sp93( PLAYER_WORK *w ) ;
static void pl14_sp94( PLAYER_WORK *w ) ;
static void pl14_spa( PLAYER_WORK *w ) ;
static void pl14_spa0( PLAYER_WORK *w ) ;
static void pl14_spa1( PLAYER_WORK *w ) ;
static void pl14_nage0( PLAYER_WORK *w ) ;
static void pl14_nage1( PLAYER_WORK *w ) ;
static void pl14_nage2( PLAYER_WORK *w ) ;
static void pl14_jnage0( PLAYER_WORK *w ) ;
static void pl14_jnage1( PLAYER_WORK *w ) ;
static void pl14_jnage2( PLAYER_WORK *w ) ;
static void pl14_jnage3( PLAYER_WORK *w ) ;

void pl14_init( PLAYER_WORK *w )
{
	efct14_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl14_win( PLAYER_WORK *w )
{
	static void ( *pl14_win_tbl[] )( PLAYER_WORK *w ) = {
		pl14_win0,
		pl14_win1,
		pl14_win2,
		pl14_win3,
	} ;

	pl14_win_tbl[w->routine_3]( w ) ;
}

static void pl14_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl14_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no */
static void pl14_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl14_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances: against Chun-Li and Joe her own		*/
/****************************************************************/
void pl14_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_appear0,
		pl14_appear1,
	} ;
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl14_appear020,
		pl14_appear021,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl14_appear220,
		pl14_appear221,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	switch( em->pl_type ){
	case PL_CHUN_LI :
		tbl0[w->routine_3]( w ) ;
		break ;
	case PL_JOE :
		tbl1[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl14_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl14_appear1( PLAYER_WORK *w )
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

/* against Chun-Li */
static void pl14_appear020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl14_appear021( PLAYER_WORK *w )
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

/* against Joe */
static void pl14_appear220( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl14_appear221( PLAYER_WORK *w )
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
void pl14_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl14_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl14_nml_k00,
		pl_atck_move,
		pl14_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sit_k00,
		pl_atck_move,
		pl14_sit_k02,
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

/* the punches, near or far */
static void pl14_nml_p00( PLAYER_WORK *w )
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

/* the kicks, near or far; forward and the far medium kick, a step (step 2) */
static void pl14_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 40 ) chr_no = 8 ;
		else {
			if( w->atck_lever & KEY_FORWARD ){
				w->routine_3 = 2 ;
				w->rate_x = 0x14000 ;
				w->rate_gx = 0 ;
			}
			chr_no = 9 ;
		}
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) chr_no = 10 ;
		else chr_no = 11 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl14_nml_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type ) pl_rate_dir_x( w ) ;
}

static void pl14_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks; the medium one slides (step 2) */
static void pl14_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 15 ) ;
		break ;
	case 1 :
		w->routine_3 = 2 ;
		w->rate_x = 0x98000 ;
		w->rate_gx = -0x10000 ;
		pl_atck_nml( w, 16 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl14_sit_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 = 1 ;
		pl_rate_clr( w ) ;
		pl_char_set( w, 3, 30 ) ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl14_jatck_set( PLAYER_WORK *w )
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
void pl14_special_ck( PLAYER_WORK *w )
{
	if( cmd_benisuzaku_ck( w ) ) return ;
	if( cmd_spshinobi_ck( w ) ) return ;
	if( cmd_mizudori_ck( w ) ) return ;
	if( cmd_kacyou_ck( w ) ) return ;
	if( cmd_ryuuen_ck( w ) ) return ;
	if( cmd_jmusasa_ck( w ) ) return ;
	if( cmd_musasa_ck( w ) ) return ;
	if( cmd_kagerou_ck( w ) ) return ;
	if( cmd_shinobi_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc14_ck( w ) ) return ;
}

int cmd_gc14_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ka Chou Sen, not while shot_out_cnt is set */
static int cmd_kacyou_ck( PLAYER_WORK *w )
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

/* Ryuu En Bu */
static int cmd_ryuuen_ck( PLAYER_WORK *w )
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

/* Kuuchuu Musasabi no Mai: in the air, high enough */
static int cmd_jmusasa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_214p_check( w, cw ) == 1 && w->jump_flag && land_pos_ck2( w, -22 ) == 0 && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Musasabi no Mai: the buttons kept for the wall she goes to */
static int cmd_musasa_ck( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;
	COM_WORK *cw = &w->com_w[8] ;

	if( chg_28p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		lw->musasabi_lever = cw->pl_check_cnt & 15 ;
		return 1 ;
	}
	return 0 ;
}

/* Hissatsu Shinobi Bachi */
static int cmd_shinobi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_41236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hishou Ryuu En Jin */
static int cmd_kagerou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( chg_28k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kagerou no Mai */
static int cmd_mizudori_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_236236p_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Chou Hissatsu Shinobi Bachi */
static int cmd_spshinobi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_2141236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Suichou no Mai: in the air, high enough */
static int cmd_benisuzaku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_214214p_check( w, cw ) == 1 && w->jump_flag && land_pos_ck2( w, -16 ) == 0 && super_ck( w ) == 1 && super_ok_ck2( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em14_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
		w->pl_atck_flag = 0 ;
	case 2 :
	case 7 :
	case 4 :
	case 8 :
		return 1 ;
		break ;
	case 0 :
		if( w->pl_shl_cnt ) break ;
		return 1 ;
		break ;
	case 6 :
		if( !w->jump_flag ) break ;
		return 1 ;
		break ;
	case 3 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	case 5 :
		return em_super_ck( w ) ;
		break ;
	case 9 :
		if( !w->jump_flag ) break ;
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves; the computer's are the same		*/
/****************************************************************/
void pl14_special( PLAYER_WORK *w )
{
	static void ( *pl14_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp0,
		pl14_sp1,
		pl14_sp2,
		pl14_sp3,
		pl14_sp4,
		pl14_sp5,
		pl14_sp6,
		pl14_sp7,
		pl14_sp8,
		pl14_sp9,
		pl14_spa,
	} ;

	pl14_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Ka Chou Sen											*/
/*==============================================================*/
static void pl14_sp0( PLAYER_WORK *w )
{
	static void ( *pl14_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp00,
		pl14_sp01,
		pl_suki_move,
	} ;

	pl14_sp0_tbl[w->routine_3]( w ) ;
}

static void pl14_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl14_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl14_00_set( w, 0 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl14_sp1( PLAYER_WORK *w )
{
	static void ( *pl14_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp10,
		pl_suki_move,
	} ;

	pl14_sp1_tbl[w->routine_3]( w ) ;
}

static void pl14_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 3 ) ;
}

/*==============================================================*/
/*			Ryuu En Bu											*/
/*==============================================================*/
static void pl14_sp2( PLAYER_WORK *w )
{
	static void ( *pl14_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp20,
		pl14_sp21,
	} ;

	pl14_sp2_tbl[w->routine_3]( w ) ;
}

static void pl14_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
}

/* the flame at cg_type; her steps by cg_prm */
static void pl14_sp21( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl14_00_set( w, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_prm != 0 ){
			if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kagerou no Mai										*/
/*==============================================================*/
static void pl14_sp3( PLAYER_WORK *w )
{
	static void ( *pl14_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp30,
		pl14_sp31,
		pl14_sp32,
		pl14_sp33,
		pl_suki_move,
	} ;

	pl14_sp3_tbl[w->routine_3]( w ) ;
}

static void pl14_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

static void pl14_sp31( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 36, 54 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
	}
}

/* her shots by cg_type till 4: 3 is the last, the greater at level 3 */
static void pl14_sp33( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 4 ) w->routine_3 ++ ;
	else if( w->cg_type ){
		if( w->cg_type == 3 ){
			lw->shot_no = w->cg_type ;
			if( w->atck_level != 2 ) pshl14_00_set( w, 3 ) ;
			else pshl14_00_set( w, 6 ) ;
			w->cg_type = 0 ;
		}
		else {
			lw->shot_no = w->cg_type ;
			pshl14_00_set( w, 2 ) ;
			w->cg_type = 0 ;
		}
	}
}

/*==============================================================*/
/*			Hissatsu Shinobi Bachi								*/
/*==============================================================*/
static void pl14_sp4( PLAYER_WORK *w )
{
	static void ( *pl14_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp40,
		pl14_sp41,
		pl14_sp42,
		pl_suki_move,
	} ;

	pl14_sp4_tbl[w->routine_3]( w ) ;
}

static void pl14_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 1 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 2 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x4000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 10 ) ;
}

/* a hop till cg_type, then the dash by strength at its 2 */
static void pl14_sp41( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->jump_flag = 1 ;
		pl_rate_add_x( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x60000 ;
			break ;
		case 1 :
			w->rate_x = 0x64000 ;
			break ;
		case 2 :
			w->rate_x = 0x68000 ;
			break ;
		}
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp42( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Chou Hissatsu Shinobi Bachi							*/
/*==============================================================*/
static void pl14_sp5( PLAYER_WORK *w )
{
	static void ( *pl14_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp50,
		pl14_sp51,
		pl14_sp52,
		pl14_sp53,
		pl14_sp54,
		pl_suki_move,
	} ;

	pl14_sp5_tbl[w->routine_3]( w ) ;
}

static void pl14_sp50( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	combo_calc( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 1 :
		w->rate_x = 0x68000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 2 :
		w->rate_x = 0 ;
		w->rate_y = 0x40000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x4000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl14_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->atck_level == 2 ) pl_spcom_ef( w, 0, 58 ) ;
		else pl_spcom_ef( w, -14, 44 ) ;
	}
}

static void pl14_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl14_sp53( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->jump_flag = 1 ;
		pl_rate_add_x( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x60000 ;
			break ;
		case 1 :
			w->rate_x = 0x68000 ;
			break ;
		case 2 :
			w->rate_x = 0xa0000 ;
			break ;
		}
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

/* her hits counted: enough by strength sets no_hit_flag */
static void pl14_sp54( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->no_hit_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 19 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	else if( w->hit_flag ){
		w->hit_flag = 0 ;
		lw->hit_cnt ++ ;
		switch( w->atck_level ){
		case 0 :
			if( lw->hit_cnt >= 4 ) w->no_hit_flag = 1 ;
			break ;
		case 1 :
			if( lw->hit_cnt >= 6 ) w->no_hit_flag = 1 ;
			break ;
		case 2 :
			if( lw->hit_cnt >= 9 ) w->no_hit_flag = 1 ;
			break ;
		}
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Kuuchuu Musasabi no Mai								*/
/*==============================================================*/
static void pl14_sp6( PLAYER_WORK *w )
{
	static void ( *pl14_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp60,
		pl14_sp61,
		pl14_sp62,
		pl14_sp63,
	} ;

	pl14_sp6_tbl[w->routine_3]( w ) ;
}

static void pl14_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x58000 ;
		break ;
	case 1 :
		w->rate_x = 0x7c000 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = -0x50000 ;
	w->rate_gy = 0 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

static void pl14_sp61( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_sp62( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 28 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp63( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			ef_gr_set( w, 0, 0 ) ;
		}
	}
}

/*==============================================================*/
/*			Hishou Ryuu En Jin									*/
/*==============================================================*/
static void pl14_sp7( PLAYER_WORK *w )
{
	static void ( *pl14_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp70,
		pl14_sp71,
		pl_suki_move,
	} ;

	pl14_sp7_tbl[w->routine_3]( w ) ;
}

/* its frames by strength */
static void pl14_sp70( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	switch( w->atck_level ){
	case 0 :
		lw->move_timer = 70 ;
		break ;
	case 1 :
		lw->move_timer = 85 ;
		break ;
	case 2 :
		lw->move_timer = 100 ;
		break ;
	}
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 31 ) ;
}

/* till the time is up or it hits */
static void pl14_sp71( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 34 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->hit_flag ){
			w->routine_3 ++ ;
			lw->move_timer = 0 ;
			pl_char_set( w, 2, w->atck_level + 34 ) ;
		}
	}
}

/*==============================================================*/
/*			Musasabi no Mai: to a wall, then down from it		*/
/*==============================================================*/
static void pl14_sp8( PLAYER_WORK *w )
{
	static void ( *pl14_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp80,
		pl14_sp81,
		pl14_sp82,
		pl_suki_move,
		pl14_sp84,
		pl_suki_move,
	} ;

	pl14_sp8_tbl[w->routine_3]( w ) ;
}

/* the wall behind or ahead by her buttons */
static void pl14_sp80( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->pl_oshi_flag = 1 ;
	lw->move_timer = 50 ;
	if( w->chr_dir == 0 ){
		if( !( lw->musasabi_lever & 4 ) ){
			w->chr_dir = 0 ;
			pl_char_set( w, 2, w->atck_level + 37 ) ;
			kabe_jmp_set_R( w ) ;
		}
		else {
			w->chr_dir = 1 ;
			pl_char_set( w, 2, w->atck_level + 40 ) ;
			kabe_jmp_set_L( w ) ;
		}
		w->rate_x = -w->rate_x ;
	}
	else {
		if( !( lw->musasabi_lever & 8 ) ){
			w->chr_dir = 1 ;
			pl_char_set( w, 2, w->atck_level + 37 ) ;
			kabe_jmp_set_L( w ) ;
		}
		else {
			w->chr_dir = 0 ;
			pl_char_set( w, 2, w->atck_level + 40 ) ;
			kabe_jmp_set_R( w ) ;
		}
	}
	w->rate_y = 0x90000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
}

/* no higher than 176: when the time is up she drops (step 4), else high at a wall (kabe_flag) she dives */
static void pl14_sp81( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl_rate_add( w ) ;
		if( land_pos_ck2( w, -176 ) == 0 ){
			land_pos_set( w ) ;
			w->xyz.y.w.h += 176 ;
		}
		lw->move_timer = lw->move_timer - 1 ;
		if( lw->move_timer == 0 ){
			w->routine_3 = 4 ;
			w->rate_x = 0x10000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 2, 43 ) ;
		}
		else if( land_pos_ck2( w, -64 ) == 0 && w->kabe_flag ){
			w->routine_3 ++ ;
			w->pl_oshi_flag = 0 ;
			switch( w->atck_level ){
			case 0 :
				w->rate_x = 0x70000 ;
				break ;
			case 1 :
				w->rate_x = 0x8c000 ;
				break ;
			case 2 :
				w->rate_x = 0xa8000 ;
				break ;
			}
			w->rate_y = -0x50000 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 2, w->atck_level + 44 ) ;
		}
	}
}

/* at cg_type she is kept 160 from the screen's middle */
static void pl14_sp82( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	else if( w->chr_dir ) w->xyz.x.l = scroll_work.center_x.l - 0xa00000 ;
	else w->xyz.x.l = scroll_work.center_x.l + 0xa00000 ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 47 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp84( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* her speed in x to the right wall */
static void kabe_jmp_set_R( PLAYER_WORK *w )
{
	Sint32 x ;

	x = scroll_work.center_x.l + 0x3400000 ;
	kabe_jmp_set( w, x ) ;
}

/* to the left */
static void kabe_jmp_set_L( PLAYER_WORK *w )
{
	Sint32 x ;

	x = scroll_work.center_x.l + 0x1c00000 ;
	kabe_jmp_set( w, x ) ;
}

/* the speed to reach x, at most 7 */
static void kabe_jmp_set( PLAYER_WORK *w, Sint32 x )
{
	x -= w->xyz.x.l + 0x2800000 ;
	w->rate_x = x / 256 * 12 ;
	if( w->rate_x >= 0x70000 ) w->rate_x = 0x70000 ;
	if( w->rate_x <= -0x70000 ) w->rate_x = -0x70000 ;
}

/*==============================================================*/
/*			Suichou no Mai										*/
/*==============================================================*/
static void pl14_sp9( PLAYER_WORK *w )
{
	static void ( *pl14_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp90,
		pl14_sp91,
		pl14_sp92,
		pl14_sp93,
		pl14_sp94,
		pl_suki_move,
	} ;

	pl14_sp9_tbl[w->routine_3]( w ) ;
}

static void pl14_sp90( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	w->rate_x = 0x80000 ;
	w->rate_y = -0x38000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 48 ) ;
}

static void pl14_sp91( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl14_sp93( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
	}
	else pl_char_move( w ) ;
}

/* her hits counted: the strength and 3 sets no_hit_flag */
static void pl14_sp94( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_rate_add( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		lw->hit_cnt ++ ;
		if( lw->hit_cnt >= w->atck_level + 3 ) w->no_hit_flag = 1 ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 52 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move, a lesser Ryuu En Bu					*/
/*==============================================================*/
static void pl14_spa( PLAYER_WORK *w )
{
	static void ( *pl14_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl14_spa0,
		pl14_spa1,
	} ;

	pl14_spa_tbl[w->routine_3]( w ) ;
}

static void pl14_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 0 ;
	pl_char_set( w, 2, 56 ) ;
}

static void pl14_spa1( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl14_00_set( w, 5 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_prm != 0 ){
			if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/****************************************************************/
/*			The throws: forward or back, and in the air			*/
/****************************************************************/
void pl14_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_nage0,
		pl14_nage1,
		pl14_nage2,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl14_jnage0,
		pl14_jnage1,
		pl14_jnage2,
		pl14_jnage3,
	} ;

	if( w->atck_status == 0 ){
		tbl[w->routine_3]( w ) ;
		if( w->nage_status == 0 ){
			if( w->cg_type == 0 ){
				catch_hosei1( w ) ;
				return ;
			}
			else land_pos_set( w ) ;
		}
	}
	else jtbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl14_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 0 ) pl_char_set( w, 2, 53 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 2, 54 ) ;
	}
	pl_at_mv_x( w ) ;
}

static void pl14_nage1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		if( w->nage_status ) ef_sp_gr_hit_set( w, 48, 0 ) ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( w->nage_status == 0 ) catch_out( w, 21 ) ;
		else catch_out( w, 22 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

static void pl14_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status == 1 ) w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		pl_to_normal( w ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

/* in the air: the opponent taken down to the floor */
static void pl14_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = -0x8000 ;
}

static void pl14_jnage1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_rate_add_y( w ) ;
		if( land_pos_ck2( w, -16 ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			w->xyz.y.w.h ++ ;
			w->rate_x = -0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x98000 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			cam_shake_set( 1 ) ;
			ef_sp_gr_hit_set( w, 0, 0 ) ;
			pl_char_set( w, 2, 55 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl14_jnage2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 47 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_jnage3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 15 ) ;
		pl_to_normal( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

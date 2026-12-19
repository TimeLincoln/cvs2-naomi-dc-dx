/* Yuri (character 28): her win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl1c_def.h"

static void pl1c_win0( PLAYER_WORK *w ) ;
static void pl1c_win1( PLAYER_WORK *w ) ;
static void pl1c_win2( PLAYER_WORK *w ) ;
static void pl1c_win3( PLAYER_WORK *w ) ;
static void pl1c_win4( PLAYER_WORK *w ) ;
static void pl1c_win5( PLAYER_WORK *w ) ;
static void pl1c_appear0( PLAYER_WORK *w ) ;
static void pl1c_appear1( PLAYER_WORK *w ) ;
static void pl1c_appear2( PLAYER_WORK *w ) ;
static void pl1c_appear3( PLAYER_WORK *w ) ;
static void pl1c_appear4( PLAYER_WORK *w ) ;
static void pl1c_nml_p00( PLAYER_WORK *w ) ;
static void pl1c_nml_k00( PLAYER_WORK *w ) ;
static void pl1c_nml_k02( PLAYER_WORK *w ) ;
static void pl1c_nml_k03( PLAYER_WORK *w ) ;
static void pl1c_sit_p00( PLAYER_WORK *w ) ;
static void pl1c_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc1c_ck( PLAYER_WORK *w ) ;
static int com_sp_hyaku_ck( PLAYER_WORK *w ) ;
static int com_sp_ukuuga_ck( PLAYER_WORK *w ) ;
static int com_sp_kuuga_ck( PLAYER_WORK *w ) ;
static int com_sp_koou_ck( PLAYER_WORK *w ) ;
static int com_sp_raiou_ck( PLAYER_WORK *w ) ;
static int com_sp_saiha_ck( PLAYER_WORK *w ) ;
static int com_sp_provoke_ck( PLAYER_WORK *w ) ;
static int com_sp_haou_ck( PLAYER_WORK *w ) ;
static int com_sp_hien_p_ck( PLAYER_WORK *w ) ;
static int com_sp_hien_k_ck( PLAYER_WORK *w ) ;
static void pl1c_sp0( PLAYER_WORK *w ) ;
static void pl1c_sp00( PLAYER_WORK *w ) ;
static void pl1c_sp01( PLAYER_WORK *w ) ;
static void pl1c_sp02( PLAYER_WORK *w ) ;
static void pl1c_sp03( PLAYER_WORK *w ) ;
static void pl1c_sp1( PLAYER_WORK *w ) ;
static void pl1c_sp10( PLAYER_WORK *w ) ;
static void pl1c_sp11( PLAYER_WORK *w ) ;
static void pl1c_sp12( PLAYER_WORK *w ) ;
static void pl1c_sp2( PLAYER_WORK *w ) ;
static void pl1c_sp20( PLAYER_WORK *w ) ;
static void pl1c_sp21( PLAYER_WORK *w ) ;
static void pl1c_sp22( PLAYER_WORK *w ) ;
static void pl1c_sp3( PLAYER_WORK *w ) ;
static void pl1c_sp30( PLAYER_WORK *w ) ;
static void pl1c_sp31( PLAYER_WORK *w ) ;
static void pl1c_sp32( PLAYER_WORK *w ) ;
static void pl1c_sp33( PLAYER_WORK *w ) ;
static void pl1c_sp34( PLAYER_WORK *w ) ;
static void pl1c_sp4( PLAYER_WORK *w ) ;
static void pl1c_sp40( PLAYER_WORK *w ) ;
static void pl1c_sp41( PLAYER_WORK *w ) ;
static void pl1c_sp42( PLAYER_WORK *w ) ;
static void pl1c_sp43( PLAYER_WORK *w ) ;
static void pl1c_sp5( PLAYER_WORK *w ) ;
static void pl1c_sp50( PLAYER_WORK *w ) ;
static void pl1c_sp51( PLAYER_WORK *w ) ;
static void pl1c_sp52( PLAYER_WORK *w ) ;
static void pl1c_sp6( PLAYER_WORK *w ) ;
static void pl1c_sp60( PLAYER_WORK *w ) ;
static void pl1c_sp7( PLAYER_WORK *w ) ;
static void pl1c_sp70( PLAYER_WORK *w ) ;
static void pl1c_sp71( PLAYER_WORK *w ) ;
static void pl1c_sp72( PLAYER_WORK *w ) ;
static void pl1c_sp73( PLAYER_WORK *w ) ;
static void pl1c_sp74( PLAYER_WORK *w ) ;
static void pl1c_sp8( PLAYER_WORK *w ) ;
static void pl1c_sp80( PLAYER_WORK *w ) ;
static void pl1c_sp81( PLAYER_WORK *w ) ;
static void pl1c_sp82( PLAYER_WORK *w ) ;
static void pl1c_sp83( PLAYER_WORK *w ) ;
static void pl1c_sp84( PLAYER_WORK *w ) ;
static void pl1c_sp85( PLAYER_WORK *w ) ;
static void pl1c_sp9( PLAYER_WORK *w ) ;
static void pl1c_sp90( PLAYER_WORK *w ) ;
static void pl1c_sp91( PLAYER_WORK *w ) ;
static void pl1c_sp92( PLAYER_WORK *w ) ;
static void pl1c_sp93( PLAYER_WORK *w ) ;
static void pl1c_sp94( PLAYER_WORK *w ) ;
static void pl1c_sp95( PLAYER_WORK *w ) ;
static void pl1c_sp96( PLAYER_WORK *w ) ;
static void pl1c_sp97( PLAYER_WORK *w ) ;
static void pl1c_sp98( PLAYER_WORK *w ) ;
static void pl1c_sp99( PLAYER_WORK *w ) ;
static void pl1c_sp9a( PLAYER_WORK *w ) ;
static void pl1c_spa( PLAYER_WORK *w ) ;
static void pl1c_spa0( PLAYER_WORK *w ) ;
static void pl1c_spa1( PLAYER_WORK *w ) ;
static void pl1c_spa2( PLAYER_WORK *w ) ;
static void pl1c_spa3( PLAYER_WORK *w ) ;
static void pl1c_nage0( PLAYER_WORK *w ) ;
static void pl1c_nage1( PLAYER_WORK *w ) ;
static void pl1c_nage3( PLAYER_WORK *w ) ;
static void pl1c_nage4( PLAYER_WORK *w ) ;
static void pl1c_nage5( PLAYER_WORK *w ) ;
static void pl1c_nage6( PLAYER_WORK *w ) ;
static void pl1c_jnage0( PLAYER_WORK *w ) ;
static void pl1c_jnage1( PLAYER_WORK *w ) ;
static void pl1c_jnage2( PLAYER_WORK *w ) ;
static void pl1c_jnage3( PLAYER_WORK *w ) ;
static void pl1c_jnage4( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl1c_init( PLAYER_WORK *w )
{
	efct1c_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl1c_win( PLAYER_WORK *w )
{
	static void ( *pl1c_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_win0,
		pl1c_win1,
		pl1c_win2,
		pl1c_win3,
		pl1c_win4,
		pl1c_win5,
	} ;

	pl1c_win_tbl[w->routine_3]( w ) ;
}

static void pl1c_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1c_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind, or its own when the system asks for it; held 1200 frames at most */
static void pl1c_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 0, 3, 4, 1, 0, 1, 0, 3, 4, 1, 0, 1, 0, 3,
	} ;

	w->routine_3 ++ ;
	w->timer = 1200 ;
	if( Sys->akebono_type == 1 ) pl_char_set( w, 0, 46 ) ;
	else pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

/* her voice at the pose's frame, held as long as it lasts */
static void pl1c_win3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = pl_speech( w, w->cg_type ) ;
		w->cg_type = 0 ;
	}
}

static void pl1c_win4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer == 0 ) w->routine_3 ++ ;
}

static void pl1c_win5( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: its own against Sakura, Ryo and Dan	*/
/****************************************************************/
void pl1c_appear( PLAYER_WORK *w )
{
	static void ( *pl1c_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_appear0,
		pl1c_appear1,
		pl1c_appear2,
		pl1c_appear3,
		pl1c_appear1,
		pl1c_appear4,
	} ;

	pl1c_appear_tbl[w->routine_3]( w ) ;
}

static void pl1c_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_SAKURA ){
		pl_char_set( w, 0, 80 ) ;
		return ;
	}
	if( em->pl_type == PL_RYO ){
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 81 ) ;
		return ;
	}
	if( em->pl_type == PL_DAN ){
		w->routine_3 = 5 ;
		w->timer = 140 ;
		pl_char_set( w, 0, 47 ) ;
		return ;
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	if( Rnd() & 1 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 82 ) ;
}

static void pl1c_appear1( PLAYER_WORK *w )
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

/* against Ryo: a hop at the frames that ask for it, then her voice */
static void pl1c_appear2( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		if( w->cg_prm ){
			pl_rate_add_y( w ) ;
			if( w->cg_prm == 1 ){
				w->cg_prm = 2 ;
				w->jump_flag = 1 ;
				ef_jmp_set( w ) ;
				w->rate_y = 0x66666 ;
				w->rate_gy = -0xa3d7 ;
			}
			if( w->cg_prm == 3 ){
				w->cg_prm = 2 ;
				land_pos_set( w ) ;
				w->jump_flag = 0 ;
				ef_gr_set( w, 0, 0 ) ;
				CpSnd_cm_vo_Req( w, 64 ) ;
			}
		}
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->timer = pl_speech( w, w->cg_type ) ;
			w->cg_type = 0 ;
		}
		pl_char_move( w ) ;
	}
}

static void pl1c_appear3( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* against Dan: a wait before the entrance's second part */
static void pl1c_appear4( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->routine_3 = 1 ;
		pl_char_set( w, 0, 83 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl1c_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_nml_k00,
		pl_atck_move,
		pl1c_nml_k02,
		pl1c_nml_k03,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sit_k00,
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
static void pl1c_nml_p00( PLAYER_WORK *w )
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

/* the kicks, near and far: forward with the middle one a hopping kick */
static void pl1c_nml_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 44 ) pl_atck_nml( w, 6 ) ;
		else pl_atck_nml( w, 7 ) ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 2 ;
			pl_atck_nml( w, 30 ) ;
		}
		else if( w->em_target_dist < 48 ) pl_atck_nml( w, 8 ) ;
		else pl_atck_nml( w, 9 ) ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) pl_atck_nml( w, 10 ) ;
		else pl_atck_nml( w, 11 ) ;
		break ;
	}
}

static void pl1c_nml_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x48000 ;
		w->rate_gx = -0x1800 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl1c_nml_k03( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 31 ) ;
	}
}

static void pl1c_sit_p00( PLAYER_WORK *w )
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

static void pl1c_sit_k00( PLAYER_WORK *w )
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
void pl1c_jatck_set( PLAYER_WORK *w )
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
void pl1c_special_ck( PLAYER_WORK *w )
{
	if( com_sp_hien_k_ck( w ) ) return ;
	if( com_sp_hien_p_ck( w ) ) return ;
	if( com_sp_haou_ck( w ) ) return ;
	if( com_sp_hyaku_ck( w ) ) return ;
	if( com_sp_ukuuga_ck( w ) ) return ;
	if( com_sp_kuuga_ck( w ) ) return ;
	if( com_sp_saiha_ck( w ) ) return ;
	if( com_sp_koou_ck( w ) ) return ;
	if( com_sp_raiou_ck( w ) ) return ;
	if( com_sp_provoke_ck( w ) ) return ;
	if( cmd_gc1c_ck( w ) ) return ;
}

int cmd_gc1c_ck( PLAYER_WORK *w )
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

static int com_sp_hyaku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* move 4's follow-up: its command again, late in move 4's heavy one and still in the air */
static int com_sp_ukuuga_ck( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;
	COM_WORK *cw = &w->com_w[5] ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 4
	 && w->atck_level == 2 && w->routine_3 >= 2 && cmd_623p_check( w, cw ) == 1 ){
		if( w->pl_sw_buff.trg & KEY_HP && land_pos_ck( w ) != 1 ){
			lw->follow_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int com_sp_kuuga_ck( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		lw->follow_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_koou_ck( PLAYER_WORK *w )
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

static int com_sp_raiou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_saiha_ck( PLAYER_WORK *w )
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

static int com_sp_provoke_ck( PLAYER_WORK *w )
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

static int com_sp_haou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_641236p_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_hien_p_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_23623p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_hien_k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_2363214k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another: moves 0 to 2 only while no shot is out */
int em1c_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 4 :
	case 5 :
		return 1 ;
	default :
		break ;
	case 0 :
	case 2 :
	case 1 :
		if( w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 7 :
		if( w->pl_shl_cnt ) break ;
	case 8 :
	case 9 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl1c_special( PLAYER_WORK *w )
{
	static void ( *pl1c_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp0,
		pl1c_sp1,
		pl1c_sp2,
		pl1c_sp3,
		pl1c_sp4,
		pl1c_sp5,
		pl1c_sp6,
		pl1c_sp7,
		pl1c_sp8,
		pl1c_sp9,
		pl1c_spa,
	} ;

	pl1c_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: a hop and a shot down from it		*/
/*==============================================================*/
static void pl1c_sp0( PLAYER_WORK *w )
{
	static void ( *pl1c_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp00,
		pl1c_sp01,
		pl1c_sp02,
		pl1c_sp03,
		pl_suki_move,
	} ;

	pl1c_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp00( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 60 ) ;
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x3c00 ;
		break ;
	case 1 :
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x3e00 ;
		break ;
	case 2 :
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x4000 ;
		break ;
	}
	ef_jmp_set( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl1c_sp01( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add_y( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pshl1c_00_set( w, w->atck_level + 3 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 6 ) ;
	}
}

static void pl1c_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 1: a shot								*/
/*==============================================================*/
static void pl1c_sp1( PLAYER_WORK *w )
{
	static void ( *pl1c_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp10,
		pl1c_sp11,
		pl1c_sp12,
		pl_suki_move,
	} ;

	pl1c_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 9 ) ;
}

static void pl1c_sp11( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl1c_00_set( w, w->atck_level + 6 ) ;
	}
	pl_char_move( w ) ;
}

/* held till the shot is gone */
static void pl1c_sp12( PLAYER_WORK *w )
{
	if( !w->pl_shl_adrs ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 2: a blast at arm's length				*/
/*==============================================================*/
static void pl1c_sp2( PLAYER_WORK *w )
{
	static void ( *pl1c_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp20,
		pl1c_sp21,
		pl1c_sp22,
		pl_suki_move,
	} ;

	pl1c_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl1c_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pshl1c_00_set( w, w->atck_level + 9 ) ;
	}
}

static void pl1c_sp22( PLAYER_WORK *w )
{
	if( !w->pl_shl_adrs ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 3: a rush that catches and slaps		*/
/*==============================================================*/
static void pl1c_sp3( PLAYER_WORK *w )
{
	static void ( *pl1c_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp30,
		pl1c_sp31,
		pl1c_sp32,
		pl1c_sp33,
		pl1c_sp34,
		pl_suki_move,
	} ;

	pl1c_sp3_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp30( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = w->chr_dir ? 0x60000 : -0x60000 ;
		w->rate_gx = w->chr_dir ? 0 : 0 ;
		lw->rush_timer = 20 ;
		break ;
	case 1 :
		w->rate_x = w->chr_dir ? 0x60000 : -0x60000 ;
		w->rate_gx = w->chr_dir ? 0 : 0 ;
		lw->rush_timer = 32 ;
		break ;
	case 2 :
		w->rate_x = w->chr_dir ? 0x60000 : -0x60000 ;
		w->rate_gx = w->chr_dir ? 0 : 0 ;
		lw->rush_timer = 44 ;
		break ;
	}
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
}

/* the rush: a catch, or a stop at its time, a hit or the screen's side */
static void pl1c_sp31( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;

	if( !w->cg_type ) pl_rate_add_x( w ) ;
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
		w->timer0 = w->atck_level + 2 ;
		ef_phit_spe_set( w, -50, 60 ) ;
	}
	else if( -- lw->rush_timer == 0 || w->hit_flag < 0 || ( !w->chr_dir && w->kabe_flag == 1 )
	 || ( w->chr_dir == 1 && w->kabe_flag == 2 ) ){
		w->routine_3 ++ ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
		if( w->hit_flag < 0 ){
			w->rate_x = - w->rate_x ;
			w->rate_gx = - ( w->rate_x / 30 ) ;
			pl_char_set( w, 2, w->atck_level + 27 ) ;
			w->jump_flag = 1 ;
			w->rate_y = 0x66666 ;
			w->rate_gy = -0x6d3a ;
			w->rate_x = w->chr_dir ? -0x22222 : 0x22222 ;
			w->rate_gx = 0 ;
		}
		else {
			pl_char_set( w, 2, w->atck_level + 30 ) ;
			w->rate_gx = - ( w->rate_x / 20 ) ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
		}
	}
	else pl_char_move( w ) ;
}

/* slowing to a stop, or bounced back off a hit, till the screen's side or the ground */
static void pl1c_sp32( PLAYER_WORK *w )
{
	if( ( w->chr_dir == 0 && w->kabe_flag == 1 ) || ( w->chr_dir == 1 && w->kabe_flag == 2 ) ){
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 96 ) ;
		return ;
	}
	if( !w->cg_type ){
		pl_rate_add_x( w ) ;
		if( w->jump_flag ){
			pl_rate_add_y( w ) ;
			if( land_pos_ck( w ) == 1 ){
				w->routine_3 = 5 ;
				pl_char_set( w, 2, 96 ) ;
				w->jump_flag = 0 ;
				land_pos_set( w ) ;
				ef_gr_set( w, 0, 0 ) ;
			}
		}
	}
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 96 ) ;
		land_pos_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the slaps, as many as the strength */
static void pl1c_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 2 ) catch_dm_calc( w, w->atck_level + 85 ) ;
		ef_phit_spe_set( w, -31, 78 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
}

static void pl1c_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 2 ) catch_dm_calc( w, w->atck_level + 85 ) ;
		ef_phit_spe_set( w, -31, 78 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 88 ) ;
		ef_phit_spe_set( w, -31, 78 ) ;
	}
}

/*==============================================================*/
/*			Special move 4: a rising punch, and its follow-up	*/
/*==============================================================*/
static void pl1c_sp4( PLAYER_WORK *w )
{
	static void ( *pl1c_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp40,
		pl1c_sp41,
		pl1c_sp42,
		pl1c_sp43,
	} ;

	pl1c_sp4_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = w->chr_dir ? 0x40000 : -0x40000 ;
		w->rate_gx = w->chr_dir ? -0x1000 : 0x1000 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = w->chr_dir ? 0x44000 : -0x44000 ;
		w->rate_gx = w->chr_dir ? -0x1000 : 0x1000 ;
		w->rate_y = 0x6c000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = w->chr_dir ? 0x48000 : -0x48000 ;
		w->rate_gx = w->chr_dir ? -0x1000 : 0x1000 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
		break ;
	}
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
}

static void pl1c_sp41( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		w->cg_prm = 0 ;
		CpSnd_cm_vo_Req( w, 33 ) ;
	}
	if( w->cg_type ){
		if( w->cg_type == 2 ) pl_rate_add_x( w ) ;
		else pl_rate_add( w ) ;
		if( w->rate_x == 0 ) w->rate_gx = 0 ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 36 ) ;
		}
	}
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 2 ;
		if( w->chr_dir ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
}

static void pl1c_sp42( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_x == 0 ) w->rate_gx = 0 ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* landed: the follow-up, if a player asked for it, as move 5 */
static void pl1c_sp43( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
	if( !w->pl_enemy_flag && lw->follow_flag ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
	}
}

/*==============================================================*/
/*			Special move 5: move 4's follow-up, a second rise	*/
/*==============================================================*/
static void pl1c_sp5( PLAYER_WORK *w )
{
	static void ( *pl1c_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp50,
		pl1c_sp51,
		pl1c_sp52,
		pl_suki_move,
	} ;

	pl1c_sp5_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x20000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0x4000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 42 ) ;
}

static void pl1c_sp51( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		w->cg_prm = 0 ;
		CpSnd_cm_vo_Req( w, 33 ) ;
	}
	if( w->cg_type != 0 ){
		pl_rate_add( w ) ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 43 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1c_sp52( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl1c_sp6( PLAYER_WORK *w )
{
	static void ( *pl1c_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp60,
		pl_suki_move,
	} ;

	pl1c_sp6_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 45 ) ;
}

/*==============================================================*/
/*			Super combo 7: a great shot							*/
/*==============================================================*/
static void pl1c_sp7( PLAYER_WORK *w )
{
	static void ( *pl1c_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp70,
		pl1c_sp71,
		pl1c_sp72,
		pl1c_sp73,
		pl1c_sp74,
		pl_suki_move,
	} ;

	pl1c_sp7_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 46 ) ;
}

static void pl1c_sp71( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -13, 53 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp72( PLAYER_WORK *w )
{
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp73( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 35 ;
		pshl1c_00_set( w, w->atck_level ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 49 ) ;
	}
}

/*==============================================================*/
/*			Super combo 8: a rush into a rising punch			*/
/*==============================================================*/
static void pl1c_sp8( PLAYER_WORK *w )
{
	static void ( *pl1c_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp80,
		pl1c_sp81,
		pl1c_sp82,
		pl1c_sp83,
		pl1c_sp84,
		pl1c_sp85,
		pl_suki_move,
	} ;

	pl1c_sp8_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 50 ) ;
}

static void pl1c_sp81( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 61 ) ;
	}
	pl_char_move( w ) ;
}

/* the rush, till its frames start the rise or it slows to a stop */
static void pl1c_sp82( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[6] = {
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
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
	}
	if( w->cg_type == 0 ){
		if( w->pl_special_req ){
			w->pl_special_req = 0 ;
			super_time_set( w ) ;
			ef_smoke_attack_set( w, 16 ) ;
		}
		pl_rate_dir_x( w ) ;
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl1c_sp83( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	else {
		if( w->cg_type == 0 ){
			if( w->jump_flag == 0 ){
				w->jump_flag = 1 ;
				ef_jmp_set( w ) ;
				if( w->atck_level == 1 ) CpSnd_pl_vo_Req( w, 34 ) ;
				CpSnd_cm_vo_Req( w, 33 ) ;
				CpSnd_cm_vo_Req( w, 60 ) ;
			}
			pl_rate_add_y( w ) ;
		}
		pl_rate_dir_x( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp84( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 53 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp85( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 56 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Super combo 9: a rushing kick that catches, and		*/
/*			the kicks up after the opponent						*/
/*==============================================================*/
static void pl1c_sp9( PLAYER_WORK *w )
{
	static void ( *pl1c_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp90,
		pl1c_sp91,
		pl1c_sp92,
		pl1c_sp93,
		pl1c_sp94,
		pl1c_sp95,
		pl1c_sp96,
		pl1c_sp97,
		pl1c_sp98,
		pl1c_sp99,
		pl1c_sp9a,
	} ;

	pl1c_sp9_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 59 ) ;
}

static void pl1c_sp91( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp92( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer0 = 30 ;
		w->rate_x = w->chr_dir ? 0x80000 : -0x80000 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 62 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	pl_char_move( w ) ;
}

/* the rush: a catch, a hop back off a hit, or a stop at its time */
static void pl1c_sp93( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( w->cg_type ){
		pl_char_move( w ) ;
		return ;
	}
	pl_rate_add_x( w ) ;
	if( w->hit_flag < 0 ){
		w->routine_3 = 6 ;
		w->jump_flag = 1 ;
		w->rate_x = w->chr_dir ? -0x38000 : 0x38000 ;
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x5800 ;
		pl_char_set( w, 2, w->atck_level + 65 ) ;
		ef_jmp_set( w ) ;
		return ;
	}
	if( w->hit_flag ){
		em = w->vs_player ;
		w->routine_3 ++ ;
		ok_catch( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		w->muteki_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 3 ;
			break ;
		case 1 :
			w->timer0 = 5 ;
			break ;
		case 2 :
			w->timer0 = 7 ;
			break ;
		}
		w->jump_flag = 1 ;
		w->rate_y = 0x1800 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, w->atck_level + 68 ) ;
		ef_jmp_set( w ) ;
		catch_hosei0( w ) ;
		catch_out( w, 81 ) ;
	}
	else if( -- w->timer0 <= 0 ){
		w->routine_3 = 7 ;
		w->rate_gx = w->chr_dir ? -0xaaaa : 0xaaaa ;
		pl_char_set( w, 2, w->atck_level + 71 ) ;
	}
	pl_char_move( w ) ;
}

/* the kicks up, one at each of the frames that ask for one; the heavy one ends on its own */
static void pl1c_sp94( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 <= 0 ){
			if( w->atck_level == 2 ){
				w->routine_3 = 8 ;
				w->rate_x = w->chr_dir ? -0x18000 : 0x18000 ;
				pl_char_set( w, 2, 74 ) ;
				w->rate_y = 0x6c000 ;
				w->rate_gy = -0x6c00 ;
			}
			else {
				w->routine_3 ++ ;
				w->xyz.y.l += 0x200000 ;
				w->rate_x = w->chr_dir ? -0x3c000 : 0x3c000 ;
				w->rate_y = 0x7b6db ;
				w->rate_gy = -0x8d0f ;
				pl_char_set( w, 2, w->atck_level + 75 ) ;
			}
		}
	}
	pl_char_move( w ) ;
}

static void pl1c_sp95( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = w->rate_gx = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 78 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp96( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		pl_char_set( w, 2, w->atck_level + 81 ) ;
	}
}

static void pl1c_sp97( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl1c_sp98( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_add_y( w ) ;
	if( w->cg_prm ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl1c_sp99( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_add_y( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 84 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp9a( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
	if( w->cg_type ) w->cg_type = 0 ;
}

/*==============================================================*/
/*			The EX move: move 4's light rise					*/
/*==============================================================*/
static void pl1c_spa( PLAYER_WORK *w )
{
	static void ( *pl1c_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_spa0,
		pl1c_spa1,
		pl1c_spa2,
		pl1c_spa3,
	} ;

	pl1c_spa_tbl[w->routine_3]( w ) ;
}

static void pl1c_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = w->chr_dir ? 0x40000 : -0x40000 ;
	w->rate_gx = w->chr_dir ? -0x1000 : 0x1000 ;
	w->rate_y = 0x50000 ;
	w->rate_gy = -0x6000 ;
#ifdef CVS2_REV2
	pl_char_set( w, 2, 92 ) ;
#else
	w->jump_flag = 1 ;
	pl_char_set( w, 2, 92 ) ;
	ef_jmp_set( w ) ;
#endif
}

static void pl1c_spa1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
#ifdef CVS2_REV2
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
#endif
		w->cg_prm = 0 ;
		CpSnd_cm_vo_Req( w, 33 ) ;
	}
	if( w->cg_type ){
		if( w->cg_type == 2 ) pl_rate_add_x( w ) ;
		else pl_rate_add( w ) ;
		if( w->rate_x == 0 ) w->rate_gx = 0 ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 93 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1c_spa2( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_x == 0 ) w->rate_gx = 0 ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 94 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1c_spa3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: on the ground, forward or behind, and	*/
/*			in the air											*/
/****************************************************************/
void pl1c_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1c_nage0,
		pl1c_nage1,
		pl_suki_move,
		pl1c_nage3,
		pl1c_nage4,
		pl1c_nage5,
		pl1c_nage6,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_jnage0,
		pl1c_jnage1,
		pl1c_jnage2,
		pl1c_jnage3,
		pl1c_jnage4,
	} ;

	if( w->atck_status ){
		if( !w->nage_status ) j_tbl[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1c_nage0( PLAYER_WORK *w )
{
	if( !w->nage_status ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 85 ) ;
	}
	else {
		w->routine_3 = 3 ;
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 2, 86 ) ;
	}
}

static void pl1c_nage1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 2 ) CpSnd_cm_vo_Req( w, 33 ) ;
		else ef_phit_set( w, -31, 78 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 66 ) ;
	}
}

static void pl1c_nage3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 67 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->xyz.x.w.h += w->chr_dir ? -w->cg_prm : w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/* thrown: a hop back over the opponent */
static void pl1c_nage4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = w->chr_dir ? 0 : 0 ;
		w->rate_y = 0x45d17 ;
		w->rate_gy = -0x32c6 ;
		pl_char_set( w, 2, 95 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->xyz.x.w.h += w->chr_dir ? -w->cg_prm : w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1c_nage5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		pl_char_set( w, 2, 88 ) ;
	}
}

static void pl1c_nage6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

static void pl1c_jnage0( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	w->routine_3 ++ ;
	pl_char_set( w, 2, 87 ) ;
	if( w->rate_y > 0 ) w->rate_y = 0 ;
}

/* down with the opponent, slammed */
static void pl1c_jnage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			ef_gr_set( w, 0, 0 ) ;
			ef_sp_gr_hit_set( w, -32, 0 ) ;
			pl_down3_sd( w ) ;
			pl_kick1_sd( w ) ;
			pl_char_set( w, 2, 89 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* the opponent turned and thrown, and a leap back off */
static void pl1c_jnage2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		catch_out( w, 77 ) ;
		em->chr_dir ^= 1 ;
		w->jump_flag = 1 ;
		w->rate_x = w->chr_dir ? 0x24924 : -0x24924 ;
		w->rate_gx = w->chr_dir ? -0xa72 : 0xa72 ;
		w->rate_y = 0x49249 ;
		w->rate_gy = -0x29cb ;
		pl_char_set( w, 2, 90 ) ;
	}
}

static void pl1c_jnage3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 91 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_jnage4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

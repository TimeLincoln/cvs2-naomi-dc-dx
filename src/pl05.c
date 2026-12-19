/* Dhalsim (character 05): his win poses, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl05_def.h"

static void pl05_win0( PLAYER_WORK *w ) ;
static void pl05_win1( PLAYER_WORK *w ) ;
static void pl05_win2( PLAYER_WORK *w ) ;
static void type0_win( PLAYER_WORK *w ) ;
static void type1_win( PLAYER_WORK *w ) ;
static void pl05_app_int( PLAYER_WORK *w ) ;
static void pl05_app_mov( PLAYER_WORK *w ) ;
static void pl05_nml_p00( PLAYER_WORK *w ) ;
static void pl05_nml_k00( PLAYER_WORK *w ) ;
static void pl05_sit_p00( PLAYER_WORK *w ) ;
static void pl05_sit_k00( PLAYER_WORK *w ) ;
static void pl05_sit_k02( PLAYER_WORK *w ) ;
static void pl05_jatck00( PLAYER_WORK *w ) ;
int cmd_gc05_ck( PLAYER_WORK *w ) ;
static int com_ground( PLAYER_WORK *w ) ;
static int com_tenpest( PLAYER_WORK *w ) ;
static int com_volkeino( PLAYER_WORK *w ) ;
static int com_terepo( PLAYER_WORK *w ) ;
static int com_terepo_f( PLAYER_WORK *w ) ;
static int com_terepo0( PLAYER_WORK *w ) ;
static int com_terepo0_f( PLAYER_WORK *w ) ;
static int com_flame( PLAYER_WORK *w ) ;
static int com_blast( PLAYER_WORK *w ) ;
static int com_fire( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl05_sp0( PLAYER_WORK *w ) ;
static void pl05_sp00( PLAYER_WORK *w ) ;
static void pl05_sp01( PLAYER_WORK *w ) ;
static void pl05_sp1( PLAYER_WORK *w ) ;
static void pl05_sp10( PLAYER_WORK *w ) ;
static void pl05_sp11( PLAYER_WORK *w ) ;
static void pl05_sp12( PLAYER_WORK *w ) ;
static void pl05_sp2( PLAYER_WORK *w ) ;
static void pl05_sp20( PLAYER_WORK *w ) ;
static void pl05_sp21( PLAYER_WORK *w ) ;
static void pl05_sp22( PLAYER_WORK *w ) ;
static void pl05_sp3( PLAYER_WORK *w ) ;
static void pl05_sp30( PLAYER_WORK *w ) ;
static void pl05_sp31( PLAYER_WORK *w ) ;
static void pl05_sp32( PLAYER_WORK *w ) ;
static void pl05_sp33( PLAYER_WORK *w ) ;
static void pl05_sp4( PLAYER_WORK *w ) ;
static void pl05_sp5( PLAYER_WORK *w ) ;
static void pl05_sp6( PLAYER_WORK *w ) ;
static void pl05_sp7( PLAYER_WORK *w ) ;
static void pl05_sp8( PLAYER_WORK *w ) ;
static void pl05_sp9( PLAYER_WORK *w ) ;
static void pl05_spa( PLAYER_WORK *w ) ;
static void pl05_spd( PLAYER_WORK *w ) ;
static void pl05_sp40( PLAYER_WORK *w ) ;
static void pl05_sp50( PLAYER_WORK *w ) ;
static void pl05_sp51( PLAYER_WORK *w ) ;
static void pl05_sp60( PLAYER_WORK *w ) ;
static void pl05_sp61( PLAYER_WORK *w ) ;
static void pl05_sp62( PLAYER_WORK *w ) ;
static void pl05_sp63( PLAYER_WORK *w ) ;
static void pl05_sp64( PLAYER_WORK *w ) ;
static void pl05_sp70( PLAYER_WORK *w ) ;
static void pl05_sp71( PLAYER_WORK *w ) ;
static void pl05_sp80( PLAYER_WORK *w ) ;
static void pl05_sp81( PLAYER_WORK *w ) ;
static void pl05_sp82( PLAYER_WORK *w ) ;
static void pl05_sp83( PLAYER_WORK *w ) ;
static void pl05_sp84( PLAYER_WORK *w ) ;
static void pl05_sp90( PLAYER_WORK *w ) ;
static void pl05_sp91( PLAYER_WORK *w ) ;
static void pl05_sp92( PLAYER_WORK *w ) ;
static void pl05_sp93( PLAYER_WORK *w ) ;
static void pl05_sp94( PLAYER_WORK *w ) ;
static void pl05_spa0( PLAYER_WORK *w ) ;
static void pl05_spa1( PLAYER_WORK *w ) ;
static void pl05_spa2( PLAYER_WORK *w ) ;
static void pl05_spa3( PLAYER_WORK *w ) ;
static void pl05_spa4( PLAYER_WORK *w ) ;
static void pl05_spd0( PLAYER_WORK *w ) ;
static void pl05_spd1( PLAYER_WORK *w ) ;
static void pl05_P_nage0( PLAYER_WORK *w ) ;
static void pl05_P_nage1( PLAYER_WORK *w ) ;
static void pl05_P_nage2( PLAYER_WORK *w ) ;
static void pl05_K_nage0( PLAYER_WORK *w ) ;
static void pl05_K_nage1( PLAYER_WORK *w ) ;
static void pl05_K_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects: none to set up							*/
/****************************************************************/
void pl05_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl05_win( PLAYER_WORK *w )
{
	static void ( *pl05_win_tbl[] )( PLAYER_WORK *w ) = {
		pl05_win0,
		pl05_win1,
		pl05_win2,
	} ;

	pl05_win_tbl[w->routine_3]( w ) ;
}

static void pl05_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl05_win1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !Sys->slow_timer0 ){
		w->routine_3 ++ ;
		PL05_LW( w )->win_step = 0 ;
		w->type = w->win_pause_no ;
	}
}

static void pl05_win2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		type0_win,
		type1_win,
		type0_win,
		type1_win,
		type0_win,
#ifdef CVS2_REV2
		type0_win,
#else
		type1_win,
#endif
	} ;

	tbl[w->type]( w ) ;
}

/* floating up and down */
static void type0_win( PLAYER_WORK *w )
{
	if( !PL05_LW( w )->win_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL05_LW( w )->win_step ++ ;
		w->timer0 = 120 ;
		w->rate_y = 0 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->rate_y += 0x400 ;
			w->xyz.y.l = w->land_pos + get_cos( w->rate_y ) * 10 ;
		}
		if( w->timer0 -- == 0 ) score_wait_set( w ) ;
	}
}

static void type1_win( PLAYER_WORK *w )
{
	if( !PL05_LW( w )->win_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL05_LW( w )->win_step ++ ;
		w->timer0 = 120 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->timer0 -- == 0 ) score_wait_set( w ) ;
	}
}

/****************************************************************/
/*			The entrance: one of two at random					*/
/****************************************************************/
void pl05_appear( PLAYER_WORK *w )
{
	static void ( *pl05_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl05_app_int,
		pl05_app_mov,
	} ;

	pl05_appear_tbl[w->routine_3]( w ) ;
}

static void pl05_app_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	if( Rnd() & 1 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 80 ) ;
}

static void pl05_app_mov( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pls05_set( w, 0, 0 ) ;
	}
	pl_suki_move( w ) ;
}

/****************************************************************/
/*			The normal attacks: with the stick back, the far	*/
/*			ones													*/
/****************************************************************/
void pl05_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl05_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl05_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sit_k00,
		pl_atck_move,
		pl05_sit_k02,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl05_jatck00,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 1 ){
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 2 ) j_tbl[w->routine_3]( w ) ;
}

static void pl05_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_lever & KEY_BACK ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_BACK ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_BACK ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl05_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_lever & KEY_BACK ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_BACK ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_BACK ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl05_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 12 ) ;
		else pl_atck_nml( w, 30 ) ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 13 ) ;
		else pl_atck_nml( w, 31 ) ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 14 ) ;
		else pl_atck_nml( w, 32 ) ;
		break ;
	}
}

/* the crouching kicks: without the stick back, a slide */
static void pl05_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 15 ) ;
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x80000 ;
			w->rate_gx = -0x10000 ;
			pl_atck_nml( w, 33 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
		break ;
	case 1 :
		if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 16 ) ;
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x98000 ;
			w->rate_gx = -0x10000 ;
			pl_atck_nml( w, 34 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
		break ;
	case 2 :
		if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 17 ) ;
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0xb0000 ;
			w->rate_gx = -0x10000 ;
			pl_atck_nml( w, 35 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
		break ;
	}
}

/* the slide, till its speed runs out */
static void pl05_sit_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 = 1 ;
		pl_rate_clr( w ) ;
		pl_char_set( w, 3, w->atck_level + 36 ) ;
	}
}

/****************************************************************/
/*			The jumping attacks: down with a kick high enough,	*/
/*			the drill											*/
/****************************************************************/
void pl05_jatck_set( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 = 3 ;
	if( !w->atck_kind && w->atck_level == 2 && w->atck_lever & KEY_DOWN && w->land_pos + 48 < w->xyz.y.w.h ){
		w->atck_status = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		w->rate_x = 0x54000 ;
		if( 0 ) w->rate_x = 0x54000 ;	/* left out of the build */
		w->rate_gx = 0 ;
		w->rate_y = -0x1f000 ;
		w->rate_gy = 0 ;
		rate_x_dir( w ) ;
		pl_atck_nml( w, 51 ) ;
		return ;
	}
	if( w->atck_kind && w->atck_lever & KEY_DOWN && w->land_pos + 48 < w->xyz.y.w.h ){
		w->atck_status = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x54000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x1f000 ;
			w->rate_gy = 0 ;
			break ;
		case 1 :
			w->rate_x = 0x34000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x2e000 ;
			w->rate_gy = 0 ;
			break ;
		case 2 :
			w->rate_x = 0x14000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x3d000 ;
			w->rate_gy = 0 ;
			break ;
		}
		rate_x_dir( w ) ;
		pl_atck_nml( w, w->atck_level + 52 ) ;
		return ;
	}
	{
		if( w->dir == 0 ){
			if( !w->atck_kind ){
				switch( w->atck_level ){
				case 0 :
					no = 18 ;
					break ;
				case 1 :
					no = 19 ;
					break ;
				case 2 :
					no = 20 ;
					break ;
				}
			}
			else {
				switch( w->atck_level ){
				case 0 :
					no = 21 ;
					break ;
				case 1 :
					no = 22 ;
					break ;
				case 2 :
					no = 23 ;
					break ;
				}
			}
		}
		else {
			if( !w->atck_kind ){
				switch( w->atck_level ){
				case 0 :
					no = 24 ;
					break ;
				case 1 :
					no = 25 ;
					break ;
				case 2 :
					no = 26 ;
					break ;
				}
			}
			else {
				switch( w->atck_level ){
				case 0 :
					no = 27 ;
					break ;
				case 1 :
					no = 28 ;
					break ;
				case 2 :
					no = 29 ;
					break ;
				}
			}
		}
		if( ( w->atck_lever & KEY_BACK ) != KEY_BACK ) no += 21 ;
		pl_atck_nml( w, no ) ;
	}
}

/* the drill, down to the floor */
static void pl05_jatck00( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->timer += 5 ;
	}
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl05_special_ck( PLAYER_WORK *w )
{
	if( com_tenpest( w ) ) return ;
	if( com_ground( w ) ) return ;
	if( com_volkeino( w ) ) return ;
	if( com_terepo( w ) ) return ;
	if( com_terepo_f( w ) ) return ;
	if( com_terepo0( w ) ) return ;
	if( com_terepo0_f( w ) ) return ;
	if( com_flame( w ) ) return ;
	if( com_blast( w ) ) return ;
	if( com_fire( w ) ) return ;
	if( com_provoke( w ) ) return ;
	if( cmd_gc05_ck( w ) ) return ;
}

int cmd_gc05_ck( PLAYER_WORK *w )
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

/* the Yoga Inferno */
static int com_ground( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Strike, at level 3 only */
static int com_tenpest( PLAYER_WORK *w )
{
	if( cmd_6321463214p_check( w, &w->com_w[9] ) == 1 && super3_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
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

/* the Yoga Stream */
static int com_volkeino( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Teleports, with three punches or kicks; once in a jump */
static int com_terepo( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_623p_check( w, cw ) == 1 && cmd_PP_check( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 3 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 0 ;
				pl_sp_punch( w, cw ) ;
				w->atck_kind = 0 ;
				w->atck_level = 0 ;
				return 1 ;
			}
		}
		else if( !PL05_LW( w )->air_move_flag && pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->pl_atck_flag = 0 ;
			pl_sp_punch( w, cw ) ;
			w->atck_kind = 0 ;
			w->atck_level = 0 ;
			PL05_LW( w )->air_move_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int com_terepo_f( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( cmd_623k_check( w, cw ) == 1 && cmd_KK_check( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 3 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 0 ;
				pl_sp_kick( w, cw ) ;
				w->atck_kind = 1 ;
				w->atck_level = 0 ;
				return 1 ;
			}
		}
		else if( !PL05_LW( w )->air_move_flag && pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->pl_atck_flag = 0 ;
			pl_sp_kick( w, cw ) ;
			w->atck_kind = 1 ;
			w->atck_level = 0 ;
			PL05_LW( w )->air_move_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int com_terepo0( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_421p_check( w, cw ) == 1 && cmd_PP_check( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 7 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 0 ;
				pl_sp_punch( w, cw ) ;
				w->atck_kind = 0 ;
				w->atck_level = 0 ;
				return 1 ;
			}
		}
		else if( !PL05_LW( w )->air_move_flag && pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->pl_atck_flag = 0 ;
			pl_sp_punch( w, cw ) ;
			w->atck_kind = 0 ;
			w->atck_level = 0 ;
			PL05_LW( w )->air_move_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int com_terepo0_f( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;

	if( cmd_421k_check( w, cw ) == 1 && cmd_KK_check( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 7 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 0 ;
				pl_sp_kick( w, cw ) ;
				w->atck_kind = 1 ;
				w->atck_level = 0 ;
				return 1 ;
			}
		}
		else if( !PL05_LW( w )->air_move_flag && pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->pl_atck_flag = 0 ;
			pl_sp_kick( w, cw ) ;
			w->atck_kind = 1 ;
			w->atck_level = 0 ;
			PL05_LW( w )->air_move_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Yoga Flame */
static int com_flame( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_63214p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Blast */
static int com_blast( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_63214k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Fire */
static int com_fire( PLAYER_WORK *w )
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

/* the taunt: on the ground, or once in a jump */
static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 ){
		if( w->jump_flag ){
			if( !PL05_LW( w )->air_move_flag && pl_sp_ok_ck2( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 5 ;
				w->chr_dir = w->pl_chr_dir ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->chr_dir = w->pl_chr_dir ;
			return 1 ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em05_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 3 :
	case 7 :
	case 11 :
	case 12 :
		w->dir = w->chr_dir ^ w->em_dir ;
		if( !w->atck_level ) w->atck_kind = 0 ;
		else w->atck_kind = 1 ;
		w->pl_atck_flag = 0 ;
		return 1 ;
	default :
		break ;
	case 4 :
		if( !w->jump_flag ){
			w->pl_atck_flag = 0 ;
			return 1 ;
		}
		break ;
	case 0 :
	case 1 :
	case 2 :
		if( w->jump_flag == 0 && w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 5 :
		if( w->jump_flag != 0 ){
			w->pl_atck_flag = 0 ;
			return 1 ;
		}
		break ;
	case 9 :
		if( w->jump_flag == 0 && w->pl_shl_cnt == 0 ) return em_super3_ck( w ) ;
		break ;
	case 8 :
	case 10 :
		if( w->jump_flag == 0 && w->pl_shl_cnt == 0 ) return em_super_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl05_special( PLAYER_WORK *w )
{
	static void ( *pl05_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp0,
		pl05_sp1,
		pl05_sp2,
		pl05_sp3,
		pl05_sp4,
		pl05_sp5,
		pl05_sp6,
		pl05_sp7,
		pl05_sp8,
		pl05_sp9,
		pl05_spa,
		pl05_sp3,
		pl05_sp3,
		pl05_spd,
	} ;

	pl05_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the Yoga Fire */
static void pl05_sp0( PLAYER_WORK *w )
{
	static void ( *pl05_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp00,
		pl05_sp01,
		pl_suki_move,
	} ;

	pl05_sp0_tbl[w->routine_3]( w ) ;
}

static void pl05_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
}

static void pl05_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl05_set( w, 0, 0 ) ;
		CpSnd_pl_vo_Req( w, 40 ) ;
	}
}

/* the Yoga Flame: held till its flame is gone */
static void pl05_sp1( PLAYER_WORK *w )
{
	static void ( *pl05_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp10,
		pl05_sp11,
		pl05_sp12,
		pl_suki_move,
	} ;

	pl05_sp1_tbl[w->routine_3]( w ) ;
}

static void pl05_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl05_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl05_set( w, 1, 0 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
	}
}

static void pl05_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 17 ) ;
	}
}

/* the Yoga Blast */
static void pl05_sp2( PLAYER_WORK *w )
{
	static void ( *pl05_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp20,
		pl05_sp21,
		pl05_sp22,
		pl_suki_move,
	} ;

	pl05_sp2_tbl[w->routine_3]( w ) ;
}

static void pl05_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

static void pl05_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl05_set( w, 2, 0 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
	}
}

static void pl05_sp22( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 21 ) ;
	}
}

/* the Yoga Teleport: he fades out, moves by the opponent and fades back in */
static void pl05_sp3( PLAYER_WORK *w )
{
	static void ( *pl05_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp30,
		pl05_sp31,
		pl05_sp32,
		pl05_sp33,
		pl_suki_move,
	} ;

	w->pl_oshi_prio = 1 ;
	pl05_sp3_tbl[w->routine_3]( w ) ;
}

static void pl05_sp30( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	PL05_LW( w )->warp_em_x = em->xyz.x.w.h ;
#ifdef CVS2_REV2
	PL05_LW( w )->warp_alpha = 10 ;
#else
	PL05_LW( w )->warp_alpha = 1.0f ;
#endif
	pl_char_set( w, 2, 7 ) ;
}

static void pl05_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
#ifdef CVS2_REV2
	if( PL05_LW( w )->warp_alpha > 0 ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 1 ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha / 10.0f ;
	}
#else
	if( PL05_LW( w )->warp_alpha > 0.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 0.1f ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha ;
	}
#endif
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL05_LW( w )->move_timer = 32 ;
		if( ( PL05_LW( w )->warp_dist = w->xyz.x.w.h - PL05_LW( w )->warp_em_x ) < 0 ) PL05_LW( w )->warp_dist = -PL05_LW( w )->warp_dist ;
		if( !w->atck_kind ) w->rate_x = 0x40000 ;
		else w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
}

/* out of sight, then back facing the opponent */
static void pl05_sp32( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add_x( w ) ;
	if( PL05_LW( w )->move_timer -- == 0 ){
		w->routine_3 ++ ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = 0.0f ;
		pl_char_set( w, 2, 8 ) ;
		pl_rate_add_x( w ) ;
		if( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) w->chr_dir = 1 ;
		else w->chr_dir = 0 ;
	}
}

static void pl05_sp33( PLAYER_WORK *w )
{
	Sint32 spd ;

#ifdef CVS2_REV2
	if( PL05_LW( w )->warp_alpha < 20 ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha + 1 ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha / 20.0f ;
	}
#else
	if( PL05_LW( w )->warp_alpha < 1.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha + 0.05f ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha ;
	}
#endif
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( !w->jump_flag ){
			w->routine_3 ++ ;
			w->draw_type = 0 ;
			w->col.a = 1.0f ;
			pl_land_sd( w ) ;
			pl_char_set( w, 2, 44 ) ;
		}
		else {
			w->dir = 0 ;
			w->rate_x = spd = 0 ;
			w->rate_gx = spd ;
			w->rate_y = spd ;
			w->rate_gy = -0x5000 ;
			pl_to_ochi( w ) ;
			w->orig_cancel_ng = 0 ;
			w->routine_3 = 1 ;
		}
	}
}

/* the taunt, on the ground */
static void pl05_sp4( PLAYER_WORK *w )
{
	static void ( *pl05_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp40,
		pl_suki_move,
	} ;

	pl05_sp4_tbl[w->routine_3]( w ) ;
}

static void pl05_sp40( PLAYER_WORK *w )
{
	provoke_gauge_up( w ) ;
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 9 ) ;
}

/* the taunt in the air: he floats down, and can drift with the stick */
static void pl05_sp5( PLAYER_WORK *w )
{
	static void ( *pl05_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp50,
		pl05_sp51,
	} ;

	pl05_sp5_tbl[w->routine_3]( w ) ;
}

static void pl05_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	w->timer = 240 ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x8000 ;
	w->rate_gy = -0x800 ;
	pl_char_set( w, 2, 10 ) ;
}

static void pl05_sp51( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( w->rate_y < -0x20000 ) w->rate_y -= w->rate_gy ;
	if( !w->pl_enemy_flag && w->pl_io_buff.new & ( KEY_LEFT | KEY_RIGHT ) ){
		if( w->pl_io_buff.new & KEY_LEFT ) w->xyz.x.l -= 0x4000 ;
		else w->xyz.x.l += 0x4000 ;
	}
	if( land_pos_ck( w ) == 1 || -- w->timer == 0 ) pl_to_ochi( w ) ;
}

/* a super combo no command here starts */
static void pl05_sp6( PLAYER_WORK *w )
{
	static void ( *pl05_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp60,
		pl05_sp61,
		pl05_sp62,
		pl05_sp63,
		pl05_sp64,
		pl_suki_move,
	} ;

	pl05_sp6_tbl[w->routine_3]( w ) ;
}

static void pl05_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL05_LW( w )->move_timer = 50 ;
	w->no_hit_back = 1 ;
	pl_char_set( w, 2, 25 ) ;
	combo_calc( w ) ;
}

static void pl05_sp61( PLAYER_WORK *w )
{
	PL05_LW( w )->move_timer -- ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 36, 90 ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_sp62( PLAYER_WORK *w )
{
	if( PL05_LW( w )->move_timer -- <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->dir = 16 ;
		pl_char_set( w, 2, w->atck_level + 26 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl05_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		CpSnd_pl_vo_Req( w, 30 ) ;
	}
}

static void pl05_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->no_hit_back = 0 ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
	}
}

/* the Yoga Teleport backwards */
static void pl05_sp7( PLAYER_WORK *w )
{
	static void ( *pl05_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp70,
		pl05_sp71,
		pl05_sp32,
		pl05_sp33,
		pl_suki_move,
	} ;

	w->pl_oshi_prio = 1 ;
	pl05_sp7_tbl[w->routine_3]( w ) ;
}

static void pl05_sp70( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	PL05_LW( w )->warp_em_x = em->xyz.x.w.h ;
#ifdef CVS2_REV2
	PL05_LW( w )->warp_alpha = 10 ;
#else
	PL05_LW( w )->warp_alpha = 1.0f ;
#endif
	pl_char_set( w, 2, 7 ) ;
}

static void pl05_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
#ifdef CVS2_REV2
	if( PL05_LW( w )->warp_alpha > 0 ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 1 ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha / 10.0f ;
	}
#else
	if( PL05_LW( w )->warp_alpha > 0.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 0.1f ;
		w->draw_type = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha ;
	}
#endif
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL05_LW( w )->move_timer = 22 ;
		if( ( PL05_LW( w )->warp_dist = w->xyz.x.w.h - PL05_LW( w )->warp_em_x ) < 0 ) PL05_LW( w )->warp_dist = -PL05_LW( w )->warp_dist ;
		if( !w->atck_kind ) w->rate_x = -0x700000 ;
		else w->rate_x = -0xf00000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
		pl_rate_add_x( w ) ;
	}
}

/* the Yoga Inferno */
static void pl05_sp8( PLAYER_WORK *w )
{
	static void ( *pl05_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp80,
		pl05_sp81,
		pl05_sp82,
		pl05_sp83,
		pl05_sp84,
		pl_suki_move,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	pl05_sp8_tbl[w->routine_3]( w ) ;
}

static void pl05_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->no_hit_back = 1 ;
	pl_char_set( w, 2, 37 ) ;
	combo_calc( w ) ;
}

static void pl05_sp81( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 36, 90 ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl05_sp83( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl05_set( w, 3, 0 ) ;
		CpSnd_pl_vo_Req( w, 31 ) ;
		pl_sliding_sd( w ) ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

static void pl05_sp84( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->no_hit_back = 0 ;
		pl_char_set( w, 2, 38 ) ;
	}
}

/* the Yoga Strike */
static void pl05_sp9( PLAYER_WORK *w )
{
	static void ( *pl05_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp90,
		pl05_sp91,
		pl05_sp92,
		pl05_sp93,
		pl05_sp94,
		pl_suki_move,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	pl05_sp9_tbl[w->routine_3]( w ) ;
}

static void pl05_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->no_hit_back = 1 ;
	w->atck_level = 2 ;
	pl_char_set( w, 2, 35 ) ;
	combo_calc( w ) ;
}

static void pl05_sp91( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 36, 90 ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl05_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl05_set( w, 5, 0 ) ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

static void pl05_sp94( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->no_hit_back = 0 ;
		pl_char_set( w, 2, 36 ) ;
	}
}

/* the Yoga Stream */
static void pl05_spa( PLAYER_WORK *w )
{
	static void ( *pl05_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl05_spa0,
		pl05_spa1,
		pl05_spa2,
		pl05_spa3,
		pl05_spa4,
		pl_suki_move,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	pl05_spa_tbl[w->routine_3]( w ) ;
}

static void pl05_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	w->no_hit_back = 1 ;
	pl_char_set( w, 2, 42 ) ;
	combo_calc( w ) ;
}

static void pl05_spa1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 59, 41 ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl05_spa3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl05_set( w, 4, 0 ) ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

static void pl05_spa4( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->no_hit_back = 0 ;
		pl_char_set( w, 2, 43 ) ;
	}
}

/* the EX move: a slide forward */
static void pl05_spd( PLAYER_WORK *w )
{
	static void ( *pl05_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl05_spd0,
		pl05_spd1,
		pl_suki_move,
	} ;

	pl05_spd_tbl[w->routine_3]( w ) ;
}

static void pl05_spd0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xb0000 ;
	w->rate_gx = -0x10000 ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
	pl_char_set( w, 2, 45 ) ;
}

static void pl05_spd1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_rate_clr( w ) ;
		pl_char_set( w, 2, 46 ) ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl05_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl05_P_nage0,
		pl05_P_nage1,
		pl05_P_nage2,
		pl_suki_move,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl05_K_nage0,
		pl05_K_nage1,
		pl05_K_nage2,
	} ;

	if( !w->nage_status ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the hold: he strikes the opponent held till it breaks free */
static void pl05_P_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	pl_char_set( w, 2, 4 ) ;
	pl05_P_nage1( w ) ;
}

static void pl05_P_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, -46, 70 ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			catch_dm_calc3( w, 2 ) ;
		}
		else catch_dm_calc3( w, 3 ) ;
		if( em->damage_new <= 0 || w->timer1 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 5 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 != 0 && pl_nige_check( w, em ) == 1 ) w->timer1 = 1 ;
}

static void pl05_P_nage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		catch_out( w, 1 ) ;
		ef_phit_set( w, -46, 70 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the throw behind */
static void pl05_K_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 6 ) ;
	w->chr_dir ^= 1 ;
	w->pl_chr_dir ^= 1 ;
}

static void pl05_K_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl05_K_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

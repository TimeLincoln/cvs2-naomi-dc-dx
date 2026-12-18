/* Athena (character 38): her win poses, entrance, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl26_def.h"

static void pl26_win0( PLAYER_WORK *w ) ;
static void pl26_win1( PLAYER_WORK *w ) ;
static void pl26_win2( PLAYER_WORK *w ) ;
static void pl26_win3( PLAYER_WORK *w ) ;
static void pl26_appear0( PLAYER_WORK *w ) ;
static void pl26_appear1( PLAYER_WORK *w ) ;
static void pl26_appear2( PLAYER_WORK *w ) ;
static void pl26_nml_p00( PLAYER_WORK *w ) ;
static void pl26_nml_p01( PLAYER_WORK *w ) ;
static void pl26_nml_p02( PLAYER_WORK *w ) ;
static void pl26_nml_k00( PLAYER_WORK *w ) ;
static void pl26_nml_k01( PLAYER_WORK *w ) ;
static void pl26_nml_k02( PLAYER_WORK *w ) ;
static void pl26_sit_p00( PLAYER_WORK *w ) ;
static void pl26_sit_p01( PLAYER_WORK *w ) ;
static void pl26_sit_k00( PLAYER_WORK *w ) ;
static void pl26_sit_k01( PLAYER_WORK *w ) ;
static void pl26_jatck00( PLAYER_WORK *w ) ;
static void pl26_jatck01( PLAYER_WORK *w ) ;
static int cmd_sp_bit_ck( PLAYER_WORK *w ) ;
static int cmd_sp_arrow_ck( PLAYER_WORK *w ) ;
static int cmd_sp_shoot_ck( PLAYER_WORK *w ) ;
static int cmd_sword_ck( PLAYER_WORK *w ) ;
static int cmd_teleport_ck( PLAYER_WORK *w ) ;
static int cmd_reflect_ck( PLAYER_WORK *w ) ;
static int cmd_ball_ck( PLAYER_WORK *w ) ;
static int cmd_through_ck( PLAYER_WORK *w ) ;
static int cmd_arrow_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc26_ck( PLAYER_WORK *w ) ;
static void pl26_sp0( PLAYER_WORK *w ) ;
static void pl26_sp1( PLAYER_WORK *w ) ;
static void pl26_sp2( PLAYER_WORK *w ) ;
static void pl26_sp3( PLAYER_WORK *w ) ;
static void pl26_sp4( PLAYER_WORK *w ) ;
static void pl26_sp5( PLAYER_WORK *w ) ;
static void pl26_sp6( PLAYER_WORK *w ) ;
static void pl26_sp7( PLAYER_WORK *w ) ;
static void pl26_sp8( PLAYER_WORK *w ) ;
static void pl26_sp9( PLAYER_WORK *w ) ;
static void pl26_spa( PLAYER_WORK *w ) ;
static void pl26_sp00( PLAYER_WORK *w ) ;
static void pl26_sp01( PLAYER_WORK *w ) ;
static void pl26_sp10( PLAYER_WORK *w ) ;
static void pl26_sp11( PLAYER_WORK *w ) ;
static void pl26_sp12( PLAYER_WORK *w ) ;
static void pl26_sp13( PLAYER_WORK *w ) ;
static void pl26_sp14( PLAYER_WORK *w ) ;
static void pl26_sp20( PLAYER_WORK *w ) ;
static void pl26_sp21( PLAYER_WORK *w ) ;
static void pl26_sp22( PLAYER_WORK *w ) ;
static void pl26_sp23( PLAYER_WORK *w ) ;
static void pl26_sp24( PLAYER_WORK *w ) ;
static void pl26_sp30( PLAYER_WORK *w ) ;
static void pl26_sp31( PLAYER_WORK *w ) ;
static void pl26_sp32( PLAYER_WORK *w ) ;
static void pl26_sp33( PLAYER_WORK *w ) ;
static void pl26_sp40( PLAYER_WORK *w ) ;
static void pl26_sp41( PLAYER_WORK *w ) ;
static void pl26_sp42( PLAYER_WORK *w ) ;
static void pl26_sp43( PLAYER_WORK *w ) ;
static void pl26_sp50( PLAYER_WORK *w ) ;
static void pl26_sp51( PLAYER_WORK *w ) ;
static void pl26_sp52( PLAYER_WORK *w ) ;
static void pl26_sp60( PLAYER_WORK *w ) ;
static void pl26_sp61( PLAYER_WORK *w ) ;
static void pl26_sp62( PLAYER_WORK *w ) ;
static void pl26_sp63( PLAYER_WORK *w ) ;
static void pl26_sp64( PLAYER_WORK *w ) ;
static void pl26_sp65( PLAYER_WORK *w ) ;
static void pl26_sp70( PLAYER_WORK *w ) ;
static void pl26_sp71( PLAYER_WORK *w ) ;
static void pl26_sp72( PLAYER_WORK *w ) ;
static void pl26_sp73( PLAYER_WORK *w ) ;
static void pl26_sp74( PLAYER_WORK *w ) ;
static void pl26_sp75( PLAYER_WORK *w ) ;
static void pl26_sp80( PLAYER_WORK *w ) ;
static void pl26_sp81( PLAYER_WORK *w ) ;
static void pl26_sp82( PLAYER_WORK *w ) ;
static void pl26_sp83( PLAYER_WORK *w ) ;
static void pl26_sp84( PLAYER_WORK *w ) ;
static void pl26_sp85( PLAYER_WORK *w ) ;
static void pl26_sp90( PLAYER_WORK *w ) ;
static void pl26_spa0( PLAYER_WORK *w ) ;
static void pl26_spa1( PLAYER_WORK *w ) ;
static void pl26_spa2( PLAYER_WORK *w ) ;
static void pl26_spa3( PLAYER_WORK *w ) ;
static void pl26_spa4( PLAYER_WORK *w ) ;
static void pl26_nage0( PLAYER_WORK *w ) ;
static void pl26_nage1( PLAYER_WORK *w ) ;
static void pl26_nage2( PLAYER_WORK *w ) ;
static void pl26_jnage0( PLAYER_WORK *w ) ;
static void pl26_jnage1( PLAYER_WORK *w ) ;
static void pl26_jnage2( PLAYER_WORK *w ) ;
static void pl26_jnage3( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl26_init( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	lw->ball1_w = NULL ;
	lw->ball2_w = NULL ;
	efct26_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl26_win( PLAYER_WORK *w )
{
	static void ( *pl26_win_tbl[] )( PLAYER_WORK *w ) = {
		pl26_win0,
		pl26_win1,
		pl26_win2,
		pl26_win3,
	} ;

	pl26_win_tbl[w->routine_3]( w ) ;
}

static void pl26_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl26_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win */
static void pl26_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl26_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance, her own against Sakura				*/
/****************************************************************/
void pl26_appear( PLAYER_WORK *w )
{
	static void ( *pl26_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl26_appear0,
		pl26_appear1,
		pl26_appear2,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	pl26_appear_tbl[w->routine_3]( w ) ;
}

static void pl26_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_id == Sys->win_player && em->pl_type != PL_SAKURA ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	if( em->pl_type == PL_SAKURA ) pl_char_set( w, 0, 80 ) ;
	else pl_char_set( w, 0, 36 ) ;
}

static void pl26_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl26_appear2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
	if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		pls26_set( w, 10, 60 ) ;
	}
	if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		pls26_set( w, 10, 61 ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl26_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl26_nml_p00,
		pl26_nml_p01,
		pl26_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl26_nml_k00,
		pl26_nml_k01,
		pl26_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sit_p00,
		pl26_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sit_k00,
		pl26_sit_k01,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl26_jatck00,
		pl26_jatck01,
	} ;

	if( !w->atck_status ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 1 ){
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else {
		w->pl_stand_flag = 0 ;
		j_tbl[w->routine_3]( w ) ;
	}
}

/* the punches, near and far; the near medium one goes on to a kick */
static void pl26_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 44 ){
			w->routine_3 = 2 ;
			no = 2 ;
		}
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 54 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl26_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the near medium punch: forward and a kick once it hits */
static void pl26_nml_p02( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->pl_enemy_flag && w->hit_flag ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw_buff.on ;
		if( sw & KEY_MK && w->cg_prm && ( w->pl_sw_buff.new & KEY_LEVER ) == KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->hit_flag = 0 ;
			w->atck_kind = 1 ;
			pl_char_set( w, 3, 30 ) ;
		}
	}
}

/* the kicks, near and far; forward and the medium one is her slide */
static void pl26_nml_k00( PLAYER_WORK *w )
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
			no = 30 ;
		}
		else if( w->em_target_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl26_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the slide, by the frame's speed */
static void pl26_nml_k02( PLAYER_WORK *w )
{
	static Sint32 pl26_k02_tbl[] = { 0, 0x180000, 0x80000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = pl26_k02_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

/* the crouching punches */
static void pl26_sit_p00( PLAYER_WORK *w )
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

static void pl26_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks */
static void pl26_sit_k00( PLAYER_WORK *w )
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

static void pl26_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the medium kick down from a jump: back up off the one it hits */
static void pl26_jatck00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		w->routine_3 = 1 ;
		w->timer0 = 8 ;
		w->dir = -1 ;
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
		w->rate_y = 0x80000 ;
		pl_char_set( w, 3, 32 ) ;
	}
	else if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl26_jatck01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( --w->timer0 == 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl26_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_kind && w->dir > 0 && w->atck_level == 1 && ( w->atck_lever & KEY_DOWN ) == KEY_DOWN && w->land_pos + 32 < w->xyz.y.w.h ){
		w->atck_status = 2 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_nml( w, 31 ) ;
		return ;
	}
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl26_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_bit_ck( w ) ) return ;
	if( cmd_sp_arrow_ck( w ) ) return ;
	if( cmd_sp_shoot_ck( w ) ) return ;
	if( cmd_sword_ck( w ) ) return ;
	if( cmd_teleport_ck( w ) ) return ;
	if( cmd_reflect_ck( w ) ) return ;
	if( cmd_ball_ck( w ) ) return ;
	if( cmd_through_ck( w ) ) return ;
	if( cmd_arrow_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc26_ck( w ) ) return ;
}

/* the super combo of balls, on the ground or in the air */
static int cmd_sp_bit_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_6321463214p_check( w, cw ) == 1 && super_ck( w ) == 1 ){
		if( w->jump_flag == 0 ){
			if( super_ok_ck( w ) == 1 ){
				pl_super_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->chr_dir = w->pl_chr_dir ;
			}
			else return 0 ;
		}
		else {
			if( super_ok_ck2( w ) != 1 ) return 0 ;
			else {
				pl_super_set( w ) ;
				w->pl_sp_kind = 6 ;
			}
		}
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		pl_com_clr( &w->com_w[7] ) ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo of arrows, in the air */
static int cmd_sp_arrow_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck2( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the balls shot off, while they circle her: by the punch, which way */
static int cmd_sp_shoot_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->timer == 1 && w->pl_sp_kind == 6
	 && w->routine_3 == 3 && cmd_214p_check( w, cw ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		if( w->pl_sw_buff.trg & KEY_HP ) w->timer1 = 2 ;
		else if( w->pl_sw_buff.trg & KEY_MP ) w->timer1 = 1 ;
		else w->timer1 = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Sword, on the ground or in the air */
static int cmd_sword_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_623p_check( w, cw ) == 1 ){
		if( w->jump_flag == 0 ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 1 ;
				w->chr_dir = w->pl_chr_dir ;
			}
			else return 0 ;
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
		}
		else return 0 ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_teleport_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_reflect_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Ball */
static int cmd_ball_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_214p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_through_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_41236p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Phoenix Arrow, in the air */
static int cmd_arrow_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_214k_check( w, cw ) == 1 && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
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
		w->pl_sp_kind = 9 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

int cmd_gc26_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em26_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 9 :
	case 5 :
		w->pl_atck_flag = 0 ;
		return 1 ;
	case 2 :
		return 1 ;
	case 1 :
		return 1 ;
	case 4 :
		return 1 ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 0 :
		if( !w->pl_shl_cnt ) return 1 ;
		break ;
	default :
		break ;
	case 6 :
		return em_super_ck( w ) ;
	case 8 :
		if( w->jump_flag ) return em_super_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl26_special( PLAYER_WORK *w )
{
	static void ( *pl26_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp0,
		pl26_sp1,
		pl26_sp2,
		pl26_sp3,
		pl26_sp4,
		pl26_sp5,
		pl26_sp6,
		pl26_sp7,
		pl26_sp8,
		pl26_sp9,
		pl26_spa,
	} ;

	pl26_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Psycho Ball											*/
/*==============================================================*/
static void pl26_sp0( PLAYER_WORK *w )
{
	static void ( *pl26_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp00,
		pl26_sp01,
		pl_suki_move,
	} ;

	pl26_sp0_tbl[w->routine_3]( w ) ;
}

static void pl26_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl26_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pshl26_set( w, 0 ) ;
		pls26_set( w, 11, 0 ) ;
	}
}

/*==============================================================*/
/*			Psycho Sword										*/
/*==============================================================*/
static void pl26_sp1( PLAYER_WORK *w )
{
	static void ( *pl26_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp10,
		pl26_sp11,
		pl26_sp12,
		pl26_sp13,
		pl26_sp14,
		pl_suki_move,
	} ;

	pl26_sp1_tbl[w->routine_3]( w ) ;
}

/* a step forward on the ground for the medium and heavy ones */
static void pl26_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	if( w->jump_flag == 0 ){
		pl_char_set( w, 2, w->atck_level + 9 ) ;
		if( w->cg_prm ){
			w->cg_prm = 0 ;
			if( w->atck_level == 1 ){
				if( w->chr_dir ) w->xyz.x.w.h += 4 ;
				else w->xyz.x.w.h -= 4 ;
			}
			else {
				if( w->chr_dir ) w->xyz.x.w.h += 6 ;
				else w->xyz.x.w.h -= 6 ;
			}
		}
	}
	else pl_char_set( w, 2, w->atck_level + 66 ) ;
}

/* up, hitting as many times as the button's strength */
static void pl26_sp11( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = -0x40000 ;
			w->rate_y = 0x50000 ;
			w->timer0 = 2 ;
			break ;
		case 1 :
			w->rate_x = -0x40000 ;
			w->rate_y = 0x60000 ;
			w->timer0 = 5 ;
			break ;
		case 2 :
			w->rate_x = -0x40000 ;
			w->rate_y = 0x70000 ;
			w->timer0 = 7 ;
			break ;
		}
		w->rate_gx = 0x8000 ;
		w->rate_gy = -0x6000 ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		if( !w->jump_flag ){
			w->jump_flag = 1 ;
			pl_jump_sd( w ) ;
		}
	}
	pl_char_move( w ) ;
	if( w->cg_prm && !w->jump_flag ){
		w->cg_prm = 0 ;
		if( w->atck_level == 1 ){
			if( w->chr_dir ) w->xyz.x.w.h += 4 ;
			else w->xyz.x.w.h -= 4 ;
		}
		else {
			if( w->chr_dir ) w->xyz.x.w.h += 6 ;
			else w->xyz.x.w.h -= 6 ;
		}
	}
}

static void pl26_sp12( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		w->shl_hit_flag = 1 ;
		if( --w->timer0 == 0 ) w->no_hit_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl26_sp13( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		w->shl_hit_flag = 1 ;
		if( --w->timer0 == 0 ) w->no_hit_flag = 1 ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pls26_set( w, 7, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
}

static void pl26_sp14( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Psycho Reflector									*/
/*==============================================================*/
static void pl26_sp2( PLAYER_WORK *w )
{
	static void ( *pl26_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp20,
		pl26_sp21,
		pl26_sp22,
		pl26_sp23,
		pl26_sp24,
		pl_suki_move,
	} ;

	pl26_sp2_tbl[w->routine_3]( w ) ;
}

static void pl26_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

/* the medium and heavy ones hop forward first */
static void pl26_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pls26_set( w, 1, 0 ) ;
	}
	if( w->atck_level == 0 ) w->routine_3 = 3 ;
	else if( w->cg_prm == 3 ){
		w->routine_3 ++ ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x8000 ;
		w->rate_gx = 0 ;
		w->jump_flag = 1 ;
		if( w->atck_level == 1 ) w->rate_x = 0x18000 ;
		else w->rate_x = 0x30000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

static void pl26_sp22( PLAYER_WORK *w )
{
	if( w->cg_prm != 4 ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
}

static void pl26_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pls26_set( w, 0, 0 ) ;
		pls26_set( w, 2, 0 ) ;
		pshl26_set( w, 1 ) ;
	}
}

/* held while the reflector is out */
static void pl26_sp24( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->ef_w == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 63 ) ;
	}
}

/*==============================================================*/
/*			Phoenix Arrow										*/
/*==============================================================*/
static void pl26_sp3( PLAYER_WORK *w )
{
	static void ( *pl26_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp30,
		pl26_sp31,
		pl26_sp32,
		pl26_sp33,
	} ;

	pl26_sp3_tbl[w->routine_3]( w ) ;
}

/* down at a slant, hitting as many times as the button's strength */
static void pl26_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = -0x30000 ;
		w->rate_y = -0x50000 ;
#ifdef CVS2_REV2
		w->timer0 = 2 ;
#else
		w->timer0 = 3 ;
#endif
		break ;
	case 1 :
		w->rate_x = -0x50000 ;
		w->rate_y = -0x50000 ;
#ifdef CVS2_REV2
		w->timer0 = 3 ;
#else
		w->timer0 = 4 ;
#endif
		break ;
	case 2 :
		w->rate_x = -0x70000 ;
		w->rate_y = -0x50000 ;
#ifdef CVS2_REV2
		w->timer0 = 3 ;
#else
		w->timer0 = 4 ;
#endif
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pls26_set( w, 6, 0 ) ;
	pls26_set( w, 6, 1 ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl26_sp31( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl26_sp32( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = -0x1000 ;
		land_pos_set( w ) ;
		w->no_hit_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 24 ) ;
		if( w->atck_level == 2 ) w->chr_dir = w->pl_chr_dir ;
	}
#ifdef CVS2_REV2
	else {
		if( w->hit_flag ){
			if( !w->timer0 ) w->no_hit_flag = 1 ;
			else {
				w->timer0 -- ;
				w->hit_flag = 0 ;
			}
		}
		pl_char_move( w ) ;
	}
#else
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		if( --w->timer0 == 0 ) w->no_hit_flag = 1 ;
	}
	pl_char_move( w ) ;
#endif
}

static void pl26_sp33( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The throw by command								*/
/*==============================================================*/
static void pl26_sp4( PLAYER_WORK *w )
{
	static void ( *pl26_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp40,
		pl26_sp41,
		pl26_sp42,
		pl26_sp43,
	} ;

	pl26_sp4_tbl[w->routine_3]( w ) ;
}

static void pl26_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 58 ) ;
}

static void pl26_sp41( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type && catch_check( w, 44 ) == 1 ){
		w->routine_3 ++ ;
		super_add( w, 4 ) ;
		pls26_set( w, 8, 55 ) ;
		pl_char_set( w, 2, 59 ) ;
		ok_catch( w ) ;
		pl_all_stop( em ) ;
		pl_shell_hit_sd( em ) ;
		catch_hosei0( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl26_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 44 ) ;
	}
	catch_hosei0( w ) ;
}

static void pl26_sp43( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		em->tobi_cnt = 0 ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			Psychic Teleport									*/
/*==============================================================*/
static void pl26_sp5( PLAYER_WORK *w )
{
	static void ( *pl26_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp50,
		pl26_sp51,
		pl26_sp52,
		pl_suki_move,
	} ;

	pl26_sp5_tbl[w->routine_3]( w ) ;
}

static void pl26_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->orig_cancel_ng = 1 ;
	pl_char_set( w, 2, 55 ) ;
}

/* gone: as far as the button's strength */
static void pl26_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0xa0000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		w->hit_muteki_timer = 127 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 12 ;
			break ;
		case 1 :
			w->timer0 = 24 ;
			break ;
		case 2 :
			w->timer0 = 36 ;
			break ;
		}
		pls26_set( w, 3, 0 ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, 56 ) ;
	}
	pl_char_move( w ) ;
}

/* back once the time is up, or at the screen's side past the opponent */
static void pl26_sp52( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( ( w->timer0 & 7 ) == 0 ) pls26_set( w, 9, 56 ) ;
	if( w->kabe_flag ){
		if( w->kabe_flag == w->chr_dir + 1 ){
			w->routine_3 ++ ;
			w->pl_oshi_prio = 1 ;
			w->hit_muteki_timer = 0 ;
			if( w->chr_dir ) em->xyz.x.w.h -- ;
			else em->xyz.x.w.h ++ ;
			pl_char_set( w, 2, 57 ) ;
			return ;
		}
	}
	if( --w->timer0 ) return ;
	w->routine_3 ++ ;
	w->pl_oshi_prio = 1 ;
	w->hit_muteki_timer = 0 ;
	pl_char_set( w, 2, 57 ) ;
}

/*==============================================================*/
/*			The super combo of balls							*/
/*==============================================================*/
/* paused while either ball is held by a hit */
static void pl26_sp6( PLAYER_WORK *w )
{
	static void ( *pl26_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp60,
		pl26_sp61,
		pl26_sp62,
		pl26_sp63,
		pl26_sp64,
		pl26_sp65,
		pl_suki_move,
	} ;
	PL26_LOCAL *lw = PL26_LW( w ) ;

	if( lw->ball1_w ){
		if( lw->ball1_w->hs_timer2 != 0 ) return ;
	}
	if( lw->ball2_w ){
		if( lw->ball2_w->hs_timer2 != 0 ) return ;
	}
	pl26_sp6_tbl[w->routine_3]( w ) ;
}

static void pl26_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 0 ;
	combo_calc( w ) ;
	if( w->jump_flag == 0 ){
		if( w->atck_level != 2 ) pl_char_set( w, 2, 27 ) ;
		else pl_char_set( w, 2, 31 ) ;
	}
	else {
#ifdef CVS2_REV2
		if( w->land_pos > w->xyz.y.w.h ){
			w->xyz.y.w.h = w->land_pos ;
			w->xyz.y.w.l = 0 ;
		}
#endif
		if( w->atck_level != 2 ) pl_char_set( w, 2, 35 ) ;
		else pl_char_set( w, 2, 40 ) ;
	}
}

static void pl26_sp61( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( !w->jump_flag ) pl_spcom_ef( w, 0, 80 ) ;
		else pl_spcom_ef( w, 4, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the two balls out, circling her for a time by the level */
static void pl26_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->timer0 = ( w->atck_level + 4 ) * 32 ;
		w->timer = 1 ;
		super_time_set( w ) ;
		w->dir = 0 ;
		w->timer1 = 0 ;
		if( w->atck_level == 2 ) pls26_set( w, 4, 0 ) ;
		pshl26_set( w, 2 ) ;
		pshl26_set( w, 3 ) ;
	}
}

/* until the time is up, or two punches end it early above level 1 */
static void pl26_sp63( PLAYER_WORK *w )
{
	if( w->atck_level ){
		if( ( w->pl_sw_buff.on & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) || ( w->pl_sw_buff.on & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) || ( w->pl_sw_buff.on & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP ) ) w->timer0 = 1 ;
	}
	if( --w->timer0 == 0 ){
		if( w->jump_flag == 0 ){
			w->routine_3 = 6 ;
			if( w->atck_level != 2 ) pl_char_set( w, 2, 29 ) ;
			else pl_char_set( w, 2, 33 ) ;
		}
		else {
			w->routine_3 ++ ;
			if( w->atck_level != 2 ) pl_char_set( w, 2, 37 ) ;
			else pl_char_set( w, 2, 42 ) ;
		}
		CpSnd_pl_vo_Req( w, 53 ) ;
		return ;
	}
	if( w->timer0 < 32 ) w->timer = 0 ;
	w->timer1 += 0x800 ;
	pl_char_move( w ) ;
}

static void pl26_sp64( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
	}
	pl_char_move( w ) ;
}

static void pl26_sp65( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		if( w->atck_level != 2 ) pl_char_set( w, 2, 39 ) ;
		else pl_char_set( w, 2, 44 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The balls shot off									*/
/*==============================================================*/
static void pl26_sp7( PLAYER_WORK *w )
{
	static void ( *pl26_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp70,
		pl26_sp71,
		pl26_sp72,
		pl26_sp73,
		pl26_sp74,
		pl26_sp75,
		pl_suki_move,
	} ;

	pl26_sp7_tbl[w->routine_3]( w ) ;
}

static void pl26_sp70( PLAYER_WORK *w )
{
	w->dir = 1 ;
	w->timer = 90 ;
	if( w->jump_flag == 0 ){
		w->routine_3 = 4 ;
		if( w->atck_level != 2 ) pl_char_set( w, 2, 28 ) ;
		else pl_char_set( w, 2, 32 ) ;
	}
	else {
		w->routine_3 ++ ;
		if( w->atck_level != 2 ) pl_char_set( w, 2, 36 ) ;
		else pl_char_set( w, 2, 41 ) ;
	}
}

/* in the air: the shot, then held while a button is */
static void pl26_sp71( PLAYER_WORK *w )
{
	int no ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 119 ;
		pshl26_set( w, 4 ) ;
		w->timer0 = 50 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef2( w, 4, 110 ) ;
	}
	if( w->pl_special_req == 1 ){
		if( --w->timer0 == 0 ) w->pl_special_req = 0 ;
		return ;
	}
	if( !w->pl_enemy_flag ){
		if( ( w->cg_end_flag >= 0 || w->pl_sw_buff.new & KEY_PUNCH ) && --w->timer ) return ;
	}
	else if( w->cg_end_flag >= 0 ) return ;
	w->routine_3 ++ ;
	no = w->atck_level != 2 ? 38 : 43 ;
	pl_char_set( w, 2, no ) ;
}

static void pl26_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl26_sp73( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		if( w->atck_level != 2 ) pl_char_set( w, 2, 39 ) ;
		else pl_char_set( w, 2, 44 ) ;
	}
	pl_char_move( w ) ;
}

/* on the ground: the shot, then held while a button is */
static void pl26_sp74( PLAYER_WORK *w )
{
	int no ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 119 ;
		pshl26_set( w, 4 ) ;
		w->timer0 = 50 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef2( w, -4, 110 ) ;
	}
	if( w->pl_special_req == 1 ){
		if( --w->timer0 == 0 ) w->pl_special_req = 0 ;
		return ;
	}
	if( !w->pl_enemy_flag ){
		if( ( w->cg_end_flag >= 0 || w->pl_sw_buff.new & KEY_PUNCH ) && --w->timer ) return ;
	}
	else if( w->cg_end_flag >= 0 ) return ;
	w->routine_3 ++ ;
	no = w->atck_level != 2 ? 30 : 34 ;
	pl_char_set( w, 2, no ) ;
}

static void pl26_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The super combo of arrows							*/
/*==============================================================*/
static void pl26_sp8( PLAYER_WORK *w )
{
	static void ( *pl26_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp80,
		pl26_sp81,
		pl26_sp82,
		pl26_sp83,
		pl26_sp84,
		pl26_sp85,
		pl_suki_move,
	} ;

	pl26_sp8_tbl[w->routine_3]( w ) ;
}

static void pl26_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 45 ) ;
}

static void pl26_sp81( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 64 ) ;
	}
	pl_char_move( w ) ;
}

/* down at a slant from where she started, as many times as the level's */
static void pl26_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->scr_stop_req = 1 ;
		super_time_set( w ) ;
		w->timer0 = w->atck_level + 3 ;
		w->timer1 = 6 ;
		w->hit_flag = 0 ;
		w->rate_x = -0x80000 ;
		w->rate_y = -0x40000 ;
		w->rate_gx = w->xyz.x.l ;
		w->rate_gy = w->xyz.y.l ;
		pls26_set( w, 6, 0 ) ;
		pls26_set( w, 6, 1 ) ;
		if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
		pl_char_set( w, 2, w->atck_level + 46 ) ;
	}
}

static void pl26_sp83( PLAYER_WORK *w )
{
	if( !w->timer1 ) pl_char_move( w ) ;
	else w->timer1 -- ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->no_hit_flag = 0 ;
		w->timer1 = 5 ;
		if( w->timer0 == w->atck_level + 3 ) CpSnd_pl_vo_Req( w, 31 ) ;
		else if( w->timer0 - 1 == 0 ) CpSnd_pl_vo_Req( w, 32 ) ;	/* the last one */
	}
}

/* turning the one hit; once down, up to the start again until the last */
static void pl26_sp84( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->xyz.x.l += w->rate_x ;
	w->xyz.y.l += w->rate_y ;
	if( w->hit_flag ){
		w->dm_chr_dir_fix = 1 ;
		em->chr_dir = w->chr_dir ^ 1 ;
		w->hit_flag = 0 ;
		if( --w->timer1 == 0 ) w->no_hit_flag = 1 ;
	}
	if( land_pos_ck( w ) == 1 ){
		if( --w->timer0 == 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			w->scr_stop_req = 0 ;
			w->rate_x = 0x10000 ;
			w->rate_gx = -0x1000 ;
			land_pos_set( w ) ;
			w->no_hit_flag = 0 ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 2, w->atck_level + 49 ) ;
		}
		else {
			w->routine_3 = 3 ;
			pls26_set( w, 5, 0 ) ;
			w->timer1 = w->timer0 ;
			w->xyz.x.l = w->rate_gx ;
			w->xyz.y.l = w->rate_gy ;
			if( w->timer0 == 1 ) pl_char_set( w, 2, w->atck_level + 52 ) ;
			else pl_char_set( w, 2, w->atck_level + 46 ) ;
			pls26_set( w, 9, 59 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl26_sp85( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl26_sp9( PLAYER_WORK *w )
{
	static void ( *pl26_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp90,
		pl_suki_move,
	} ;

	pl26_sp9_tbl[w->routine_3]( w ) ;
}

static void pl26_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The EX move: a light sword							*/
/*==============================================================*/
static void pl26_spa( PLAYER_WORK *w )
{
	static void ( *pl26_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl26_spa0,
		pl26_spa1,
		pl26_spa2,
		pl26_spa3,
		pl26_spa4,
		pl_suki_move,
	} ;

	pl26_spa_tbl[w->routine_3]( w ) ;
}

static void pl26_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = -0x40000 ;
	w->rate_y = 0x50000 ;
	w->timer0 = 3 ;
	w->rate_gx = 0x8000 ;
	w->rate_gy = -0x6000 ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 60 ) ;
}

static void pl26_spa1( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		if( !w->jump_flag ){
			w->jump_flag = 1 ;
			pl_jump_sd( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl26_spa2( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		if( --w->timer0 == 0 ) w->no_hit_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl26_spa3( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		if( --w->timer0 == 0 ) w->no_hit_flag = 1 ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pls26_set( w, 7, 0 ) ;
		pl_char_set( w, 2, 61 ) ;
	}
}

static void pl26_spa4( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 62 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl26_nage( PLAYER_WORK *w )
{
	static void ( *f_tbl[] )( PLAYER_WORK *w ) = {
		pl26_nage0,
		pl26_nage1,
		pl26_nage2,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl26_jnage0,
		pl26_jnage1,
		pl26_jnage2,
		pl26_jnage3,
	} ;

	if( !w->atck_status ) f_tbl[w->routine_3]( w ) ;
	else j_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* on the ground: back over her head, or forward */
static void pl26_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( w->nage_status == 0 ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else {
		pls26_set( w, 13, 54 ) ;
		pl_char_set( w, 2, 2 ) ;
	}
}

static void pl26_nage1( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->scr_stop_req = 0 ;
		if( !w->nage_status ) no = 32 ;
		else no = 33 ;
		catch_out( w, no ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag == 1 ){
			w->cg_end_flag = 0 ;
			pls26_set( w, 12, 0 ) ;
		}
	}
}

static void pl26_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status == 0 ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* in the air */
static void pl26_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	pl_char_set( w, 2, 3 ) ;
}

static void pl26_jnage1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->scr_stop_req = 0 ;
		catch_out( w, 31 ) ;
		w->rate_x = -0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

static void pl26_jnage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 4 ) ;
	}
}

static void pl26_jnage3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

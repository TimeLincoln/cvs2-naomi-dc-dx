/* Geese Howard (character 22): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl16_def.h"

static void pl16_win0( PLAYER_WORK *w ) ;
static void pl16_win1( PLAYER_WORK *w ) ;
static void pl16_win2( PLAYER_WORK *w ) ;
static void pl16_win3( PLAYER_WORK *w ) ;
static void pl16_app_int( PLAYER_WORK *w ) ;
static void pl16_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void ty00_app00( PLAYER_WORK *w ) ;
static void ty00_app01( PLAYER_WORK *w ) ;
static void ty00_app02( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void ty01_app00( PLAYER_WORK *w ) ;
static void ty01_app01( PLAYER_WORK *w ) ;
static void ty01_app02( PLAYER_WORK *w ) ;
static void ty01_app03( PLAYER_WORK *w ) ;
static void type02_app( PLAYER_WORK *w ) ;
static void ty02_app00( PLAYER_WORK *w ) ;
static void type03_app( PLAYER_WORK *w ) ;
static void ty03_app00( PLAYER_WORK *w ) ;
static void ty03_app01( PLAYER_WORK *w ) ;
static void type04_app( PLAYER_WORK *w ) ;
static void ty04_app00( PLAYER_WORK *w ) ;
static void pl16_nml_p00( PLAYER_WORK *w ) ;
static void pl16_nml_p02( PLAYER_WORK *w ) ;
static void pl16_nml_p03( PLAYER_WORK *w ) ;
static void pl16_nml_k00( PLAYER_WORK *w ) ;
static void pl16_nml_k02( PLAYER_WORK *w ) ;
static void pl16_sit_p00( PLAYER_WORK *w ) ;
static void pl16_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc16_ck( PLAYER_WORK *w ) ;
static int com_raising( PLAYER_WORK *w ) ;
static int com_dead( PLAYER_WORK *w ) ;
static int com_dead_sw( PLAYER_WORK *w ) ;
static int lk_sp_ck( PLAYER_WORK *w, COM_WORK *cw ) ;
static int hp_sp_ck( PLAYER_WORK *w, COM_WORK *cw ) ;
static int com_atemi( PLAYER_WORK *w ) ;
static int com_reppuu( PLAYER_WORK *w ) ;
static int com_sippuu( PLAYER_WORK *w ) ;
static int com_jyaei( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl16_sp0( PLAYER_WORK *w ) ;
static void pl16_sp00( PLAYER_WORK *w ) ;
static void pl16_sp01( PLAYER_WORK *w ) ;
static void pl16_sp1( PLAYER_WORK *w ) ;
static void pl16_sp10( PLAYER_WORK *w ) ;
static void pl16_sp11( PLAYER_WORK *w ) ;
static void pl16_sp13( PLAYER_WORK *w ) ;
static void pl16_sp14( PLAYER_WORK *w ) ;
static void pl16_sp15( PLAYER_WORK *w ) ;
static void pl16_sp16( PLAYER_WORK *w ) ;
static void pl16_sp2( PLAYER_WORK *w ) ;
static void pl16_sp20( PLAYER_WORK *w ) ;
static void pl16_sp21( PLAYER_WORK *w ) ;
static void pl16_sp22( PLAYER_WORK *w ) ;
static void pl16_sp3( PLAYER_WORK *w ) ;
static void pl16_sp30( PLAYER_WORK *w ) ;
static void pl16_sp31( PLAYER_WORK *w ) ;
static void pl16_sp32( PLAYER_WORK *w ) ;
static void pl16_sp33( PLAYER_WORK *w ) ;
static void pl16_sp34( PLAYER_WORK *w ) ;
static void pl16_sp4( PLAYER_WORK *w ) ;
static void pl16_sp40( PLAYER_WORK *w ) ;
static void pl16_sp41( PLAYER_WORK *w ) ;
static void pl16_sp42( PLAYER_WORK *w ) ;
static void pl16_sp43( PLAYER_WORK *w ) ;
static void pl16_sp5( PLAYER_WORK *w ) ;
static void pl16_sp50( PLAYER_WORK *w ) ;
static void pl16_sp51( PLAYER_WORK *w ) ;
static void pl16_sp6( PLAYER_WORK *w ) ;
static void pl16_sp60( PLAYER_WORK *w ) ;
static void pl16_sp61( PLAYER_WORK *w ) ;
static void pl16_sp7( PLAYER_WORK *w ) ;
static void pl16_sp70( PLAYER_WORK *w ) ;
static void pl16_sp71( PLAYER_WORK *w ) ;
static void pl16_sp72( PLAYER_WORK *w ) ;
static void pl16_sp73( PLAYER_WORK *w ) ;
static void pl16_sp74( PLAYER_WORK *w ) ;
static void pl16_sp75( PLAYER_WORK *w ) ;
static void pl16_sp8( PLAYER_WORK *w ) ;
static void pl16_sp80( PLAYER_WORK *w ) ;
static void pl16_sp81( PLAYER_WORK *w ) ;
static void pl16_sp9( PLAYER_WORK *w ) ;
static void pl16_sp90( PLAYER_WORK *w ) ;
static void pl16_nage_int( PLAYER_WORK *w ) ;
static void pl16_nage_mov( PLAYER_WORK *w ) ;
static void nage_sinku( PLAYER_WORK *w ) ;
static void nage_tataki( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl16_init( PLAYER_WORK *w )
{
	efct16_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl16_win( PLAYER_WORK *w )
{
	static void ( *pl16_win_tbl[] )( PLAYER_WORK *w ) = {
		pl16_win0,
		pl16_win1,
		pl16_win2,
		pl16_win3,
	} ;

	pl16_win_tbl[w->routine_3]( w ) ;
}

static void pl16_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl16_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl16_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl16_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and others' against some		*/
/****************************************************************/
void pl16_appear( PLAYER_WORK *w )
{
	static void ( *pl16_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl16_app_int,
		pl16_app_mov,
	} ;

	pl16_appear_tbl[w->routine_3]( w ) ;
}

/* which one, by the opponent: M. Bison, Terry, Rock, or the computer's */
static void pl16_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	PL16_LW( w )->step_no = 0 ;
	if( em->pl_type == PL_BISON ){
		w->type = 1 ;
		pl16_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_TERRY ){
		w->type = 2 ;
		pl16_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_ROCK ){
		w->type = 4 ;
		pl16_app_mov( w ) ;
		return ;
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->pl_enemy_flag ) w->type = 3 ;
	else w->type = 0 ;
	pl16_app_mov( w ) ;
}

static void pl16_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
		type03_app,
		type04_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

/* his own: a voice, and a wait */
static void type00_app( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ty00_app00,
		ty00_app01,
		ty00_app02,
	} ;

	tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty00_app00( PLAYER_WORK *w )
{
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void ty00_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	if( Rnd() & 1 ){
		pl_speech( w, 0 ) ;
		w->timer0 = 132 ;
	}
	else {
		pl_speech( w, 1 ) ;
		w->timer0 = 138 ;
	}
}

static void ty00_app02( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	else pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pls16_set( w, 4, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* against M. Bison: the Reppuken thrown at him */
static void type01_app( PLAYER_WORK *w )
{
	static void ( *type01_app_tbl[] )( PLAYER_WORK *w ) = {
		ty01_app00,
		ty01_app01,
		ty01_app02,
		ty01_app03,
	} ;

	type01_app_tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty01_app00( PLAYER_WORK *w )
{
	PL16_LW( w )->step_no ++ ;
	PL16_LW( w )->reppu_flag = 0 ;
	w->timer1 = 0 ;
}

static void ty01_app01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 2, 2 ) ;
}

static void ty01_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pshl16_set( w, 1, 1 ) ;
		PL16_LW( w )->reppu_flag = 1 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->atck_level = 1 ;
		pshl16_set( w, 2, 1 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		pls16_set( w, 1, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		pls16_set( w, 1, 1 ) ;
	}
	if( w->cg_end_flag < 0 ){
		PL16_LW( w )->step_no ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
}

static void ty01_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_chou1_vc( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* against Terry */
static void type02_app( PLAYER_WORK *w )
{
	static void ( *type02_app_tbl[] )( PLAYER_WORK *w ) = {
		ty02_app00,
		pl_suki_move,
	} ;

	type02_app_tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty02_app00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 81 ) ;
}

/* the computer's */
static void type03_app( PLAYER_WORK *w )
{
	static void ( *type03_app_tbl[] )( PLAYER_WORK *w ) = {
		ty03_app00,
		ty03_app01,
		pl_suki_move,
	} ;

	type03_app_tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty03_app00( PLAYER_WORK *w )
{
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void ty03_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	w->timer0 = 138 ;
}

/* against Rock */
static void type04_app( PLAYER_WORK *w )
{
	static void ( *type04_app_tbl[] )( PLAYER_WORK *w ) = {
		ty04_app00,
		pl_suki_move,
	} ;

	type04_app_tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty04_app00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 82 ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl16_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl16_nml_p00,
		pl_atck_move,
		pl16_nml_p02,
		pl16_nml_p03,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl16_nml_k00,
		pl_atck_move,
		pl16_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sit_k00,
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

/* the punches, near and far; the heavy one with forward held steps in twice */
static void pl16_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) chr_no = 0 ;
		else chr_no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 46 ) chr_no = 2 ;
		else chr_no = 3 ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 3 ;
			chr_no = 30 ;
		}
		else if( w->em_target_dist < 58 ){
			chr_no = 4 ;
			w->routine_3 = 2 ;
		}
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* a step forward as the animation says */
static void pl16_nml_p02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !w->chr_dir ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
	}
}

static void pl16_nml_p03( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		if( !w->chr_dir ) w->xyz.x.w.h -= 32 ;
		else w->xyz.x.w.h += 32 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		if( !w->chr_dir ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
	}
}

/* the kicks, near and far; the far heavy one slides forward */
static void pl16_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 52 ) chr_no = 6 ;
		else chr_no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 48 ) chr_no = 8 ;
		else chr_no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 56 ) chr_no = 10 ;
		else {
			w->routine_3 = 2 ;
			chr_no = 11 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x2000 ;
		}
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl16_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		pl_rate_dir_x( w ) ;
		if( w->rate_x < 0 ) pl_rate_clr( w ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
	pl_atck_move( w ) ;
}

/* the crouching punches */
static void pl16_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks */
static void pl16_sit_k00( PLAYER_WORK *w )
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

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl16_jatck_set( PLAYER_WORK *w )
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
void pl16_special_ck( PLAYER_WORK *w )
{
	if( com_raising( w ) ) return ;
	if( com_dead( w ) ) return ;
	if( com_dead_sw( w ) ) return ;
	if( com_reppuu( w ) ) return ;
	if( com_sippuu( w ) ) return ;
	if( com_atemi( w ) ) return ;
	if( com_jyaei( w ) ) return ;
	if( com_provoke( w ) ) return ;
	if( cmd_gc16_ck( w ) ) return ;
}

int cmd_gc16_ck( PLAYER_WORK *w )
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

static int com_raising( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_1632143p_check( w, cw ) != 1 || w->pl_shl_cnt ) return 0 ;
	if( super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_dead( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_632146k_check( w, cw ) == 1 && lk_sp_ck( w, cw ) && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Deadly Rave's buttons, one for each blow, and its end */
static Uint16 dead_sw_t[10] = {
	0x100, 0x100, 0x10, 0x10, 0x200, 0x20, 0x400, 0x40, 0, 0,
} ;

/* while the Deadly Rave hits: its next button, or once they are done, its end */
static int com_dead_sw( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;
	Uint16 sw ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 8 ){
		switch( w->pl_sp_kind ){
		case 7 :
			if( w->cg_prm ){
				sw = dead_sw_t[PL16_LW( w )->rave_cnt] ;
				if( sw ){
					if( w->pl_sw_buff.on == sw ){
						PL16_LW( w )->rave_next_flag = 1 ;
						return 1 ;
					}
				}
				else if( cmd_214p_check( w, cw ) == 1 && hp_sp_ck( w, cw ) ){
					pl_super_set( w ) ;
					w->pl_sp_kind = 8 ;
					w->chr_dir = w->pl_chr_dir ;
					w->pl_atck_flag = 1 ;
					combo_punch( w, cw ) ;
					return 1 ;
				}
			}
			break ;
		}
	}
	return 0 ;
}

/* the light kick just pressed */
static int lk_sp_ck( PLAYER_WORK *w, COM_WORK *cw )
{
	if( w->pl_sw_buff.trg & KEY_LK ) return 1 ;
	return 0 ;
}

/* the heavy punch just pressed */
static int hp_sp_ck( PLAYER_WORK *w, COM_WORK *cw )
{
	if( w->pl_sw_buff.trg & KEY_HP ) return 1 ;
	return 0 ;
}

static int com_atemi( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_63214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->pl_sp_kind = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_reppuu( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236p_check( w, cw ) != 1 || w->pl_shl_cnt ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sippuu( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_214p_check( w, cw ) != 1 || w->pl_shl_cnt ) return 0 ;
	if( pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_jyaei( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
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
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int em16_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
	case 6 :
		w->pl_atck_flag = 0 ;
	case 4 :
		return 1 ;
		break ;
	case 0 :
		if( !w->pl_shl_cnt ) return 1 ;
		else break ;
	case 2 :
		if( w->jump_flag != 0 && !w->pl_shl_cnt ) return 1 ;
		break ;
	case 3 :
		return em_super_ck( w ) ;
		break ;
	case 7 :
	case 8 :
		return em_super3_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl16_special( PLAYER_WORK *w )
{
	static void ( *pl16_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp0,
		pl16_sp1,
		pl16_sp2,
		pl16_sp3,
		pl16_sp4,
		pl16_sp5,
		pl16_sp6,
		pl16_sp7,
		pl16_sp8,
		pl16_sp9,
	} ;

	pl16_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Reppuken											*/
/*==============================================================*/
static void pl16_sp0( PLAYER_WORK *w )
{
	static void ( *pl16_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp00,
		pl16_sp01,
	} ;

	pl16_sp0_tbl[w->routine_3]( w ) ;
}

static void pl16_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
	PL16_LW( w )->reppu_flag = 0 ;
}

/* the shot and its effects, as the animation says */
static void pl16_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pshl16_set( w, 1, 0 ) ;
		PL16_LW( w )->reppu_flag = 1 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		pshl16_set( w, 2, 0 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		pls16_set( w, 1, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		pls16_set( w, 1, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Atemi Nage: a counter that throws					*/
/*==============================================================*/
static void pl16_sp1( PLAYER_WORK *w )
{
	static void ( *pl16_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp10,
		pl16_sp11,
		pl_suki_move,
		pl16_sp13,
		pl16_sp14,
		pl16_sp15,
		pl16_sp16,
	} ;

	pl16_sp1_tbl[w->routine_3]( w ) ;
}

/* the stance; the computer's strength by its choice */
static void pl16_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	super_add( w, 4 ) ;
	if( w->pl_enemy_flag ){
		switch( w->em_r_buff2 & 15 ){
		case 0 :
			w->atck_level = 0 ;
			break ;
		case 1 :
			w->atck_level = 1 ;
			break ;
		case 2 :
			w->atck_level = 2 ;
			break ;
		}
	}
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl16_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
}

static void pl16_sp13( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
	catch_hosei0( w ) ;
}

/* the one caught slammed down, then let go */
static void pl16_sp14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		switch( w->atck_level ){
		case 0 :
			cam_shake_set( 0 ) ;
			catch_dm_calc( w, 50 ) ;
			ef_sp_gr_hit_set( w, 64, 0 ) ;
			pl_down3_sd( w ) ;
			break ;
		case 1 :
			cam_shake_set( 0 ) ;
			catch_dm_calc( w, 51 ) ;
			ef_sp_gr_hit_set( w, -64, 0 ) ;
			pl_down3_sd( w ) ;
			break ;
		}
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->routine_3 ++ ;
		catch_out( w, w->atck_level + 23 ) ;
	}
	catch_hosei0( w ) ;
}

static void pl16_sp15( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( !w->atck_level ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

static void pl16_sp16( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 = 4 ;
		catch_hosei0( w ) ;
	}
}

/* an attack caught by the stance (from the hits): the counter starts, the opponent held */
void pl16_atemi_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_special_set( w ) ;
	w->routine_3 = 6 ;
	w->pl_sp_kind = 1 ;
	w->pl_atck_flag = 1 ;
	w->hs_timer2 = 8 ;
	em->hs_timer2 = 16 ;
	pl_guard_sd( em ) ;
	pl_catch_sd( w ) ;
	ok_catch( w ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
	switch( w->atck_level ){
	case 0 :
		ef_pgcancel_set( w, -35, 99 ) ;
		break ;
	case 1 :
		ef_pgcancel_set( w, -26, 73 ) ;
		break ;
	case 2 :
		ef_pgcancel_set( w, -31, 34 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Shippuken: the Reppuken in the air					*/
/*==============================================================*/
static void pl16_sp2( PLAYER_WORK *w )
{
	static void ( *pl16_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp20,
		pl16_sp21,
		pl16_sp22,
		pl_atck_move,
	} ;

	pl16_sp2_tbl[w->routine_3]( w ) ;
}

static void pl16_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 9 ) ;
}

/* the shot, and he is thrown back and up by it */
static void pl16_sp21( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x20000, 0x600, 0x40000, -0x5000,
		-0x28000, 0x700, 0x50000, -0x5000,
		-0x30000, 0x800, 0x60000, -0x5000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		pls16_set( w, 0, 0 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->routine_3 ++ ;
		pshl16_set( w, 0, 0 ) ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		rate_x_dir( w ) ;
	}
}

static void pl16_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 47 ) ;
	}
}

/*==============================================================*/
/*			Raging Storm										*/
/*==============================================================*/
static void pl16_sp3( PLAYER_WORK *w )
{
	static void ( *pl16_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp30,
		pl16_sp31,
		pl16_sp32,
		pl16_sp33,
		pl16_sp34,
		pl_suki_move,
	} ;

	pl16_sp3_tbl[w->routine_3]( w ) ;
}

static void pl16_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL16_LW( w )->storm_end_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
	combo_calc( w ) ;
}

static void pl16_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 1, 126 ) ;
	}
}

static void pl16_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->atemi_disable = 1 ;
		super_time_set( w ) ;
	}
}

/* the storm raised: its hits by the level */
static void pl16_sp33( PLAYER_WORK *w )
{
	static Uint8 sp33_tamacnt_t[3] = { 3, 4, 5 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pls16_set( w, 3, 0 ) ;
		pls16_set( w, 3, 1 ) ;
		pshl16_set( w, 3, 0 ) ;
		PL16_LW( w )->storm_hit_cnt = sp33_tamacnt_t[w->atck_level] ;
		w->timer1 = 0 ;
	}
}

static void pl16_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- PL16_LW( w )->storm_hit_cnt <= 0 ){
			w->routine_3 ++ ;
			PL16_LW( w )->storm_end_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 44 ) ;
		}
	}
}

/*==============================================================*/
/*			Jaei Ken: a rush and blows							*/
/*==============================================================*/
static void pl16_sp4( PLAYER_WORK *w )
{
	static void ( *pl16_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp40,
		pl16_sp41,
		pl16_sp42,
		pl16_sp43,
		pl_suki_move,
	} ;

	pl16_sp4_tbl[w->routine_3]( w ) ;
}

static void pl16_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

/* the rush: its speed and time by the strength */
static void pl16_sp41( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { 0x70000, 0x78000, 0x80000 } ;
	static Sint16 time_tbl[3] = { 20, 24, 28 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
		w->timer0 = time_tbl[w->atck_level] ;
		CpSnd_cm_vo_Req( w, 82 ) ;
	}
}

/* near the opponent, the blows; or the rush ends */
static void pl16_sp42( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->em_target_dist < 56 ){
		w->routine_3 ++ ;
		w->rate_x /= 2 ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
		return ;
	}
	if( w->timer0 -- == 0 ){
		w->cg_type = 0 ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
		pl_land_sd( w ) ;
		w->routine_3 = 4 ;
	}
}

static void pl16_sp43( PLAYER_WORK *w )
{
	int ax ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_rate_clr( w ) ;
		if( !w->chr_dir ) ax = -16 ;
		else ax = 16 ;
		w->xyz.x.w.h += ax ;
	}
	if( w->cg_end_flag < 0 ){
		pl_rate_clr( w ) ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			Three shots, which no command starts				*/
/*==============================================================*/
static void pl16_sp5( PLAYER_WORK *w )
{
	static void ( *pl16_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp50,
		pl16_sp51,
	} ;

	pl16_sp5_tbl[w->routine_3]( w ) ;
}

static void pl16_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl16_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pshl16_set( w, 3, 0 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->no_hit_back = 1 ;
		pshl16_set( w, 3, 1 ) ;
	}
	if( w->cg_type & 16 ){
		w->cg_type &= 0xef ;
		w->no_hit_back = 0 ;
		pshl16_set( w, 3, 2 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		pls16_set( w, 2, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		pls16_set( w, 2, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl16_sp6( PLAYER_WORK *w )
{
	static void ( *pl16_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp60,
		pl16_sp61,
	} ;

	pl16_sp6_tbl[w->routine_3]( w ) ;
}

static void pl16_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 27 ) ;
}

/* one of two voices */
static void pl16_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( Rnd() & 1 ) pl_chou1_vc( w ) ;
		else pl_chou2_vc( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Deadly Rave											*/
/*==============================================================*/
static void pl16_sp7( PLAYER_WORK *w )
{
	static void ( *pl16_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp70,
		pl16_sp71,
		pl16_sp72,
		pl16_sp73,
		pl16_sp74,
		pl16_sp75,
		pl_suki_move,
	} ;

	pl16_sp7_tbl[w->routine_3]( w ) ;
}

static void pl16_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_rate_clr( w ) ;
	pl_char_set( w, 2, 29 ) ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	PL16_LW( w )->rave_cnt = 0 ;
	PL16_LW( w )->rave_next_flag = 0 ;
}

static void pl16_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 7, 80 ) ;
	}
}

static void pl16_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl16_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
		w->timer0 = 40 ;
		CpSnd_cm_vo_Req( w, 82 ) ;
	}
}

/* the rush, till it hits or its time ends */
static void pl16_sp74( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->hit_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 31 ) ;
		w->rate_x /= 4 ;
		return ;
	}
	if( w->timer0 -- == 0 ){
		pl_char_set( w, 2, 30 ) ;
		pl_land_sd( w ) ;
		w->routine_3 = 6 ;
	}
}

/* the blows, each as its button is pressed; the computer presses them all, then the end */
static void pl16_sp75( PLAYER_WORK *w )
{
	static Uint8 dead_chr_t[8] = { 32, 33, 34, 35, 36, 37, 38, 39 } ;
	Uint16 sw ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->pl_enemy_flag && w->cg_prm == 2 ){
		sw = dead_sw_t[PL16_LW( w )->rave_cnt] ;
		if( sw ) PL16_LW( w )->rave_next_flag = 1 ;
		else {
			w->routine_3 = 0 ;
			w->pl_sp_kind = 8 ;
			return ;
		}
	}
	if( PL16_LW( w )->rave_next_flag ){
		PL16_LW( w )->rave_next_flag = 0 ;
		pl_char_set( w, 2, dead_chr_t[PL16_LW( w )->rave_cnt] ) ;
		PL16_LW( w )->rave_cnt ++ ;
	}
}

/*==============================================================*/
/*			The Deadly Rave's end								*/
/*==============================================================*/
static void pl16_sp8( PLAYER_WORK *w )
{
	static void ( *pl16_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp80,
		pl16_sp81,
	} ;

	pl16_sp8_tbl[w->routine_3]( w ) ;
}

static void pl16_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 40 ) ;
}

static void pl16_sp81( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type == 14 ){
		w->cg_type = 0 ;
		pl_rate_clr( w ) ;
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl16_sp9( PLAYER_WORK *w )
{
	static void ( *pl16_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp90,
		pl_suki_move,
	} ;

	pl16_sp9_tbl[w->routine_3]( w ) ;
}

static void pl16_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 43 ) ;
}

/****************************************************************/
/*			The throws: one over his back, one slammed down		*/
/****************************************************************/
void pl16_nage( PLAYER_WORK *w )
{
	static void ( *pl16_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl16_nage_int,
		pl16_nage_mov,
	} ;

	pl16_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* both turned round; which throw, by the way it was made */
static void pl16_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL16_LW( w )->step_no = 0 ;
	if( !w->nage_status ){
		w->type = 0 ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		pl_char_set( w, 2, 41 ) ;
	}
	else {
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		w->type = 1 ;
		pl_char_set( w, 2, 42 ) ;
	}
}

static void pl16_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl16_nage_mov_tbl[] )( PLAYER_WORK *w ) = {
		nage_sinku,
		nage_tataki,
	} ;

	pl16_nage_mov_tbl[w->type]( w ) ;
}

static void nage_sinku( PLAYER_WORK *w )
{
	if( !PL16_LW( w )->step_no ){
		if( w->cg_type & 1 ){
			w->cg_type &= 0xfe ;
			PL16_LW( w )->step_no ++ ;
			catch_out( w, 21 ) ;
		}
		pl_char_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->chr_dir ^= 1 ;
			pl_to_normal( w ) ;
		}
	}
}

static void nage_tataki( PLAYER_WORK *w )
{
	if( !PL16_LW( w )->step_no ){
		pl_char_move( w ) ;
		if( w->cg_type & 1 ){
			w->cg_type &= 0xfe ;
			PL16_LW( w )->step_no ++ ;
			catch_out( w, 22 ) ;
		}
		if( w->cg_type & 2 ){
			w->cg_type &= 0xfd ;
			catch_dm_calc( w, 47 ) ;
			ef_sp_gr_hit_set( w, 64, 0 ) ;
			pl_down3_sd( w ) ;
			cam_shake_set( 0 ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->chr_dir ^= 1 ;
			pl_to_normal( w ) ;
		}
	}
}

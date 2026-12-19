/* E. Honda (character 06): his win pose, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl06_def.h"

static void pl06_win0( PLAYER_WORK *w ) ;
static void pl06_win1( PLAYER_WORK *w ) ;
static void pl06_win2( PLAYER_WORK *w ) ;
static void pl06_win3( PLAYER_WORK *w ) ;
static void pl06_app_int( PLAYER_WORK *w ) ;
static void pl06_app_mov( PLAYER_WORK *w ) ;
static void pl06_nml_p00( PLAYER_WORK *w ) ;
static void pl06_nml_k00( PLAYER_WORK *w ) ;
static void pl06_sit_p00( PLAYER_WORK *w ) ;
static void pl06_sit_k00( PLAYER_WORK *w ) ;
static void pl06_jatck00( PLAYER_WORK *w ) ;
int cmd_gc06_ck( PLAYER_WORK *w ) ;
static int com_f_icyou( PLAYER_WORK *w ) ;
static int com_o_musou( PLAYER_WORK *w ) ;
static int com_o_icyou( PLAYER_WORK *w ) ;
static int com_f_zutuki( PLAYER_WORK *w ) ;
static int com_s_hyaku( PLAYER_WORK *w ) ;
static int com_s_harite( PLAYER_WORK *w ) ;
static int com_cyouhatu( PLAYER_WORK *w ) ;
static void pl06_sp0( PLAYER_WORK *w ) ;
static void pl06_sp1( PLAYER_WORK *w ) ;
static void pl06_sp2( PLAYER_WORK *w ) ;
static void pl06_sp3( PLAYER_WORK *w ) ;
static void pl06_sp4( PLAYER_WORK *w ) ;
static void pl06_sp5( PLAYER_WORK *w ) ;
static void pl06_sp6( PLAYER_WORK *w ) ;
static void pl06_sp7( PLAYER_WORK *w ) ;
static void pl06_sp00( PLAYER_WORK *w ) ;
static void pl06_sp01( PLAYER_WORK *w ) ;
static void pl06_sp02( PLAYER_WORK *w ) ;
static void pl06_sp03( PLAYER_WORK *w ) ;
static void pl06_sp04( PLAYER_WORK *w ) ;
static void pl06_sp05( PLAYER_WORK *w ) ;
static void pl06_sp10( PLAYER_WORK *w ) ;
static void pl06_sp11( PLAYER_WORK *w ) ;
static void pl06_sp12( PLAYER_WORK *w ) ;
static void pl06_sp13( PLAYER_WORK *w ) ;
static void pl06_sp14( PLAYER_WORK *w ) ;
static void pl06_sp20( PLAYER_WORK *w ) ;
static void pl06_sp21( PLAYER_WORK *w ) ;
static void pl06_sp30( PLAYER_WORK *w ) ;
static void pl06_sp31( PLAYER_WORK *w ) ;
static void pl06_sp32( PLAYER_WORK *w ) ;
static void pl06_sp33( PLAYER_WORK *w ) ;
static void pl06_sp40( PLAYER_WORK *w ) ;
static void pl06_sp41( PLAYER_WORK *w ) ;
static void pl06_sp42( PLAYER_WORK *w ) ;
static void pl06_sp43( PLAYER_WORK *w ) ;
static void pl06_sp44( PLAYER_WORK *w ) ;
static void pl06_sp45( PLAYER_WORK *w ) ;
static void pl06_sp46( PLAYER_WORK *w ) ;
static void pl06_sp47( PLAYER_WORK *w ) ;
static void pl06_sp48( PLAYER_WORK *w ) ;
static void pl06_sp49( PLAYER_WORK *w ) ;
static void pl06_sp4a( PLAYER_WORK *w ) ;
static void pl06_sp4b( PLAYER_WORK *w ) ;
static void pl06_sp4c( PLAYER_WORK *w ) ;
static void pl06_sp50( PLAYER_WORK *w ) ;
static void pl06_sp51( PLAYER_WORK *w ) ;
static void pl06_sp53( PLAYER_WORK *w ) ;
static void pl06_sp54( PLAYER_WORK *w ) ;
static void pl06_sp55( PLAYER_WORK *w ) ;
static void pl06_sp56( PLAYER_WORK *w ) ;
static void pl06_sp60( PLAYER_WORK *w ) ;
static void pl06_sp61( PLAYER_WORK *w ) ;
static void pl06_sp62( PLAYER_WORK *w ) ;
static void pl06_sp63( PLAYER_WORK *w ) ;
static void pl06_sp65( PLAYER_WORK *w ) ;
static void pl06_sp66( PLAYER_WORK *w ) ;
static void pl06_sp67( PLAYER_WORK *w ) ;
static void pl06_sp68( PLAYER_WORK *w ) ;
static void pl06_sp69( PLAYER_WORK *w ) ;
static void pl06_sp6a( PLAYER_WORK *w ) ;
static void pl06_sp70( PLAYER_WORK *w ) ;
static void pl06_nage_int( PLAYER_WORK *w ) ;
static void pl06_nage_mov( PLAYER_WORK *w ) ;
static void nage_tawara( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void nage_saba( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void nage_saba00( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void nage_saba01( PLAYER_WORK *w, PL06_LOCAL *lw ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl06_init( PLAYER_WORK *w )
{
	efct06_set( w ) ;
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl06_win( PLAYER_WORK *w )
{
	static void ( *pl06_win_tbl[] )( PLAYER_WORK *w ) = {
		pl06_win0,
		pl06_win1,
		pl06_win2,
		pl06_win3,
	} ;

	pl06_win_tbl[w->routine_3]( w ) ;
}

static void pl06_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl06_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl06_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_pause_no + 44 ) ;
}

static void pl06_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl06_appear( PLAYER_WORK *w )
{
	static void ( *pl06_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl06_app_int,
		pl06_app_mov,
	} ;

	pl06_appear_tbl[w->routine_3]( w ) ;
}

static void pl06_app_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	pl_char_set( w, 0, 36 ) ;
}

static void pl06_app_mov( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( Rnd() & 1 ) pl_chou1_vc( w ) ;
		else pl_chou2_vc( w ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		pls06_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl06_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl06_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl06_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sit_k00,
		pl_atck_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl06_jatck00,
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

/* the punches, near and far */
static void pl06_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) no = 0 ;
		else no = 1 ;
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

/* the kicks, near and far, and forward with the heavy */
static void pl06_nml_k00( PLAYER_WORK *w )
{
	int no ;
	int flag = 0 ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_FORWARD ){
			no = 30 ;
			flag = 1 ;
		}
		else if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
	w->sit_grd_req = flag ;
}

static void pl06_sit_p00( PLAYER_WORK *w )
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

static void pl06_sit_k00( PLAYER_WORK *w )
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
void pl06_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->dir == 0 && !w->atck_kind && w->atck_level == 2 ){
		w->atck_status = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_nml( w, 20 ) ;
		return ;
	}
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

/* the heavy punch straight up, pressing down: the stick steers him */
static void pl06_jatck00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->atck_lever & KEY_FORWARD ){
			switch( w->sjump_flag ){
			case -1 :
				w->rate_x = -0x10000 ;
				break ;
			case 0 :
				w->rate_x = -0x18000 ;
				break ;
			case 1 :
				w->rate_x = -0x28000 ;
				break ;
			}
			if( w->chr_dir ) w->rate_x = -w->rate_x ;
		}
		else if( w->atck_lever & KEY_BACK ){
			switch( w->sjump_flag ){
			case -1 :
				w->rate_x = 0x10000 ;
				break ;
			case 0 :
				w->rate_x = 0x18000 ;
				break ;
			case 1 :
				w->rate_x = 0x28000 ;
				break ;
			}
			if( w->chr_dir ) w->rate_x = -w->rate_x ;
		}
		else w->rate_x = 0 ;
	}
	else w->rate_x = 0 ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl06_special_ck( PLAYER_WORK *w )
{
	if( com_o_musou( w ) ) return ;
	if( com_f_icyou( w ) ) return ;
	if( com_o_icyou( w ) ) return ;
	if( com_f_zutuki( w ) ) return ;
	if( com_s_hyaku( w ) ) return ;
	if( com_s_harite( w ) ) return ;
	if( com_cyouhatu( w ) ) return ;
	if( cmd_gc06_ck( w ) ) return ;
}

int cmd_gc06_ck( PLAYER_WORK *w )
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

/* the 720 with a punch, at level 3 only */
static int com_f_icyou( PLAYER_WORK *w )
{
	if( round2_p_check( w, &w->com_w[6] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Oni-Musou: back held, then forward, back, forward and a punch */
static int com_o_musou( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( chg_4646p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Oicho Throw */
static int com_o_icyou( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( round1_p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Super Zutsuki, the headbutt */
static int com_f_zutuki( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( chg_46p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Super Hyakkan Otoshi, the leap and drop */
static int com_s_hyaku( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( chg_28k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hyakuretsu Harite, the slaps by a punch pressed fast */
static int com_s_harite( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( rapid_p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_cyouhatu( PLAYER_WORK *w )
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
/*			Which moves can be cancelled into a super combo		*/
/****************************************************************/
int em06_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 5 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 1 :
	case 3 :
		if( !w->jump_flag ) return 1 ;
		break ;
	case 4 :
		if( w->jump_flag == 0 ) return em_super_ck( w ) ;
		break ;
	case 6 :
		if( !w->jump_flag ){
			w->pl_atck_flag = 0 ;
			return em_super3_ck( w ) ;
		}
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl06_special( PLAYER_WORK *w )
{
	static void ( *pl06_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp0,
		pl06_sp1,
		pl06_sp2,
		pl06_sp3,
		pl06_sp4,
		pl06_sp5,
		pl06_sp6,
		pl06_sp7,
	} ;

	pl06_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the Super Zutsuki: he flies forward head first */
static void pl06_sp0( PLAYER_WORK *w )
{
	static void ( *pl06_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp00,
		pl06_sp01,
		pl06_sp02,
		pl06_sp03,
		pl06_sp04,
		pl06_sp05,
		pl_suki_move,
	} ;

	pl06_sp0_tbl[w->routine_3]( w ) ;
}

static void pl06_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		break ;
	case 1 :
		w->rate_x = 0x80000 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl06_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->hit_flag ) w->routine_3 = 4 ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 10 ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
}

static void pl06_sp02( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->kabe_flag - w->chr_dir == 1 ){
		w->routine_3 = 5 ;
		w->rate_x = 0 ;
	}
	else if( w->hit_flag ) w->routine_3 = 4 ;
	else if( w->timer0 -- ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 9 ;
			break ;
		case 1 :
			w->timer0 = 12 ;
			break ;
		case 2 :
			w->timer0 = 40 ;
			break ;
		}
	}
}

static void pl06_sp03( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->hit_flag ){
		w->routine_3 = 4 ;
		return ;
	}
	if( w->kabe_flag - w->chr_dir == 1 ) goto next ;
	if( w->pl_oshi_flag ){
		w->routine_3 = 6 ;
		return ;
	}
	if( w->timer0 -- ) return ;
next :
	w->routine_3 = 5 ;
	w->rate_x = 0 ;
}

/* knocked back off a hit */
static void pl06_sp04( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = -0x40000 ;
	w->rate_gx = 0x2000 ;
	rate_x_dir( w ) ;
}

static void pl06_sp05( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the Super Hyakkan Otoshi: he leaps up and drops on the opponent */
static void pl06_sp1( PLAYER_WORK *w )
{
	static void ( *pl06_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp10,
		pl06_sp11,
		pl06_sp12,
		pl06_sp13,
		pl06_sp14,
		pl_suki_move,
	} ;

	pl06_sp1_tbl[w->routine_3]( w ) ;
}

static void pl06_sp10( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0xa0000, -0xa000, 0x40000, -0x1000,
		0xc0000, -0xc000, 0x50000, -0x1000,
		0x128000, -0x11000, 0x5c000, -0x1000,
	} ;

	w->routine_3 ++ ;
	w->rate_x = spd_tbl[w->atck_level * 4] ;
	w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
	w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
	w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
}

static void pl06_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
}

/* up while it moves forward, then the drop */
static void pl06_sp12( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_x > 0 ){
		if( !w->cg_type ) pl_char_move( w ) ;
	}
	else {
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = -0x40000 ;
		w->rate_gy = -0x4c00 ;
		pl_char_move( w ) ;
	}
}

static void pl06_sp13( PLAYER_WORK *w )
{
	if( w->cg_type >= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl06_sp14( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 46 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/* the taunt */
static void pl06_sp2( PLAYER_WORK *w )
{
	static void ( *pl06_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp20,
		pl06_sp21,
		pl_suki_move,
	} ;

	pl06_sp2_tbl[w->routine_3]( w ) ;
}

static void pl06_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 14 ) ;
	provoke_gauge_up( w ) ;
	if( Rnd() & 1 ) pl_chou1_vc( w ) ;
	else pl_chou2_vc( w ) ;
}

static void pl06_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pls06_set( w, 0, 0 ) ;
	}
}

/* the Hyakuretsu Harite: the slaps go on while the punches are pressed */
static void pl06_sp3( PLAYER_WORK *w )
{
	static void ( *pl06_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp30,
		pl06_sp31,
		pl06_sp32,
		pl06_sp33,
	} ;

	pl06_sp3_tbl[w->routine_3]( w ) ;
}

static void pl06_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl06_sp31( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0, 0,
		0x84000, -0x8000,
		0xb0000, -0xb000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
		PL06_LW( w )->punch_on = 0 ;
		PL06_LW( w )->keep_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 16 ;
			PL06_LW( w )->slap_btn = 0x100 ;
			break ;
		case 1 :
			w->timer0 = 14 ;
			PL06_LW( w )->slap_btn = 0x200 ;
			break ;
		case 2 :
			w->timer0 = 12 ;
			PL06_LW( w )->slap_btn = 0x400 ;
			break ;
		}
	}
}

/* the slaps: each punch pressed keeps them going, at its own strength */
static void pl06_sp32( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->rate_x > 0 ) pl_rate_dir_x( w ) ;
	else pl_rate_clr_x( w ) ;
	pl_char_move( w ) ;
	if( !w->pl_enemy_flag ) PL06_LW( w )->punch_on = w->pl_sp_buff.on & KEY_PUNCH ;
	if( em->damage_new < 0 || w->pl_enemy_flag != 0 || Sys->game_demo_flag != 0 || Sys->time_over_flag != 0 || Sys->here_busy_flag != 0 ) PL06_LW( w )->punch_on = 0 ;
	if( w->pl_enemy_flag ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			switch( PL06_LW( w )->slap_btn ){
			case 0x100 :
				pl_char_set( w, 2, 22 ) ;
				break ;
			case 0x200 :
				pl_char_set( w, 2, 23 ) ;
				break ;
			case 0x400 :
				pl_char_set( w, 2, 24 ) ;
				break ;
			}
		}
	}
	else {
		if( !PL06_LW( w )->punch_on ){
			if( -- w->timer0 <= 0 ){
				w->routine_3 ++ ;
				switch( PL06_LW( w )->slap_btn ){
				case 0x100 :
					pl_char_set( w, 2, 22 ) ;
					break ;
				case 0x200 :
					pl_char_set( w, 2, 23 ) ;
					break ;
				case 0x400 :
					pl_char_set( w, 2, 24 ) ;
					break ;
				}
			}
		}
		else {
			w->pl_rensya_flag = 1 ;
			PL06_LW( w )->keep_flag = 1 ;
			if( ( PL06_LW( w )->punch_on & 0x100 ) == 0x100 ){
				w->timer0 = 16 ;
				PL06_LW( w )->slap_btn = 0x100 ;
			}
			if( ( PL06_LW( w )->punch_on & 0x200 ) == 0x200 ){
				w->timer0 = 14 ;
				PL06_LW( w )->slap_btn = 0x200 ;
			}
			if( ( PL06_LW( w )->punch_on & 0x400 ) == 0x400 ){
				w->timer0 = 12 ;
				PL06_LW( w )->slap_btn = 0x400 ;
			}
		}
		if( w->cg_end_flag < 0 && PL06_LW( w )->keep_flag ){
			PL06_LW( w )->keep_flag = 0 ;
			switch( PL06_LW( w )->slap_btn ){
			case 0x100 :
				pl_char_set( w, 2, 19 ) ;
				break ;
			case 0x200 :
				pl_char_set( w, 2, 20 ) ;
				break ;
			case 0x400 :
				pl_char_set( w, 2, 21 ) ;
				break ;
			}
		}
	}
}

static void pl06_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/* the Oni-Musou: a rush of headbutts and slaps */
static void pl06_sp4( PLAYER_WORK *w )
{
	static void ( *pl06_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp40,
		pl06_sp41,
		pl06_sp42,
		pl06_sp43,
		pl06_sp44,
		pl06_sp45,
		pl06_sp46,
		pl06_sp47,
		pl06_sp48,
		pl06_sp49,
		pl06_sp4a,
		pl06_sp4b,
		pl06_sp4c,
	} ;

	pl06_sp4_tbl[w->routine_3]( w ) ;
}

static void pl06_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_rate_clr( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x80000 ;
		break ;
	case 1 :
		w->rate_x = 0xa0000 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
	CpSnd_pl_vo_Req( w, 28 ) ;
}

static void pl06_sp41( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 13, 90 ) ;
	}
	pl_char_move( w ) ;
}

static void pl06_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
}

static void pl06_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl06_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			PL06_LW( w )->move_timer = 20 ;
			break ;
		case 1 :
			PL06_LW( w )->move_timer = 40 ;
			break ;
		case 2 :
			PL06_LW( w )->move_timer = 40 ;
			break ;
		}
	}
}

/* the headbutt's flight: on till it hits, reaches the opponent, or its time is up */
static void pl06_sp44( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( !w->hit_flag ){
		if( w->kabe_flag - w->chr_dir == 1 ) goto next ;
		if( !w->pl_oshi_flag ){
			PL06_LW( w )->move_timer -- ;
			if( PL06_LW( w )->move_timer ) return ;
		}
next :
		w->routine_3 ++ ;
	}
	else {
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
	}
}

static void pl06_sp45( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { -0x80000, -0x90000, -0xa0000 } ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ) pl_rate_add_x( w ) ;
	else {
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->chr_dir ) w->xyz.x.w.h += 16 ;
			else w->xyz.x.w.h -= 16 ;
		}
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->hit_flag = 0 ;
			w->rate_x = spd_tbl[w->atck_level] ;
			if( w->chr_dir ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, w->atck_level + 36 ) ;
		}
	}
}

static void pl06_sp46( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL06_LW( w )->move_timer = 8 ;
		pshl06_set( w ) ;
	}
}

static void pl06_sp47( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->hit_flag || w->kabe_flag - w->chr_dir == 1 ) goto next ;
	if( !w->pl_oshi_flag ){
		PL06_LW( w )->move_timer -- ;
		if( PL06_LW( w )->move_timer ) return ;
	}
next :
	w->routine_3 ++ ;
}

/* at level 1 it ends here; the others go on to the last headbutt */
static void pl06_sp48( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ) pl_rate_add_x( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
	if( w->cg_end_flag < 0 ){
		switch( w->atck_level ){
		case 0 :
			pl_to_sit( w ) ;
			break ;
		case 1 :
			w->routine_3 ++ ;
			w->routine_3 ++ ;
			w->hit_flag = 0 ;
			w->rate_x = 0x90000 ;
			w->rate_gx = 0 ;
			pl_char_set( w, 2, 39 ) ;
			return ;
		default :
			w->routine_3 ++ ;
			w->hit_flag = 0 ;
			w->rate_x = 0xa0000 ;
			w->rate_gx = -0x8000 ;
			pl_char_set( w, 2, 40 ) ;
			break ;
		}
	}
}

static void pl06_sp49( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x > 0 ) pl_rate_dir_x( w ) ;
	else pl_rate_clr_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

static void pl06_sp4a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL06_LW( w )->move_timer = 8 ;
		pshl06_set( w ) ;
	}
}

static void pl06_sp4b( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->hit_flag || w->kabe_flag - w->chr_dir == 1 ) goto next ;
	if( !w->pl_oshi_flag ){
		PL06_LW( w )->move_timer -- ;
		if( PL06_LW( w )->move_timer ) return ;
	}
next :
	w->routine_3 ++ ;
}

static void pl06_sp4c( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/* the Oicho Throw: a grab, then he carries the opponent up and slams it down */
static void pl06_sp5( PLAYER_WORK *w )
{
	static void ( *pl06_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp50,
		pl06_sp51,
		pl_suki_move,
		pl06_sp53,
		pl06_sp54,
		pl06_sp55,
		pl06_sp56,
	} ;

	pl06_sp5_tbl[w->routine_3]( w ) ;
}

static void pl06_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 3 ) ;
}

/* the grab: on to the throw if it holds, or the miss */
static void pl06_sp51( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ) pl_char_move( w ) ;
	else {
		if( catch_check( w, w->atck_level + 85 ) == 1 ){
			super_add( w, 4 ) ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 7 ) ;
			catch_hosei0( w ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 4 ) ;
		}
	}
}

static void pl06_sp53( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 97 ) ;
		CpSnd_cm_vo_Req( w, 50 ) ;
		pl_down3_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		em->rate_x = 0x40000 ;
		em->rate_gx = -0x6000 ;
		em->rate_y = 0x20000 ;
		em->rate_gy = -0xc000 ;
		rate_x_dir( em ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
}

static void pl06_sp54( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	pl_rate_add( em ) ;
	if( em->rate_y < 0 && land_pos_ck( em ) == 1 ) pl_rate_clr( em ) ;
	if( w->rate_y < 0 && w->land_pos + 8 >= w->xyz.y.w.h ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->xyz.y.w.h += 8 ;
		pl_char_set( w, 2, 45 ) ;
		catch_dm_calc( w, w->atck_level + 137 ) ;
		pl_down4_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
	}
}

static void pl06_sp55( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		em->pl_sleep_flag = 1 ;
		w->cg_type = 0 ;
		if( w->chr_dir ) w->xyz.x.w.h += 80 ;
		else w->xyz.x.w.h -= 80 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		catch_out( w, w->atck_level + 85 ) ;
	}
}

static void pl06_sp56( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the 720's super, a grab and a fall onto the opponent; its voices are one of three chosen at its start */
static void pl06_sp6( PLAYER_WORK *w )
{
	static void ( *pl06_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp60,
		pl06_sp61,
		pl06_sp62,
		pl06_sp63,
		pl_suki_move,
		pl06_sp65,
		pl06_sp66,
		pl06_sp67,
		pl06_sp68,
		pl06_sp69,
		pl06_sp6a,
	} ;

	pl06_sp6_tbl[w->routine_3]( w ) ;
}

static void pl06_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->atck_level = 2 ;
	w->timer1 = Rnd() & 3 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 29 ) ;
	CpSnd_pl_vo_Req( w, 27 ) ;
}

static void pl06_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -71, 66 ) ;
	}
}

static void pl06_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		pl_char_set( w, 2, 3 ) ;
	}
}

static void pl06_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( catch_check( w, 70 ) == 1 ){
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 5 ;
			pl_char_set( w, 2, 30 ) ;
			catch_hosei0( w ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 4 ) ;
		}
	}
}

static void pl06_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, 71 ) ;
		switch( w->timer1 ){
		case 0 :
			CpSnd_pl_vo_Req( w, 30 ) ;
			break ;
		case 1 :
			CpSnd_pl_vo_Req( w, 31 ) ;
			break ;
		default :
			CpSnd_pl_vo_Req( w, 33 ) ;
			break ;
		}
		pl_down3_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x4000 ;
		rate_x_dir( w ) ;
	}
}

static void pl06_sp66( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	catch_hosei0( w ) ;
	if( !w->cg_prm ) pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_prm = 0 ;
		if( w->chr_dir ){
			/* nothing here for either side */
		}
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		catch_dm_calc( w, 125 ) ;
		pl_down3_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		switch( w->timer1 ){
		case 0 :
			CpSnd_pl_vo_Req( w, 25 ) ;
			break ;
		case 1 :
			break ;
		default :
			CpSnd_pl_vo_Req( w, 34 ) ;
			break ;
		}
	}
}

static void pl06_sp67( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0xc0000 ;
		w->rate_gy = -0xc000 ;
		rate_x_dir( w ) ;
		em->rate_x = 0x40000 ;
		em->rate_gx = -0x6000 ;
		em->rate_y = 0x20000 ;
		em->rate_gy = -0xc000 ;
		if( w->chr_dir ){
			em->rate_x = -em->rate_x ;
			em->rate_gx = -em->rate_gx ;
		}
	}
}

static void pl06_sp68( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add( w ) ;
	pl_rate_add( em ) ;
	pl_char_move( w ) ;
	if( em->xyz.y.w.h < em->land_pos + 40 ) pl_rate_clr( em ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->xyz.y.w.h += 8 ;
		pl_char_set( w, 2, 45 ) ;
		catch_dm_calc( w, 72 ) ;
		switch( w->timer1 ){
		case 0 :
			CpSnd_pl_vo_Req( w, 26 ) ;
			break ;
		case 1 :
			CpSnd_pl_vo_Req( w, 32 ) ;
			break ;
		default :
			break ;
		}
		pl_kick1_sd( em ) ;
		pl_down4_sd( w ) ;
		ef_sp_gr_hit_set( w, -64, 0 ) ;
	}
}

static void pl06_sp69( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		em->pl_sleep_flag = 1 ;
		catch_out( w, 70 ) ;
		if( !w->chr_dir ) w->xyz.x.w.h -= 80 ;
		else w->xyz.x.w.h += 80 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl06_sp6a( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}

/* the EX move */
static void pl06_sp7( PLAYER_WORK *w )
{
	static void ( *pl06_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp70,
		pl_suki_move,
	} ;

	pl06_sp7_tbl[w->routine_3]( w ) ;
}

static void pl06_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 31 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl06_nage( PLAYER_WORK *w )
{
	static void ( *pl06_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl06_nage_int,
		pl06_nage_mov,
	} ;

	pl06_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the throw chosen: 0 the throw behind, 1 the hold */
static void pl06_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL06_LW( w )->throw_step = 0 ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		w->type = 0 ;
		pl_char_set( w, 2, 0 ) ;
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 2, 1 ) ;
		w->timer = 180 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
}

/* the throw's steps, passed his own work */
static void pl06_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl06_nage_mov_tbl[] )( PLAYER_WORK *w, PL06_LOCAL *lw ) = {
		nage_tawara,
		nage_saba,
	} ;

	pl06_nage_mov_tbl[w->type]( w, PL06_LW( w ) ) ;
}

/* the throw behind */
static void nage_tawara( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		PL06_LW( w )->throw_step ++ ;
		catch_out( w, 76 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
	}
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the hold: the slaps till it breaks free, then the throw */
static void nage_saba( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	static void ( *nage_saba_tbl[] )( PLAYER_WORK *w, PL06_LOCAL *lw ) = {
		nage_saba00,
		nage_saba01,
	} ;

	nage_saba_tbl[PL06_LW( w )->throw_step]( w, PL06_LW( w ) ) ;
}

static void nage_saba00( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_tight_sd( em ) ;
		if( !w->timer0 ){
			w->timer0 = 1 ;
			catch_dm_calc3( w, 89 ) ;
			ef_phit_set( w, -40, 88 ) ;
		}
		else {
			catch_dm_calc3( w, 94 ) ;
			ef_phit_set( w, -40, 88 ) ;
		}
		if( em->damage_new <= 0 || w->timer1 != 0 ){
			PL06_LW( w )->throw_step ++ ;
			pl_char_set( w, 2, 2 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( pl_nige_check( w, em ) == 1 ) w->timer1 = 1 ;
}

static void nage_saba01( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_tight_sd( em ) ;
		catch_out( w, 133 ) ;
		ef_phit_set( w, -40, 88 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

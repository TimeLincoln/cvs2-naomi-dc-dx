/* Eagle (character 35): his win poses, entrances, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "pl23_def.h"

static void pl23_win0( PLAYER_WORK *w ) ;
static void pl23_win1( PLAYER_WORK *w ) ;
static void pl23_win2( PLAYER_WORK *w ) ;
static void pl23_win3( PLAYER_WORK *w ) ;
static void pl23_win4( PLAYER_WORK *w ) ;
static void pl23_appear0( PLAYER_WORK *w ) ;
static void pl23_appear1( PLAYER_WORK *w ) ;
static void pl23_appear2( PLAYER_WORK *w ) ;
static void vs04_appear0( PLAYER_WORK *w ) ;
static void vs04_appear1( PLAYER_WORK *w ) ;
static void vs04_appear2( PLAYER_WORK *w ) ;
static void vs27_appear0( PLAYER_WORK *w ) ;
static void vs27_appear1( PLAYER_WORK *w ) ;
static void vs27_appear2( PLAYER_WORK *w ) ;
static void pl23_nml_p00( PLAYER_WORK *w ) ;
static void pl23_nml_p01( PLAYER_WORK *w ) ;
static void pl23_nml_k00( PLAYER_WORK *w ) ;
static void pl23_nml_k01( PLAYER_WORK *w ) ;
static void pl23_sit_p00( PLAYER_WORK *w ) ;
static void pl23_sit_p01( PLAYER_WORK *w ) ;
static void pl23_sit_k00( PLAYER_WORK *w ) ;
static void pl23_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sp_ranbu_ck( PLAYER_WORK *w ) ;
static int cmd_sp_kaiten_ck( PLAYER_WORK *w ) ;
static int cmd_kaiten_ck( PLAYER_WORK *w ) ;
static int cmd_golf_ck( PLAYER_WORK *w ) ;
static int cmd_guard_ck( PLAYER_WORK *w ) ;
static int cmd_kisyu_ck( PLAYER_WORK *w ) ;
static int cmd_tsuki_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc23_ck( PLAYER_WORK *w ) ;
static void pl23_sp0( PLAYER_WORK *w ) ;
static void pl23_sp1( PLAYER_WORK *w ) ;
static void pl23_sp2( PLAYER_WORK *w ) ;
static void pl23_sp3( PLAYER_WORK *w ) ;
static void pl23_sp4( PLAYER_WORK *w ) ;
static void pl23_sp5( PLAYER_WORK *w ) ;
static void pl23_sp6( PLAYER_WORK *w ) ;
static void pl23_sp7( PLAYER_WORK *w ) ;
static void pl23_sp8( PLAYER_WORK *w ) ;
static void pl23_sp00( PLAYER_WORK *w ) ;
static void pl23_sp01( PLAYER_WORK *w ) ;
static void pl23_sp10( PLAYER_WORK *w ) ;
static void pl23_sp11( PLAYER_WORK *w ) ;
static void pl23_sp12( PLAYER_WORK *w ) ;
static void pl23_sp20( PLAYER_WORK *w ) ;
static void pl23_sp21( PLAYER_WORK *w ) ;
static void pl23_sp22( PLAYER_WORK *w ) ;
static void pl23_sp23( PLAYER_WORK *w ) ;
static void pl23_sp30( PLAYER_WORK *w ) ;
static void pl23_sp31( PLAYER_WORK *w ) ;
static void pl23_sp40( PLAYER_WORK *w ) ;
static void pl23_sp41( PLAYER_WORK *w ) ;
static void pl23_sp42( PLAYER_WORK *w ) ;
static void pl23_sp50( PLAYER_WORK *w ) ;
static void pl23_sp51( PLAYER_WORK *w ) ;
static void pl23_sp52( PLAYER_WORK *w ) ;
static void pl23_sp53( PLAYER_WORK *w ) ;
static void pl23_sp54( PLAYER_WORK *w ) ;
static void pl23_sp55( PLAYER_WORK *w ) ;
static void pl23_sp57( PLAYER_WORK *w ) ;
static void pl23_sp60( PLAYER_WORK *w ) ;
static void pl23_sp61( PLAYER_WORK *w ) ;
static void pl23_sp62( PLAYER_WORK *w ) ;
static void pl23_sp63( PLAYER_WORK *w ) ;
static void pl23_sp64( PLAYER_WORK *w ) ;
static void pl23_sp65( PLAYER_WORK *w ) ;
static void pl23_sp66( PLAYER_WORK *w ) ;
static void pl23_sp70( PLAYER_WORK *w ) ;
static void pl23_sp71( PLAYER_WORK *w ) ;
static void pl23_sp80( PLAYER_WORK *w ) ;
static void pl23_sp81( PLAYER_WORK *w ) ;
static void pl23_nage0( PLAYER_WORK *w ) ;
static void pl23_nage1( PLAYER_WORK *w ) ;
static void pl23_nage2( PLAYER_WORK *w ) ;
static void pl23_nage3( PLAYER_WORK *w ) ;
static void pl23_nage4( PLAYER_WORK *w ) ;
static void pl23_se_init( PLAYER_WORK *w ) ;
static void pl23_se_set( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl23_init( PLAYER_WORK *w )
{
	efct23_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl23_win( PLAYER_WORK *w )
{
	static void ( *pl23_win_tbl[] )( PLAYER_WORK *w ) = {
		pl23_win0,
		pl23_win1,
		pl23_win2,
		pl23_win3,
		pl23_win4,
	} ;

	pl23_win_tbl[w->routine_3]( w ) ;
}

static void pl23_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl23_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl23_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

/* the pose's end gives how long he holds it */
static void pl23_win3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = w->cg_type ;
	}
}

static void pl23_win4( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ){
		score_wait_wait( w ) ;
		return ;
	}
	w->timer0 -- ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance: against Zangief, Chang, and his own	*/
/****************************************************************/
void pl23_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_appear0,
		pl23_appear1,
		pl23_appear2,
	} ;
	static void ( *tbl4[] )( PLAYER_WORK *w ) = {
		vs04_appear0,
		vs04_appear1,
		vs04_appear2,
		pl23_sp71,
		pl23_appear2,
	} ;
	static void ( *tbl39[] )( PLAYER_WORK *w ) = {
		vs27_appear0,
		vs27_appear1,
		vs27_appear2,
		pl23_sp71,
		pl23_appear2,
	} ;

	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_ZANGIEF ) tbl4[w->routine_3]( w ) ;
	else if( em->pl_type == PL_CHANG ) tbl39[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl23_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl23_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl23_appear2( PLAYER_WORK *w )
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
}

/* against Zangief: he walks in from off the screen, sweeping his stick */
static void vs04_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	w->rate_x = 0x18000 ;
	w->rate_gx = 0 ;
	w->timer0 = 22 ;
	w->timer1 = 0 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void vs04_appear1( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->vs_player ;

#endif
	if( Sys->wait_appear_flag ) return ;
	if( w->timer0 <= 0 ){
		switch( w->timer1 ){
		case 0 :
			w->rate_x = -( w->rate_x * 4 ) ;
			w->timer0 = 5 ;
			w->timer1 ++ ;
			ef_phit_spe_ctr_set( w, -67, 88 ) ;
#ifdef CVS2_REV2
			Vib_req( em->pl_id, 4 ) ;
#endif
			CpSnd_cm_vo_Req( w, 42 ) ;
			break ;
		case 1 :
			w->rate_x = w->rate_x / -4 ;
			w->timer0 = 20 ;
			w->timer1 ++ ;
			break ;
		case 2 :
			w->routine_3 ++ ;
			pl_char_set( w, 1, 2 ) ;
			w->rate_x = ( !w->chr_dir ) ? 0x30000 : -0x30000 ;
			w->timer0 = 7 ;
			ef_phit_spe_ctr_set( w, -67, 88 ) ;
#ifdef CVS2_REV2
			Vib_req( em->pl_id, 4 ) ;
#endif
			CpSnd_cm_vo_Req( w, 42 ) ;
			break ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->timer0 -- ;
			pl_rate_add_x( w ) ;
		}
	}
}

static void vs04_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 > 0 ){
		w->timer0 -- ;
		pl_rate_add_x( w ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
		w->scr_stop_req = 0 ;
		w->timer0 = 102 ;
		pl_char_set( w, 2, 24 ) ;
	}
}

/* against Chang */
static void vs27_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 48 ;
	pl_char_set( w, 0, 0 ) ;
}

static void vs27_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 17 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs27_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		switch( w->cg_type ){
		case 1 :
			CpSnd_cm_vo_Req( w, 42 ) ;
			break ;
		case 2 :
			CpSnd_pl_vo_Req( w, 42 ) ;
			break ;
		case 3 :
			CpSnd_pl_vo_Req( w, 28 ) ;
			break ;
		}
		w->cg_type = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 102 ;
		pl_char_set( w, 2, 24 ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl23_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl23_nml_p00,
		pl23_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl23_nml_k00,
		pl23_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sit_p00,
		pl23_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sit_k00,
		pl23_sit_k01,
	} ;

	if( w->routine_3 == 0 ) pl23_se_init( w ) ;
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
	pl23_se_set( w ) ;
}

/* the punches, near and far */
static void pl23_nml_p00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 66 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl23_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far */
static void pl23_nml_k00( PLAYER_WORK *w )
{
	int no ;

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
		if( w->em_target_dist < 70 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl23_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching punches */
static void pl23_sit_p00( PLAYER_WORK *w )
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

static void pl23_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks */
static void pl23_sit_k00( PLAYER_WORK *w )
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

static void pl23_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl23_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	pl23_se_init( w ) ;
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
void pl23_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_ranbu_ck( w ) ) return ;
	if( cmd_sp_kaiten_ck( w ) ) return ;
	if( cmd_golf_ck( w ) ) return ;
	if( cmd_guard_ck( w ) ) return ;
	if( cmd_kaiten_ck( w ) ) return ;
	if( cmd_kisyu_ck( w ) ) return ;
	if( cmd_tsuki_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc23_ck( w ) ) return ;
}

/* the super combo of blows that ends in a strike from above */
static int cmd_sp_ranbu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_23623p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo that catches an attack */
static int cmd_sp_kaiten_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_214214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Manchester Black */
static int cmd_kaiten_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the swing that knocks shots back */
static int cmd_golf_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the spinning sticks, kept going while the punch is held */
static int cmd_guard_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_236p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the hop and blow from above */
static int cmd_kisyu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_214k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the rush forward */
static int cmd_tsuki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_41236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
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
		w->pl_sp_kind = 7 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

int cmd_gc23_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 8 ;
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
int em23_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 7 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
	case 1 :
	case 3 :
	case 4 :
		return 1 ;
	default :
		break ;
	case 5 :
	case 6 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl23_special( PLAYER_WORK *w )
{
	static void ( *pl23_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp0,
		pl23_sp1,
		pl23_sp2,
		pl23_sp3,
		pl23_sp4,
		pl23_sp5,
		pl23_sp6,
		pl23_sp7,
		pl23_sp8,
	} ;

	pl23_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Manchester Black									*/
/*==============================================================*/
static void pl23_sp0( PLAYER_WORK *w )
{
	static void ( *pl23_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp00,
		pl23_sp01,
		pl_suki_move,
	} ;

	pl23_sp0_tbl[w->routine_3]( w ) ;
}

static void pl23_sp00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->timer0 = w->atck_level + 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x10000 ;
		break ;
	case 2 :
		w->rate_x = 0x18000 ;
		break ;
	}
	w->rate_gx = 0 ;
	if( em->pl_nando >= 18 ) w->sit_grd_req = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
	pl23_se_init( w ) ;
}

/* a blow for each strength, then the last */
static void pl23_sp01( PLAYER_WORK *w )
{
	if( w->cg_prm ) pl_rate_dir_x( w ) ;
	pl_char_move( w ) ;
	pl23_se_set( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 3 ) ;
		}
	}
}

/*==============================================================*/
/*			The hop												*/
/*==============================================================*/
static void pl23_sp1( PLAYER_WORK *w )
{
	static void ( *pl23_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp10,
		pl23_sp11,
		pl23_sp12,
		pl_suki_move,
	} ;

	pl23_sp1_tbl[w->routine_3]( w ) ;
}

static void pl23_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl23_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) return ;
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x3c000 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x7000 ;
		break ;
	case 1 :
		w->rate_x = 0x4c000 ;
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x7000 ;
		break ;
	case 2 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		break ;
	}
	w->rate_gx = 0 ;
	if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	CpSnd_cm_vo_Req( w, 60 ) ;
	CpSnd_pl_vo_Req( w, 27 ) ;
}

static void pl23_sp12( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
		CpSnd_pl_vo_Req( w, 42 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The rush											*/
/*==============================================================*/
static void pl23_sp2( PLAYER_WORK *w )
{
	static void ( *pl23_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp20,
		pl23_sp21,
		pl23_sp22,
		pl23_sp23,
		pl_suki_move,
	} ;

	pl23_sp2_tbl[w->routine_3]( w ) ;
}

static void pl23_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		break ;
	case 1 :
		w->rate_x = 0xc0000 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl23_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		CpSnd_cm_vo_Req( w, 62 ) ;
		CpSnd_pl_vo_Req( w, 12 ) ;
		CpSnd_pl_vo_Req( w, 40 ) ;
	}
}

static void pl23_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir_x( w ) ;
	if( w->cg_type == 1 ) w->routine_3 ++ ;
}

static void pl23_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 2 :
		CpSnd_pl_vo_Req( w, 25 ) ;
	case 3 :
		CpSnd_pl_vo_Req( w, 40 ) ;
		break ;
	case 4 :
		w->routine_3 ++ ;
		CpSnd_pl_vo_Req( w, 25 ) ;
		CpSnd_pl_vo_Req( w, 42 ) ;
		break ;
	}
	w->cg_type = 0 ;
}

/*==============================================================*/
/*			The swing that knocks shots back					*/
/*==============================================================*/
static void pl23_sp3( PLAYER_WORK *w )
{
	static void ( *pl23_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp30,
		pl23_sp31,
		pl_suki_move,
	} ;

	pl23_sp3_tbl[w->routine_3]( w ) ;
}

static void pl23_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	PL23_LW( w )->f.cry_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

static void pl23_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, 42 ) ;
	}
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( PL23_LW( w )->f.cry_flag == 1 ){
			CpSnd_pl_vo_Req( w, 28 ) ;
			PL23_LW( w )->f.cry_flag = 0 ;
		}
	}
}

/* a shot met by the swing (from hit.c): it goes back, and loses its hit */
void pl23_golf_set( PLAYER_WORK *w, PLAYER_WORK *sw )
{
	w->pl_atck_flag = 1 ;
	PL23_LW( w )->f.cry_flag = 1 ;
	CpSnd_cm_vo_Req( w, 42 ) ;
	pshl23_set( w, sw ) ;
	if( sw->shot_one_hit != 0 || sw->shot_take_end != 0 ){
		sw->damage_new = -1 ;
		sw->routine_0 = 2 ;
		sw->routine_1 = 0 ;
		sw->shot_one_hit = 0 ;
		sw->shot_take_end = 0 ;
	}
}

/*==============================================================*/
/*			The spinning sticks									*/
/*==============================================================*/
static void pl23_sp4( PLAYER_WORK *w )
{
	static void ( *pl23_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp40,
		pl23_sp41,
		pl23_sp42,
	} ;

	pl23_sp4_tbl[w->routine_3]( w ) ;
}

static void pl23_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 16 ;
	w->timer1 = 60 ;
	super_add( w, 4 ) ;
	PL23_LW( w )->f.cry_flag = 0 ;
	PL23_LW( w )->f.counter_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

/* 16 frames at least, and up to 60 more while its punch is held */
static void pl23_sp41( PLAYER_WORK *w )
{
	static Uint16 sp4key_tbl[3] = { 0x100, 0x200, 0x400 } ;

	pl_char_move( w ) ;
	if( PL23_LW( w )->f.cry_flag == 0 && w->cg_type == 1 ){
		w->cg_type = 0 ;
		PL23_LW( w )->f.cry_flag = 1 ;
		CpSnd_pl_vo_Req( w, 43 ) ;
		CpSnd_pl_vo_Req( w, 6 ) ;
	}
	if( ( w->atck_lever & sp4key_tbl[w->atck_level] ) == 0 ) w->timer1 = 0 ;
	if( w->timer0 ) w->timer0 -- ;
	else if( w->timer1 ) w->timer1 -- ;
	if( ( w->timer0 | w->timer1 ) == 0 ){
		w->routine_3 ++ ;
		w->timer0 = w->timer1 = 0 ;
		CpSnd_pl_vo_Req( w, 44 ) ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
	}
}

static void pl23_sp42( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
	if( w->cg_type == 1 ){
		CpSnd_pl_vo_Req( w, 42 ) ;
		if( !PL23_LW( w )->f.counter_flag ) CpSnd_pl_vo_Req( w, 10 ) ;
		w->cg_type = 0 ;
		PL23_LW( w )->f.cry_flag = 0 ;
		PL23_LW( w )->f.counter_flag = 0 ;
	}
}

/* an attack caught by the counter super combo (from hit.c) */
void pl23_gatck_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	PL23_LW( w )->f.counter_flag = 1 ;
	w->hit_flag = -1 ;
	w->hs_timer = 12 ;
	em->hs_timer2 = 22 ;
	ef_gcancel_set( w ) ;
	CpSnd_pl_vo_Req( w, 26 ) ;
	pl_atemi_sd( w ) ;
}

/*==============================================================*/
/*			The counter super combo								*/
/*==============================================================*/
static void pl23_sp5( PLAYER_WORK *w )
{
	static void ( *pl23_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp50,
		pl23_sp51,
		pl23_sp52,
		pl23_sp53,
		pl23_sp54,
		pl23_sp55,
		pl_suki_move,
		pl23_sp57,
	} ;

	pl23_sp5_tbl[w->routine_3]( w ) ;
	pl23_se_set( w ) ;
}

static void pl23_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = w->atck_level + 3 ;
	pl23_se_init( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl23_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -40, 96 ) ;
	}
}

static void pl23_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the guard held for a count of swings */
static void pl23_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		efct23_smoke_set( w ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->hit_flag = 0 ;
			w->routine_3 = ( w->atck_level == 2 ) ? 4 : 6 ;
			pl_char_set( w, 2, w->atck_level + 31 ) ;
		}
	}
}

static void pl23_sp54( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( w->hit_flag == 1 ){
			w->routine_3 ++ ;
			em->tobi_cnt = 0 ;
			ok_catch( w ) ;
			pl_char_set( w, 2, 34 ) ;
			catch_hosei0( w ) ;
			CpSnd_pl_vo_Req( w, 25 ) ;
		}
		else w->routine_3 = 6 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->hit_flag = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl23_sp55( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		catch_out( w, 56 ) ;
	}
	else catch_hosei0( w ) ;
}

static void pl23_sp57( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		ef_phit_sup_set( w, 8, 190 ) ;
	}
}

/*==============================================================*/
/*			The super combo of blows							*/
/*==============================================================*/
static void pl23_sp6( PLAYER_WORK *w )
{
	static void ( *pl23_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp60,
		pl23_sp61,
		pl23_sp62,
		pl23_sp63,
		pl23_sp64,
		pl23_sp65,
		pl23_sp66,
	} ;
	static Sint32 spd_tbl[3] = { 0x40000, 0x60000, 0x80000 } ;	/* unused */

	pl23_sp6_tbl[w->routine_3]( w ) ;
}

static void pl23_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 35 ) ;
	pl23_se_init( w ) ;
}

static void pl23_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 1 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 12, 68 ) ;
	}
}

static void pl23_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the blows, each stepping him on */
static void pl23_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl23_se_set( w ) ;
	if( w->cg_type != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_type ;
		else w->xyz.x.w.h += w->cg_type ;
		w->cg_type = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 38 ) ;
	}
}

static void pl23_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 1 ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		w->rate_x = 0x120000 ;
		w->rate_gx = 0 ;
	}
}

static void pl23_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir_x( w ) ;
	if( w->cg_prm == 1 ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
}

static void pl23_sp66( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
	if( w->cg_type != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_type ;
		else w->xyz.x.w.h += w->cg_type ;
		w->cg_type = 0 ;
	}
	pl23_se_set( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl23_sp7( PLAYER_WORK *w )
{
	static void ( *pl23_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp70,
		pl23_sp71,
		pl_suki_move,
	} ;

	pl23_sp7_tbl[w->routine_3]( w ) ;
}

static void pl23_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->timer0 = 102 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 24 ) ;
}

/* the pose held, then its end (also the entrances') */
static void pl23_sp71( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 25 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl23_sp8( PLAYER_WORK *w )
{
	static void ( *pl23_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp80,
		pl23_sp81,
	} ;

	pl23_sp7_tbl[w->routine_3]( w ) ;
}

static void pl23_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 41 ) ;
	pl23_se_init( w ) ;
}

static void pl23_sp81( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
	pl23_se_set( w ) ;
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl23_nage( PLAYER_WORK *w )
{
	static void ( *pl23_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl23_nage0,
		pl23_nage1,
		pl23_nage2,
		pl23_nage3,
		pl23_nage4,
	} ;

	pl23_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl23_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ) pl_char_set( w, 2, 26 ) ;
	else pl_char_set( w, 2, 27 ) ;
}

static void pl23_nage1( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->vs_player ;
#endif
	int no ;

	if( w->cg_type == 1 ){
		if( !w->nage_status ){
			w->routine_3 += 2 ;
			w->yusen_flag = -1 ;
			no = 52 ;
		}
		else {
			no = 53 ;
			w->routine_3 ++ ;
		}
		catch_out( w, no ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type & 0x10 ){
			switch( w->cg_type ){
			case 16 :
				CpSnd_cm_vo_Req( w, 50 ) ;
				ef_gr_hit_set( w, -32, 0 ) ;
#ifdef CVS2_REV2
				Vib_req( em->pl_id, 3 ) ;
#endif
				break ;
			case 17 :
				CpSnd_pl_vo_Req( w, 42 ) ;
				CpSnd_pl_vo_Req( w, 8 ) ;
				break ;
			case 18 :
				CpSnd_cm_vo_Req( w, 6 ) ;
				ef_phit_set( w, -32, 16 ) ;
				catch_dm_calc( w, 82 ) ;
#ifdef CVS2_REV2
				ef_sp_gr_hit_set( w, -32, 0 ) ;
#endif
				break ;
			case 19 :
				ef_phit_set( w, -16, 64 ) ;
				break ;
			}
			w->cg_type = 0 ;
		}
	}
}

static void pl23_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl23_nage3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 43 ) ;
	}
}

static void pl23_nage4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/****************************************************************/
/*			His voices, by the frames of his moves				*/
/****************************************************************/
static void pl23_se_init( PLAYER_WORK *w )
{
	PL23_LOCAL *lw = PL23_LW( w ) ;

	lw->cg = NULL ;
}

/* a frame's voice, once as the frame comes */
static void pl23_se_set( PLAYER_WORK *w )
{
	PL23_LOCAL *lw = PL23_LW( w ) ;

	if( w->code_ptr->pl_free != 0 ){
		if( w->code_ptr != lw->cg ){
			lw->cg = w->code_ptr ;
			CpSnd_pl_vo_Req( w, w->code_ptr->pl_free ) ;
		}
	}
	else lw->cg = NULL ;
}

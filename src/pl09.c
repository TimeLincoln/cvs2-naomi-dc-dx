/* Sagat (character 09): his win poses, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl09_def.h"

static void pl09_win0( PLAYER_WORK *w ) ;
static void pl09_win1( PLAYER_WORK *w ) ;
static void pl09_win2( PLAYER_WORK *w ) ;
static void pl09_win3( PLAYER_WORK *w ) ;
static void pl09_win4( PLAYER_WORK *w ) ;
static void pl09_appear0( PLAYER_WORK *w ) ;
static void pl09_appear1( PLAYER_WORK *w ) ;
static void pl09_nml_p00( PLAYER_WORK *w ) ;
static void pl09_nml_k00( PLAYER_WORK *w ) ;
static void pl09_nml_k02( PLAYER_WORK *w ) ;
static void pl09_sit_p00( PLAYER_WORK *w ) ;
static void pl09_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc09_ck( PLAYER_WORK *w ) ;
static int cmd_canon_ck( PLAYER_WORK *w ) ;
static int cmd_raid_ck( PLAYER_WORK *w ) ;
static int cmd_geno_ck( PLAYER_WORK *w ) ;
static int cmd_gcanon_ck( PLAYER_WORK *w ) ;
static int cmd_upper_ck( PLAYER_WORK *w ) ;
static int cmd_knee_ck( PLAYER_WORK *w ) ;
static int cmd_shot_ck( PLAYER_WORK *w ) ;
static int cmd_gshot_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static Sint8 pl09_jump_sub( PLAYER_WORK *w ) ;
static void pl09_sp0( PLAYER_WORK *w ) ;
static void pl09_sp1( PLAYER_WORK *w ) ;
static void pl09_sp3( PLAYER_WORK *w ) ;
static void pl09_sp4( PLAYER_WORK *w ) ;
static void pl09_sp5( PLAYER_WORK *w ) ;
static void pl09_sp6( PLAYER_WORK *w ) ;
static void pl09_sp7( PLAYER_WORK *w ) ;
static void pl09_sp9( PLAYER_WORK *w ) ;
static void pl09_nage12( PLAYER_WORK *w ) ;
static void pl09_sp00( PLAYER_WORK *w ) ;
static void pl09_sp01( PLAYER_WORK *w ) ;
static void pl09_sp02( PLAYER_WORK *w ) ;
static void pl09_sp03( PLAYER_WORK *w ) ;
static void pl09_sp04( PLAYER_WORK *w ) ;
static void pl09_sp05( PLAYER_WORK *w ) ;
static void pl09_sp10( PLAYER_WORK *w ) ;
static void pl09_sp11( PLAYER_WORK *w ) ;
static void pl09_sp12( PLAYER_WORK *w ) ;
static void pl09_sp30( PLAYER_WORK *w ) ;
static void pl09_sp31( PLAYER_WORK *w ) ;
static void pl09_sp32( PLAYER_WORK *w ) ;
static void pl09_sp33( PLAYER_WORK *w ) ;
static void pl09_sp34( PLAYER_WORK *w ) ;
static void pl09_sp40( PLAYER_WORK *w ) ;
static void pl09_sp50( PLAYER_WORK *w ) ;
static void pl09_sp51( PLAYER_WORK *w ) ;
static void pl09_sp52( PLAYER_WORK *w ) ;
static void pl09_sp53( PLAYER_WORK *w ) ;
static void pl09_sp54( PLAYER_WORK *w ) ;
static void pl09_sp55( PLAYER_WORK *w ) ;
static void pl09_sp56( PLAYER_WORK *w ) ;
static void pl09_sp57( PLAYER_WORK *w ) ;
static void pl09_sp58( PLAYER_WORK *w ) ;
static void pl09_sp59( PLAYER_WORK *w ) ;
static void pl09_sp60( PLAYER_WORK *w ) ;
static void pl09_sp61( PLAYER_WORK *w ) ;
static void pl09_sp62( PLAYER_WORK *w ) ;
static void pl09_sp63( PLAYER_WORK *w ) ;
static void pl09_sp64( PLAYER_WORK *w ) ;
static void pl09_sp65( PLAYER_WORK *w ) ;
static void pl09_sp66( PLAYER_WORK *w ) ;
static void pl09_sp70( PLAYER_WORK *w ) ;
static void pl09_sp71( PLAYER_WORK *w ) ;
static void pl09_sp72( PLAYER_WORK *w ) ;
static void pl09_sp73( PLAYER_WORK *w ) ;
static void pl09_sp90( PLAYER_WORK *w ) ;
static void pl09_sp91( PLAYER_WORK *w ) ;
static void pl09_sp92( PLAYER_WORK *w ) ;
static void pl09_sp93( PLAYER_WORK *w ) ;
static void pl09_sp94( PLAYER_WORK *w ) ;
static void pl09_sp95( PLAYER_WORK *w ) ;
static void pl09_nage00( PLAYER_WORK *w ) ;
static void pl09_nage01( PLAYER_WORK *w ) ;
static void pl09_nage10( PLAYER_WORK *w ) ;
static void pl09_nage11( PLAYER_WORK *w ) ;
static void pl09_nage13( PLAYER_WORK *w ) ;

/* the fight starts */
#define FIGHT_SET( w )	( ( w )->routine_0 = PL_FIGHT, ( w )->routine_1 = 0, ( w )->routine_2 = 0, \
	( w )->routine_3 = 0, ( w )->pl_appear_end = 0, pl_char_set( w, 0, 0 ) )

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl09_init( PLAYER_WORK *w )
{
	efct09_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl09_win( PLAYER_WORK *w )
{
	static void ( *pl09_win_tbl[] )( PLAYER_WORK *w ) = {
		pl09_win0,
		pl09_win1,
		pl09_win2,
		pl09_win3,
		pl09_win4,
	} ;

	pl09_win_tbl[w->routine_3]( w ) ;
}

static void pl09_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl09_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl09_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

/* his voice, and how long the pose waits after it */
static void pl09_win3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->cg_type == 1 ) w->timer = pl_speech( w, 2 ) ;
		else {
			w->timer = pl_speech( w, 1 ) ;
			w->timer += 20 ;
		}
	}
}

static void pl09_win4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer == 0 ) score_wait_set( w ) ;
	else w->timer -- ;
}

/****************************************************************/
/*			The entrance: against Ryu, and two others, his own	*/
/****************************************************************/
void pl09_appear( PLAYER_WORK *w )
{
	static void ( *pl09_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl09_appear0,
		pl09_appear1,
	} ;

	pl09_appear_tbl[w->routine_3]( w ) ;
}

static void pl09_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	switch( em->pl_type ){
	case PL_RYU :
		pl_char_set( w, 0, 81 ) ;
		break ;
	case PL_KING :
	case PL_JOE :
		pl_char_set( w, 0, 80 ) ;
		break ;
	default :
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		pl_char_set( w, 0, 36 ) ;
		break ;
	}
}

static void pl09_appear1( PLAYER_WORK *w )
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
void pl09_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl09_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl09_nml_k00,
		pl_atck_move,
		pl09_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sit_k00,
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
static void pl09_nml_p00( PLAYER_WORK *w )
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

/* the kicks, near and far */
static void pl09_nml_k00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* a kick that goes on to a second while its button is held */
static void pl09_nml_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		if( !w->pl_enemy_flag && ( w->pl_sp_buff.on & KEY_MK ) ) w->dir = 1 ;
	}
	else {
		w->routine_3 = 1 ;
		if( w->dir ) pl_char_set( w, 3, 30 ) ;
	}
}

/* the crouching punches */
static void pl09_sit_p00( PLAYER_WORK *w )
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
static void pl09_sit_k00( PLAYER_WORK *w )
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
void pl09_jatck_set( PLAYER_WORK *w )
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
void pl09_special_ck( PLAYER_WORK *w )
{
	if( cmd_canon_ck( w ) ) return ;
	if( cmd_geno_ck( w ) ) return ;
	if( cmd_gcanon_ck( w ) ) return ;
	if( cmd_raid_ck( w ) ) return ;
	if( cmd_upper_ck( w ) ) return ;
	if( cmd_knee_ck( w ) ) return ;
	if( cmd_shot_ck( w ) ) return ;
	if( cmd_gshot_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc09_ck( w ) ) return ;
}

int cmd_gc09_ck( PLAYER_WORK *w )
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

/* the Tiger Cannon */
static int cmd_canon_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Raid */
static int cmd_raid_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_214214k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Genocide */
static int cmd_geno_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Cannon low */
static int cmd_gcanon_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_214214p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Uppercut */
static int cmd_upper_ck( PLAYER_WORK *w )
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

/* the Tiger Knee */
static int cmd_knee_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Shot */
static int cmd_shot_ck( PLAYER_WORK *w )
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

/* the Ground Tiger Shot */
static int cmd_gshot_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_236k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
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
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em09_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 3 :
		if( w->jump_flag == 0 ) return 1 ;
		break ;
	case 1 :
	case 2 :
		if( w->jump_flag == 0 && !w->pl_shl_cnt ) return 1 ;
		else break ;
	case 8 :
	case 7 :
		if( w->jump_flag == 0 && !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	case 5 :
	case 6 :
		if( w->jump_flag == 0 ) return em_super_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl09_special( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp0,
		pl09_sp1,
		pl09_sp1,
		pl09_sp3,
		pl09_sp4,
		pl09_sp5,
		pl09_sp6,
		pl09_sp7,
		pl09_sp7,
		pl09_sp9,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void em09_special( PLAYER_WORK *w )
{
	pl09_special( w ) ;
}

/* moved by its speeds; whether it has landed */
static Sint8 pl09_jump_sub( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*			Tiger Uppercut										*/
/*==============================================================*/
static void pl09_sp0( PLAYER_WORK *w )
{
	static void ( *pl09_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp00,
		pl09_sp01,
		pl09_sp02,
		pl09_sp03,
		pl09_sp04,
		pl09_sp05,
	} ;

	pl09_sp0_tbl[w->routine_3]( w ) ;
}

static void pl09_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x60000 ;
		break ;
	case 1 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x78000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

/* a step forward into it */
static void pl09_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->chr_dir ) w->xyz.x.w.h += 10 ;
		else w->xyz.x.w.h -= 10 ;
	}
}

static void pl09_sp02( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* up till x's speed turns, then straight */
static void pl09_sp03( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
	else {
		if( w->rate_y < 0 ) w->rate_gy = -0x6000 ;
		pl_rate_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_sp04( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = -0x6000 ;
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	else pl_char_move( w ) ;
}

/* the end of a move landing crouched */
static void pl09_sp05( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tiger Shot, and Ground Tiger Shot					*/
/*==============================================================*/
static void pl09_sp1( PLAYER_WORK *w )
{
	static void ( *pl09_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp10,
		pl09_sp11,
		pl09_sp12,
	} ;

	if( w->pl_sp_kind == 1 ) w->pl_stand_flag = 0 ;
	else w->pl_stand_flag = 1 ;
	pl09_sp1_tbl[w->routine_3]( w ) ;
}

static void pl09_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_sp_kind == 2 ){
		super_add( w, 4 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
	else {
		w->sit_grd_req = 1 ;
		super_add( w, 4 ) ;
		pl_char_set( w, 2, w->atck_level + 6 ) ;
	}
}

static void pl09_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) pshl09_set( w, 0 ) ;
		else pshl09_set( w, 1 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/* the Ground Tiger Shot's ends crouched */
static void pl09_sp12( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->pl_sp_kind == 1 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tiger Knee											*/
/*==============================================================*/
static void pl09_sp3( PLAYER_WORK *w )
{
	static void ( *pl09_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp30,
		pl09_sp31,
		pl09_sp32,
		pl09_sp33,
		pl09_sp34,
	} ;

	pl09_sp3_tbl[w->routine_3]( w ) ;
}

static void pl09_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x90000 ;
		w->rate_y = 0xb0000 ;
		break ;
	case 1 :
		w->rate_x = 0x88000 ;
		w->rate_y = 0xc0000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0xd0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1a000 ;
	if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl09_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		if( w->chr_dir ) w->xyz.x.w.h += 40 ;
		else w->xyz.x.w.h -= 40 ;
	}
}

/* at the top, a slow drift down */
static void pl09_sp32( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		if( w->chr_dir ) w->rate_x = 0x10000 ;
		else w->rate_x = -0x10000 ;
		w->rate_gx = w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_sp33( PLAYER_WORK *w )
{
	if( pl09_jump_sub( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl09_sp34( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl09_sp4( PLAYER_WORK *w )
{
	static void ( *pl09_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp40,
		pl_suki_move,
	} ;

	pl09_sp4_tbl[w->routine_3]( w ) ;
}

static void pl09_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 18 ) ;
}

/*==============================================================*/
/*			Tiger Genocide: the Tiger Knee and Tiger Uppercut	*/
/*==============================================================*/
static void pl09_sp5( PLAYER_WORK *w )
{
	static void ( *pl09_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp50,
		pl09_sp51,
		pl09_sp52,
		pl09_sp53,
		pl09_sp54,
		pl09_sp55,
		pl09_sp56,
		pl09_sp57,
		pl09_sp58,
		pl09_sp59,
	} ;

	pl09_sp5_tbl[w->routine_3]( w ) ;
}

static void pl09_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x80000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x20000 ;
	w->rate_gy = -0x3000 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 19 ) ;
}

static void pl09_sp51( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -40, 98 ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the knee */
static void pl09_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		if( w->chr_dir ) w->xyz.x.w.h += 40 ;
		else w->xyz.x.w.h -= 40 ;
	}
}

static void pl09_sp54( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gy = -0x8000 ;
		pl_char_set( w, 2, w->atck_level + 22 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl09_sp55( PLAYER_WORK *w )
{
	if( pl09_jump_sub( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
	else if( w->cg_type == 4 ) pl_char_move( w ) ;
}

/* the uppercut, by the kick's strength; the fourth row the heavy's second */
static void pl09_sp56( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[4][4] = {
		{ 0x70000, 0x70000, -0x8000, -0x6000 },
		{ 0xc0000, 0x90000, -0x8000, -0x6000 },
		{ 0x50000, 0x50000, -0x8000, -0x8000 },
		{ 0xc0000, 0x90000, -0x8000, -0x6000 },
	} ;

	if( w->cg_type == 6 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		w->rate_gx = spd_tbl[w->atck_level][2] ;
		w->rate_gy = spd_tbl[w->atck_level][3] ;
	}
	pl_char_move( w ) ;
}

static void pl09_sp57( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else pl_rate_dir( w ) ;
	pl_char_move( w ) ;
}

/* the heavy's goes up a second time */
static void pl09_sp58( PLAYER_WORK *w )
{
	if( pl09_jump_sub( w ) ){
		if( w->atck_level == 2 ){
			w->routine_3 = 6 ;
			w->atck_level = 3 ;
			pl_char_set( w, 2, 28 ) ;
		}
		else {
			w->routine_3 ++ ;
			if( w->atck_level == 3 ) w->atck_level = 2 ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 2, w->atck_level + 29 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl09_sp59( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tiger Raid: a run in, and a string of kicks			*/
/*==============================================================*/
static void pl09_sp6( PLAYER_WORK *w )
{
	static void ( *pl09_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp60,
		pl09_sp61,
		pl09_sp62,
		pl09_sp63,
		pl09_sp64,
		pl09_sp65,
		pl09_sp66,
	} ;

	pl09_sp6_tbl[w->routine_3]( w ) ;
}

static void pl09_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	w->rate_x = 0x20000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 0 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 32 ) ;
}

static void pl09_sp61( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -40, 97 ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl09_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_smoke_attack_set( w, 16 ) ;
		if( w->chr_dir ) w->rate_x = 0xa0000 ;
		else w->rate_x = -0xa0000 ;
	}
	else pl_rate_add_x( w ) ;
}

static void pl09_sp64( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->cg_type == 22 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl09_sp65( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 35 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl09_sp66( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tiger Cannon, high and low							*/
/*==============================================================*/
static void pl09_sp7( PLAYER_WORK *w )
{
	static void ( *pl09_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp70,
		pl09_sp71,
		pl09_sp72,
		pl09_sp73,
	} ;

	pl09_sp7_tbl[w->routine_3]( w ) ;
}

static void pl09_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	combo_calc( w ) ;
	if( w->pl_sp_kind == 8 ) pl_char_set( w, 2, 39 ) ;
	else pl_char_set( w, 2, 38 ) ;
}

static void pl09_sp71( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->pl_sp_kind == 8 ) pl_spcom_ef( w, 40, 52 ) ;
		else pl_spcom_ef( w, 24, 72 ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
	}
}

static void pl09_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->pl_sp_kind == 8 ) pshl09_set( w, w->atck_level + 5 ) ;
		else pshl09_set( w, w->atck_level + 2 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX move: an uppercut							*/
/*==============================================================*/
static void pl09_sp9( PLAYER_WORK *w )
{
	static void ( *pl09_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl09_sp90,
		pl09_sp91,
		pl09_sp92,
		pl09_sp93,
		pl09_sp94,
		pl09_sp95,
	} ;

	pl09_sp9_tbl[w->routine_3]( w ) ;
}

static void pl09_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x60000 ;
	w->rate_y = 0x78000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 43 ) ;
}

static void pl09_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->chr_dir ) w->xyz.x.w.h += 10 ;
		else w->xyz.x.w.h -= 10 ;
	}
}

static void pl09_sp92( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_sp93( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
	else {
		if( w->rate_y < 0 ) w->rate_gy = -0x6000 ;
		pl_rate_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_sp94( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = -0x6000 ;
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl09_sp95( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: one thrown, and a hold he knees			*/
/****************************************************************/
void pl09_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl09_nage00,
		pl09_nage01,
		pl_suki_move,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl09_nage10,
		pl09_nage11,
		pl09_nage12,
		pl09_nage13,
		pl_suki_move,
	} ;

	if( w->nage_status ) h_tbl[w->routine_3]( w ) ;
	else t_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the computer's are the same */
void pl09_cpu_catch( PLAYER_WORK *w )
{
	pl09_nage( w ) ;
}

static void pl09_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 40 ) ;
}

static void pl09_nage01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		catch_out( w, 135 ) ;
	}
}

static void pl09_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 100 ;
	PL09_LW( w )->hit1_flag = 0 ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl09_nage11( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		PL09_LW( w )->escape_flag = 0 ;
		pl09_nage12( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the knees, sped by the buttons, till he lets go or the one held breaks out */
static void pl09_nage12( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	int no ;

	if( PL09_LW( w )->hit1_flag ) no = 133 ;
	else {
		no = 132 ;
		PL09_LW( w )->hit1_flag ++ ;
	}
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		if( em->damage_new <= 0 || PL09_LW( w )->escape_flag ){
			w->routine_3 ++ ;
			w->cg_type = 0 ;
			pl_char_set( w, 2, 42 ) ;
		}
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		catch_dm_calc3( w, no ) ;
		ef_phit_set( w, -80, 80 ) ;
	}
	pl_furi_check( w ) ;
	if( pl_nige_check( w, em ) == 1 ) PL09_LW( w )->escape_flag = 1 ;
}

static void pl09_nage13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 131 ) ;
		ef_phit_set( w, -80, 80 ) ;
	}
}

/* The fighters' shared actions: the throws' checks and holds, the gauge's checks, the special moves
   and super combos started, the attacks, the landings and the moves by speed. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl_nml.h"
#include "pl_sub.h"

extern Sint16 vital_total[2] ;

/* the state of the one thrown when it was grabbed, for the score */
static HIT_ST keep_pw ;

static int jp_catch_ck0( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int catch_ck_0( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int catch_ck_1( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int nage_range_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box ) ;
static int jp_nage_range_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box ) ;
static void pl_sp_ok( PLAYER_WORK *w, int ground ) ;
static int pl_sp_ok_ck_1( PLAYER_WORK *w, int ground ) ;
static int pl_sp_ok_ck_2( PLAYER_WORK *w, int no, int super ) ;
static int pl_oricom_ok_ck( PLAYER_WORK *w, int no, int sa ) ;
static int pl_max_start_ok_ck( PLAYER_WORK *w, int no, int sa ) ;
static void combo_last_ck( PLAYER_WORK *w, Uint8 level ) ;
static void rate_dash0( PLAYER_WORK *w ) ;
static void rate_dash1( PLAYER_WORK *w ) ;
static void rate_dash2( PLAYER_WORK *w ) ;
static void rate_dash3( PLAYER_WORK *w ) ;
static void rate_run0( PLAYER_WORK *w ) ;
static void rate_run1( PLAYER_WORK *w ) ;
static void rate_run2( PLAYER_WORK *w ) ;
static void auto_atck_ck( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd ) ;

/****************************************************************/
/*			The throws: the opponent grabbed if it can be		*/
/****************************************************************/
int jp_catch_check( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->jump_flag == 0 ) return 0 ;
	return jp_catch_ck0( w, em, no ) ;
}

/*==============================================================*/
int jp_catch_check2( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_stand_flag ) return 0 ;
	return jp_catch_ck0( w, em, no ) ;
}

/*==============================================================*/
int jp_catch_check3( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->jump_flag ) return 0 ;
	return jp_catch_ck0( w, em, no ) ;
}

/*==============================================================*/
int jp_catch_check4( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	return jp_catch_ck0( w, em, no ) ;
}

/*==============================================================*/
static int jp_catch_ck0( PLAYER_WORK *w, PLAYER_WORK *em, int no )
{
	if( em->no_catch_cnt || em->muteki_timer || em->muteki_flag || em->ori_muteki_timer || em->catch_flag || Sys->game_demo_flag ) return 0 ;
	if( em->routine_0 == 1 ){
		int act = em->routine_1 ;

		if( act == 0 || act == 2 ) return catch_ck_1( w, em, no ) ;
	}
	if( em->grd_disable ) return catch_ck_1( w, em, no ) ;
	if( em->routine_1 != 1 || ( em->dam_r_no != 6 && ( !w->oricom_flag || em->dam_type == -1 ) ) ) return 0 ;
	return catch_ck_1( w, em, no ) ;
}

/*==============================================================*/
int catch_check( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->no_catch_cnt || em->muteki_timer || em->muteki_flag || em->ori_muteki_timer || em->catch_flag || em->jump_flag || Sys->game_demo_flag ) return 0 ;
	if( em->routine_0 == 1 ){
		int act = em->routine_1 ;

		if( act == 0 || act == 2 ) return catch_ck_0( w, em, no ) ;
	}
	if( em->grd_disable ) return catch_ck_0( w, em, no ) ;
	if( em->routine_1 != 1 || ( em->dam_r_no != 6 && ( !w->oricom_flag || em->dam_type == -1 ) ) ) return 0 ;
	return catch_ck_0( w, em, no ) ;
}

/*==============================================================*/
int dm_catch_check( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->code_ptr->guard ) return 0 ;
	if( !em->pat_tbl_ptr->catch || em->pl_piyo_flag ) return 0 ;
	if( em->no_catch_cnt || em->muteki_timer || em->muteki_flag || em->ori_muteki_timer || em->catch_flag || em->jump_flag || Sys->game_demo_flag ) return 0 ;
	return catch_ck_0( w, em, no ) ;
}

/*==============================================================*/
int dm_catch_check1( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->code_ptr->guard ) return 0 ;
	if( !em->pat_tbl_ptr->catch || em->pl_piyo_flag ) return 0 ;
	if( em->no_catch_cnt || em->muteki_timer || em->muteki_flag || em->ori_muteki_timer || em->catch_flag || Sys->game_demo_flag ) return 0 ;
	return catch_ck_1( w, em, no ) ;
}

/*==============================================================*/
/*	the throw's box against the opponent's grab box (its body	*/
/*	box 4): across, and for one in the air up and down too		*/
/*==============================================================*/
static int catch_ck_0( register PLAYER_WORK *w, register PLAYER_WORK *em, int no )
{
	Uint8 n = em->pat_tbl_ptr->catch ;
	HIT_BOX *pb = &em->oshi_tbl_ptr[n] ;
	FRAME_BOX *box = em->pat_tbl_ptr ;	/* not used */

	if( n == 0 ) return 0 ;
	if( nage_range_ck( w, em, no, pb ) == 0 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
static int catch_ck_1( register PLAYER_WORK *w, register PLAYER_WORK *em, int no )
{
	Uint8 n = em->pat_tbl_ptr->catch ;
	HIT_BOX *pb = &em->oshi_tbl_ptr[n] ;
	FRAME_BOX *box = em->pat_tbl_ptr ;	/* not used */

	if( n == 0 ) return 0 ;
	if( jp_nage_range_ck( w, em, no, pb ) == 0 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
static int nage_range_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box )
{
	HIT_DATA *hd = &w->atck_tbl_ptr[no] ;
	Sint16 x1 = hd->box.atari_dx, x2 = box->atari_dx ;
	Uint16 size ;

	if( w->chr_dir ) x1 = -x1 ;
	if( em->chr_dir ) x2 = -x2 ;
	x1 = x1 + w->xyz.x.w.h ;
	x2 += em->xyz.x.w.h ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.atari_lx + box->atari_lx ;
	if( size >= ( Uint16 )x2 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
static int jp_nage_range_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box )
{
	HIT_DATA *hd = &w->atck_tbl_ptr[no] ;
	Sint16 x1 = hd->box.atari_dx, x2 = box->atari_dx ;
	Uint16 size ;

	if( w->chr_dir ) x1 = -x1 ;
	if( em->chr_dir ) x2 = -x2 ;
	x1 = x1 + w->xyz.x.w.h ;
	x2 += em->xyz.x.w.h ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.atari_lx + box->atari_lx ;
	if( size < ( Uint16 )x2 ) return 0 ;
	x1 = hd->box.atari_dy ;
	x2 = box->atari_dy ;
	x1 += w->xyz.y.w.h ;
	x2 += em->xyz.y.w.h ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.atari_ly + box->atari_ly ;
	if( size < ( Uint16 )x2 ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The opponent grabbed and held						*/
/****************************************************************/
void ok_catch( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	int act ;

	em->guard_buff = 0 ;
	act = em->routine_1 ;
	if( act != 1 && act != 3 ){
		keep_pw.routine_1 = em->routine_1 ;
		keep_pw.routine_2 = em->routine_2 ;
		keep_pw.routine_3 = em->routine_3 ;
		keep_pw.atck_level = em->atck_level ;
		keep_pw.atck_hit = em->code_ptr->atck_no ;
		keep_pw.guard_buff = em->guard_buff ;
	} else if( em->pl_id == 0 ) keep_pw = hit_st0 ;
	else keep_pw = hit_st1 ;
	em->hit_pl_buff = w ;
	if( em->dm_dm_cnt == 0 ) vital_total[em->pl_id] = 0 ;
	em->pl_piyo_flag = 0 ;
	em->counter_flag = 0 ;
	pl_dm_to_clr( em ) ;
	em->routine_0 = 1 ;
	em->routine_1 = 3 ;
	em->routine_2 = 0 ;
	em->routine_3 = 0 ;
	em->hs_timer = 0 ;
	w->hs_timer = 0 ;
	em->hs_timer2 = 0 ;
	w->hs_timer2 = 0 ;
	em->catch_flag = -1 ;
	w->catch_flag = 1 ;
	em->down_flag = 1 ;
	em->pl_damage_flag = 1 ;
	em->pl_stand_flag = 0 ;
	em->pl_atck_flag = 0 ;
	w->pl_atck_flag = 0 ;
	em->pl_guard_req = 0 ;
	w->pl_guard_req = 0 ;
}

/*==============================================================*/
/*	The throw takes: the opponent held, its damage, the combo	*/
/*	and its cry													*/
/*==============================================================*/
void catch_out( PLAYER_WORK *w, int atck_hit )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr = &w->atck_tbl_ptr[atck_hit] ;

	w->catch_prio_keep = 1 ;
	em->guard_buff = 0 ;
	em->routine_1 = em->routine_0 = 1 ;
	em->routine_3 = em->routine_2 = 0 ;
	em->ukemi_disable = 0 ;
	em->down_esc_disable = atck_ptr->down_esc ;
	if( atck_ptr->quake_kind >= 0 ) cam_shake_set( atck_ptr->quake_kind ) ;
	if( atck_ptr->sound_No != -1 ) pl_hit_tbl_sd( em, atck_ptr->sound_No ) ;
	em->hit_pl_buff = w ;
	em->hit_adrs_buff = atck_ptr ;
	em->damage_vec = atck_ptr->atck_vec ;
	em->damage_back = atck_ptr->hit_back ;
	em->dam_type = atck_ptr->dmg_kind ;
	em->down_timer = atck_ptr->down_timer ;
	em->chr_dir &= ~2 ;
	em->catch_ang = 0 ;
	em->disp_ang = 0 ;
	em->catch_dm_flag = 1 ;
	em->down_flag = 1 ;
	if( Sys->first_attack == 0 ){
		Sys->first_attack = em->master_id + 1 ;
		if( w->pl_enemy_flag ) em->first_atck_cnt ++ ;
	}
	if( atck_ptr->atck_pow & 0x7f ) dm_cnt_calc( w, em ) ;
	shock_set( w, em ) ;
	damage_point_set( em ) ;
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		if( em->dam_type == 33 ) em->dam_type = 34 ;
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		if( em->pl_dead_vc == 0 ) pl_die1_sd( em ) ;
	} else if( em->pl_dead_vc == 0 ){
		pl_all_stop( em ) ;
		CpSnd_pl_vo_Req( em, ( Rnd() & 1 ) + 2 ) ;
	}
	if( atck_ptr->waz_kind == WAZA_SUPER ){
		em->ukemi_disable = 1 ;
		em->down_esc_disable = 1 ;
	}
	if( atck_ptr->waz_kind == WAZA_NORMAL ){
		em->muteki_flag = 1 ;
		em->catch_out_flag = 1 ;
	}
	if( atck_ptr->atck_pow & 0x7f ){
		gp_at_checker( w, em, &keep_pw ) ;
		em->pl_damage_flag = 0 ;
		if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NODEATH ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
	}
	w->catch_flag = 0 ;
	em->catch_flag = 0 ;
	em->disp_ang = 0 ;
}

/*==============================================================*/
/*	The throw's last hit: the opponent let go and knocked down	*/
/*==============================================================*/
void catch_out2( PLAYER_WORK *w, int atck_hit )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr = &w->atck_tbl_ptr[atck_hit] ;

	w->catch_prio_keep = 1 ;
	em->guard_buff = 0 ;
	em->dam_type = 0 ;
	em->routine_0 = 1 ;
	em->routine_1 = 1 ;
	em->routine_2 = 1 ;
	em->routine_3 = 1 ;
	em->ukemi_disable = 0 ;
	em->down_esc_disable = atck_ptr->down_esc ;
	if( atck_ptr->quake_kind >= 0 ) cam_shake_set( atck_ptr->quake_kind ) ;
	if( atck_ptr->sound_No != -1 ) pl_hit_tbl_sd( em, atck_ptr->sound_No ) ;
	em->hit_pl_buff = w ;
	em->hit_adrs_buff = atck_ptr ;
	em->dam_r_no = 7 ;
	em->dam_type = 32 ;
	em->catch_dm_flag = 1 ;
	em->timer0 = 40 ;
	em->down_timer = atck_ptr->down_timer ;
	em->jump_flag = 0 ;
	em->down_flag = 1 ;
	if( Sys->first_attack == 0 ){
		Sys->first_attack = em->master_id + 1 ;
		if( w->pl_enemy_flag ) em->first_atck_cnt ++ ;
	}
	if( atck_ptr->atck_pow & 0x7f ) dm_cnt_calc( w, em ) ;
	damage_point_set( em ) ;
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		pl_die1_sd( em ) ;
	}
	if( atck_ptr->waz_kind == WAZA_SUPER ){
		em->ukemi_disable = 1 ;
		em->down_esc_disable = 1 ;
	}
	if( atck_ptr->atck_pow & 0x7f ){
		gp_at_checker( w, em, &keep_pw ) ;
		em->pl_damage_flag = 0 ;
		if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NODEATH ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
	}
	w->catch_flag = 0 ;
	em->catch_flag = 0 ;
	em->shock = w->chr_dir ;
	em->disp_ang = 0 ;
	pl_char_set( em, 1, 27 ) ;
}

/*==============================================================*/
/*	A throw's hit on the one held; 1 once it is beaten or the	*/
/*	round is over												*/
/*==============================================================*/
int catch_dm_calc( PLAYER_WORK *w, int atck_hit )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr = &w->atck_tbl_ptr[atck_hit] ;

	em->guard_buff = 0 ;
	if( atck_ptr->quake_kind >= 0 ) cam_shake_set( atck_ptr->quake_kind ) ;
	em->dam_type = atck_ptr->dmg_kind ;
	if( atck_ptr->sound_No != -1 ) pl_hit_tbl_sd( em, atck_ptr->sound_No ) ;
	em->hit_pl_buff = w ;
	em->hit_adrs_buff = atck_ptr ;
	if( atck_ptr->atck_pow & 0x7f ) dm_cnt_calc( w, em ) ;
	damage_point_set( em ) ;
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		pl_die1_sd( em ) ;
	}
	if( atck_ptr->atck_pow & 0x7f ){
		gp_at_checker( w, em, &keep_pw ) ;
		em->pl_damage_flag = 0 ;
		if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NODEATH ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
	}
	if( em->damage_new < 0 ) return 1 ;
	else if( Sys->time_over_flag || Sys->game_demo_flag || Sys->here_busy_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	The same, with no combo, gauge or score						*/
/*==============================================================*/
int catch_dm_calc2( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *hd = &w->atck_tbl_ptr[no] ;

	em->guard_buff = 0 ;
	if( hd->quake_kind >= 0 ) cam_shake_set( hd->quake_kind ) ;
	em->dam_type = hd->dmg_kind ;
	if( hd->sound_No != -1 ) pl_hit_tbl_sd( em, hd->sound_No ) ;
	em->hit_pl_buff = w ;
	em->hit_adrs_buff = hd ;
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		pl_die1_sd( em ) ;
	}
	if( hd->atck_pow & 0x7f ){
		em->pl_damage_flag = 0 ;
		if( hd->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( hd->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( hd->waz_kind == WAZA_NODEATH ) Vib_req( em->pl_id, 4 ) ;
		if( hd->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
	}
	if( em->damage_new < 0 ) return 1 ;
	else if( Sys->time_over_flag || Sys->game_demo_flag || Sys->here_busy_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	The same with no gauge, for a hold							*/
/*==============================================================*/
int catch_dm_calc3( PLAYER_WORK *w, int atck_hit )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr = &w->atck_tbl_ptr[atck_hit] ;

	em->guard_buff = 0 ;
	if( atck_ptr->quake_kind >= 0 ) cam_shake_set( atck_ptr->quake_kind ) ;
	em->dam_type = atck_ptr->dmg_kind ;
	if( atck_ptr->sound_No != -1 ) pl_hit_tbl_sd( em, atck_ptr->sound_No ) ;
	em->hit_pl_buff = w ;
	em->hit_adrs_buff = atck_ptr ;
	if( atck_ptr->atck_pow & 0x7f ) dm_cnt_calc( w, em ) ;
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		pl_die1_sd( em ) ;
	}
	if( atck_ptr->atck_pow & 0x7f ){
		gp_at_checker( w, em, &keep_pw ) ;
		em->pl_damage_flag = 0 ;
		if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NODEATH ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
	}
	if( em->damage_new < 0 ) return 1 ;
	else if( Sys->time_over_flag || Sys->game_demo_flag || Sys->here_busy_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	A hold sped up by the stick and buttons						*/
/*==============================================================*/
void pl_furi_check( PLAYER_WORK *w )
{
	if( w->pl_sw_buff.trg ){
		if( w->pl_sw_buff.trg & KEY_LEVER ) pl_char_move( w ) ;
		if( w->pl_sw_buff.trg & KEY_BUTTON ) pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*	The one held, em, works its way out: the player by the		*/
/*	stick and buttons, the computer by chance; 1 once it is out	*/
/*==============================================================*/
int pl_nige_check( PLAYER_WORK *w, PLAYER_WORK *em )
{
	if( Sys->time_over_flag == 0 ){
		if( em->damage_new < 0 ) return 0 ;
		if( !em->pl_enemy_flag ){
			if( em->pl_sw_buff.trg != 0 ){
				em->pl_yure_timer = 2 ;
				if( em->pl_sw_buff.trg & KEY_LEVER ) w->timer -= 3 ;
				if( em->pl_sw_buff.trg & KEY_BUTTON ) w->timer -= 1 ;
			}
		} else if( ( Rnd() & 0x7f ) < em->pl_nando ){
			em->pl_yure_timer = 2 ;
			if( ( Rnd() & 0x7f ) < em->pl_nando ) w->timer -= 3 ;
			if( ( Rnd() & 0x3f ) < em->pl_nando ) w->timer -= 1 ;
		}
		w->timer -= 1 ;
		if( w->timer >= 0 ) return 0 ;
	}
	w->timer = 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The one thrown held where the thrower's frame puts it		*/
/*==============================================================*/
void catch_hosei0( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	PL_DATA_HEAD *hd ;
	Sint32 *tbl ;
	CATCH_POS *catch_ptr ;
	Sint16 d0, d1 ;

	hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	em = w->vs_player ;
	tbl = ( Sint32 * )( hd->catch_pos_tbl + w->table_bin->bin_hit ) ;
	catch_ptr = ( CATCH_POS * )( tbl[em->pl_type] + w->table_bin->bin_hit ) ;
	catch_ptr += w->code_ptr->catch_no ;
	d0 = catch_ptr->x ;
	d1 = catch_ptr->y ;
	if( w->catch_flag == 0 ) return ;
	if( w->chr_dir != 0 ) d0 = -d0 ;
	em->xyz.x.w.h = d0 + w->xyz.x.w.h ;
	em->xyz.y.w.h = d1 + w->xyz.y.w.h ;
	em->chr_dir = w->chr_dir ^ catch_ptr->rl_flag ;
	em->catch_ang = catch_ptr->angle << 8 ;
	em->disp_ang = em->catch_ang & 0x8000 ;
	if( catch_ptr->front_flag == 0 ) em->pl_catch_prio = 0 ;
	else em->pl_catch_prio = 1 ;
	catch_char_set( em, catch_ptr->no ) ;
}

/*==============================================================*/
/*	The thrower placed by the one it holds, the other way round	*/
/*==============================================================*/
void catch_hosei1( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	PL_DATA_HEAD *hd ;
	Sint32 *tbl ;
	CATCH_POS *catch_ptr ;
	Sint16 d0, d1 ;

	hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	em = w->vs_player ;
	tbl = ( Sint32 * )( hd->catch_pos_tbl + w->table_bin->bin_hit ) ;
	catch_ptr = ( CATCH_POS * )( tbl[em->pl_type] + w->table_bin->bin_hit ) ;
	catch_ptr += w->code_ptr->catch_no ;
	d0 = -catch_ptr->x ;
	d1 = -catch_ptr->y ;
	if( w->catch_flag == 0 ) return ;
	if( w->chr_dir != 0 ) d0 = -d0 ;
	w->xyz.x.w.h = d0 + em->xyz.x.w.h ;
	w->xyz.y.w.h = d1 + em->xyz.y.w.h ;
	em->chr_dir = w->chr_dir ^ catch_ptr->rl_flag ;
	em->catch_ang = catch_ptr->angle << 8 ;
	em->disp_ang = em->catch_ang & 0x8000 ;
	if( catch_ptr->front_flag == 0 ) em->pl_catch_prio = 0 ;
	else em->pl_catch_prio = 1 ;
	catch_char_set( em, catch_ptr->no ) ;
}

/****************************************************************/
/*			The super combo gauge: enough for the groove's		*/
/****************************************************************/
int super3_ck( PLAYER_WORK *w )
{
	switch( w->gauge_type ){
	case 0 :
		if( w->sp_gauge == 168 ) return 1 ;
		else
			break ;
	case 1 :
		break ;
	case 2 :
		if( w->sp_gauge == 192 ) return 1 ;
		break ;
	case 3 :
		if( w->damage_new <= w->pinch_vital && w->power_up_flag ) return 1 ;
		else
			break ;
	case 4 :
		if( w->sp_gauge >= 72 && w->power_up_flag ) return 1 ;
		else
			break ;
	case 5 :
		if( w->power_up_flag ) return 1 ;
		break ;
	case -1 :
		break ;
	}
	return 0 ;
}

/*==============================================================*/
int em_super3_ck( PLAYER_WORK *w )
{
	return super3_ck( w ) ;
}

/*==============================================================*/
int super_ck( PLAYER_WORK *w )
{
	switch( w->gauge_type ){
	case 0 :
		if( w->sp_gauge >= 56 ) return 1 ;
		else break ;
	case 1 :
		if( w->sp_gauge >= 72 ) return 1 ;
		if( w->oricom_flag > 1 ) return 1 ;
		break ;
	case 2 :
		if( w->sp_gauge == 192 ) return 1 ;
		break ;
	case 3 :
		if( w->damage_new <= w->pinch_vital ) return 1 ;
		else {
			if( w->power_up_flag != 0 ) return 1 ;
			break ;
		}
	case 4 :
		if( w->sp_gauge >= 72 ) return 1 ;
		break ;
	case 5 :
		if( w->power_up_flag ) return 1 ;
		break ;
	case -1 :
		break ;
	}
	return 0 ;
}

/*==============================================================*/
/*	The gauge an EX move takes										*/
/*==============================================================*/
int gc_ck( PLAYER_WORK *w )
{
	switch( w->gauge_type ){
	case 0 :
		if( w->sp_gauge >= 56 ) return 1 ;
		break ;
	case 1 :
		if( w->sp_gauge >= 72 ) return 1 ;
		break ;
	case 2 :
		if( w->sp_gauge == 192 ) return 1 ;
		break ;
	case 3 :
		if( w->power_up_flag ) return 1 ;
		else break ;
	case 4 :
		if( w->sp_gauge >= 72 ) return 1 ;
		break ;
	case 5 :
#ifdef CVS2_REV2
		if( w->power_up_flag == 0 ){
			if( w->sp_gauge >= 36 ) return 1 ;
		} else return 1 ;	/* in its MAX */
#else
		if( w->sp_gauge >= 36 ) return 1 ;
#endif
		break ;
	case -1 :
		break ;
	}
	return 0 ;
}

/*==============================================================*/
/*	The same as super_ck, the super's level then set by it	*/
/*==============================================================*/
int em_super_ck( PLAYER_WORK *w )
{
	switch( w->gauge_type ){
	case 0 :
		if( w->sp_gauge >= 56 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 1 :
		if( w->sp_gauge >= 72 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 2 :
		if( w->sp_gauge == 192 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 3 :
		if( w->damage_new <= w->pinch_vital || w->power_up_flag != 0 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 4 :
		if( w->sp_gauge >= 72 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 5 :
		if( w->power_up_flag != 0 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case -1 :
	default :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The supers and specials: can one start now			*/
/****************************************************************/
int oricom_ok_ck( PLAYER_WORK *w )
{
	int reversal ;

	if( w->oricom_flag > 1 ) return 0 ;
	if( w->jump_flag == 0 ){
		reversal = 0 ;
		if( w->reversal_ok == 0 ){
			reversal = 1 ;
			if( pl_oricom_ok_ck( w, 1, 1 ) == 0 ) return 0 ;
		}
		return pl_sp_ok_ck_1( w, reversal ) ;
	}
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 3 && w->routine_3 == 2 ) return 0 ;
	if( w->sjump_flag == -1 ) return 0 ;
	if( pl_oricom_ok_ck( w, 1, 1 ) == 0 ) return 0 ;
	return pl_sp_ok_ck_1( w, 1 ) ;
}

/*==============================================================*/
int max_start_ok_ck( PLAYER_WORK *w )
{
	int ground ;

	if( !w->power_up_flag && w->jump_flag == 0 ){
		ground = 0 ;
		if( w->reversal_ok == 0 ){
			ground = 1 ;
			if( pl_max_start_ok_ck( w, 1, 1 ) == 0 ) return 0 ;
		}
		return pl_sp_ok_ck_1( w, ground ) ;
	}
	return 0 ;
}

/*==============================================================*/
int super_ok_ck( PLAYER_WORK *w )
{
	int reversal = 0 ;

	if( w->reversal_ok == 0 ){
		reversal = 1 ;
		if( w->jump_flag || pl_sp_ok_ck_2( w, 1, 1 ) == 0 ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, reversal ) ;
}

/*==============================================================*/
int super_ok_ck2( PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 3 && w->routine_3 == 2 ) return 0 ;
	if( w->jump_flag == 0 || w->sjump_flag == -1 || pl_sp_ok_ck_2( w, 1, 1 ) == 0 ) return 0 ;
	return pl_sp_ok_ck_1( w, 1 ) ;
}

/*==============================================================*/
int pl_sp_ok_ck( PLAYER_WORK *w )
{
	int reversal = 0 ;

	if( w->reversal_ok == 0 ){
		reversal = 1 ;
		if( w->jump_flag || pl_sp_ok_ck_2( w, 1, 0 ) == 0 ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, reversal ) ;
}

/*==============================================================*/
int pl_sp_ok_ck2( PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 3 && w->routine_3 == 2 ) return 0 ;
	if( w->jump_flag == 0 || w->sjump_flag == -1 || pl_sp_ok_ck_2( w, 1, 0 ) == 0 ) return 0 ;
	return pl_sp_ok_ck_1( w, 1 ) ;
}

/*==============================================================*/
/*	An EX move: the gauge for it, standing free on the ground	*/
/*==============================================================*/
int pl_sp_ok_ck3( PLAYER_WORK *w )
{
	if( gc_ck( w ) && w->grd_disable == 0 && w->guard_break_flag == 0 && w->routine_0 == 1 && w->routine_1 == 1
	 && w->dam_r_no == 1 && w->dam_type == -1 && w->jump_flag == 0 && Sys->time_over_flag == 0 && Sys->game_demo_flag == 0
	 && Sys->here_busy_flag == 0 && w->win_flag == 0 && w->hit_back_timer < 6 ) goto ok ;
	return 0 ;
ok :
	pl_sp_ok( w, 0 ) ;
	return 1 ;
}

/*==============================================================*/
int pl_btn_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	int reversal = 0 ;
	HIT_DATA *atck_ptr = &w->atck_tbl_ptr[w->code_ptr->atck_no] ;

	if( w->reversal_ok == 0 ){
		reversal = 1 ;
		if( w->jump_flag ) return 0 ;
#ifdef CVS2_REV2
		if( w->routine_0 != 1 || w->routine_1 != 0 ) return 0 ;
		if( w->super_cancel_flag == 1 && ( w->hit_flag != 0 || w->shl_hit_flag != 0 ) && w->catch_flag == 0 && em->catch_flag == 0
		 && w->routine_2 == 7 ) return 1 ;
#else
		if( w->super_cancel_flag == 1 && ( w->hit_flag != 0 || w->shl_hit_flag != 0 ) && w->catch_flag == 0 && em->catch_flag == 0 ){
			if( w->routine_2 != 15 && w->routine_2 != 8 ) return 1 ;
		}
#endif
		if( w->gauge_type == 0 && w->routine_2 == 8 && w->atck_level == 1 && ( w->hit_flag == 1 || w->shl_hit_flag == 2 )
		 && w->catch_flag == 0 && em->catch_flag == 0 ){
			w->sp_chain_flag = 1 ;
			return 1 ;
		}
		if( atck_ptr->cancel_ok == 1 ) return 1 ;
		if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 == 7 || w->routine_2 == 8 || w->routine_2 == 9
		 || w->routine_2 == 10 || w->routine_2 == 12 || w->routine_2 == 13 || w->routine_2 == 14 || w->routine_2 == 15
		 || w->routine_2 == 17 || w->routine_2 == 18 || w->routine_2 == 19 || w->pl_piyo_flag ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, reversal ) ;
}

/*==============================================================*/
int pl_btn_ck2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	int reversal = 0 ;
	HIT_DATA *atck_ptr = &w->atck_tbl_ptr[w->code_ptr->atck_no] ;

	if( w->reversal_ok == 0 ){
		reversal = 1 ;
#ifdef CVS2_REV2
		if( w->routine_0 != 1 || w->routine_1 != 0 ) return 0 ;
#endif
		if( w->jump_flag == 0 ) return 0 ;
		if( w->sjump_flag == -1 ) return 0 ;
#ifdef CVS2_REV2
		if( w->super_cancel_flag == 1 && ( w->hit_flag != 0 || w->shl_hit_flag != 0 ) && w->catch_flag == 0 && em->catch_flag == 0
		 && w->routine_2 == 7 ) return 1 ;
#else
		if( w->super_cancel_flag == 1 && ( w->hit_flag != 0 || w->shl_hit_flag != 0 ) && w->catch_flag == 0 && em->catch_flag == 0 ){
			if( w->routine_2 != 15 && w->routine_2 != 8 ) return 1 ;
		}
#endif
		if( w->gauge_type == 0 && w->routine_2 == 8 && w->atck_level == 1 && ( w->hit_flag == 1 || w->shl_hit_flag == 2 )
		 && w->catch_flag == 0 && em->catch_flag == 0 ){
			w->sp_chain_flag = 1 ;
			return 1 ;
		}
		if( atck_ptr->cancel_ok == 1 ) return 1 ;
		if( w->jump_flag == 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 == 7 || w->routine_2 == 8
		 || w->routine_2 == 9 || w->routine_2 == 10 || w->routine_2 == 12 || w->routine_2 == 13 || w->routine_2 == 14
		 || w->routine_2 == 15 || w->routine_2 == 17 || w->routine_2 == 18 || w->routine_2 == 19 || w->pl_piyo_flag ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, reversal ) ;
}

/*==============================================================*/
/*	A move started: what holds the fighter cleared				*/
/*==============================================================*/
static void pl_sp_ok( PLAYER_WORK *w, int ground )
{
	if( ground == 0 ){
		w->reversal_flag = 1 ;
		w->reversal_ok = 0 ;
	}
	w->pl_stand_flag = 0 ;
	w->muteki_flag = 0 ;
	w->sit_grd_req = 0 ;
}

/*==============================================================*/
/*	The last checks for a move to start, the same for all		*/
/*==============================================================*/
static int pl_sp_ok_ck_1( PLAYER_WORK *w, int ground )
{
	w->tobi_cnt = 0 ;
	w->dm_dm_cnt = 0 ;
	if( w->sjump_flag == -1 ) return 0 ;
	if( Sys->time_over_flag || Sys->game_demo_flag || Sys->here_busy_flag || w->win_flag ) return 0 ;
	pl_sp_ok( w, ground ) ;
	return 1 ;
}

/*==============================================================*/
/*	The move w is in can be cancelled into a special (sa 0) or	*/
/*	a super combo (sa 1)										*/
/*==============================================================*/
static int pl_sp_ok_ck_2( PLAYER_WORK *w, int no, int super )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr = &w->atck_tbl_ptr[w->code_ptr->atck_no] ;
	int act ;

#if defined( HOST_PORT ) && defined( TARGET_DC )
	if( snap_on( w ) ) return 0 ;	/* a snapback is not cancelled */
#endif
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->sjump_flag != -1 ) goto ok ;
	return 0 ;
ok :
	if( w->oricom_flag > 1 && w->orig_cancel_ng == 0 && special_req_ck() == 0 && w->col.a == 1.0f && w->routine_2 != 9
	 && w->catch_flag == 0 && em->catch_flag == 0 && w->routine_2 != 15 ){
		if( w->hit_flag != 0 || w->shl_hit_flag != 0 ) return 1 ;
		if( w->routine_2 == 5 ) return 1 ;
	}
	if( super && w->super_cancel_flag == 1 && ( w->hit_flag != 0 || w->shl_hit_flag != 0 ) && w->catch_flag == 0 && em->catch_flag == 0 ){
		int no = w->routine_2 ;

		if( no != 15 && no != 8 ){
#ifdef CVS2_REV2
			if( w->routine_2 == 7 ){
				w->sp_chain_flag = 2 ;
				return 1 ;
			}
#else
			if( w->routine_2 == 7 ) w->sp_chain_flag = 1 ;
			return 1 ;
#endif
		}
	}
	if( w->gauge_type == 0 && w->routine_2 == 8 && w->atck_level == 1 && ( w->hit_flag == 1 || w->shl_hit_flag == 2 )
	 && w->catch_flag == 0 && em->catch_flag == 0 ){
		w->sp_chain_flag = 1 ;
		return 1 ;
	}
	if( w->all_cancel_ok == 1 && w->hit_flag != 0 && w->catch_flag == 0 && em->catch_flag == 0 ){
		if( w->routine_2 == 5 || ( w->routine_2 == 3 && w->routine_3 == 3 ) ) return 1 ;
#ifdef CVS2_REV2
		if( w->routine_2 == 14 && w->routine_3 == 4 ) return 1 ;
#endif
	}
	if( atck_ptr->cancel_ok == 1 ) return 1 ;
	act = w->routine_2 ;
	if( act == 7 || act == 8 || act == 9 || act == 11 || act == 12 || act == 13 || act == 15 || act == 19
	 || act == 14 || act == 17 || act == 18 ) return 0 ;
	act = w->routine_2 ;
	if( act == 5 || act == 10 || ( act == 3 && w->routine_3 == 3 ) ){
		if( w->sjump_flag != -1 ){
			if( super ){
				if( w->sp_cancel_flag == 0 ) return 0 ;
			} else if( w->cancel_flag == 0 ) return 0 ;
		}
		else return 0 ;
	}
	if( w->pl_piyo_flag ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The same for a custom combo									*/
/*==============================================================*/
static int pl_oricom_ok_ck( PLAYER_WORK *w, int no, int sa )
{
	if( w->routine_0 != 1 || w->routine_1 || w->pl_piyo_flag ) return 0 ;
	if( w->routine_2 == 5 && w->esc_cancel_cnt ) return 1 ;
	if( w->routine_2 == 5 || w->routine_2 == 19 || w->routine_2 == 6 || w->routine_2 == 7 || w->routine_2 == 8
	 || w->routine_2 == 9 || w->routine_2 == 10 || w->routine_2 == 11 || w->routine_2 == 12 || w->routine_2 == 13
	 || w->routine_2 == 14 || w->routine_2 == 15 || w->routine_2 == 17 || w->routine_2 == 18
	 || ( w->routine_2 == 3 && w->routine_3 == 3 ) ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The same for the max mode									*/
/*==============================================================*/
static int pl_max_start_ok_ck( PLAYER_WORK *w, int no, int sa )
{
	if( w->routine_0 != 1 || w->routine_1 || w->pl_piyo_flag ) return 0 ;
	if( w->routine_2 == 5 && w->esc_cancel_cnt ) return 1 ;
	if( w->routine_2 == 3 || w->routine_2 == 5 || w->routine_2 == 6 || w->routine_2 == 7 || w->routine_2 == 8
	 || w->routine_2 == 9 || w->routine_2 == 10 || w->routine_2 == 11 || w->routine_2 == 12 || w->routine_2 == 13
	 || w->routine_2 == 14 || w->routine_2 == 15 || w->routine_2 == 17 || w->routine_2 == 18 || w->routine_2 == 19
	 || ( w->routine_2 == 3 && w->routine_3 == 3 ) ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The specials and supers started, their strength		*/
/*			from the buttons									*/
/****************************************************************/
void pl_sp_punch( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = cw->pl_check_cnt ;

	if( sw & KEY_HP ) w->atck_level = 2 ;
	else if( sw & KEY_MP ) w->atck_level = 1 ;
	else w->atck_level = 0 ;
	pl_com_all_clr( w ) ;
}

/*==============================================================*/
void pl_sp_kick( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = cw->pl_check_cnt ;

	if( sw & KEY_HK ) w->atck_level = 2 ;
	else if( sw & KEY_MK ) w->atck_level = 1 ;
	else w->atck_level = 0 ;
	pl_com_all_clr( w ) ;
}

/*==============================================================*/
void combo_punch( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = cw->pl_check_cnt & KEY_PUNCH ;
	Uint8 level_ck ;

	if( sw & KEY_HP ) level_ck = 2 ;
	else if( sw & KEY_MP ) level_ck = 1 ;
	else level_ck = 0 ;
	combo_last_ck( w, level_ck ) ;
	pl_com_all_clr( w ) ;
}

/*==============================================================*/
void combo_kick( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = cw->pl_check_cnt & KEY_KICK ;
	Uint8 level_ck ;

	if( sw & KEY_HK ) level_ck = 2 ;
	else if( sw & KEY_MK ) level_ck = 1 ;
	else level_ck = 0 ;
	combo_last_ck( w, level_ck ) ;
	pl_com_all_clr( w ) ;
}

/*==============================================================*/
/*	A super's level: the one asked for, as the groove allows	*/
/*==============================================================*/
static void combo_last_ck( PLAYER_WORK *w, Uint8 level )
{
	switch( w->gauge_type ){
	case 0 :
		if( level == 2 && w->sp_gauge < 168 ) level = 1 ;
		if( level == 1 && w->sp_gauge < 112 ) level = 0 ;
		break ;
	case 1 :
		level = 0 ;
		break ;
	case 2 :
		level = 2 ;
		break ;
	case 3 :
		level = 0 ;
		if( w->damage_new <= w->pinch_vital && w->power_up_flag != 0 ) level = 2 ;
		break ;
	case 4 :
		level = 0 ;
		if( w->power_up_flag ) level = 2 ;
		break ;
	case 5 :
		level = 2 ;
		break ;
	case -1 :
		break ;
	}
	w->atck_level = level ;
}

/****************************************************************/
/*			A super combo's stop: the gauge it takes			*/
/****************************************************************/
void combo_calc( PLAYER_WORK *w )
{
	Sint16 add ;

	w->muteki_timer = 2 ;
#ifdef TARGET_DC
	if( Sys->super_type[w->pl_id] == 3 ) return ;
#endif
	switch( w->gauge_type ){
	case 0 :
		add = -( ( w->atck_level + 1 ) * 56 ) ;
		super_calc( w, add ) ;
		break ;
	case 1 :
		if( w->oricom_flag ){
			w->oricom_flag = 1 ;
			w->sp_gauge = 0 ;
			break ;
		}
		super_calc( w, -72 ) ;
		break ;
	case 2 :
		add = -192 ;
		super_calc( w, add ) ;
		break ;
	case 3 :
		if( w->power_up_flag ){
			w->power_up_flag = 0 ;
			w->sp_gauge = 0 ;
		}
		break ;
	case 4 :
		if( w->power_up_flag ) w->power_up_flag = 0 ;
		super_calc( w, -72 ) ;
		break ;
	case 5 :
		if( w->power_up_flag ){
			w->power_up_flag = 0 ;
			w->sp_gauge = 0 ;
		}
		break ;
	case -1 :
		break ;
	}
}

/*==============================================================*/
/*	The gauge an EX move takes, by the groove					*/
/*==============================================================*/
void gc_calc( PLAYER_WORK *w )
{
	Sint16 add ;

	switch( w->gauge_type ){
	case 0 :
		super_calc( w, -56 ) ;
		break ;
	case 1 :
		goto sub72 ;	/* the same as case 4 */
		break ;		/* not reached */
	case 2 :
		add = -192 ;
		super_calc( w, add ) ;
		break ;
	case 3 :
		w->power_up_flag = 0 ;
		w->sp_gauge = 0 ;
		break ;
	case 4 :
sub72 :
		super_calc( w, -72 ) ;
		break ;
	case 5 :
#ifdef CVS2_REV2
		if( !w->power_up_flag ){
			super_calc( w, -36 ) ;
			break ;
		}
		w->power_up_flag = 0 ;
		w->sp_gauge = 0 ;
#else
		super_calc( w, -36 ) ;
#endif
		break ;
	case -1 :
		break ;
	}
}

/*==============================================================*/
/*	A super's hit stop, by its level: the opponent's, then its	*/
/*	own															*/
/*==============================================================*/
void super_time_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	switch( w->atck_level ){
	case 0 :
		em->hs_timer = 2 ;
		w->muteki_timer = 4 ;
		break ;
	case 1 :
		em->hs_timer = 4 ;
		w->muteki_timer = 10 ;
		break ;
	case 2 :
		em->hs_timer = 6 ;
		w->muteki_timer = 18 ;
		break ;
	}
}

/*==============================================================*/
void shl_super_time_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	switch( w->atck_level ){
	case 0 :
		em->hs_timer = 2 ;
		w->muteki_timer = 3 ;
		break ;
	case 1 :
		em->hs_timer = 4 ;
		w->muteki_timer = 8 ;
		break ;
	case 2 :
		em->hs_timer = 6 ;
		w->muteki_timer = 15 ;
		break ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl_atck_nml( PLAYER_WORK *w, int tblofst )
{
	/* the frames a special, then a super, can cancel the attack in, two by its frame's flags */
	static const Uint8 atck_cancel_tbl[32] = {
		5, 8, 8, 9, 15, 16, 7, 8, 6, 8, 9, 10, 2, 8, 2, 2,
		23, 24, 10, 11, 4, 8, 3, 8, 5, 6, 5, 7, 15, 15, 0, 0,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	pl_char_set( w, 3, tblofst ) ;
	w->chain_sw = 0 ;
	if( w->pl_type == PL_BLANKA ) pl_sd_stop( w ) ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->pl_atck_flag = 1 ;
	w->ukemi_disable = 0 ;
	w->sit_grd_req = 0 ;
	w->atemi_disable = 0 ;
	w->no_catch_cnt = 0 ;
	w->draw_type = 0 ;
	w->col.a = 1.0f ;
	if( w->chain_flag == 0 || w->ex_chain_flag ){
		w->cancel_flag = atck_cancel_tbl[( Sint32 )( w->cg_end_flag & 15 ) * 2] ;
		w->sp_cancel_flag = atck_cancel_tbl[( Sint32 )( w->cg_end_flag & 15 ) * 2 + 1] ;
	}
	if( w->pl_type == PL_KYOSUKE && w->ex_chain_flag == 0 ) em->aerial_timer = 0 ;
	pl_at_mv_x( w ) ;
}

/*==============================================================*/
void pl_atck_move( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->atck_status == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
	} else if( w->cg_type < 0 && pl_rensya( w ) == 1 ){
		w->routine_3 = 0 ;
	}
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
}

/*==============================================================*/
/*	The fighter moved by its frame's step, the way it faces		*/
/*==============================================================*/
void pl_at_mv_x( PLAYER_WORK *w )
{
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*	An attack chained into the next, in the grooves that chain	*/
/*==============================================================*/
int pl_touroku( PLAYER_WORK *w )
{
	Sint16 lev ;

#if defined( HOST_PORT ) && defined( TARGET_DC )
	if( snap_on( w ) ) return 0 ;	/* nor chained */
#endif
	if( w->jump_flag == 0 ){
		if( w->chain_combo_flag == 0 ) return 0 ;
	} else if( w->air_chain_flag == 0 && w->ex_chain_flag == 0 ) return 0 ;
	if( w->chain_sw != 0 ){
		w->chain_sw = w->chain_sw | w->pl_sw_buff.on ;
		lev = w->chain_sw ;
		if( w->pl_enemy_flag || w->hit_flag == 0 ) return 0 ;
		switch( w->atck_level * 2 + w->atck_kind ){
		case 0 :
			if( ( lev & KEY_BUTTON ) == KEY_LK || ( lev & KEY_BUTTON ) == KEY_MP || ( lev & KEY_BUTTON ) == KEY_MK || ( lev & KEY_BUTTON ) == KEY_HP
			 || ( lev & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 1 :
			if( ( lev & KEY_BUTTON ) == KEY_MP || ( lev & KEY_BUTTON ) == KEY_MK || ( lev & KEY_BUTTON ) == KEY_HP || ( lev & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 2 :
			if( ( lev & KEY_BUTTON ) == KEY_MK || ( lev & KEY_BUTTON ) == KEY_HP || ( lev & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 3 :
			if( ( lev & KEY_BUTTON ) == KEY_HP || ( lev & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 4 :
			if( ( lev & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 5 :
			break ;
		}
	}
	return 0 ;
}

/*==============================================================*/
void cancel_time_set( PLAYER_WORK *w )
{
	if( w->chain_flag == 0 ) w->esc_cancel_cnt = 2 ;
}

/*==============================================================*/
/*	A normal attack started by a light button: the way it faces,*/
/*	a punch or a kick, standing or crouching					*/
/*==============================================================*/
int pl_rensya( register PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

#if defined( HOST_PORT ) && defined( TARGET_DC )
	if( snap_on( w ) ) return 0 ;
#endif
	if( Sys->time_over_flag == 0 && Sys->here_busy_flag == 0 && em->pl_dead_vc == 0 ){
		if( w->pl_sw_buff.on & ( KEY_LP | KEY_LK ) ){
			w->chr_dir = w->pl_chr_dir ;
			if( w->pl_sw_buff.on & KEY_LP ) w->atck_kind = 0 ;
			else w->atck_kind = 1 ;
			if( !( w->pl_sw_buff.new & KEY_DOWN ) ) w->atck_status = 0 ;
			else w->atck_status = 1 ;
			w->pl_rensya_flag = 1 ;
			return 1 ;
		}
	}
	w->pl_rensya_flag = 0 ;
	return 0 ;
}

/*==============================================================*/
/*	A guard broken (guard_break_flag): both cleared 15 frames on			*/
/*==============================================================*/
void pl_guard_break_clear( void )
{
	if( player_work[0].guard_break_flag != 0 || player_work[1].guard_break_flag != 0 ){
		if( Sys->sys_grd_break == 0 ) Sys->sys_grd_break = 15 ;
		if( -- Sys->sys_grd_break == 0 ){
			Sys->sys_grd_break = 0 ;
			player_work[0].guard_break_flag = 0 ;
			player_work[1].guard_break_flag = 0 ;
		}
	}
}

/*==============================================================*/
/*	Another set of boxes and attacks, from the data's form no,	*/
/*	by the fighter's vitality									*/
/*==============================================================*/
void pshl_tbl_set( PLAYER_WORK *w, Uint8 type )
{
	PL_DATA_HEAD *hd ;
	Sint32 *ofs ;
	Sint32 (*tbl)[3] ;

	hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	ofs = ( Sint32 * )( hd->box_set_tbl + w->table_bin->bin_hit ) ;
	tbl = ( Sint32 (*)[3] )( ofs[type] + w->table_bin->bin_hit ) ;
	w->pat_tbl_top = ( FRAME_BOX * )( tbl[w->damage_new][0] + w->table_bin->bin_hit ) ;
	w->head_tbl_ptr = ( void * )( tbl[w->damage_new][1] + w->table_bin->bin_hit ) ;
	w->atck_tbl_ptr = ( void * )( tbl[w->damage_new][2] + w->table_bin->bin_hit ) ;
}

/*==============================================================*/
/*	The same from the data's form no's first set				*/
/*==============================================================*/
void pshl_tbl_set2( PLAYER_WORK *w, Uint8 type )
{
	PL_DATA_HEAD *hd ;
	Sint32 *ofs ;
	Sint32 *tbl ;

	hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	ofs = ( Sint32 * )( hd->box_set_tbl + w->table_bin->bin_hit ) ;
	tbl = ( Sint32 * )( ofs[type] + w->table_bin->bin_hit ) ;
	w->pat_tbl_top = ( FRAME_BOX * )( tbl[0] + w->table_bin->bin_hit ) ;
	w->head_tbl_ptr = ( void * )( tbl[1] + w->table_bin->bin_hit ) ;
	w->atck_tbl_ptr = ( void * )( tbl[2] + w->table_bin->bin_hit ) ;
}

/*==============================================================*/
/*	The frames its attacker stops for counted down: 1 while		*/
/*	they last													*/
/*==============================================================*/
int pshl_hit_stop_ck( PLAYER_WORK *w )
{
	if( w->hs_timer2 ){
		w->hs_timer2 -- ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The dash: a hop forward (dir 1) or back				*/
/****************************************************************/
void rate_dash( PLAYER_WORK *w )
{
	static void ( *rate_dash_tbl[] )( PLAYER_WORK *w ) = { rate_dash0, rate_dash1, rate_dash2, rate_dash3 } ;

	rate_dash_tbl[w->routine_3]( w ) ;
}

/*==============================================================*/
static void rate_dash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->jump_flag = 0 ;
	if( w->dir == 1 ) w->timer0 = 2 ;
	else w->timer0 = 3 ;
}

/*==============================================================*/
/*	Off the floor, at the speeds for the way					*/
/*==============================================================*/
static void rate_dash1( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->dir == 1 ){
			w->rate_x = w->dash_rate_ptr[0] ;
			w->rate_y = w->dash_rate_ptr[1] ;
			w->rate_gx = w->dash_rate_ptr[2] ;
			w->rate_gy = w->dash_rate_ptr[3] ;
			pl_fstep_sd( w ) ;
		} else {
			w->rate_x = w->dash_rate_ptr[4] ;
			w->rate_y = w->dash_rate_ptr[5] ;
			w->rate_gx = w->dash_rate_ptr[6] ;
			w->rate_gy = w->dash_rate_ptr[7] ;
			pl_bstep_sd( w ) ;
		}
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	In the air, to the floor									*/
/*==============================================================*/
static void rate_dash2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	pl_rate_add( w ) ;
	if( w->land_pos >= w->xyz.y.w.h ){
		if( w->cg_end_flag < 0 ){
			land_pos_set( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			w->jump_flag = 0 ;
			w->muteki_flag = 0 ;
			if( w->dir == 1 ){
				pl_to_normal( w ) ;
				w->routine_3 ++ ;
				pl_fstepe_sd( w ) ;
				pl_char_set( w, 0, 34 ) ;
			} else {
				w->routine_3 ++ ;
				w->timer0 = 3 ;
				pl_bstepe_sd( w ) ;
				pl_char_set( w, 0, 35 ) ;
			}
		}
		else {
			w->xyz.y.w.h = w->land_pos ;
			w->xyz.y.w.l = 0 ;
		}
	}
}

/*==============================================================*/
/*	Landed: back to standing									*/
/*==============================================================*/
static void rate_dash3( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		pl_to_clr( w ) ;
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
	}
}

/****************************************************************/
/*			The run, in the grooves that run					*/
/****************************************************************/
void rate_run( PLAYER_WORK *w )
{
	static void ( *run_tbl[] )( PLAYER_WORK *w ) = { rate_run0, rate_run1, rate_run2 } ;

	run_tbl[w->routine_3]( w ) ;
}

/*==============================================================*/
static void rate_run0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
		w->rate_x = w->run_spd_tbl[0] ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		w->timer0 = 0 ;
		rate_x_dir( w ) ;
		pl_fstep_sd( w ) ;
		pl_char_set( w, 0, 37 ) ;
	}
}

/*==============================================================*/
/*	Running while the stick is held forward						*/
/*==============================================================*/
static void rate_run1( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->pl_enemy_flag ){
		if( w->timer0 == 0 ){
			w->routine_3 ++ ;
			w->rate_gx = -( w->rate_x / 12 ) ;
			pl_rune_sd( w ) ;
			pl_char_set( w, 0, 38 ) ;
			return ;
		}
		w->timer0 -- ;
		pl_char_move( w ) ;
	} else {
		if( w->timer0 == 0 ){
			if( ( w->pl_sp_buff.new & KEY_FORWARD ) != KEY_FORWARD ){
				w->routine_3 ++ ;
				w->rate_gx = -( w->rate_x / 12 ) ;
				pl_rune_sd( w ) ;
				pl_char_set( w, 0, 38 ) ;
			}
		} else w->timer0 -- ;
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			w->sjump_flag = 1 ;
			pl_jump_set( w ) ;
			return ;
		} else pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*	Slowing to a stop											*/
/*==============================================================*/
static void rate_run2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->pl_enemy_flag == 0 ){
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		}
	} else {
		/* the computer's: nothing to break off for */
	}
	if( w->rate_x <= 0 ){
		if( w->rate_gx > 0 ) return ;
		pl_to_normal( w ) ;
	} else {
		if( w->rate_gx < 0 ) return ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The roll, in the grooves that roll					*/
/****************************************************************/
void rate_escape( PLAYER_WORK *w )
{
	static void ( *rate_escape_tbl[] )( PLAYER_WORK *w ) = { rate_escape0, rate_escape1 } ;

	rate_escape_tbl[w->routine_3]( w ) ;
}

/*==============================================================*/
/*	Its speed, by the way it rolls								*/
/*==============================================================*/
void rate_escape0( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->routine_3 ++ ;
	if( w->dir == 1 ) w->rate_x = w->escape_rate_ptr[0] ;
	else w->rate_x = w->escape_rate_ptr[1] ;
	if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
	pl_char_move( w ) ;
	rate_escape1( w ) ;
}

/*==============================================================*/
void rate_escape1( PLAYER_WORK *w )
{
	Sint16 pos_add ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	} else if( w->cg_prm ){
		pos_add = w->cg_prm ;
		w->cg_prm = 0 ;
		if( w->chr_dir ) pos_add = -pos_add ;
		if( w->dir == 1 ) w->xyz.x.w.h -= pos_add ;
		else w->xyz.x.w.h += pos_add ;
	}
	if( w->cg_type == 0 ) w->xyz.x.l += w->rate_x ;
}

/*==============================================================*/
/*	1 while either side's super combo stops the screen			*/
/*==============================================================*/
int special_req_ck( void )
{
	if( ( player_work[0].pl_special_req | player_work[1].pl_special_req ) == 0 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	An attack picked by how far and how high the opponent is:	*/
/*	0 when none reaches											*/
/*==============================================================*/
int pl0f_auto_atck( PLAYER_WORK *w )
{
	static Uint8 atck_tbl[24 * 4] = {
		0, 0, 0, 0,  0, 0, 1, 0,  0, 0, 2, 0,  1, 0, 0, 0,  1, 0, 1, 0,  1, 0, 2, 0,
		0, 1, 0, 0,  0, 1, 1, 0,  0, 1, 2, 0,  1, 1, 0, 0,  1, 1, 1, 0,  1, 1, 2, 0,
		0, 0, 0, 0,  0, 0, 1, 0,  0, 0, 2, 0,  1, 0, 0, 0,  1, 0, 1, 0,  1, 0, 2, 0,
		0, 1, 0, 0,  0, 1, 1, 0,  0, 1, 2, 0,  1, 1, 0, 0,  1, 1, 1, 0,  1, 1, 2, 0,
	} ;
	static Sint8 dist_atck_tbl[40] = {
		21, 22, 23, 11,  8,  1,  2,  3, 12, 12, 19,  0,  7,  7,  8,  5,
		12, 13, 13, 20,  7,  8, -1, -1, 13, 13, 20, -1, -1, -1, -1, -1,
		-1, -1, -1, -1, -1, -1, -1, -1,
	} ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 dist, high, no ;
	Uint8 *atck ;

	dist = w->em_target_dist ;
	high = ( w->xyz.y.w.h - em->xyz.y.w.h < 0 ) ? em->xyz.y.w.h - w->xyz.y.w.h : w->xyz.y.w.h - em->xyz.y.w.h ;
	dist += 16 ;
	if( dist > 0x100 ) return 0 ;
	if( high >= 0x80 ) return 0 ;
	dist >>= 5 ;
	high >>= 4 ;
	high <<= 2 ;
	high += dist ;
	no = dist_atck_tbl[high] ;
	if( no < 0 ) return 0 ;
	else {
		no <<= 2 ;
		atck = &atck_tbl[no] ;
		w->atck_status = atck[0] ;
		w->atck_kind = atck[1] ;
		w->atck_level = atck[2] ;
		w->atck_lever = atck[3] << 8 ;
		return 1 ;
	}
}

/*==============================================================*/
/*	In the opponent's attack, the attack it is about to throw	*/
/*	copied: 0 when none is coming								*/
/*==============================================================*/
int auto_atck_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	FRAME_DATA *cp ;
	HIT_DATA *hd ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 5 ) return 0 ;
	for( cp = em->code_ptr ; ; cp ++ ){
		if( cp->atck_no ){
			hd = &em->atck_tbl_ptr[em->code_ptr->atck_no] ;
			auto_atck_ck( w, em, hd ) ;
			return 1 ;
		}
		if( cp->head.b.seq_type & ( FRAME_END | FRAME_LOOP ) ) return 0 ;
	}
}

/*==============================================================*/
static void auto_atck_ck( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd )
{
	w->atck_status = em->atck_status ;
	w->atck_kind = em->atck_kind ;
	w->atck_level = em->atck_level ;
	w->atck_lever = em->atck_lever ;
}

/*==============================================================*/
/*	Landed: its feet at or under the floor						*/
/*==============================================================*/
int land_pos_ck( PLAYER_WORK *w )
{
	Sint16 work ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 ) work = 0 ;
	else work = w->code_ptr->land_high ;
	if( w->land_pos > w->xyz.y.w.h + work ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int land_pos_ck2( PLAYER_WORK *w, int offs )
{
	Sint16 work ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 ) work = offs ;
	else work = w->code_ptr->land_high + offs ;
	if( w->land_pos > w->xyz.y.w.h + work ) return 1 ;
	return 0 ;
}

/*==============================================================*/
void land_pos_set( PLAYER_WORK *w )
{
	w->xyz.y.w.h = w->land_pos ;
	w->xyz.y.w.l = 0 ;
}

/*==============================================================*/
void pl_rate_clr( PLAYER_WORK *w )
{
	pl_rate_clr_x( w ) ;
	pl_rate_clr_y( w ) ;
}

/*==============================================================*/
void pl_rate_clr_x( PLAYER_WORK *w )
{
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
}

/*==============================================================*/
void pl_rate_clr_y( PLAYER_WORK *w )
{
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
}

/*==============================================================*/
void rate_x_dir( PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/*==============================================================*/
void pl_rate_add( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_rate_add_y( w ) ;
}

/*==============================================================*/
void pl_rate_add_x( PLAYER_WORK *w )
{
	w->xyz.x.l += w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/*==============================================================*/
void pl_rate_add_y( PLAYER_WORK *w )
{
	w->xyz.y.l += w->rate_y ;
	w->rate_y += w->rate_gy ;
}

/*==============================================================*/
void pl_rate_dir( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
}

/*==============================================================*/
void pl_rate_dir_x( PLAYER_WORK *w )
{
	if( w->chr_dir ) w->xyz.x.l += w->rate_x ;
	else w->xyz.x.l -= w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/*==============================================================*/
void pl_suki_move( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
void score_wait_wait( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) score_wait_set( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
void score_wait_set( PLAYER_WORK *w )
{
	if( Sys->akebono_timer == 0 ){
		if( w->pl_id == 0 ) Sys->score_wait |= 1 ;
		else Sys->score_wait |= 2 ;
	}
}

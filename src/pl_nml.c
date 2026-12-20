/* A fighter's debug screens, the counts it makes each frame, and its free moves (routine_1 0):
   standing, walking, crouching, the jumps and dashes, and the checks each step makes for what
   the stick and buttons start next. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl_main.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "cpu.h"
#include "cpu_level.h"
#include "chrmove.h"
#include "pl05_def.h"
#include "pl08_def.h"

extern Sint8 dbg_flag_ck( Sint8 col, Sint8 row ) ;
extern Sint16 vital_buff0[2], vital_total[2] ;	/* each side's last hit's damage, and its combo's */
extern Sint16 guard_adj, guard_org ;	/* the guard's damage, and before its changes */
extern Uint8 reversal_timer[2] ;	/* the frames each side's REVERSAL! is shown */
extern Sint8 gp_guard_timer[2], gp_penalty[2], gp_hp_max[2], gp_hp_min[2] ;
extern int hs_char_move( PLAYER_WORK *w ) ;
extern int hs_char_move2( PLAYER_WORK *w ) ;
extern const Sint16 pl_yure_tbl[] ;
extern void ( *pl_mv05_jmp[] )( PLAYER_WORK *w ) ;
extern void ( *pl_sp_atck_tbl[] )( PLAYER_WORK *w ) ;
extern void ( *pl_cpu_sp_atck_tbl[] )( PLAYER_WORK *w ) ;

extern const Sint16 down_timer_add[] ;
extern const Uint8 dm_spd_no_tbl[] ;
extern const Sint32 dm_spd_tbl[][4] ;
extern const Sint8 dm_back_no_tbl[] ;
extern const Sint16 *const dm_back_tbl[] ;
extern struct HIT_DATA *hit_keeper[2] ;
extern Sint16 catch_rl, catch_x, catch_em_x ;	/* a throw's way, and the two places, kept for an escape */
extern void ( *pl_move2_jmp[] )( PLAYER_WORK *w ) ;
extern void ( *pl_move4_jmp[] )( PLAYER_WORK *w ) ;
extern void ( *pl_move5_jmp[] )( PLAYER_WORK *w ) ;
extern void ( *pl_appear_tbl[] )( PLAYER_WORK *w ) ;
extern int abs( int x ) ;
extern Sint8 pl_action_flag[2] ;	/* set as each side attacks or throws */
extern void ( *pl_jatck_jmp[] )( PLAYER_WORK *w ) ;
	/* the attack that hit each side */

static void pl_mv00( PLAYER_WORK *w ) ;
static void pl_mv000( PLAYER_WORK *w ) ;
static void pl_mv001( PLAYER_WORK *w ) ;
static void pl_mv002( PLAYER_WORK *w ) ;
static void pl_mv003( PLAYER_WORK *w ) ;
static void pl_mv01( PLAYER_WORK *w ) ;
static void pl_mv010( PLAYER_WORK *w ) ;
static void pl_mv011( PLAYER_WORK *w ) ;
static void pl_mv012( PLAYER_WORK *w ) ;
static void pl_mv013( PLAYER_WORK *w ) ;
static void pl_mv02( PLAYER_WORK *w ) ;
static void pl_mv020( PLAYER_WORK *w ) ;
static void em_mv20( PLAYER_WORK *w ) ;
static void pl_mv021( PLAYER_WORK *w ) ;
static void pl_mv022( PLAYER_WORK *w ) ;
static void em_mv22( PLAYER_WORK *w ) ;
static void pl_mv023( PLAYER_WORK *w ) ;
static void pl_mv03( PLAYER_WORK *w ) ;
static void pl_mv030( PLAYER_WORK *w ) ;
static void pl_mv031( PLAYER_WORK *w ) ;
static void pl_mv032( PLAYER_WORK *w ) ;
static void pl_mv033( PLAYER_WORK *w ) ;
static void pl_mv034( PLAYER_WORK *w ) ;
static void pl_mv035( PLAYER_WORK *w ) ;
static void pl_mv036( PLAYER_WORK *w ) ;
static void pl_mv037( PLAYER_WORK *w ) ;
static void pl_mv038( PLAYER_WORK *w ) ;
static void pl_mv039( PLAYER_WORK *w ) ;
static void pl_mv03a( PLAYER_WORK *w ) ;
static void pl_mv04( PLAYER_WORK *w ) ;
static void pl_mv040( PLAYER_WORK *w ) ;
static void pl_mv041( PLAYER_WORK *w ) ;
int nml_05_ck( PLAYER_WORK *w ) ;
static void nml_05_end( PLAYER_WORK *w ) ;
static void pl_mv06( PLAYER_WORK *w ) ;
static void pl_mv060( PLAYER_WORK *w ) ;
static void pl_mv061( PLAYER_WORK *w ) ;
static void pl_mv062( PLAYER_WORK *w ) ;
static void pl_mv063( PLAYER_WORK *w ) ;
static void pl_mv064( PLAYER_WORK *w ) ;
static void pl_mv08( PLAYER_WORK *w ) ;
static void pl_mv09( PLAYER_WORK *w ) ;
static void pl_mv0A( PLAYER_WORK *w ) ;
static void pl_mv0B( PLAYER_WORK *w ) ;
static void pl_mv0B0( PLAYER_WORK *w ) ;
static void pl_mv0B1( PLAYER_WORK *w ) ;
static void pl_mv0B2( PLAYER_WORK *w ) ;
static void pl_mv0C( PLAYER_WORK *w ) ;
static void pl_mv0C0( PLAYER_WORK *w ) ;
static void pl_mv0C1( PLAYER_WORK *w ) ;
static void pl_mv0C2( PLAYER_WORK *w ) ;
static void pl_mv0D( PLAYER_WORK *w ) ;
static void pl_mv0D0( PLAYER_WORK *w ) ;
static void pl_mv0E( PLAYER_WORK *w ) ;
static void pl_mv0E0( PLAYER_WORK *w ) ;
static void pl_mv0E1( PLAYER_WORK *w ) ;
static void pl_mv0E2( PLAYER_WORK *w ) ;
static void pl_mv0E3( PLAYER_WORK *w ) ;
static void pl_mv0E3_exit_set( PLAYER_WORK *w ) ;
static void pl_mv0F( PLAYER_WORK *w ) ;
static void pl_mv0F0( PLAYER_WORK *w ) ;
static void pl_mv0F1( PLAYER_WORK *w ) ;
static void pl_mv0F2( PLAYER_WORK *w ) ;
static void pl_mv10( PLAYER_WORK *w ) ;
static void pl_mv11( PLAYER_WORK *w ) ;
static void pl_mv110( PLAYER_WORK *w ) ;
static void pl_mv111( PLAYER_WORK *w ) ;
static void pl_mv112( PLAYER_WORK *w ) ;
static void pl_mv12( PLAYER_WORK *w ) ;
static void pl_mv120( PLAYER_WORK *w ) ;
static void pl_mv13( PLAYER_WORK *w ) ;
static void pl_mv130( PLAYER_WORK *w ) ;
static void pl_mv131( PLAYER_WORK *w ) ;
static void pl_move1_init( PLAYER_WORK *w ) ;
static void pl_move1_move( PLAYER_WORK *w ) ;
static void pl_move1_exit( PLAYER_WORK *w ) ;

static void pl_dm_init0( PLAYER_WORK *w ) ;
static void dm_normal( PLAYER_WORK *w ) ;
static void dm_seiou( PLAYER_WORK *w ) ;
static void dm_tobi( PLAYER_WORK *w ) ;
static void dm_down_init( PLAYER_WORK *w ) ;
static void dm_down( PLAYER_WORK *w ) ;
static void dm_down0( PLAYER_WORK *w ) ;
static void dm_vec0( PLAYER_WORK *w ) ;
static void dm_vec1( PLAYER_WORK *w ) ;
static void dm_vec2( PLAYER_WORK *w ) ;
static void dm_vec3( PLAYER_WORK *w ) ;
static void dm_vec4( PLAYER_WORK *w ) ;
static void dm_land( PLAYER_WORK *w ) ;
static void dm_nage( PLAYER_WORK *w ) ;
static void fire_set( PLAYER_WORK *w ) ;
static void elec_set( PLAYER_WORK *w ) ;
static void psyco_set( PLAYER_WORK *w ) ;
static void poison_set( PLAYER_WORK *w ) ;
static void dm_fire( PLAYER_WORK *w ) ;
static void dm_dfire( PLAYER_WORK *w ) ;
static void dm_psy( PLAYER_WORK *w ) ;
static void dm_dpsy( PLAYER_WORK *w ) ;
static void dm_delec( PLAYER_WORK *w ) ;
static void dm_elec( PLAYER_WORK *w ) ;
static void dm_dpois( PLAYER_WORK *w ) ;
static void dm_pois( PLAYER_WORK *w ) ;
static void dm_poison( PLAYER_WORK *w ) ;
static void dm_goro( PLAYER_WORK *w ) ;
static void dm_guru( PLAYER_WORK *w ) ;
static void dm_kuzure( PLAYER_WORK *w ) ;
static void dm_sleep( PLAYER_WORK *w ) ;
static void dm_ranbu( PLAYER_WORK *w ) ;
static void dm_grd_init( PLAYER_WORK *w ) ;
static void dm_grd_piyo( PLAYER_WORK *w ) ;
static void pl_dm_init1( PLAYER_WORK *w ) ;
static void pl_dm_init2( PLAYER_WORK *w ) ;
static void damage0( PLAYER_WORK *w ) ;
static void pl_dm00( PLAYER_WORK *w ) ;
static void pl_dm01( PLAYER_WORK *w ) ;
static void pl_dm02( PLAYER_WORK *w ) ;
static void pl_dm03( PLAYER_WORK *w ) ;
static void damage1( PLAYER_WORK *w ) ;
static void pl_dm10( PLAYER_WORK *w ) ;
static void pl_dm11( PLAYER_WORK *w ) ;
static void pl_dm12( PLAYER_WORK *w ) ;
static void pl_dm13( PLAYER_WORK *w ) ;
static void pl_dm14( PLAYER_WORK *w ) ;
static void damage2( PLAYER_WORK *w ) ;
static void pl_dm20( PLAYER_WORK *w ) ;
static void pl_dm21( PLAYER_WORK *w ) ;
static void pl_dm22( PLAYER_WORK *w ) ;
static void pl_dm23( PLAYER_WORK *w ) ;
static void pl_dm24( PLAYER_WORK *w ) ;
static void damage3( PLAYER_WORK *w ) ;
static void pl_dm30( PLAYER_WORK *w ) ;
static void pl_dm31( PLAYER_WORK *w ) ;
static void damage4( PLAYER_WORK *w ) ;
static void pl_dm40( PLAYER_WORK *w ) ;
static void pl_dm41( PLAYER_WORK *w ) ;
static void pl_dm42( PLAYER_WORK *w ) ;
static void pl_dm43( PLAYER_WORK *w ) ;
static void pl_dm44( PLAYER_WORK *w ) ;
static void pl_dm45( PLAYER_WORK *w ) ;
static void damage5( PLAYER_WORK *w ) ;
static void pl_dm51( PLAYER_WORK *w ) ;
static void pl_dm52( PLAYER_WORK *w ) ;
static void damage6( PLAYER_WORK *w ) ;
static int lever_gacha_ck( PLAYER_WORK *w ) ;
static void damage7( PLAYER_WORK *w ) ;
static void pl_dm70( PLAYER_WORK *w ) ;
static void pl_dm71( PLAYER_WORK *w ) ;
static void damage8( PLAYER_WORK *w ) ;
static void damage9( PLAYER_WORK *w ) ;
static void pl_dm90( PLAYER_WORK *w ) ;
static void pl_dm91( PLAYER_WORK *w ) ;
static void move1_exit_set( PLAYER_WORK *w ) ;
static void dm_chr_dir_set( PLAYER_WORK *w ) ;
static void pl_sleep_set( PLAYER_WORK *w ) ;
static void sleep_param_set( PLAYER_WORK *w ) ;
static void pl_move20( PLAYER_WORK *w ) ;
static void pl_move21( PLAYER_WORK *w ) ;
static void pl_move22( PLAYER_WORK *w ) ;
static void pl_move23( PLAYER_WORK *w ) ;
static void nage_dir_set( PLAYER_WORK *w ) ;
static void pl_move30( PLAYER_WORK *w ) ;
static void pl_move31( PLAYER_WORK *w ) ;
static void pl_move32( PLAYER_WORK *w ) ;
static void pl_ukemi_set( PLAYER_WORK *w ) ;
static void pl_move40( PLAYER_WORK *w ) ;
static void pl_move41( PLAYER_WORK *w ) ;
static void pl_move42( PLAYER_WORK *w ) ;
static void pl_move43( PLAYER_WORK *w ) ;
static void plxx_lost0( PLAYER_WORK *w ) ;
static void plxx_lost1( PLAYER_WORK *w ) ;
static void plxx_lost2( PLAYER_WORK *w ) ;
static void plxx_lost3( PLAYER_WORK *w ) ;
static void pl_move60( PLAYER_WORK *w ) ;
static void pl_move61( PLAYER_WORK *w ) ;
static void pl_move70( PLAYER_WORK *w ) ;
static void pl_move71( PLAYER_WORK *w ) ;
static void pl_move72( PLAYER_WORK *w ) ;
static int pl_turn_ck( PLAYER_WORK *w ) ;
static void pl_turn_set( PLAYER_WORK *w ) ;
static void pl_sit_set( PLAYER_WORK *w ) ;
static void pl_stand_set( PLAYER_WORK *w ) ;
static int block_nage_ck( PLAYER_WORK *w ) ;
static int block_atck_ck( PLAYER_WORK *w ) ;
static void sake_atck_set( PLAYER_WORK *w ) ;
static int pl_fdash_ck( PLAYER_WORK *w ) ;
static void pl_fdash_set( PLAYER_WORK *w ) ;
static int pl_bdash_ck( PLAYER_WORK *w ) ;
static void pl_bdash_set( PLAYER_WORK *w ) ;
static int hit_back_sub( PLAYER_WORK *w, Sint8 hit_info ) ;

/* each routine_2 */
static void ( *nml_tbl[] )( PLAYER_WORK *w ) = {
	pl_mv00, pl_mv01, pl_mv02, pl_mv03, pl_mv04, pl_mv05, pl_mv06, pl_mv08,
	pl_mv08, pl_mv09, pl_mv0A, pl_mv0B, pl_mv0C, pl_mv0D, pl_mv0E, pl_mv0F,
	pl_mv10, pl_mv11, pl_mv12, pl_mv13,
} ;

/* the animation of each reaction */
static const Uint8 damage_tbl[50] = {
	1, 2, 3, 1, 2, 3, 4, 5, 6, 7, 8, 9, 24, 19, 23, 19, 3, 6, 34, 3, 6, 19, 3, 6, 19,
	19, 33, 19, 29, 32, 46, 33, 27, 47, 48, 3, 6, 6, 19, 1, 3, 6, 19, 1, 1, 1, 1, 1, 6, 3,
} ;

/* the animation of a fall, by its kind */
static const Uint8 dm_down0_tbl[16] = {
	38, 39, 39, 38, 38, 38, 38, 38, 37, 37, 37, 36, 36, 36, 36, 36,
} ;

static const Uint8 unused_tbl[4] = { 48, 60, 64, 68 } ;	/* not used */

/****************************************************************/
/*			A fighter's debug screens: its groove and what it	*/
/*			may do, the last hit, and its work					*/
/****************************************************************/
void pl_debug_disp( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *hd ;
	HIT_DATA *ad ;
	int pow ;

	if( dbg_flag_ck( 0, 13 ) ){
		nlLocate( w->pl_id * 35 + 5, 15 ) ;
		nlPrintColor( 0xff00ff00 ) ;
		switch( w->pl_ism_flag ){
		case 0:
			nlPrintf( "C_GROOVE\n" ) ;
			break ;
		case 1:
			nlPrintf( "A_GROOVE\n" ) ;
			break ;
		case 2:
			nlPrintf( "P_GROOVE\n" ) ;
			break ;
		case 3:
			nlPrintf( "S_GROOVE\n" ) ;
			break ;
		case 4:
			nlPrintf( "N_GROOVE\n" ) ;
			break ;
		case 5:
			nlPrintf( "K_GROOVE\n" ) ;
			break ;
		case 6:
			nlPrintf( "o1_GROOVE\n" ) ;
			break ;
		case 7:
			nlPrintf( "o2_GROOVE\n" ) ;
			break ;
		default:
			nlPrintColor( 0xffff0000 ) ;
			nlPrintf( "UNKNOWN\n" ) ;
			break ;
		}
		nlPrintf( "\n" ) ;
		nlPrintColor( 0xff00ff00 ) ;
		switch( w->gauge_type ){
		case 0:
			nlPrintf( "C_GAUGE\n" ) ;
			break ;
		case 1:
			nlPrintf( "A_GAUGE\n" ) ;
			break ;
		case 2:
			nlPrintf( "P_GAUGE\n" ) ;
			break ;
		case 3:
			nlPrintf( "S_GAUGE\n" ) ;
			break ;
		case 4:
			nlPrintf( "N_GAUGE\n" ) ;
			break ;
		case 5:
			nlPrintf( "K_GAUGE\n" ) ;
			break ;
		case -1:
			nlPrintf( "NO_GAUGE\n" ) ;
			break ;
		default:
			nlPrintColor( 0xffff0000 ) ;
			nlPrintf( "UNKNOWN\n" ) ;
			break ;
		}
		if( w->run_dash_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "DASH         OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "DASH         NG\n" ) ;
		}
		if( w->run_dash_flag == -1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "RUN          OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "RUN          NG\n" ) ;
		}
		if( w->small_jump_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "SMALL JUMP   OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "SMALL JUMP   NG\n" ) ;
		}
		if( w->air_guard_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "AIR GUARD    OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "AIR GUARD    NG\n" ) ;
		}
		if( w->down_escape_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "DOWN ESCAPE  OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "DOWN ESCAPE  NG\n" ) ;
		}
		if( w->down_delay_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "DOWN DELAY   OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "DOWN DELAY   NG\n" ) ;
		}
		if( w->roll_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "ROLL         OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "ROLL         NG\n" ) ;
		}
		if( w->roll_flag == -1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "SAKE         OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "SAKE         NG\n" ) ;
		}
		if( w->chain_combo_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "CHAIN COMBO  OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "CHAIN COMBO  NG\n" ) ;
		}
		if( w->air_chain_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "AIR CHAIN    OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "AIR CHAIN    NG\n" ) ;
		}
		if( w->blocking_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "BLOCKING     OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "BLOCKING     NG\n" ) ;
		}
		if( w->just_defence_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "JUST DEFENCE OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "JUST DEFENCE NG\n" ) ;
		}
		if( w->gc_attack_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "GC ATTACK    OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "GC ATTACK    NG\n" ) ;
		}
		if( w->gc_roll_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "GC ROLL      OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "GC ROLL      NG\n" ) ;
		}
		if( w->all_cancel_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "ALL CANCEL   OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "ALL CANCEL   NG\n" ) ;
		}
		if( w->super_cancel_flag == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "SUPER CANCEL OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "SUPER CANCEL NG\n" ) ;
		}
	}
	if( dbg_flag_ck( 0, 9 ) ){
		nlLocate( 25, 10 ) ;
		if( vital_buff0[w->pl_id] < 0 ){
			nlPrintf( "DAMAGE      = %6x(%6d) NoDeath\n", vital_buff0[w->pl_id], vital_buff0[w->pl_id] ) ;
		} else {
			nlPrintf( "DAMAGE      = %6x(%6d)\n", vital_buff0[w->pl_id], vital_buff0[w->pl_id] ) ;
		}
		nlPrintf( "GUARD(ADJ)  = %6x(%6d)\n", guard_adj, guard_adj ) ;
		nlPrintf( "GUARD(ORG)  = %6x(%6d)\n", guard_org, guard_org ) ;
		hd = hit_keeper[w->pl_id] ;
		switch( hd->waz_kind ){
		case WAZA_NORMAL:
			nlPrintColor( 0xffffffff ) ;
			break ;
		case WAZA_SPECIAL:
			nlPrintColor( 0xff00ff00 ) ;
			break ;
		case WAZA_SUPER:
			nlPrintColor( 0xffff0000 ) ;
			break ;
		case WAZA_NODEATH:
			nlPrintColor( 0xff888888 ) ;
			break ;
		}
		nlLocate( w->pl_id * 35 + 5, 15 ) ;
#ifdef CVS2_REV2
		nlPrintf( "GC_1st     = %2x\n", w->gc_1st ) ;
#endif
		nlPrintf( "DAMAGE MAX = %6x(%6d)\n", w->damage_max, w->damage_max ) ;
		nlPrintf( "DAMAGE NEW = %6x(%6d)\n", w->damage_new, w->damage_new ) ;
		nlPrintf( "KIZETU MAX = %6x(%6d)\n", w->stun_max, w->stun_max ) ;
		nlPrintf( "KIZETU NEW = %6x(%6d)\n", w->stun_point, w->stun_point ) ;
		if( w->routine_0 == 1 && w->routine_1 == 1 && w->routine_2 == 1 && w->dam_r_no == 6 ){
			nlPrintf( "KIZETU TIME= %6x(%6d)\n", w->timer, w->timer ) ;
		} else {
			nlPrintf( "KIZETU TIME=      0(     0)\n" ) ;
		}
		nlPrintf( "GUARD  MAX = %6x(%6d)\n", w->guard_max, w->guard_max ) ;
		nlPrintf( "GUARD  NEW = %6x(%6d)\n", w->guard_point, w->guard_point ) ;
		nlPrintf( "AUTO GUARD = %6x(%6d)\n", auto_guard[w->pl_id], auto_guard[w->pl_id] ) ;
		nlPrintf( "\n" ) ;
		nlPrintf( "TOTAL      = %6x(%6d)\n", vital_total[w->pl_id], vital_total[w->pl_id] ) ;
		nlPrintf( "\n" ) ;
		if( em->dm_dm_cnt > 1 ) nlPrintf( "%2d Hit Combo\n\n", em->dm_dm_cnt ) ;
		else nlPrintf( "\n\n" ) ;
		if( hd->atck_pow & 0x80 ){
			nlPrintf( "ATCK_POW   = %6x(%6d) NoDeath\n", hd->atck_pow & 0x7f, ( hd->atck_pow & 0x7f ) * 100 ) ;
		} else {
			nlPrintf( "ATCK_POW   = %6x(%6d)\n", hd->atck_pow, hd->atck_pow * 100 ) ;
		}
		ad = &w->atck_tbl_ptr[w->code_ptr->atck_no] ;
		if( w->code_ptr->atck_no ) nlPrintf( "ATCK_TYPE  = %6d\n\n", ad->atck_type ) ;
		else nlPrintf( "ATCK_TYPE  =      0\n\n" ) ;
		nlPrintf( "PIYO_PNT   = %x\n", hd->piyo_pnt ) ;
		if( hd->kezuri ) nlPrintf( "Kezuri     = ON\n" ) ;
		else nlPrintf( "Kezuri     = NG\n" ) ;
		if( ( hd->guard_ng & 1 ) == 0 ) nlPrintf( "Nml Guard  = OK" ) ;
		else nlPrintf( "Nml Guard  = NG" ) ;
		if( ( hd->block_ng & 1 ) == 0 ) nlPrintf( "   Nml Block  = OK\n" ) ;
		else nlPrintf( "   Nml Block  = NG\n" ) ;
		if( ( hd->guard_ng & 2 ) == 0 ) nlPrintf( "Sit Guard  = OK" ) ;
		else nlPrintf( "Sit Guard  = NG" ) ;
		if( ( hd->block_ng & 2 ) == 0 ) nlPrintf( "   Sit Block  = OK\n" ) ;
		else nlPrintf( "   Sit Block  = NG\n" ) ;
		if( ( hd->guard_ng & 4 ) == 0 ) nlPrintf( "Jmp Guard  = OK" ) ;
		else nlPrintf( "Jmp Guard  = NG" ) ;
		if( ( hd->block_ng & 4 ) == 0 ) nlPrintf( "   Jmp Block  = OK\n" ) ;
		else nlPrintf( "   Jmp Block  = NG\n" ) ;
		nlPrintf( "Max Combo  = %x\n", hd->max_combo ) ;
		nlPrintf( "Tobi Cnt   = %x\n", w->tobi_cnt ) ;
		nlPrintf( "\n" ) ;
		nlPrintf( "HIT  NO     = %4X\n", w->code_ptr->hit_no ) ;
		nlPrintf( "ATCK NO     = %4X\n", w->code_ptr->atck_no ) ;
		nlPrintf( "HS_CANCEL   = %2X\n", w->frame_act->hs_cancel ) ;
		nlPrintf( "YOKE NO     = %2X\n", w->frame_act->yoke_no ) ;
		nlPrintf( "PL_SP_KIND  = %4x\n", w->pl_sp_kind ) ;
		nlPrintf( "DAMAGE_VEC  = %4x\n", w->damage_vec ) ;
		if( w->cancel_flag ) nlPrintf( "CANCEL     = OK\n" ) ;
		else nlPrintf( "CANCEL     = NG\n" ) ;
		if( w->sp_cancel_flag ) nlPrintf( "SP_CANCEL  = OK\n" ) ;
		else nlPrintf( "SP_CANCEL  = NG\n" ) ;
		nlPrintf( "HS_TIMER  = %2X\n", w->hs_timer ) ;
		nlPrintf( "HS_TIMER2 = %2X\n", w->hs_timer2 ) ;
		nlPrintf( "ATCK LEVEL= %2X\n", w->atck_level ) ;
		nlPrintf( "CHAIN SW  = %2X\n", w->chain_sw ) ;
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 && w->pl_sw_buff.on & ( KEY_LP | KEY_LK ) ){
			if( w->cg_type < 0 ) nlPrintf( "RAPID      = OK\n" ) ;
			else nlPrintf( "RAPID      = NG\n" ) ;
		} else {
			nlPrintf( "RAPID      = NG\n" ) ;
		}
		nlPrintf( "\n" ) ;
		nlPrintColor( 0xffffffff ) ;
		if( w->muteki_timer || w->muteki_flag || w->hit_muteki_timer || w->ori_muteki_timer ){
			nlPrintColor( 0xffff0000 ) ;
			nlPrintf( "Invincible\n" ) ;
			nlPrintColor( 0xffffffff ) ;
		} else {
			nlPrintf( "Invincible\n" ) ;
		}
		if( w->muteki_timer || w->muteki_flag || w->ori_muteki_timer || w->no_catch_cnt || w->pat_tbl_ptr->catch == 0 ){
			nlPrintColor( 0xffff0000 ) ;
			nlPrintf( "Catch Invincible\n" ) ;
			nlPrintColor( 0xffffffff ) ;
		} else {
			nlPrintf( "Catch Invincible\n" ) ;
		}
		if( w->jump_flag ) nlPrintf( "Jump\n\n" ) ;
		else nlPrintf( "Land\n\n" ) ;
		nlPrintf( "Super Gauge= %6d\n", w->sp_gauge ) ;
		nlPrintf( "Groove PNT = %6d\n", w->gp_point ) ;
	}
	if( dbg_flag_ck( 0, 12 ) == 0 ) return ;
	nlLocate( w->pl_id * 40 + 1, 3 ) ;
	nlPrintColor( 0xff00ff00 ) ;
	switch( w->pl_ism_flag ){
	case 0:
		nlPrintf( "C_GROOVE\n" ) ;
		break ;
	case 1:
		nlPrintf( "A_GROOVE\n" ) ;
		break ;
	case 2:
		nlPrintf( "P_GROOVE\n" ) ;
		break ;
	case 3:
		nlPrintf( "S_GROOVE\n" ) ;
		break ;
	case 4:
		nlPrintf( "N_GROOVE\n" ) ;
		break ;
	case 5:
		nlPrintf( "K_GROOVE\n" ) ;
		break ;
	case 6:
		nlPrintf( "o1_GROOVE\n" ) ;
		break ;
	case 7:
		nlPrintf( "o2_GROOVE\n" ) ;
		break ;
	}
	if( w->pl_piyo_flag ) nlPrintColor( 0xffff0000 ) ;
	else nlPrintColor( 0xffffffff ) ;
	if( reversal_timer[w->pl_id] ){
		reversal_timer[w->pl_id] -- ;
		nlPrintColor( 0xffff0000 ) ;
		nlPrintf( "REVERSAL!\n" ) ;
		nlPrintColor( 0xffffffff ) ;
	} else {
		nlPrintf( "\n" ) ;
	}
	if( em->dm_dm_cnt > 1 ) nlPrintf( "%2d Hit Combo\n", em->dm_dm_cnt ) ;
	else nlPrintf( "\n" ) ;
	nlPrintColor( 0xff00ff00 ) ;
	switch( w->em_status ){
	case 0:
		nlPrintf( "TAIKI\n" ) ;
		break ;
	case 1:
		nlPrintf( "ATCK\n" ) ;
		break ;
	case 2:
		nlPrintf( "YOKE\n" ) ;
		break ;
	case 3:
		nlPrintf( "EYE\n" ) ;
		break ;
	default:
		nlPrintf( "PL\n" ) ;
		break ;
	}
	nlPrintColor( 0xffffffff ) ;
	if( w->pl_enemy_flag == 0 ){
		nlPrintf( "GUARD     = %X\n", w->code_ptr->guard ) ;
		nlPrintf( "WIN FLAG  = %X\n", w->win_flag ) ;
		nlPrintf( "YOKE_No   = %X\n", w->frame_act->yoke_no ) ;
		nlPrintf( "GP_POINT  = %d\n", w->gp_point ) ;
		nlPrintf( "SCORE     = %d\n", w->score ) ;
		nlPrintf( "GP_PENALTY= %X\n", gp_penalty[w->pl_id] ) ;
		nlPrintf( "GP_HP_MAX = %X\n", gp_hp_max[w->pl_id] ) ;
		nlPrintf( "GP_HP_MIN = %X\n", gp_hp_min[w->pl_id] ) ;
		nlPrintf( "GP_G_TIMER= %X\n", gp_guard_timer[w->pl_id] ) ;
	} else {
		nlPrintf( "EM_R_TOP  = %X\n", w->em_r_top ) ;
		nlPrintf( "EM_READ   = %X\n", w->em_read ) ;
		nlPrintf( "EM_TAIKI  = %X\n", w->em_taiki ) ;
		nlPrintf( "EM_ATCK   = %X\n", w->em_atck ) ;
		nlPrintf( "EM_YOKE   = %X\n", w->em_yoke ) ;
		nlPrintf( "EM_EYE    = %X\n", w->em_eye ) ;
		nlPrintf( "EM_R_NO   = %2X %2X %2X %2X\n", w->em_r_no_0, w->em_r_no_1, w->em_r_no_2, w->em_r_no_3 ) ;
		nlPrintf( "EM_R_BUFF0= %X\n", w->em_r_buff0 ) ;
		nlPrintf( "EM_R_BUFF2= %X\n", w->em_r_buff2 ) ;
		nlPrintf( "EM_R_BUFF4= %X\n", w->em_r_buff4 ) ;
		nlPrintf( "EM_R_BUFF6= %X\n", w->em_r_buff6 ) ;
		nlPrintf( "EM_TIMER  = %X\n", w->em_timer ) ;
	}
	nlPrintf( "SP_GAUGE_T= %4x\n", w->sp_gauge_timer ) ;
	nlPrintf( "KABE_FLAG = %4x\n", w->kabe_flag ) ;
	nlPrintf( "jump_flag = %4d\n", w->jump_flag ) ;
	nlPrintf( "down_flag = %4d\n", w->down_flag ) ;
	nlPrintf( "TIMER0    = %4d\n", w->timer0 ) ;
	nlPrintf( "TIMER1    = %4d\n", w->timer1 ) ;
	nlPrintf( "TIMER     = %4d\n", w->timer ) ;
	nlPrintf( "PL TYPE   = %3X\n", w->pl_type ) ;
	nlPrintf( "DIR       = %2X\n", w->dir ) ;
	nlPrintf( "CHR_DIR   = %2X\n", w->chr_dir ) ;
	nlPrintf( "PL_CHR_DIR= %2X\n", w->pl_chr_dir ) ;
	nlPrintf( "STAND     = %2X\n", w->pl_stand_flag ) ;
	nlPrintf( "POS_X     = %4x.%4x\n", w->xyz.x.w.h, w->xyz.x.w.l ) ;
	nlPrintf( "POS_X     = %4f\n", w->pos.x ) ;
	nlPrintf( "LAND_POS  = %4x\n", w->land_pos ) ;
	nlPrintf( "POS_Y     = %4x.%4x\n", w->xyz.y.w.h, w->xyz.y.w.l ) ;
	nlPrintf( "POS_Y     = %4f\n", w->pos.y ) ;
	nlPrintf( "RATE_X    = %4x\n", w->rate_x ) ;
	nlPrintf( "RATE_Y    = %4x\n", w->rate_y ) ;
	nlPrintf( "RATE_GX   = %4x\n", w->rate_gx ) ;
	nlPrintf( "RATE_GY   = %4x\n", w->rate_gy ) ;
	nlPrintf( "CHR00:01  = %2x %2x\n", w->cg_prm, w->cg_type ) ;
	nlPrintf( "PL_SP_KIND= %4x\n", w->pl_sp_kind ) ;
	nlPrintf( "ROUTINE  = %02X %02X %02X %02X\n\n", w->routine_0, w->routine_1, w->routine_2, w->routine_3 ) ;
	nlPrintf( "DAM_R_NO = %02X\n", w->dam_r_no ) ;
	nlPrintf( "DAM_TYPE = %02X\n", w->dam_type ) ;
	nlPrintf( "\n" ) ;
	nlPrintf( "BLOCK NML= %02X %02X\n", w->block_nml, w->block_nml_ng ) ;
	nlPrintf( "BLOCK SIT= %02X %02X\n", w->block_sit, w->block_sit_ng ) ;
	nlPrintf( "BLOCK JMP= %02X %02X\n", w->block_jmp, w->block_jmp_ng ) ;
	nlPrintf( "JD    NML= %02X %02X\n", w->jd_nml, w->jd_nml_ng ) ;
	nlPrintf( "JD    SIT= %02X %02X\n", w->jd_sit, w->jd_sit_ng ) ;
	nlPrintf( "JD    JMP= %02X %02X\n", w->jd_jmp, w->jd_jmp_ng ) ;
	nlPrintColor( 0xffffffff ) ;
}

/****************************************************************/
/*			A fighter's timers run down, by the frame			*/
/****************************************************************/
void timer_dec_sub( PLAYER_WORK *w )
{
	if( w->pl_shl_cnt < 0 ) w->pl_shl_cnt = 0 ;
	if( special_req_ck() == 0 && w->hs_timer == 0 && w->hs_timer2 == 0 ){
		if( w->block_extra != 0 ) w->block_extra -- ;
		if( w->auto_jd_timer != 0 ) w->auto_jd_timer -- ;
		if( w->block_nml != 0 ) w->block_nml -- ;
		if( w->block_nml_ng != 0 ) w->block_nml_ng -- ;
		if( w->block_sit != 0 ) w->block_sit -- ;
		if( w->block_sit_ng != 0 ) w->block_sit_ng -- ;
		if( w->block_jmp != 0 ) w->block_jmp -- ;
		if( w->block_jmp_ng != 0 ) w->block_jmp_ng -- ;
		if( w->jd_nml_ng != 0 ) w->jd_nml_ng -- ;
		if( w->jd_nml != 0 ) w->jd_nml -- ;
		if( w->jd_sit_ng != 0 ) w->jd_sit_ng -- ;
		if( w->jd_sit != 0 ) w->jd_sit -- ;
		if( w->jd_jmp_ng != 0 ) w->jd_jmp_ng -- ;
		if( w->jd_jmp != 0 ) w->jd_jmp -- ;
	}
	if( w->j_grd_disable != 0 ) w->j_grd_disable -- ;
	if( w->oricom_flag != 0 ){
		if( w->routine_1 == 0 && w->routine_2 == 8 ){
			w->sp_gauge = 0 ;
		} else if( -- w->oricom_timer == 0 ){
			w->oricom_timer = 3 ;
			w->oricom_flag -- ;
			if( w->oricom_flag <= 0 ){
				w->chain_sw = 0 ;
				w->oricom_flag = 0 ;
			}
			w->sp_gauge = w->oricom_flag ;
		}
	}
	if( w->muteki_timer != 0 ) w->muteki_timer -- ;
	if( w->ori_muteki_timer != 0 ) w->ori_muteki_timer -- ;
	if( w->hit_muteki_timer != 0 ) w->hit_muteki_timer -- ;
	if( w->reversal_ok != 0 ) w->reversal_ok -- ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ){
		if( w->grd_disable != 0 && w->jump_flag == 0 ){
			w->grd_disable -- ;
			if( w->grd_disable <= 0 ){
				w->grd_disable = 0 ;
				w->guard_break_flag = 0 ;
			}
		}
		if( w->aerial_timer != 0 ) w->aerial_timer -- ;
		if( w->no_catch_cnt != 0 ) w->no_catch_cnt -- ;
	}
	if( w->pl_piyo_ctr != 0 && -- w->pl_piyo_ctr <= 0 ) w->stun_point = 0 ;
#ifdef TARGET_DC
	if( Sys->guard_gauge_mode[w->pl_id] == 0 )
#endif
	if( w->damage_new >= 0 ){
		if( w->guard_rec_wait != 0 ){
			w->guard_rec_wait -- ;
		} else if( w->guard_rec_timer != 0 ){
			if( -- w->guard_rec_timer == 0 ){
				w->guard_point ++ ;
				if( w->guard_point < w->guard_max ) gc_ctr_set( w ) ;
			}
		}
	}
	w->pl_yure_x = 0 ;
	if( w->pl_yure_timer != 0 ){
		w->pl_yure_timer -- ;
		if( w->pl_yure_timer & 1 ) w->pl_yure_x = 1 ;
		else w->pl_yure_x = -1 ;
	}
}

/****************************************************************/
/*			How far it is from the opponent's push box			*/
/****************************************************************/
void target_dist( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_BOX range ;
	Sint16 x, ex ;

	if( !w->be_flag ) return ;
	if( em->pat_tbl_ptr->oshi != 0 ){
		range = em->oshi_tbl_ptr[em->pat_tbl_ptr->oshi] ;
		ex = range.atari_dx ;
		x = -range.atari_lx ;
		if( w->pl_chr_dir != 1 ){
			ex = -ex ;
			x = -x ;
		}
		ex += x ;
		ex += em->xyz.x.w.h ;
		ex -= w->xyz.x.w.h ;
	} else {
		ex = em->xyz.x.w.h - w->xyz.x.w.h ;
	}
	if( ex < 0 ) ex = -ex ;
	w->em_target_dist = ex ;
}

/****************************************************************/
/*			The opponent's dm_atck_type cleared while no attack	*/
/*			is out												*/
/****************************************************************/
void hit_type_clr( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( w->be_flag != 0 && w->code_ptr->atck_no == 0 ){
		em = w->vs_player ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
		hit_type_forget( w, 0 ) ;
		if( assist_is( w ) ) return ;	/* what its side's fighter hit isn't its to clear */
#endif
		em->hit_type = 0 ;
	}
}

/****************************************************************/
/*			A fighter's free moves, by routine_2				*/
/****************************************************************/
void pl_move0( PLAYER_WORK *w )
{
	if( w->hs_timer != 0 || w->hs_timer2 ){
		if( w->hs_timer2 != 0 ){
			w->hs_timer2 -- ;
			if( w->hs_timer ) w->hs_timer -- ;
			hs_char_move2( w ) ;
		} else if( w->hs_timer != 0 ){
			w->hs_timer -- ;
			hs_char_move( w ) ;
		}
		w->chain_sw = w->chain_sw | w->pl_sw_buff.on ;
	} else {
		if( w->pl_enemy_flag != 0 ){
			if( Sys->game_demo_flag == 0 || Sys->time_over_flag == 0 || Sys->here_busy_flag == 0 ){
				if( w->routine_2 != 9 && w->routine_2 != 10 && w->routine_2 != 14 && w->routine_2 != 12
				 && w->routine_2 != 19 && w->routine_2 != 13 && w->routine_2 != 15 && w->routine_2 != 17
				 && w->routine_2 != 18 ){
					enemy_read( w ) ;
					if( w->routine_0 == 1 && w->routine_1 == 2 ){
						pl_move_2( w ) ;
						return ;
					}
				}
			}
		}
		nml_tbl[w->routine_2]( w ) ;
	}
	pl_range_ck( w ) ;
}

/*==============================================================*/
/*	Nothing after a fighter's move (pl_move_2)				*/
/*==============================================================*/
void pl_r_check( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*	routine_2 0: standing										*/
/*==============================================================*/
static void pl_mv00( PLAYER_WORK *w )
{
	static void ( *pl_mv00_tbl[] )( PLAYER_WORK *w ) = { pl_mv000, pl_mv001, pl_mv002, pl_mv003 } ;

	w->ukemi_disable = 0 ;
	pl_mv00_tbl[w->routine_3]( w ) ;
}

static void pl_mv000( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_appear_end = 0 ;
	if( w->pl_enemy_flag != 0 && w->pl_stand_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 1 ) ;
		pl_mv002( w ) ;
	} else {
		pl_char_set( w, 0, 0 ) ;
		pl_mv001( w ) ;
	}
}

static void pl_mv001( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	if( Sys->time_over_flag ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( pl_here_ck( w ) == 1 || Sys->game_demo_flag ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_turn_ck( w ) == 1 ){
		pl_turn_set( w ) ;
		return ;
	} else if( w->pl_enemy_flag ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 1 ){
		pl_sit_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( pl_fdash_ck( w ) == 1 ){
		pl_fdash_set( w ) ;
		return ;
	} else if( pl_bdash_ck( w ) == 1 ){
		pl_bdash_set( w ) ;
		return ;
	} else pl_char_move( w ) ;
}

static void pl_mv002( PLAYER_WORK *w )
{
	w->pl_stand_flag = 1 ;
	if( Sys->time_over_flag ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( pl_here_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_turn_ck( w ) == 1 ){
		pl_turn_set( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 0 ){
		pl_stand_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else pl_char_move( w ) ;
}

static void pl_mv003( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 1: crouching down and standing up					*/
/*==============================================================*/
static void pl_mv01( PLAYER_WORK *w )
{
	static void ( *pl_mv01_tbl[] )( PLAYER_WORK *w ) = { pl_mv010, pl_mv011, pl_mv012, pl_mv013 } ;

	w->ukemi_disable = 0 ;
	pl_mv01_tbl[w->routine_3]( w ) ;
}

static void pl_mv010( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_enemy_flag ) pl_char_set( w, 0, 7 ) ;
	pl_mv011( w ) ;
}

static void pl_mv011( PLAYER_WORK *w )
{
	if( Sys->time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( !w->pl_enemy_flag ){
		/* the player's checks end with the CPU's, written in each arm */
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_swalk_ck( w ) == 1 ){
			pl_swalk_set( w ) ;
			return ;
		} else if( pl_sit_ck( w ) == 0 ){
			if( pl_walk_ck( w ) == 1 ){
				pl_walk_set( w ) ;
				return ;
			} else if( pl_fdash_ck( w ) == 1 ){
				pl_fdash_set( w ) ;
				return ;
			} else if( pl_bdash_ck( w ) == 1 ){
				pl_bdash_set( w ) ;
				return ;
			}
			w->routine_3 ++ ;
			pl_char_set( w, 0, ( Uint8 )w->cg_type + 4 ) ;
			return ;
		} else if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
		else pl_char_move( w ) ;
		return ;
	} else if( pl_turn_ck( w ) == 1 ){
		pl_turn_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}
static void pl_mv012( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_enemy_flag ) pl_char_set( w, 0, 4 ) ;
	pl_mv013( w ) ;
}

static void pl_mv013( PLAYER_WORK *w )
{
	if( Sys->time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( !w->pl_enemy_flag ){
		/* the player's checks end with the CPU's, written in each arm */
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_sit_ck( w ) == 1 ){
			w->routine_3 = 0 ;
			pl_char_set( w, 0, ( Uint8 )w->cg_type + 7 ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
		else pl_char_move( w ) ;
		return ;
	} else if( pl_turn_ck( w ) == 1 ){
		pl_turn_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}
/*==============================================================*/
/*	routine_2 2: walking, standing and crouching				*/
/*==============================================================*/
static void pl_mv02( PLAYER_WORK *w )
{
	static void ( *pl_mv02_tbl[] )( PLAYER_WORK *w ) = { pl_mv020, pl_mv021, pl_mv022, pl_mv023 } ;

	w->ukemi_disable = 0 ;
	pl_mv02_tbl[w->routine_3]( w ) ;
}

static void pl_mv020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	em_mv20( w ) ;
}

static void em_mv20( PLAYER_WORK *w )
{
	w->chr_dir = w->pl_chr_dir ;
	if( w->dir == 0 ) pl_char_set( w, 0, 2 ) ;
	else pl_char_set( w, 0, 3 ) ;
	pl_walk_rate( w ) ;
	pl_mv021( w ) ;
}

static void pl_mv021( PLAYER_WORK *w )
{
	if( Sys->time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( pl_here_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->pl_enemy_flag ){
		if( pl_turn_ck( w ) == 1 ){
			em_mv20( w ) ;
			return ;
		} else if( w->em_dir != w->dir ){
			w->dir = w->em_dir ;
			em_mv20( w ) ;
			return ;
		}
		w->xyz.x.l += w->rate_x ;
		pl_char_move( w ) ;
		return ;
	} else {
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_swalk_ck( w ) == 1 ){
			pl_swalk_set( w ) ;
			return ;
		} else if( pl_sit_ck( w ) == 1 ){
			pl_sit_set( w ) ;
			return ;
		} else if( pl_walk_ck( w ) == 0 ){
			pl_to_normal( w ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else pl_walk_sub( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl_mv022( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 1 ;
	em_mv22( w ) ;
}

static void em_mv22( PLAYER_WORK *w )
{
	w->chr_dir = w->pl_chr_dir ;
	pl_walk_rate( w ) ;
	pl_mv023( w ) ;
}

static void pl_mv023( PLAYER_WORK *w )
{
	if( Sys->time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( pl_here_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->pl_enemy_flag ){
		if( pl_turn_ck( w ) == 1 ){
			em_mv22( w ) ;
			return ;
		} else if( w->em_dir != w->dir ){
			w->dir = w->em_dir ;
			em_mv22( w ) ;
			return ;
		}
		w->xyz.x.l += w->rate_x ;
		pl_char_move( w ) ;
		return ;
	} else {
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_swalk_ck( w ) == 0 ){
			pl_to_sit( w ) ;
			return ;
		} else if( pl_sit_ck( w ) == 0 ){
			pl_stand_set( w ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else pl_walk_sub( w ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 3													*/
/*==============================================================*/
static void pl_mv03( PLAYER_WORK *w )
{
	static void ( *pl_mv03_tbl[] )( PLAYER_WORK *w ) = {
		pl_mv030, pl_mv031, pl_mv032, pl_mv033, pl_mv034, pl_mv035,
		pl_mv036, pl_mv037, pl_mv038, pl_mv039, pl_mv03a,
	} ;

	w->ukemi_disable = 0 ;
	pl_mv03_tbl[w->routine_3]( w ) ;
}

static void pl_mv030( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		w->pl_stand_flag = 0 ;
		w->jump_flag = 1 ;
		w->no_catch_cnt = 0 ;
		w->j_grd_disable = 0 ;
		if( w->small_jump_flag == 1 && w->pl_enemy_flag == 0 ){
			if( ( w->pl_sw_buff.new & KEY_UP ) == 0 ){
				w->rate_y = w->rate_y * 75 / 100 ;
				w->timer = 0 ;
				w->sjump_flag = -1 ;
			}
		}
		if( w->dir == 1 ) pl_char_set( w, 0, 19 ) ;
		else if( w->dir == -1 ) pl_char_set( w, 0, 20 ) ;
		else pl_char_set( w, 0, 18 ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl_mv031( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->land_pos > w->xyz.y.w.h ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->pl_touroku_flag = 0 ;
		pl_com_clr( &w->sys_com_w[2] ) ;
		pl_to_clr( w ) ;
		if( w->pl_enemy_flag == 0 ){
			if( w->sjump_flag == -1 ){
				w->routine_3 ++ ;
				w->sjump_flag = 0 ;
				w->timer = 5 ;
				pl_char_set( w, 0, 17 ) ;
			} else {
				w->sjump_flag = 0 ;
				if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
				else if( pl_atck_ck( w ) == 1 ) pl_atck_set( w ) ;
				else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
				else if( pl_turn_ck( w ) == 1 ) pl_turn_set( w ) ;
				else {
					w->routine_3 ++ ;
					w->timer = 0 ;
					pl_char_set( w, 0, 17 ) ;
				}
			}
		} else {
			w->routine_3 ++ ;
			/* each arm sets the landing frame itself */
			if( w->sjump_flag == -1 ){
				w->sjump_flag = 0 ;
				w->timer = 5 ;
				pl_char_set( w, 0, 17 ) ;
			} else {
				w->sjump_flag = 0 ;
				w->timer = 0 ;
				pl_char_set( w, 0, 17 ) ;
			}
		}
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	} else {
		if( w->pl_enemy_flag == 0 ){
			if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
			else if( pl_atck_ck( w ) == 1 ) pl_jatck_set( w ) ;
			else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
			else if( pl_delta_ck( w ) == 1 ) pl_delta_set( w ) ;
			else pl_char_move( w ) ;
		} else {
			if( em_jatck_ck( w ) == 1 ) return ;
			if( em_delta_ck( w ) == 1 ) pl_delta_set( w ) ;
			else pl_char_move( w ) ;
		}
	}
}

static void pl_mv032( PLAYER_WORK *w )
{
	if( -- w->timer >= 0 ) pl_char_move( w ) ;
	else if( w->pl_enemy_flag != 0 ){
		if( w->cg_end_flag < 0 ){
			enemy_reset( w ) ;
			pl_to_normal( w ) ;
		}
		else pl_char_move( w ) ;
	} else {
		if( Sys->time_over_flag != 0 ) pl_time_over( w ) ;
		else if( pl_win_ck( w ) == 1 ) pl_win_set( w ) ;
		else if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
		else if( pl_atck_ck( w ) == 1 ) pl_atck_set( w ) ;
		else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
		else if( pl_turn_ck( w ) == 1 ) pl_turn_set( w ) ;
		else if( w->cg_end_flag < 0 ){
			if( pl_sit_ck( w ) == 1 ) pl_to_sit( w ) ;
			else pl_to_normal( w ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl_mv033( PLAYER_WORK *w )
{
	if( w->cancel_flag != 0 ) w->cancel_flag -- ;
	if( w->sp_cancel_flag != 0 ) w->sp_cancel_flag -- ;
	pl_jump_sub( w ) ;
	if( w->land_pos > w->xyz.y.w.h && w->rate_y < 0 ){
		w->pl_atck_flag = 0 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->chain_sw = 0 ;
		w->pl_touroku_flag = 0 ;
		w->routine_3 = 2 ;
		if( w->sjump_flag == -1 ){
			w->timer = 7 ;
			pl_char_set( w, 0, 17 ) ;
		} else {
			w->timer = 1 ;
			pl_char_set( w, 0, 17 ) ;
		}
		w->sjump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	} else if( pl_touroku( w ) == 1 ){
		w->chain_flag = 1 ;
		w->pl_touroku_flag = 1 ;
		pl_jatck_set( w ) ;
		touroku_nando( w ) ;
		return ;
	}
	pl_char_move( w ) ;
	oricom_jatck_ck( w ) ;
}

static void pl_mv034( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		if( w->pl_enemy_flag == 0 ){
			if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
			else if( pl_atck_ck( w ) == 1 ) pl_atck_set( w ) ;
			else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
			else if( pl_turn_ck( w ) == 1 ) pl_turn_set( w ) ;
			else {
				w->routine_3 = 2 ;
				w->timer = 0 ;
				if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;	/* -1 a short hop, 0 a jump, +1 a super jump */
				else pl_char_set( w, 0, 17 ) ;
			}
		} else {
			w->routine_3 = 2 ;
			w->timer = 0 ;
			if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;
			else pl_char_set( w, 0, 17 ) ;
		}
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else if( w->pl_enemy_flag == 0 ){
		if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
		else if( pl_atck_ck( w ) == 1 ) pl_jatck_set( w ) ;
		else if( pl_delta_ck( w ) == 1 ) pl_delta_set( w ) ;
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl_mv035( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 1 ;
		w->sjump_flag = 0 ;
		w->rate_x = w->jp_rate_ptr->way[1].rate_x ;
		w->rate_y = w->jp_rate_ptr->way[1].rate_y ;
		w->rate_gx = w->jp_rate_ptr->way[1].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[1].rate_gy ;
		w->chr_dir ^= 1 ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 0, 19 ) ;
		pl_trijump_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl_mv036( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		if( w->pl_enemy_flag == 0 ){
			if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
			else if( pl_atck_ck( w ) == 1 ) pl_atck_set( w ) ;
			else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
			else if( pl_turn_ck( w ) == 1 ) pl_turn_set( w ) ;
			else {
				w->routine_3 = 2 ;
				w->timer = 0 ;
				if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;	/* -1 a short hop, 0 a jump, +1 a super jump */
				else pl_char_set( w, 0, 17 ) ;
			}
		} else {
			w->routine_3 = 2 ;
			w->timer = 0 ;
			if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;
			else pl_char_set( w, 0, 17 ) ;
		}
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		return ;
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 = 1 ;
		w->pl_atck_flag = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl_mv037( PLAYER_WORK *w )
{
	w->routine_3 = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	w->unk_4aa = 0 ;
	w->dir = w->em_dir ;
	w->no_catch_cnt = 8 ;
	w->pl_stand_flag = 0 ;
	if( w->small_jump_flag == 1 ) w->timer = 6 ;
	else if( w->pl_type == PL_ZANGIEF || w->pl_type == PL_HONDA || w->pl_type == PL_RAIDEN ) w->timer = 5 ;
	else w->timer = 2 ;
	pl_char_set( w, 0, 16 ) ;
	pl_jump_rate( w ) ;
}

static void pl_mv038( PLAYER_WORK *w )
{
	pl_to_ochi( w ) ;
}

static void pl_mv039( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 = 1 ;
		w->pl_stand_flag = 0 ;
		w->no_catch_cnt = 0 ;
		w->jump_flag = 1 ;
		w->j_grd_disable = 0 ;
		w->rate_x = w->rate_x * 15 / 10 ;
		w->rate_gx = w->rate_gx * 15 / 10 ;
		if( w->dir == 0 ) w->rate_y = w->rate_y * 115 / 100 ;
		if( w->dir == 1 ) pl_char_set( w, 0, 19 ) ;
		else if( w->dir == -1 ) pl_char_set( w, 0, 20 ) ;
		else pl_char_set( w, 0, 18 ) ;
		ef_zanzo_set( w, 1 ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	} else pl_char_move( w ) ;
}

static void pl_mv03a( PLAYER_WORK *w )
{
	w->routine_3 = 9 ;
	w->chr_dir = w->pl_chr_dir ;
	w->unk_4aa = 0 ;
	w->dir = w->em_dir ;
	w->no_catch_cnt = 8 ;
	w->pl_stand_flag = 0 ;
	w->sjump_flag = 1 ;
	if( w->small_jump_flag == 1 ) w->timer = 6 ;
	else if( w->pl_type == PL_ZANGIEF || w->pl_type == PL_HONDA || w->pl_type == PL_RAIDEN ) w->timer = 5 ;
	else w->timer = 2 ;
	pl_char_set( w, 0, 16 ) ;
	pl_jump_rate( w ) ;
}

/*==============================================================*/
/*	routine_2 4: crouching										*/
/*==============================================================*/
static void pl_mv04( PLAYER_WORK *w )
{
	static void ( *pl_mv04_tbl[] )( PLAYER_WORK *w ) = { pl_mv040, pl_mv041 } ;

	w->ukemi_disable = 0 ;
	pl_mv04_tbl[w->routine_3]( w ) ;
}

static void pl_mv040( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag != 0 ){
		if( w->cg_end_flag < 0 ){
			if( w->pl_stand_flag != 0 ) pl_to_sit( w ) ;
			else pl_to_normal( w ) ;
			return ;
		}
		pl_char_move( w ) ;
		return ;
	}
	if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( pl_fdash_ck( w ) == 1 ){
		pl_fdash_set( w ) ;
		return ;
	} else if( pl_bdash_ck( w ) == 1 ){
		pl_bdash_set( w ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, ( Uint8 )w->cg_type + 13 ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl_mv041( PLAYER_WORK *w )
{
	if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( pl_fdash_ck( w ) == 1 ){
		pl_fdash_set( w ) ;
		return ;
	} else if( pl_bdash_ck( w ) == 1 ){
		pl_bdash_set( w ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 0 ){
		w->routine_3 = 0 ;
		pl_char_set( w, 0, ( Uint8 )w->cg_type + 10 ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 5: in the air, each fighter's own					*/
/*==============================================================*/
void pl_mv05( PLAYER_WORK *w )
{
	w->ukemi_disable = 0 ;
	if( w->esc_cancel_cnt != 0 ){
		w->esc_cancel_cnt -- ;
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		}
		if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		}
	}
	if( w->cancel_flag ) w->cancel_flag -- ;
	if( w->sp_cancel_flag != 0 ) w->sp_cancel_flag -- ;
#ifndef CVS2_REV2
	pl_mv05_jmp[w->pl_type]( w ) ;
#endif
	if( w->jump_flag == 0 ){
		if( pl_touroku( w ) == 1 ){
			w->routine_3 = 0 ;
			w->chain_flag = 1 ;
			w->pl_touroku_flag = 1 ;
			pl_atck_set( w ) ;
#ifdef CVS2_REV2
			touroku_nando( w ) ;
			oricom_atck_ck( w ) ;
			return ;
#else
			touroku_nando( w ) ;
#endif
		}
#ifdef CVS2_REV2
		/* on the Dreamcast the fighter's own normal runs only when no chain starts */
		else pl_mv05_jmp[w->pl_type]( w ) ;
#endif
	} else if( w->atck_status >= 2 && pl_touroku( w ) == 1 ){
		w->chain_flag = 1 ;
		w->pl_touroku_flag = 1 ;
		pl_jatck_set( w ) ;
		touroku_nando( w ) ;
	}
#ifdef CVS2_REV2
	else pl_mv05_jmp[w->pl_type]( w ) ;
#endif
	oricom_atck_ck( w ) ;
}

int nml_05_ck( PLAYER_WORK *w )
{
	if( w->jump_flag == 0 ){
		if( w->pl_sp_buff.on & KEY_BUTTON ){
			if( w->atck_kind == 0 ){
				switch( w->atck_level ){
				case 0 :
					if( w->pl_sp_buff.on & KEY_LP ) nml_05_end( w ) ;
					break ;
				case 1 :
					if( w->pl_sp_buff.on & KEY_MP ) nml_05_end( w ) ;
					break ;
				case 2 :
					if( w->pl_sp_buff.on & KEY_HP ) nml_05_end( w ) ;
					break ;
				}
			} else {
				switch( w->atck_level ){
				case 0 :
					if( w->pl_sp_buff.on & KEY_LK ) nml_05_end( w ) ;
					break ;
				case 1 :
					if( w->pl_sp_buff.on & KEY_MK ) nml_05_end( w ) ;
					break ;
				case 2 :
					if( w->pl_sp_buff.on & KEY_HK ) nml_05_end( w ) ;
					break ;
				}
			}
		}
		return 1 ;
	}
	return 0 ;
}

static void nml_05_end( PLAYER_WORK *w )
{
	if( w->pl_stand_flag ) pl_to_sit( w ) ;
	else pl_to_normal( w ) ;
}

/*==============================================================*/
/*	routine_2 6: guarding										*/
/*==============================================================*/
static void pl_mv06( PLAYER_WORK *w )
{
	static void ( *pl_mv06_jmp[] )( PLAYER_WORK *w ) = {
		pl_mv060, pl_mv061, pl_mv062, pl_mv063, pl_mv064,
	} ;

	w->ukemi_disable = 0 ;
	pl_mv06_jmp[w->routine_3]( w ) ;
}

static void pl_mv060( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( Sys->time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		if( em_guard_ck( w ) == 1 ){
			if( em->sit_grd_req == 0 && ( em->jump_flag != 0 || !em->pl_stand_flag ) ){
				w->chr_dir = w->pl_chr_dir ;
				pl_char_move( w ) ;
				return ;
			}
			w->routine_3 = 2 ;
			w->pl_stand_flag = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 25 ) ;
			return ;
		}
		pl_to_normal( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 0 ){
		w->routine_3 ++ ;
		if( w->pl_chr_dir != w->chr_dir ) w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 23 ) ;
		return ;
	} else if( w->pl_sw_buff.new & KEY_DOWN ){
		w->routine_3 = 2 ;
		w->pl_stand_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 25 ) ;
		return ;
	} else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_move( w ) ;
	}
}

static void pl_mv061( PLAYER_WORK *w )
{
	/* the player's checks end with the CPU's, written in each arm */
	if( w->pl_enemy_flag == 0 ){
		if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			w->routine_3 = 0 ;
			w->pl_stand_flag = 0 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 22 ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ){
			pl_to_normal( w ) ;
			return ;
		} else {
			w->chr_dir = w->pl_chr_dir ;
			pl_char_move( w ) ;
			return ;
		}
	} else if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	} else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_move( w ) ;
	}
}

static void pl_mv062( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( Sys->time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		if( em_guard_ck( w ) == 1 ){
			if( em->sit_grd_req || ( em->pl_stand_flag != 0 && !em->jump_flag ) ){
				w->chr_dir = w->pl_chr_dir ;
				pl_char_move( w ) ;
				return ;
			}
			w->routine_3 = 0 ;
			w->pl_stand_flag = 0 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 22 ) ;
			return ;
		}
		pl_to_sit( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 0 ){
		w->routine_3 ++ ;
		if( w->pl_chr_dir != w->chr_dir ) w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 26 ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 0 ){
		w->routine_3 = 0 ;
		w->pl_stand_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 22 ) ;

	} else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_move( w ) ;
	}
}

static void pl_mv063( PLAYER_WORK *w )
{
	/* the player's checks end with the CPU's, written in each arm */
	if( w->pl_enemy_flag == 0 ){
		if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			w->routine_3 = 2 ;
			w->pl_stand_flag = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 25 ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ){
			pl_to_sit( w ) ;
			return ;
		} else {
			w->chr_dir = w->pl_chr_dir ;
			pl_char_move( w ) ;
			return ;
		}
	} else if( w->cg_end_flag < 0 ){
		pl_to_sit( w ) ;
		return ;
	} else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_move( w ) ;
	}
}

static void pl_mv064( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->chr_dir = w->pl_chr_dir ;
	w->pl_stand_flag = 0 ;
	if( em->sit_grd_req ){
		w->pl_stand_flag = 1 ;
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 24 ) ;
	} else if( em->jump_flag == 0 && em->pl_stand_flag ){
		w->routine_3 = 2 ;
		w->pl_stand_flag = 1 ;
		pl_char_set( w, 0, 24 ) ;
	} else {
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 21 ) ;
	}
}

/*==============================================================*/
/*	routine_2 7 and 8: each fighter's own moves					*/
/*==============================================================*/
static void pl_mv08( PLAYER_WORK *w )
{
	w->ukemi_disable = 1 ;
	w->pl_rensya_flag = 0 ;
	w->pl_damage_flag = 0 ;
	if( w->pl_enemy_flag == 0 ){
		pl_sp_atck_tbl[w->pl_type]( w ) ;
		oricom_atck_ck( w ) ;
	} else {
		pl_cpu_sp_atck_tbl[w->pl_type]( w ) ;
	}
}

/*==============================================================*/
/*	routine_2 9														*/
/*==============================================================*/
static void pl_mv09( PLAYER_WORK *w )
{
	w->ukemi_disable = 1 ;
	rate_dash( w ) ;
}

/*==============================================================*/
/*	routine_2 10													*/
/*==============================================================*/
static void pl_mv0A( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	em->pl_oshi_prio = 1 ;
	w->ukemi_disable = 1 ;
	if( w->cancel_flag ) w->cancel_flag -- ;
	if( w->sp_cancel_flag != 0 ) w->sp_cancel_flag -- ;
	rate_escape( w ) ;
}

/*==============================================================*/
/*	routine_2 11													*/
/*==============================================================*/
static void pl_mv0B( PLAYER_WORK *w )
{
	static void ( *pl_mv0B_tbl[] )( PLAYER_WORK *w ) = {
		pl_mv0B0, pl_mv0B1, pl_mv0B2,
	} ;

	w->ukemi_disable = 1 ;
	pl_mv0B_tbl[w->routine_3]( w ) ;
}

static void pl_mv0B0( PLAYER_WORK *w )
{
	if( ( w->pl_sw_buff.new & ( KEY_HP | KEY_HK ) ) != ( KEY_HP | KEY_HK ) || Sys->time_over_flag != 0 || Sys->game_demo_flag != 0 || Sys->here_busy_flag != 0 || w->win_flag != 0
	 || sp_gauge_up( w ) == 1 ){
		w->routine_3 ++ ;
		w->timer0 = 4 ;
	}
	pl_char_move( w ) ;
}

static void pl_mv0B1( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		pl_vc_stop( w ) ;
		pl_kiai_off_sd( w ) ;
		pl_to_normal( w ) ;
		pl_char_set( w, 0, 40 ) ;
		w->routine_3 ++ ;
	} else {
		pl_char_move( w ) ;
	}
}

static void pl_mv0B2( PLAYER_WORK *w )
{
	if( sp_gauge_up( w ) == 1 ){
		w->routine_3 = 1 ;
		w->timer0 = 4 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*	routine_2 12													*/
/*==============================================================*/
static void pl_mv0C( PLAYER_WORK *w )
{
	static void ( *pl_mv0C_tbl[] )( PLAYER_WORK *w ) = { pl_mv0C0, pl_mv0C1, pl_mv0C2 } ;

	w->ukemi_disable = 1 ;
	pl_mv0C_tbl[w->routine_3]( w ) ;
}

static void pl_mv0C0( PLAYER_WORK *w )
{
	Sint32 spd ;

	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->chr_dir = w->pl_chr_dir ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->dm_elem = 0 ;
		w->jump_flag = 0 ;
		w->muteki_flag = 0 ;
		w->muteki_timer = 16 ;
		w->no_hit_back = 1 ;
		w->rate_x = -0x40000 ;
		w->rate_y = spd = 0 ;
		w->rate_gx = spd ;
		w->rate_gy = spd ;
		rate_x_dir( w ) ;
		pl_down_vc( w ) ;
		pl_char_set( w, 0, 62 ) ;
	}
	pl_char_move( w ) ;
}

static void pl_mv0C1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->pl_stand_flag = 0 ;
		w->muteki_timer = 0 ;
		w->muteki_flag = 0 ;
		w->timer0 = 6 ;
	} else {
		pl_char_move( w ) ;
		if( w->cg_type == 0 ) w->xyz.x.l += w->rate_x ;
		else {
			if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl_mv0C2( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ) move1_exit_set( w ) ;
}

/*==============================================================*/
/*	routine_2 13: an attack's end									*/
/*==============================================================*/
static void pl_mv0D( PLAYER_WORK *w )
{
	static void ( *pl_mv0D_tbl[] )( PLAYER_WORK *w ) = { pl_mv0D0 } ;

	w->ukemi_disable = 0 ;
	pl_mv0D_tbl[w->routine_3]( w ) ;
}

static void pl_mv0D0( PLAYER_WORK *w )
{
	Uint16	chain_sw_buffer ;
	Sint8	sjump_buff ;

	pl_char_move( w ) ;
	w->blocking_now = 0 ;
	w->chain_sw = w->chain_sw | w->pl_sw_buff.on | ( w->pl_sw_buff.new & KEY_LEVER ) ;
	cmd_PP_check( w ) ;
	cmd_KK_check( w ) ;
	cmd_PPP_check( w ) ;
	cmd_KKK_check( w ) ;
	cmd_LL_check( w ) ;
	cmd_MM_check( w ) ;
	cmd_HH_check( w ) ;
	if( -- w->timer > 0 ) return ;
	chain_sw_buffer = w->chain_sw ;
	if( w->jump_flag == 0 ){
		sjump_buff = w->sjump_flag ;
		if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
		w->sjump_flag = sjump_buff ;
		pl_special_ck( w ) ;
		if( w->routine_2 ){
			nml_tbl[w->routine_2]( w ) ;
			return ;
		}
		w->chain_sw = chain_sw_buffer ;
		if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else if( w->pl_enemy_flag == 0 ){
			if( pl_escape_ck( w ) == 1 ){
				pl_escape_set( w ) ;
				return ;
			} else if( sp_gauge_up_ck( w ) == 1 ){
				sp_gauge_up_set( w ) ;
				return ;
			} else if( block_nage_ck( w ) == 1 ){
				pl_nage_set( w ) ;
				return ;
			} else if( block_atck_ck( w ) == 1 ){
				pl_atck_set( w ) ;
				return ;
			} else if( pl_swalk_ck( w ) == 1 ){
				pl_swalk_set( w ) ;
				return ;
			} else if( pl_sit_ck( w ) == 1 ){
				pl_sit_set( w ) ;
				return ;
			} else if( pl_jump_ck( w ) == 1 ){
				pl_jump_set( w ) ;
				return ;
			} else if( pl_guard_ck( w ) == 1 ){
				pl_guard_set( w ) ;
				return ;
			} else if( pl_walk_ck( w ) == 1 ){
				pl_walk_set( w ) ;
				return ;
			} else if( pl_fdash_ck( w ) == 1 ){
				pl_fdash_set( w ) ;
				return ;
			} else if( pl_bdash_ck( w ) == 1 ){
				pl_bdash_set( w ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
		return ;
	} else {
		pl_to_ochi( w ) ;
		w->routine_3 = 1 ;
		if( w->pl_enemy_flag == 0 ){
			pl_special_ck( w ) ;
			if( w->routine_2 != 3 || w->routine_3 != 1 ){
				nml_tbl[w->routine_2]( w ) ;
				return ;
			}
			w->chain_sw = chain_sw_buffer ;
			if( block_nage_ck( w ) == 1 ){
				pl_nage_set( w ) ;
				return ;
			} else if( block_atck_ck( w ) == 1 ){
				pl_jatck_set( w ) ;
				return ;
			} else if( pl_guard_ck( w ) == 1 ){
				pl_guard_set( w ) ;
				return ;
			} else if( pl_delta_ck( w ) == 1 ){
				pl_delta_set( w ) ;
				return ;
			}
		} else if( em_jatck_ck( w ) != 1 ){
			if( em_delta_ck( w ) == 1 ){
				pl_delta_set( w ) ;
				return ;
			}
		} else return ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 14													*/
/*==============================================================*/
static void pl_mv0E( PLAYER_WORK *w )
{
	static void ( *pl_mv0E_tbl[] )( PLAYER_WORK *w ) = {
		pl_mv0E0, pl_mv0E1, pl_mv0E2, pl_mv0E3, pl_atck_move,
	} ;

	w->ukemi_disable = 1 ;
	pl_mv0E_tbl[w->routine_3]( w ) ;
}

static void pl_mv0E0( PLAYER_WORK *w )
{
	w->hit_muteki_timer = 3 ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 28 ;
		w->timer1 = 15 ;
	}
}

static void pl_mv0E1( PLAYER_WORK *w )
{
	w->hit_muteki_timer = 3 ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 10 ;
		pl_mv0E3_exit_set( w ) ;
		return ;
	}
	if( w->timer1 == 0 ){
		if( pl_atck_ck( w ) == 1 ) sake_atck_set( w ) ;
	} else {
		w->timer1 -- ;
		if( w->timer1 ) return ;
		else if( w->pl_enemy_flag == 0 ){
			if( pl_atck_ck( w ) == 1 ) sake_atck_set( w ) ;
		} else if( ( Rnd() & 63 ) < w->pl_nando ) sake_atck_set( w ) ;
	}
}

static void pl_mv0E2( PLAYER_WORK *w )
{
	w->hit_muteki_timer = 3 ;
	if( w->pl_enemy_flag != 0 ) pl_mv0E3_exit_set( w ) ;
	else if( ( w->pl_sw_buff.new & ( KEY_LP | KEY_LK ) ) == 0 ) pl_mv0E3_exit_set( w ) ;
	else if( -- w->timer0 <= 0 ) pl_mv0E3_exit_set( w ) ;
}

static void pl_mv0E3( PLAYER_WORK *w )
{
	w->hit_muteki_timer = 3 ;
	pl_char_move( w ) ;
	if( -- w->timer0 > 0 ) return ;
	w->hit_muteki_timer = 0 ;
	if( w->pl_enemy_flag ){
		if( em_guard_ck( w ) == 1 ){
			em_guard_set( w ) ;
			return ;
		} else if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
		return ;
	} else if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( pl_fdash_ck( w ) == 1 ){
		pl_fdash_set( w ) ;
		return ;
	} else if( pl_bdash_ck( w ) == 1 ){
		pl_bdash_set( w ) ;
		return ;
	} else if( ( w->pl_sw_buff.new & KEY_DOWN ) == 0 ) pl_to_normal( w ) ;
	else pl_to_sit( w ) ;
}

static void pl_mv0E3_exit_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->cg_ctr = 1 ;
	w->timer0 = 5 ;
	pl_mv0E3( w ) ;
}

/*==============================================================*/
/*	routine_2 15													*/
/*==============================================================*/
static void pl_mv0F( PLAYER_WORK *w )
{
	static void ( *pl_mv0F_tbl[] )( PLAYER_WORK *w ) = { pl_mv0F0, pl_mv0F1, pl_mv0F2 } ;

	w->ukemi_disable = 1 ;
	pl_mv0F_tbl[w->routine_3]( w ) ;
}

static void pl_mv0F0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->jump_flag == 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 67 ) ;
	} else {
		pl_char_set( w, 0, 68 ) ;
	}
}

static void pl_mv0F1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		w->timer0 = 28 ;
		pl_oricom_ef( w, 0, 64 ) ;
		pl_sd_stop( w ) ;
	}
}

static void pl_mv0F2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( -- w->timer0 >= 0 ) return ;
	if( w->jump_flag == 0 ){
		pl_to_normal( w ) ;
	} else {
		pl_to_ochi( w ) ;
		w->routine_3 = 1 ;
	}
	w->pl_special_req = 0 ;
	w->ori_muteki_timer = 14 ;
	em->hs_timer2 = 6 ;
	super_calc( w, 72 ) ;
	ef_zanzo_set( w, 5 ) ;
	w->oricom_flag = w->sp_gauge ;
	w->oricom_timer = 3 ;
}

/*==============================================================*/
/*	routine_2 16													*/
/*==============================================================*/
static void pl_mv10( PLAYER_WORK *w )
{
	w->ukemi_disable = 1 ;
	if( w->pl_type == PL_MORRIGAN ) rate0e_run( w ) ;
	else rate_run( w ) ;
}

/*==============================================================*/
/*	routine_2 17													*/
/*==============================================================*/
static void pl_mv11( PLAYER_WORK *w )
{
#if defined( HOST_PORT ) && defined( TARGET_DC )
	static void ( *pl_mv11_tbl[] )( PLAYER_WORK *w ) = { pl_mv110, pl_mv111, pl_mv112, snap_charge } ;	/* the last a snapback's start (pl_main.c) */
#else
	static void ( *pl_mv11_tbl[] )( PLAYER_WORK *w ) = { pl_mv110, pl_mv111, pl_mv112 } ;
#endif

	w->ukemi_disable = 1 ;
	pl_mv11_tbl[w->routine_3]( w ) ;
}

static void pl_mv110( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 7 ;
	pl_char_move( w ) ;
}

static void pl_mv111( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		pl_n_max_sd( w ) ;
		pl_adv_vc( w ) ;
		w->power_up_flag = 900 ;
		super_calc( w, -72 ) ;
		ef_power_max_set( w, 0, 48 ) ;
	}
}

static void pl_mv112( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		pl_to_normal( w ) ;
		pl_char_set( w, 0, 70 ) ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*	routine_2 18													*/
/*==============================================================*/
static void pl_mv12( PLAYER_WORK *w )
{
	static void ( *pl_mv12_tbl[] )( PLAYER_WORK *w ) = { pl_mv120 } ;

	w->ukemi_disable = 0 ;
	w->no_catch_cnt = 6 ;
	pl_mv12_tbl[w->routine_3]( w ) ;
}

static void pl_mv120( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->jd_nml_ng = 0 ;
	w->jd_sit_ng = 0 ;
	w->jd_jmp_ng = 0 ;
	if( w->jump_flag == 0 ){
		if( hit_back_sub( w, 1 ) != 1 ) return ;
		if( w->pl_enemy_flag ){
			w->em_r_no_1 = 0 ;
			w->em_r_no_2 = 0 ;
			w->em_r_no_3 = 0 ;
			w->pl_damage_flag = 0 ;
			w->muteki_flag = 0 ;
			if( w->em_tbl_status ) enemy_reset( w ) ;
			if( em_guard_ck( w ) == 1 ){
				em_guard_set( w ) ;
				return ;
			} else if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
			else pl_to_sit( w ) ;
			return ;
		}
		if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
		pl_special_ck( w ) ;
		if( w->routine_2 ){
			nml_tbl[w->routine_2]( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_guard_ck2( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		}
		pl_char_move( w ) ;
		return ;
	} else {
		pl_to_ochi( w ) ;
		w->routine_3 = 1 ;
		if( w->pl_enemy_flag == 0 ){
			pl_special_ck( w ) ;
			if( w->routine_2 != 3 || w->routine_3 != 1 ){
				nml_tbl[w->routine_2]( w ) ;
				return ;
			}
			if( pl_nage_ck( w ) == 1 ){
				pl_nage_set( w ) ;
				return ;
			} else if( pl_atck_ck( w ) == 1 ){
				pl_jatck_set( w ) ;
				return ;
			} else if( pl_guard_ck( w ) == 1 ){
				pl_guard_set( w ) ;
				return ;
			} else if( pl_delta_ck( w ) == 1 ){
				pl_delta_set( w ) ;
				return ;
			}
		} else if( em_jatck_ck( w ) != 1 ){
			if( em_delta_ck( w ) == 1 ){
				pl_delta_set( w ) ;
				return ;
			}
		} else return ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 19													*/
/*==============================================================*/
static void pl_mv13( PLAYER_WORK *w )
{
	static void ( *pl_mv13_tbl[] )( PLAYER_WORK *w ) = { pl_mv130, pl_mv131, rate_escape0, rate_escape1 } ;

	w->ukemi_disable = 1 ;
	pl_mv13_tbl[w->routine_3]( w ) ;
}

static void pl_mv130( PLAYER_WORK *w )
{
	if( w->dir == -1 ){
		pl_bdash_set( w ) ;
		ef_zanzo_set( w, 9 ) ;
	} else {
		w->muteki_flag = 0 ;
		w->routine_3 ++ ;
		ef_zanzo_set( w, 10 ) ;
		w->hit_muteki_timer = 27 ;
		pl_escape_vc( w ) ;
		pl_char_set( w, 0, 30 ) ;
	}
}

static void pl_mv131( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	em->pl_oshi_prio = 1 ;
	rate_escape0( w ) ;
}

/****************************************************************/
/*			A fighter hit, by routine_2 (routine_1 1)			*/
/****************************************************************/
void pl_move1( PLAYER_WORK *w )
{
	static void ( *pl_move1_jmp[] )( PLAYER_WORK *w ) = { pl_move1_init, pl_move1_move, pl_move1_exit } ;

	pl_move1_jmp[w->routine_2]( w ) ;
	pl_range_ck( w ) ;
}

/*==============================================================*/
/*	routine_2 0: the hit's start									*/
/*==============================================================*/
static void pl_move1_init( PLAYER_WORK *w )
{
	static void ( *pl_dm_init_jmp[] )( PLAYER_WORK *w ) = { pl_dm_init0, pl_dm_init1, pl_dm_init2 } ;

	pl_dm_init_jmp[w->routine_3]( w ) ;
}

static void pl_dm_init0( PLAYER_WORK *w )
{
	static void ( *pl_dm_init0_jmp[] )( PLAYER_WORK *w ) = {
		dm_normal, dm_normal, dm_normal, dm_normal, dm_normal, dm_normal, dm_normal, dm_normal,
		dm_normal, dm_normal, dm_normal, dm_normal, dm_tobi, dm_down0, dm_down, dm_nage,
		dm_normal, dm_normal, dm_down, dm_fire, dm_fire, dm_dfire, dm_psy, dm_psy,
		dm_dpsy, dm_goro, dm_guru, dm_delec, dm_nage, dm_nage, dm_sleep, dm_guru,
		dm_sleep, dm_kuzure, dm_normal, dm_elec, dm_elec, dm_poison, dm_down0, dm_ranbu,
		dm_pois, dm_pois, dm_dpois, dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4,
		dm_land, dm_seiou,
	} ;

	w->routine_3 ++ ;
	if( w->pl_type == PL_VEGA ){
		PL08_LW( w )->claw_hit_flag = 1 ;
		PL08_LW( w )->mask_hit_flag = 1 ;
	}
	pl_dm_to_clr( w ) ;
	if( w->dam_type == -1 ){
		dm_grd_init( w ) ;
	} else {
		pl_dm_init0_jmp[w->dam_type]( w ) ;
	}
}

static void dm_normal( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_chr_dir_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_seiou( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_chr_dir_set( w ) ;
	pl_char_set( w, 1, 3 ) ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_tobi( PLAYER_WORK *w )
{
	w->dm_elem = 0 ;
	if( w->damage_new < 0 ){
		dm_down0( w ) ;
	} else {
		w->dam_r_no = 3 ;
		dm_chr_dir_set( w ) ;
		dm_down_init( w ) ;
	}
}

static void dm_down_init( PLAYER_WORK *w )
{
	w->jump_flag = -1 ;
	w->tobi_cnt ++ ;
	if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
}

static void dm_down( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_down_init( w ) ;
}

static void dm_down0( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( w->damage_vec > 15 ){
		dm_down_init( w ) ;
		return ;
	} else if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, dm_down0_tbl[w->damage_vec] ) ;
}

static void dm_vec0( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 36 ) ;
}

static void dm_vec1( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 37 ) ;
}

static void dm_vec2( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 39 ) ;
}

static void dm_vec3( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 41 ) ;
}

static void dm_vec4( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 42 ) ;
}

static void dm_land( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	w->jump_flag = 0 ;
	land_pos_set( w ) ;
	dm_chr_dir_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_nage( PLAYER_WORK *w )
{
	dm_down( w ) ;
}

static void fire_set( PLAYER_WORK *w )
{
	w->dm_elem = 1 ;
	ef_fire_set( w, 1 ) ;
}

static void elec_set( PLAYER_WORK *w )
{
	w->dm_elem = 3 ;
	ef_fire_set( w, 3 ) ;
}

static void psyco_set( PLAYER_WORK *w )
{
	w->dm_elem = 2 ;
	ef_fire_set( w, 2 ) ;
}

static void poison_set( PLAYER_WORK *w )
{
	w->dm_elem = 4 ;
	ef_fire_set( w, 3 ) ;
}

static void dm_fire( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_chr_dir_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	fire_set( w ) ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_dfire( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	fire_set( w ) ;
	dm_down_init( w ) ;
}

static void dm_psy( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_chr_dir_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	psyco_set( w ) ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_dpsy( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	psyco_set( w ) ;
	dm_down_init( w ) ;
}

static void dm_delec( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	elec_set( w ) ;
	dm_down_init( w ) ;
}

static void dm_elec( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_chr_dir_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	elec_set( w ) ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_dpois( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	poison_set( w ) ;
	dm_down_init( w ) ;
}

static void dm_pois( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_chr_dir_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	poison_set( w ) ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_poison( PLAYER_WORK *w )
{
	w->dam_r_no = 9 ;
	dm_chr_dir_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	psyco_set( w ) ;
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_goro( PLAYER_WORK *w )
{
	w->dam_r_no = 5 ;
	dm_down_init( w ) ;
}

static void dm_guru( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_down_init( w ) ;
}

void dm_air_6_set( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
	pl_char_set( w, 1, 6 ) ;
}

static void dm_kuzure( PLAYER_WORK *w )
{
	w->dam_r_no = 8 ;
	w->dm_elem = 0 ;
	dm_chr_dir_set( w ) ;
	w->hs_timer = 0 ;
	w->hs_timer2 = 0 ;
	w->muteki_flag = 1 ;
	pl_char_set( w, 1, 47 ) ;
}

static void dm_sleep( PLAYER_WORK *w )
{
	w->dam_r_no = 7 ;
	w->jump_flag = 0 ;
	if( w->damage_new > 0 ) w->pl_sleep_flag = 1 ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
}

static void dm_ranbu( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->dam_r_no = 0 ;
	w->dm_elem = 0 ;
	if( em->routine_0 == 1 && em->routine_1 == 1 ){
		w->dam_type = 13 ;
		w->down_flag = 1 ;
		dm_tobi( w ) ;
		return ;
	}
	w->jump_flag = 0 ;
	if( w->head_dist < w->body_dist ) pl_char_set( w, 1, 3 ) ;
	else pl_char_set( w, 1, 6 ) ;
}

static void dm_grd_init( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 = 2 ;
	dm_chr_dir_set( w ) ;
	if( w->jump_flag == 0 ){
		w->dam_r_no = 1 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		if( w->guard_point < 0 ){
			dm_grd_piyo( w ) ;
			return ;
		} else if( w->pl_enemy_flag == 0 ){
			if( !w->pl_stand_flag ) pl_char_set( w, 1, 12 ) ;
			else pl_char_set( w, 1, 15 ) ;
			return ;
		}
		if( em->sit_grd_req == 0 && ( em->jump_flag != 0 || em->pl_stand_flag == 0 ) ){
			w->pl_stand_flag = 0 ;
			pl_char_set( w, 1, 12 ) ;
		} else {
			w->pl_stand_flag = 1 ;
			pl_char_set( w, 1, 15 ) ;
		}
		/* the CPU's arm ends with the check after the if, written out */
		if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
		return ;
	} else {
		w->dam_r_no = 2 ;
		w->jump_flag = -1 ;
		w->no_catch_cnt = 10 ;
		if( w->guard_point < 0 ){
			dm_grd_piyo( w ) ;
			return ;
		} else pl_char_set( w, 1, 18 ) ;
	}
	if( w->hs_timer == 0 && w->hs_timer2 == 0 ) pl_dm_init1( w ) ;
}

static void dm_grd_piyo( PLAYER_WORK *w )
{
	gc_init( w ) ;
	w->stun_point = 0 ;
	w->pl_piyo_ctr = 0 ;
	w->grd_disable = 60 ;
	w->timer0 = 0 ;
	if( w->jump_flag ) pl_char_set( w, 1, 18 ) ;
	else if( w->pl_stand_flag == 0 ) pl_char_set( w, 1, 12 ) ;
	else pl_char_set( w, 1, 15 ) ;
}

static void pl_dm_init1( PLAYER_WORK *w )
{
	if( w->hs_timer > 0 ) w->hs_timer -- ;
	if( w->hs_timer2 > 0 ) w->hs_timer2 -- ;
	if( w->hs_timer <= 0 && w->hs_timer2 <= 0 ){
		w->routine_2 ++ ;
		w->routine_3 = 0 ;
		w->hs_timer = 0 ;
		w->hs_timer2 = 0 ;
		pl_move1_move( w ) ;
		return ;
	}
	if( w->dam_r_no != 1 ){
		w->pl_yure_x = pl_yure_tbl[w->hs_timer] ;
		if( w->shock == 0 ) w->pl_yure_x = -w->pl_yure_x ;
		hs_char_move( w ) ;
	}
}

static void pl_dm_init2( PLAYER_WORK *w )
{
	if( -- w->hs_timer < 0 && -- w->hs_timer2 < 0 ){
		w->routine_2 ++ ;
		w->routine_3 = 0 ;
		w->hs_timer = 0 ;
		w->hs_timer2 = 0 ;
		pl_move1_move( w ) ;
	}
	else {
#ifdef CVS2_REV2
		if( w->hs_timer < 0 ) w->hs_timer = 0 ;
		if( w->hs_timer2 < 0 ) w->hs_timer2 = 0 ;
#endif
		if( w->dam_r_no != 1 ){
			w->pl_yure_x = pl_yure_tbl[w->hs_timer] ;
			if( w->shock == 0 ) w->pl_yure_x = -w->pl_yure_x ;
			hs_char_move( w ) ;
		}
	}
}

/*==============================================================*/
/*	routine_2 1: by the kind of the reaction						*/
/*==============================================================*/
static void pl_move1_move( PLAYER_WORK *w )
{
	static void ( *damage_jmp_tbl[] )( PLAYER_WORK *w ) = {
		damage0, damage1, damage2, damage3, damage4,
		damage5, damage6, damage7, damage8, damage9,
	} ;

	if( w->hs_timer != 0 || w->hs_timer2 != 0 ){
		if( w->hs_timer2 != 0 ) w->hs_timer2 -- ;
		else if( w->hs_timer != 0 ){
			hs_char_move( w ) ;
			w->hs_timer -- ;
		}
	} else damage_jmp_tbl[w->dam_r_no]( w ) ;
}

/*--------------------------------------------------------------*/
/*	kind 0: standing or crouching									*/
/*--------------------------------------------------------------*/
static void damage0( PLAYER_WORK *w )
{
	static void ( *dm0_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm00, pl_dm01, pl_dm02, pl_dm03 } ;

	dm0_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_dm01( w ) ;
}

static void pl_dm01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( hit_back_sub( w, 0 ) == 1 ){
		if( w->dam_type == 49 ){
			if( w->damage_new >= 0 ) dm_kuzure( w ) ;
			else {
				w->routine_3 = 3 ;
				pl_char_set( w, 1, 48 ) ;
			}
		} else {
			w->dm_elem = 0 ;
			if( w->xyz.y.w.h != w->land_pos ){
				w->routine_0 = 1 ;
				w->routine_1 = 1 ;
				w->routine_2 = 1 ;
				w->routine_3 = 0 ;
				w->dam_type = 13 ;
				dm_down0( w ) ;
			} else w->routine_3 ++ ;
		}
	} else if( w->damage_new < 0 && w->dam_type == 34 ){
		w->routine_3 = 3 ;
		pl_char_set( w, 1, 48 ) ;
	}
}
static void pl_dm02( PLAYER_WORK *w )
{
	if( w->damage_new < 0 ){
		pl_sleep_set( w ) ;
		return ;
	}
	move1_exit_set( w ) ;
	w->down_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->pl_damage_flag = 0 ;
}

static void pl_dm03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) sleep_param_set( w ) ;
}

/*--------------------------------------------------------------*/
/*	kind 1: guarding												*/
/*--------------------------------------------------------------*/
static void damage1( PLAYER_WORK *w )
{
	static void ( *dm1_jmp_tbl[] )( PLAYER_WORK *w ) = {
		pl_dm10, pl_dm11, pl_dm12, pl_dm13, pl_dm14,
	} ;

	dm1_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dm_elem = 0 ;
	if( w->grd_disable == 0 ){
		pl_dm11( w ) ;
		return ;
	}
	w->routine_3 = 3 ;
	w->ukemi_disable = 1 ;
	pl_char_set( w, 1, !w->pl_stand_flag ? 43 : 44 ) ;
	pl_dm13( w ) ;
}

static void pl_dm11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( hit_back_sub( w, 1 ) == 1 ){
		w->routine_3 ++ ;
		w->chr_dir = ( w->shock ^ 1 ) & 1 ;
		pl_dm12( w ) ;
		return ;
	} else if( w->damage_new < 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->grd_disable != 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		if( !em->sit_grd_req && ( em->jump_flag != 0 || em->pl_stand_flag == 0 ) ){
			w->pl_stand_flag = 0 ;
			pl_char_set( w, 1, 12 ) ;
		} else {
			w->pl_stand_flag = 1 ;
			pl_char_set( w, 1, 15 ) ;
		}
		return ;
	} else if( ( w->pl_sp_buff.new & KEY_BACK ) == 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( ( w->pl_sp_buff.new & KEY_DOWN ) == 0 ){
		w->pl_stand_flag = 0 ;
		pl_char_set( w, 1, 12 ) ;
	} else {
		w->pl_stand_flag = 1 ;
		pl_char_set( w, 1, 15 ) ;
	}
}

int dm_up_ck( PLAYER_WORK *w )
{
	if( w->pl_sp_buff.new & KEY_UP ) return 1 ;
	return 0 ;
}

static void pl_dm12( PLAYER_WORK *w )
{
	if( w->damage_new < 0 ){
		pl_sleep_set( w ) ;
		return ;
	}
	move1_exit_set( w ) ;
	w->down_flag = 0 ;
	w->hit_back_flag = 0 ;
}

static void pl_dm13( PLAYER_WORK *w )
{
	if( w->grd_disable == 0 ){
		w->routine_3 = 2 ;
		w->hit_back_timer = 10 ;
	} else {
		pl_char_move( w ) ;
	}
}

static void pl_dm14( PLAYER_WORK *w )
{
	if( w->grd_disable == 0 ){
		w->routine_3 = 2 ;
		w->hit_back_timer = 10 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 2: guarding in the air										*/
/*--------------------------------------------------------------*/
static void damage2( PLAYER_WORK *w )
{
	static void ( *dm2_jmp_tbl[] )( PLAYER_WORK *w ) = {
		pl_dm20, pl_dm21, pl_dm22, pl_dm23, pl_dm24,
	} ;

	dm2_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm20( PLAYER_WORK *w )
{
	HIT_DATA *at_tbl = hit_keeper[w->pl_id] ;
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->dm_elem = 0 ;
	w->dir = -1 ;
	w->jump_flag = -1 ;
	if( w->grd_disable == 0 ){
		if( at_tbl->waz_kind == WAZA_NORMAL ){
			switch( em->atck_level ){
			case 0 :
				w->timer0 = 11 ;
				w->rate_x = -0x40000 ;
				w->rate_gx = 0 ;
				break ;
			case 1 :
				w->timer0 = 15 ;
				w->rate_x = -0x50000 ;
				w->rate_gx = 0 ;
				break ;
			case 2 :
				w->timer0 = 19 ;
				w->rate_x = -0x60000 ;
				w->rate_gx = 0 ;
				break ;
			default :
				w->timer0 = 19 ;
				w->rate_x = -0x60000 ;
				w->rate_gx = 0 ;
				break ;
			}
			rate_x_dir( w ) ;
		} else {
			w->timer0 = 19 ;
			w->rate_x = -0x60000 ;
			w->rate_gx = 0 ;
			rate_x_dir( w ) ;
		}
		w->rate_y = 0x10000 ;
		w->rate_gy = -0x6800 ;
		pl_dm21( w ) ;
		return ;
	}
	w->routine_3 = 3 ;
	w->timer0 = 19 ;
	w->rate_x = -0x60000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x10000 ;
	w->rate_gy = -0x6800 ;
	w->ukemi_disable = 1 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 1, 45 ) ;
	pl_dm23( w ) ;
}

static void pl_dm21( PLAYER_WORK *w )
{
	w->hit_back_flag = 0 ;
	if( w->kabe_flag && hit_back_sub( w, 1 ) == 1 ) w->routine_3 ++ ;
	pl_dm22( w ) ;
}

static void pl_dm22( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 2 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;	/* -1 a short hop, 0 a jump, +1 a super jump */
		else pl_char_set( w, 0, 17 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl_dm23( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_back_timer = 10 ;
	pl_dm24( w ) ;
}

static void pl_dm24( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 = 3 ;
		w->dam_r_no = 1 ;
		w->ukemi_disable = 1 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		w->pl_stand_flag = 1 ;
		w->grd_disable = 60 ;
		w->timer0 = 0 ;
		pl_char_set( w, 1, 35 ) ;
		pl_dm13( w ) ;
	} else pl_char_move( w ) ;
}

/*--------------------------------------------------------------*/
/*	kind 3: knocked into the air, to land on its feet				*/
/*--------------------------------------------------------------*/
static void damage3( PLAYER_WORK *w )
{
	static void ( *dm3_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm30, pl_dm31 } ;

	dm3_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->dm_elem = 0 ;
	dm_rate_set( w, 0 ) ;
	w->jump_flag = -1 ;
	w->cg_ctr = 1 ;
	pl_dm31( w ) ;
}

static void pl_dm31( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		land_pos_set( w ) ;
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
	}
	if( w->rate_y < 0 ){
		w->muteki_flag = 1 ;
		w->no_catch_cnt = 2 ;
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 4: knocked down											*/
/*--------------------------------------------------------------*/
static void damage4( PLAYER_WORK *w )
{
	static void ( *dm4_jmp_tbl[] )( PLAYER_WORK *w ) = {
		pl_dm40, pl_dm41, pl_dm42, pl_dm43, pl_dm44, pl_dm45,
	} ;

	dm4_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->hit_back_flag = 0 ;
	dm_rate_set( w, 0 ) ;
	w->jump_flag = -1 ;
	if( w->pl_piyo_flag != 0 && w->damage_new >= 0 ){
		w->ukemi_disable = 1 ;
		w->down_esc_disable = 1 ;
		ef_piyo_set( w ) ;
	}
	pl_dm41( w ) ;
}

static void pl_dm41( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 6 ;
		land_pos_set( w ) ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->dm_elem = 0 ;
		w->jump_flag = 0 ;
		if( w->damage_new > 0 ) w->pl_sleep_flag = 1 ;
		pl_dm0_sd( w ) ;
		ef_gr_hit_set( w, 0, 0 ) ;
		cam_shake_set( 0 ) ;
		pl_down1_sd( w ) ;
		pl_char_set( w, 1, 20 ) ;
	}
	pl_char_move( w ) ;
}

static void pl_dm42( PLAYER_WORK *w )
{
#if defined( HOST_PORT ) && defined( TARGET_DC )
	if( snap_slide( w ) ) return ;	/* snapped out: off along the floor (pl_main.c) */
#endif
	if( down_esc_ck( w ) == 1 ){
		down_esc_set( w ) ;
	} else {
		pl_char_move( w ) ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			w->jump_flag = -1 ;
			dm_rate_set( w, 1 ) ;
			pl_char_set( w, 1, 21 ) ;
		}
	}
}

static void pl_dm43( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 ++ ;
		if( w->damage_new >= 0 && w->pl_piyo_flag == 0 && w->down_delay_flag == 1 ){
#ifdef TARGET_DC
			switch( Sys->sit_up_type[w->pl_id] ){
			case 0:
#endif
			if( w->pl_enemy_flag == 0 ){
				if( ( w->pl_sw_buff.new & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) || ( w->pl_sw_buff.new & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP )
				 || ( w->pl_sw_buff.new & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) ){
					w->down_timer += 15 ;
					ef_zanzo_set( w, 4 ) ;
				}
			} else if( ( Rnd() & 63 ) < w->pl_nando && ( Rnd() & 1 ) == 0 ){
				w->down_timer += 15 ;
				ef_zanzo_set( w, 4 ) ;
			}
#ifdef TARGET_DC
				break ;
			case 1:
			case 2:
				break ;
			case 3:
				w->down_timer += 15 ;
				ef_zanzo_set( w, 4 ) ;
				break ;
			case 5:
			case 4:
				if( Rnd() & 1 ){
					w->down_timer += 15 ;
					ef_zanzo_set( w, 4 ) ;
				}
				break ;
			}
#endif
		}
		w->down_timer += 8 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_down2_sd( w ) ;
		pl_char_set( w, 1, 22 ) ;
	}
	pl_char_move( w ) ;
}

static void pl_dm44( PLAYER_WORK *w )
{
	if( -- w->down_timer <= 0 ){
		if( w->damage_new < 0 ){
			pl_sleep_set( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		w->pl_sleep_flag = 0 ;
		pl_char_set( w, 1, 25 ) ;
	} else {
		pl_char_move( w ) ;
	}
}

static void pl_dm45( PLAYER_WORK *w )
{
	/* the frames it stays down, picked at random */
	static const Sint16 down_timer_tbl[16] = {
		120, 120, 120, 120, 120, 180, 180, 180, 180, 180, 180, 180, 180, 180, 300, 300,
	} ;

	if( w->cg_end_flag < 0 ){
		if( w->pl_piyo_flag != 0 ){
			w->dam_r_no = 6 ;
			w->routine_3 = 0 ;
			w->pl_piyo_ctr = 0 ;
			w->stun_point = 0 ;
			w->pl_piyo_flag = 0 ;
			w->pl_stand_flag = 0 ;
			w->tobi_cnt = 0 ;
			w->muteki_flag = 0 ;
			w->ukemi_disable = 1 ;
			w->timer = down_timer_tbl[Rnd() & 15] ;
			w->timer += down_timer_add[w->pl_type] ;
			pl_char_set( w, 1, 26 ) ;
			pl_piyo_sd( w ) ;
			if( ( w->pl_type == PL_EVIL_RYU || w->pl_type == PL_OROCHI_IORI || w->pl_type == PL_SHIN_GOUKI || w->pl_type == PL_GOD_RUGAL ) && w->pl_enemy_flag ){
				move1_exit_set( w ) ;
				w->pl_stand_flag = 0 ;
				w->muteki_flag = 0 ;
				w->down_flag = 0 ;
				w->tobi_cnt = 0 ;
				w->hit_back_flag = 0 ;
				w->pl_damage_flag = 0 ;
				w->timer = 0 ;
				w->dm_elem = 0 ;
				pl_piyo_stop( w ) ;
			}
		} else {
			move1_exit_set( w ) ;
			w->down_flag = 0 ;
			w->hit_back_flag = 0 ;
			w->pl_damage_flag = 0 ;
			w->pl_stand_flag = 0 ;
			w->muteki_flag = 0 ;
		}
	}
	pl_char_move( w ) ;
}

/*--------------------------------------------------------------*/
/*	kind 5: knocked down to slide along the floor					*/
/*--------------------------------------------------------------*/
static void damage5( PLAYER_WORK *w )
{
	static void ( *dm5_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm40, pl_dm51, pl_dm52 } ;

	dm5_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm51( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->timer0 = 4 ;
		w->muteki_flag = 1 ;
		if( w->rate_x < 0 ){
			w->chr_dir = 1 ;
			w->rate_x = -0x60000 ;
		} else {
			w->chr_dir = 0 ;
			w->rate_x = 0x60000 ;
		}
		pl_char_set( w, 1, 31 ) ;
		return ;
	}
	if( w->rate_y < 0 ) pl_char_move( w ) ;
}

static void pl_dm52( PLAYER_WORK *w )
{
	w->xyz.x.l += w->rate_x ;
	if( w->cg_end_flag < 0 && -- w->timer0 == 0 ){
		if( w->damage_new < 0 ){
			pl_sleep_set( w ) ;
			return ;
		} else if( w->pl_piyo_flag != 0 ){
			w->dam_r_no = 4 ;
			w->routine_3 = 5 ;
			pl_char_set( w, 1, 25 ) ;
			return ;
		}
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		dm_chr_dir_set( w ) ;
		w->pl_stand_flag = 1 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 6: dizzy, till the time is mashed away						*/
/*--------------------------------------------------------------*/
static void damage6( PLAYER_WORK *w )
{
	int n ;

	if( Sys->time_over_flag == 0 || pl_win_ck( w ) == 0 ){
		n = lever_gacha_ck( w ) ;
		switch( n ){
		case 2 :
			pl_char_move( w ) ;
		case 1 :
			pl_char_move( w ) ;
			break ;
		case 3 :
			w->cg_ctr = 1 ;
			pl_char_move( w ) ;
			break ;
		}
		w->timer -= n ;
	}
	if( -- w->timer < 0 ){
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
		pl_piyo_stop( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static int lever_gacha_ck( PLAYER_WORK *w )
{
	Uint8 n = 0 ;

	if( w->pl_sw_buff.trg & KEY_LEVER ) n = 2 ;
	if( w->pl_sw_buff.on & KEY_BUTTON ) n ++ ;
	return n ;
}

/*--------------------------------------------------------------*/
/*	kind 7: crumpling to the floor									*/
/*--------------------------------------------------------------*/
static void damage7( PLAYER_WORK *w )
{
	static void ( *dm7_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm70, pl_dm71 } ;

	dm7_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 30 ;
	if( w->pl_piyo_flag != 0 && w->damage_new >= 0 ) ef_piyo_set( w ) ;
}

static void pl_dm71( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		if( w->damage_new >= 0 ){
			land_pos_set( w ) ;
			w->dam_r_no = 4 ;
			if( w->pl_piyo_flag == 0 ){
				w->routine_3 = 4 ;
				w->down_timer += 8 ;
				pl_char_set( w, 1, 27 ) ;
			} else {
				w->routine_3 = 5 ;
				pl_char_set( w, 1, 25 ) ;
			}
		} else {
			pl_sleep_set( w ) ;
		}
	} else {
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 8: to the end of its animation								*/
/*--------------------------------------------------------------*/
static void damage8( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 9: caught in a hold, till it is mashed out					*/
/*--------------------------------------------------------------*/
static void damage9( PLAYER_WORK *w )
{
	static void ( *dm9_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm90, pl_dm91 } ;

	dm9_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm90( PLAYER_WORK *w )
{
	if( hit_back_sub( w, 0 ) == 1 ){
		w->routine_3 ++ ;
		w->timer0 = 60 ;
	}
	pl_char_move( w ) ;
}

static void pl_dm91( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_enemy_flag ){
		w->pl_yure_timer = 2 ;
		if( ( Rnd() & 63 ) < w->pl_nando ) w->timer0 -= 3 ;
		if( ( Rnd() & 63 ) < w->pl_nando ) w->timer0 -= 1 ;
	} else if( w->pl_sw_buff.trg ){
		w->pl_yure_timer = 2 ;
		if( w->pl_sw_buff.trg & KEY_LEVER ) w->timer0 -= 3 ;
		if( w->pl_sw_buff.trg & KEY_BUTTON ) w->timer0 -= 1 ;
	}
	if( -- w->timer0 <= 0 ){
		w->timer0 = 60 ;
		catch_dm_calc( em, w->damage_pow ) ;
#ifdef TARGET_DC
		if( Sys->training && w->damage_new < 0 ) w->damage_new = 0 ;
#endif
		if( w->damage_new < 0 || Sys->time_over_flag != 0 || pl_win_ck( w ) == 1 || -- w->timer1 == 0 ){
			if( w->damage_new < 0 ) w->damage_new = -1 ;
			w->poison_dm_flag = 0 ;
			w->dm_elem = 0 ;
			w->routine_0 = 1 ;
			w->routine_1 = 1 ;
			w->routine_2 = 1 ;
			w->routine_3 = 0 ;
			w->dam_type = 24 ;
			dm_down0( w ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on to routine_2 2, its recovery */
static void move1_exit_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 1 ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->reversal_ok = 1 ;
}

/*==============================================================*/
/*	routine_2 2: its recovery, back to its free moves				*/
/*==============================================================*/
static void pl_move1_exit( PLAYER_WORK *w )
{
	w->no_catch_cnt = 6 ;
	w->dm_elem = 0 ;
	w->piyo_dis_flag = 0 ;
	w->dm_dm_cnt = 0 ;
	w->hs_timer = 0 ;
	w->hs_timer2 = 0 ;
	w->back_stop = 0 ;
	w->muteki_flag = 0 ;
	w->catch_dm_flag = 0 ;
	w->pl_damage_flag = 0 ;
	w->pl_piyo_flag = 0 ;
	w->poison_dm_flag = 0 ;
	dm_chr_dir_set( w ) ;
	vit_rcv_time_set( w ) ;
	auto_grd_time_set( w ) ;
	land_pos_set( w ) ;
	pl_to_clr( w ) ;
	if( w->pl_enemy_flag ){
		w->em_r_no_1 = 0 ;
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 0 ;
		w->pl_damage_flag = 0 ;
		w->muteki_flag = 0 ;
		w->reversal_ok = 0 ;
		if( w->em_tbl_status ) enemy_reset( w ) ;
		if( em_guard_ck( w ) == 1 ){
			em_guard_set( w ) ;
			return ;
		} else if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
		return ;
	}
	w->reversal_ok = 1 ;
	if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	}
	w->reversal_ok = 0 ;
	if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_guard_ck2( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( ( w->pl_sw_buff.new & KEY_DOWN ) == 0 ) pl_to_normal( w ) ;
	else pl_to_sit( w ) ;
}

/* it faces as it was hit, unless the opponent holds it */
static void dm_chr_dir_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->dm_chr_dir_fix == 0 ) w->chr_dir = w->pl_chr_dir ;
}

/* its speeds as it is knocked away, by the hit's strength */
void dm_rate_set( PLAYER_WORK *w, int no )
{
	const Sint32 *spd ;

	no = dm_spd_no_tbl[w->damage_vec * 2 + no] ;
	spd = dm_spd_tbl[no] ;
	if( w->shock == 0 ){
		w->rate_x = -spd[0] ;
		w->rate_gx = -spd[1] ;
	} else {
		w->rate_x = spd[0] ;
		w->rate_gx = spd[1] ;
	}
	w->rate_y = spd[2] ;
	w->rate_gy = spd[3] ;
}

/* beaten as it lies down */
static void pl_sleep_set( PLAYER_WORK *w )
{
	sleep_param_set( w ) ;
	pl_char_set( w, 1, 27 ) ;
}

static void sleep_param_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 6 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->pl_sleep_flag = 1 ;
}

/* pushed back by the hit, 1 once it has gone the whole way */
static int hit_back_sub( PLAYER_WORK *w, Sint8 hit_info )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *at_tbl = hit_keeper[w->pl_id] ;
	const Sint16 *tbl ;
	int i ;
	Sint16 hb_add ;

	w->hit_back_flag = 0 ;
	hit_info += w->damage_back * 2 ;
	i = dm_back_no_tbl[hit_info] ;
	tbl = dm_back_tbl[i] ;
	hb_add = tbl[w->hit_back_timer] ;
	if( em->oricom_flag != 0 && em->jump_flag == 0 && at_tbl->waz_kind == WAZA_NORMAL ){
		if( hb_add >= 0 ) hb_add = hb_add / 2 ;
	}
	if( hb_add >= 0 ){
		if( hb_add != 0 && ( w->hit_back_timer & 3 ) == 0 && w->jump_flag == 0 ) ef_back_dust_set( w ) ;
		w->hit_back_timer ++ ;
		w->hit_back_flag = 1 ;
		if( w->shock == 0 ) hb_add = -hb_add ;
		if( w->damage_new < 0 ) hb_add = hb_add * 2 ;
		if( w->back_stop == 0 ) w->xyz.x.w.h += hb_add ;
		else w->back_stop -- ;
		return 0 ;
	}
	return 1 ;
}

/* a hit's start: what the last one left cleared */
void pl_dm_to_clr( PLAYER_WORK *w )
{
	if( w->oricom_flag != 0 ){
		w->sp_gauge = w->oricom_flag / 2 ;
		w->oricom_flag = 0 ;
	}
	w->col.a = 1.0f ;
	vit_rcv_time_set( w ) ;
	w->pl_atck_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->hit_back_timer = 0 ;
	w->back_stop = 0 ;
	w->pl_guard_req = 0 ;
	w->sit_grd_req = 0 ;
	if( w->catch_out_flag == 0 ){
		w->muteki_flag = 0 ;
		w->muteki_timer = 0 ;
		w->hit_muteki_timer = 0 ;
		w->ori_muteki_timer = 0 ;
	}
	w->catch_out_flag = 0 ;
	w->reversal_flag = 0 ;
	w->scr_stop_req = 0 ;
	w->no_hit_back = 0 ;
	w->no_hit_flag = 0 ;
	w->out_range_flag = 0 ;
	w->hit_back_req = 0 ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->pl_touroku_flag = 0 ;
	w->grd_disable = 0 ;
	w->guard_break_flag = 0 ;
	w->chain_flag = 0 ;
	w->yusen_flag = 0 ;
	w->dm_chr_dir_fix = 0 ;
	w->chain_sw = 0 ;
	w->sp_chain_flag = 0 ;
	w->atemi_disable = 0 ;
	w->orig_cancel_ng = 0 ;
	w->chouhatsu_flag = 0 ;
	w->ex_chain_flag = 0 ;
	if( w->pl_type == PL_DHALSIM ) PL05_LW( w )->air_move_flag = 0 ;
}

/****************************************************************/
/*			A fighter throwing, by routine_2 (routine_1 2)		*/
/****************************************************************/
void pl_move2( PLAYER_WORK *w )
{
	static void ( *pl_mv02_jmp[] )( PLAYER_WORK *w ) = { pl_move20, pl_move21, pl_move22, pl_move23 } ;

	pl_mv02_jmp[w->routine_2]( w ) ;
	if( w->catch_flag == 0 ) pl_range_ck( w ) ;
}

static void pl_move20( PLAYER_WORK *w )
{
	if( w->atck_status == 0 ){
		w->routine_2 ++ ;
		if( w->nage_status == 0 ){
			w->timer0 = 3 ;
			pl_char_set( w, 0, 54 ) ;
		} else {
			w->timer0 = 5 ;
			pl_char_set( w, 0, 55 ) ;
		}
		pl_move21( w ) ;
		return ;
	}
	w->routine_2 = 3 ;
	w->ukemi_disable = 1 ;
	pl_catch_sd( w ) ;
	w->atck_level = 0 ;
	pl_move23( w ) ;
}

static void pl_move21( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_2 ++ ;
		if( w->nage_status == 0 ){
			if( catch_check( w, w->nage_no_P ) != 1 ){
				pl_suka_vc( w ) ;
				pl_char_set( w, 0, 56 ) ;
				return ;
			}
			w->routine_2 = 3 ;
			nage_dir_set( w ) ;
			w->atck_level = 0 ;
			pl_move23( w ) ;
		} else {
			if( catch_check( w, w->nage_no_K ) == 1 ){
				w->routine_2 = 3 ;
				nage_dir_set( w ) ;
				w->atck_level = 0 ;
				pl_move23( w ) ;
			} else {
				pl_suka_vc( w ) ;
				pl_char_set( w, 0, 57 ) ;
			}
		}
	} else {
		pl_char_move( w ) ;
	}
}
static void pl_move22( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
}

static void pl_move23( PLAYER_WORK *w )
{
	pl_move2_jmp[w->pl_type]( w ) ;
}

/* the places kept for an escape, and the way the throw goes, by the stick */
static void nage_dir_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	catch_rl = w->chr_dir ;
	catch_x = w->xyz.x.w.h ;
	catch_em_x = em->xyz.x.w.h ;
	if( w->pl_enemy_flag == 0 ){
		if( w->pl_io_buff.new & ( KEY_LEFT | KEY_RIGHT ) ){
			if( w->pl_io_buff.new & KEY_LEFT ) w->chr_dir = 0 ;
			else w->chr_dir = 1 ;
		}
	} else if( scroll_work.center_x.w.h > 0 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_catch_sd( w ) ;
	ok_catch( w ) ;
}

/****************************************************************/
/*			A fighter thrown, by routine_3 (routine_1 3)		*/
/****************************************************************/
void pl_move3( PLAYER_WORK *w )
{
	static void ( *pl_move3_jmp[] )( PLAYER_WORK *w ) = { pl_move30, pl_move31, pl_move32 } ;

	pl_move3_jmp[w->routine_3]( w ) ;
	catch_range( w ) ;
}

static void pl_move30( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->muteki_flag = 0 ;
	w->muteki_timer = 0 ;
	w->hit_muteki_timer = 0 ;
	w->dm_elem = 0 ;
	if( em->nage_status == 0 ) w->timer0 = 7 ;
	else w->timer0 = 3 ;
	pl_move31( w ) ;
}

/* the throw escaped by the buttons, in its first frames */
static void pl_move31( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->ukemi_disable == 0 && w->damage_new >= 0 && w->timer0 ){
		w->timer0 -- ;
		if( em->atck_status == 0 && em->routine_0 == 1 && em->routine_1 == 2 ){
			if( w->pl_enemy_flag == 0 ){
				if( ( w->pl_sw_buff.new & ( KEY_FORWARD | KEY_BACK ) ) && ( w->pl_sw_buff.on & ( KEY_HP | KEY_HK ) ) ) pl_ukemi_set( w ) ;
			} else if( w->timer0 == 1 && ( Rnd() & 63 ) < w->pl_nando ){
				pl_ukemi_set( w ) ;
			}
		}
	}
}

static void pl_move32( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
		w->no_catch_cnt = 6 ;
	} else {
		if( -- w->timer0 ) w->xyz.x.l -= w->rate_x ;
		pl_char_move( w ) ;
	}
}

/* both fighters pushed apart by an escape */
static void pl_ukemi_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;

	w->pl_tech_flag = 1 ;
	w->ukemi_disable = 1 ;
	em->ukemi_disable = 1 ;
	w->dm_dm_cnt = 0 ;
	em->dm_dm_cnt = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 3 ;
	w->routine_2 = 0 ;
	w->routine_3 = 2 ;
	em->routine_0 = 1 ;
	em->routine_1 = 3 ;
	em->routine_2 = 0 ;
	em->routine_3 = 2 ;
	w->jump_flag = 0 ;
	em->jump_flag = 0 ;
	land_pos_set( w ) ;
	land_pos_set( em ) ;
	w->timer1 = 32 ;
	em->timer1 = 32 ;
	em->chr_dir = catch_rl ;
	w->chr_dir = em->chr_dir ^ 1 ;
	w->xyz.x.w.h = catch_em_x ;
	em->xyz.x.w.h = catch_x ;
	if( w->chr_dir ){
		w->xyz.x.w.h += 32 ;
		em->xyz.x.w.h -= 32 ;
		w->rate_x = 0x20000 ;
		em->rate_x = -0x20000 ;
	} else {
		w->xyz.x.w.h -= 32 ;
		em->xyz.x.w.h += 32 ;
		w->rate_x = -0x20000 ;
		em->rate_x = 0x20000 ;
	}
	w->timer0 = 30 ;
	em->timer0 = 30 ;
	w->catch_ang = 0 ;
	em->catch_ang = 0 ;
	w->disp_ang = 0 ;
	em->disp_ang = 0 ;
	pl_char_set( w, 0, 52 ) ;
	pl_char_set( em, 0, 53 ) ;
	pl_nuke_sd( w ) ;
	x = abs( ( w->xyz.x.w.h - em->xyz.x.w.h ) / 2 ) ;
	ef_nagenuke_set( w, x, 48 ) ;
}

/****************************************************************/
/*			A fighter's win, by routine_2 (routine_1 4)			*/
/****************************************************************/
void pl_move4( PLAYER_WORK *w )
{
	static void ( *pl_mv04_jmp[] )( PLAYER_WORK *w ) = { pl_move40, pl_move41, pl_move42, pl_move43 } ;

	pl_mv04_jmp[w->routine_2]( w ) ;
}

static void pl_move40( PLAYER_WORK *w )
{
	w->routine_2 ++ ;
	w->timer0 = 10 ;
	if( w->gauge_type == 1 && w->oricom_flag ){
		w->sp_gauge = 0 ;
		w->oricom_flag = 0 ;
	}
	if( w->gauge_type == 4 ) w->power_up_flag = 0 ;
	if( w->gauge_type == 5 && w->power_up_flag ){
		w->power_up_flag = 0 ;
		w->sp_gauge = 0 ;
	}
	if( w->gauge_type == 3 ){
		w->sp_gauge = 0 ;
		w->power_up_flag = 0 ;
		w->super_rcv_time = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl_move41( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_2 ++ ;
		w->win_cancel_timer = 10 ;
	}
	pl_char_move( w ) ;
}

static void pl_move42( PLAYER_WORK *w )
{
	if( -- w->win_cancel_timer == 0 ) w->routine_2 ++ ;
	pl_move4_jmp[w->pl_type]( w ) ;
}

/* the win pose, cut short by the buttons once the loser is down */
static void pl_move43( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_enemy_flag == 0 ){
		if( ( w->pl_sw_buff.on & KEY_BUTTON ) != 0 ){
			if( em->routine_1 == 4 || em->routine_1 == 6 || em->routine_1 == 5 ) score_wait_set( w ) ;
		}
	}
	pl_move4_jmp[w->pl_type]( w ) ;
}
/****************************************************************/
/*			A fighter out of time, by character (routine_1 5)	*/
/****************************************************************/
void pl_move5( PLAYER_WORK *w )
{
	pl_move5_jmp[w->pl_type]( w ) ;
}

/* every character's: by routine_3 */
void plxx_lost( PLAYER_WORK *w )
{
	static void ( *plxx_lost_tbl[] )( PLAYER_WORK *w ) = { plxx_lost0, plxx_lost1, plxx_lost2, plxx_lost3 } ;

	plxx_lost_tbl[w->routine_3]( w ) ;
}

static void plxx_lost0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	if( w->gauge_type == 1 && w->oricom_flag ){
		w->sp_gauge = 0 ;
		w->oricom_flag = 0 ;
	}
	if( w->gauge_type == 4 ) w->power_up_flag = 0 ;
	if( w->gauge_type == 5 && w->power_up_flag ){
		w->power_up_flag = 0 ;
		w->sp_gauge = 0 ;
	}
	if( w->gauge_type == 3 ){
		w->sp_gauge = 0 ;
		w->power_up_flag = 0 ;
		w->super_rcv_time = 0 ;
	}
	pl_char_set( w, 0, 0 ) ;
}

static void plxx_lost1( PLAYER_WORK *w )
{
	if( Sys->slow_timer0 == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void plxx_lost2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->win_flag == 2 ) pl_char_set( w, 0, 43 ) ;
	else pl_char_set( w, 0, 42 ) ;
}

static void plxx_lost3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			A fighter beaten, by routine_2 (routine_1 6)		*/
/****************************************************************/
void pl_move6( PLAYER_WORK *w )
{
	static void ( *pl_move6_jmp[] )( PLAYER_WORK *w ) = { pl_move60, pl_move61 } ;

	pl_move6_jmp[w->routine_2]( w ) ;
}

static void pl_move60( PLAYER_WORK *w )
{
	w->routine_2 ++ ;
	w->timer0 = 10 ;
	if( w->gauge_type == 1 && w->oricom_flag ){
		w->sp_gauge = 0 ;
		w->oricom_flag = 0 ;
	}
	if( w->gauge_type == 4 ) w->power_up_flag = 0 ;
	if( w->gauge_type == 5 && w->power_up_flag ){
		w->power_up_flag = 0 ;
		w->sp_gauge = 0 ;
	}
	if( w->gauge_type == 3 ){
		w->sp_gauge = 0 ;
		w->power_up_flag = 0 ;
		w->super_rcv_time = 0 ;
	}
}

/* the winner's pose, cut short by the loser's buttons */
static void pl_move61( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->timer0 == 0 ){
		score_wait_set( w ) ;
		if( w->pl_enemy_flag == 0 ){
			int no = em->routine_1 ;

			if( no == 4 || no == 6 || no == 5 ){
				if( w->pl_sw_buff.on & KEY_BUTTON ) score_wait_set( em ) ;
			}
		}
	} else {
		w->timer0 -- ;
	}
	pl_char_move( w ) ;
	pl_range_ck( w ) ;
}

/****************************************************************/
/*			A fighter's entrance, by routine_2 (routine_1 7)	*/
/****************************************************************/
void pl_move7( PLAYER_WORK *w )
{
	static void ( *pl_move7_jmp[] )( PLAYER_WORK *w ) = { pl_move70, pl_move71, pl_move72 } ;

	pl_move7_jmp[w->routine_2]( w ) ;
}

/* skipped by the start button, against a boss or between two computers */
static void pl_move70( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_2 ++ ;
	if( ( em->pl_type == PL_GOD_RUGAL || em->pl_type == PL_SHIN_GOUKI ) && em->pl_enemy_flag != 0 ){
		w->routine_2 = 2 ;
		pl_move72( w ) ;
		return ;
	}
	if( w->pl_enemy_flag && em->pl_enemy_flag ){
		w->routine_2 = 2 ;
		pl_move72( w ) ;
		return ;
	}
	if( ( w->pl_type == PL_GOD_RUGAL || w->pl_type == PL_SHIN_GOUKI ) && w->pl_enemy_flag ) goto sys ;	/* no button skip for these two */
	if( w->pl_enemy_flag == 0 && ( w->pl_sp_buff.new & KEY_START ) ){
		w->routine_2 = 2 ;
		pl_move72( w ) ;
		return ;
	}
	if( em->pl_enemy_flag == 0 && ( em->pl_sp_buff.new & KEY_START ) ){
		w->routine_2 = 2 ;
		pl_move72( w ) ;
		return ;
	}
sys :
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_SURVIVAL || ( ( Sys->battle_type & 1 ) && Sys->round ) ){
#else
	if( ( Sys->battle_type & 1 ) && Sys->round ){
#endif
		w->routine_2 = 2 ;
		pl_move72( w ) ;
		return ;
	}
	pl_appear_tbl[w->pl_type]( w ) ;
}

static void pl_move71( PLAYER_WORK *w )
{
	pl_appear_tbl[w->pl_type]( w ) ;
}

static void pl_move72( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	w->xyz = pl_init_pos_tbl[w->pl_id] ;
#else
	w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
	w->xyz.y.l = pl_init_pos_tbl[w->pl_id].y.l ;
	w->xyz.z.l = pl_init_pos_tbl[w->pl_id].z.l ;
#endif
	w->land_pos = w->xyz.y.w.h ;
	pl_to_normal( w ) ;
}

/****************************************************************/
/*			The checks of the free moves, and their sets		*/
/****************************************************************/
/* turning round to the opponent */
static int pl_turn_ck( PLAYER_WORK *w )
{
	if( w->chr_dir != w->pl_chr_dir ) return 1 ;
	return 0 ;
}

static void pl_turn_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 4 ;
	w->chr_dir = w->pl_chr_dir ;
	if( w->pl_stand_flag == 0 ){
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 10 ) ;
	} else {
		w->routine_3 = 1 ;
		pl_char_set( w, 0, 13 ) ;
	}
}

int pl_sit_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && ( w->pl_sw_buff.new & KEY_DOWN ) ) return 1 ;
	return 0 ;
}

static void pl_sit_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 1 ;
	w->routine_3 = 0 ;
	pl_char_set( w, 0, 7 ) ;
}

static void pl_stand_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 1 ;
	w->routine_3 = 2 ;
	pl_char_set( w, 0, 4 ) ;
}

int pl_jump_ck( PLAYER_WORK *w )
{
	if( ( w->pl_enemy_flag == 0 || Sys->game_demo_flag == 0 || Sys->here_busy_flag == 0 || Sys->time_over_flag == 0 ) && ( w->pl_sw_buff.new & KEY_UP ) ) return 1 ;
	return 0 ;
}

void pl_jump_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->pl_stand_flag = 0 ;
	w->no_catch_cnt = 8 ;
	w->chain_sw = 0 ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->pl_touroku_flag = 0 ;
	if( w->sjump_flag == +1 ) w->routine_3 = 9 ;	/* -1 a short hop, 0 a jump, +1 a super jump */
	else w->routine_3 = 0 ;
	pl_com_clr( &w->sys_com_w[2] ) ;
	if( w->pl_sp_buff.new & KEY_FORWARD ) w->dir = 1 ;
	else if( w->pl_sp_buff.new & KEY_BACK ) w->dir = -1 ;
	else w->dir = 0 ;
	if( w->small_jump_flag == 1 ) w->timer = 6 ;
	else if( w->pl_type == PL_ZANGIEF || w->pl_type == PL_HONDA || w->pl_type == PL_RAIDEN ) w->timer = 5 ;
	else w->timer = 2 ;
	pl_char_set( w, 0, 16 ) ;
	pl_jump_rate( w ) ;
}

/* a jump's speeds, by its way */
void pl_jump_rate( PLAYER_WORK *w )
{
	switch( w->dir ){
	case 0 :
		w->rate_x = w->jp_rate_ptr->way[0].rate_x ;
		w->rate_y = w->jp_rate_ptr->way[0].rate_y ;
		w->rate_gx = w->jp_rate_ptr->way[0].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[0].rate_gy ;
		break ;
	case 1 :
		w->rate_x = w->jp_rate_ptr->way[1].rate_x ;
		w->rate_y = w->jp_rate_ptr->way[1].rate_y ;
		w->rate_gx = w->jp_rate_ptr->way[1].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[1].rate_gy ;
		break ;
	case -1 :
		w->rate_x = w->jp_rate_ptr->way[2].rate_x ;
		w->rate_y = w->jp_rate_ptr->way[2].rate_y ;
		w->rate_gx = w->jp_rate_ptr->way[2].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[2].rate_gy ;
	}
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/* a low jump straight up */
void pl_low_jump_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 0 ;
	w->pl_stand_flag = 0 ;
	w->no_catch_cnt = 8 ;
	w->dir = 0 ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = w->jp_rate_ptr->way[0].rate_y * 75 / 100 ;
	w->rate_gy = w->jp_rate_ptr->way[0].rate_gy ;
	if( w->small_jump_flag == 1 ) w->timer = 6 ;
	else if( w->pl_type == PL_ZANGIEF || w->pl_type == PL_HONDA || w->pl_type == PL_RAIDEN ) w->timer = 5 ;
	else w->timer = 2 ;
	pl_char_set( w, 0, 16 ) ;
}

void pl_land_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 2 ;
	w->pl_stand_flag = 0 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	w->chain_sw = 0 ;
	w->pl_touroku_flag = 0 ;
	pl_com_clr( &w->sys_com_w[2] ) ;
	if( w->sjump_flag == -1 ){
		w->sjump_flag = 0 ;
		w->timer = 7 ;
	} else {
		w->sjump_flag = 0 ;
		w->timer = 0 ;
	}
	pl_char_set( w, 0, 17 ) ;
	pl_to_clr( w ) ;
}

/* a throw asked for: the stick to a side and a heavy button */
int pl_nage_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && Sys->game_demo_flag == 0 && Sys->time_over_flag == 0 && Sys->here_busy_flag == 0 ){
		/* each arm checks the buttons itself */
		if( w->jump_flag ){
			if( ( w->pl_sw_buff.new & KEY_LEVER ) == 0 ) return 0 ;
			if( ( w->pl_sw_buff.new & KEY_LEVER ) != KEY_UP ){
				if( ( w->pl_sw_buff.on & KEY_HP ) == KEY_HP ) w->nage_status = 0 ;
				else if( ( w->pl_sw_buff.on & KEY_HK ) == KEY_HK ) w->nage_status = 1 ;
				else return 0 ;
				return pl_nage_on( w ) ;
			}
		} else {
			if( ( w->pl_sw_buff.new & KEY_LEVER ) == KEY_BACK || ( w->pl_sw_buff.new & KEY_LEVER ) == KEY_FORWARD ){
				if( ( w->pl_sw_buff.on & KEY_HP ) == KEY_HP ) w->nage_status = 0 ;
				else if( ( w->pl_sw_buff.on & KEY_HK ) == KEY_HK ) w->nage_status = 1 ;
				else return 0 ;
				return pl_nage_on( w ) ;
			}
		}
	}
	return 0 ;
}
/* the same by the buttons kept from before */
static int block_nage_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && Sys->game_demo_flag == 0 && Sys->time_over_flag == 0 && Sys->here_busy_flag == 0 ){
		/* each arm checks the buttons itself */
		if( w->jump_flag ){
			if( ( w->chain_sw & KEY_LEVER ) == 0 ) return 0 ;
			if( ( w->chain_sw & KEY_LEVER ) != KEY_UP ){
				if( ( w->chain_sw & KEY_HP ) == KEY_HP ) w->nage_status = 0 ;
				else if( ( w->chain_sw & KEY_HK ) == KEY_HK ) w->nage_status = 1 ;
				else return 0 ;
				return pl_nage_on( w ) ;
			}
		} else {
			if( ( w->chain_sw & KEY_LEVER ) == KEY_BACK || ( w->chain_sw & KEY_LEVER ) == KEY_FORWARD ){
				if( ( w->chain_sw & KEY_HP ) == KEY_HP ) w->nage_status = 0 ;
				else if( ( w->chain_sw & KEY_HK ) == KEY_HK ) w->nage_status = 1 ;
				else return 0 ;
				return pl_nage_on( w ) ;
			}
		}
	}
	return 0 ;
}

/* the throw tried, on the floor or in the air: 1 if it takes */
int pl_nage_on( PLAYER_WORK *w )
{
	if( w->jump_flag == 0 ){
#if defined( HOST_PORT ) && defined( TARGET_DC )
		if( snap_due( w ) ) return 0 ;
#endif
		if( w->nage_status == 0 ){
			if( w->nage_no_P == 0 ) return 0 ;
			return catch_check( w, w->nage_no_P ) ;
		} else {
			if( w->nage_no_K == 0 ) return 0 ;
			return catch_check( w, w->nage_no_K ) ;
		}
	} else {
		if( w->nage_status == 0 ){
			if( w->nage_no_AP != 0 ){
				if( jp_catch_check( w, w->nage_no_AP ) == 1 ){
					pl_char_set( w, 0, 58 ) ;
					ok_catch( w ) ;
					return 1 ;
				}
			}
		} else {
			if( w->nage_no_AK != 0 ){
				if( jp_catch_check( w, w->nage_no_AK ) == 1 ){
					pl_char_set( w, 0, 59 ) ;
					ok_catch( w ) ;
					return 1 ;
				}
			}
		}
	}
	return 0 ;
}
void pl_nage_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 2 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	w->draw_type = 0 ;
	w->col.a = 1.0f ;
	super_add( w, 5 ) ;
	if( w->jump_flag == 0 ) w->atck_status = 0 ;
	else {
		w->atck_status = 1 ;
		pl_move2( w ) ;
	}
	nage_nando( w ) ;
}

/* an attack's button pressed, or kept for a chain */
int pl_atck_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 ){
		if( ( w->pl_sw_buff.on & KEY_BUTTON )
		 || ( w->chain_combo_flag == 1 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 && ( w->chain_sw & KEY_BUTTON ) )
		 || ( w->air_chain_flag == 1 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 3 && ( w->chain_sw & KEY_BUTTON ) ) ){
			w->chain_sw = w->pl_sw_buff.on ;
			return 1 ;
		}
	}
	return 0 ;
}
static int block_atck_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && ( w->chain_sw & KEY_BUTTON ) ) return 1 ;
	return 0 ;
}

void pl_atck_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	cancel_time_set( w ) ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 5 ;
	w->routine_3 = 0 ;
	if( w->pl_type == PL_BLANKA ) pl_sd_stop( w ) ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->pl_atck_flag = 1 ;
	w->chr_dir = w->pl_chr_dir ;
	w->sit_grd_req = 0 ;
	w->atemi_disable = 0 ;
	w->no_catch_cnt = 0 ;
	w->no_hit_flag = 0 ;
	w->draw_type = 0 ;
	w->col.a = 1.0f ;
	pl_atck_sub( w ) ;
	if( pl_sit_ck( w ) == 0 ){
		w->pl_stand_flag = 0 ;
		w->atck_status = 0 ;
	} else {
		w->pl_stand_flag = 1 ;
		w->atck_status = 1 ;
	}
	pl_mv05( w ) ;
}

static void sake_atck_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 14 ;
	w->routine_3 = 4 ;
	if( w->pl_type == PL_BLANKA ) pl_sd_stop( w ) ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->esc_cancel_cnt = 0 ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->pl_atck_flag = 1 ;
	w->hit_muteki_timer = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	w->sit_grd_req = 0 ;
	w->atemi_disable = 0 ;
	w->no_catch_cnt = 0 ;
	w->no_hit_flag = 0 ;
	w->draw_type = 0 ;
	w->col.a = 1.0f ;
	pl_atck_sub( w ) ;
	w->pl_stand_flag = 0 ;
	w->atck_status = 0 ;
	w->atck_level = 2 ;
	if( w->pl_enemy_flag == 0 ){
		if( w->pl_sw_buff.on & KEY_PUNCH ) pl_char_set( w, 0, 71 ) ;
		else pl_char_set( w, 0, 72 ) ;
	} else if( Rnd() & 1 ) pl_char_set( w, 0, 71 ) ;
	else pl_char_set( w, 0, 72 ) ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->esc_cancel_cnt = 0 ;
}

void pl_jatck_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	if( w->pl_type == PL_BLANKA ) pl_sd_stop( w ) ;
	cancel_time_set( w ) ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->pl_atck_flag = 1 ;
	w->down_esc_disable = 0 ;
	w->sit_grd_req = 0 ;
	w->atemi_disable = 0 ;
	w->no_catch_cnt = 0 ;
	w->no_hit_flag = 0 ;
	w->draw_type = 0 ;
	w->col.a = 1.0f ;
	pl_atck_sub( w ) ;
	w->chain_sw = 0 ;
	pl_jatck_jmp[w->pl_type]( w ) ;
}

/* an attack's strength and button, by the button pressed; the gauge it gives */
void pl_atck_sub( PLAYER_WORK *w )
{
	Sint16 buff ;

	if( w->pl_enemy_flag ) return ;
	if( w->chain_sw ){
		buff = w->chain_sw & KEY_BUTTON ;
		w->chain_sw = 0 ;
	} else {
		buff = w->pl_sw_buff.on & KEY_BUTTON ;
	}
	if( buff != 0 ){
		if( buff & KEY_HK ){
			w->atck_level = 2 ;
			w->atck_kind = 1 ;
		} else if( buff & KEY_HP ){
			w->atck_level = 2 ;
			w->atck_kind = 0 ;
		} else if( buff & KEY_MK ){
			w->atck_level = 1 ;
			w->atck_kind = 1 ;
		} else if( buff & KEY_MP ){
			w->atck_level = 1 ;
			w->atck_kind = 0 ;
		} else if( buff & KEY_LK ){
			w->atck_level = 0 ;
			w->atck_kind = 1 ;
		} else if( buff & KEY_LP ){
			w->atck_level = 0 ;
			w->atck_kind = 0 ;
		}
	}
	switch( w->gauge_type ){
	case 0 :
	case 1 :
	case 2 :
	case 4 :
		switch( w->atck_level ){
		case 1 :
			super_calc( w, METER( w, 1 ) ) ;
			break ;
		case 2 :
			super_calc( w, METER( w, 1 ) ) ;
			return ;
		case 0 :
			break ;
		}
		break ;
	case 3 :
	case 5 :
	case -1 :
		break ;
	}
}

/* a dash forward */
static int pl_fdash_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && w->run_dash_flag ) return w->fdash_flag ;
	return 0 ;
}

static void pl_fdash_set( PLAYER_WORK *w )
{
	if( w->run_dash_flag == -1 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 16 ;
		w->routine_3 = 0 ;
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 9 ;
		w->routine_3 = 0 ;
	}
	w->pl_stand_flag = 0 ;
	w->dir = 1 ;
	pl_char_set( w, 0, 32 ) ;
	pl_com_clr( &w->sys_com_w[0] ) ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
}

/* a dash back */
static int pl_bdash_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && w->run_dash_flag ) return w->bdash_flag ;
	return 0 ;
}

static void pl_bdash_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 9 ;
	w->routine_3 = 0 ;
	w->pl_stand_flag = 0 ;
	ef_smoke_dash_set( w, w->chr_dir ^ 1 ) ;
	w->dir = -1 ;
	pl_char_set( w, 0, 33 ) ;
	pl_com_clr( &w->sys_com_w[1] ) ;
}

int pl_escape_ck( PLAYER_WORK *w )
{
	if( w->roll_flag != 0 && w->pl_enemy_flag == 0 && w->jump_flag == 0 ) return cmd_LL_check( w ) ;
	return 0 ;
}

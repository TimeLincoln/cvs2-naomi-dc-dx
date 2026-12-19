/* The fighters' shared actions (pl_act.c, with a few of pl_sub.c's, pl_nml.c's, sincos.c's and the
   common effects'): the moves' common steps, what the gauge allows, the moves started, the throws. */
#ifndef PL_ACT_H
#define PL_ACT_H

#include "pl_work.h"

extern void pl_to_normal( PLAYER_WORK *w ) ;	/* back to standing in the fight */
extern void pl_to_sit( PLAYER_WORK *w ) ;	/* back to crouching */
extern void pl_mv05( PLAYER_WORK *w ) ;	/* free move 5, a standing frame run at once: its timers, its moves by routine_1 */
extern void score_wait_wait( PLAYER_WORK *w ) ;	/* the animation run, then back to standing once it ends */
extern void pl_atck_nml( PLAYER_WORK *w, int tblofst ) ;	/* a normal attack started */
extern void pl_atck_move( PLAYER_WORK *w ) ;	/* an attack's step that waits */
extern void rate_x_dir( PLAYER_WORK *w ) ;	/* the speed and its change in x turned to the way it faces */
extern int land_pos_ck( PLAYER_WORK *w ) ;	/* landed */
extern int land_pos_ck2( PLAYER_WORK *w, int offs ) ;	/* the same, its feet y higher */
extern void pl_rate_add( PLAYER_WORK *w ) ;	/* moved by its speeds, which change by theirs */
extern void pl_rate_add_x( PLAYER_WORK *w ) ;	/* the same in x */
extern void pl_rate_add_y( PLAYER_WORK *w ) ;	/* and in y */
extern void pl_rate_dir( PLAYER_WORK *w ) ;	/* pl_rate_add, with x turned to the way it faces */
extern void score_wait_set( PLAYER_WORK *w ) ;	/* the win pose over: the system told */
extern int get_sin( int ang ) ;	/* the sine of a 16-bit angle, from the table */
extern int get_cos( int ang ) ;	/* the cosine of a 16-bit angle, from the table */
extern Sint32 aaSin_tbl[] ;	/* the sines of a 256-step angle, 0x10000 for one */
extern void pl_to_ochi( PLAYER_WORK *w ) ;	/* into the air, falling */
extern void pl_rate_clr( PLAYER_WORK *w ) ;	/* the speeds in x and y cleared */
extern void pl_rate_clr_x( PLAYER_WORK *w ) ;	/* the speeds in x cleared */
extern void pl_rate_clr_y( PLAYER_WORK *w ) ;	/* the same in y */
extern void pl_rate_dir_x( PLAYER_WORK *w ) ;	/* the same in x only */
extern void pl_at_mv_x( PLAYER_WORK *w ) ;	/* the animation's step forward (cg_prm) */
extern int pl_jump_sub( PLAYER_WORK *w ) ;	/* moved by its speeds; landed */
extern void land_pos_set( PLAYER_WORK *w ) ;	/* put on the floor */
extern void pl_land_set( PLAYER_WORK *w ) ;	/* a jump's landing: on the floor, to its landing step */
extern void pl_jump_set( PLAYER_WORK *w ) ;	/* a jump from an attack that hit */
extern void ef_gr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the landing's dust, x and y from its feet */

extern void ef_jmp_set( PLAYER_WORK *w ) ;	/* the effect of a hop */
extern void ef_smoke_attack_set( PLAYER_WORK *w, Sint16 time ) ;	/* an effect that follows the fighter for a time */
extern void ef_smoke_dash_set( PLAYER_WORK *w, Uint8 dir ) ;	/* an effect turned to the way given */

/* what the gauge and the player's state allow, and the moves started */
extern int super_ck( PLAYER_WORK *w ) ;	/* the gauge holds a super combo */
extern int super3_ck( PLAYER_WORK *w ) ;	/* the gauge holds a level 3 super combo */
extern int em_super3_ck( PLAYER_WORK *w ) ;
extern int em_super_ck( PLAYER_WORK *w ) ;
extern int super_ok_ck( PLAYER_WORK *w ) ;	/* a super combo can start now */
extern int pl_sp_ok_ck( PLAYER_WORK *w ) ;	/* a special move can start now */
extern int pl_sp_ok_ck2( PLAYER_WORK *w ) ;	/* a special move in the air can */
extern int super_ok_ck2( PLAYER_WORK *w ) ;	/* a super combo in the air can */
extern int pl_sp_ok_ck3( PLAYER_WORK *w ) ;
extern int pl_btn_ck( PLAYER_WORK *w ) ;	/* a Shun Goku Satsu can start */
extern int pl_btn_ck2( PLAYER_WORK *w ) ;	/* the same in the air */
extern void pl_super_set( PLAYER_WORK *w ) ;
extern void pl_special_set( PLAYER_WORK *w ) ;
extern void pl_gc_set( PLAYER_WORK *w ) ;
extern void pl_sp_punch( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a special move, its strength from the punches */
extern void pl_sp_kick( PLAYER_WORK *w, COM_WORK *cw ) ;	/* from the kicks */
extern void combo_punch( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a super combo, its level from the punches */
extern void combo_kick( PLAYER_WORK *w, COM_WORK *cw ) ;	/* from the kicks */
extern void pl_com_all_clr( PLAYER_WORK *w ) ;	/* a level 3 super combo */
extern void pl_suki_move( PLAYER_WORK *w ) ;	/* a special move's last step */
extern void combo_calc( PLAYER_WORK *w ) ;	/* a super combo's start: the screen stops */
extern void pl_spcom_ef( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a super combo's effect */
extern void pl_spcom_ef2( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* its flash alone, the first half of pl_spcom_ef */
extern void pl_oricom_ef( PLAYER_WORK *w, int x, int y ) ;	/* the max mode's flash at x and y from the fighter, with its sounds */
extern void ef_ikari_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the burst as the K groove's rage starts, at x and y from the fighter */
extern void ef_nagenuke_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a throw's escape's flash at x and y from the fighter */
extern void ef_blocking_set( PLAYER_WORK *w ) ;	/* the parry's flash */
extern void ef_power_max_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the flash as a fighter spends its gauge on a mode, at x and y from it */
extern void ef_ring_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* two blinking rings at x and y from the fighter (not used) */
extern void ef_tame_set( PLAYER_WORK *w ) ;	/* the gauge's charge, a glow and a bar as high as the gauge */
extern void ef_follow_dir_set( PLAYER_WORK *w, Sint16 time ) ;	/* ef_smoke_attack_set's effect turned by the fighter's facing (not used) */
extern void ef_back_dust_set( PLAYER_WORK *w ) ;	/* a puff of dust at the feet of a fighter pushed back by a hit */
extern void ef_explosion_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a blow's spark at x and y from the fighter */
extern void ef_fire_set( PLAYER_WORK *w, int type ) ;	/* the glow of a hit's element (dm_elem) round the fighter */
extern void ef_piyo_set( PLAYER_WORK *w ) ;	/* the stars over a dizzy fighter */
extern void ef_zanzo_set( PLAYER_WORK *w, int type ) ;	/* an effect of a move, drawn by the fighter's groove */
extern void super_time_set( PLAYER_WORK *w ) ;
extern void shl_super_time_set( PLAYER_WORK *w ) ;
extern void provoke_gauge_up( PLAYER_WORK *w ) ;	/* the taunt */
extern void catch_out( PLAYER_WORK *w, int atck_hit ) ;	/* the opponent thrown */
extern void catch_hosei0( PLAYER_WORK *w ) ;	/* the thrown opponent held at the throw's place */
extern void catch_hosei1( PLAYER_WORK *w ) ;	/* the thrown opponent placed by the thrower's frame */
extern int oricom_ok_ck( PLAYER_WORK *w ) ;	/* a custom combo can start now */
extern int max_start_ok_ck( PLAYER_WORK *w ) ;	/* the max mode can start now */
extern void gc_calc( PLAYER_WORK *w ) ;	/* the gauge an EX move takes, taken */
extern int pl_touroku( PLAYER_WORK *w ) ;	/* an attack chained into the next */
extern void cancel_time_set( PLAYER_WORK *w ) ;
extern void pl_guard_break_clear( void ) ;	/* both broken guards mended in time */
extern void pshl_tbl_set( PLAYER_WORK *w, Uint8 type ) ;	/* another set of boxes and attacks */
extern void pshl_tbl_set2( PLAYER_WORK *w, Uint8 type ) ;
extern int pshl_hit_stop_ck( PLAYER_WORK *w ) ;	/* the frames a hit stops it counted down: 1 while they last */
extern void rate_dash( PLAYER_WORK *w ) ;	/* the dash's hop, forward or back */
extern void rate_run( PLAYER_WORK *w ) ;	/* the run, in the grooves that run */
extern void rate_escape( PLAYER_WORK *w ) ;	/* the roll, in the grooves that roll */
extern void rate_escape0( PLAYER_WORK *w ) ;
extern void rate_escape1( PLAYER_WORK *w ) ;
extern int special_req_ck( void ) ;	/* either side's super combo stops the screen */
extern int pl0f_auto_atck( PLAYER_WORK *w ) ;	/* an attack picked by the opponent's distance and height */
extern int auto_atck_set( PLAYER_WORK *w ) ;	/* the opponent's coming attack copied */
extern int jp_catch_check( PLAYER_WORK *w, int no ) ;	/* the same in the air: not 0 if it takes */
extern int jp_catch_check4( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed from the air, as jp_catch_check, by more of its states */
extern int jp_catch_check3( PLAYER_WORK *w, int no ) ;	/* an opponent on the ground grabbed from the air: 1 */
extern int dm_catch_check1( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed from the air, as jp_catch_check, by fewer of its states */
extern int catch_check( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed with throw no, if it can be: 1 */
extern int dm_catch_check( PLAYER_WORK *w, int no ) ;	/* as catch_check, by more of the opponent's states */
extern int jp_catch_check2( PLAYER_WORK *w, int no ) ;	/* the same, for an opponent standing */
extern void ok_catch( PLAYER_WORK *w ) ;	/* the grabbed opponent held */
extern int catch_dm_calc( PLAYER_WORK *w, int atck_hit ) ;	/* a throw's hit on the one held; 1 once it is beaten */
extern int catch_dm_calc2( PLAYER_WORK *w, int no ) ;	/* the same, with no combo, gauge or score */
extern void catch_out2( PLAYER_WORK *w, int atck_hit ) ;	/* a throw's last hit: the opponent knocked into its damage */
extern int catch_dm_calc3( PLAYER_WORK *w, int atck_hit ) ;	/* a hit on the one held that keeps the hold; 1 once it is out */
extern void pl_furi_check( PLAYER_WORK *w ) ;	/* a hold sped up by the buttons pressed */
extern int pl_nige_check( PLAYER_WORK *w, PLAYER_WORK *em ) ;	/* the one held breaks out by its buttons: 1 */
extern int pl_rensya( PLAYER_WORK *w ) ;	/* a normal attack started by the light buttons: 1 */

#endif

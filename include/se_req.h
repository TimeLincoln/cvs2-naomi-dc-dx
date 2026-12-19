/* The fighters' sounds (se_req.c). */
#ifndef SE_REQ_H
#define SE_REQ_H

#include "pl_work.h"

/* se_req.c: the fighters' sounds: shared ones and their own, panned to where they stand */
extern void CpSnd_cm_vo_Req( PLAYER_WORK *w, Uint8 code ) ;	/* a sound of the shared ones, by the fighter */
extern void CpSnd_cw_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* the same, for an effect (by its char_side) */
extern void CpSnd_pl_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* one of the character's sounds */
extern void CpSnd_wk_vo_Req( PLAYER_WORK *w, Uint8 code ) ;	/* the same, for an effect */
extern void CpSnd_sw_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* the stage's sound no, from where its model is */
extern void CpSnd_st_pan_Req( PLAYER_WORK *w, Uint8 no, int pan ) ;	/* moved to pan */
extern void CpSnd_st_vol_Req( PLAYER_WORK *w, Uint8 no, Uint8 vol ) ;	/* its volume */
extern void pl_die1_sd( PLAYER_WORK *w ) ;	/* its cry, once (pl_dead_vc) */
extern void pl_die2_sd( PLAYER_WORK *w ) ;
extern void pl_dm0_sd( PLAYER_WORK *w ) ;	/* its cry, and now and then a voice of pain */
extern void pl_dm1_sd( PLAYER_WORK *w ) ;	/* the same, by the strength of the hit */
extern void dm_air_voice_req( PLAYER_WORK *w ) ;	/* the same, in the air or not */
extern void dm_voice_sel_req( PLAYER_WORK *w, int kind ) ;	/* one of the three */
extern void pl_punch0_sd( PLAYER_WORK *w ) ;	/* its cry 54, and shared sound 0 */
extern void pl_punch1_sd( PLAYER_WORK *w ) ;	/* the same, sound 1 */
extern void pl_punch2_sd( PLAYER_WORK *w ) ;
extern void pl_kick0_sd( PLAYER_WORK *w ) ;
extern void pl_kick1_sd( PLAYER_WORK *w ) ;
extern void pl_kick2_sd( PLAYER_WORK *w ) ;
extern void pl_blade0_sd( PLAYER_WORK *w ) ;	/* its cry, and sound 0, or 8 by its opponent's blade_flag */
extern void pl_blade1_sd( PLAYER_WORK *w ) ;
extern void pl_blade2_sd( PLAYER_WORK *w ) ;
extern void pl_explose_sd( PLAYER_WORK *w ) ;	/* its cry, and shared sound 16 */
extern void pl_fire_sd( PLAYER_WORK *w ) ;
extern void pl_elec_sd( PLAYER_WORK *w ) ;
extern void pl_tight_sd( PLAYER_WORK *w ) ;
extern void pl_bite_sd( PLAYER_WORK *w ) ;
extern void pl_bone_sd( PLAYER_WORK *w ) ;
extern void pl_down1_sd( PLAYER_WORK *w ) ;	/* shared sound 50 */
extern void pl_down2_sd( PLAYER_WORK *w ) ;
extern void pl_down3_sd( PLAYER_WORK *w ) ;
extern void pl_down4_sd( PLAYER_WORK *w ) ;
extern void pl_fstep_sd( PLAYER_WORK *w ) ;
extern void pl_fstepe_sd( PLAYER_WORK *w ) ;
extern void pl_rune_sd( PLAYER_WORK *w ) ;
extern void pl_bstep_sd( PLAYER_WORK *w ) ;
extern void pl_bstepe_sd( PLAYER_WORK *w ) ;
extern void pl_jump_sd( PLAYER_WORK *w ) ;	/* the jump's sound */
extern void pl_land_sd( PLAYER_WORK *w ) ;	/* the landing's sound */
extern void pl_trijump_sd( PLAYER_WORK *w ) ;
extern void pl_spin_sd( PLAYER_WORK *w ) ;	/* the fall's sound, by its weight */
extern void pl_sake_vc( PLAYER_WORK *w ) ;	/* shared sound 33, and its sound 69 */
extern void pl_atemi_sd( PLAYER_WORK *w ) ;	/* shared sound 76, and its opponent's cry 54 */
extern void pl_guard_sd( PLAYER_WORK *w ) ;	/* the sound of a blow, by its strength and the two fighters */
extern void pl_crash_sd( PLAYER_WORK *w ) ;	/* shared sound 68, and its sound 5 */
extern void pl_catch_sd( PLAYER_WORK *w ) ;	/* the grabbed opponent's cry */
extern void pl_sliding_sd( PLAYER_WORK *w ) ;
extern void pl_spcom_sd( PLAYER_WORK *w ) ;	/* the menus' sound of its groove */
extern void pl_oricom_sd( PLAYER_WORK *w ) ;	/* the menus' sound 98, from where it stands */
extern void pl_piyo_sd( PLAYER_WORK *w ) ;	/* a shared sound of its groove */
extern void pl_piyo_stop( PLAYER_WORK *w ) ;	/* shared sound 79, for some grooves */
extern void pl_kiai_sd( PLAYER_WORK *w ) ;
extern void pl_kiai_off_sd( PLAYER_WORK *w ) ;
extern void pl_kiai_vc( PLAYER_WORK *w ) ;	/* its sound 15 */
extern void pl_escape_vc( PLAYER_WORK *w ) ;	/* its sound 6 or 7, and shared sound 63 */
extern void pl_se55b_set( PLAYER_WORK *w ) ;	/* shared sound 55 alone */
extern void pl_suka_vc( PLAYER_WORK *w ) ;
extern void pl_chou1_vc( PLAYER_WORK *w ) ;
extern void pl_chou2_vc( PLAYER_WORK *w ) ;
extern void pl_sound18_set( PLAYER_WORK *w ) ;
extern void pl_gauge_max_sd( PLAYER_WORK *w ) ;	/* the gauge's level's sound, by its groove */
extern void pl_oricom_vc( PLAYER_WORK *w ) ;
extern void pl_block_vc( PLAYER_WORK *w ) ;
extern void pl_adv_vc( PLAYER_WORK *w ) ;
extern void pl_sound67_set( PLAYER_WORK *w ) ;
extern void pl_down_vc( PLAYER_WORK *w ) ;
extern Sint16 *voice_tbl[PL_MAX] ;	/* each character's voices: a sound and the frames it lasts */
extern int pl_speech( PLAYER_WORK *w, int no ) ;	/* one of the character's voices: the frames it lasts */
extern void pl_setoff_sd( PLAYER_WORK *w ) ;	/* shared sound 42, by char_side */
extern void pl_nuke_sd( PLAYER_WORK *w ) ;	/* shared sound 41, and both fighters' sound 5 */
extern void pl_sting_sd( PLAYER_WORK *w ) ;
extern void pl_shell_hit_sd( PLAYER_WORK *w ) ;
extern void pl_sp0_hit_sd( PLAYER_WORK *w ) ;
extern void pl_sp1_hit_sd( PLAYER_WORK *w ) ;
extern void pl_no_hit_sd( PLAYER_WORK *w ) ;	/* its sound 54, and shared sound 25 */
extern void pl_gd_cancel_sd( PLAYER_WORK *w ) ;
extern void pl_counter_sd( PLAYER_WORK *w ) ;	/* nothing */
extern void pl_block_sd( PLAYER_WORK *w ) ;
extern void pl_jdef_sd( PLAYER_WORK *w ) ;
extern void pl_n_max_sd( PLAYER_WORK *w ) ;
extern void pl_n_stock_sd( PLAYER_WORK *w ) ;	/* the menus' sound 116 for its side */
extern void pl_k_stock_sd( PLAYER_WORK *w ) ;	/* and 118 */
extern void Pit01_set( PLAYER_WORK *pl_w ) ;	/* a side's gauges in the fight */
extern void pl_vc_stop( PLAYER_WORK *w ) ;
extern void pl_sd_stop( PLAYER_WORK *w ) ;
extern void pl_dm_stop( PLAYER_WORK *w ) ;
extern void pl_all_stop( PLAYER_WORK *w ) ;	/* its sound 54, its cry */
extern void pl_hit_tbl_sd( PLAYER_WORK *w, Sint8 code ) ;	/* the sound of the hit that struck it, by the hit's kind */
extern void pl_chr_tbl_sd( PLAYER_WORK *w, Uint16 code ) ;	/* a fighter's frame's sound */
extern void wk_chr_tbl_sd( PLAYER_WORK *w, Uint16 code ) ;	/* an effect's */
extern Uint16 get_2d_pan2( PLAYER_WORK *w ) ;	/* a model's pan, 0 to 15 */

#endif

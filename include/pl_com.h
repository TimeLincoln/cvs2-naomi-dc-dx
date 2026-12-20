/* The special moves' commands (pl_com.c). */
#ifndef PL_COM_H
#define PL_COM_H

#include "pl_work.h"

/* the commands, read into a command work: the stick's ways by the numbers of a keypad facing right,
   then the buttons (p a punch, k a kick, s the start button) */
extern int fdash_check( PLAYER_WORK *w ) ;	/* forward twice: the dash */
extern int bdash_check( PLAYER_WORK *w ) ;	/* back twice: the back dash */
extern int sjump_check( PLAYER_WORK *w ) ;	/* down then up: the super jump */
extern int com_22( PLAYER_WORK *w ) ;	/* down twice */
extern int com_88( PLAYER_WORK *w ) ;	/* up twice */
extern int btn_aa6cd_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light punch twice, forward, the light kick, the heavy punch, in turn */
#if defined( HOST_PORT ) && defined( TARGET_DC )
extern int btn_aa6cd_due( PLAYER_WORK *w ) ;	/* whether only its last button is left */
#endif
extern int com_6hplp66( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_PP_check( PLAYER_WORK *w ) ;	/* two punches at once, with its own copy */
extern int cmd_KK_check( PLAYER_WORK *w ) ;	/* two kicks at once, with its own copy */
extern int cmd_PPP_check( PLAYER_WORK *w ) ;	/* two punches together */
extern int cmd_KKK_check( PLAYER_WORK *w ) ;	/* two kicks together */
extern int cmd_LL_check( PLAYER_WORK *w ) ;	/* the light punch and kick together */
extern int cmd_MM_check( PLAYER_WORK *w ) ;	/* the medium punch and kick together */
extern int cmd_HH_check( PLAYER_WORK *w ) ;	/* the heavy punch and kick together */
extern int cmd_gc_check( PLAYER_WORK *w ) ;	/* forward with the medium punch and kick */
extern int cmd_gc_r_check( PLAYER_WORK *w ) ;	/* the light punch and kick together, the stick not up or down */
extern int cmd_16k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back, then forward with a kick */
extern int cmd_28k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_22p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_22k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down twice with a kick */
extern int com_2k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_646p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236pk_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_632k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_63214pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_63214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_632146p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_632146k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_1632143p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back, forward, down-forward, down, down-back, back, down-forward, with a punch */
extern int cmd_2363214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_2363214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a half circle forward then back to down-back, with a kick */
extern int cmd_2141236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_21416p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_2141236k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_2369k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_2369p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_1236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_6463214k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_64632k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_41236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_41236k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_641236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_641236p2( PLAYER_WORK *w, COM_WORK *cw ) ;	/* cmd_641236p_check's command */
extern int com_641236k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_1239p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_4123641236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_63214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_623p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_623k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_421p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_421k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_412p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_412k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_21416k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* read as down, back, down-back, forward */
extern int cmd_23623k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236236k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same command, its own copy */
extern int cmd_23623p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same as cmd_236236p_check's, its own copy */
extern int cmd_6321463214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* cmd_632163214p_check's command, which it goes on to */
extern int cmd_6321463214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* cmd_632163214k_check's command */
extern int cmd_632163214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_632163214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_623pks( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_421pks( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int round1_p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round with a punch */
extern int round2_p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round twice with a punch */
extern int round2_k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* two turns of the stick with a kick */
extern int round1_k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round with a kick */
extern int com_360pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_46p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, then forward with a punch */
extern int chg_43p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_46k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, then forward with a kick */
extern int chg_16k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back held, then forward with a kick */
extern int com_tame16p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_43k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_28p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down held, then up with a punch */
extern int chg_28k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down held, then up with a kick */
extern int chg_4646p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, forward, back, forward with a punch */
extern int chg_4646k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same with a kick */
extern int com_tame4646pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_1318k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back held, down-forward, down-back, up with a kick */
extern int chg_1318p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same with a punch */
extern int com_tame4646p2( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_tame4646k2( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int rapid_p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the punches pressed fast */
extern int rapid_k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the kicks pressed fast */
extern int com_hold_lp( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light punch held: the level by how long */
extern int com_hold_hp( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_lk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_hk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_LMP_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_LHP_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_MHP_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_LMK_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light and medium kicks held and let go */
extern int schg_LHK_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_MHK_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_start_check( PLAYER_WORK *w ) ;	/* the start button: the taunt */
extern int cmd_236236s_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* with the start button */
extern int cmd_236s_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214s_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern void pl_com_clr( COM_WORK *cw ) ;	/* a command's work cleared */

#endif

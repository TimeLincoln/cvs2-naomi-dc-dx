/* What the grooves allow, the guard, the walk, the round's end and the commands read (pl_sub.c). */
#ifndef PL_SUB_H
#define PL_SUB_H

#include "pl_work.h"

/* pl_sub.c: the moves the grooves allow, the wall jump, the guard, the walk, the round's end, a fighter set up,
   and the commands read each frame */
extern void pl_escape_set( PLAYER_WORK *w ) ;	/* a roll, or a dodge (roll_type -1) */
extern int down_esc_ck( PLAYER_WORK *w ) ;	/* a safe fall asked for */
extern void down_esc_set( PLAYER_WORK *w ) ;
extern int sp_gauge_up_ck( PLAYER_WORK *w ) ;	/* the gauge's charge asked for */
extern void sp_gauge_up_set( PLAYER_WORK *w ) ;
extern int sp_gauge_up( PLAYER_WORK *w ) ;	/* the charge's frame: 1 once the gauge is at its max */
extern void sp_gauge_up_sub( PLAYER_WORK *w ) ;	/* the gauge's max reached, in the grooves that hold it */
extern void pl_gp_calc( PLAYER_WORK *w, Sint32 pts, int no ) ;	/* points to its side's score, and its message (no >= 0) */
extern void gp_judge( PLAYER_WORK *w, Sint8 no ) ;	/* the score's message alone */
extern void sp_gauge_sub( PLAYER_WORK *w ) ;	/* the max's frame: the gauge or its time runs down */
extern int pl_delta_ck( PLAYER_WORK *w ) ;
extern void pl_delta_set( PLAYER_WORK *w ) ;
extern int pl_guard_ck( PLAYER_WORK *w ) ;	/* held back while an attack is out */
extern int pl_guard_ck2( PLAYER_WORK *w ) ;	/* the same */
extern void pl_guard_set( PLAYER_WORK *w ) ;
extern int pl_walk_ck( PLAYER_WORK *w ) ;
extern void pl_walk_set( PLAYER_WORK *w ) ;
extern void pl_walk_rate( PLAYER_WORK *w ) ;
extern int pl_swalk_ck( PLAYER_WORK *w ) ;	/* never */
extern void pl_swalk_set( PLAYER_WORK *w ) ;
extern int pl_win_ck( PLAYER_WORK *w ) ;	/* the opponent beaten, or the round over */
extern void pl_win_set( PLAYER_WORK *w ) ;	/* on to the win, or time over */
extern int pl_here_ck( PLAYER_WORK *w ) ;	/* standing still while the system's here_busy_flag is set */
extern void pl_time_over( PLAYER_WORK *w ) ;	/* the round over by the system: the side it names wins */
extern void pl_to_clr( PLAYER_WORK *w ) ;	/* a move's flags cleared */
extern void pl_type_set( PLAYER_WORK *w ) ;	/* a fighter set up for a round */
extern void pl_walk_sub( PLAYER_WORK *w ) ;	/* the walk's frame */
extern void pl_special_ck( PLAYER_WORK *w ) ;	/* the commands read */
extern void joke_ck( PLAYER_WORK *w ) ;	/* nothing */
extern int oricom_ck( PLAYER_WORK *w ) ;	/* a custom combo asked for */
extern void max_start_set( PLAYER_WORK *w ) ;	/* the max mode started */
extern void pl_range_ck( PLAYER_WORK *w ) ;	/* kept within the screen, the opponent pushed back with it */
extern void catch_range( PLAYER_WORK *w ) ;	/* both fighters kept within it together */
extern void yoke_checker( PLAYER_WORK *w ) ;
extern void pl_type_changer( PLAYER_WORK *w ) ;
extern void pl_yusen_set( PLAYER_WORK *w ) ;	/* the drawing priority (pl_chr_prio) */
extern void oricom_atck_ck( PLAYER_WORK *w ) ;	/* an attack started while the last one's hit holds */
extern void oricom_jatck_ck( PLAYER_WORK *w ) ;	/* the same in the air */

#endif

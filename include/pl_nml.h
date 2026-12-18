/* A fighter's moves by its routine_1, its debug screens and its counts (pl_nml.c). */
#ifndef PL_NML_H
#define PL_NML_H

#include "pl_work.h"

/* pl_nml.c: a fighter's moves by its routine_1: free, hit, throwing, thrown, its win, time over, KO and entrance */
extern void pl_move0( PLAYER_WORK *w ) ;
extern void pl_r_check( PLAYER_WORK *w ) ;
extern int nml_05_ck( PLAYER_WORK *w ) ;	/* nothing calls it */
extern void pl_move1( PLAYER_WORK *w ) ;	/* a fighter hit (routine_1 1) */
extern void dm_air_6_set( PLAYER_WORK *w ) ;
extern int dm_up_ck( PLAYER_WORK *w ) ;	/* nothing calls it */
extern void dm_rate_set( PLAYER_WORK *w, int no ) ;	/* its speeds as it is knocked away */
extern void pl_dm_to_clr( PLAYER_WORK *w ) ;	/* a hit's start: what the last one left cleared */
extern void pl_move2( PLAYER_WORK *w ) ;	/* a fighter throwing (routine_1 2) */
extern void pl_move3( PLAYER_WORK *w ) ;	/* a fighter thrown (routine_1 3) */
extern void pl_move4( PLAYER_WORK *w ) ;	/* (routine_1 4) */
extern void pl_move5( PLAYER_WORK *w ) ;	/* out of time (routine_1 5) */
extern void plxx_lost( PLAYER_WORK *w ) ;	/* every character's time over */
extern void pl_move6( PLAYER_WORK *w ) ;	/* beaten (routine_1 6) */
extern void pl_move7( PLAYER_WORK *w ) ;	/* the entrance (routine_1 7) */
extern int pl_sit_ck( PLAYER_WORK *w ) ;	/* the stick held down */
extern int pl_jump_ck( PLAYER_WORK *w ) ;	/* the stick held up */
extern void pl_jump_rate( PLAYER_WORK *w ) ;	/* a jump's speeds, by its way */
extern void pl_low_jump_set( PLAYER_WORK *w ) ;	/* nothing calls it */
extern int pl_nage_ck( PLAYER_WORK *w ) ;	/* a throw asked for and tried: 1 if it takes */
extern int pl_nage_on( PLAYER_WORK *w ) ;	/* the throw tried: 1 if it takes */
extern void pl_nage_set( PLAYER_WORK *w ) ;	/* on to the throw (routine_1 2) */
extern int pl_atck_ck( PLAYER_WORK *w ) ;	/* an attack's button pressed */
extern void pl_atck_set( PLAYER_WORK *w ) ;	/* on to an attack on the floor */
extern void pl_jatck_set( PLAYER_WORK *w ) ;	/* on to an attack in the air */
extern void pl_atck_sub( PLAYER_WORK *w ) ;	/* an attack's strength and button, by the button pressed */
extern int pl_escape_ck( PLAYER_WORK *w ) ;	/* the roll's buttons, in a groove that rolls or dodges */

/* pl_nml.c: a fighter's debug screens, and its counts made each frame */
extern void pl_debug_disp( PLAYER_WORK *w ) ;
extern void timer_dec_sub( PLAYER_WORK *w ) ;
extern void target_dist( PLAYER_WORK *w ) ;	/* how far it is from the opponent's push box (em_target_dist) */
extern void hit_type_clr( PLAYER_WORK *w ) ;

/* pl0e.c: Morrigan's own dash, which pl_move0 runs for her */
extern void rate0e_run( PLAYER_WORK *w ) ;

#endif

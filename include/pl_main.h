/* The fighters' frame (pl_main.c). */
#ifndef PL_MAIN_H
#define PL_MAIN_H

#include "pl_work.h"

/* pl_main.c: the fighters' frame */
extern void move_player_work( void ) ;
extern void gc_init( PLAYER_WORK *w ) ;	/* the guard at its start */
extern void gc_ctr_set( PLAYER_WORK *w ) ;	/* the guard's level shown */
extern void pl_command_clr( PLAYER_WORK *w ) ;	/* the special moves' command works cleared */
extern void pl_move_2( PLAYER_WORK *w ) ;	/* a fighter's move by its routine_1 */
extern void vit_rcv_time_set( PLAYER_WORK *w ) ;

#endif

/* The computer's play (cpu.c). */
#ifndef CPU_H
#define CPU_H

#include "pl_work.h"

/* cpu.c: the computer's play, by the scripts in its fighter's data */
extern int cpu_req_ck( PLAYER_WORK *w ) ;	/* a request the script left, taken once its attack is out */
extern int em_jatck_ck( PLAYER_WORK *w ) ;	/* an attack in the air, once the opponent is in its reach */
extern int em_guard_ck( PLAYER_WORK *w ) ;	/* the opponent attacking */
extern void em_guard_set( PLAYER_WORK *w ) ;
extern int em_delta_ck( PLAYER_WORK *w ) ;
extern void enemy_read( PLAYER_WORK *w ) ;	/* the computer's frame */
extern int em_eye_ck( PLAYER_WORK *w ) ;
extern void em_eye_set( PLAYER_WORK *w ) ;
extern void em_read_sub( PLAYER_WORK *w ) ;	/* the command read run */
extern void enemy_reset( PLAYER_WORK *w ) ;	/* as it gets up, by its script's first word */
extern void em_init_yu( void ) ;	/* the scripts' errors cleared */

#endif

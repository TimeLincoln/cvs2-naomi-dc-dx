/* The animations (pl_char.c): a fighter's and an effect's, started and moved a frame. */
#ifndef PL_CHAR_H
#define PL_CHAR_H

#include "pl_work.h"

/* the animations */
extern int pl_char_move( PLAYER_WORK *w ) ;	/* the animation moved on a frame; 0x80 once it has ended */
extern void pl_char_set( PLAYER_WORK *w, int tblno, int tblofst ) ;	/* an animation started */
extern void catch_char_set( PLAYER_WORK *w, int tblofst ) ;
extern int char_move( PLAYER_WORK *w ) ;
extern void char_set3( PLAYER_WORK *w, FRAME_DATA *cg ) ;	/* a frame of the animation set */
extern int shell_char_move( PLAYER_WORK *w ) ;	/* an effect's animation moved on a frame */
extern int ef_char_move( PLAYER_WORK *w ) ;	/* an effect's short animation moved on a frame */
extern void ef_char_set( PLAYER_WORK *w, Sint32 *char_top, int tblno ) ;	/* one started from table char_top */

#endif

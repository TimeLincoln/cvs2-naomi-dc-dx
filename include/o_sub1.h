/* Small routines of o_sub1.c the fighters use: random bytes, the demo's start checks, whether a
   work is on the screen, and the direction between two places. */
#ifndef O_SUB1_H
#define O_SUB1_H

#include "pl_work.h"

extern Uint32 Rnd( void ) ;	/* a byte at random */
extern int Start_demo_cut( void ) ;	/* start pressed on a side that plays */
extern int Game_demo_cut( void ) ;	/* start or a button */
extern int Clear_demo_cut( void ) ;	/* the same on the sides that entered, before they play */
extern void pl_screen_ck( PLAYER_WORK *w ) ;	/* does nothing; pl_range_ck passes its work */
extern int screen_in_ck( PLAYER_WORK *w ) ;	/* 1 while the work is on the screen */
extern int screen_lr_ck( PLAYER_WORK *w ) ;	/* across */
extern int scr_in_y_ck( PLAYER_WORK *w ) ;	/* up and down */
extern int caldir_xyz( XYZ *from, XYZ *to ) ;	/* the direction from one place to another, 0 to 255 */
extern void dir_move( PLAYER_WORK *w, Sint16 spd ) ;	/* moved along its dir */

#endif

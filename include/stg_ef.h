/* The stages' own effects (stg_ef.c and each stage's module). */
#ifndef STG_EF_H
#define STG_EF_H

#include "system.h"
#include "pl_work.h"

/* stg_ef.c: the stages' own effects; stage_set_init is in scr.h */
extern void stage_set_move( void ) ;	/* the stage's frame */
extern void stg_ef_main( PLAYER_WORK *ew ) ;	/* a stage model's frame, by the stage */
extern void st00_wk_move( PLAYER_WORK *ew ) ;	/* each stage's models' frame */
extern void st01_wk_move( PLAYER_WORK *ew ) ;
extern void st02_wk_move( PLAYER_WORK *ew ) ;
extern void st03_wk_move( PLAYER_WORK *ew ) ;
extern void st04_wk_move( PLAYER_WORK *ew ) ;
extern void st05_wk_move( PLAYER_WORK *ew ) ;
extern void st06_wk_move( PLAYER_WORK *ew ) ;
extern void st07_wk_move( PLAYER_WORK *ew ) ;
extern void st08_wk_move( PLAYER_WORK *ew ) ;
extern void st09_wk_move( PLAYER_WORK *ew ) ;
extern void st0a_wk_move( PLAYER_WORK *ew ) ;
extern Float stg_tblmove_calc( Float *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* a value along keys spread over time */
extern Float stg_tblrevs_calc( Float *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* the same, from the last key */
extern Sint16 stg_mdlmove_calc( Sint16 *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* the key at now */
extern Float stg_mtnmove_calc_l( TBL_POINT *tbl, int x, int n ) ;	/* motion_float_liner's twin */
extern Sint32 stg_get_initpos( int no ) ;	/* the place in its list of the stage's model no */

#endif

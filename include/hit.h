/* The hits between the fighters (hit.c): the checks, the damage and the gauge. */
#ifndef HIT_H
#define HIT_H

#include "pl_work.h"

/* hit.c: the hits between the two fighters, their points, and the reactions to them */
extern void hit_ck0( void ) ;
extern HIT_ST hit_st0, hit_st1 ;	/* each side's state when it was last hit */
extern Sint8 auto_guard[2] ;	/* each side's */
extern Uint8 hs_timer_tbl[35][2][2] ;
extern Sint8 na_check( void ) ;	/* 0 when a computer's fighter is character 13, 25, 45 or 46 */
extern void no_guard_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void dm_calc_die( PLAYER_WORK *dm_w ) ;
extern void dm_set_h_back( PLAYER_WORK *w ) ;
extern void pl_ck_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* at_w's attack against dm_w's body */
extern int vs_no_hit_ck( PLAYER_WORK *w ) ;	/* 1 when w can be hit */
extern void gp_at_checker( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_ST *st ) ;
extern void score_set( PLAYER_WORK *w ) ;
extern void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w ) ;	/* the combo's count and its hits */
extern void dm_data_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void slow_time_set( PLAYER_WORK *w, Sint8 slow_type ) ;	/* the slow motion at a heavy hit */
extern void auto_grd_time_set( PLAYER_WORK *w ) ;	/* the guard mark shown, while the option is on */
extern Sint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *at_tbl ) ;	/* the parry w makes of a hit, 0 none */
extern void blocking_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 block_kind ) ;	/* w parries at_w's attack */

/* hit.c, next: Just Defend, a hit's damage and the super combo gauge */
extern Sint8 jd_ok_ck( PLAYER_WORK *w, HIT_DATA *hd ) ;	/* the Just Defend w makes of a hit, 0 none */
extern void jd_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 no, HIT_DATA *hd ) ;
extern void shock_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* the way dm_w is knocked */
extern void calc_main( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* the damage of at_w's hit on dm_w */
extern void damage_point_set( PLAYER_WORK *dm_w ) ;
extern void kezuri_calc( PLAYER_WORK *at_w, HIT_DATA *atck_ad ) ;
extern void def_calc( PLAYER_WORK *dm_w ) ;
extern void atck_calc( PLAYER_WORK *w ) ;
extern void sp_point_set( PLAYER_WORK *dm_w ) ;	/* the gauge a hit on dm_w gives each side */
extern void super_calc( PLAYER_WORK *w, Sint16 super_buff ) ;	/* the super combo gauge added to, by the groove */
#ifdef HOST_PORT
extern Sint16 meter_gain( PLAYER_WORK *w, Sint16 gain ) ;	/* a gain of its gauge, by the setup screen's METER GAIN */
#define METER( w, n )	meter_gain( w, n )
#else
#define METER( w, n )	( n )
#endif
extern void super_add( PLAYER_WORK *w, Sint16 super_buff ) ;	/* the gauge an attack gives, but none in the S and K grooves */

/* hit.c, last: the fighters pushed apart, the shots' hits, the boxes met, and a hit that would KO */
extern void oshi_move( void ) ;
extern void pshl_pshl_check( void ) ;
extern void pshl_pl_check( void ) ;
extern int hit_range_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *atck, HIT_BOX *range ) ;
extern int at_shl_ck( PLAYER_WORK *w ) ;	/* 1 for an effect's work, 0 for a fighter's */
extern int dm_die_ck( PLAYER_WORK *w, int no ) ;	/* 1 when w's attack no would beat the opponent */
extern void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w ) ;	/* a hit counted in the attacker's combo */

#endif

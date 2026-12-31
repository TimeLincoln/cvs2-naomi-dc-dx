/* Nakoruru (character 30): her own work. */
#ifndef PL1E_DEF_H
#define PL1E_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint8	hawk_act_no ;	/* 3c4: what Mamahaha is to do */
	Uint8	unk_3c5 ;
	Sint16	pray_timer ;	/* 3c6: the frames left of super combo 2's prayer */
	Uint8	pray_end_flag ;	/* 3c8: set as super combo 2's prayer ends */
	Sint8	hawk_char_no ;	/* 3c9: Mamahaha's picture */
	Uint8	hawk_turn_flag ;	/* 3ca: set as Mamahaha turns back for her */
	Uint8	unk_3cb ;
	Uint8	ride_flag ;	/* 3cc: set while she rides Mamahaha (special move 6, super combo 11) */
	Uint8	hawk_flag ;	/* 3cd: set while Mamahaha is with her */
	Sint16	shot_timer ;	/* 3ce: the frames to Mamahaha's next shot */
	Uint8	unk_3d0 ;
	Sint8	step_no ;	/* 3d1: the step of a throw */
	Sint16	idle_timer ;	/* 3d2: the frames she has stood idle */
	Sint8	slash2_flag ;	/* 3d4: set as move 10's second slash is asked for */
	Uint8	unk_3d5[0x3d8 - 0x3d5] ;
	PLAYER_WORK *slash_w ;	/* 3d8: move 10's slash while it is out */
	PLAYER_WORK *win_ef_w ;	/* 3dc: the effect of the third win pose */
	Uint8	unk_3e0 ;
	Sint8	win_ef_step ;	/* 3e1: in her third win pose, its effect's step (Mamahaha flies to it at 2) */
	Sint8	em_team_no ;	/* 3e2: the opponent's first member, at the start */
} PL1E_LOCAL ;
#define	PL1E_LW( w )	( ( PL1E_LOCAL * )&( w )->local_work[0] )

#endif

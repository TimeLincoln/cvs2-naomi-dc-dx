/* Cammy's own work (character 12). */
#ifndef PL0C_DEF_H
#define PL0C_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	move_timer ;	/* 3c4: the time a Cannon Spike or a press goes on */
	Uint8	drill_flag ;	/* 3c5: set for the Spiral Arrow from the air (the Cannon Drill) */
	Uint8	unk_3c6[0x3ca - 0x3c6] ;
	Sint8	arrow_timer ;	/* 3ca: the time a Spiral Arrow goes on */
	Sint8	hooligan_step ;	/* 3cb: the step of a Hooligan Combination's end */
	Sint16	catch_y ;	/* 3cc: how far above the opponent the Hooligan Combination can catch it */
	Sint16	entry_timer ;	/* 3ce: an entrance's frames left */
	Uint8	strike_flag ;	/* 3d0: set when a kick asks for the Cannon Strike out of the Hooligan Combination */
	Uint8	strike_level ;	/* 3d1: and its strength */
	Uint8	unk_3d2[0x3d4 - 0x3d2] ;
} PL0C_LOCAL ;
#define	PL0C_LW( w )	( ( PL0C_LOCAL * )&( w )->local_work[0] )

#endif

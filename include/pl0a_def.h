/* M. Bison's own work (character 10). */
#ifndef PL0A_DEF_H
#define PL0A_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	unk_3c4[0x3c8 - 0x3c4] ;
#ifdef CVS2_REV2
	Sint16	warp_alpha ;	/* 3c8: how solid he is drawn as he warps, in steps (what follows is 2 bytes sooner) */
#else
	Float	warp_alpha ;	/* 3c8: how solid he is drawn as he warps */
#endif
	Uint8	unk_3cc[0x3cf - 0x3cc] ;
	Uint8	entry_step ;	/* 3cf: the step of an entrance */
	Uint8	diver_drop_flag ;	/* 3d0: set as the Skull Diver is to come down */
	Uint8	press_drop_flag ;	/* 3d1: the same for the Head Press */
	Uint8	turn_flag ;	/* 3d2: set once it has turned to the opponent on the way down */
	Uint8	unk_3d3 ;
} PL0A_LOCAL ;
#define	PL0A_LW( w )	( ( PL0A_LOCAL * )&( w )->local_work[0] )

#endif

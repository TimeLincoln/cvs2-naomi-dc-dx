/* Raiden (character 24): his own work. */
#ifndef PL18_DEF_H
#define PL18_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	rush_follow ;	/* 3c4: the follow-up asked for during special move 7: 1 by a punch, 2 by a kick */
	Uint8	air_timer ;	/* 3c5: the entrance's wait, and the drop kick's time in the air */
	Uint8	unk_3c6[0x3cb - 0x3c6] ;
	Uint8	charge_step ;	/* 3cb: the step of super combo 12's charge */
	Uint8	unk_3cc ;
	Uint8	em_land_flag ;	/* 3cd: set once the opponent thrown by special move 6 has landed */
} PL18_LOCAL ;
#define	PL18_LW( w )	( ( PL18_LOCAL * )&( w )->local_work[0] )

#endif

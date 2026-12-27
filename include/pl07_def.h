/* Blanka's own work (character 7). */
#ifndef PL07_DEF_H
#define PL07_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	move_timer ;	/* 3c4: a move's count: the roll's time, the taunt's turns */
	Uint8	unk_3c5[0x3c9 - 0x3c5] ;
	Uint8	keep_flag ;	/* 3c9: set while a punch keeps the Electric Thunder on */
	Uint16	thunder_btn ;	/* 3ca: the Electric Thunder's strength, by its punch's button bit */
	Uint16	punch_on ;	/* 3cc: the punches held */
	Uint16	hazard_kick ;	/* 3ce: the kicks of the Tropical Hazard's command */
} PL07_LOCAL ;
#define	PL07_LW( w )	( ( PL07_LOCAL * )&( w )->local_work[0] )

#endif

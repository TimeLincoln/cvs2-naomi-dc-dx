/* Chun-Li's own work (character 2). */
#ifndef PL02_DEF_H
#define PL02_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	keep_flag ;	/* 3c4: set while a kick keeps the Hyakuretsu Kyaku on */
	Uint8	prop_kick_flag ;	/* 3c5: set when the entrance's prop is kicked away */
	Uint8	move_step ;	/* 3c6: a move's step: the entrance's, or a throw's */
	Uint8	unk_3c7 ;
	Uint16	kick_btn ;	/* 3c8: the Hyakuretsu Kyaku's strength, by its kick's button bit */
	Uint16	kick_on ;	/* 3ca: the kicks held */
} PL02_LOCAL ;
#define	PL02_LW( w )	( ( PL02_LOCAL * )&( w )->local_work[0] )

#endif

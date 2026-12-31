/* Kim Kaphwan (character 21): his own work. */
#ifndef PL15_DEF_H
#define PL15_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	kick2_no ;	/* 3c4: the heavy kick's second kick, an animation */
	Uint8	kick2_sw ;	/* 3c5: the button that gives it, while it is held */
	Uint8	turn_flag ;	/* 3c6: the Hienzan's turn, set once it has turned over */
	Uint8	houou_flag ;	/* 3c7: set once the Haki Kyaku has gone into the Houou Kyaku */
	Uint8	haki_level ;	/* 3c8: the Haki Kyaku's strength, kept */
	Uint8	miss_timer ;	/* 3c9: set to 30 as the Houou Kyaku misses */
} PL15_LOCAL ;
#define	PL15_LW( w )	( ( PL15_LOCAL * )&( w )->local_work[0] )

#endif

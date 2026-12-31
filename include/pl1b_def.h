/* Benimaru (character 27): his own work. */
#ifndef PL1B_DEF_H
#define PL1B_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	follow_flag ;	/* 3c4: set when move 2's follow-up is asked for */
	Uint8	follow_level ;	/* 3c5: the follow-up's strength */
	Uint8	grab_hit_flag ;	/* 3c6: on the Dreamcast, set once a grab's first hit is in */
} PL1B_LOCAL ;
#define	PL1B_LW( w )	( ( PL1B_LOCAL * )&( w )->local_work[0] )

#endif

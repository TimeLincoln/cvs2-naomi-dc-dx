/* Yuri (character 28): her own work. */
#ifndef PL1C_DEF_H
#define PL1C_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	rush_timer ;	/* 3c4: the frames left of move 3's rush */
	Uint8	follow_flag ;	/* 3c5: set when move 4's follow-up is asked for */
} PL1C_LOCAL ;
#define	PL1C_LW( w )	( ( PL1C_LOCAL * )&( w )->local_work[0] )

#endif

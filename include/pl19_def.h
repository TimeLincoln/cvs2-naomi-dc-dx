/* Rugal (character 25): his own work. */
#ifndef PL19_DEF_H
#define PL19_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	sp_timer ;	/* 3c4: the Kaiser Wave's charge, and the God Press's frames left */
	Uint8	kaiser_level ;	/* 3c5: the Kaiser Wave's level */
	Uint8	unk_3c6 ;	/* 3c6, 3c7: cleared as a Kaiser Wave is thrown */
	Uint8	unk_3c7 ;
	Sint16	bounce_flag ;	/* 3c8: the Gigantic Pressure's bounce along the ground */
	Uint8	unk_3ca ;
} PL19_LOCAL ;
#define	PL19_LW( w )	( ( PL19_LOCAL * )&( w )->local_work[0] )

#endif

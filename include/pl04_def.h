/* Zangief's own work (character 4). */
#ifndef PL04_DEF_H
#define PL04_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	unk_3c4[0x3c9 - 0x3c4] ;
	Uint8	move_step ;	/* 3c9: a move's step: the entrance's, or a throw's */
	Uint8	fall_se_flag ;	/* 3ca: set once a super combo's fall has made its sound */
	Uint8	unk_3cb ;
} PL04_LOCAL ;
#define	PL04_LW( w )	( ( PL04_LOCAL * )&( w )->local_work[0] )

#endif

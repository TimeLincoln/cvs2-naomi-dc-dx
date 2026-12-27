/* Balrog (character 32): his own work. */
#ifndef PL20_DEF_H
#define PL20_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	unk_3c4[0x3c8 - 0x3c4] ;
	Sint32	punch_cnt ;	/* 3c8: the Turn Punch's level; the Crazy Buffalo's punches left */
	Sint32	punch_max ;	/* 3cc: the Crazy Buffalo's punches */
} PL20_LOCAL ;
#define	PL20_LW( w )	( ( PL20_LOCAL * )&( w )->local_work[0] )

#endif

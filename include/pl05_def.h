/* Dhalsim's own work (character 5). */
#ifndef PL05_DEF_H
#define PL05_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	move_timer ;	/* 3c4: a count of frames in his moves, as the teleport's time out of sight */
	Uint8	unk_3c5 ;
	Uint8	win_step ;	/* 3c6: the win pose's step */
	Uint8	air_move_flag ;	/* 3c7: set once a move in the air is used, till he lands */
	Sint16	warp_em_x ;	/* 3c8: the opponent's place in x as the teleport starts */
	Sint16	warp_dist ;	/* 3ca: how far he has come from it */
#ifdef CVS2_REV2
	Sint32	warp_alpha ;	/* 3cc: how solid he is drawn as he goes and comes, in steps */
#else
	Float	warp_alpha ;	/* 3cc: how solid he is drawn as he goes and comes */
#endif
} PL05_LOCAL ;
#define	PL05_LW( w )	( ( PL05_LOCAL * )&( w )->local_work[0] )

#endif

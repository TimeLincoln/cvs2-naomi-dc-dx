/* Morrigan's own work (character 14). */
#ifndef PL0E_DEF_H
#define PL0E_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint8	move_timer ;	/* 3c4: a count of frames in her moves */
	Sint8	kick_hit_cnt ;	/* 3c5: the hits of her kick down from the air */
	Uint8	unk_3c6[2] ;
	Sint32	hold_x ;	/* 3c8: how far in x she holds the opponent in the Darkness Illusion */
	Uint8	unk_3cc[4] ;
	Sint8	illusion_char ;	/* 3d0: the Darkness Illusion's first animation, 29 from the floor and 34 from the air */
	Uint8	hold_flag ;	/* 3d1: set while the Darkness Illusion holds the opponent */
	Sint8	win_step ;	/* 3d2: the step of her flying win pose */
	Uint8	unk_3d3 ;
} PL0E_LOCAL ;
#define	PL0E_LW( w )	( ( PL0E_LOCAL * )&( w )->local_work[0] )

#endif

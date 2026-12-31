/* E. Honda's own work (character 6). */
#ifndef PL06_DEF_H
#define PL06_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	move_timer ;	/* 3c4: a move's count, as the Oni-Musou's flight time */
	Uint8	throw_step ;	/* 3c5: the throw's step */
	Uint16	slap_btn ;	/* 3c6: the slaps' strength, by its punch's button bit */
	Uint16	punch_on ;	/* 3c8: the punches held */
	Uint8	keep_flag ;	/* 3ca: set when a punch keeps the slaps going */
	Uint8	unk_3cb ;
} PL06_LOCAL ;
#define	PL06_LW( w )	( ( PL06_LOCAL * )&( w )->local_work[0] )

#endif

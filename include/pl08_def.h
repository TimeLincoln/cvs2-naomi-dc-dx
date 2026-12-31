/* Vega's own work (character 8). */
#ifndef PL08_DEF_H
#define PL08_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	claw_flag ;	/* 3c4: set while he has his claw */
	Uint8	mask_flag ;	/* 3c5: set while he has his mask; while 0, the hits he takes and gives are changed */
	Uint8	claw_hit_flag ;	/* 3c6: set as he is hit, for the claw to take it */
	Uint8	mask_hit_flag ;	/* 3c7: set as he is hit, for the mask to take it */
	Sint16	dive_y ;	/* 3c8: the height the Sky High Claw dives to */
	Uint8	swipe_flag ;	/* 3ca: set once the Sky High Claw's swipe starts */
	Uint8	pose_step ;	/* 3cb: the step of a win pose or an entrance */
} PL08_LOCAL ;
#define	PL08_LW( w )	( ( PL08_LOCAL * )&( w )->local_work[0] )

#endif

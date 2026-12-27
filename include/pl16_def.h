/* Geese Howard (character 22): his own work. */
#ifndef PL16_DEF_H
#define PL16_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	storm_end_flag ;	/* 3c4: set as the Raging Storm's last part starts */
	Uint8	rave_cnt ;	/* 3c5: the Deadly Rave's blows so far */
	Uint8	reppu_flag ;	/* 3c6: set once the Reppuken is thrown */
	Uint8	rave_next_flag ;	/* 3c7: set as the Deadly Rave's next button is pressed in time */
	Uint8	step_no ;	/* 3c8: the step of an entrance or a throw */
	Uint8	storm_hit_cnt ;	/* 3c9: the Raging Storm's hits still to come */
} PL16_LOCAL ;
#define	PL16_LW( w )	( ( PL16_LOCAL * )&( w )->local_work[0] )

#endif

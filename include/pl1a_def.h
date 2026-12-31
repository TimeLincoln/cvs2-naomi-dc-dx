/* Vice (character 26): her own work. */
#ifndef PL1A_DEF_H
#define PL1A_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	move_timer ;	/* 3c4: the frames left of a dive or a slide */
	Uint8	move_cnt ;	/* 3c5: the frames of a dive or a slide so far */
	Uint8	ef_no ;	/* 3c6: the effect a throw's frame last asked for */
	Uint8	unk_3c7 ;
	Uint8	dust_flag ;	/* 3c8: set once a dive's first dust is out */
	Uint8	follow_flag ;	/* 3c9: the follow-up asked for during moves 4 and 5 */
} PL1A_LOCAL ;
#define	PL1A_LW( w )	( ( PL1A_LOCAL * )&( w )->local_work[0] )

#endif

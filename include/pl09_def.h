/* Sagat's own work (character 9). */
#ifndef PL09_DEF_H
#define PL09_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	hit1_flag ;	/* 3c4: set once the hold's first knee is under way */
	Uint8	unk_3c5 ;
	Uint8	escape_flag ;	/* 3c6: set as the one held breaks out */
} PL09_LOCAL ;
#define	PL09_LW( w )	( ( PL09_LOCAL * )&( w )->local_work[0] )

#endif

/* Kyosuke's own work (character 37), on the Dreamcast. */
#ifndef PL25_DEF_H
#define PL25_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	upper_flag ;	/* 3c4: set while his Cross Cutter's upper cutter is out */
} PL25_LOCAL ;
#define	PL25_LW( w )	( ( PL25_LOCAL * )&( w )->local_work[0] )

#endif

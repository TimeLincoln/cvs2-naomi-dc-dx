/* Akuma's own work (character 13). */
#ifndef PL0D_DEF_H
#define PL0D_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	ashura_flag ;	/* 3c4: set as the Ashura Senkuu starts; never read (as Shin Gouki's) */
	Uint8	unk_3c5[0x3c8 - 0x3c5] ;
} PL0D_LOCAL ;
#define	PL0D_LW( w )	( ( PL0D_LOCAL * )&( w )->local_work[0] )

#endif

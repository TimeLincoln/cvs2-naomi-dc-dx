/* Evil Ryu's own work (character 15). */
#ifndef PL0F_DEF_H
#define PL0F_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	ashura_flag ;	/* 3c4: set as the Ashura Senkuu starts; never read (as Shin Gouki's) */
	Uint8	unk_3c5[0x3c8 - 0x3c5] ;
} PL0F_LOCAL ;
#define	PL0F_LW( w )	( ( PL0F_LOCAL * )&( w )->local_work[0] )

#endif

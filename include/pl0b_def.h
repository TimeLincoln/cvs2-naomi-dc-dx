/* Sakura's own work (character 11). */
#ifndef PL0B_DEF_H
#define PL0B_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	hadou_btn_flag ;	/* 3c4: set when the held Hadouken's button is pressed again */
	Uint8	unk_3c5 ;
	Uint8	hadou_level ;	/* 3c6: the held Hadouken's size, 0 to 2 */
	Uint8	shot_end_flag ;	/* 3c7: set by her Hadouken when it is done */
	Uint8	shunpuu2_flag ;	/* 3c8: set when a second Shunpuukyaku is asked for */
	Uint8	shunpuu2_level ;	/* 3c9: and its strength */
	Uint8	win_step ;	/* 3ca: the step of a win pose */
	Uint8	kick_hit_cnt ;	/* 3cb: the kick down's hits */
	Uint8	entry_timer ;	/* 3cc: an entrance's frames left */
	Uint8	unk_3cd ;
	Uint8	otoshi_punch_flag ;	/* 3ce: set once a punch is in the Sakura Otoshi */
} PL0B_LOCAL ;
#define	PL0B_LW( w )	( ( PL0B_LOCAL * )&( w )->local_work[0] )

#endif

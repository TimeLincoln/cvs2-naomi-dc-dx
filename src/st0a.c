/* Stage 10's models: it has only the one kind, still. */
#include "system.h"
#include "work.h"
#include "stg_ef.h"

static void st0a_00_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 10 model's frame, by its kind				*/
/****************************************************************/
void st0a_wk_move( PLAYER_WORK *ew )
{
	static void ( *st0a_wk_jmp_tbl[1] )( PLAYER_WORK *ew ) = {
		st0a_00_move,
	} ;

	/* a stage effect's bytes: type its routine (st0a_wk_jmp_tbl) */
	st0a_wk_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st0a_00_move( PLAYER_WORK *ew )
{
	ew->in_screen = 1 ;
}

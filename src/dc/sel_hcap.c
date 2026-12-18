/* The home game's character select: the handicap's pieces, its stars and its frame. */
#include "dc.h"
#include "scr.h"

void esel_work_mov06( PLAYER_WORK *w ) ;
void esel_work_mov06_00( PLAYER_WORK *w ) ;
void esel_work_mov06_01( PLAYER_WORK *w ) ;

/* the handicap's pieces, by id's high bits */
void esel_work_mov06( PLAYER_WORK *w )
{
	static void ( *sel_obj_6_jmp[] )( PLAYER_WORK *w ) = {
		esel_work_mov06_00, esel_work_mov06_01,
	} ;
	int no ;

	no = w->id / 16 ;
	sel_obj_6_jmp[no]( w ) ;
}

/* a star of a side's handicap (id: the side by eight, and the star), shown while the handicap
   is above it */
void esel_work_mov06_00( PLAYER_WORK *w )
{
	Sint8 side, no ;

	side = w->id / 8 ;
	no = w->id % 8 ;
	if( player_work[side].rate_y != 5 ){
		w->in_screen = 0 ;
		return ;
	}
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->draw_type |= OBJ_FADE ;
		w->col = ( esel_fad_tbl + 1 )[side] ;
	}
	if( SelectWork.now_sel_no[side] < no + 1 ) w->in_screen = 0 ;
	else w->in_screen = 1 ;
}

/* the handicap's frame of a side, faded in, and flashed once the side is done */
void esel_work_mov06_01( PLAYER_WORK *w )
{
	Sint8 side ;

	side = w->id % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		esel_com_blink00_ini( w, 0, 5, 32 ) ;
		w->in_screen = 0 ;
		break ;
	case 1:
		if( player_work[side].rate_y != 5 ){
			esel_com_blink00_mov( w ) ;
			break ;
		}
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 2:
		if( SelectWork.sel_wait_flag[side] ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			w->col = esel_fad_tbl[0] ;
			return ;
		}
		esel_com_blink00_mov( w ) ;
		break ;
	case 3:
		if( -- w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->col = esel_fad_tbl[5] ;
			return ;
		}
		w->col = esel_fad_tbl[( ( w->timer0 / 2 ) % 2 ) * 5] ;
		break ;
	case 4:
		if( player_work[side].rate_y != 3 ) w->routine_0 ++ ;
		break ;
	}
}

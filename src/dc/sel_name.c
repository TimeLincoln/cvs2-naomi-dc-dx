/* The home game's character select: the names of each side's members, the steps' frames, and the
   first of the order's pieces. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#ifdef HOST_PORT
#include "../../ports/port/include/cvs_fonts.h"
extern Sint8 as_home[2] ;	/* sel_side.c */
#endif


void esel_work_mov07( PLAYER_WORK *w ) ;
void esel_work_mov08( PLAYER_WORK *w ) ;
void esel_work_mov09( PLAYER_WORK *w ) ;
void esel_work_mov09_00( PLAYER_WORK *w ) ;
extern void esel_work_mov09_01( PLAYER_WORK *w ) ;
extern void esel_work_mov09_02( PLAYER_WORK *w ) ;

/* the name of a member of a side's team (id: the side by three, and the member) */
void esel_work_mov07( PLAYER_WORK *w )
{
	Sint8 side, no, pl_no ;

	side = w->id / 3 ;
	no = w->id % 3 ;
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		esel_com_blink00_ini( w, 0, 4, 32 ) ;
	}
	esel_com_blink00_mov( w ) ;
	w->draw_type &= ~OBJ_FADE ;
	w->draw_type &= ~OBJ_UV_SCROLL ;
	if( player_work[side].rate_y != 1 && player_work[side].rate_y != 6 ){
		w->in_screen = 0 ;
		return ;
	}
	if( no <= player_work[side].team_cnt ){
		w->in_screen = 1 ;
		if( no == player_work[side].team_cnt ){
			w->draw_type |= OBJ_FADE ;
			pl_no = player_work[side].pl_type ;
			if( SelectWork.sel_wait_flag[side] ) w->in_screen = 0 ;
			else if( SelectWork.now_sel_no[side] == SEL_DC_RANDOM_C || SelectWork.now_sel_no[side] == SEL_DC_RANDOM_S ) pl_no = SelectWork.rnd_pl_type[side] ;
			else if( player_work[side].rate_gx ) pl_no = SelectWork.rnd_pl_type[side] ;
			else if( SelectWork.now_sel_no[side] == SEL_DC_END && !Sys->fix_mode && player_work[side].team_cnt ) w->in_screen = 0 ;
			else if( pl_no == SEL_DC_END || pl_no == -1 ) w->in_screen = 0 ;
		} else {
			pl_no = player_work[side].team_pl_type[no] ;
		}
		if( pl_no < PL_MAX ){
			Sint8 x, y ;

			w->draw_type |= OBJ_UV_SCROLL ;
			x = sel_name_tbl[pl_no] / 16 ;
			y = sel_name_tbl[pl_no] % 16 ;
			w->scroll_u = x * 85.0f / 256.0f ;
			w->scroll_v = y * 16.0f / 256.0f ;
		}
	} else {
		w->in_screen = 0 ;
	}
}

/* a step's frame of a side (id: the side by sixteen, and the step), shown in that step; the
   stage's, step 3, for either side */
void esel_work_mov08( PLAYER_WORK *w )
{
	Sint8 side, step ;

	side = w->id / 16 ;
	step = w->id % 16 ;
	if( step == 3 ){
		w->in_screen = 0 ;
		if( player_work[0].rate_y == step || player_work[1].rate_y == step ) w->in_screen = 1 ;
	} else {
		if( step == player_work[side].rate_y ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		if( !( SelectWork.keep_sanka_flag & ( 1 << side ) ) ) w->in_screen = 0 ;
	}
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		esel_com_blink00_ini( w, 0, 4, 32 ) ;
	}
	esel_com_blink00_mov( w ) ;
	if( SelectWork.sel_wait_flag[side] ) w->draw_type &= ~OBJ_FADE ;
	else w->draw_type |= OBJ_FADE ;
#ifdef HOST_PORT	/* the groove's step, for an assist type: its own name, in the same letters and pulse */
	if( step == 0 && w->in_screen && as_home[side] ){
		static const char str[] = "ASSIST SELECT" ;
		Float x = ( side ? 463.0f : 181.0f ) - host_style_width( CVS_FONT_PLAIN, str, 13.0f ) / 2.0f ;
		int c = SelectWork.sel_wait_flag[side] ? 255 : ( int )( w->col.r * 255.0f ) ;

		w->in_screen = 0 ;
		host_style_text( CVS_FONT_PLAIN, x + 1.0f, 427.0f, 3.01f, str, 13.0f, 0xff000000 ) ;
		host_style_text( CVS_FONT_PLAIN, x, 426.0f, 3.0f, str, 13.0f, 0xff000000 | c << 16 | c << 8 | c ) ;
	}
#endif
}

/* the order's pieces (id: the piece by sixteen, and the side), shown in the order's step */
void esel_work_mov09( PLAYER_WORK *w )
{
	static void ( *sel_obj_9_jmp[] )( PLAYER_WORK *w ) = {
		esel_work_mov09_00, esel_work_mov09_01, esel_work_mov09_02,
	} ;
	Sint8 no, side ;

	no = w->id / 16 ;
	side = w->id % 16 ;
	if( player_work[side].rate_y == 2 ) w->in_screen = 1 ;
	else w->in_screen = 0 ;
	sel_obj_9_jmp[no]( w ) ;
}

/* the order's frame of a side, faded in, and flashed once the side is done */
void esel_work_mov09_00( PLAYER_WORK *w )
{
	int side ;

	side = w->id % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		esel_com_blink00_ini( w, 0, 5, 32 ) ;
		w->pos.z = -70.01f ;
		w->in_screen = 0 ;
		break ;
	case 1:
		if( player_work[side].rate_y == 2 ){
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		esel_com_blink00_mov( w ) ;
		break ;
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
		if( player_work[side].rate_y != 2 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		}
		break ;
	}
}

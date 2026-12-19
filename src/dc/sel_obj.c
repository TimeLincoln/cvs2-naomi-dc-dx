/* The home game's character select: the pieces of its screen drawn for each side, the stage's
   picture and the title's last piece. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#ifdef HOST_PORT
#include "../../ports/port/include/cvs_fonts.h"
#endif


void esel_work_mov02_01( PLAYER_WORK *w ) ;
void esel_work_mov03( PLAYER_WORK *w ) ;
void esel_work_mov04( PLAYER_WORK *w ) ;
void esel_work_mov05( PLAYER_WORK *w ) ;
static void esel_work_mov05_sub0( PLAYER_WORK *w ) ;

/* the title's model, by the system's fix_mode, in the arcade's modes */
void esel_work_mov02_01( PLAYER_WORK *w )
{
	Sint8 tbl[4] = { 0, 1, -1, 2 } ;
	Sint8 type, no ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		type = SelectWork.freeDT ;
		if( type == 1 || type == 0 || type == 5 ){
			no = tbl[Sys->fix_mode] ;
			if( no >= 0 ){
				w->obj_no = w->rate_x + tbl[Sys->fix_mode] ;
				w->obj = scene_head->obj[w->rate_x + tbl[Sys->fix_mode]] ;
				w->in_screen = 1 ;
			}else w->in_screen = 0 ;
		}else w->in_screen = 0 ;
	}
}

/* a side's piece by its character (id: the side, and its kind) */
void esel_work_mov03( PLAYER_WORK *w )
{
	Sint8 side, n, no ;

	side = w->id % 2 ;
	n = w->id / 2 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		no = SelectWork.now_sel_no[side] ;
		w->pos = esel_crspos_tbl[no] ;
		if( w->id == 1 ) w->pos.z = -89.99f ;
		else if( n == 1 ) w->pos.z = -89.97f ;
		else if( n == 2 ) w->pos.z = ( side == 0 ) ? -89.75f : -89.78f ;
		if( n == 1 ) esel_cur_blink_ini( w, side + 6 ) ;
		else esel_cur_blink_ini( w, 0 ) ;
		w->in_screen = 0 ;
		break ;
	case 1:
		if( n == 1 ) esel_cur_blink_mov( w, side + 6 ) ;
		else esel_cur_blink_mov( w, 0 ) ;
		if( player_work[side].rate_y != 1 ){
			w->in_screen = 0 ;
			return ;
		}
		if( player_work[side].routine_0 > 2 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
			return ;
		}
		if( SelectWork.now_sel_no[side] == SEL_DC_RANDOM_C || SelectWork.now_sel_no[side] == SEL_DC_RANDOM_S ) no = SelectWork.now_sel_no[side] ;
		else if( player_work[side].rate_gx ) no = player_work[side].rate_gx ;
		else if( SelectWork.now_sel_no[side] == SEL_DC_END && !Sys->fix_mode && player_work[side].team_cnt ) no = SelectWork.now_sel_no[side] ;
		else if( player_work[side].pl_type == -1 ) no = player_work[side].team_pl_type[player_work[side].team_cnt - 1] ;
		else no = player_work[side].pl_type ;
		w->pos.x = esel_crspos_tbl[no].x ;
		w->pos.y = esel_crspos_tbl[no].y ;
		w->in_screen = 1 ;
		break ;
	}
}

#ifdef HOST_PORT
extern Sint8 ex_pick[2] ;
extern Sint8 mix_cursor[2] ;
extern Sint8 as_home[2], as_home_cur[2] ;
extern void assist_numeral( Float x, Float y, Float z, Float h, int type, int lit, Float black, Float white ) ;	/* select.c */
extern void mix_label( Float cx, Float y, Float z, Float height, Uint32 argb ) ;
extern void ex_label( int k, Float cx, Float y, Float z, Float height, Uint32 argb ) ;
#endif

#ifdef HOST_PORT
/* what each character's assists are, I to III, by the kinds Marvel vs. Capcom 2 names them: by the moves in the notes' assist set */
static const char as_kind[PL_MAX][4] = {
	[PL_RYU] = "APE",
	[PL_KEN] = "APE",
	[PL_CHUN_LI] = "PGE",
	[PL_GUILE] = "PAR",
	[PL_ZANGIEF] = "GTD",
	[PL_DHALSIM] = "PGA",
	[PL_HONDA] = "GDT",
	[PL_BLANKA] = "ADG",
	[PL_VEGA] = "ADE",
	[PL_SAGAT] = "PAD",
	[PL_BISON] = "DVE",
	[PL_SAKURA] = "DPE",
	[PL_CAMMY] = "ADE",
	[PL_AKUMA] = "PAE",
	[PL_MORRIGAN] = "APT",
	[PL_EVIL_RYU] = "APE",
	[PL_KYO] = "ADE",
	[PL_IORI] = "APT",
	[PL_TERRY] = "APD",
	[PL_RYO] = "APD",
	[PL_MAI] = "GPD",
	[PL_KIM] = "AGE",
	[PL_GEESE] = "PDE",
	[PL_YAMAZAKI] = "EDT",
	[PL_RAIDEN] = "VDT",
	[PL_RUGAL] = "APD",
	[PL_VICE] = "EDT",
	[PL_BENIMARU] = "ADT",
	[PL_YURI] = "APD",
	[PL_KING] = "APE",
	[PL_NAKORURU] = "PDE",
	[PL_OROCHI_IORI] = "APD",
	[PL_BALROG] = "DAG",
	[PL_DAN] = "PAE",
	[PL_JOE] = "APD",
	[PL_EAGLE] = "GDE",
	[PL_MAKI] = "GER",
	[PL_KYOSUKE] = "PAE",
	[PL_ATHENA] = "APT",
	[PL_CHANG] = "GDT",
	[PL_TODOH] = "APT",
	[PL_ROCK] = "APD",
	[PL_HIBIKI] = "GDE",
	[PL_HAOHMARU] = "APE",
	[PL_YUN] = "ADT",
	[PL_SHIN_GOUKI] = "PAE",
	[PL_GOD_RUGAL] = "APD",
	[PL_ROLENTO] = "GPE",
} ;

static const char *as_kind_name( char kind )
{
	switch( kind ){
	case 'A': return "ANTI-AIR" ;
	case 'P': return "PROJECTILE" ;
	case 'E': return "EXPANSION" ;
	case 'D': return "DASH" ;
	case 'G': return "GROUND" ;
	case 'T': return "THROW" ;
	case 'R': return "AIR THROW" ;
	}
	return "VARIETY" ;
}

/* the three of the side's last fighter, where the team's names stand, the cursor's lit: flash in the flash of the one chosen */
static void as_rows( int side, int flash )
{
	const PLAYER_WORK *p = &player_work[side] ;
	int i, lit, no = p->team_cnt > 0 ? p->team_pl_type[p->team_cnt - 1] : 0 ;
	Float x = side ? 282.0f : 0.0f, y ;

	if( no < 0 || no >= PL_MAX ) return ;
	for( i = 0 ; i < 3 ; i ++ ){
		const char *str = as_kind_name( as_kind[no][i] ) ;

		lit = i == as_home_cur[side] ;
		y = 349.0f + i * 23.0f ;
		assist_numeral( x + 127.0f, y + 7.5f, 3.0f, 15.0f, i, lit ? 1 + flash : 0, 2.0f, 0.0f ) ;
		host_style_text( CVS_FONT_PLAIN, x + 145.0f, y + 2.0f, 3.01f, str, 13.0f, 0xff000000 ) ;
		host_style_text( CVS_FONT_PLAIN, x + 144.0f, y + 1.0f, 3.0f, str, 13.0f, !lit ? 0xff707070 : flash ? 0xffffff00 : 0xffffffff ) ;
	}
}
#endif

/* a side's piece by its fighter's groove, flashing once the side is done */
void esel_work_mov04( PLAYER_WORK *w )
{
	register Sint8 no ;
	Sint8 obj ;		/* which name's model */
	Sint8 key ;		/* and whether it has changed */

	if( !( SelectWork.keep_sanka_flag & ( 1 << w->id ) ) || player_work[w->id].rate_y ){
		w->in_screen = 0 ;
	} else {
		no = player_work[w->id].groove ;
		obj = key = no ;
#ifdef HOST_PORT	/* an EX groove's name goes by which of the eight it is, not by the side's place */
		if( no >= 6 ){
			key = 6 + ex_pick[w->id] ;
			obj = ex_pick[w->id] < 2 ? 6 + ex_pick[w->id] : no ;
		}
#endif
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->dir = key ;
			esel_com_blink00_ini( w, no + 9, 0, 32 ) ;
			w->obj_no = w->rate_x + obj ;
			w->obj = scene_head->obj[w->rate_x + obj] ;
			w->in_screen = 1 ;
			break ;
		case 1:
			if( SelectWork.sel_wait_flag[w->id] ){
				w->routine_0 ++ ;
				w->timer0 = 0 ;
				w->col = ( esel_fad_tbl + 9 )[no] ;
				return ;
			}
			if( w->dir != key ){
				w->dir = key ;
				esel_com_blink00_ini( w, no + 9, 0, 32 ) ;
				w->obj_no = w->rate_x + obj ;
				w->obj = scene_head->obj[w->rate_x + obj] ;
			} else {
				esel_com_blink00_mov( w ) ;
			}
			break ;
		case 2:
#ifdef HOST_PORT	/* mixed: the side picks again, a fighter at a time */
			if( !SelectWork.sel_wait_flag[w->id] ){
				w->routine_0 = 1 ;
				w->dir = -1 ;
				break ;
			}
#endif
			w->timer0 ++ ;
			if( ( w->timer0 / 2 ) % 2 ) w->col = esel_fad_tbl[0] ;
			else w->col = ( esel_fad_tbl + 9 )[no] ;
			break ;
		}
#ifdef HOST_PORT	/* the third to the eighth have no model */
		if( no >= 6 ){
			if( ex_pick[w->id] >= 2 ){
				w->in_screen = 0 ;
				ex_label( ex_pick[w->id], w->id ? 462.0f : 180.0f, 366.0f, 3.0f, 22.0f,
					w->routine_0 == 2 && ( w->timer0 / 2 ) % 2 ? 0xffffff00 : 0 ) ;
			} else w->in_screen = 1 ;
		} else w->in_screen = 1 ;
		if( as_home[w->id] ){	/* a fighter's assist type, chosen in the same place */
			w->in_screen = 0 ;
			as_rows( w->id, w->routine_0 == 2 && ( w->timer0 / 2 ) % 2 ) ;
		}
		if( mix_cursor[w->id] ){
			w->in_screen = 0 ;
			mix_label( w->id ? 461.0f : 179.0f, 369.0f, 3.0f, 15.0f, w->routine_0 == 2 && ( w->timer0 / 2 ) % 2 ? 0xffffff00 : 0 ) ;
		}
#endif
	}
}

/* the stage's picture and its frame, in the select's stage step */
void esel_work_mov05( PLAYER_WORK *w )
{
	if( player_work[0].rate_y != 3 && player_work[1].rate_y != 3 ){
		w->draw_type &= ~OBJ_UV_SCROLL ;
		w->in_screen = 0 ;
		return ;
	}
	w->in_screen = 1 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE | OBJ_UV_SCROLL ;
		w->scale = sel_obj_scale[1] ;
		w->timer1 = 16 ;
		w->rot.y = 0.0625f ;
		if( w->id == 1 ){
			esel_work_mov05_sub0( w ) ;
			break ;
		}
		w->draw_type |= OBJ_FADE ;
		esel_com_blink00_ini( w, 0, 3, 32 ) ;
		break ;
	case 1:
		if( -- w->timer1 <= 0 ){
			w->routine_0 ++ ;
			w->draw_type &= ~OBJ_SCALE ;
			return ;
		}
		if( w->id == 0 ) esel_com_blink00_mov( w ) ;
		w->scale.y += w->rot.y ;
		break ;
	case 2:
		if( w->id == 1 ) esel_work_mov05_sub0( w ) ;
		else esel_com_blink00_mov( w ) ;
		if( SelectWork.sel_wait_flag[0] | SelectWork.sel_wait_flag[1] ){
			w->routine_0 ++ ;
			w->col = esel_fad_tbl[0] ;
			w->timer1 = 32 ;
		}
		break ;
	case 3:
		if( -- w->timer1 <= 0 ){
			w->routine_0 ++ ;
			return ;
		}
		if( w->id == 0 ){
			w->col = esel_fad_tbl[0] ;
			if( ( w->timer1 / 2 ) % 2 ) w->col = esel_fad_tbl[3] ;
		}
		break ;
	}
}

/* the stage's picture: its texture scrolled to the stage's cell, two across and six down */
static void esel_work_mov05_sub0( PLAYER_WORK *w )
{
	Sint8 x, y ;

	w->draw_type |= OBJ_UV_SCROLL ;
	x = stage_type % 2 ;
	y = stage_type / 2 ;
	w->scroll_u = x * 126.0f / 256.0f ;
	w->scroll_v = y * 42.0f / 256.0f ;
}

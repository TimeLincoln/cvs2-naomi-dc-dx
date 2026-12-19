/* The home game's character select: the faces of each side's members. */
#include "dc.h"
#include "scr.h"

void esel_work_mov11( PLAYER_WORK *w ) ;

/* the face of a member of a side's team (id: the side by three, and the member), from the
   faces' textures, sixteen to a model; model 19 for none */
void esel_work_mov11( PLAYER_WORK *w )
{
	Sint8 side, k, flag, ofs, c ;
	Sint16 no ;
	PLAYER_WORK *pl ;

	side = w->id / 3 ;
	k = w->id % 3 ;
	if( !( ( SelectWork.keep_sanka_flag | Sys->entry_flag ) & ( 1 << side ) ) ){
		w->obj_no = 19 ;
		w->obj = scene_head->obj[19] ;
		w->in_screen = 1 ;
	} else {
		if( 0 ) k = Sys->entry_flag ;	/* left out of the build */
		pl = &player_work[side] ;
		flag = 0 ;
		if( player_work[side].rate_y == 1 ){
			if( k <= pl->team_cnt ){
				flag = 1 ;
				if( k == pl->team_cnt ){
					no = pl->pl_type ;
					if( SelectWork.sel_wait_flag[side] ) flag = 0 ;
					if( SelectWork.now_sel_no[side] == SEL_DC_END && !Sys->fix_mode && pl->team_cnt ) flag = 0 ;
					if( pl->rate_gx ) no = SelectWork.rnd_pl_type[side] ;
				} else {
					no = pl->team_pl_type[k] ;
				}
			}
			if( no < 0 || no >= PL_MAX ) flag = 0 ;	/* no is unset past the team, where flag is 0 */
		} else if( k < pl->team_cnt ){
			flag = 1 ;
			no = pl->team_pl_type[k] ;
		}
		if( flag ){
			ofs = 0 ;
			if( side == 1 && ( no == PL_SAGAT || no == PL_RUGAL || no == PL_VEGA || no == PL_TERRY || no == PL_EAGLE || no == PL_ROLENTO ) ) ofs = -3 ;
			ofs += no / 16 ;	/* the model of sixteen faces */
			c = no % 16 ;
			if( 0 ) c ++ ;	/* left out of the build */
			w->draw_type |= OBJ_UV_SCROLL ;
			w->scroll_u = ( c % 4 ) * 64.0f / 256.0f ;
			w->scroll_v = ( c / 4 ) * 64.0f / 256.0f ;
			w->obj_no = w->rate_x + ofs ;
			w->obj = scene_head->obj[w->rate_x + ofs] ;
		} else {
			w->draw_type &= ~OBJ_UV_SCROLL ;
			w->obj_no = 19 ;
			w->obj = scene_head->obj[19] ;
		}
		w->in_screen = 1 ;
	}
}

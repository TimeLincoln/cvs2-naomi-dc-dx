/* The dust where a fighter lands, is slammed down or hits the screen's side, and the pad's shake
   with it: an effect that steps through a few pictures of the scene's models. */
#include "work.h"
#include "pl_act.h"
#include "effect.h"

/* a kind of dust */
typedef struct DUST_DATA {
	Sint8	no ;		/* 000: its first picture */
	Sint8	unk_01 ;
	Sint8	prio ;		/* 002: the priority it is drawn at */
	Sint8	trnsl ;		/* 003: how it is blended, 5 not at all */
	Sint8	cnt ;		/* 004: its pictures */
	Sint8	wait ;		/* 005: the frames each is shown */
	Sint32	rot ;		/* 008: its turn */
	Float	sx, sy ;	/* 00c: its scale */
} DUST_DATA ;

static void ef_gr_hit_public( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind ) ;
static void ef_gr_hit_move( PLAYER_WORK *ew ) ;

/* the landings', a slam's and the wall's */
static DUST_DATA dust_tbl[5] = {
	{  16, 0, 6, 5, 16, 2,     0, 10.0f,  8.0f },
	{ 115, 0, 6, 1,  8, 2,     0,  3.0f,  6.0f },
	{  16, 0, 6, 5, 16, 1,     0,  5.74f, 5.6f },
	{ 115, 0, 6, 1,  8, 2, 16384,  3.0f,  6.0f },
	{ 115, 0, 3, 1,  8, 2,     0,  4.0f, 10.0f },
} ;


/****************************************************************/
/*			A heavy landing's dust, with the pad's shake		*/
/****************************************************************/
void ef_gr_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	Vib_req( w->pl_id, 4 ) ;
	ef_gr_hit_public( w, x, y, 0 ) ;
}

/****************************************************************/
/*			The dust as someone is slammed down					*/
/****************************************************************/
void ef_sp_gr_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	Vib_req( w->pl_id, 4 ) ;
	ef_gr_hit_public( w, x, y, 1 ) ;
	ef_gr_hit_public( w, x, y, 0 ) ;
}

/****************************************************************/
/*			The landing's dust									*/
/****************************************************************/
void ef_gr_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	ef_gr_hit_public( w, x, y, 2 ) ;
}

/****************************************************************/
/*			The dust as someone hits the screen's side			*/
/****************************************************************/
void ef_sp_wall_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	Vib_req( w->pl_id, 4 ) ;
	ef_gr_hit_public( w, x, y, 3 ) ;
}

/****************************************************************/
/*			A blow's spark, with the pad's shake				*/
/****************************************************************/
void ef_bomb_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
#ifdef CVS2_REV2
	Vib_req( w->pl_no, 4 ) ;	/* the side of the effect's fighter */
#else
	Vib_req( w->pl_id, 4 ) ;
#endif
	ef_explosion_set( w, x, y ) ;
}

/*==============================================================*/
/*			A dust of its kind, x and y from the fighter (the	*/
/*			wall's at the screen's side)						*/
/*==============================================================*/
static void ef_gr_hit_public( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind )
{
	PLAYER_WORK *ew ;
	DUST_DATA *dd ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_gr_hit_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	dd = &dust_tbl[kind] ;
	ew->draw_type = 0 ;
	ew->type = kind ;
	ew->timer0 = 0 ;
	ew->timer1 = dd->wait ;
	ew->dir = dd->cnt ;
	ew->id = dd->no ;
	ew->obj_no = ew->id ;
	ew->obj = effect_head->obj[ew->id] ;
	ew->obj_prio = dd->prio ;
	if( kind == 3 ){
		ew->xyz.x.w.h = scroll_work.center_x.w.h + ( w->chr_dir == 0 ? -192 : 192 ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + y ;
	} else {
		ew->xyz.x.w.h = w->xyz.x.w.h + ( w->chr_dir == 0 ? x : -x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + y ;
	}
	ew->scale.x = dd->sx ;
	ew->scale.y = dd->sy ;
	ew->scale.z = 1.0f ;
	ew->chr_dir = 0 ;
	if( kind == 3 ) ew->chr_dir = w->chr_dir ;
	ew->disp_ang = dd->rot ;
	ew->src_mode = 4 ;
	ew->dst_mode = dd->trnsl ;
	if( ew->dst_mode != 5 ) ew->draw_type |= OBJ_TRNSL_MODE ;
}

/*==============================================================*/
/*			Its pictures in turn, then freed					*/
/*==============================================================*/
static void ef_gr_hit_move( PLAYER_WORK *ew )
{
	if( ew->timer0 >= ew->dir * ew->timer1 ){
		ew->in_screen = 0 ;
		Push_work( ew ) ;
		return ;
	}
	ew->in_screen = 1 ;
	ew->obj_no = ew->id + ew->timer0 / ew->timer1 ;
	ew->obj = effect_head->obj[ew->id + ew->timer0 / ew->timer1] ;
	if( ew->type == 3 ) ew->xyz.x.w.h = scroll_work.center_x.w.h + ( ew->chr_dir == 0 ? -192 : 192 ) ;
	ew->timer0 ++ ;
}

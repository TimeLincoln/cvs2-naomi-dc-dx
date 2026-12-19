/* The flash of a just defend: three pictures of the scene's models that swell, stretch and fade
   by tables of points, in front of the fighter. */
#include "work.h"

static void ef_just_dif_public( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind ) ;
static void ef_just_dif_move( PLAYER_WORK *ew ) ;

/* each picture's width and height, and the last two's brightness, by frame, in sixteenths */
static TBL_POINT jd_sx0[4] = { { 24, 0 }, { 48, 1 }, { 52, 2 }, { 80, 12 } } ;
static TBL_POINT jd_sy0[4] = { { 38, 0 }, { 48, 1 }, { 52, 2 }, {  0, 12 } } ;
static TBL_POINT jd_sx1[3] = { { 33, 0 }, { 48, 2 }, { 60, 10 } } ;
static TBL_POINT jd_sy1[3] = { { 33, 0 }, { 48, 2 }, { 60, 10 } } ;
static TBL_POINT jd_col1[2] = { { 16, 5 }, {  0, 12 } } ;
static TBL_POINT jd_sx2[3] = { { 24, 0 }, { 48, 3 }, { 72, 9 } } ;
static TBL_POINT jd_sy2[3] = { { 38, 0 }, { 48, 3 }, { 57, 9 } } ;
static TBL_POINT jd_col2[2] = { { 16, 3 }, {  0, 10 } } ;

/* a picture's tables start at its dir */
static TBL_POINT *jd_tbl[8] = { jd_sx0, jd_sy0, jd_sx1, jd_sy1, jd_col1, jd_sx2, jd_sy2, jd_col2 } ;
static Sint8 jd_cnt[8] = { 4, 4, 3, 3, 2, 3, 3, 2 } ;


/****************************************************************/
/*			The just defend's flash								*/
/****************************************************************/
void ef_just_dif_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	ef_just_dif_public( w, x, y, 0 ) ;
	ef_just_dif_public( w, x, y, 1 ) ;
	ef_just_dif_public( w, x, y, 2 ) ;
}

/*==============================================================*/
/*			One of its pictures, in front of the fighter		*/
/*==============================================================*/
static void ef_just_dif_public( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_just_dif_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->draw_type = 0 ;
	/* an effect's bytes: type its kind, id its model, dir its row of jd_tbl */
	ew->type = kind ;
	ew->timer1 = ew->timer0 = 0 ;
	switch( kind ){
	case 0 :
		ew->dir = 0 ;
		ew->id = 123 ;
		ew->obj_prio = 1 ;
		break ;
	case 1 :
		ew->dir = 2 ;
		ew->id = 124 ;
		ew->obj_prio = 1 ;
		break ;
	case 2 :
		ew->id = 127 ;
		ew->obj_prio = 2 ;
		ew->dir = 5 ;
		break ;
	}
	ew->obj_no = ew->id ;
	ew->obj = effect_head->obj[ew->id] ;
	if( w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h + 40 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 40 ;
	if( w->pl_stand_flag ) ew->xyz.y.w.h = w->xyz.y.w.h + 48 ;
	else ew->xyz.y.w.h = w->xyz.y.w.h + 64 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_ang = 0 ;
	ew->draw_type |= OBJ_TRNSL_MODE ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Its size and brightness by frame, then freed		*/
/*==============================================================*/
static void ef_just_dif_move( PLAYER_WORK *ew )
{
	TBL_POINT **tbl ;
	Sint8 *cnt ;

	if( ew->timer0 >= 13 ){
		ew->in_screen = 0 ;
		Push_work( ew ) ;
		return ;
	}
	ew->in_screen = 1 ;
	tbl = &jd_tbl[ew->dir] ;
	cnt = &jd_cnt[ew->dir] ;
	ew->scale.x = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
	ew->scale.y = motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f ;
	if( ew->type ){
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = motion_float_liner( tbl[2], ew->timer0, cnt[2] ) / 16.0f ;
	}
	ew->timer0 ++ ;
}

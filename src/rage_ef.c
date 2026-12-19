/* The burst as the K groove's rage starts: six rays turned around the fighter that stretch out after a
   short wait, and a flash at their middle. */
#include "work.h"
#include "pl_act.h"

/* its own work, over the fighter's fields from 090 */
typedef struct RAGE_WORK {
	Sint32	x, y ;	/* 000: its place from the fighter */
} RAGE_WORK ;
#define RAGE_WK( w )	( ( RAGE_WORK * )&( w )->rate_x )

static void ef_mark_comn( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no ) ;
static void ef_ikari_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;

/* each kind's width, height and brightness by frame, in sixteenths: a ray's, then the flash's */
static TBL_POINT rage_sx0[2] = { { 0, 0 }, { 89, 11 } } ;
static TBL_POINT rage_sy0[2] = { { 89, 0 }, { 0, 11 } } ;
static TBL_POINT rage_col0[2] = { { 16, 0 }, { 16, 11 } } ;
static TBL_POINT rage_s1[2] = { { 22, 0 }, { 89, 8 } } ;
static TBL_POINT rage_col1[2] = { { 16, 0 }, { 16, 8 } } ;

static TBL_POINT *rage_sx_tbl[2] = { rage_sx0, rage_s1 } ;
static TBL_POINT *rage_sy_tbl[2] = { rage_sy0, rage_s1 } ;
static TBL_POINT *rage_col_tbl[2] = { rage_col0, rage_col1 } ;
static Sint8 rage_s_cnt[2] = { 2, 2 } ;
static Sint8 rage_col_cnt[2] = { 2, 2 } ;
static Uint8 rage_no[2] = { 194, 195 } ;	/* its picture of the scene's models */
static Uint8 rage_end[2] = { 11, 8 } ;	/* its last frame */
static Sint16 rage_wait[2] = { 0, 5 } ;	/* the rays' wait, the first three's and the last three's */
static Sint32 rage_rot[6] = { 0xc001, 0x1555, 0x6aab, 0xd556, 0x2aab, 0x8000 } ;	/* the rays' turns */


/****************************************************************/
/*			The rage's burst at x and y from the fighter			*/
/****************************************************************/
void ef_ikari_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	ef_mark_comn( w, x, y, 0, 0 ) ;
	ef_mark_comn( w, x, y, 0, 1 ) ;
	ef_mark_comn( w, x, y, 0, 2 ) ;
	ef_mark_comn( w, x, y, 0, 3 ) ;
	ef_mark_comn( w, x, y, 0, 4 ) ;
	ef_mark_comn( w, x, y, 0, 5 ) ;
	ef_mark_comn( w, x, y, 1, 0 ) ;
}

/*==============================================================*/
/*			A ray (kind 0, the no'th) or the flash (kind 1), y	*/
/*			down if the fighter is upside down					*/
/*==============================================================*/
static void ef_mark_comn( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_ikari_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->draw_type = 0 ;
	ew->type = kind ;
	ew->type0 = no ;
	ew->obj_no = rage_no[ew->type] ;
	ew->obj = effect_head->obj[rage_no[ew->type]] ;
	ew->obj_prio = 0 ;
	RAGE_WK( ew )->x = x ;
	RAGE_WK( ew )->y = y ;
	ew->xyz.x.w.h = w->xyz.x.w.h + x ;
	if( w->disp_ang & 0x8000 ) ew->xyz.y.w.h = w->xyz.y.w.h - y ;
	else ew->xyz.y.w.h = w->xyz.y.w.h + y ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_ang = 0 ;
	ew->draw_type |= OBJ_FADE ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->draw_type |= OBJ_TRNSL_MODE ;
}

/*==============================================================*/
/*			By kind												*/
/*==============================================================*/
static void ef_ikari_move( PLAYER_WORK *ew )
{
	if( ew->type == 0 ) type00_move( ew ) ;
	else type01_move( ew ) ;
}

/*==============================================================*/
/*			A ray: turned, it waits, stretches and is freed		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->timer1 = rage_wait[ew->type0 / 3] ;
		ew->disp_ang = rage_rot[ew->type0] ;
	case 1 :
		ew->timer0 = 0 ;
		if( -- ew->timer1 >= 0 ) break ;
		ew->timer1 = 0 ;
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
	case 2 :
		ew->scale.x = motion_float_liner( rage_sx_tbl[ew->type], ew->timer0, rage_s_cnt[ew->type] ) / 16.0f ;
		ew->scale.y = motion_float_liner( rage_sy_tbl[ew->type], ew->timer0, rage_s_cnt[ew->type] ) / 16.0f ;
		ew->col.r = ew->col.g = ew->col.b = motion_float_liner( rage_col_tbl[ew->type], ew->timer0, rage_col_cnt[ew->type] ) / 16.0f ;
		ew->timer0 ++ ;
		if( ew->timer0 > rage_end[ew->type] ) ew->routine_0 = 3 ;
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The flash: it grows and is freed					*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->timer1 = 0 ;
		ew->utimer = 0 ;
	case 1 :
		ew->timer0 = 0 ;
		if( -- ew->timer1 >= 0 ) break ;
		ew->timer1 = 0 ;
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
	case 2 :
		if( ew->utimer != 9 ) ew->utimer ++ ;
		ew->scale.x = motion_float_liner( rage_sx_tbl[ew->type], ew->timer0, rage_s_cnt[ew->type] ) / 16.0f ;
		ew->scale.y = motion_float_liner( rage_sy_tbl[ew->type], ew->timer0, rage_s_cnt[ew->type] ) / 16.0f ;
		ew->col.r = ew->col.g = ew->col.b = motion_float_liner( rage_col_tbl[ew->type], ew->timer0, rage_col_cnt[ew->type] ) / 16.0f ;
		ew->timer0 ++ ;
		if( ew->timer0 > rage_end[ew->type] ) ew->routine_0 = 3 ;
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

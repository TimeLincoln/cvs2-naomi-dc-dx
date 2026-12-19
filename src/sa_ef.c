/* The flash of a super combo or of the max mode: rings, rays and sparks that swell and fade by
   tables of points around the fighter, by its groove and its attack's strength, while the screen
   is held. */
#include "work.h"
#include "pl_act.h"
#include "se_req.h"
#include "scr.h"

static void ef_comn_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no ) ;
static void set04_mv( PLAYER_WORK *ew ) ;
static void set04_type00( PLAYER_WORK *ew ) ;
static void set04_type01( PLAYER_WORK *ew ) ;
static void set04_type02( PLAYER_WORK *ew ) ;
static void set04_type03( PLAYER_WORK *ew ) ;
static void set04_type04( PLAYER_WORK *ew ) ;
static void set04_type07( PLAYER_WORK *ew ) ;
static void set04_type08( PLAYER_WORK *ew ) ;

/* each kind's width and height, and its brightness, by frame, in sixteenths */
static TBL_POINT sa0_s[2] = { { 24, 0 }, { 48, 15 } } ;
static TBL_POINT sa0_col[2] = { { 16, 0 }, { 0, 15 } } ;
static TBL_POINT sa1_s[3] = { { 48, 0 }, { 24, 30 }, { 24, 60 } } ;
static TBL_POINT sa1_col[2] = { { 16, 0 }, { 16, 60 } } ;
static TBL_POINT sa2_s[2] = { { 24, 0 }, { 144, 20 } } ;
static TBL_POINT sa2_col[2] = { { 16, 15 }, { 0, 20 } } ;
static TBL_POINT sa3_sx[3] = { { 24, 0 }, { 96, 15 }, { 96, 30 } } ;
static TBL_POINT sa3_sy[3] = { { 57, 0 }, { 57, 15 }, { 0, 30 } } ;
static TBL_POINT sa4_s[2] = { { 124, 0 }, { 14, 30 } } ;
static TBL_POINT sa4_col[3] = { { 0, 0 }, { 16, 7 }, { 16, 30 } } ;
static TBL_POINT sa9_s[3] = { { 163, 0 }, { 86, 20 }, { 12, 30 } } ;
static TBL_POINT sa9_col[4] = { { 0, 0 }, { 16, 7 }, { 16, 20 }, { 0, 30 } } ;
static TBL_POINT sa5_s[2] = { { 96, 0 }, { 0, 16 } } ;
static TBL_POINT sa6_s[2] = { { 0, 0 }, { 48, 14 } } ;
static TBL_POINT sa7_s[2] = { { 24, 0 }, { 240, 16 } } ;
static TBL_POINT sa5_col[2] = { { 16, 0 }, { 16, 16 } } ;
static TBL_POINT sa6_col[3] = { { 16, 0 }, { 16, 12 }, { 0, 14 } } ;
static TBL_POINT sa7_col[3] = { { 16, 0 }, { 16, 12 }, { 0, 16 } } ;
static TBL_POINT sa8_s[2] = { { 96, 0 }, { 12, 15 } } ;
static TBL_POINT sa8_col[3] = { { 0, 0 }, { 16, 4 }, { 16, 15 } } ;
static TBL_POINT *sa_sx_tbl[10] = { sa0_s, sa1_s, sa2_s, sa3_sx, sa4_s, sa5_s, sa6_s, sa7_s, sa8_s, sa9_s } ;
static TBL_POINT *sa_sy_tbl[10] = { sa0_s, sa1_s, sa2_s, sa3_sy, sa4_s, sa5_s, sa6_s, sa7_s, sa8_s, sa9_s } ;
static TBL_POINT *sa_col_tbl[10] = { sa0_col, sa1_col, sa2_col, sa1_col, sa4_col, sa5_col, sa6_col, sa7_col, sa8_col, sa9_col } ;
static Sint8 sa_s_cnt[10] = { 2, 3, 2, 3, 2, 2, 2, 2, 2, 3 } ;
static Sint8 sa_col_cnt[10] = { 2, 2, 2, 2, 3, 2, 3, 3, 3, 4 } ;
static Sint8 set04_time_tbl[10] = { 15, 60, 10, 30, 30, 16, 14, 16, 15, 30 } ;	/* each kind's last frame */
static Uint8 sa_no[10] = { 134, 147, 148, 140, 139, 132, 147, 134, 202, 139 } ;	/* and its picture */


/****************************************************************/
/*			A super combo's flash, with the effect of its		*/
/*			groove												*/
/****************************************************************/
void pl_spcom_ef( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	pl_spcom_ef2( w, x, y ) ;
	ef_zanzo_set( w, 0 ) ;
}

/****************************************************************/
/*			A super combo's flash at x and y from the fighter:	*/
/*			rings and sparks, and rays by its strength, or for	*/
/*			the S, N and K grooves others							*/
/****************************************************************/
void pl_spcom_ef2( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	int i, n ;

	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	if( w->gauge_type == -1 ) return ;
	if( w->gauge_type < 3 ){
		for( i = 0 ; i < 4 ; i ++ ) ef_comn_set( w, x, y, 0, i ) ;
		ef_comn_set( w, x, y, 1, 0 ) ;
		ef_comn_set( w, x, y, 2, 0 ) ;
		n = 0 ;
		if( w->atck_level == 1 ) n = 3 ;
		else if( w->atck_level == 2 ) n = 6 ;
		for( i = 0 ; i < n ; i ++ ) ef_comn_set( w, x, y, 3, i ) ;
	} else {
		for( i = 0 ; i < 4 ; i ++ ) ef_comn_set( w, x, y, 0, i ) ;
		ef_comn_set( w, x, y, 1, 0 ) ;
		if( w->atck_level ){
			for( i = 0 ; i < 4 ; i ++ ){
				ef_comn_set( w, x, y, 9, i ) ;
				ef_comn_set( w, x, y, 8, i ) ;
			}
		} else {
			ef_comn_set( w, x, y, 4, 0 ) ;
			ef_comn_set( w, x, y, 8, 0 ) ;
		}
	}
	pl_spcom_sd( w ) ;
}

/****************************************************************/
/*			The max mode's flash, with its sounds				*/
/****************************************************************/
void pl_oricom_ef( PLAYER_WORK *w, int x, int y )
{
	ef_comn_set( w, x, y, 5, 0 ) ;
	ef_comn_set( w, x, y, 6, 0 ) ;
	ef_comn_set( w, x, y, 7, 0 ) ;
	pl_oricom_vc( w ) ;
	pl_oricom_sd( w ) ;
}

/*==============================================================*/
/*			A piece of the flash, of its kind, at x and y from	*/
/*			the fighter											*/
/*==============================================================*/
static void ef_comn_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = set04_mv ;
	ew->in_screen = 0 ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->draw_type = 0 ;
	ew->type = kind ;
	ew->type0 = no ;
	ew->obj_prio = 0 ;
	ew->xyz = w->xyz ;
	if( !w->chr_dir ) ew->xyz.x.w.h += x ;
	else ew->xyz.x.w.h -= x ;
	ew->xyz.y.w.h += y ;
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
/*			Its size and brightness by frame, then its kind's	*/
/*			move; freed once neither fighter holds the screen	*/
/*==============================================================*/
static void set04_mv( PLAYER_WORK *ew )
{
	static void ( *sa_ef_jmp[10] )( PLAYER_WORK *ew ) = {
		set04_type00, set04_type01, set04_type02, set04_type03, set04_type04,
		set04_type02, set04_type02, set04_type07, set04_type08, set04_type04,
	} ;

	if( !player_work[0].pl_special_req && !player_work[1].pl_special_req ){
		Push_work( ew ) ;
		return ;
	}
	switch( ew->routine_0 ){
	case 0 :
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		ew->routine_3 = sa_no[ew->type] ;
		ew->obj_no = ( Uint8 )ew->routine_3 ;
		ew->obj = effect_head->obj[( Uint8 )ew->routine_3] ;
	case 1 :
		ew->scale.x = motion_float_liner( sa_sx_tbl[ew->type], ew->timer0, sa_s_cnt[ew->type] ) / 16.0f ;
		ew->scale.y = motion_float_liner( sa_sy_tbl[ew->type], ew->timer0, sa_s_cnt[ew->type] ) / 16.0f ;
		ew->col.r = motion_float_liner( sa_col_tbl[ew->type], ew->timer0, sa_col_cnt[ew->type] ) / 16.0f ;
		ew->col.g = ew->col.b = ew->col.r ;
		ew->timer0 ++ ;
		sa_ef_jmp[ew->type]( ew ) ;
		break ;
	case 2 :
		Push_work( ew ) ;
		return ;
	}
}

/*==============================================================*/
/*			The rings: each shown after its wait, till its		*/
/*			kind's last frame									*/
/*==============================================================*/
static void set04_type00( PLAYER_WORK *ew )
{
	static Sint8 timer_tbl[4] = { 0, 6, 12, 18 } ;

	switch( ew->routine_1 ){
	case 0 :
		ew->timer1 = timer_tbl[ew->type0] ;
		ew->in_screen = 0 ;
		ew->routine_1 ++ ;
	case 1 :
		ew->timer0 = 0 ;
		if( -- ew->timer1 >= 0 ) break ;
		ew->routine_1 ++ ;
		ew->in_screen = 1 ;
	case 2 :
		if( ew->timer0 > set04_time_tbl[ew->type] ) ew->routine_0 = 2 ;
		break ;
	}
}

/*==============================================================*/
/*			The spark: it turns, over and over					*/
/*==============================================================*/
static void set04_type01( PLAYER_WORK *ew )
{
	if( ew->timer0 >= set04_time_tbl[ew->type] ) ew->timer0 = 0 ;
	ew->disp_ang += 0x400 ;
}

/*==============================================================*/
/*			Shown till its kind's last frame					*/
/*==============================================================*/
static void set04_type02( PLAYER_WORK *ew )
{
	if( ew->timer0 > set04_time_tbl[ew->type] ) ew->routine_0 = 2 ;
}

/*==============================================================*/
/*			A ray: after a wait, it swings from its turn and	*/
/*			flickers through four pictures						*/
/*==============================================================*/
static void set04_type03( PLAYER_WORK *ew )
{
	static Sint32 rot_tbl[6] = { 0xc001, 0x1555, 0x6aab, 0xd556, 0x2aab, 0x8000 } ;
	/* its swing by frame, in sixteenths of a hundred degrees, from the ray's turn */
	static TBL_POINT swing_tbl[4] = { { 0, 0 }, { 4, 30 }, { 4, 0 }, { 0, 30 } } ;

	switch( ew->routine_1 ){
	case 0 :
		ew->timer1 = 5 ;
		ew->in_screen = 0 ;
		ew->routine_1 ++ ;
		ew->disp_ang = rot_tbl[ew->type0] ;
	case 1 :
		ew->timer0 = 0 ;
		if( -- ew->timer1 >= 0 ) break ;
		ew->routine_1 ++ ;
		ew->in_screen = 1 ;
		break ;
	case 2 :
		ew->disp_ang = rot_tbl[ew->type0] + ( ( Sint32 )( motion_float_liner( &swing_tbl[ew->type0 / 3], ew->timer0 - 1, 2 ) / 16.0f * 6553600.0f / 360.0f + 0.5f ) & 0xffff ) ;
		ew->obj_no = ( Uint8 )ew->routine_3 + ( ew->timer0 & 3 ) ;
		ew->obj = effect_head->obj[( Uint8 )ew->routine_3 + ( ew->timer0 & 3 )] ;
		if( ew->timer0 > set04_time_tbl[ew->type] ) ew->routine_0 = 2 ;
		break ;
	}
}

/*==============================================================*/
/*			A sweep: after its wait, it turns from one side to	*/
/*			the other, the way the fighter faces					*/
/*==============================================================*/
static void set04_type04( PLAYER_WORK *ew )
{
	static Sint8 wait_tbl[8] = { 0, 8, 16, 24, 32, 30, 35, 40 } ;
	/* its turn by frame, in sixteenths of a hundred degrees */
	static TBL_POINT rot_l[2] = { { 57, 0 }, { 0, 40 } } ;
	static TBL_POINT rot_r[2] = { { 0, 0 }, { 57, 40 } } ;
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_1 ){
	case 0 :
		ew->timer1 = wait_tbl[ew->type0] ;
		ew->in_screen = 0 ;
		ew->routine_1 ++ ;
		ew->disp_ang = 0 ;
		ew->obj_prio = 5 ;
	case 1 :
		ew->timer0 = 0 ;
		if( -- ew->timer1 >= 0 ) break ;
		ew->routine_1 ++ ;
		ew->in_screen = 1 ;
		break ;
	case 2 :
		if( w->chr_dir ){
			ew->draw_type |= OBJ_ROT_Y ;
			ew->rot.y = 180.0f ;
			ew->disp_ang = ( Sint32 )( motion_float_liner( rot_r, ew->timer0 - 1, 2 ) / 16.0f * 6553600.0f / 360.0f + 0.5f ) & 0xffff ;
		} else {
			ew->disp_ang = ( Sint32 )( motion_float_liner( rot_l, ew->timer0 - 1, 2 ) / 16.0f * 6553600.0f / 360.0f + 0.5f ) & 0xffff ;
		}
		if( ew->timer0 > set04_time_tbl[ew->type] ) ew->routine_0 = 2 ;
		break ;
	}
}

/*==============================================================*/
/*			The max mode's ring: shown after a wait				*/
/*==============================================================*/
static void set04_type07( PLAYER_WORK *ew )
{
	switch( ew->routine_1 ){
	case 0 :
		ew->timer1 = 16 ;
		ew->in_screen = 0 ;
		ew->routine_1 ++ ;
	case 1 :
		ew->timer0 = 0 ;
		if( -- ew->timer1 >= 0 ) break ;
		ew->routine_1 ++ ;
		ew->in_screen = 1 ;
	case 2 :
		if( ew->timer0 > set04_time_tbl[ew->type] ) ew->routine_0 = 2 ;
		break ;
	}
}

/*==============================================================*/
/*			A burst: each shown after its wait					*/
/*==============================================================*/
static void set04_type08( PLAYER_WORK *ew )
{
	static Sint8 timer_tbl[6] = { 0, 8, 16, 24, 32, 40 } ;

	switch( ew->routine_1 ){
	case 0 :
		ew->timer1 = timer_tbl[ew->type0] ;
		ew->in_screen = 0 ;
		ew->routine_1 ++ ;
		ew->disp_ang = 0 ;
	case 1 :
		ew->timer0 = 0 ;
		if( -- ew->timer1 >= 0 ) break ;
		ew->routine_1 ++ ;
		ew->in_screen = 1 ;
		break ;
	case 2 :
		if( ew->timer0 > set04_time_tbl[ew->type] ) ew->routine_0 = 2 ;
		break ;
	}
}

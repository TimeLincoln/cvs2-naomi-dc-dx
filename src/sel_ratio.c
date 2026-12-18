/* The select's ratio screen: each side's members' faces and ratios, the choice's arrows and the time
   left, each a work of list 5 set from a table and run by its kind; and the sparks of a chosen side. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "o_sub1.h"
#include "stg_ef.h"
#include "select.h"

/* a model of the ratio screen: its model, place and turn, its number in its kind, its kind, its
   side and the frame it is shown from */
typedef struct {
	Uint16	obj ;
	Sint8	pos ;
	Uint8	rot ;
	Sint8	no ;
	Sint8	kind ;
	Uint8	side ;
	Sint16	timer ;
} SEL_RATIO_OBJ ;


static void dm02_move( PLAYER_WORK *w ) ;
static void dm02_move_000( PLAYER_WORK *w ) ;
static void dm02_move_001( PLAYER_WORK *w ) ;
static void dm02_move_002( PLAYER_WORK *w ) ;
static void dm02_move_003( PLAYER_WORK *w ) ;
static void dm02_move_004( PLAYER_WORK *w ) ;
static Sint8 reader_pl_type( PLAYER_WORK *w ) ;
static void dm0204_uv_set( PLAYER_WORK *w, Sint8 ch ) ;
static void dm02_move_005( PLAYER_WORK *w ) ;
static void dm02_move_006( PLAYER_WORK *w ) ;
static void dm02_move_007( PLAYER_WORK *w ) ;
static void dm02_move_008( PLAYER_WORK *w ) ;
static void dm02_move_009( PLAYER_WORK *w ) ;
static void dm02_move_009_sub( PLAYER_WORK *w ) ;
static void dm02_move_010( PLAYER_WORK *w ) ;
static void dm02_move_011( PLAYER_WORK *w ) ;
static void dm02_move_012( PLAYER_WORK *w ) ;
static void dm02_move_013( PLAYER_WORK *w ) ;
static void dm02_move_014( PLAYER_WORK *w ) ;
static void dm02_move_015( PLAYER_WORK *w ) ;
static void dm02_move_016( PLAYER_WORK *w ) ;
static void dm02_move_017( PLAYER_WORK *w ) ;
static void dm02_00_set2_sub( Uint8 side, Sint8 no ) ;
static void dm02_00_set3( PLAYER_WORK *w ) ;

/* the screen's models */
SEL_RATIO_OBJ sel_ratio_obj_tbl[] = {
	{ 2, 0, 0, 0, 0, 0, 50 },
	{ 3, 1, 0, 0, 2, 0, 85 },
	{ 3, 0, 0, 0, 2, 1, 85 },
	{ 5, 2, 0, 0, 2, 2, 85 },
	{ 40, 6, 1, 0, 8, 0, 1 },
	{ 41, 7, 2, 0, 8, 1, 1 },
	{ 42, 8, 3, 1, 8, 2, 10 },
	{ 43, 9, 0, 0, 8, 3, 10 },
	{ 44, 10, 0, 0, 8, 6, 10 },
	{ 34, 0, 0, -1, 11, 0, 80 },
	{ 34, 12, 0, 1, 11, 0, 80 },
	{ 34, 13, 0, -1, 11, 1, 80 },
	{ 34, 14, 0, 1, 11, 1, 80 },
	{ 27, 15, 0, 1, 12, 5, 98 },
	{ 29, 16, 0, 1, 12, 5, 98 },
	{ 31, 17, 0, 1, 12, 5, 98 },
	{ 33, 18, 0, 1, 12, 5, 98 },
	{ 25, 4, 0, 0, 7, 0, 77 },
	{ 25, 5, 0, 0, 7, 1, 77 },
	{ 0, 19, 0, 0, 1, 2, 0 },
	{ 0, 20, 0, 0, 1, 1, 0 },
	{ 1, 21, 0, 0, 1, 0, 20 },
} ;
/* the choice's arrows, each with its light */
SEL_RATIO_OBJ sel_ratio_arrow_tbl[] = {
	{ 26, 15, 0, 0, 12, 4, 90 },
	{ 28, 16, 0, 0, 12, 4, 90 },
	{ 30, 17, 0, 0, 12, 4, 90 },
	{ 32, 18, 0, 0, 12, 4, 90 },
} ;
/* the models' places */
VEC3 sel_ratio_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 1.35f, 0.0f, 0.0f },
	{ -1.35f, 0.0f, 0.0f },
	{ 10.6f, 0.0f, 0.0f },
	{ -13.5f, -7.25f, -28.0f },
	{ 13.5f, -7.25f, -28.0f },
	{ -7.0f, 4.457f, 2.0f },
	{ 7.0f, 4.457f, 2.0f },
	{ 0.0f, 15.0f, 5.0f },
	{ -45.135002f, -10.505f, -34.002f },
	{ 45.135002f, -10.505f, -34.002f },
	{ 33.828f, 0.0f, 0.0f },
	{ 21.85f, 0.0f, 0.0f },
	{ 29.15f, 0.0f, 0.0f },
	{ 51.0f, 0.0f, 0.0f },
	{ 27.0f, 0.0f, 0.0f },
	{ -12.0f, 0.0f, 0.0f },
	{ 12.0f, 0.0f, 0.0f },
	{ -27.0f, 0.0f, 0.0f },
	{ 0.256f, 0.145f, 2.5f },
	{ 0.256f, 0.145f, 3.5f },
	{ 0.404f, 0.0f, 3.0f },
} ;
/* and their turns */
VEC3 sel_ratio_rot[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 180.0f, 0.0f },
	{ 0.0f, -180.0f, 0.0f },
	{ 450.0f, 360.0f, 0.0f },
	{ 0.0f, 0.0f, 180.0f },
} ;
/* the moves of kind 8, by its side: the place it moves to, the turn and the time it takes */
Uint8 sel_ratio_move_tbl[][3] = {
	{ 1, 1, 0 },
	{ 2, 1, 0 },
	{ 3, 1, 1 },
	{ 4, 0, 0 },
	{ 5, 1, 2 },
	{ 5, 1, 3 },
	{ 6, 0, 0 },
} ;
VEC3 sel_ratio_move_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -16.914f, 4.457f, -35.001f },
	{ 16.914f, 4.457f, -35.001f },
	{ 0.0f, -5.5f, -35.0f },
	{ -24.706f, -10.505f, -34.002f },
	{ 0.0f, 0.0f, 0.0f },
	{ 24.706f, -10.505f, -34.002f },
} ;
VEC3 sel_ratio_move_rot[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
Sint16 sel_ratio_move_time[] = { 55, 50, 100, 108 } ;
/* each member's face, by the side, and for two or three members by the choice and the member */
VEC3 sel_ratio_face_pos1[2] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 10.65f, 0.0f, 0.0f },
} ;
VEC3 sel_ratio_face_pos2[2][3][2] = {
	{
		{ { 0.0f, 0.0f, 0.0f }, { 3.952f, 0.0f, 0.0f } },
		{ { 0.0f, 0.0f, 0.0f }, { 5.828f, 0.0f, 0.0f } },
		{ { 0.0f, 0.0f, 0.0f }, { 2.076f, 0.0f, 0.0f } },
	},
	{
		{ { 10.65f, 0.0f, 0.0f }, { 14.602f, 0.0f, 0.0f } },
		{ { 10.65f, 0.0f, 0.0f }, { 16.478f, 0.0f, 0.0f } },
		{ { 10.65f, 0.0f, 0.0f }, { 12.726f, 0.0f, 0.0f } },
	},
} ;
VEC3 sel_ratio_face_pos3[2][3][3] = {
	{
		{ { 0.0f, 0.0f, 0.0f }, { 3.852f, 0.0f, 0.0f }, { 5.828f, 0.0f, 0.0f } },
		{ { 0.0f, 0.0f, 0.0f }, { 1.976f, 0.0f, 0.0f }, { 5.828f, 0.0f, 0.0f } },
		{ { 0.0f, 0.0f, 0.0f }, { 1.976f, 0.0f, 0.0f }, { 3.952f, 0.0f, 0.0f } },
	},
	{
		{ { 10.65f, 0.0f, 0.0f }, { 14.502f, 0.0f, 0.0f }, { 16.478f, 0.0f, 0.0f } },
		{ { 10.65f, 0.0f, 0.0f }, { 12.626f, 0.0f, 0.0f }, { 16.478f, 0.0f, 0.0f } },
		{ { 10.65f, 0.0f, 0.0f }, { 12.626f, 0.0f, 0.0f }, { 14.602f, 0.0f, 0.0f } },
	},
} ;
/* and each member's ratio */
VEC3 sel_ratio_num_pos1[2] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 9.7f, 0.0f, 0.0f },
} ;
VEC3 sel_ratio_num_pos2[2][3][2] = {
	{
		{ { -1.75f, 0.0f, 0.0f }, { 1.75f, 0.0f, 0.0f } },
		{ { -0.9f, 0.0f, 0.0f }, { 2.65f, 0.0f, 0.0f } },
		{ { -2.65f, 0.0f, 0.0f }, { 0.9f, 0.0f, 0.0f } },
	},
	{
		{ { 7.95f, 0.0f, 0.0f }, { 11.45f, 0.0f, 0.0f } },
		{ { 8.75f, 0.0f, 0.0f }, { 12.3f, 0.0f, 0.0f } },
		{ { 7.05f, 0.0f, 0.0f }, { 10.6f, 0.0f, 0.0f } },
	},
} ;
VEC3 sel_ratio_num_pos3[2][3][3] = {
	{
		{ { -1.75f, 0.0f, 0.0f }, { 0.85f, 0.0f, 0.0f }, { 2.65f, 0.0f, 0.0f } },
		{ { -2.65f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 2.65f, 0.0f, 0.0f } },
		{ { -2.65f, 0.0f, 0.0f }, { -0.85f, 0.0f, 0.0f }, { 1.75f, 0.0f, 0.0f } },
	},
	{
		{ { 7.95f, 0.0f, 0.0f }, { 10.55f, 0.0f, 0.0f }, { 12.35f, 0.0f, 0.0f } },
		{ { 7.05f, 0.0f, 0.0f }, { 9.7f, 0.0f, 0.0f }, { 12.35f, 0.0f, 0.0f } },
		{ { 7.05f, 0.0f, 0.0f }, { 8.85f, 0.0f, 0.0f }, { 11.45f, 0.0f, 0.0f } },
	},
} ;

/*==============================================================*/
/*			A model of the ratio screen, run by its kind		*/
/*==============================================================*/
static void dm02_move( PLAYER_WORK *w )
{
	static void ( *dm02_id_jmp[] )( PLAYER_WORK *w ) = {
		dm02_move_000, dm02_move_001, dm02_move_002, dm02_move_003, dm02_move_004, dm02_move_005, dm02_move_006,
		dm02_move_007, dm02_move_008, dm02_move_009, dm02_move_010, dm02_move_011, dm02_move_012, dm02_move_013,
		dm02_move_014, dm02_move_015, dm02_move_016, dm02_move_017,
	} ;

	/* a model's bytes: id its routine (dm02_id_jmp), type0 its side or its move's row, type its member, dir how it moves or whether it is lit */
	dm02_id_jmp[w->id]( w ) ;
}

/*==============================================================*/
/*			Kind 0: shown from its frame						*/
/*==============================================================*/
static void dm02_move_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		break ;
	case 1:
		break ;
	}
}

/*==============================================================*/
/*			Kind 1: the title, which fades; with a side, its	*/
/*			band, which scrolls in, sparks and darkens			*/
/*==============================================================*/
static void dm02_move_001( PLAYER_WORK *w )
{
	Sint32 timer ;
	Sint16 cnt ;

	switch( timer = SelectWork.sel_timer, w->routine_0 ){
	case 0:
		if( w->type0 == 0 ){
			if( timer < w->timer0 ) break ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->timer0 = 40 ;
		} else {
			if( timer < w->timer0 ) break ;
			w->routine_0 ++ ;
			w->draw_type |= OBJ_FADE | OBJ_UV_SCROLL ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->in_screen = 1 ;
			if( w->type0 == 2 ) w->timer0 = 10 ;
			else w->timer0 = 20 ;
			cnt = w->timer0 + w->timer0 * ( w->timer0 - 1 ) / 2 ;
			w->acc.x = 0.5f / cnt ;
			w->spd.x = w->acc.x * w->timer0 ;
			w->acc.x = -w->acc.x ;
		}
		break ;
	case 1:
		if( w->type0 == 0 ){
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->timer0 = 10 ;
					w->col.a = 1.0f ;
					w->draw_type |= OBJ_TRNSL ;
					w->spd.x = 1.0f / w->timer0 ;
					w->routine_1 ++ ;
				}
				break ;
			case 1:
				if( -- w->timer0 > 0 ) w->col.a = w->col.a - w->spd.x ;
				else {
					w->routine_0 ++ ;
					w->in_screen = 0 ;
				}
				break ;
			}
		} else {
			if( !( timer & 3 ) ) sel_spark_set( w ) ;
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->timer0 = 30 ;
					w->acc.z = 1.0f / w->timer0 ;
					w->spd.z = w->acc.z * w->timer0 ;
					w->acc.z = -w->acc.z ;
				} else {
					w->scroll_v = w->scroll_v - w->spd.x ;
					w->spd.x = w->spd.x + w->acc.x ;
				}
				break ;
			case 1:
				if( -- w->timer0 <= 0 ){
					w->routine_0 ++ ;
					w->in_screen = 0 ;
				} else {
					w->col.r = w->col.r - w->spd.z ;
					w->spd.z = w->spd.z + w->acc.z ;
					w->col.g = w->col.b = w->col.r ;
				}
				break ;
			}
		}
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 2: a digit of the time left					*/
/*==============================================================*/
static void dm02_move_002( PLAYER_WORK *w )
{
	Sint32 no ;

	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( SelectWork.end_ratio == 48 || SelectWork.end_ratio == 3 || !SelectWork.free_timer0 ){
			w->routine_0 ++ ;
			break ;
		}
		switch( w->type0 ){
		case 0:
			no = SelectWork.free_timer0 / 6 ;
			break ;
		case 1:
			no = SelectWork.free_timer0 / 60 ;
			break ;
		case 2:
			no = SelectWork.free_timer0 / 600 ;
			break ;
		}
		no = no % 10 + 3 ;
		if( w->rate_x != no ){
			w->rate_x = no ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		break ;
	case 2:
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: a side's frame, by its members and choice	*/
/*==============================================================*/
static void dm02_move_003( PLAYER_WORK *w )
{
	Sint32 no ;

	switch( w->routine_0 ){
	case 0:
		if( !ratio_sel_pl_check( &player_work[w->type0] ) || !ratio_sel_team_check( &player_work[w->type0] ) ) w->routine_0 = 3 ;
		else w->routine_0 ++ ;
	case 1:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 2:
		no = w->rate_x ;
		switch( player_work[w->type0].team_cnt ){
		case 2:
			if( SelectWork.ratio_ratio[w->type0] == 0 ){
				no = 13 ;
				break ;
			}
			no = 16 ;
			break ;
		case 3:
			no = 16 ;
			break ;
		}
		if( no != w->rate_x ){
			w->rate_x = no ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 4: a side's face of the member its choice		*/
/*			favours												*/
/*==============================================================*/
static void dm02_move_004( PLAYER_WORK *w )
{
	Sint8 ch ;

	switch( w->routine_0 ){
	case 0:
		if( !ratio_sel_pl_check( &player_work[w->type0] ) || !ratio_sel_team_check( &player_work[w->type0] ) ) w->routine_0 = 3 ;
		else {
			w->routine_0 ++ ;
			w->draw_type |= OBJ_UV_SCROLL ;
			w->pl_type = reader_pl_type( w ) ;
			dm0204_uv_set( w, w->pl_type ) ;
		}
	case 1:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
	case 2:
		ch = reader_pl_type( w ) ;
		if( w->pl_type != ch ){
			w->pl_type = ch ;
			dm0204_uv_set( w, w->pl_type ) ;
		}
		if( player_work[w->type0].team_cnt == 2 && SelectWork.ratio_ratio[w->type0] == 0 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The member a side's choice favours					*/
/*--------------------------------------------------------------*/
static Sint8 reader_pl_type( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = &player_work[w->type0] ;
	switch( pl->team_cnt ){
	case 2:
		switch( SelectWork.ratio_ratio[pl->pl_id] ){
		case 0:
			return w->pl_type ;
		case 1:
			break ;
		case 2:
			return pl->team_pl_type[1] ;
		}
		break ;
	case 3:
		return pl->team_pl_type[SelectWork.ratio_ratio[pl->pl_id]] ;
	}
	return pl->team_pl_type[0] ;
}

/*--------------------------------------------------------------*/
/*			A face's picture, by its character					*/
/*--------------------------------------------------------------*/
static void dm0204_uv_set( PLAYER_WORK *w, Sint8 ch )
{
	static SEL_UV sel_ratio_uv[PL_MAX] = {
		{ 0.0f, 0.0f },
		{ 0.0f, 0.0625f },
		{ 0.0f, 0.125f },
		{ 0.0f, 0.1875f },
		{ 0.0f, 0.25f },
		{ 0.0f, 0.3125f },
		{ 0.0f, 0.375f },
		{ 0.0f, 0.4375f },
		{ 0.0f, 0.5f },
		{ 0.0f, 0.5625f },
		{ 0.0f, 0.625f },
		{ 0.0f, 0.6875f },
		{ 0.0f, 0.75f },
		{ 0.0f, 0.8125f },
		{ 0.0f, 0.875f },
		{ 0.0f, 0.0f },
		{ 0.0f, 0.9375f },
		{ 0.33f, 0.0f },
		{ 0.33f, 0.0625f },
		{ 0.33f, 0.125f },
		{ 0.33f, 0.1875f },
		{ 0.33f, 0.25f },
		{ 0.33f, 0.3125f },
		{ 0.33f, 0.375f },
		{ 0.33f, 0.4375f },
		{ 0.33f, 0.5f },
		{ 0.33f, 0.5625f },
		{ 0.33f, 0.625f },
		{ 0.33f, 0.6875f },
		{ 0.33f, 0.75f },
		{ 0.33f, 0.8125f },
		{ 0.33f, 0.0f },
		{ 0.33f, 0.875f },
		{ 0.33f, 0.9375f },
		{ 0.66f, 0.0f },
		{ 0.66f, 0.0625f },
		{ 0.66f, 0.125f },
		{ 0.66f, 0.1875f },
		{ 0.66f, 0.25f },
		{ 0.66f, 0.3125f },
		{ 0.66f, 0.375f },
		{ 0.66f, 0.4375f },
		{ 0.66f, 0.5f },
		{ 0.66f, 0.5625f },
		{ 0.66f, 0.625f },
		{ 0.66f, 0.6875f },
		{ 0.66f, 0.75f },
		{ 0.66f, 0.8125f },
	} ;

	w->scroll_u = sel_ratio_uv[ch].u ;
	w->scroll_v = sel_ratio_uv[ch].v ;
}

/*==============================================================*/
/*			Kind 5: a member's face, sized by its ratio			*/
/*==============================================================*/
static void dm02_move_005( register PLAYER_WORK *w )
{
	Sint32 no ;
	register PLAYER_WORK *pl ;

	pl = &player_work[w->type0] ;
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_UV_SCROLL ;
		dm0204_uv_set( w, pl->team_pl_type[w->type] ) ;
	case 1:
		no = sel_ratio_tbl[pl->team_cnt - 1][SelectWork.ratio_ratio[pl->pl_id]][w->type] ;
		no = 3 - no ;
		no += 17 ;
		if( w->rate_x != no ){
			w->rate_x = no ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			dm0204_uv_set( w, pl->team_pl_type[w->type] ) ;
		}
		switch( pl->team_cnt ){
		case 1:
			w->pos = sel_ratio_face_pos1[w->type0] ;
			break ;
		case 2:
			w->pos = sel_ratio_face_pos2[w->type0][SelectWork.ratio_ratio[w->type0]][w->type] ;
			break ;
		case 3:
			w->pos = sel_ratio_face_pos3[w->type0][SelectWork.ratio_ratio[w->type0]][w->type] ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 6: a face's frame, which follows it			*/
/*==============================================================*/
static void dm02_move_006( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	Sint32 no ;

	pw = w->master_add ;
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		no = pw->rate_x - 17 ;
		if( w->rate_x != no + 21 ){
			w->rate_x = no + 21 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		w->pos = pw->pos ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: a panel that opens upward					*/
/*==============================================================*/
static void dm02_move_007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.z = 1.0f ;
		w->scale.x = 1.0f ;
		w->scale.y = 0.0f ;
		w->timer1 = 95 - w->timer0 ;
		w->acc.y = 1.0f / w->timer1 ;
	case 1:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 2:
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->routine_0 ++ ;
			w->scale.y = 1.0f ;
		} else w->scale.y = w->scale.y + w->acc.y ;
		break ;
	case 3:
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 8: a model that moves and turns into place		*/
/*==============================================================*/
static void dm02_move_008( PLAYER_WORK *w )
{
	Sint16 sum ;
	Float len ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer1 = sel_ratio_move_time[sel_ratio_move_tbl[w->type0][2]] ;
		w->timer1 -= w->timer0 ;
		if( sel_ratio_move_tbl[w->type0][0] ){
			switch( w->dir ){
			case 0:		/* at an even speed */
				len = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].x ;
				len -= w->pos.x ;
				w->spd.x = len / w->timer1 ;
				len = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].y ;
				len -= w->pos.y ;
				w->spd.y = len / w->timer1 ;
				len = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].z ;
				len -= w->pos.z ;
				w->spd.z = len / w->timer1 ;
				w->acc.x = w->acc.y = w->acc.z = 0.0f ;
				break ;
			case 1:		/* slowing to a stop: the step falls by the same each frame */
				sum = w->timer1 + w->timer1 * ( w->timer1 - 1 ) / 2 ;
				len = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].x ;
				len -= w->pos.x ;
				w->acc.x = len / sum ;
				w->spd.x = w->acc.x * w->timer1 ;
				w->acc.x = -w->acc.x ;
				len = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].y ;
				len -= w->pos.y ;
				w->acc.y = len / sum ;
				w->spd.y = w->acc.y * w->timer1 ;
				w->acc.y = -w->acc.y ;
				len = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].z ;
				len -= w->pos.z ;
				w->acc.z = len / sum ;
				w->spd.z = w->acc.z * w->timer1 ;
				w->acc.z = -w->acc.z ;
				break ;
			}
		} else {
			w->spd.x = w->spd.y = w->spd.z = 0.0f ;
			w->acc.x = w->acc.y = w->acc.z = 0.0f ;
		}
		if( sel_ratio_move_tbl[w->type0][1] ){
			w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
			switch( w->dir ){
			case 0:
				len = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].x ;
				len -= w->rot.x ;
				SEL_WK( w )->rot_spd.x = len / w->timer1 ;
				len = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].y ;
				len -= w->rot.y ;
				SEL_WK( w )->rot_spd.y = len / w->timer1 ;
				len = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].z ;
				len -= w->rot.z ;
				SEL_WK( w )->rot_spd.z = len / w->timer1 ;
				SEL_WK( w )->rot_add.x = SEL_WK( w )->rot_add.y = SEL_WK( w )->rot_add.z = 0.0f ;
				break ;
			case 1:
				sum = w->timer1 + w->timer1 * ( w->timer1 - 1 ) / 2 ;
				len = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].x ;
				len -= w->rot.x ;
				SEL_WK( w )->rot_add.x = len / sum ;
				SEL_WK( w )->rot_spd.x = SEL_WK( w )->rot_add.x * w->timer1 ;
				SEL_WK( w )->rot_add.x = -SEL_WK( w )->rot_add.x ;
				len = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].y ;
				len -= w->rot.y ;
				SEL_WK( w )->rot_add.y = len / sum ;
				SEL_WK( w )->rot_spd.y = SEL_WK( w )->rot_add.y * w->timer1 ;
				SEL_WK( w )->rot_add.y = -SEL_WK( w )->rot_add.y ;
				len = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].z ;
				len -= w->rot.z ;
				SEL_WK( w )->rot_add.z = len / sum ;
				SEL_WK( w )->rot_spd.z = SEL_WK( w )->rot_add.z * w->timer1 ;
				SEL_WK( w )->rot_add.z = -SEL_WK( w )->rot_add.z ;
				break ;
			}
		} else {
			w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
			SEL_WK( w )->rot_spd.x = SEL_WK( w )->rot_spd.y = SEL_WK( w )->rot_spd.z = 0.0f ;
			SEL_WK( w )->rot_add.x = SEL_WK( w )->rot_add.y = SEL_WK( w )->rot_add.z = 0.0f ;
		}
	case 1:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 2:
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->routine_0 ++ ;
			if( sel_ratio_move_tbl[w->type0][0] ){
				w->pos.x = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].x ;
				w->pos.y = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].y ;
				w->pos.z = sel_ratio_move_pos[sel_ratio_move_tbl[w->type0][0]].z ;
			}
			if( sel_ratio_move_tbl[w->type0][1] ){
				w->rot.x = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].x ;
				w->rot.y = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].y ;
				w->rot.z = sel_ratio_move_rot[sel_ratio_move_tbl[w->type0][1]].z ;
			}
		} else {
			w->pos.x = w->pos.x + w->spd.x ;
			w->spd.x = w->spd.x + w->acc.x ;
			w->pos.y = w->pos.y + w->spd.y ;
			w->spd.y = w->spd.y + w->acc.y ;
			w->pos.z = w->pos.z + w->spd.z ;
			w->spd.z = w->spd.z + w->acc.z ;
			w->rot.x = w->rot.x + SEL_WK( w )->rot_spd.x ;
			SEL_WK( w )->rot_spd.x = SEL_WK( w )->rot_spd.x + SEL_WK( w )->rot_add.x ;
			w->rot.y = w->rot.y + SEL_WK( w )->rot_spd.y ;
			SEL_WK( w )->rot_spd.y = SEL_WK( w )->rot_spd.y + SEL_WK( w )->rot_add.y ;
			w->rot.z = w->rot.z + SEL_WK( w )->rot_spd.z ;
			SEL_WK( w )->rot_spd.z = SEL_WK( w )->rot_spd.z + SEL_WK( w )->rot_add.z ;
		}
		break ;
	case 3:
		break ;
	}
}

/*==============================================================*/
/*			Kind 9: a side's name plate, which flickers in		*/
/*==============================================================*/
static void dm02_move_009( PLAYER_WORK *w )
{
	static const SEL_UV sel_ratio_flicker[4] = {
		{ -0.078125f, -0.109375f },
		{ 0.078125f, 0.109375f },
		{ -0.078125f, 0.109375f },
		{ 0.078125f, -0.109375f },
	} ;

	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = 30 ;
		if( !ratio_sel_pl_check( &player_work[w->type0] ) ){
			w->routine_0 = 3 ;
			if( 0 ) w->routine_0 = 3 ;	/* left out of the build */
			dm02_move_009_sub( w ) ;
			break ;
		}
		w->draw_type |= OBJ_UV_SCROLL ;
	case 1:
		w->scroll_u = sel_ratio_flicker[SelectWork.sel_timer & 3].u ;
		w->scroll_v = sel_ratio_flicker[SelectWork.sel_timer & 3].v ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~OBJ_UV_SCROLL ;
	case 2:
		dm02_move_009_sub( w ) ;
		break ;
	case 3:
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			A name plate's model, by its side's members and		*/
/*			choice												*/
/*--------------------------------------------------------------*/
static void dm02_move_009_sub( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Sint32 no ;

	pl = &player_work[w->type0] ;
	switch( pl->team_cnt ){
	case 1:
		if( w->type0 ) no = 73 ;
		else no = 45 ;
		break ;
	case 2:
		if( w->type0 ) no = 74 ;
		else no = 46 ;
		no += SelectWork.ratio_ratio[w->type0] * pl->team_cnt + w->type ;
		break ;
	case 3:
		if( w->type0 ) no = 80 ;
		else no = 52 ;
		no += SelectWork.ratio_ratio[w->type0] * pl->team_cnt + w->type ;
		break ;
	}
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = -34.98f ;
	w->draw_type |= OBJ_POS ;
	if( w->rate_x != no ){
		w->rate_x = no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	}
}

/*==============================================================*/
/*			Kind 10: a side's ratio plate and its light, which	*/
/*			pulses till the side is done						*/
/*==============================================================*/
static void dm02_move_010( PLAYER_WORK *w )
{
	static Float sel_ratio_pulse[2] = { 0.0f, 1.0f } ;
	static VEC3 sel_ratio_plate_pos[2][2] = {
		{ { 0.0f, 0.0f, -34.95f }, { 33.828f, 0.0f, -34.95f } },
		{ { -16.914f, 4.457f, -34.96f }, { 16.914f, 4.457f, -34.96f } },
	} ;
	Sint32 no ;

	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_Z ;
		w->pos = sel_ratio_plate_pos[0][w->type0] ;
		w->rot = sel_ratio_rot[0] ;
		if( !w->dir ){
			w->draw_type |= OBJ_FADE ;
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
			w->timer1 = 0 ;
		}
	case 1:
		if( w->dir == 0 ){
			if( ++ w->timer1 >= 120 ) w->timer1 = 0 ;
			w->col.r = stg_tblmove_calc( sel_ratio_pulse, 120, w->timer1, 2 ) ;
			w->col.g = w->col.b = w->col.r ;
		}
		switch( player_work[w->type0].team_cnt ){
		case 1:
			if( w->dir ) no = 67 ;
			else no = 61 ;
			break ;
		case 2:
			switch( SelectWork.ratio_ratio[w->type0] ){
			case 0:
				w->pos = sel_ratio_plate_pos[0][w->type0] ;
				w->rot = sel_ratio_rot[0] ;
				if( w->dir ) no = 68 ;
				else no = 62 ;
				break ;
			case 1:
				w->pos = sel_ratio_plate_pos[1][w->type0] ;
				w->rot = sel_ratio_rot[0] ;
				if( w->dir ) no = 69 ;
				else no = 63 ;
				break ;
			case 2:
				w->pos = sel_ratio_plate_pos[1][w->type0] ;
				w->rot = sel_ratio_rot[4] ;
				if( w->dir ) no = 69 ;
				else no = 63 ;
				break ;
			}
			break ;
		case 3:
			if( w->dir ) no = 70 ;
			else no = 64 ;
			no += SelectWork.ratio_ratio[w->type0] ;
			break ;
		}
		if( w->rate_x != no ){
			w->rate_x = no ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		if( SelectWork.end_ratio & ( 1 << w->type0 ) ){
			if( w->dir == 0 ){
				w->routine_0 ++ ;
				w->timer0 = 50 ;
				dm02_00_set3( w ) ;
			} else w->routine_0 = 3 ;
		}
		break ;
	case 2:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->timer0 = 0 ;
		} else {
			if( ++ w->timer1 >= 8 ) w->timer1 = 0 ;
			w->col.r = stg_tblmove_calc( sel_ratio_pulse, 8, w->timer1, 2 ) ;
			w->col.g = w->col.b = w->col.r ;
		}
		break ;
	case 3:
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: a member's mark on the choice's scale		*/
/*==============================================================*/
static void dm02_move_011( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Sint8 ch ;
	Sint32 no ;

	pl = &player_work[w->type0] ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		if( !ratio_sel_pl_check( &player_work[w->type0] ) || !ratio_sel_team_check( &player_work[w->type0] ) ){
			w->routine_0 = 3 ;
			break ;
		}
	case 1:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 2:
		ch = SelectWork.ratio_ratio[w->type0] + w->dir + 3 ;
		ch = ch % 3 ;
		switch( pl->team_cnt ){
		case 2:
			no = ch + 34 ;
			break ;
		case 3:
			no = ch + 37 ;
			break ;
		}
		if( w->rate_x != no ){
			w->rate_x = no ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 12: an arrow of the choice, which moves in and	*/
/*			then sways till its side is done					*/
/*==============================================================*/
static void dm02_move_012( PLAYER_WORK *w )
{
	Sint8 side ;
	Sint8 no ;
	Float ofs ;

	if( w->rate_x >= 30 ) side = 1 ;
	else side = 0 ;
	switch( w->routine_0 ){
	case 0:
		if( !ratio_sel_pl_check( &player_work[side] ) || !ratio_sel_team_check( &player_work[side] ) ){
			w->routine_0 = 9 ;
			break ;
		}
		if( w->dir ){
			w->draw_type |= OBJ_TRNSL ;
			w->col.a = 0.9f ;
		}
	case 1:
	case 2:
		no = w->dir ;
		w->dir = 1 ;
		dm02_move_008( w ) ;
		w->dir = no ;
		break ;
	case 3:
		w->routine_0 ++ ;
		w->pl_type = SelectWork.ratio_ratio[side] ;
		w->spd.x = w->pos.x ;
		w->routine_3 = 0 ;
		w->timer0 = 0 ;
		w->timer1 = 40 ;
	case 4:
		if( SelectWork.end_ratio & ( 1 << side ) ){
			w->routine_0 = 6 ;
			break ;
		}
		w->routine_0 ++ ;
	case 5:
		w->timer0 ++ ;
		if( w->timer0 >= w->timer1 ){
			w->timer0 = 0 ;
			w->routine_0 = 4 ;
			break ;
		}
		switch( w->rate_x ){
		case 26:
		case 27:
		case 30:
		case 31:
			ofs = nlSin( ( Sint32 )( 180.0f / w->timer1 * w->timer0 * 65536.0f / 360.0f + 0.5f ) & 0xffff ) * 0.5f ;
			w->pos.x = w->spd.x - ofs ;
			break ;
		default:
			ofs = nlSin( ( Sint32 )( 180.0f / w->timer1 * w->timer0 * 65536.0f / 360.0f + 0.5f ) & 0xffff ) * 0.5f ;
			w->pos.x = w->spd.x + ofs ;
			break ;
		}
		break ;
	case 6:
		break ;
	case 9:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 13: a side's OK, lit as its plate's light		*/
/*==============================================================*/
static void dm02_move_013( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;

	pw = w->master_add ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( pw->timer0 == 0 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		}
		w->col.r = pw->col.r ;
		w->col.g = pw->col.g ;
		w->col.b = pw->col.b ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 14: a side's OK, with its call					*/
/*==============================================================*/
static void dm02_move_014( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 55 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 50 ;
		w->in_screen = 1 ;
		CpSnd_sl_vo_Req( w->type0 * 4 + 1, 8, 0 ) ;
		break ;
	case 1:
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 15: an arrow's light, lit a moment as its		*/
/*			side moves the choice its way						*/
/*==============================================================*/
static void dm02_move_015( PLAYER_WORK *w )
{
	static Uint16 sel_ratio_key[2] = { KEY_LEFT, KEY_RIGHT } ;
	PLAYER_WORK *pw ;
	PLAYER_WORK *pl ;

	pw = w->master_add ;
	w->pos = pw->pos ;
	switch( w->routine_0 ){
	case 0:
		if( !ratio_sel_pl_check( &player_work[w->dir] ) || !ratio_sel_team_check( &player_work[w->dir] ) ){
			w->routine_0 = 4 ;
			break ;
		}
		w->routine_0 ++ ;
	case 1:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->pl_type = SelectWork.ratio_ratio[w->dir] ;
	case 2:
		if( SelectWork.end_ratio & ( 1 << w->dir ) ){
			w->routine_0 = 4 ;
			w->in_screen = 0 ;
			break ;
		}
		if( w->pl_type != SelectWork.ratio_ratio[w->dir] ){
			w->pl_type = SelectWork.ratio_ratio[w->dir] ;
			if( ( ( pl = &player_work[w->dir] )->sys_sw_buff->on | pl->sys_sw_buff->repeat ) & sel_ratio_key[w->type0] ){
				w->routine_0 ++ ;
				w->in_screen = 1 ;
				w->timer0 = 2 ;
				break ;
			}
		}
		w->in_screen = 0 ;
		break ;
	case 3:
		w->timer0 -- ;
		if( w->timer0 <= 0 ) w->routine_0 = 2 ;
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 16: a spark, which flies up and falls			*/
/*==============================================================*/
static void dm02_move_016( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 8 ;
	case 1:
		if( SelectWork.sel_timer & 1 ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
			break ;
		}
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->spd.y = w->spd.y + w->acc.y ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 17: a member's ratio							*/
/*==============================================================*/
static void dm02_move_017( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Sint32 no ;

	pl = &player_work[w->type0] ;
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		no = sel_ratio_tbl[pl->team_cnt - 1][SelectWork.ratio_ratio[pl->pl_id]][w->type] + 101 ;
		if( w->rate_x != no ){
			w->rate_x = no ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		switch( pl->team_cnt ){
		case 1:
			w->pos = sel_ratio_num_pos1[w->type0] ;
			break ;
		case 2:
			w->pos = sel_ratio_num_pos2[w->type0][SelectWork.ratio_ratio[w->type0]][w->type] ;
			break ;
		case 3:
			w->pos = sel_ratio_num_pos3[w->type0][SelectWork.ratio_ratio[w->type0]][w->type] ;
			break ;
		}
		break ;
	}
}

/****************************************************************/
/*			The ratio screen's models							*/
/****************************************************************/
void dm02_00_set( void )
{
	PLAYER_WORK *w, *nw ;
	SEL_RATIO_OBJ *p ;
	int i ;

	for( p = sel_ratio_obj_tbl, i = 0 ; i < sizeof( sel_ratio_obj_tbl ) / sizeof( SEL_RATIO_OBJ ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = dm02_move ;
		w->in_screen = 0 ;
		w->rate_x = p->obj ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->pos = sel_ratio_pos[p->pos] ;
		w->rot = sel_ratio_rot[p->rot] ;
		w->timer0 = p->timer ;
		w->id = p->kind ;
		w->type0 = p->side ;
		w->dir = p->no ;
		w->timer1 = 0 ;
		w->draw_type = OBJ_POS ;
	}
	for( p = sel_ratio_arrow_tbl, i = 0 ; i < sizeof( sel_ratio_arrow_tbl ) / sizeof( SEL_RATIO_OBJ ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = dm02_move ;
		w->in_screen = 0 ;
		w->rate_x = p->obj ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->pos = sel_ratio_pos[p->pos] ;
		w->rot = sel_ratio_rot[p->rot] ;
		w->timer0 = p->timer ;
		w->id = p->kind ;
		w->type0 = p->side ;
		w->dir = p->no ;
		w->timer1 = 0 ;
		w->draw_type = OBJ_POS ;
		if( ( nw = Pull_work( w, 5, 2 ) ) == NULL ) return ;
		nw->jmp_addr = dm02_move ;
		nw->in_screen = 0 ;
		nw->rate_x = i + 97 ;
		nw->obj_no = nw->rate_x ;
		nw->obj = scene_head->obj[( Sint16 )nw->rate_x] ;
		nw->pos = w->pos ;
		nw->rot = w->rot ;
		nw->timer0 = w->timer0 ;
		nw->id = 15 ;
		nw->type0 = i & 1 ;
		if( i >= 2 ){
			nw->dir = 1 ;
			nw->col.r = 0.0f ;
			nw->col.g = 0.2f ;
			nw->col.b = 1.0f ;
		} else {
			nw->dir = 0 ;
			nw->col.r = 1.0f ;
			nw->col.g = 0.168f ;
			nw->col.b = 0.0f ;
		}
		nw->timer1 = 0 ;
		nw->draw_type = OBJ_POS | OBJ_FADE ;
		nw->master_add = w ;
	}
}

/*--------------------------------------------------------------*/
/*			A member's face, its frame, its side's name plate	*/
/*			and ratio plates, and its ratio						*/
/*--------------------------------------------------------------*/
static void dm02_00_set2_sub( Uint8 side, Sint8 no )
{
	PLAYER_WORK *w, *nw ;
	Sint8 i ;

	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = dm02_move ;
	w->in_screen = 0 ;
	w->rate_x = 17 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	w->pos = sel_ratio_pos[0] ;
	w->rot = sel_ratio_rot[0] ;
	w->timer0 = 88 ;
	w->id = 5 ;
	w->type0 = side ;
	w->type = no ;
	w->dir = 0 ;
	w->timer1 = 0 ;
	w->draw_type = OBJ_POS ;
	if( ( nw = Pull_work( w, 5, 2 ) ) == NULL ) return ;
	nw->jmp_addr = dm02_move ;
	nw->in_screen = 0 ;
	nw->rate_x = 21 ;
	nw->obj_no = nw->rate_x ;
	nw->obj = scene_head->obj[( Sint16 )nw->rate_x] ;
	nw->pos = sel_ratio_pos[0] ;
	nw->rot = sel_ratio_rot[0] ;
	nw->timer0 = 88 ;
	nw->id = 6 ;
	nw->type0 = side ;
	nw->type = no ;
	nw->dir = 0 ;
	nw->timer1 = 0 ;
	nw->draw_type = OBJ_POS ;
	nw->master_add = w ;
	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = dm02_move ;
	w->in_screen = 0 ;
	w->rot = sel_ratio_rot[0] ;
	switch( player_work[side].team_cnt ){
	case 1:
		w->rate_x = 89 ;
		break ;
	case 2:
		w->rate_x = no + 90 ;
		break ;
	case 3:
		w->rate_x = no + 92 ;
		break ;
	}
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	if( side ) w->pos = sel_ratio_pos[11] ;
	else w->pos = sel_ratio_pos[0] ;
	w->pos.z = -34.98f ;
	w->timer0 = 55 ;
	w->id = 9 ;
	w->type0 = side ;
	w->type = no ;
	w->dir = 0 ;
	w->timer1 = 0 ;
	w->draw_type = OBJ_POS ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = dm02_move ;
		w->in_screen = 0 ;
		if( side ) w->pos = sel_ratio_pos[11] ;
		else w->pos = sel_ratio_pos[0] ;
		w->rot = sel_ratio_rot[0] ;
		w->rate_x = 61 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->timer0 = 55 ;
		w->id = 10 ;
		w->type0 = side ;
		w->type = no ;
		w->dir = i ;
		w->timer1 = 0 ;
		w->draw_type = OBJ_POS ;
	}
	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = dm02_move ;
	w->in_screen = 0 ;
	w->rate_x = 101 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	w->pos = sel_ratio_pos[0] ;
	w->rot = sel_ratio_rot[0] ;
	w->timer0 = 88 ;
	w->id = 17 ;
	w->type0 = side ;
	w->type = no ;
	w->dir = 0 ;
	w->timer1 = 0 ;
	w->draw_type = OBJ_POS ;
}

/****************************************************************/
/*			Each side's members' faces and ratios				*/
/****************************************************************/
void dm02_00_set2( void )
{
	Uint8 side ;
	Sint8 i ;

	for( side = 0 ; side < 2 ; side ++ ){
		for( i = 0 ; i < player_work[side].team_cnt ; i ++ ) dm02_00_set2_sub( side, i ) ;
	}
}

/*--------------------------------------------------------------*/
/*			A side's OK on its ratio plate						*/
/*--------------------------------------------------------------*/
static void dm02_00_set3( PLAYER_WORK *w )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( w, 5, 2 ) ) == NULL ) return ;
	nw->jmp_addr = dm02_move ;
	nw->in_screen = 0 ;
	nw->rate_x = 95 ;
	nw->obj_no = nw->rate_x ;
	nw->obj = scene_head->obj[( Sint16 )nw->rate_x] ;
	nw->pos.x = -16.914f ;
	nw->pos.y = 4.457f ;
	nw->pos.z = -35.005f ;
	if( w->type0 ) nw->pos.x += 33.828f ;
	nw->rot = sel_ratio_rot[0] ;
	nw->timer0 = 0 ;
	nw->timer1 = 0 ;
	nw->id = 13 ;
	nw->type0 = w->type0 ;
	nw->dir = w->dir ;
	nw->draw_type = OBJ_POS | OBJ_FADE ;
	nw->master_add = w ;
}

/****************************************************************/
/*			A side's OK, as its ratios are chosen				*/
/****************************************************************/
void dm02_00_set4( PLAYER_WORK *w )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	nw->jmp_addr = dm02_move ;
	nw->in_screen = 0 ;
	nw->rate_x = 96 ;
	nw->obj_no = nw->rate_x ;
	nw->obj = scene_head->obj[( Sint16 )nw->rate_x] ;
	nw->pos.x = -16.914f ;
	nw->pos.y = 4.457f ;
	nw->pos.z = -34.997f ;
	if( w->pl_id ) nw->pos.x += 33.828f ;
	nw->rot = sel_ratio_rot[0] ;
	nw->timer0 = 0 ;
	nw->timer1 = 0 ;
	nw->id = 14 ;
	nw->type0 = w->pl_id ;
	nw->dir = 0 ;
	nw->draw_type = OBJ_POS ;
}

/****************************************************************/
/*			Four sparks off a side's band						*/
/****************************************************************/
void sel_spark_set( PLAYER_WORK *w )
{
	static VEC3 sel_spark_pos[4] = {
		{ -15.0f, 0.0f, -10.0f },
		{ -5.0f, 0.0f, -10.0f },
		{ 15.0f, 0.0f, -10.0f },
		{ 5.0f, 0.0f, -10.0f },
	} ;
	static Float sel_spark_vy[4] = { 0.3f, 0.4f, 0.5f, 0.2f } ;
	static Float sel_spark_vx[4] = { 0.2f, 0.6f, 0.1f, 0.4f } ;
	PLAYER_WORK *nw ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( nw = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		nw->jmp_addr = dm02_move ;
		nw->in_screen = 0 ;
		nw->rate_x = Rnd() % 5 + 7 ;
		nw->obj_no = nw->rate_x ;
		nw->obj = common_head->obj[( Sint16 )nw->rate_x] ;
		nw->pos = sel_spark_pos[i] ;
		nw->pos.x = nw->pos.x * w->scroll_v ;
		nw->spd.y = sel_spark_vy[i] ;
		nw->spd.x = sel_spark_vx[i] ;
		nw->acc.y = -0.06f ;
		nw->timer0 = 0 ;
		nw->timer1 = 0 ;
		nw->id = 16 ;
		nw->dir = 0 ;
		nw->draw_type = OBJ_POS ;
	}
}

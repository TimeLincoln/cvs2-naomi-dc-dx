/* Stage 7's models: the lights and pictures that change as the stage's other look comes in (the
   round from the third on, its steps in the screen's st_r_no_1 and st_r_no_2), the faces that show
   each side's state, the ones that slide in from the sides, and the cameras that follow the
   fighters. */
#include "system.h"
#include "work.h"
#include "se_req.h"
#include "stg_ef.h"
#include "scr.h"

static void st07_00_move( PLAYER_WORK *ew ) ;
static void st07_01_move( PLAYER_WORK *ew ) ;
static void st07_02_move( PLAYER_WORK *ew ) ;
static void st07_03_move( PLAYER_WORK *ew ) ;
static void st07_04_move( PLAYER_WORK *ew ) ;
static void st07_05_move( PLAYER_WORK *ew ) ;
static void st07_06_move( PLAYER_WORK *ew ) ;
static void st07_07_move( PLAYER_WORK *ew ) ;
static void st07_08_move( PLAYER_WORK *ew ) ;
static void st07_09_move( PLAYER_WORK *ew ) ;
static void st07_0a_move( PLAYER_WORK *ew ) ;
static void st07_0b_move( PLAYER_WORK *ew ) ;
static void st07_0c_move( PLAYER_WORK *ew ) ;
static void st07_0d_move( PLAYER_WORK *ew ) ;
static void st07_0e_move( PLAYER_WORK *ew ) ;
static void st07_0f_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 7 model's frame, by its kind				*/
/****************************************************************/
void st07_wk_move( PLAYER_WORK *ew )
{
	static void ( *st07_wk_jmp_tbl[16] )( PLAYER_WORK *ew ) = {
		st07_00_move, st07_01_move, st07_02_move, st07_03_move, st07_04_move, st07_05_move, st07_06_move, st07_07_move,
		st07_08_move, st07_09_move, st07_0a_move, st07_0b_move, st07_0c_move, st07_0d_move, st07_0e_move, st07_0f_move,
	} ;

	ew->in_screen = 1 ;
	/* a stage effect's bytes: type its routine (st07_wk_jmp_tbl), id its first model; dir and type0 its routine's own */
	st07_wk_jmp_tbl[ew->type]( ew ) ;
}

/* not read */
static Sint16 stg7_key0[6] = { 0, 1, 2, 3, 2, 1, } ;

/* kind 1's colour once the round is on, by dir */
static Float stg7_col1[5] = {
	0.4f, 0.5f, 0.5f, 0.7f, 0.7f,
} ;

/* kind 4's pictures in turn: the model (78 the stage's look's), its frames, its shake and the
   times the frames are shown */
static Sint8 stg7_pic[16][4] = {
	{ 32, 12, 0, 1, }, { 33, 4, 0, 1, }, { 34, 60, 0, 3, }, { 88, 60, 8, 2, },
	{ 87, 60, 0, 5, }, { 35, 60, 0, 5, }, { 86, 60, 0, 5, }, { 78, 60, 8, 10, },
	{ 32, 12, 0, 1, }, { 33, 4, 0, 1, }, { 34, 60, 0, 3, }, { 78, 60, 8, 10, },
	{ 32, 12, 0, 1, }, { 33, 4, 0, 1, }, { 34, 60, 0, 3, }, { 78, 60, 8, 10, },
} ;

/* kind 9's faces: 15 for each side, 3 frames for each of the fighter's 5 states */
static Sint8 stg7_face[30] = {
	5, 5, 5, 6, 7, 5, 9, 10, 11, 15, 16, 5, 17, 18, 19,
	5, 5, 5, 7, 6, 5, 11, 10, 9, 16, 15, 5, 19, 18, 17,
} ;

/* kind 10's places, by dir, with the screen right of its mark and left of it */
static VEC3 stg7_pos_r[6] = {
	{ 71.417f, 51.874f, -33.358f },
	{ 71.417f, 51.874f, -45.158f },
	{ 65.559f, 51.874f, -60.659f },
	{ 65.559f, 66.282f, -60.659f },
	{ 58.559f, 51.874f, -67.559f },
	{ 58.559f, 66.282f, -67.559f },
} ;
static VEC3 stg7_pos_l[6] = {
	{ -58.559f, 51.874f, -67.559f },
	{ -58.559f, 66.282f, -67.559f },
	{ -65.559f, 51.874f, -60.659f },
	{ -65.559f, 66.282f, -60.659f },
	{ -71.417f, 51.874f, -33.358f },
	{ -71.417f, 51.874f, -45.158f },
} ;

/* and its turns */
static VEC3 stg7_rot[4] = {
	{ 0.0f, -90.0f, 20.0f },
	{ 20.0f, -45.0f, 0.0f },
	{ 20.0f, 45.0f, 0.0f },
	{ 0.0f, 90.0f, -20.0f },
} ;

/* kind 10's mark, by dir, and its turns to the right of it and to the left */
static Sint8 stg7_mark[6][4] = {
	{ 20, 0, 2, 0, }, { 20, 0, 2, 0, }, { 0, 1, 2, 0, },
	{ 0, 1, 2, 0, }, { -20, 1, 3, 0, }, { -20, 1, 3, 0, },
} ;

/* kind 12's keys as the fighters come near its side: the left one's turns and place, then the
   right one's */
static Float stg7_rx12a[3] = { 5.0f, 0.0f, 0.0f, } ;
static Float stg7_ry12a[3] = { 210.0f, 210.0f, 220.0f, } ;
static Float stg7_x12a[3] = { -40.0f, -70.0f, -85.0f, } ;
static Float stg7_z12a[3] = { -110.0f, -110.0f, -100.0f, } ;
static Float stg7_rx12b[3] = { 5.0f, 0.0f, 0.0f, } ;
static Float stg7_ry12b[3] = { 150.0f, 150.0f, 140.0f, } ;
static Float stg7_x12b[3] = { 40.0f, 70.0f, 85.0f, } ;
static Float stg7_z12b[3] = { -110.0f, -110.0f, -100.0f, } ;

/* the parts st07_0c_pull_sub sets: each one's model and kind */
static Sint8 stg7_part[8] = {
	29, 13, 73, 14, 27, 13, 44, 14,
} ;

/* kind 14's models, over 128 frames */
static Sint16 stg7_key14[16] = {
	0, 0, 0, 0, 0, 1, 2, 3, 4, 4, 4, 4, 4, 3, 2, 1,
} ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st07_00_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1's shake, once fighter w lands from a throw	*/
/*==============================================================*/
static void st07_01_check_sub( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->pl_damage_flag && !w->jump_flag && w->kabe_flag ) ew->timer1 = 10 ;
}

/*==============================================================*/
/*			Kind 1: lit by the stage's steps, and shaken as a	*/
/*			fighter lands										*/
/*==============================================================*/
static void st07_01_move( PLAYER_WORK *ew )
{
	Float c ;

	c = 1.0f ;
	ew->draw_type = OBJ_FADE ;
	if( ew->routine_1 == 0 ){
		ew->routine_1 ++ ;
		ew->scroll_u = stg7_col1[ew->dir] ;
	}
	switch( Sys->round ){
	case 0 :
	case 1 :
		switch( ew->routine_0 ){
		case 0 :
			if( ew->dir == 2 ){
				if( scroll_work.st_r_no_1 < 1 ) break ;
			} else {
				if( scroll_work.st_r_no_1 < 2 ) break ;
			}
			ew->routine_0 ++ ;
			ew->timer0 = 1000 ;
		case 1 :
			if( -- ew->timer0 < 0 ) ew->timer0 = 0 ;
			c = ew->scroll_u + ( 1.0f - ew->scroll_u ) * ew->timer0 / 1000.0f ;
			if( scroll_work.st_r_no_1 < 3 ) break ;
			ew->routine_0 ++ ;
		case 2 :
			c = ew->scroll_u ;
			break ;
		}
		break ;
	case 2 :
		if( ew->dir >= 3 ){
			switch( ew->routine_2 ){
			case 0 :
				ew->routine_2 ++ ;
				if( ew->dir == 3 ){
					ew->obj_no = 22 ;
					ew->obj = stage_head->obj[22] ;
				}
				if( ew->dir >= 4 ){
					ew->id += 6 ;
					ew->obj_no = ew->id ;
					ew->obj = stage_head->obj[ew->id] ;
				}
			case 1 :
				c = 0.5f ;
				if( scroll_work.st_r_no_2 < 3 ) break ;
				ew->routine_2 ++ ;
			case 2 :
				c = ew->scroll_u + ( 1.0f - ew->scroll_u ) * scroll_work.timer1 / 12.0f ;
				if( scroll_work.st_r_no_2 < 4 ) break ;
				ew->routine_2 ++ ;
				break ;
			case 3 :
				break ;
			}
		} else {
			switch( ew->routine_2 ){
			case 0 :
				ew->routine_2 ++ ;
			case 1 :
				c = ew->scroll_u ;
				if( scroll_work.st_r_no_2 < 3 ) break ;
				ew->routine_2 ++ ;
			case 2 :
				c = ew->scroll_u - scroll_work.timer1 / 12.0f * 0.1f ;
				if( scroll_work.st_r_no_2 < 4 ) break ;
				ew->routine_2 ++ ;
			case 3 :
				c = ew->scroll_u + -0.1f ;
				break ;
			}
		}
		break ;
	default :
		if( ew->dir < 3 ) c = ew->scroll_u + -0.1f ;
		break ;
	}
	ew->col.r = ew->col.g = ew->col.b = c ;
	if( ew->dir == 4 ){
		if( scroll_work.center_x.w.h < 0 ){
			ew->pos.x = -ew->spd.x ;
			ew->rot.z = -ew->acc.y ;
			ew->obj_no = ew->id ;
			ew->obj = stage_head->obj[ew->id] ;
		} else {
			ew->pos.x = ew->spd.x ;
			ew->rot.z = ew->acc.y ;
			ew->obj_no = ew->id + 3 ;
			ew->obj = stage_head->obj[ew->id + 3] ;
		}
		ew->draw_type |= OBJ_POS ;
		if( ew->timer1 ){
			ew->draw_type |= OBJ_ROT_Y ;
			ew->timer1 -- ;
			ew->rot.y = ew->rot.z * nlSin( DEG_ANG( ew->timer1 * 9.0f ) ) ;
		} else {
			st07_01_check_sub( ew, &player_work[0] ) ;
			st07_01_check_sub( ew, &player_work[1] ) ;
		}
	}
}

/*==============================================================*/
/*			Kind 2: fades to a glow as the round starts, gone	*/
/*			with the other look									*/
/*==============================================================*/
static void st07_02_move( PLAYER_WORK *ew )
{
	if( Sys->round <= 1 ){
		switch( ew->routine_0 ){
		case 0 :
			if( scroll_work.st_r_no_1 < 2 ) break ;
			ew->routine_0 ++ ;
			ew->draw_type = OBJ_TRNSL ;
			ew->timer0 = 1000 ;
		case 1 :
			if( -- ew->timer0 < 0 ) ew->timer0 = 0 ;
			ew->col.a = ew->timer0 * 0.7f / 1000.0f + 0.3f ;
			if( scroll_work.st_r_no_1 < 3 ) break ;
			ew->routine_0 ++ ;
		case 2 :
			ew->col.a = 0.3f ;
			break ;
		}
	} else {
		ew->in_screen = 0 ;
		Push_work( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 3: turns on y, hidden or gone by the stage's	*/
/*			look												*/
/*==============================================================*/
static void st07_03_move( PLAYER_WORK *ew )
{
	if( ew->dir ){
		if( Sys->round > 1 || scroll_work.st_r_no_1 == 3 ){
			ew->in_screen = 0 ;
			Push_work( ew ) ;
			return ;
		}
	} else {
		if( Sys->round < 2 && scroll_work.st_r_no_1 != 3 ) ew->in_screen = 0 ;
	}
	ew->timer0 -- ;
	ew->rot.y = ew->timer0 / 10.0f ;
}

/*==============================================================*/
/*			Kind 4: a screen that shows its pictures in turn,	*/
/*			shaking for some										*/
/*==============================================================*/
static void st07_04_move( PLAYER_WORK *ew )
{
	Sint8 *p ;
	Sint16 no ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->utimer = Sys->round ;
		ew->timer1 = 8 ;
		if( Sys->final_round_flag ){
			ew->obj_no = 82 ;
			ew->obj = stage_head->obj[82] ;
		} else {
			ew->obj_no = Sys->round + 78 ;
			ew->obj = stage_head->obj[Sys->round + 78] ;
		}
	case 1 :
		if( ++ ew->timer0 < 120 ) break ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		ew->obj_no = 83 ;
		ew->obj = stage_head->obj[83] ;
	case 2 :
		if( ++ ew->timer0 < 6 ) break ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		ew->obj_no = 84 ;
		ew->obj = stage_head->obj[84] ;
	case 3 :
		if( ++ ew->timer0 < 6 ) break ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		ew->timer1 = 8 ;
		ew->obj_no = 85 ;
		ew->obj = stage_head->obj[85] ;
	case 4 :
		if( ++ ew->timer0 < 120 ) break ;
		ew->routine_0 ++ ;
		ew->timer0 = 12 ;
		ew->obj_no = 32 ;
		ew->obj = stage_head->obj[32] ;
	case 5 :
		if( -- ew->timer0 ) break ;
		if( ++ ew->routine_3 >= 16 ) ew->routine_3 = 0 ;
		p = stg7_pic[ew->routine_3] ;
		no = p[0] ;
		if( no == 78 ){
			if( Sys->final_round_flag ) no = 82 ;
			else no += Sys->round ;
		}
		ew->obj_no = no ;
		ew->obj = stage_head->obj[no] ;
		ew->timer0 = p[1] * p[3] ;
		ew->timer1 = p[2] ;
		break ;
	}
	if( Sys->round != ew->utimer ){
		ew->routine_0 = 0 ;
		ew->timer0 = 0 ;
	}
	if( ew->timer1 ){
		ew->pos.y = ( ( ew->timer1 & 1 ) * 2 - 1 ) * 10.0f + ew->spd.y ;
		ew->timer1 -- ;
	} else {
		ew->pos.y = ew->spd.y ;
	}
}

/*==============================================================*/
/*			Kind 5: shown once the other look's third step's	*/
/*			time is up											*/
/*==============================================================*/
static void st07_05_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		if( Sys->round < 2 ){
			ew->in_screen = 0 ;
			return ;
		}
		ew->routine_0 ++ ;
	case 1 :
		ew->in_screen = 0 ;
		if( scroll_work.st_r_no_2 < 3 ) break ;
		if( -- ew->timer0 ) break ;
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_POS | OBJ_ROT_X ;
		ew->rot.x = 160.0f ;
		if( ew->dir ) ew->draw_type = 0 ;
	case 2 :
		if( scroll_work.st_r_no_2 < 4 || ew->dir == 0 ) break ;
		ew->routine_0 ++ ;
	case 3 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 6: a light that dims as the round starts, its	*/
/*			own model again with the other look					*/
/*==============================================================*/
static void st07_06_move( PLAYER_WORK *ew )
{
	register Float c ;

	if( Sys->round <= 1 ){
		switch( ew->routine_0 ){
		case 0 :
			ew->routine_0 ++ ;
			ew->timer0 = 1000 ;
			ew->obj_no = ew->id - 10 ;
			ew->obj = stage_head->obj[ew->id - 10] ;
		case 1 :
			if( scroll_work.st_r_no_1 < 2 ) break ;
			if( -- ew->timer0 < 0 ) ew->timer0 = 0 ;
			ew->draw_type = OBJ_FADE ;
			c = ew->timer0 * 0.5f / 1000.0f + 0.5f ;
			ew->col.r = ew->col.g = ew->col.b = c ;
			if( scroll_work.st_r_no_1 < 3 ) break ;
			ew->routine_0 ++ ;
			ew->draw_type = 0 ;
			ew->obj_no = ew->id ;
			ew->obj = stage_head->obj[ew->id] ;
			break ;
		case 2 :
			break ;
		}
	} else {
		ew->draw_type = 0 ;
		ew->obj_no = ew->id ;
		ew->obj = stage_head->obj[ew->id] ;
	}
}

/*==============================================================*/
/*			Kind 7: slides in from its side with the other		*/
/*			look, with its sounds								*/
/*==============================================================*/
static void st07_07_move( PLAYER_WORK *ew )
{
	if( ew->routine_0 ) return ;
	if( Sys->round < 2 ){
		ew->in_screen = 0 ;
		return ;
	}
	if( ew->routine_1 == 0 ){
		ew->routine_1 ++ ;
		CpSnd_sw_vo_Req( ew, 8 ) ;
	}
	ew->draw_type = OBJ_POS ;
	if( scroll_work.st_r_no_2 < 2 ){
		ew->pos.x = ( ( ew->dir & 1 ) * 2 - 1 ) * ( 50 - scroll_work.timer0 ) * 2 + ew->spd.x ;
	} else {
		CpSnd_sw_vo_Req( ew, 9 ) ;
		ew->routine_0 ++ ;
		ew->pos.x = ew->spd.x ;
		ew->draw_type = 0 ;
	}
}

/*==============================================================*/
/*			Kind 8: the same, then lit by the next steps		*/
/*==============================================================*/
static void st07_08_move( PLAYER_WORK *ew )
{
	Float c ;

	if( !ew->routine_0 ){
		if( Sys->round < 2 ){
			ew->in_screen = 0 ;
			return ;
		}
		ew->draw_type = OBJ_POS | OBJ_FADE ;
		c = 0.5f ;
		if( scroll_work.st_r_no_2 < 2 ){
			ew->pos.x = ( ( ew->dir & 1 ) * 2 - 1 ) * ( 50 - scroll_work.timer0 ) * 2 + ew->spd.x ;
		} else {
			ew->routine_0 ++ ;
			ew->pos.x = ew->spd.x ;
			ew->draw_type = OBJ_FADE ;
		}
	} else {
		switch( ew->routine_1 ){
		case 0 :
			c = 0.5f ;
			if( scroll_work.st_r_no_2 < 3 ) break ;
			ew->routine_1 ++ ;
		case 1 :
			c = scroll_work.timer1 * 0.5f / 12.0f + 0.5f ;
			if( scroll_work.st_r_no_2 < 4 ) break ;
			ew->routine_1 ++ ;
		case 2 :
			c = 1.0f ;
			ew->draw_type = 0 ;
			break ;
		}
	}
	ew->col.r = ew->col.g = ew->col.b = c ;
}

/*==============================================================*/
/*			Kind 9: a side's face, by its fighter's state, and	*/
/*			its vitality's mark									*/
/*==============================================================*/
static void st07_09_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	Sint32 side, k, n, hp ;
	Sint16 no ;

	if( !ew->routine_0 ){
		if( Sys->round < 2 ){
			ew->in_screen = 0 ;
			return ;
		}
		if( scroll_work.st_r_no_2 < 2 ){
			ew->pos.x = ( ( ew->dir & 1 ) * 2 - 1 ) * ( 50 - scroll_work.timer0 ) * 2 + ew->spd.x ;
		} else {
			ew->routine_0 ++ ;
			ew->pos.x = ew->spd.x ;
		}
		return ;
	}
	side = ew->timer0 / 6 ;
	k = ew->timer0 / 2 % 3 ;
	w = &player_work[side] ;
	n = 0 ;
	if( ++ ew->timer1 >= 360 ) ew->timer1 = 0 ;
	if( ew->timer1 > 180 ) n = 1 ;
	if( w->damage_new < w->damage_max / 4 ) n = 2 ;
	if( w->vs_player->dm_dm_cnt >= 2 ) n = 3 ;
	if( Sys->round_clr_flag && Sys->win_player == w->pl_id ) n = 4 ;
	if( ew->timer0 & 1 ){
		no = 12 ;
		if( w->damage_new >= 0 ){
			hp = ( w->damage_new - 1 ) * 9 / w->damage_max ;
			if( hp <= 0 ) hp = 0 ;
			if( hp >= ( 3 - k ) * 3 - 2 ) no = 13 ;
			else if( hp >= ( 2 - k ) * 3 ) no = 14 ;
		}
		if( n == 4 ) ew->in_screen = 0 ;
	} else {
		no = stg7_face[side * 15 + n * 3 + k] ;
	}
	ew->obj_no = no ;
	ew->obj = stage_head->obj[no] ;
}

/*==============================================================*/
/*			Kind 10: placed and turned by the screen's side,	*/
/*			slides in, then runs through its models				*/
/*==============================================================*/
static void st07_0a_move( PLAYER_WORK *ew )
{
	Sint8 *p = stg7_mark[ew->dir] ;

	if( scroll_work.center_x.w.h > p[0] ){
		ew->obj_prio = 1 ;
		ew->pos = ew->spd = stg7_pos_r[ew->dir] ;
		ew->rot = ew->acc = stg7_rot[p[1]] ;
	} else {
		ew->obj_prio = -1 ;
		ew->pos = ew->spd = stg7_pos_l[ew->dir] ;
		ew->rot = ew->acc = stg7_rot[p[2]] ;
	}
	if( !ew->routine_0 ){
		if( Sys->round < 2 ){
			ew->in_screen = 0 ;
			return ;
		}
		ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
		if( scroll_work.st_r_no_2 < 2 ){
			ew->pos.x = ew->obj_prio * ( 50 - scroll_work.timer0 ) * 2 + ew->spd.x ;
		} else {
			ew->routine_0 ++ ;
			ew->draw_type |= OBJ_SCALE ;
			ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
			ew->routine_3 = ew->type0 % 8 ;
		}
	} else {
		if( ++ ew->timer0 >= 32 ){
			ew->timer0 = 0 ;
			ew->timer1 = 8 ;
			if( ++ ew->routine_3 >= 8 ) ew->routine_3 = 0 ;
		}
		if( ew->timer1 ){
			if( ( ew->timer1 & 4 ) == 0 ) ew->scale.y = ( ew->timer1 & 1 ) * 0.15f + 0.85f ;
			ew->timer1 -- ;
		} else {
			ew->pos.y = ew->spd.y ;
		}
		ew->obj_no = ew->id + ew->routine_3 ;
		ew->obj = stage_head->obj[ew->id + ew->routine_3] ;
	}
}

/*==============================================================*/
/*			Kind 11: a member's mark, slid in, lit once the		*/
/*			member has fought									*/
/*==============================================================*/
static void st07_0b_move( PLAYER_WORK *ew )
{
	if( !ew->routine_0 ){
		if( Sys->round < 2 ){
			ew->in_screen = 0 ;
			return ;
		}
		if( scroll_work.st_r_no_2 < 2 ){
			ew->pos.x = ( ew->dir / 3 * 2 - 1 ) * ( 50 - scroll_work.timer0 ) * 2 + ew->spd.x ;
		} else {
			ew->routine_0 ++ ;
			ew->pos.x = ew->spd.x ;
		}
	}
	if( ew->routine_1 == 0 ){
		if( player_work[1 - ew->dir / 3].team_no > ew->dir % 3 || Sys->stage_clr_flag & 1 << ew->dir / 3 ){
			ew->routine_1 ++ ;
			ew->obj_no = ew->id + 1 ;
			ew->obj = stage_head->obj[ew->id + 1] ;
		}
	}
}

/*==============================================================*/
/*			Part no of stg7_part, on ew's matrix				*/
/*==============================================================*/
static void st07_0c_pull_sub( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *nw ;
	Sint8 *p ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	p = stg7_part ;
	nw->id = p[no * 2] ;
	nw->obj_no = nw->id ;
	nw->obj = stage_head->obj[nw->id] ;
	nw->type = *( p += no * 2 + 1 ) ;
	nw->timer0 = 0 ;
	nw->draw_type = OBJ_BASE_MTX ;
	nw->base_mtx = &ew->obj_mtx ;
	nw->master_add = ew ;
}

/*==============================================================*/
/*			Kind 12: a camera, slid in with its parts, that		*/
/*			turns to the fighters as they come near its side	*/
/*==============================================================*/
static void st07_0c_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		if( Sys->round < 2 ){
			ew->in_screen = 0 ;
			break ;
		}
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y ;
		st07_0c_pull_sub( ew, ew->dir * 2 ) ;
		st07_0c_pull_sub( ew, ew->dir * 2 + 1 ) ;
	case 1 :
		if( scroll_work.st_r_no_2 < 2 ){
			ew->pos.x = ( ( ew->dir & 1 ) * 2 - 1 ) * ( 50 - scroll_work.timer0 ) * 2 + ew->spd.x ;
		} else {
			ew->routine_0 ++ ;
			ew->pos.x = ew->spd.x ;
		}
		break ;
	case 2 :
		if( !ew->dir ){
			if( player_work[0].xyz.x.w.h > -160 || player_work[1].xyz.x.w.h > -160 ){
				if( ew->timer0 != 239 ) ew->timer0 ++ ;
			} else {
				if( ew->timer0 ) ew->timer0 -- ;
			}
			ew->pos.x = stg_tblmove_calc( stg7_x12a, 360, ew->timer0, 3 ) ;
			ew->pos.z = stg_tblmove_calc( stg7_z12a, 360, ew->timer0, 3 ) ;
			ew->rot.x = stg_tblmove_calc( stg7_rx12a, 360, ew->timer0, 3 ) ;
			ew->rot.y = stg_tblmove_calc( stg7_ry12a, 360, ew->timer0, 3 ) ;
		} else {
			if( player_work[0].xyz.x.w.h < 160 || player_work[1].xyz.x.w.h < 160 ){
				if( ew->timer0 != 319 ) ew->timer0 ++ ;
			} else {
				if( ew->timer0 ) ew->timer0 -- ;
			}
			ew->pos.x = stg_tblmove_calc( stg7_x12b, 480, ew->timer0, 3 ) ;
			ew->pos.z = stg_tblmove_calc( stg7_z12b, 480, ew->timer0, 3 ) ;
			ew->rot.x = stg_tblmove_calc( stg7_rx12b, 480, ew->timer0, 3 ) ;
			ew->rot.y = stg_tblmove_calc( stg7_ry12b, 480, ew->timer0, 3 ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 13: still										*/
/*==============================================================*/
static void st07_0d_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 14: runs through its models					*/
/*==============================================================*/
static void st07_0e_move( PLAYER_WORK *ew )
{
	Sint16 no ;

	if( ++ ew->timer0 >= 128 ) ew->timer0 = 0 ;
	no = stg_mdlmove_calc( stg7_key14, 128, ew->timer0, 16 ) ;
	no += ew->id ;
	ew->obj_no = no ;
	ew->obj = stage_head->obj[no] ;
}

/*==============================================================*/
/*			Kind 15: brightens as the round starts, lit plain	*/
/*			with the other look									*/
/*==============================================================*/
static void st07_0f_move( PLAYER_WORK *ew )
{
	Float c ;

	if( Sys->round <= 1 ){
		c = 0.5f ;
		ew->draw_type = OBJ_FADE ;
		switch( ew->routine_0 ){
		case 0 :
			if( scroll_work.st_r_no_1 < 2 ) break ;
			ew->routine_0 ++ ;
			ew->timer0 = 1000 ;
		case 1 :
			if( -- ew->timer0 < 0 ) ew->timer0 = 0 ;
			c = 1.0f - ew->timer0 * 0.5f / 1000.0f ;
			if( scroll_work.st_r_no_1 < 3 ) break ;
			ew->routine_0 ++ ;
		case 2 :
			c = 1.0f ;
			ew->draw_type = 0 ;
			break ;
		}
		ew->draw_type |= OBJ_POS ;
		ew->col.r = ew->col.g = ew->col.b = c ;
	} else {
		ew->draw_type = OBJ_POS ;
	}
}

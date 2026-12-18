/* Stage 0's models: the boats that bob, rock and drift, the crates a fighter can land on, the
   things that turn through their models, and a blinking light. */
#include "system.h"
#include "work.h"
#include "se_req.h"
#include "stg_ef.h"
#include "scr.h"

static void st00_00_move( PLAYER_WORK *ew ) ;
static void st00_01_move( PLAYER_WORK *ew ) ;
static void st00_02_move( PLAYER_WORK *ew ) ;
static void st00_03_move( PLAYER_WORK *ew ) ;
static void st00_04_move( PLAYER_WORK *ew ) ;
static void st00_05_move( PLAYER_WORK *ew ) ;
static void st00_06_move( PLAYER_WORK *ew ) ;
static void st00_07_move( PLAYER_WORK *ew ) ;
static void st00_08_move( PLAYER_WORK *ew ) ;
static void st00_09_move( PLAYER_WORK *ew ) ;
static void st00_0a_move( PLAYER_WORK *ew ) ;
static void st00_0b_move( PLAYER_WORK *ew ) ;
static void st00_0c_move( PLAYER_WORK *ew ) ;
static void st00_0d_move( PLAYER_WORK *ew ) ;
static void st00_0e_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 0 model's frame, by its kind				*/
/****************************************************************/
void st00_wk_move( PLAYER_WORK *ew )
{
	static void ( *st00_wk_jmp_tbl[15] )( PLAYER_WORK *ew ) = {
		st00_00_move, st00_01_move, st00_02_move, st00_03_move, st00_04_move, st00_05_move, st00_06_move, st00_07_move,
		st00_08_move, st00_09_move, st00_0a_move, st00_0b_move, st00_0c_move, st00_0d_move, st00_0e_move,
	} ;

	ew->in_screen = 1 ;
	/* a stage effect's bytes: type its routine (st00_wk_jmp_tbl), id its first model; dir and type0 its routine's own */
	st00_wk_jmp_tbl[ew->type]( ew ) ;
}

/* the kinds' curves and models in turn */
static Float st00_s001_pos[8] = {
	0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
} ;
static Float stg0_rx3[25] = {
	0.0f, 1.5f, 3.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, -1.5f, -3.0f, -5.0f, -5.0f, -3.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
} ;
static Float stg0_y3[25] = {
	-57.3f, -57.3f, -52.3f, -50.3f, -54.3f, -57.3f, -59.3f, -62.3f, -59.3f,
	-57.3f, -50.3f, -44.3f, -50.3f, -57.3f, -52.3f, -50.3f, -54.3f, -57.3f,
	-59.3f, -62.3f, -59.3f, -57.3f, -50.3f, -44.3f, -50.3f,
} ;
static Sint16 stg0_no4[8] = {
	0, 1, 2, 3, 4, 3, 2, 1,
} ;
static Float stg0_rx5[22] = {
	0.0f, -1.5f, -3.0f, -3.0f, -4.5f, -3.0f, -1.5f, -0.5f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.5f, 3.0f, 3.0f, 4.5f, 3.0f, 1.5f, 3.0f, 1.0f,
} ;
static Float stg0_y5[22] = {
	-59.0f, -58.0f, -55.0f, -49.0f, -45.0f, -51.0f, -55.0f, -58.0f, -59.0f, -63.0f, -58.0f,
	-51.0f, -55.0f, -59.0f, -58.0f, -55.0f, -49.0f, -45.0f, -51.0f, -55.0f, -58.0f, -59.0f,
} ;
static Sint16 stg0_no6[14] = {
	0, 0, 0, 1, 2, 3, 4, 5, 5, 5, 4, 3, 2, 1,
} ;
static Float stg0_hop[8] = {
	0.0f, 0.8f, 0.8f, 0.7f, 0.0f, 0.7f, -0.0f, 0.0f,
} ;
static Float stg0_y9[16] = {
	0.0f, 0.0f, -1.0f, -2.0f, -1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, -0.5f, -1.0f, -0.5f, 0.0f, 0.0f, 0.0f,
} ;
static Float stg0_rx9[16] = {
	0.0f, 0.0f, 0.0f, 0.4f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.2f, 0.0f, 0.0f, 0.0f, 0.0f,
} ;
static Float stg0_rx9b[18] = {
	0.0f, 0.0f, -1.5f, -0.7f, -1.5f, -0.7f, -1.5f, -1.0f, -1.5f,
	-0.7f, -1.5f, -1.0f, -0.8f, -0.5f, -0.3f, -0.5f, -0.3f, 0.0f,
} ;
static Float stg0_ry9b[18] = {
	0.0f, 0.0f, -2.5f, -6.0f, -8.5f, -11.0f, -13.5f, -16.0f, -19.5f,
	-22.0f, -24.5f, -27.0f, -30.0f, -32.5f, -35.5f, -38.0f, -40.0f, -40.0f,
} ;
/* a boat's parts: each one's model and its kind (and 64, the left one) */
static Uint8 stg0_part[9][2] = {
	{ 20, 10 }, { 21, 11 }, { 22, 12 }, { 23, 75 }, { 24, 76 }, { 26, 10 }, { 27, 11 }, { 28, 12 }, { 29, 75 },
} ;
static VEC3 stg0_part_pos[9] = {
	{ 0.4300003f, 53.418f, 15.099991f },
	{ -2.58f, 44.158f, 40.37f },
	{ 15.54f, -4.256f, 33.782f },
	{ 15.633f, 51.492f, -67.55f },
	{ 19.625f, 16.809f, -25.21f },
	{ -20.754997f, 119.065994f, 34.5f },
	{ -9.23f, -26.94f, 33.183f },
	{ -10.89f, -9.682f, 17.078f },
	{ -8.225f, 17.657f, -65.88f },
} ;
static Float st00_s021_ang[32] = {
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.5f, 3.0f, 2.0f,
	0.0f, 0.5f, 1.0f, 0.7f, 0.0f, 1.5f, 3.0f, 2.0f,
	0.0f, 0.5f, 1.0f, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
} ;
static Float st00_s022_ang[32] = {
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 3.0f, 2.5f,
	0.0f, 0.5f, 1.0f, 0.7f, 0.0f, 1.0f, 3.0f, 2.5f,
	0.0f, 0.5f, 1.0f, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
} ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st00_00_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: a bob up and down							*/
/*==============================================================*/
static void st00_01_move( PLAYER_WORK *ew )
{
	Float y ;

	if( ++ ew->timer0 >= 64 ) ew->timer0 = 0 ;
	y = stg_tblmove_calc( st00_s001_pos, 64, ew->timer0, 8 ) ;
	ew->pos.y = y + ew->spd.y ;
}

/*==============================================================*/
/*			Kind 2: a drift back, from its far end again		*/
/*==============================================================*/
static void st00_02_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_POS ;
	ew->pos.z = ew->pos.z + -0.4f ;
	if( ew->pos.z <= -2600.0f ) ew->pos.z = 154.0f ;
}

/*==============================================================*/
/*			Kind 3: a rock and a bob							*/
/*==============================================================*/
static void st00_03_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y ;
	ew->rot.y = -90.0f ;
	if( ++ ew->timer0 >= 150 ) ew->timer0 = 0 ;
	ew->pos.y = stg_tblmove_calc( stg0_y3, 150, ew->timer0, 25 ) ;
	ew->rot.x = stg_tblmove_calc( stg0_rx3, 150, ew->timer0, 25 ) ;
}

/*==============================================================*/
/*			Kind 4: its models in turn							*/
/*==============================================================*/
static void st00_04_move( PLAYER_WORK *ew )
{
	Sint16 no ;

	if( ++ ew->timer0 >= 96 ) ew->timer0 = 0 ;
	no = stg_mdlmove_calc( stg0_no4, 96, ew->timer0, 8 ) ;
	no += ew->id ;
	ew->obj_no = no ;
	ew->obj = stage_head->obj[no] ;
}

/*==============================================================*/
/*			Kind 5: another rock and bob						*/
/*==============================================================*/
static void st00_05_move( PLAYER_WORK *ew )
{
	Float y ;

	ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y ;
	ew->rot.y = -90.0f ;
	if( ++ ew->timer0 >= 176 ) ew->timer0 = 0 ;
	y = stg_tblmove_calc( stg0_y5, 176, ew->timer0, 22 ) ;
	ew->pos.y = y + ew->spd.y + 54.0f ;
	ew->rot.x = stg_tblmove_calc( stg0_rx5, 176, ew->timer0, 22 ) ;
}

/*==============================================================*/
/*			Kind 6: its models in turn, slower					*/
/*==============================================================*/
static void st00_06_move( PLAYER_WORK *ew )
{
	Sint16 no ;

	if( ++ ew->timer0 >= 56 ) ew->timer0 = 0 ;
	no = stg_mdlmove_calc( stg0_no6, 56, ew->timer0, 14 ) ;
	no += ew->id ;
	ew->obj_no = no ;
	ew->obj = stage_head->obj[no] ;
}

/*==============================================================*/
/*			A fighter in the air over it, taken as the one		*/
/*			that will land on it								*/
/*==============================================================*/
static void st00_07_check_sub( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->pl_damage_flag && w->jump_flag ){
		ew->routine_0 = 1 ;
		ew->timer0 = 0 ;
		ew->master_add = w ;
	}
}

/*==============================================================*/
/*			Its three pieces as it breaks						*/
/*==============================================================*/
static void st00_07_pull_sub( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;
	Sint8 i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
		nw->jmp_addr = stg_ef_main ;
		nw->id = i + 36 ;
		nw->obj_no = nw->id ;
		nw->obj = stage_head->obj[nw->id] ;
		nw->type = 8 ;
		nw->dir = i ;
		nw->timer0 = 0 ;
		nw->draw_type = OBJ_POS ;
		nw->pos = nw->spd = ew->pos ;
	}
}

/*==============================================================*/
/*			Kind 7: a crate that sinks when a fighter lands on	*/
/*			it, and breaks at the stage's left end				*/
/*==============================================================*/
static void st00_07_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	switch( ew->routine_0 ){
	case 0 :
		st00_07_check_sub( ew, &player_work[0] ) ;
		st00_07_check_sub( ew, &player_work[1] ) ;
		break ;
	case 1 :
		w = ew->master_add ;
		if( w->land_pos >= w->xyz.y.w.h ) break ;
		ew->routine_0 ++ ;
	case 2 :
		w = ew->master_add ;
		if( w->land_pos < w->xyz.y.w.h ) break ;
		ew->routine_0 = 3 ;
		if( scroll_work.center_x.w.h >= -129 ) break ;
		if( w->kabe_flag != 1 ) break ;
		if( ew->id != 31 ) break ;
		ew->routine_0 = 4 ;
		st00_07_pull_sub( ew ) ;
		CpSnd_sw_vo_Req( ew, 8 ) ;
		CpSnd_st_pan_Req( ew, 8, 2 ) ;
		break ;
	case 3 :
		ew->pos.y = stg0_hop[ew->timer0] + ew->spd.y ;
		if( ++ ew->timer0 >= 14 ){
			ew->routine_0 = 0 ;
			ew->timer0 = 0 ;
			ew->pos.y = ew->spd.y ;
		}
		break ;
	case 4 :
		ew->obj_no = ew->id + ew->timer0 / 8 + 1 ;
		ew->obj = stage_head->obj[ew->id + ew->timer0 / 8 + 1] ;
		ew->pos.y = nlSin( DEG_ANG( ew->timer0 * 5.625f ) ) * 4.0f + ew->spd.y ;
		if( ++ ew->timer0 < 32 ) break ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		ew->in_screen = 0 ;
		ew->obj_no = ew->id ;
		ew->obj = stage_head->obj[ew->id] ;
		break ;
	case 5 :
		ew->in_screen = 0 ;
		if( scroll_work.center_x.w.h > -100 ) ew->routine_0 = 0 ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 8: a piece of it, thrown out and freed			*/
/*==============================================================*/
static void st00_08_move( PLAYER_WORK *ew )
{
	Float s ;

	s = nlSin( DEG_ANG( ew->timer0 * 6.5625f ) ) ;
	ew->pos.x = ew->spd.x + ew->dir * ew->timer0 * 0.3f ;
	ew->pos.y = ew->spd.y + ( ew->dir * 3.0f + 10.0f ) * s ;
	ew->pos.z = -( ew->dir * ew->timer0 * 0.4f ) + ew->spd.z ;
	if( ++ ew->timer0 < 32 ) return ;
	ew->in_screen = 0 ;
	Push_work( ew ) ;
}

/*==============================================================*/
/*			A part of kind 9's model, on the one before it		*/
/*==============================================================*/
static PLAYER_WORK *st00_09_pull_sub( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *nw ;
	Uint8 *p = stg0_part[no] ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return NULL ;
	nw->jmp_addr = stg_ef_main ;
	nw->id = p[0] ;
	nw->obj_no = nw->id ;
	nw->obj = stage_head->obj[nw->id] ;
	nw->type = p[1] & 63 ;
	nw->dir = p[1] & 64 ;
	nw->timer0 = 0 ;
	nw->pos = nw->spd = stg0_part_pos[no] ;
	nw->draw_type = OBJ_POS | OBJ_BASE_MTX ;
	nw->base_mtx = &ew->obj_mtx ;
	nw->master_add = ew ;
	return nw ;
}

/*==============================================================*/
/*			Kind 9: a boat with its parts, that bobs, rocks		*/
/*			and drifts to and fro								*/
/*==============================================================*/
static void st00_09_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PLAYER_WORK *p ;
	Float y ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y ;
		if( ew->dir == 0 ){
			w = st00_09_pull_sub( ew, 0 ) ;
			p = st00_09_pull_sub( w, 1 ) ;
			st00_09_pull_sub( p, 2 ) ;
			p = st00_09_pull_sub( w, 3 ) ;
			st00_09_pull_sub( p, 4 ) ;
		} else {
			w = st00_09_pull_sub( ew, 5 ) ;
			p = st00_09_pull_sub( w, 6 ) ;
			st00_09_pull_sub( p, 7 ) ;
			st00_09_pull_sub( w, 8 ) ;
		}
	}
	if( ++ ew->timer0 >= 160 ) ew->timer0 = 0 ;
	y = stg_tblmove_calc( stg0_y9, 160, ew->timer0, 16 ) ;
	ew->pos.y = y + ew->spd.y ;
	ew->rot.x = stg_tblmove_calc( stg0_rx9, 160, ew->timer0, 16 ) ;
	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->routine_2 = 1 - ew->dir ;
		ew->timer1 = 300 ;
	case 1 :
		if( -- ew->timer1 != 0 ) break ;
		ew->routine_1 = ( ew->routine_2 & 1 ) == 0 ? 2 : 5 ;
		ew->routine_2 = 1 - ew->routine_2 ;
		break ;
	case 2 :
		ew->rot.x = stg_tblmove_calc( stg0_rx9b, 360, ew->timer1, 18 ) ;
		ew->rot.y = stg_tblmove_calc( stg0_ry9b, 360, ew->timer1, 18 ) ;
		if( ew->dir & 1 ){
			ew->rot.x = -ew->rot.x ;
			ew->rot.y = -ew->rot.y ;
		}
		if( ++ ew->timer1 >= 340 ){
			ew->routine_1 ++ ;
			ew->timer1 = 300 ;
		}
		break ;
	case 3 :
		ew->rot.x = 0.0f ;
		if( -- ew->timer1 != 0 ) break ;
		ew->routine_1 ++ ;
	case 4 :
		ew->rot.x = stg_tblrevs_calc( stg0_rx9b, 360, ew->timer1, 18 ) ;
		ew->rot.y = stg_tblrevs_calc( stg0_ry9b, 360, ew->timer1, 18 ) ;
		if( ew->dir & 1 ){
			ew->rot.x = -ew->rot.x ;
			ew->rot.y = -ew->rot.y ;
		}
		if( ++ ew->timer1 >= 340 ){
			ew->routine_1 = 1 ;
			ew->timer1 = 300 ;
		}
		break ;
	case 5 :
		if( ew->dir & 1 ) ew->pos.x += 0.1f ;
		else ew->pos.x -= 0.1f ;
		if( ++ ew->timer1 >= 340 ){
			ew->routine_1 ++ ;
			ew->timer1 = 300 ;
		}
		break ;
	case 6 :
		ew->rot.x = 0.0f ;
		if( -- ew->timer1 != 0 ) break ;
		ew->routine_1 ++ ;
	case 7 :
		if( ew->dir & 1 ) ew->pos.x -= 0.1f ;
		else ew->pos.x += 0.1f ;
		if( ++ ew->timer1 >= 340 ){
			ew->routine_1 = 1 ;
			ew->timer1 = 300 ;
			ew->pos.x = ew->spd.x ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 10: in step with the model it is on			*/
/*==============================================================*/
static void st00_0a_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->timer0 = w->timer0 ;
}

/*==============================================================*/
/*			Kinds 11 and 12: in step with it, rocking			*/
/*==============================================================*/
static void st00_0b_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->timer0 = w->timer0 ;
	ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_BASE_MTX ;
	ew->rot.x = stg_tblmove_calc( st00_s021_ang, 160, ew->timer0, 32 ) ;
	if( ew->dir ) ew->rot.x = -ew->rot.x ;
}

static void st00_0c_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->timer0 = w->timer0 ;
	ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_BASE_MTX ;
	ew->rot.x = stg_tblmove_calc( st00_s022_ang, 160, ew->timer0, 32 ) ;
	if( ew->dir ) ew->rot.x = -ew->rot.x ;
}

/*==============================================================*/
/*			Kind 13: a drift back, from where it began again	*/
/*==============================================================*/
static void st00_0d_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_POS ;
	ew->pos.z = ew->pos.z + -0.4f ;
	if( ew->pos.z <= -3832.0f ) ew->pos.z = ew->spd.z ;
}

/*==============================================================*/
/*			Kind 14: a blink each second						*/
/*==============================================================*/
static void st00_0e_move( PLAYER_WORK *ew )
{
	ew->in_screen = ew->dir ;
	if( ++ ew->timer0 > 60 ){
		ew->timer0 = 0 ;
		ew->dir = 1 - ew->dir ;
	}
}

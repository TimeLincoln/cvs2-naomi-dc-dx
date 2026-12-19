/* Stage 6's models: kind 3's, which runs along its lines with its two parts and its sound, and the
   ones that swing or turn along their keys, some with a part of their own. */
#include "system.h"
#include "work.h"
#include "se_req.h"
#include "stg_ef.h"
#include "scr.h"

static void st06_00_move( PLAYER_WORK *ew ) ;
static void st06_01_move( PLAYER_WORK *ew ) ;
static void st06_02_move( PLAYER_WORK *ew ) ;
static void st06_03_move( PLAYER_WORK *ew ) ;
static void st06_04_move( PLAYER_WORK *ew ) ;
static void st06_05_move( PLAYER_WORK *ew ) ;
static void st06_06_move( PLAYER_WORK *ew ) ;
static void st06_07_move( PLAYER_WORK *ew ) ;
static void st06_08_move( PLAYER_WORK *ew ) ;
static void st06_09_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 6 model's frame, by its kind				*/
/****************************************************************/
void st06_wk_move( PLAYER_WORK *ew )
{
	static void ( *st06_wk_jmp_tbl[10] )( PLAYER_WORK *ew ) = {
		st06_00_move, st06_01_move, st06_02_move, st06_03_move, st06_04_move,
		st06_05_move, st06_06_move, st06_07_move, st06_08_move, st06_09_move,
	} ;

	ew->in_screen = 1 ;
	/* a stage effect's bytes: type its routine (st06_wk_jmp_tbl), id its first model; dir and type0 its routine's own */
	st06_wk_jmp_tbl[ew->type]( ew ) ;
}

/* kind 1's turn on y, over 2688 frames */
static Float st06_s001_ang[64] = {
	-45.0f, -45.0f, -45.0f, -45.0f, -30.0f, -32.0f, -29.0f, -30.0f,
	-60.0f, -61.0f, -60.0f, -60.0f, -60.0f, -60.0f, -60.0f, -60.0f,
	-49.8f, -50.5f, -50.2f, -50.0f, -50.0f, -50.0f, -50.0f, -50.0f,
	-45.0f, -45.0f, -30.0f, -30.0f, -45.0f, -45.0f, -30.0f, -30.0f,
	-30.0f, -45.0f, -45.0f, -45.0f, -30.0f, -20.0f, -40.0f, -50.0f,
	-45.0f, -45.0f, -45.0f, -45.0f, -45.0f, -20.0f, -22.0f, -20.0f,
	-20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -10.0f, -10.0f, -10.0f,
	-10.0f, -45.0f, -46.0f, -44.0f, -45.0f, -45.0f, -45.0f, -45.0f,
} ;

/* the parts st06_01_pull_sub sets: each one's model and kind */
static Sint8 stg6_part[8] = {
	2, 6, 9, 7, 10, 8, 8, 9,
} ;

/* kind 3's lines: its turns on x, y and z, in 1440/65536ths of a degree, its place, and its size,
   in 16ths */
static TBL_POINT stg6_rx3[13] = {
	{ 0, 4 }, { 0, 200 }, { -641, 320 }, { -306, 400 }, { -306, 480 }, { -389, 520 },
	{ -320, 600 }, { -320, 680 }, { -248, 760 }, { 248, 920 }, { -317, 1000 }, { -337, 1200 },
	{ -337, 1600 },
} ;
static TBL_POINT stg6_ry3[13] = {
	{ -5642, 4 }, { -5455, 200 }, { -5495, 320 }, { -5465, 400 }, { -5465, 480 }, { -6314, 520 },
	{ -6304, 600 }, { -6304, 680 }, { -7512, 760 }, { -9837, 920 }, { -10511, 1000 }, { -10636, 1200 },
	{ -10636, 1600 },
} ;
static TBL_POINT stg6_rz3[13] = {
	{ 0, 4 }, { 0, 200 }, { 742, 320 }, { 354, 400 }, { 354, 480 }, { 503, 520 },
	{ 399, 600 }, { 399, 680 }, { 250, 760 }, { -111, 920 }, { -212, 1000 }, { -238, 1200 },
	{ -238, 1600 },
} ;
static TBL_POINT stg6_x3[14] = {
	{ 48, 4 }, { -165, 200 }, { -357, 280 }, { -412, 320 }, { -407, 360 }, { -440, 520 },
	{ -445, 600 }, { -461, 682 }, { -762, 760 }, { -730, 800 }, { -939, 920 }, { -1401, 1000 },
	{ -1846, 1200 }, { -2477, 1600 },
} ;
static TBL_POINT stg6_y3[14] = {
	{ 176, 4 }, { 1288, 198 }, { 1288, 276 }, { 1078, 324 }, { 1364, 420 }, { 773, 532 },
	{ 858, 600 }, { 705, 680 }, { 799, 760 }, { 601, 800 }, { 1311, 920 }, { 1016, 1000 },
	{ 1489, 1196 }, { 1422, 1602 },
} ;
static TBL_POINT stg6_z3[14] = {
	{ -4031, 4 }, { -3168, 200 }, { -2634, 280 }, { -2656, 320 }, { -2657, 360 }, { -2238, 520 },
	{ -2215, 600 }, { -2219, 680 }, { -2153, 756 }, { -2195, 800 }, { -2479, 920 }, { -3096, 1000 },
	{ -3721, 1200 }, { -4512, 1600 },
} ;
static TBL_POINT stg6_s3[6] = {
	{ 6, 2 }, { 8, 288 }, { 16, 480 }, { 12, 976 }, { 7, 1212 }, { 5, 1600 },
} ;
static TBL_POINT *stg6_line[7] = {
	stg6_rx3, stg6_ry3, stg6_rz3, stg6_x3, stg6_y3, stg6_z3, stg6_s3,
} ;
static Sint8 stg6_line_n[7] = { 13, 13, 13, 14, 14, 14, 6, } ;

/* kind 5's place */
static VEC3 stg6_v = { -45.0872f, -2.0139f, -0.8941f } ;

/* the keys of kinds 6 to 9: kind 7's over 256 frames, the others' over 2688; stg_tblmove_calc reads the
   first 64 of kind 6's and kind 9's */
static Float st06_s002_ang[67] = {
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 20.0f,
	24.0f, 18.0f, 21.0f, 20.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 19.0f, 20.0f, 19.5f, 20.0f, 20.5f, 20.0f, 20.0f,
	5.0f, 20.0f, 15.0f, 15.5f, 15.0f, 15.5f, 20.0f, 20.0f,
	20.0f, 0.0f, 20.0f, 10.0f, 12.0f, 10.0f, 10.0f, 10.0f,
	10.0f, 10.0f, 10.0f, 0.0f, 2.0f, 0.0f, 0.0f, 5.0f,
	5.0f, 5.0f, 5.0f, 20.0f, 20.5f, 20.0f, 20.5f, 0.0f,
	4.0f, 2.0f, 0.0f,
} ;
static Float st06_s009_ang[16] = {
	0.0f, 0.0f, 0.0f, 0.0f, -5.0f, -5.0f, -5.0f, -5.0f,
	-5.0f, -5.0f, -5.0f, -5.0f, 0.0f, 0.0f, 0.0f, 0.0f,
} ;
static Float stg6_ry8[64] = {
	0.0f, 0.0f, 0.0f, 0.0f, -5.0f, -5.0f, -5.0f, -5.0f,
	0.0f, 0.0f, 0.0f, 0.0f, -5.0f, -10.0f, -5.0f, -20.0f,
	30.0f, 30.0f, 30.0f, 30.0f, 30.0f, 30.0f, 30.0f, 0.0f,
	0.0f, -5.0f, 0.0f, -10.0f, 10.0f, 5.0f, -5.0f, -5.0f,
	10.0f, 0.0f, 0.0f, 0.0f, 5.0f, 5.0f, -5.0f, 5.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 5.0f, 5.0f, 5.0f, 5.0f,
	0.0f, 0.0f, 0.0f, 0.0f, -5.0f, -5.0f, -5.0f, -5.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 5.0f, 5.0f, 5.0f, 5.0f,
} ;
static Float stg6_rx8[64] = {
	0.0f, 0.0f, 0.0f, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 4.0f, -2.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 5.0f, -8.0f, 10.0f, -4.0f, 1.0f, -8.0f,
	0.0f, 4.0f, -4.0f, 8.0f, -8.0f, 0.0f, 2.0f, 0.0f,
	0.0f, 0.0f, -8.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 8.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, -4.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
} ;
static Float stg6_rx9[65] = {
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 20.0f,
	24.0f, 18.0f, 21.0f, 20.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 5.0f, 5.0f, -5.0f, -5.0f, 5.0f, 5.0f, 0.0f,
	-10.0f, -5.0f, 0.0f, 0.0f, 0.0f, 5.0f, 10.0f, 5.0f,
	0.0f, 10.0f, 12.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f,
	10.0f, 0.0f, 2.0f, 0.0f, 0.0f, 5.0f, 5.0f, 5.0f,
	5.0f, 20.0f, 20.5f, 20.0f, 20.5f, 0.0f, 4.0f, 2.0f,
	0.0f,
} ;
static Float stg6_rz9[64] = {
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, -4.0f, 0.0f, 20.0f, 20.0f, 30.0f, 20.0f, 0.0f,
	0.0f, 20.0f, 0.0f, -8.0f, 10.0f, 0.0f, 4.0f, 0.0f,
	0.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -5.0f, 0.0f, 0.0f,
	1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
} ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st06_00_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Part no of stg6_part, on ew's matrix				*/
/*==============================================================*/
static void st06_01_pull_sub( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *nw ;
	Sint8 *p ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	p = stg6_part ;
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
/*			Kind 1: turned on y along its keys, with three		*/
/*			parts												*/
/*==============================================================*/
static void st06_01_move( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_POS | OBJ_ROT_Y ;
		st06_01_pull_sub( ew, 0 ) ;
		st06_01_pull_sub( ew, 1 ) ;
		st06_01_pull_sub( ew, 2 ) ;
	}
	if( ++ ew->timer0 >= 2688 ) ew->timer0 = 0 ;
	ew->rot.y = stg_tblmove_calc( st06_s001_ang, 2688, ew->timer0, 64 ) ;
}

/*==============================================================*/
/*			Kind 2: every 300 frames, blinks to its next model	*/
/*			for 32												*/
/*==============================================================*/
static void st06_02_move( PLAYER_WORK *ew )
{
	if( ew->timer1 ){
		ew->timer1 -- ;
		ew->obj_no = ew->id + ( ew->timer1 / 8 & 1 ) ;
		ew->obj = stage_head->obj[ew->id + ( ew->timer1 / 8 & 1 )] ;
	} else {
		if( ++ ew->timer0 >= 300 ){
			ew->timer0 = 0 ;
			ew->timer1 = 32 ;
		}
		ew->obj_no = ew->id ;
		ew->obj = stage_head->obj[ew->id] ;
	}
}

/*==============================================================*/
/*			Kind 3's part no, kind 4 or 5, on ew's matrix		*/
/*==============================================================*/
static void st06_03_pull_sub( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	nw->id = no + 6 ;
	nw->obj_no = nw->id ;
	nw->obj = stage_head->obj[nw->id] ;
	nw->type = no + 4 ;
	nw->draw_type = OBJ_ROT_Y | OBJ_SCALE | OBJ_BASE_MTX ;
	if( no ){
		nw->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_SCALE | OBJ_BASE_MTX ;
		nw->rot.y = -90.0f ;
		nw->pos = nw->spd = stg6_v ;
	}
	nw->base_mtx = &ew->obj_mtx ;
	nw->master_add = ew ;
}

/*==============================================================*/
/*			Kind 3: along its lines, with its two parts, its	*/
/*			sound louder the nearer it is						*/
/*==============================================================*/
static void st06_03_move( PLAYER_WORK *ew )
{
	TBL_POINT **line ;
	Sint8 *n ;
	Float vol ;
	Uint16 pan ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE ;
		st06_03_pull_sub( ew, 0 ) ;
		st06_03_pull_sub( ew, 1 ) ;
		ew->rate_x = -1 ;
	}
	if( ew->rate_x != Sys->round ){
		ew->rate_x = Sys->round ;
		CpSnd_sw_vo_Req( ew, 8 ) ;
		CpSnd_st_vol_Req( ew, 8, 0 ) ;
	}
	line = stg6_line ;
	n = stg6_line_n ;
	if( ++ ew->timer0 >= 1600 ) ew->timer0 = 0 ;
	ew->rot.x = stg_mtnmove_calc_l( line[0], ew->timer0, n[0] ) * 1440.0f / 65536.0f ;
	ew->rot.y = stg_mtnmove_calc_l( line[1], ew->timer0, n[1] ) * 1440.0f / 65536.0f ;
	ew->rot.z = stg_mtnmove_calc_l( line[2], ew->timer0, n[2] ) * 1440.0f / 65536.0f ;
	ew->pos.x = stg_mtnmove_calc_l( line[3], ew->timer0, n[3] ) / 16.0f ;
	ew->pos.y = stg_mtnmove_calc_l( line[4], ew->timer0, n[4] ) / 16.0f ;
	ew->pos.z = stg_mtnmove_calc_l( line[5], ew->timer0, n[5] ) / 16.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = stg_mtnmove_calc_l( line[6], ew->timer0, n[6] ) / 16.0f ;
	if( ( ew->timer0 & 7 ) == 0 ){
		vol = ew->pos.z + 130.0f ;
		vol = -vol ;
		vol = 128.0f - vol ;
		if( vol < 0.0f ) vol = 0.0f ;
		CpSnd_st_vol_Req( ew, 8, vol ) ;
		pan = get_2d_pan2( ew ) ;
		CpSnd_st_pan_Req( ew, 8, pan ) ;
	}
}

/*==============================================================*/
/*			Kind 4: sized with its parent, turning on y			*/
/*==============================================================*/
static void st06_04_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->scale = w->scale ;
	ew->pos.x = ew->spd.x * w->scale.x ;
	ew->pos.y = ew->spd.y * w->scale.y ;
	ew->pos.z = ew->spd.z * w->scale.z ;
	if( ++ ew->timer0 >= 360 ) ew->timer0 -= 360 ;
	ew->rot.y = ew->timer0 * 50.0f ;
}

/*==============================================================*/
/*			Kind 5: the same, turning on x						*/
/*==============================================================*/
static void st06_05_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->scale = w->scale ;
	ew->pos.x = ew->spd.x * w->scale.x ;
	ew->pos.y = ew->spd.y * w->scale.y ;
	ew->pos.z = ew->spd.z * w->scale.z ;
	if( ++ ew->timer0 >= 360 ) ew->timer0 -= 360 ;
	ew->rot.x = ew->timer0 * 50.0f ;
}

/*==============================================================*/
/*			Kind 6: turned on x along its keys, with a part		*/
/*==============================================================*/
static void st06_06_move( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_ROT_X ;
		st06_01_pull_sub( ew, 3 ) ;
	}
	if( ++ ew->timer0 >= 2688 ) ew->timer0 = 0 ;
	ew->rot.x = stg_tblmove_calc( st06_s002_ang, 2688, ew->timer0, 64 ) ;
}

/*==============================================================*/
/*			Kind 7: turned on y along its keys					*/
/*==============================================================*/
static void st06_07_move( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y ;
		ew->pos.x = 21.0f ;
		ew->pos.y = 2.0f ;
		ew->pos.z = 0.0f ;
		ew->rot.x = 90.0f ;
	}
	if( ++ ew->timer0 >= 256 ) ew->timer0 = 0 ;
	ew->rot.y = stg_tblmove_calc( st06_s009_ang, 256, ew->timer0, 16 ) ;
}

/*==============================================================*/
/*			Kind 8: turned on y and x along its keys			*/
/*==============================================================*/
static void st06_08_move( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
	}
	if( ++ ew->timer0 >= 2688 ) ew->timer0 = 0 ;
	ew->rot.y = stg_tblmove_calc( stg6_ry8, 2688, ew->timer0, 64 ) ;
	ew->rot.x = stg_tblmove_calc( stg6_rx8, 2688, ew->timer0, 64 ) ;
}

/*==============================================================*/
/*			Kind 9: turned on x and z along its keys			*/
/*==============================================================*/
static void st06_09_move( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_POS | OBJ_ROT_X | OBJ_ROT_Z ;
		ew->pos.x = -27.0f ;
		ew->pos.y = 0.86f ;
		ew->pos.z = 28.4f ;
		ew->dir = 0 ;
	}
	if( ++ ew->timer0 >= 2688 ) ew->timer0 = 0 ;
	ew->rot.x = stg_tblmove_calc( stg6_rx9, 2688, ew->timer0, 64 ) ;
	ew->rot.z = stg_tblmove_calc( stg6_rz9, 2688, ew->timer0, 64 ) ;
}

/* The common effects of the fighters' system moves: a throw's escape, the parry, and others, each a few
   pictures of the scene's models that grow, fade or turn by tables of points. */
#include "work.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"

/* where an effect stands from each fighter */
typedef struct EF_POS {
	Sint16	x, y ;
} EF_POS ;

/* where a puff of dust stands from the fighter's feet, and its size */
typedef struct EF_DUST_POS {
	Sint16	x, y ;
	Float	s ;
} EF_DUST_POS ;

static void ef_nagenuke_public( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind ) ;
static void ef_nagenuke_move( PLAYER_WORK *ew ) ;
static void ef_blocking_move( PLAYER_WORK *ew ) ;
static void ef_power_max_move( PLAYER_WORK *ew ) ;
static void ring_ef_main( PLAYER_WORK *ew ) ;
static void ef_tame_move( PLAYER_WORK *ew ) ;
static void ef_tame_pos_set( PLAYER_WORK *ew ) ;
static void ef_pgcancel2_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void ef_gcancel_move( PLAYER_WORK *ew ) ;
static void ef_jmp_set2( PLAYER_WORK *dw ) ;
static void ef_jmp_move( PLAYER_WORK *ew ) ;
static void ef_jmp_move2( PLAYER_WORK *ew ) ;
static void ef_smoke_dash_move( PLAYER_WORK *ew ) ;
static void ef_smoke_at_move( PLAYER_WORK *ew ) ;
static void follow_dir_main( PLAYER_WORK *ew ) ;

/* a throw's escape: each picture's width and height, and the second's brightness and turn, in sixteenths */
static TBL_POINT esc_sx0[3] = { { 8, 0 }, { 16, 2 }, { 0, 5 } } ;
static TBL_POINT esc_sy0[3] = { { 8, 0 }, { 16, 2 }, { 48, 5 } } ;
static TBL_POINT esc_s1[2] = { { 8, 0 }, { 32, 15 } } ;
static TBL_POINT esc_col1[2] = { { 16, 10 }, { 0, 15 } } ;
static TBL_POINT esc_rot1[2] = { { 0, 0 }, { -32768, 15 } } ;

/* a picture's tables start at its dir */
static TBL_POINT *esc_tbl[6] = { esc_sx0, esc_sy0, esc_s1, esc_s1, esc_col1, esc_rot1 } ;
static Sint8 esc_cnt[6] = { 3, 3, 2, 2, 2, 2 } ;

/* the parry: each picture's size, the second's turn, and its brightness */
static TBL_POINT parry_s0[4] = { { 32, 0 }, { 38, 2 }, { 41, 4 }, { 32, 20 } } ;
static TBL_POINT parry_col0[2] = { { 16, 10 }, { 0, 20 } } ;
static TBL_POINT parry_s1[4] = { { 32, 0 }, { 38, 2 }, { 46, 8 }, { 0, 12 } } ;
static TBL_POINT parry_col1[3] = { { 16, 8 }, { 8, 10 }, { 0, 12 } } ;
static TBL_POINT parry_s2[3] = { { 16, 0 }, { 25, 6 }, { 32, 20 } } ;
static TBL_POINT parry_col2[2] = { { 16, 6 }, { 0, 20 } } ;

static TBL_POINT *parry_tbl[7] = { parry_s0, parry_col0, parry_s1, esc_rot1, parry_col1, parry_s2, parry_col2 } ;
static Sint8 parry_cnt[7] = { 4, 2, 4, 2, 3, 3, 2 } ;

/* the gauge's flash: two rings that swell and turn, and a burst that fades */
static TBL_POINT gauge_sx0[4] = { { 25, 0 }, { 32, 1 }, { 16, 5 }, { 0, 10 } } ;
static TBL_POINT gauge_sy0[4] = { { 25, 0 }, { 32, 1 }, { 64, 5 }, { 128, 10 } } ;
static TBL_POINT gauge_rot0[2] = { { 0, 0 }, { 5461, 10 } } ;
static TBL_POINT gauge_s2[2] = { { 0, 0 }, { 96, 10 } } ;
static TBL_POINT gauge_col2[2] = { { 16, 6 }, { 0, 10 } } ;

static TBL_POINT *gauge_tbl[6] = { gauge_sx0, gauge_sy0, gauge_rot0, gauge_s2, gauge_s2, gauge_col2 } ;
static Sint8 gauge_cnt[5] = { 4, 4, 2, 2, 2 } ;	/* the burst's fade reads past it, a 0 */

/* two rings that blink as they grow and fade */
static TBL_POINT ring_s0[2] = { { 16, 0 }, { 0, 30 } } ;
static TBL_POINT ring_col0[2] = { { 16, 20 }, { 0, 30 } } ;
static TBL_POINT ring_s1[2] = { { 32, 0 }, { 8, 30 } } ;
static TBL_POINT ring_col1[2] = { { 16, 15 }, { 0, 30 } } ;

static TBL_POINT *ring_tbl[4] = { ring_s0, ring_col0, ring_s1, ring_col1 } ;
static Sint8 ring_cnt[4] = { 2, 2, 2, 2 } ;

/* a counter's catch and a hit's mark: each picture's size and brightness */
static TBL_POINT atemi_s0[3] = { { 8, 0 }, { 16, 4 }, { 20, 10 } } ;
static TBL_POINT atemi_col0[2] = { { 16, 4 }, { 0, 10 } } ;
static TBL_POINT atemi_s1[4] = { { 16, 0 }, { 32, 2 }, { 38, 5 }, { 48, 10 } } ;
static TBL_POINT atemi_col1[5] = { { 16, 2 }, { 12, 3 }, { 8, 5 }, { 3, 7 }, { 0, 10 } } ;

static TBL_POINT *atemi_tbl[6] = { atemi_s0, atemi_col0, atemi_s1, atemi_col1, atemi_s1, atemi_col1 } ;
static Sint8 atemi_cnt[6] = { 3, 2, 4, 5, 4, 5 } ;


/****************************************************************/
/*			A throw's escape's flash, x and y from the fighter	*/
/****************************************************************/
void ef_nagenuke_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	ef_nagenuke_public( w, x, y, 0 ) ;
	ef_nagenuke_public( w, x, y, 1 ) ;
}

/*==============================================================*/
/*			Its burst (kind 0) or its turning ring (kind 1)		*/
/*==============================================================*/
static void ef_nagenuke_public( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_nagenuke_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->draw_type = OBJ_SCALE ;
	/* an effect's bytes, in all of these: type its number in its set, type0 its first model, dir its row of the tables of points; id a toggle of its own */
	ew->type = kind ;
	ew->timer1 = ew->timer0 = 0 ;
	if( kind ){
		ew->dir = 2 ;
		ew->timer1 = 16 ;
		ew->disp_ang = 0 ;
		ew->type0 = 135 ;
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.a = 1.0f ;
	} else {
		ew->dir = 0 ;
		ew->timer1 = 16 ;
		ew->type0 = 136 ;
	}
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	ew->obj_prio = kind == 0 ? 0 : 1 ;
	ew->xyz.x.w.h = w->xyz.x.w.h + ( w->chr_dir == 0 ? x : -x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + y ;
	ew->scale.x = 2.0f ;
	ew->scale.y = 2.0f ;
	ew->scale.z = 2.0f ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_ang = 0 ;
	ew->draw_type |= OBJ_TRNSL_MODE ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Its size, and the ring's brightness and turn, by		*/
/*			frame, then freed									*/
/*==============================================================*/
static void ef_nagenuke_move( PLAYER_WORK *ew )
{
	TBL_POINT **tbl ;
	Sint8 *cnt ;

	if( ew->timer0 >= ew->timer1 ){
		ew->in_screen = 0 ;
		Push_work( ew ) ;
		return ;
	}
	ew->in_screen = 1 ;
	tbl = &esc_tbl[ew->dir] ;
	cnt = &esc_cnt[ew->dir] ;
	ew->scale.x = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
	ew->scale.y = motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f ;
	if( ew->type ){
		ew->col.r = ew->col.g = ew->col.a = motion_float_liner( tbl[2], ew->timer0, cnt[2] ) / 16.0f ;
		ew->disp_ang = ( Sint32 )( motion_float_liner( tbl[3], ew->timer0, cnt[3] ) / 16.0f * 268435456.0f / 360.0f + 0.5f ) & 0xffff ;
	}
	ew->timer0 ++ ;
}

/****************************************************************/
/*			The parry's flash, at the fighter's chest			*/
/****************************************************************/
void ef_blocking_set( PLAYER_WORK *w )
{
	/* where the parry's flash stands from each fighter: in the air */
	static const EF_POS parry_air_pos[PL_MAX] = {
		{ -43, 74 }, { -43, 74 }, { -27, 97 }, { -38, 75 }, { -61, 103 }, { -27, 89 },
		{ -21, 92 }, { -50, 76 }, { 1, 97 }, { -51, 95 }, { -16, 90 }, { -27, 74 },
		{ -11, 77 }, { -43, 74 }, { -43, 62 }, { -43, 74 }, { -30, 93 }, { -31, 88 },
		{ -33, 62 }, { -20, 86 }, { -50, 50 }, { -18, 90 }, { -22, 92 }, { -17, 92 },
		{ -52, 105 }, { -31, 105 }, { -17, 88 }, { -32, 66 }, { -18, 88 }, { -30, 52 },
		{ -8, 80 }, { -31, 88 }, { -24, 100 }, { -31, 84 }, { -45, 105 }, { -12, 89 },
		{ -37, 85 }, { -34, 96 }, { -23, 67 }, { -57, 107 }, { -42, 89 }, { -38, 94 },
		{ -30, 67 }, { -32, 95 }, { -38, 89 }, { -43, 74 }, { -26, 98 }, { -30, 93 },
	} ;
	/* the parry's, standing */
	static const EF_POS parry_stand_pos[PL_MAX] = {
		{ -34, 59 }, { -34, 59 }, { -29, 74 }, { -41, 62 }, { -44, 88 }, { -50, 72 },
		{ -28, 77 }, { -33, 73 }, { -13, 83 }, { -48, 77 }, { -56, 51 }, { -18, 56 },
		{ -23, 75 }, { -41, 58 }, { -12, 61 }, { -41, 58 }, { -51, 78 }, { -28, 65 },
		{ -40, 48 }, { -43, 77 }, { -38, 74 }, { -22, 60 }, { -32, 75 }, { -43, 87 },
		{ -45, 72 }, { -31, 81 }, { -9, 81 }, { -36, 72 }, { -35, 64 }, { -28, 73 },
		{ -39, 71 }, { -63, 62 }, { -40, 70 }, { -25, 70 }, { -59, 83 }, { -43, 96 },
		{ -30, 71 }, { -14, 70 }, { -38, 51 }, { -66, 87 }, { -25, 88 }, { -38, 77 },
		{ -25, 61 }, { -24, 67 }, { -42, 57 }, { -41, 58 }, { -35, 81 }, { -42, 67 },
	} ;
	/* and crouching */
	static const EF_POS parry_crouch_pos[PL_MAX] = {
		{ -28, 31 }, { -28, 31 }, { -24, 37 }, { -33, 35 }, { -46, 63 }, { -37, 43 },
		{ -56, 51 }, { -50, 32 }, { -13, 49 }, { -27, 44 }, { -40, 32 }, { -18, 35 },
		{ -25, 43 }, { -28, 31 }, { -48, 37 }, { -28, 31 }, { -44, 31 }, { -23, 18 },
		{ -44, 28 }, { -21, 49 }, { -33, 24 }, { -22, 26 }, { -27, 50 }, { -47, 48 },
		{ -56, 48 }, { -19, 42 }, { -9, 47 }, { -34, 34 }, { -26, 36 }, { -53, 52 },
		{ -27, 27 }, { -23, 18 }, { -27, 43 }, { -25, 47 }, { -31, 56 }, { -48, 21 },
		{ -28, 42 }, { -30, 58 }, { -23, 18 }, { -57, 50 }, { -36, 36 }, { -30, 47 },
		{ -40, 31 }, { -32, 56 }, { -38, 31 }, { -28, 31 }, { -19, 42 }, { -54, 65 },
	} ;
	PLAYER_WORK *ew ;
	Sint8 i ;
	Sint16 x, y ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_blocking_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->draw_type = OBJ_SCALE ;
		ew->type = i ;
		ew->timer0 = 0 ;
		ew->timer1 = 22 ;
		ew->disp_ang = 0 ;
		if( i ) ew->obj_prio = 0 ;
		else ew->obj_prio = 1 ;
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 1.0f ;
		switch( i ){
		case 0 :
			ew->obj_prio = 0 ;
			ew->type0 = 125 ;
			ew->dir = i * 2 ;
			break ;
		case 1 :
			ew->obj_prio = 1 ;
			ew->type0 = 126 ;
			ew->dir = i * 2 ;
			break ;
		case 2 :
			ew->obj_prio = 1 ;
			ew->type0 = 138 ;
			ew->dir = 5 ;
			break ;
		}
		ew->obj_no = ew->type0 ;
		ew->obj = effect_head->obj[ew->type0] ;
		if( w->jump_flag ){
			x = parry_air_pos[w->pl_type].x ;
			y = parry_air_pos[w->pl_type].y ;
		} else if( w->pl_stand_flag ){
			x = parry_crouch_pos[w->pl_type].x ;
			y = parry_crouch_pos[w->pl_type].y ;
		} else {
			x = parry_stand_pos[w->pl_type].x ;
			y = parry_stand_pos[w->pl_type].y ;
		}
		if( w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - x ;
		else ew->xyz.x.w.h = w->xyz.x.w.h + x ;
		ew->xyz.y.w.h = w->xyz.y.w.h + y ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->chr_dir = w->chr_dir ;
		ew->draw_type |= OBJ_TRNSL_MODE ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
	}
}

/*==============================================================*/
/*			Its size, the ring's turn, and its brightness, by	*/
/*			frame, then freed									*/
/*==============================================================*/
static void ef_blocking_move( PLAYER_WORK *ew )
{
	TBL_POINT **tbl ;
	Sint8 *cnt ;

	if( ew->timer0 >= 22 ){
		ew->in_screen = 0 ;
		Push_work( ew ) ;
		return ;
	}
	ew->in_screen = 1 ;
	tbl = &parry_tbl[ew->dir] ;
	cnt = &parry_cnt[ew->dir] ;
	ew->scale.x = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
	ew->scale.y = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
	if( ew->type == 1 ){
		ew->disp_ang = ( Sint32 )( motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f * 268435456.0f / 360.0f + 0.5f ) & 0xffff ;
		ew->col.r = ew->col.g = ew->col.b = motion_float_liner( tbl[2], ew->timer0, cnt[2] ) / 16.0f ;
	} else {
		ew->col.r = ew->col.g = ew->col.b = motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f ;
	}
	ew->timer0 ++ ;
}

/****************************************************************/
/*			The flash as a fighter spends its gauge on a mode	*/
/*			(pl_mv11), x and y from it							*/
/****************************************************************/
void ef_power_max_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	static struct {
		Uint8	no ;		/* its picture of the scene's models */
		Sint8	tbl ;		/* its first table */
		Sint8	prio ;
	} gauge_ef_data[3] = { { 128, 0, 0 }, { 128, 0, 1 }, { 129, 3, 2 } } ;
	PLAYER_WORK *ew ;
	Sint8 i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_power_max_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->draw_type = 0 ;
		ew->type = i ;
		ew->timer0 = 0 ;
		ew->type0 = gauge_ef_data[i].no ;
		ew->dir = gauge_ef_data[i].tbl ;
		ew->obj_prio = gauge_ef_data[i].prio ;
		ew->timer1 = 11 ;
		ew->disp_ang = 0 ;
		ew->obj_no = ew->type0 ;
		ew->obj = effect_head->obj[ew->type0] ;
		switch( i ){
		case 1 :
			ew->disp_ang = 0x4000 ;
			break ;
		case 2 :
			ew->col.a = 1.0f ;
			ew->draw_type |= OBJ_TRNSL ;
			break ;
		}
		ew->xyz.x.w.h = w->xyz.x.w.h + ( w->chr_dir == 0 ? x : -x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + y ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->chr_dir = w->chr_dir ;
		ew->draw_type |= OBJ_TRNSL_MODE ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
	}
}

/*==============================================================*/
/*			Its size, and the rings' turn or the burst's fade,	*/
/*			by frame, then freed								*/
/*==============================================================*/
static void ef_power_max_move( PLAYER_WORK *ew )
{
	TBL_POINT **tbl ;
	Sint8 *cnt ;

	if( ew->timer0 >= ew->timer1 ){
		ew->in_screen = 0 ;
		Push_work( ew ) ;
		return ;
	}
	ew->in_screen = 1 ;
	tbl = &gauge_tbl[ew->dir] ;
	cnt = &gauge_cnt[ew->dir] ;
	ew->scale.x = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
	ew->scale.y = motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f ;
	if( ew->type == 2 ){
		ew->col.a = motion_float_liner( tbl[2], ew->timer0, cnt[2] ) / 16.0f ;
	} else {
		ew->disp_ang = ( Sint32 )( motion_float_liner( tbl[2], ew->timer0, cnt[2] ) / 16.0f * 268435456.0f / 360.0f + 0.5f ) & 0xffff ;
	}
	ew->timer0 ++ ;
}

/****************************************************************/
/*			Two blinking rings, x and y from the fighter (not	*/
/*			used)												*/
/****************************************************************/
void ef_ring_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;
	Sint8 i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ring_ef_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->draw_type = OBJ_SCALE ;
		ew->type = i ;
		ew->id = i ;
		ew->timer0 = 0 ;
		ew->timer1 = 31 ;
		ew->disp_ang = 0 ;
		ew->dir = i * 2 ;
		ew->obj_prio = 0 ;
		ew->type0 = i + 132 ;
		ew->obj_no = ew->type0 ;
		ew->obj = effect_head->obj[ew->type0] ;
		ew->xyz.x.w.h = w->xyz.x.w.h + ( w->chr_dir == 0 ? x : -x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + y ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->chr_dir = w->chr_dir ;
		ew->disp_ang = 0 ;
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 1.0f ;
		ew->draw_type |= OBJ_TRNSL_MODE ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
	}
}

/*==============================================================*/
/*			Shown every other frame, its size and brightness by	*/
/*			frame, then freed									*/
/*==============================================================*/
static void ring_ef_main( PLAYER_WORK *ew )
{
	TBL_POINT **tbl ;
	Sint8 *cnt ;

	if( ew->id ){
		if( ew->timer0 >= ew->timer1 ){
			ew->in_screen = 0 ;
			Push_work( ew ) ;
			return ;
		}
		ew->in_screen = 1 ;
		tbl = &ring_tbl[ew->dir] ;
		cnt = &ring_cnt[ew->dir] ;
		ew->scale.x = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
		ew->scale.y = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
		ew->col.r = ew->col.g = ew->col.b = motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f ;
		ew->timer0 ++ ;
	} else ew->in_screen = 0 ;
	ew->id ^= 1 ;
}

/****************************************************************/
/*			The gauge's charge: its glow, and a bar as high as	*/
/*			the gauge, at the fighter							*/
/****************************************************************/
void ef_tame_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	Sint8 i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_tame_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->draw_type = OBJ_SCALE ;
		ew->type = i ;
		ew->id = i ;
		ew->timer0 = 0 ;
		ew->timer1 = 8 ;
		ew->scale.x = 6.0f ;
		ew->scale.y = 6.0f ;
		ew->scale.z = 6.0f ;
		if( i ){
			ew->obj_prio = w->obj_prio ;
			ew->prio_level = 1 ;
			ew->type0 = 186 ;
		} else {
			ew->obj_prio = w->obj_prio ;
			ew->prio_level = -1 ;
			ew->type0 = 178 ;
		}
		ew->obj_no = ew->type0 ;
		ew->obj = effect_head->obj[ew->type0] ;
		ef_tame_pos_set( ew ) ;
		ew->chr_dir = 0 ;
		ew->disp_ang = 0 ;
		ew->col.a = 1.0f ;
		ew->draw_type |= OBJ_TRNSL_MODE ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
	}
}

/*==============================================================*/
/*			Its pictures in turn, in front of the fighter or		*/
/*			behind it, while it charges; then the charge's sound	*/
/*==============================================================*/
static void ef_tame_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		if( w->pl_type != ew->pl_type ) goto stop ;
		if( ew->id ){
			ew->obj_prio = w->obj_prio ;
			ew->prio_level = 1 ;
		} else {
			ew->obj_prio = w->obj_prio ;
			ew->prio_level = -1 ;
		}
		ew->timer0 ++ ;
		if( ew->timer0 >= ew->timer1 ) ew->timer0 = 0 ;
		ef_tame_pos_set( ew ) ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
		if( snap_charging( w ) ){	/* a snapback's: whole from the start, the gauge left alone */
			if( !ew->id ) ew->scale.y = 4.0f ;
			ew->obj_no = ew->type0 + ew->timer0 ;
			ew->obj = effect_head->obj[ew->type0 + ew->timer0] ;
			break ;
		}
#endif
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 11 ){
			if( !ew->id ){
				if( w->sp_gauge >= 80 ) ew->scale.y = 4.0f ;
				else if( w->sp_gauge >= 40 ) ew->scale.y = 2.0f ;
				else if( w->sp_gauge >= 20 ) ew->scale.y = 1.0f ;
				else if( w->sp_gauge >= 10 ) ew->scale.y = 0.5f ;
				else ew->scale.y = 0.0f ;
			}
			ew->obj_no = ew->type0 + ew->timer0 ;
			ew->obj = effect_head->obj[ew->type0 + ew->timer0] ;
			break ;
		}
stop :
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		break ;
	case 2 :
		CpSnd_cm_vo_Req( w, 67 ) ;
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			At the fighter, by its own place for each fighter	*/
/*==============================================================*/
static void ef_tame_pos_set( PLAYER_WORK *ew )
{
	/* where the charge stands from each fighter */
	static const EF_POS pl_tame_pos_tbl[PL_MAX] = {
		{ 9, 0 }, { 9, 0 }, { 0, 0 }, { 11, 0 }, { -24, -4 }, { 32, 0 },
		{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
		{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 12, -1 }, { -11, 0 },
		{ 8, -1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
		{ -8, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { -16, 0 },
		{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
		{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
		{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h + pl_tame_pos_tbl[w->pl_type].x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - pl_tame_pos_tbl[w->pl_type].x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + pl_tame_pos_tbl[ew->pl_type].y ;
}

/****************************************************************/
/*			A hit's mark where it met (hit_mark_x, hit_mark_y)			*/
/****************************************************************/
void ef_gcancel_set( PLAYER_WORK *w )
{
	Sint16 x, y ;

	x = w->hit_mark_x ;
	y = w->hit_mark_y ;
	ef_pgcancel2_set( w, x, y ) ;
}

/****************************************************************/
/*			The flash as a counter catches an attack, x and y	*/
/*			from the fighter, with its sound					*/
/****************************************************************/
void ef_pgcancel_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;
	Sint8 i ;

	pl_gd_cancel_sd( w ) ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		ew->jmp_addr = ef_gcancel_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->draw_type = OBJ_SCALE ;
		ew->type = i ;
		ew->id = i ;
		ew->timer0 = 0 ;
		ew->dir = i * 2 ;
		ew->obj_prio = 0 ;
		if( i ){
			ew->timer1 = 11 ;
			ew->type0 = 213 ;
		} else {
			ew->timer1 = 11 ;
			ew->type0 = 138 ;
		}
		ew->obj_no = ew->type0 ;
		ew->obj = effect_head->obj[ew->type0] ;
		ew->xyz.x.w.h = w->xyz.x.w.h + ( w->chr_dir == 0 ? x : -x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + y ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->chr_dir = w->chr_dir ;
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 1.0f ;
		ew->draw_type |= OBJ_TRNSL_MODE ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		if( i == 2 ) ew->disp_ang = 0x2000 ;
		else ew->disp_ang = 0 ;
	}
}

/*==============================================================*/
/*			The same at x and y on the stage, with its sound		*/
/*==============================================================*/
static void ef_pgcancel2_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;
	Sint8 i ;

	pl_gd_cancel_sd( w ) ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_gcancel_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->draw_type = OBJ_SCALE ;
		ew->type = i ;
		ew->id = i ;
		ew->timer0 = 0 ;
		ew->dir = i * 2 ;
		ew->obj_prio = 0 ;
		if( i ){
			ew->timer1 = 11 ;
			ew->type0 = 213 ;
		} else {
			ew->timer1 = 11 ;
			ew->type0 = 138 ;
		}
		ew->obj_no = ew->type0 ;
		ew->obj = effect_head->obj[ew->type0] ;
		ew->xyz.x.w.h = x ;
		ew->xyz.y.w.h = y ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->chr_dir = w->chr_dir ;
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 1.0f ;
		ew->draw_type |= OBJ_TRNSL_MODE ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		if( i == 2 ) ew->disp_ang = 0x2000 ;
		else ew->disp_ang = 0 ;
	}
}

/*==============================================================*/
/*			Its size and brightness by frame, then freed		*/
/*==============================================================*/
static void ef_gcancel_move( PLAYER_WORK *ew )
{
	TBL_POINT **tbl ;
	Sint8 *cnt ;

	if( ew->timer0 >= ew->timer1 ){
		ew->in_screen = 0 ;
		Push_work( ew ) ;
		return ;
	}
	ew->in_screen = 1 ;
	tbl = &atemi_tbl[ew->dir] ;
	cnt = &atemi_cnt[ew->dir] ;
	ew->scale.x = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
	ew->scale.y = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
	ew->col.r = ew->col.g = ew->col.b = motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f ;
	ew->timer0 ++ ;
}

/****************************************************************/
/*			A hop's effect: a ring on the floor, and puffs of	*/
/*			dust for a while									*/
/****************************************************************/
void ef_jmp_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_smoke_dash_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->draw_type = OBJ_SCALE ;
	ew->type = 0 ;
	ew->type0 = 205 ;
	ew->id = 0 ;
	ew->timer0 = 0 ;
	ew->timer1 = 8 ;
	ew->dir = w->chr_dir ;
	ew->disp_ang = 0 ;
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	ew->obj_prio = 3 ;
	ew->prio_level = -1 ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->land_pos - 2 ;
	ew->scale.x = 4.0f ;
	ew->scale.y = 4.0f ;
	ew->scale.z = 4.0f ;
	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->jmp_addr = ef_jmp_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->draw_type = OBJ_SCALE ;
	ew->type = 0 ;
	ew->id = 0 ;
	ew->timer0 = 10 ;
	ew->timer1 = ew->timer0 + 16 ;
	ew->dir = w->chr_dir ;
	ew->disp_ang = 0 ;
}

/*==============================================================*/
/*			A puff of the hop's dust, drifting back from the		*/
/*			fighter												*/
/*==============================================================*/
static void ef_jmp_set2( PLAYER_WORK *dw )
{
	PLAYER_WORK *ew, *w ;

	if( ( ew = Pull_work( dw, 3, 2 ) ) == NULL ) return ;
	ew->jmp_addr = ef_jmp_move2 ;
	ew->master_add = dw ;
	ew->ef_w = dw->master_add ;
	ew->pl_type = dw->pl_type ;
	ew->pl_no = dw->pl_no ;
	ew->draw_type = OBJ_SCALE ;
	ew->type = 0 ;
	ew->id = 0 ;
	ew->timer0 = 0 ;
	ew->timer1 = 16 ;
	ew->disp_ang = 0 ;
	ew->obj_prio = 3 ;
	ew->prio_level = -1 ;
	ew->type0 = 32 ;
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	w = dw->master_add ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->spd.x = 0.0625f ;
	if( w->chr_dir ) ew->spd.x = -ew->spd.x ;
	ew->spd.y = 1.0f ;
	ew->pos.x = ew->xyz.x.w.h ;
	ew->pos.y = ew->xyz.y.w.h ;
	ew->scale.x = 2.0f ;
	ew->scale.y = 2.0f ;
	ew->scale.z = 1.0f ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_ang = 0 ;
	ew->col.a = 1.0f ;
	ew->draw_type |= OBJ_TRNSL_MODE ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			A puff every third frame for a while, then freed		*/
/*==============================================================*/
static void ef_jmp_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->timer0 -- ;
		ew->timer1 -- ;
		if( ew->timer0 > 0 ){
			if( ew->timer0 % 3 == 0 ) ef_jmp_set2( ew ) ;
			break ;
		}
		ew->routine_0 ++ ;
		break ;
	case 1 :
		ew->timer1 -- ;
		if( ew->timer1 > 0 ) break ;
		ew->routine_0 ++ ;
		break ;
	case 2 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its pictures in turn as it drifts, then freed		*/
/*==============================================================*/
static void ef_jmp_move2( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		ew->timer0 ++ ;
		if( ew->timer0 >= ew->timer1 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->xyz.x.w.h = ew->pos.x ;
			ew->xyz.y.w.h = ew->pos.y ;
			ew->obj_no = ew->type0 + ew->timer0 ;
			ew->obj = effect_head->obj[ew->type0 + ew->timer0] ;
		}
		break ;
	case 2 :
		Push_work( ew ) ;
		break ;
	}
}

/****************************************************************/
/*			An effect on the floor, turned to the way given		*/
/****************************************************************/
void ef_smoke_dash_set( PLAYER_WORK *w, Uint8 dir )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->jmp_addr = ef_smoke_dash_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_no ;
	ew->draw_type = OBJ_POS | OBJ_SCALE ;
	if( dir == 0 ){
		ew->draw_type |= OBJ_ROT_Y ;
		ew->rot.y = 180.0f ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->timer0 = 0 ;
	ew->timer1 = 8 ;
	ew->scale.x = 4.0f ;
	ew->scale.y = 4.0f ;
	ew->scale.z = 4.0f ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->land_pos ;
	ew->type0 = 80 ;
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	ew->disp_ang = 0 ;
}

/*==============================================================*/
/*			Its pictures in turn, then freed						*/
/*==============================================================*/
static void ef_smoke_dash_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		ew->timer0 ++ ;
		if( ew->timer0 >= ew->timer1 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->obj_no = ew->type0 + ew->timer0 ;
			ew->obj = effect_head->obj[ew->type0 + ew->timer0] ;
		}
		break ;
	case 2 :
		Push_work( ew ) ;
		break ;
	}
}

/****************************************************************/
/*			An effect on the floor that follows the fighter for	*/
/*			a time												*/
/****************************************************************/
void ef_smoke_attack_set( PLAYER_WORK *w, Sint16 time )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->jmp_addr = ef_smoke_at_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_no ;
	ew->draw_type = OBJ_POS | OBJ_SCALE ;
	ew->chr_dir = w->chr_dir ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->timer0 = 0 ;
	ew->timer1 = time ;
	ew->scale.x = 4.0f ;
	ew->scale.y = 4.0f ;
	ew->scale.z = 4.0f ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->land_pos ;
	ew->type0 = 80 ;
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	ew->disp_ang = 0 ;
}

/*==============================================================*/
/*			At the fighter's feet, its 8 pictures over and over	*/
/*			till its time is up, then to the last				*/
/*==============================================================*/
static void ef_smoke_at_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		if( ew->pl_type != w->pl_type ){
			ew->routine_0 = 3 ;
			ew->in_screen = 0 ;
			break ;
		}
		ew->chr_dir = w->chr_dir ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->timer0 ++ ;
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ) ew->routine_0 ++ ;
		if( ew->timer0 >= 8 ) ew->timer0 = 0 ;
		ew->obj_no = ew->type0 + ew->timer0 ;
		ew->obj = effect_head->obj[ew->type0 + ew->timer0] ;
		break ;
	case 2 :
		if( ew->pl_type != w->pl_type ){
			ew->routine_0 = 3 ;
			ew->in_screen = 0 ;
			break ;
		}
		ew->chr_dir = w->chr_dir ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->timer0 ++ ;
		if( ew->timer0 >= 8 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		ew->obj_no = ew->type0 + ew->timer0 ;
		ew->obj = effect_head->obj[ew->type0 + ew->timer0] ;
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/****************************************************************/
/*			The same, turned by the fighter's facing (not used)	*/
/****************************************************************/
void ef_follow_dir_set( PLAYER_WORK *w, Sint16 time )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->jmp_addr = follow_dir_main ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_no ;
	ew->draw_type = OBJ_POS | OBJ_SCALE ;
	if( w->chr_dir == 0 ){
		ew->draw_type |= OBJ_ROT_Y ;
		ew->rot.y = 180.0f ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->timer0 = 0 ;
	ew->timer1 = time ;
	ew->scale.x = 4.0f ;
	ew->scale.y = 4.0f ;
	ew->scale.z = 4.0f ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->land_pos ;
	ew->type0 = 80 ;
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	ew->disp_ang = 0 ;
}

/*==============================================================*/
/*			As ef_smoke_at_move										*/
/*==============================================================*/
static void follow_dir_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		if( ew->pl_type != w->pl_type ){
			ew->routine_0 = 3 ;
			ew->in_screen = 0 ;
			break ;
		}
		ew->chr_dir = w->chr_dir ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->timer0 ++ ;
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ) ew->routine_0 ++ ;
		if( ew->timer0 >= 8 ) ew->timer0 = 0 ;
		ew->obj_no = ew->type0 + ew->timer0 ;
		ew->obj = effect_head->obj[ew->type0 + ew->timer0] ;
		break ;
	case 2 :
		if( ew->pl_type != w->pl_type ){
			ew->routine_0 = 3 ;
			ew->in_screen = 0 ;
			break ;
		}
		ew->chr_dir = w->chr_dir ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->timer0 ++ ;
		if( ew->timer0 >= 8 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		ew->obj_no = ew->type0 + ew->timer0 ;
		ew->obj = effect_head->obj[ew->type0 + ew->timer0] ;
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/****************************************************************/
/*			A puff of dust at the feet of a fighter pushed back	*/
/*			by a hit, at one of eight places					*/
/****************************************************************/
void ef_back_dust_set( PLAYER_WORK *w )
{
	/* the dust's places for a hit's push back */
	static const EF_DUST_POS back_dust_pos[8] = {
		{ -10, 8, 1.0f },
		{ 32, -5, 1.2f },
		{ -24, 8, 1.2f },
		{ 6, -2, 1.0f },
		{ -40, -3, 1.2f },
		{ -19, 2, 1.0f },
		{ 18, 8, 1.2f },
		{ 24, 4, 1.2f },
	} ;
	PLAYER_WORK *ew ;
	int no ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->jmp_addr = ef_smoke_dash_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_no ;
	ew->draw_type = OBJ_POS | OBJ_SCALE ;
	ew->chr_dir = w->chr_dir ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->timer0 = 0 ;
	ew->timer1 = 16 ;
	ew->scale.x = 3.0f ;
	ew->scale.y = 3.0f ;
	ew->scale.z = 3.0f ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->land_pos ;
	no = Rnd() & 7 ;
	ew->xyz.x.w.h += back_dust_pos[no].x ;
	ew->xyz.y.w.h += back_dust_pos[no].y ;
	ew->type0 = 32 ;
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	ew->disp_ang = 0 ;
}

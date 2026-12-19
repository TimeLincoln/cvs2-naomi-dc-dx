/* Stage 3's models: the ones that turn with the stage (SCR_WORK's ang_timer0), the lights that glow as
   it turns past them, the ones that run through their models faster as the stage speeds up, and
   one that flashes while a fighter's team is shown. */
#include "system.h"
#include "work.h"
#include "stg_ef.h"
#include "scr.h"

static void st03_00_move( PLAYER_WORK *ew ) ;
static void st03_01_move( PLAYER_WORK *ew ) ;
static void st03_02_move( PLAYER_WORK *ew ) ;
static void st03_03_move( PLAYER_WORK *ew ) ;
static void st03_04_move( PLAYER_WORK *ew ) ;
static void st03_05_move( PLAYER_WORK *ew ) ;
static void st03_06_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 3 model's frame, by its kind				*/
/****************************************************************/
void st03_wk_move( PLAYER_WORK *ew )
{
	static void ( *st03_wk_jmp_tbl[7] )( PLAYER_WORK *ew ) = {
		st03_00_move, st03_01_move, st03_02_move, st03_03_move, st03_04_move, st03_05_move, st03_06_move,
	} ;

	ew->in_screen = 1 ;
	/* a stage effect's bytes: type its routine (st03_wk_jmp_tbl), id its first model; dir and type0 its routine's own */
	st03_wk_jmp_tbl[ew->type]( ew ) ;
}

/* kind 2's light, by dir % 4: the angles of the stage's turn, in degrees from where it starts to
   brighten, at which it is lit, holds, starts to fade and is out */
static Sint16 stg3_time[4][4] = {
	{ -37, 9, 24, 80, },
	{ -127, -81, -66, -10, },
	{ -217, -171, -156, -100, },
	{ -307, -261, -246, -190, },
} ;

/* and its colour when lit, by dir / 4: r, g and b in a row of three */
static Float stg3_col[9] = {
	0.5f, 0.5f, 0.4f,
	0.6f, 0.6f, 0.5f,
	0.7f, 0.7f, 0.5f,
} ;

/* kind 5's models, there and back */
static Sint8 stg3_no5[10] = { 0, 1, 2, 3, 4, 5, 4, 3, 2, 1, } ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st03_00_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: turned on x with the stage					*/
/*==============================================================*/
static void st03_01_move( PLAYER_WORK *ew )
{
	ew->rot.x = ew->acc.x + scroll_work.ang_timer0 * 0.1f ;
}

/*==============================================================*/
/*			Kind 2: turned on x with the stage, and lit as the	*/
/*			stage's turn passes it								*/
/*==============================================================*/
static void st03_02_move( PLAYER_WORK *ew )
{
	Sint16 *t ;
	Float *c ;
	Float r, g, b ;
	Sint16 now ;

	ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_FADE ;
	ew->scroll_u = scroll_work.ang_timer0 * 0.1f ;
	ew->rot.x = ew->acc.x + ew->scroll_u ;
	t = stg3_time[ew->dir % 4] ;
	now = ( ( Sint16 )ew->scroll_u - t[0] + 360 ) % 360 ;
	c = &stg3_col[ew->dir / 4 * 3] ;
	r = *c ++ ;
	g = *c ++ ;
	b = *c ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	if( now > 0 && now <= t[1] - t[0] ){
		ew->col.r = 1.0f - ( 1.0f - r ) * nlSin( DEG_ANG( ( Float )now / ( t[1] - t[0] ) * 90.0f ) ) ;
		ew->col.g = 1.0f - ( 1.0f - g ) * nlSin( DEG_ANG( ( Float )now / ( t[1] - t[0] ) * 90.0f ) ) ;
		ew->col.b = 1.0f - ( 1.0f - b ) * nlSin( DEG_ANG( ( Float )now / ( t[1] - t[0] ) * 90.0f ) ) ;
	}
	if( now > t[1] - t[0] && now <= t[2] - t[0] ){
		ew->col.r = r ;
		ew->col.g = g ;
		ew->col.b = b ;
	}
	if( now > t[2] - t[0] && now <= t[3] - t[0] ){
		ew->col.r = r + ( 1.0f - r ) * nlSin( DEG_ANG( ( Float )( now - ( t[2] - t[0] ) ) / ( t[3] - t[2] ) * 90.0f ) ) ;
		ew->col.g = g + ( 1.0f - g ) * nlSin( DEG_ANG( ( Float )( now - ( t[2] - t[0] ) ) / ( t[3] - t[2] ) * 90.0f ) ) ;
		ew->col.b = b + ( 1.0f - b ) * nlSin( DEG_ANG( ( Float )( now - ( t[2] - t[0] ) ) / ( t[3] - t[2] ) * 90.0f ) ) ;
	}
}

/*==============================================================*/
/*			Kind 3: turned on y against the stage				*/
/*==============================================================*/
static void st03_03_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_POS | OBJ_ROT_Y | OBJ_ROT_Z ;
	ew->rot.y = -( scroll_work.ang_timer0 * ( 1.0f / 60.0f ) ) ;
}

/*==============================================================*/
/*			Kind 4: through its dir models, the faster as		*/
/*			the stage speeds up									*/
/*==============================================================*/
static void st03_04_move( PLAYER_WORK *ew )
{
	int wait ;

	wait = 14 - scroll_work.timer1 ;	/* the frames each model shows, fewer as the stage turns faster */
	if( ++ ew->timer0 >= wait ){
		ew->timer0 = 0 ;
		if( ++ ew->timer1 >= ew->dir ) ew->timer1 = 0 ;
		ew->obj_no = ew->id + ew->timer1 ;
		ew->obj = stage_head->obj[ew->id + ew->timer1] ;
	}
}

/*==============================================================*/
/*			Kind 5: through its models and back, the same		*/
/*==============================================================*/
static void st03_05_move( PLAYER_WORK *ew )
{
	int wait ;

	wait = 14 - scroll_work.timer1 ;
	if( ++ ew->timer0 >= wait ){
		ew->timer0 = 0 ;
		if( ++ ew->timer1 >= 6 ) ew->timer1 = 0 ;
		ew->obj_no = ew->id + stg3_no5[ew->timer1] ;
		ew->obj = stage_head->obj[ew->id + stg3_no5[ew->timer1]] ;
	}
}

/*==============================================================*/
/*			Kind 6: kind 4's, slid with the screen, hidden		*/
/*			while the fighters' teams are shown and lit			*/
/*			magenta while one is picked							*/
/*==============================================================*/
static void st03_06_move( PLAYER_WORK *ew )
{
	Sint32 lit ;
	int wait ;

	ew->xyz.x.w.h = ew->spd.x + ( ( Float )scroll_work.center_x.w.h - ( Float )scroll_work.limit_l ) / 20.0f ;
	ew->in_screen = 0 ;
	if( Sys->akebono_timer ) return ;
	lit = 0 ;
	if( Sys->akebono_type ){
		if( player_work[0].pl_special_req ){
			if( player_work[0].snk_groove ) return ;
			lit = 1 ;
		}
		if( player_work[1].pl_special_req ){
			if( player_work[1].snk_groove ) return ;
			lit = 1 ;
		}
	}
	ew->in_screen = 1 ;
	ew->draw_type = OBJ_POS ;
	if( lit ){
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = 1.0f ;
		ew->col.g = 0.0f ;
		ew->col.b = 1.0f ;
		return ;
	}
	wait = 14 - scroll_work.timer1 ;
	if( ++ ew->timer0 >= wait ){
		ew->timer0 = 0 ;
		if( ++ ew->timer1 >= ew->dir ) ew->timer1 = 0 ;
		ew->obj_no = ew->id + ew->timer1 ;
		ew->obj = stage_head->obj[ew->id + ew->timer1] ;
	}
}

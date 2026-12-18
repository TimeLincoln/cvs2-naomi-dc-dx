/* Stage 1's models: the ones that turn with the stage (SCR_WORK's ang_timer0), a circle of them about
   the middle, and the ones that slide with the screen. */
#include "system.h"
#include "work.h"
#include "stg_ef.h"
#include "scr.h"

static void st01_00_move( PLAYER_WORK *ew ) ;
static void st01_01_move( PLAYER_WORK *ew ) ;
static void st01_02_move( PLAYER_WORK *ew ) ;
static void st01_03_move( PLAYER_WORK *ew ) ;
static void st01_04_move( PLAYER_WORK *ew ) ;
static void st01_05_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 1 model's frame, by its kind				*/
/****************************************************************/
void st01_wk_move( PLAYER_WORK *ew )
{
	static void ( *st01_wk_jmp_tbl[6] )( PLAYER_WORK *ew ) = {
		st01_00_move, st01_01_move, st01_02_move, st01_03_move, st01_04_move, st01_05_move,
	} ;

	ew->in_screen = 1 ;
	/* a stage effect's bytes: type its routine (st01_wk_jmp_tbl), id its first model; dir and type0 its routine's own */
	st01_wk_jmp_tbl[ew->type]( ew ) ;
}

/* kind 5's slide across the stage, by dir */
static Float stg1_slide[2] = { 3.4f, 6.9f } ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st01_00_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: turned with the stage						*/
/*==============================================================*/
static void st01_01_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_ROT_Y ;
	ew->rot.y = scroll_work.ang_timer0 ;
}

/*==============================================================*/
/*			Kind 2: a turn of its own, a tenth of a degree a	*/
/*			frame, its way by dir								*/
/*==============================================================*/
static void st01_02_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_POS | OBJ_ROT_Y ;
	if( ++ ew->timer0 >= 3600 ) ew->timer0 = 0 ;
	ew->rot.y = ew->timer0 * ew->dir * 0.1f ;
}

/*==============================================================*/
/*			Kind 3: carried round the middle with the stage,	*/
/*			through its models; rot.x keeps its distance and	*/
/*			rot.z its angle										*/
/*==============================================================*/
static void st01_03_move( PLAYER_WORK *ew )
{
	Float a ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_POS | OBJ_FACE_Y ;
		ew->rot.x = _builtin_sqrtf( ew->spd.x * ew->spd.x + ew->spd.z * ew->spd.z ) ;
		ew->rot.z = ANG_DEG( nlArcTan( -ew->spd.x / ew->spd.z ) ) ;
	}
	a = -scroll_work.ang_timer0 + ew->rot.z ;
	ew->pos.x = nlSin( DEG_ANG( a ) ) * ew->rot.x ;
	ew->pos.z = -( nlCos( DEG_ANG( a ) ) * ew->rot.x ) ;
	if( ++ ew->timer0 >= 48 ) ew->timer0 = 0 ;
	ew->obj_no = ew->id + ew->timer0 / 8 ;
	ew->obj = stage_head->obj[ew->id + ew->timer0 / 8] ;
}

/*==============================================================*/
/*			Kind 4: turned with the stage, through its models	*/
/*==============================================================*/
static void st01_04_move( PLAYER_WORK *ew )
{
	ew->draw_type = OBJ_POS | OBJ_ROT_Y ;
	ew->rot.y = scroll_work.ang_timer0 ;
	if( ++ ew->timer0 >= 48 ) ew->timer0 = 0 ;
	ew->obj_no = ew->id + ew->timer0 / 8 ;
	ew->obj = stage_head->obj[ew->id + ew->timer0 / 8] ;
}

/*==============================================================*/
/*			Kind 5: slid across with the screen					*/
/*==============================================================*/
static void st01_05_move( PLAYER_WORK *ew )
{
	Float d = stg1_slide[ew->dir] ;

	ew->pos.x = ew->spd.x + d * ( ( Float )scroll_work.center_x.w.h / scroll_work.limit_r ) ;
}

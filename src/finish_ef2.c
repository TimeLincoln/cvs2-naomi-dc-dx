/* The finishes of a round won with a super (Sys->akebono_type 2 and 3; akebono_pull makes them): for
   the first, a spinning mark that swells and two models that grow and fade; for the second, the
   screen's colour that flashes and fades. */
#include "work.h"
#include "finish.h"

/* a size in x and y */
typedef struct {
	float	x, y ;
} FINISH_EF2_SCALE ;

/* a colour in r, g and b */
typedef struct {
	float	r, g, b ;
} FINISH_EF2_COL ;

static void dm09_02_0000( PLAYER_WORK *ew ) ;
static void scale_z_move00( PLAYER_WORK *ew ) ;
static void dm09_02_0001( PLAYER_WORK *ew ) ;
static void scale_xy_move01( PLAYER_WORK *ew ) ;
static void dm09_02_0002( PLAYER_WORK *ew ) ;
static void scale_xy_move02( PLAYER_WORK *ew ) ;
static void dm09_02_0003( PLAYER_WORK *ew ) ;
static void alp_move03( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A work of the finishes, by its kind (id)		*/
/****************************************************************/
static void dm09_02_move( PLAYER_WORK *ew )
{
	static void ( *dm09_02_move_jp[] )( PLAYER_WORK *ew ) = {
		dm09_02_0000, dm09_02_0001, dm09_02_0002, dm09_02_0003,
	} ;

	/* id: its routine (dm09_02_move_jp); dir the step its times are read at */
	dm09_02_move_jp[ew->id]( ew ) ;
}

/* the mark: it spins and swells to each size by its time */
static void dm09_02_0000( PLAYER_WORK *ew )
{
	static FINISH_EF2_SCALE finish_ef2_0_scale[] = {
		{ 0.1f, 0.1f }, { 1.5f, 1.5f }, { 0.5f, 0.5f }, { 2.5f, 2.5f }, { 4.5f, 4.5f },
	} ;
	static Sint16 finish_ef2_0_time[] = { 0, 8, 20, 90, 120 } ;

	ew->timer1 ++ ;
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->routine_1 = ew->routine_2 = ew->routine_3 = 0 ;
		ew->dir = 0 ;
	case 1:
		scale_z_move00( ew ) ;
		if( ew->timer1 >= finish_ef2_0_time[ew->dir] ){
			ew->dir ++ ;
			if( ew->dir >= 5 ){
				ew->routine_0 ++ ;
				ew->in_screen = 0 ;
				break ;
			}
			ew->acc.x = ( finish_ef2_0_scale[ew->dir].x - ew->scale.x )
				/ ( finish_ef2_0_time[ew->dir] - ew->timer1 ) ;
			ew->acc.y = ( finish_ef2_0_scale[ew->dir].y - ew->scale.y )
				/ ( finish_ef2_0_time[ew->dir] - ew->timer1 ) ;
		}
		ew->scale.x = ew->scale.x + ew->acc.x ;
		ew->scale.y = ew->scale.y + ew->acc.y ;
		break ;
	case 2:
		Push_work( ew ) ;
		break ;
	}
}

/* its spin about z, to its 120th frame */
static void scale_z_move00( PLAYER_WORK *ew )
{
	switch( ew->routine_1 ){
	case 0:
		ew->routine_1 ++ ;
		ew->draw_type |= OBJ_ROT_Z ;
		ew->acc.z = 3.0f ;
	case 1:
		if( ew->timer1 > 120 ) ew->routine_1 ++ ;
		else ew->rot.z = ew->rot.z + ew->acc.z ;
		break ;
	case 2:
		break ;
	}
}

/* a model that grows wide, then fades */
static void dm09_02_0001( PLAYER_WORK *ew )
{
	ew->timer1 ++ ;
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1:
		scale_xy_move01( ew ) ;
		if( ew->timer1 >= 20 ){
			ew->routine_0 ++ ;
			ew->draw_type |= OBJ_TRNSL ;
			ew->col.a = 1.0f ;
			ew->acc.z = 1.0f / ( 48 - ew->timer1 ) ;
		}
		break ;
	case 2:
		scale_xy_move01( ew ) ;
		if( ew->timer1 >= 48 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->col.a = ew->col.a - ew->acc.z ;
		}
		break ;
	case 3:
		Push_work( ew ) ;
		break ;
	}
}

/* its growth, from its 10th frame to its 30th */
static void scale_xy_move01( PLAYER_WORK *ew )
{
	switch( ew->routine_1 ){
	case 0:
		if( ew->timer1 < 10 ) break ;
		ew->routine_1 ++ ;
		ew->acc.x = ( 150.0f - ew->scale.x ) / ( 30 - ew->timer1 ) ;
		ew->acc.y = ( 10.0f - ew->scale.y ) / ( 30 - ew->timer1 ) ;
	case 1:
		if( ew->timer1 > 30 ) ew->routine_1 ++ ;
		else {
			ew->scale.x = ew->scale.x + ew->acc.x ;
			ew->scale.y = ew->scale.y + ew->acc.y ;
		}
		break ;
	case 2:
		break ;
	}
}

/* a model that grows and turns, then fades */
static void dm09_02_0002( PLAYER_WORK *ew )
{
	ew->timer1 ++ ;
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
	case 1:
		scale_xy_move02( ew ) ;
		if( ew->timer1 >= 50 ){
			ew->routine_0 ++ ;
			ew->draw_type |= OBJ_TRNSL ;
			ew->col.a = 1.0f ;
			ew->acc.z = 1.0f / ( 70 - ew->timer1 ) ;
		}
		break ;
	case 2:
		scale_xy_move02( ew ) ;
		if( ew->timer1 >= 70 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->col.a = ew->col.a - ew->acc.z ;
		}
		break ;
	case 3:
		Push_work( ew ) ;
		break ;
	}
}

/* its growth in y and z and its turn, from its 40th frame to its 60th; the turns are set from
   the size in x and y, not added to */
static void scale_xy_move02( PLAYER_WORK *ew )
{
	switch( ew->routine_1 ){
	case 0:
		if( ew->timer1 < 40 ) break ;
		ew->routine_1 ++ ;
		ew->spd.y = ( 100.0f - ew->scale.y ) / ( 60 - ew->timer1 ) ;
		ew->spd.z = ( 100.0f - ew->scale.z ) / ( 60 - ew->timer1 ) ;
		ew->acc.x = ( 225.0f - ew->rot.x ) / ( 60 - ew->timer1 ) ;
		ew->acc.y = ( 90.0f - ew->rot.y ) / ( 60 - ew->timer1 ) ;
	case 1:
		if( ew->timer1 > 60 ) ew->routine_1 ++ ;
		else {
			ew->scale.y = ew->scale.y + ew->spd.y ;
			ew->scale.z = ew->scale.z + ew->spd.z ;
			ew->rot.x = ew->scale.x + ew->acc.x ;
			ew->rot.y = ew->scale.y + ew->acc.y ;
		}
		break ;
	case 2:
		break ;
	}
}

/* the screen's colour: it goes through each colour by its time */
static void dm09_02_0003( PLAYER_WORK *ew )
{
	static FINISH_EF2_COL finish_ef2_3_col[] = {
		{ 0.0f, 0.0f, 0.0f }, { 0.05f, 0.05f, 0.05f }, { 0.4f, 0.4f, 0.4f }, { 0.9f, 0.9f, 0.9f },
		{ 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	} ;
	static Sint16 finish_ef2_3_time[] = { 0, 20, 35, 45, 50, 180, 240 } ;

	ew->timer1 ++ ;
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->routine_1 = ew->routine_2 = ew->routine_3 = 0 ;
		ew->dir = 0 ;
	case 1:
		alp_move03( ew ) ;
		if( ew->timer1 >= finish_ef2_3_time[ew->dir] ){
			ew->dir ++ ;
			if( ew->dir >= 7 ){
				ew->routine_0 ++ ;
				ew->in_screen = 0 ;
			} else {
				ew->acc.x = ( finish_ef2_3_col[ew->dir].r - ew->col.r )
					/ ( finish_ef2_3_time[ew->dir] - ew->timer1 ) ;
				ew->acc.y = ( finish_ef2_3_col[ew->dir].g - ew->col.g )
					/ ( finish_ef2_3_time[ew->dir] - ew->timer1 ) ;
				ew->acc.z = ( finish_ef2_3_col[ew->dir].b - ew->col.b )
					/ ( finish_ef2_3_time[ew->dir] - ew->timer1 ) ;
			}
		} else {
			ew->col.r = ew->col.r + ew->acc.x ;
			ew->col.g = ew->col.g + ew->acc.y ;
			ew->col.b = ew->col.b + ew->acc.z ;
		}
		break ;
	case 2:
		Push_work( ew ) ;
		break ;
	}
}

/* its fade, from its 50th frame to its 240th */
static void alp_move03( PLAYER_WORK *ew )
{
	switch( ew->routine_1 ){
	case 0:
		if( ew->timer1 >= 50 ){
			ew->routine_1 ++ ;
			ew->spd.x = ( 0.0f - ew->col.a ) / ( 240 - ew->timer1 ) ;
		}
		break ;
	case 1:
		if( ew->timer1 >= 240 ) ew->routine_1 ++ ;
		else ew->col.a = ew->col.a + ew->spd.x ;
		break ;
	case 2:
		break ;
	}
}

/****************************************************************/
/*			The first finish's works: the mark and two models	*/
/****************************************************************/
void dm09_akebono_set( void )
{
	static VEC3 finish_ef2_pos[] = {
		{ 0.0f, 0.0f, -140.0f }, { 0.0f, 0.0f, -102.0f }, { 0.0f, 0.0f, -102.0f },
	} ;
	static VEC3 finish_ef2_scale[] = {
		{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
	} ;
	static VEC3 finish_ef2_rot[] = {
		{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -90.0f, 90.0f, 0.0f },
	} ;
	PLAYER_WORK *ew ;
	Sint8 i ;

	for( i = 0 ; i < 3 ; i ++ ){
#ifdef TARGET_DC
		if( ( ew = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;	/* on the Dreamcast, list 5 as the other finishes' */
#else
		if( ( ew = Pull_work( NULL, 8, 0 ) ) == NULL ) return ;
#endif
		ew->jmp_addr = dm09_02_move ;
		ew->in_screen = 0 ;
		ew->pos = finish_ef2_pos[i] ;
		ew->scale = finish_ef2_scale[i] ;
		ew->rot = finish_ef2_rot[i] ;
		ew->id = i ;
		ew->draw_type = OBJ_POS | OBJ_SCALE ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->rate_x = i + 49 ;
		ew->obj_no = ew->rate_x ;
		ew->obj = common_head->obj[( Sint16 )ew->rate_x] ;
	}
}

/****************************************************************/
/*			The second finish's work: the screen's colour		*/
/****************************************************************/
void dm09_akebono_set2( void )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	ew->jmp_addr = dm09_02_move ;
	ew->in_screen = 1 ;
	ew->draw_type = OBJ_TRNSL | OBJ_FADE | OBJ_BOX ;
	ew->pos.x = 0.0f ;
	ew->pos.y = 0.0f ;
	ew->pos.z = 110.0f ;
	ew->id = 3 ;
	ew->timer0 = 0 ;
	ew->timer1 = 0 ;
	ew->col.a = 0.9f ;
	ew->col.r = 0.0f ;
	ew->col.g = 0.0f ;
	ew->col.b = 0.0f ;
}

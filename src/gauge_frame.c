/* The fight's frame of the gauges: its models, each a work of list 5, the last left out while
   Sys's vs_flag is set. */
#include "system.h"
#include "work.h"

static void gauge_frame_main( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The frame's models set								*/
/****************************************************************/
void gauge_frame_set( void )
{
	PLAYER_WORK *ew ;
	int i, n ;

	if( !Sys->vs_flag ) n = 6 ;
	else n = 5 ;
	for( i = 0 ; i < n ; i ++ ){
		if( ( ew = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		ew->jmp_addr = gauge_frame_main ;
		ew->draw_type |= OBJ_POS ;
		ew->type = i ;
	}
}

/*--------------------------------------------------------------*/
/*			A model of the frame, by its kind (type); the		*/
/*			fifth a little nearer								*/
/*--------------------------------------------------------------*/
static void gauge_frame_main( PLAYER_WORK *ew )
{
	static Uint8 obj_tbl[6] = { 3, 7, 13, 17, 9, 39 } ;

	switch( ew->routine_0 ){
	case 0 :
		ew->obj_no = obj_tbl[ew->type] ;
		ew->obj = scene_head->obj[obj_tbl[ew->type]] ;
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		if( ew->type == 4 ){
			ew->pos.z = -0.1f ;
			ew->draw_type |= OBJ_POS ;
		}
		break ;
	case 1 :
		break ;
	}
}

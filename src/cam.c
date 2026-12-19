/* The cameras of the 3D scenes: set up for a scene, the fight's camera following the screen,
   and the screen's shake. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "effect.h"

static void cam_shake_move( void ) ;

static const VEC3 default_cam_pos = { 0.0f, 0.0f, 0.0f } ;
static const VEC3 default_cam_tar = { 0.0f, 0.0f, -1.0f } ;

/* the shakes' steps, the screen's offset in each, to -1 */
static const Sint8 shake_tbl00[11] = { 4, 0, 3, 0, 2, 0, 1, 0, 1, 0, -1 } ;
static const Sint8 shake_tbl01[15] = { 8, 0, 6, 0, 4, 0, 4, 0, 4, 0, 3, 0, 3, 0, -1 } ;

/* each shake's frames a step: 0, 1, 4 and 5 shake up and down, 2 and 3 side to side */
static const Sint8 shake_time_tbl[6] = { 2, 2, 2, 2, 4, 4 } ;
static const Sint8 *shake_tbl_tbl[6] = {
	shake_tbl00, shake_tbl01, shake_tbl00, shake_tbl01, shake_tbl00, shake_tbl01,
} ;


/****************************************************************/
/*			The four cameras set up, and the first ones for		*/
/*			the scene: 1 the fight, 2 the select				*/
/****************************************************************/
void camera_init( int type )
{
	CAM_WORK *cw = cam_w ;
	CAM_WORK *cam ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		cam = &cw[i] ;
		cam->pos = default_cam_pos ;
		cam->tar = default_cam_tar ;
		cam->bob = default_cam_pos ;
		cam->tan = 0.0f ;
		cam->ang = 90.0f ;
		cam->tan = nlTan( DEG_ANG( cam->ang / 2.0f ) ) ;
		if( 1 ) cam->shift_y = 0.0f ;	/* always run */
		cam->roll = 0 ;
		cam->routine_0 = 0 ;
		cam->routine_1 = 0 ;
		cam->timer0 = 0 ;
		cam->timer1 = 0 ;
	}
	scroll_work.shake_type = 0xff ;
	cam = cw ;
	switch( type ){
	case 1 :
		cam->ang = stg_fov_tbl[stage_type] ;
		cam->tan = nlTan( DEG_ANG( cam->ang / 2.0f ) ) ;
		cam->pos.y = cam->tar.y = 95.0f ;
		cam->pos.z = 320.0f / nlTan( DEG_ANG( cam->ang / 2.0f ) ) ;
		cam->shift_y = -0.41f ;
		break ;
	case 2 :
		cam->ang = 70.0f ;
		cam->tan = nlTan( DEG_ANG( cam->ang / 2.0f ) ) ;
		cam->pos.x = 0.0f ;
		cam->pos.y = 267.94f ;
		cam->pos.z = -44.73f ;
		cam->tar.x = 0.0f ;
		cam->tar.y = 306.37f ;
		cam->tar.z = -177.61f ;
		if( 1 ) cam = &cw[1] ;	/* always run */
		cam->ang = 55.0f ;
		cam->tan = nlTan( DEG_ANG( cam->ang / 2.0f ) ) ;
		cam->pos.x = 0.0f ;
		cam->pos.y = 0.0f ;
		cam->pos.z = 81.2f ;
		cam->tar.x = 0.0f ;
		cam->tar.y = 0.0f ;
		cam->tar.z = 0.0f ;
		break ;
	case 3 :
		cam->tar.y = cam->pos.y = 60.0f ;
		break ;
	case 4 :
		cam->tar.y = cam->pos.y = 4.0f ;
		break ;
	case 0 :
		break ;
	}
}

/****************************************************************/
/*			The camera's frame: in the fight, it follows the	*/
/*			screen's middle and its shake						*/
/****************************************************************/
void camera_move( int type )
{
	CAM_WORK *cam ;

	switch( type ){
	case 1 :
		cam_shake_move() ;
		cam = cam_w ;
		cam->pos.x = cam->tar.x = ( scroll_work.center_x.w.h + scroll_work.shake_x ) * 1.625f ;
		cam->pos.y = cam->tar.y = ( scroll_work.center_y.w.h + scroll_work.shake_y ) + 95.0f ;
		break ;
	case 2 :
		break ;
	case 0 :
		break ;
	}
}

/****************************************************************/
/*			The screen shaken: shake no						*/
/****************************************************************/
void cam_shake_set( Uint8 type )
{
	scroll_work.shake_type = type ;
	scroll_work.shake_idx = 0 ;
	scroll_work.shake_timer0 = shake_time_tbl[type] ;
	scroll_work.shake_timer1 = shake_time_tbl[type] ;
}

/*==============================================================*/
/*			The shake's frame: its step's offset, till its		*/
/*			table's end											*/
/*==============================================================*/
static void cam_shake_move( void )
{
	if( scroll_work.shake_type == 0xff ) return ;
	if( -- scroll_work.shake_timer0 <= 0 ){
		scroll_work.shake_timer0 = scroll_work.shake_timer1 ;
		scroll_work.shake_idx ++ ;
		if( shake_tbl_tbl[scroll_work.shake_type][scroll_work.shake_idx] == -1 ){
			scroll_work.shake_type = 0xff ;
			scroll_work.shake_idx = 0 ;
			scroll_work.shake_x = 0 ;
			scroll_work.shake_y = 0 ;
			return ;
		}
	}
	switch( scroll_work.shake_type ){
	case 0 :
	case 1 :
	case 4 :
	case 5 :
		if( scroll_work.center_y.w.h < 16 ) scroll_work.shake_y = shake_tbl_tbl[scroll_work.shake_type][scroll_work.shake_idx] * 2 ;
		else scroll_work.shake_y = -( shake_tbl_tbl[scroll_work.shake_type][scroll_work.shake_idx] * 2 ) ;
		break ;
	case 2 :
	case 3 :
		if( scroll_work.center_x.w.h < 0 ) scroll_work.shake_x = shake_tbl_tbl[scroll_work.shake_type][scroll_work.shake_idx] ;
		else scroll_work.shake_x = -shake_tbl_tbl[scroll_work.shake_type][scroll_work.shake_idx] ;
		break ;
	}
}

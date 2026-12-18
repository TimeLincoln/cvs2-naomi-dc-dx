/* The screen's scroll in a fight: it follows the two fighters, between its limits, a few dots
   a frame. */
#include "work.h"

static void scr_move_0( SCR_WORK *sw ) ;
static void scr_move_1( SCR_WORK *sw ) ;
static void scr_move_2( SCR_WORK *sw ) ;

/****************************************************************/
/*			The scroll's frame, by its step						*/
/****************************************************************/
void ScrollMainMove( void )
{
	static void ( *scr_move_tbl[3] )( SCR_WORK *sw ) = { scr_move_0, scr_move_1, scr_move_2 } ;
	SCR_WORK *sw = &scroll_work ;

	scr_move_tbl[sw->r_no[0]]( sw ) ;
}

/****************************************************************/
/*			The scroll set up: the screen in the middle			*/
/****************************************************************/
void scr_init( void )
{
	SCR_WORK *sw = &scroll_work ;

	sw->center_x.l = 0 ;
	sw->center_y.l = 0 ;
	sw->center_z = 0 ;
	sw->limit_l = -192 ;
	sw->limit_r = 192 ;
	sw->limit_u = 32 ;
	sw->limit_d = 0 ;
	sw->r_no[0] = 0 ;
	sw->r_no[1] = 0 ;
	sw->r_no[2] = 0 ;
	sw->r_no[3] = 0 ;
}

/*==============================================================*/
/*			Step 0: the same, then on to following				*/
/*==============================================================*/
static void scr_move_0( SCR_WORK *sw )
{
	sw->r_no[0] ++ ;
	sw->center_x.l = 0 ;
	sw->center_y.l = 0 ;
	sw->center_z = 0 ;
	sw->limit_l = -192 ;
	sw->limit_r = 192 ;
	sw->limit_u = 32 ;
	sw->limit_d = 0 ;
}

/*==============================================================*/
/*			Step 1: toward the fighters, or the one standing	*/
/*==============================================================*/
static void scr_move_1( SCR_WORK *sw )
{
	Sint16 x1, x2, y1, y2, x, y, d ;
	Uint8 flag ;

	if( player_work[0].scr_stop_req != 0 || player_work[1].scr_stop_req != 0 ) return ;
	if( player_work[0].catch_flag == 0 || player_work[1].catch_flag == 0 ){
		x1 = player_work[0].xyz.x.w.h ;
		x2 = player_work[1].xyz.x.w.h ;
	} else {	/* both set: the screen follows the one with 1 */
		if( player_work[0].catch_flag == 1 ){
			x1 = player_work[0].xyz.x.w.h ;
			x2 = player_work[0].xyz.x.w.h ;
		} else {
			x1 = player_work[1].xyz.x.w.h ;
			x2 = player_work[1].xyz.x.w.h ;
		}
	}
	if( player_work[0].jump_flag != 0 || player_work[1].jump_flag != 0 ){
		y1 = player_work[0].xyz.y.w.h ;
		y2 = player_work[1].xyz.y.w.h ;
	} else {
		y1 = player_work[0].land_pos ;
		y2 = player_work[1].land_pos ;
	}
	flag = 0 ;
	if( x1 < sw->center_x.w.h - 96 ) flag |= 1 ;
	if( x1 > sw->center_x.w.h + 96 ) flag |= 2 ;
	if( x2 < sw->center_x.w.h - 96 ) flag |= 4 ;
	if( x2 > sw->center_x.w.h + 96 ) flag |= 8 ;
	if( x1 < x2 ) d = ( x2 - x1 < 0 ) ? x1 - x2 : x2 - x1 ;
	else d = ( x1 - x2 < 0 ) ? x2 - x1 : x1 - x2 ;
	x = sw->center_x.w.h ;
	if( d <= 192 ){
		switch( flag ){
		case 0 :
			break ;
		case 1 :
			x = x1 + 96 ;
			if( sw->limit_l >= x ) x = -192 ;
			break ;
		case 2 :
			x = x1 - 96 ;
			sw->center_x.w.l = 0 ;
			if( sw->limit_r <= x ) x = 192 ;
			break ;
		case 4 :
			x = x2 + 96 ;
			if( sw->limit_l >= x ) x = -192 ;
			break ;
		case 8 :
			x = x2 - 96 ;
			if( sw->limit_r <= x ) x = 192 ;
			break ;
		case 5 :
			if( x1 <= x2 ) x = x1 + 96 ;
			else x = x2 + 96 ;
			if( sw->limit_l >= x ) x = -192 ;
			break ;
		case 9 :
		case 6 :
			x = ( x1 + x2 ) / 2 ;
			if( x < -192 ) x = -192 ;
			else if( x > 192 ) x = 192 ;
			break ;
		case 10 :
			if( x1 >= x2 ) x = x1 - 96 ;
			else x = x2 - 96 ;
			if( sw->limit_r <= x ) x = 192 ;
			break ;
		default :
			for( ;; ) ;
		}
	} else {
		switch( flag ){
		case 0 :
			for( ;; ) ;
		case 1 :
		case 2 :
		case 4 :
		case 8 :
		case 9 :
		case 6 :
			x = ( x1 + x2 ) / 2 ;
			if( x < -192 ) x = -192 ;
			else if( x > 192 ) x = 192 ;
			break ;
		case 5 :
		case 10 :
		default :
			for( ;; ) ;
		}
	}
	if( y1 > y2 ) y = y1 ;
	else y = y2 ;
	if( y <= 88 ) y = 0 ;
	else y -= 88 ;
	if( y < sw->limit_d ) y = sw->limit_d ;
	if( y > sw->limit_u ) y = sw->limit_u ;
	sw->spd_x.w.h = x - sw->center_x.w.h ;
	sw->spd_x.w.l = 0 ;
	if( sw->spd_x.w.h > 1 ) sw->spd_x.l /= 4 ;
	sw->spd_y.w.h = y - sw->center_y.w.h ;
	if( sw->spd_x.w.h > 0 ){
		if( sw->spd_x.w.h > 8 ){
			sw->spd_x.w.h = 8 ;
			sw->spd_x.w.l = 0 ;
		}
	} else if( sw->spd_x.w.h < -8 ){
		sw->spd_x.w.h = -8 ;
		sw->spd_x.w.l = 0 ;
	}
	if( sw->spd_y.w.h < 1 ){
		sw->spd_y.w.h = y - sw->center_y.w.h ;
		sw->spd_y.w.l = 0 ;
	} else if( sw->spd_y.w.h > 8 ){
		sw->spd_y.w.h = 8 ;
		sw->spd_y.w.l = 0 ;
	}
	sw->center_x.l = sw->center_x.l + sw->spd_x.l ;
	sw->center_y.l = sw->center_y.l + sw->spd_y.l ;
	sw->pl_limit_l = sw->center_x.w.h - 192 ;
	sw->pl_limit_r = sw->center_x.w.h + 192 ;
}

/*==============================================================*/
/*			Step 2: the screen held still						*/
/*==============================================================*/
static void scr_move_2( SCR_WORK *sw )
{
}

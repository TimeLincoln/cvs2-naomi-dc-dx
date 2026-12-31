/* The network game's first menu, its six modes and the question that makes sure of some of
   them, and its cursor. */
#include "dc.h"
#include "net_wk.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_lever_ck( Uint8 *p, Uint8 max, Uint8 mode ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;

extern Uint8 dialog_signal ;

Float netmenu_pos_tbl[6] = { 66.0f, 16.0f, -35.0f, -84.0f, -134.0f, -184.0f } ;	/* the cursor's y on each mode */

static void tk_eff_mv( PLAYER_WORK *w ) ;

/* the network game's first menu: the mode chosen, 0 to 5 (5 back), once made sure of, -1 until then */
Sint32 netSetMenu_NetworkMode( NET_ASK *ask )
{
	PLAYER_WORK *w ;

	switch( ask->step ){
	case 0 :
		if( ask->step2 ) goto wait ;
		ask->step2 ++ ;
		ask->sel = 0 ;
		ask->decided = 0 ;
		tk_bg_set() ;
		tk_eff_set( 0, 13, tk_eff_dummy ) ;
		w = tk_eff_set( 0, 30, tk_eff_dummy ) ;
		w->pos.x = 0.0f ;
		w->pos.y = -1.5f ;
		w->pos.z = 0.1f ;
		w = tk_eff_set( 0, 26, tk_eff_mv ) ;
		w->ef_w = ( PLAYER_WORK * )ask ;
		ask->fade_timer = 60 ;
		screen_fade_set( -1, 60, SCREEN_FADE_IN ) ;
wait : ;
		if( -- ask->fade_timer ) break ;
		ask->step ++ ;
		ask->step2 = 0 ;
		break ;
	case 1 :
		switch( ask->step2 ){
		case 0 :
			tk_lever_ck( &ask->sel, 5, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				ask->step2 ++ ;
				ask->decided = 1 ;
				ask->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) && ask->sel != 5 ){
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				ask->sel = 5 ;
			}
			break ;
		case 1 :
			ask->timer -- ;
			if( ask->timer >= 0 ) break ;
			switch( ask->sel ){
			case 0 :
			case 1 :
			case 3 :
				ask->step ++ ;
				ask->step2 = 0 ;
				break ;
			case 2 :
			case 4 :
			case 5 :
				ask->step = 3 ;
				ask->step2 = 0 ;
				break ;
			}
			break ;
		}
		break ;
	case 2 :
		switch( ask->step2 ){
		case 0 :
			ask->step2 ++ ;
			ask->decided = 0 ;
			ask->yes_no = 1 ;
			ask->timer = 32 ;
			tk_disp_dialog2( 39, &ask->yes_no ) ;
			break ;
		case 1 :
			ask->timer -- ;
			if( ask->timer < 0 ) ask->step2 ++ ;
			break ;
		case 2 :
			tk_lever_ck( &ask->yes_no, 1, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				dialog_signal = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				if( !ask->yes_no ) ask->step2 = 5 ;
				else ask->step2 = 3 ;
				ask->timer = 16 ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				ask->step2 = 3 ;
				ask->timer = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			ask->timer -- ;
			if( ask->timer < 0 ){
				ask->step2 ++ ;
				ask->timer = 32 ;
				tk_erase_dialog( 39 ) ;
			}
			break ;
		case 4 :
			ask->timer -- ;
			if( ask->timer >= 0 ) break ;
			ask->step = 1 ;
			ask->step2 = 0 ;
			break ;
		case 5 :
			ask->timer -- ;
			if( ask->timer >= 0 ) break ;
			ask->step2 ++ ;
			ask->timer = 32 ;
			tk_erase_dialog( 39 ) ;
			break ;
		case 6 :
			ask->timer -- ;
			if( ask->timer < 0 ){
				ask->step ++ ;
				ask->step2 = 0 ;
			}
			break ;
		}
		break ;
	case 3 :
		switch( ask->step2 ){
		case 0 :
			ask->step2 ++ ;
			screen_fade_set( -1, 40, SCREEN_FADE_OUT ) ;
			ask->fade_timer = 40 ;
		case 1 :
			if( -- ask->fade_timer == 0 ) return ask->sel ;
			break ;
		}
		break ;
	}
	return -1 ;
}

/* its cursor */
static void tk_eff_mv( PLAYER_WORK *w )
{
	NET_ASK *ask = ( NET_ASK * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.x = 0.0f ;
		w->pos.z = 0.05f ;
		w->scale.x = 1.2f ;
		w->scale.y = w->scale.z = 1.0f ;
		w->draw_type |= OBJ_SCALE ;
		netInit_Cursor( w ) ;
	case 1 :
		w->pos.y = netmenu_pos_tbl[ask->sel] ;
		tk_bright_sub( w ) ;
		if( ask->decided ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 2 :
		if( ask->decided ) tk_kettei_sub( w ) ;
		else w->routine_0 = 0 ;
		break ;
	}
}

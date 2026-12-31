/* The menu of two that network_rules_and_regulation asks before the connection, the question that makes sure of the
   first, and its cursor. */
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

static void tk_eff_mv( PLAYER_WORK *w ) ;

/* network_rules_and_regulation's menu of two: 1 or 2 once chosen, 0 until then */
Sint16 go_kiyaku( NET_ASK *ask )
{
	PLAYER_WORK *w ;

	switch( ask->step ){
	case 0 :
		if( !ask->step2 ){
			ask->step2 ++ ;
			tk_bg_set() ;
			tk_eff_set( 0, 12, tk_eff_dummy ) ;
			w = tk_eff_set( 0, 28, tk_eff_dummy ) ;
			w->pos.x = -15.25f ;
			w->pos.y = 27.0f ;
			w->pos.z = 0.1f ;
			w = tk_eff_set( 0, 29, tk_eff_dummy ) ;
			w->pos.z = 0.1f ;
			ask->fade_timer = 60 ;
			screen_fade_set( -1, 60, SCREEN_FADE_IN ) ;
		}
		if( -- ask->fade_timer ) break ;
		ask->step ++ ;
		ask->step2 = 0 ;
		ask->sel2 = 1 ;
		w = tk_eff_set( 0, 26, tk_eff_mv ) ;
		w->pl_no = 2 ;	/* char_side: here the work's own number */
		w->ef_w = ( PLAYER_WORK * )ask ;
		break ;
	case 1 :
		switch( ask->step2 ){
		case 0 :
			if( tk_sw_on_ck( 0x1010 ) ){
				ask->step2 ++ ;
				ask->decided = 1 ;
				ask->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				if( !ask->sel2 ) Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				ask->sel2 = 1 ;
			}
			else tk_lever_ck( &ask->sel2, 1, SEL_LR_STOP ) ;
			break ;
		case 1 :
			ask->timer -- ;
			if( ask->timer >= 0 ) break ;
			if( ask->sel2 ) ask->step = 3 ;
			else ask->step ++ ;
			ask->step2 = 0 ;
			ask->decided = 0 ;
			break ;
		}
		break ;
	case 2 :
		switch( ask->step2 ){
		case 0 :
			ask->step2 ++ ;
			ask->sel = 1 ;
			ask->timer = 32 ;
			tk_disp_dialog2( 27, &ask->sel ) ;
			break ;
		case 1 :
			ask->timer -- ;
			if( ask->timer < 0 ) ask->step2 ++ ;
			break ;
		case 2 :
			tk_lever_ck( &ask->sel, 1, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				dialog_signal = 1 ;
				ask->step2 ++ ;
				ask->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				ask->step = 1 ;
				ask->step2 = 0 ;
				tk_erase_dialog( 27 ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			ask->timer -- ;
			if( ask->timer < 0 ){
				ask->step2 ++ ;
				ask->timer = 12 ;
				tk_erase_dialog( 27 ) ;
			}
		case 4 :
			ask->timer -- ;
			if( ask->timer >= 0 ) break ;
			if( !ask->sel ){
				ask->step ++ ;
				ask->step2 = 0 ;
				ask->step3 = 0 ;
			}
			else {
				ask->step = 1 ;
				ask->step2 = 0 ;
			}
			break ;
		}
		break ;
	case 3 :
		switch( ask->step2 ){
		case 0 :
			ask->step2 ++ ;
			if( !ask->sel2 ) screen_fade_set( 0xff000000, 40, SCREEN_FADE_OUT ) ;
			else screen_fade_set( -1, 40, SCREEN_FADE_OUT ) ;
			ask->fade_timer = 40 ;
		case 1 :
			if( -- ask->fade_timer == 0 ) ask->step2 ++ ;
			break ;
		case 2 :
			return ask->sel2 + 1 ;
		}
		break ;
	}
	return 0 ;
}

/* its cursor */
static void tk_eff_mv( PLAYER_WORK *w )
{
	NET_ASK *ask = ( NET_ASK * )w->ef_w ;

	if( w->pl_no != 2 ) return ;
	if( !ask->sel2 ) w->pos.x = -128.0f ;
	else w->pos.x = 128.0f ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.y = -176.0f ;
		w->pos.z = 0.05f ;
		break ;
	case 1 :
		switch( w->routine_1 ){
		case 0 :
			tk_bright_sub( w ) ;
			if( ask->decided ){
				w->routine_1 ++ ;
				netInit_Cursor( w ) ;
			}
			break ;
		case 1 :
			tk_kettei_sub( w ) ;
			if( !ask->decided ){
				w->routine_1 = 0 ;
				netInit_Cursor( w ) ;
			}
			break ;
		}
		break ;
	}
}

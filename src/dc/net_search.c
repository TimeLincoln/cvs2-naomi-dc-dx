/* The marks shown while the server searches for a rival or the rivals choose: the word over the
   page, and the cursor on the choice to stop. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void net_time_disp( void ) ;

extern Sint8 net_mes_ans ;	/* the server's answer to the search */
extern Uint8 dialog_act ;
extern Uint16 LOBBY_JOIN[10] ;	/* [0] the people in the tournament's lobby */
extern Sint8 Wait_cancel_flag ;	/* the choice to stop: 0 not shown, 2 taken */

Float dialog_pos_tbl2[2] = { -110.0f, 110.0f } ;	/* the cursor's x on each choice */

/* the word over the page: searching, or choosing once there are rivals */
static void tk_dialog_mv02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		w->pos.z = 7.0f ;
		w->timer0 = 32 ;
	case 1 :
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 2 :
		if( w->pl_no == 0 ){
			if( LOBBY_JOIN[w->type] <= 1 ){
				font_col_set( FONT_CYAN ) ;
				font_print( 284.0f, 276.0f, 2.0f, "ŒŸõ’†" ) ;
			}
			else {
				font_col_set( 24 ) ;
				font_print( 284.0f, 276.0f, 2.0f, "‘I‘ð’†" ) ;
			}
		}
		if( net_mes_ans == 12 ) tk_eff_release( w ) ;
		break ;
	}
}

/* the cursor on the choice to stop the search */
static void tk_dialog_mv03( PLAYER_WORK *w )
{
	Uint8 *no = ( Uint8 * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.3f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = dialog_pos_tbl2[*no] ;
		w->pos.y = -130.0f ;
		w->pos.z = 7.0f ;
		w->timer0 = 32 ;
	case 1 :
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 2 :
		if( net_mes_ans == 12 ){
			tk_eff_release( w ) ;
			break ;
		}
		w->pos.x = dialog_pos_tbl2[*no] ;
		tk_bright_sub( w ) ;
		if( Wait_cancel_flag ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		if( Wait_cancel_flag == 0 ){
			w->routine_0 -- ;
			netInit_Cursor( w ) ;
			break ;
		}
		if( Wait_cancel_flag != 2 ) break ;
		w->routine_0 ++ ;
	default :
		tk_kettei_sub( w ) ;
		if( net_mes_ans == w->pl_no ) tk_eff_release( w ) ;	/* char_side: here the work's own number */
		break ;
	}
}

/* the page's frame, by the search */
void tk_machiai_set( Sint8 mode )
{
	PLAYER_WORK *w ;

	switch( mode ){
	case 0 :
		break ;
	case 1 :
		w = tk_eff_set( 1, 29, tk_eff_dummy ) ;
		break ;
	case 2 :
		w = tk_eff_set( 1, 30, tk_eff_dummy ) ;
		break ;
	}
}

/* the page put up while the server searches */
void nwSetEff_AutoFight( int mode, Uint8 *p )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	tk_bg_set() ;
	tk_machiai_set( mode ) ;
	tk_disp_dialog( 12 ) ;
	w = tk_eff_set( 1, 55, tk_dialog_mv02 ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	w->type = mode ;
	w->pl_no = 0 ;
	w = tk_eff_set( 1, 0xaa, tk_dialog_mv02 ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	w->type = mode ;
	w->pl_no = 1 ;
	w = tk_eff_set( 1, 27, tk_dialog_mv03 ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	net_time_disp() ;
}

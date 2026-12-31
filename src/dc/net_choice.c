/* A menu of four choices on the network, the second only while there are files to take, and its
   cursor. */
#include "dc.h"
#include "net_wk.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_lever_ck4( Uint8 *p, Uint8 max, Uint8 mode, Uint8 *shut ) ;	/* a choice moved by the keys, past those shut */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_time_disp( void ) ;
extern Sint32 Task_bar_ck( void ) ;

extern Uint8 download_suu ;	/* the files to take */

static void tk_eff_mv3( PLAYER_WORK *w ) ;

/* the choice made: its number once made, -1 until then */
Sint32 nwSetMenu_DataBase( NET_FILE *file )
{
	static Uint8 menu_sel_tbl[8] = { 0, 0, 0, 0, 0, 0xff, 0, 0 } ;	/* the choices shut, with files and without */
	PLAYER_WORK *w ;
	Uint8 *tbl ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		tk_bg_set() ;
		tk_eff_set( 1, 0x96, tk_eff_dummy ) ;
		tk_eff_set( 1, 0xb5, tk_eff_dummy ) ;
		w = tk_eff_set( 1, 26, tk_eff_mv3 ) ;
		w->type = 0 ;
		w->ef_w = ( PLAYER_WORK * )file ;
		if( !download_suu ){
			w = tk_eff_set( 1, 28, tk_eff_dummy ) ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.x = -5.0f ;
			w->pos.y = 67.0f ;
			w->pos.z = 1.0f ;
			w->scale.x = 1.7f ;
			w->scale.y = 1.1f ;
		}
		if( 0 ){	/* the player's place, money and players, left out: only their strings remain */
			nwSetEff_FreeDialog( 20, "%6dˆÊ^%6dl’†" ) ;
			nwSetEff_FreeDialog( 20, "%8d‰~" ) ;
			nwSetEff_FreeDialog( 20, "%4dl" ) ;
		}
		net_time_disp() ;
		break ;
	case 1 :
		if( !Task_bar_ck() ){
			tbl = menu_sel_tbl ;
			if( !download_suu ) tk_lever_ck4( &file->sel_no, 3, SEL_UD_STOP, tbl + 4 ) ;
			else tk_lever_ck4( &file->sel_no, 3, SEL_UD_STOP, tbl ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				file->routine_0 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) && file->sel_no != 3 ){
				file->sel_no = 3 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		return file->sel_no ;
	}
	return -1 ;
}

/* the cursor */
static void tk_eff_mv3( PLAYER_WORK *w )
{
	static const Float pos_tbl[4] = { 116.0f, 65.0f, 16.0f, -34.0f } ;	/* its y on each choice */
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -5.0f ;
		netInit_Cursor( w ) ;
	case 1 :
	case 2 :
		w->pos.y = pos_tbl[file->sel_no] ;
		if( file->mes_no ){
			w->routine_1 = 3 ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

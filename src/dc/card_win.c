/* The works of the choice of a memory card entry: the cursor on the entries, the cursor on yes and
   no, and the window that slides down with them. */
#include "dc.h"

extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;

/* the cursor on the entries */
void tk_eff_mv3( PLAYER_WORK *w )
{
	static const Float y_tbl[3] = { 0.0f, -80.0f, -160.0f } ;
	NET_FILE *file ;

	file = (NET_FILE *)w->ef_w ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = 0.0f ;
		netInit_Cursor( w ) ;
	case 1 :
	case 2 :
		w->pos.y = y_tbl[file->sel_no] ;
		if( file->mes_no == 1 ){
			w->routine_1 = 3 ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 3 :
		if( file->mes_no == 1 ) tk_kettei_sub( w ) ;
		else w->routine_1 ++ ;
		break ;
	case 4 :
		if( file->mes_no ) tk_bright_sub( w ) ;
		else w->routine_1 = 0 ;
		break ;
	}
}

/* the cursor on yes and no */
void tk_eff_mv5( PLAYER_WORK *w )
{
	static const Float pos_tbl[4] = { -140.0f, -190.0f, 140.0f, -190.0f } ;
	NET_FILE *file ;

	file = (NET_FILE *)w->ef_w ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = 0.0f ;
		w->in_screen = 0 ;
		netInit_Cursor( w ) ;
	case 1 :
		if( file->mes_no != 3 ) break ;
		w->routine_1 = 2 ;
		netInit_Cursor( w ) ;
		w->in_screen = 1 ;
		w->pos.x = pos_tbl[file->ans_no * 2] ;
		w->pos.y = pos_tbl[file->ans_no * 2 + 1] ;
		break ;
	case 2 :
		w->pos.x = pos_tbl[file->ans_no * 2] ;
		w->pos.y = pos_tbl[file->ans_no * 2 + 1] ;
		if( file->mes_no == 4 ){
			w->routine_1 = 3 ;
			netInit_Cursor( w ) ;
		}
		else if( file->mes_no == 0 ) w->routine_1 = 0 ;
		else tk_bright_sub( w ) ;
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* the window, slid down when the entry is chosen */
void tk_eff_mv4( PLAYER_WORK *w )
{
	NET_FILE *file ;

	file = (NET_FILE *)w->ef_w ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->in_screen = 0 ;
		w->pos.x = 0.0f ;
		w->pos.y = -80.0f ;
	case 1 :
		if( file->mes_no == 2 ){
			w->routine_1 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 2 :
		w->pos.y += 6.0f ;
		if( w->pos.y >= 0.0f ){
			w->routine_1 ++ ;
			w->pos.y = 0.0f ;
			file->mes_no = 3 ;
		}
		break ;
	case 3 :
		if( file->mes_no == 0 ) w->routine_1 = 0 ;
		break ;
	}
}

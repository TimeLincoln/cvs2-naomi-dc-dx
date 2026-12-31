/* The network's news: the kinds of news to choose from with the message of each, then the list of
   the news of a kind page by page, each one shown, and saved to the memory card if asked. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"
#include "key.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern Sint8 tk_lever_ck( Uint8 *p, Uint8 a, int b ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_time_disp( void ) ;
extern Sint32 Task_bar_ck( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern void nwReq_InvitationText( Uint8 no ) ;
extern void nwReq_InvitationRequest( Uint8 no ) ;
extern void font_zoom_set( Float x, Float y ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;

extern Uint8 news_suu ;	/* the kinds of news */
extern char net_news_kind_name[4][64] ;	/* their names */
extern char net_news_kind_mes[4][768] ;	/* their messages */
extern char net_list_title[768] ;	/* the list's title */
extern Uint8 net_list_pages ;	/* the list's pages */
extern Uint8 net_news_cnt ;	/* the news listed */
extern Uint8 invitation_button[5] ;	/* their numbers */
extern char net_news_titles[5][128] ;	/* their titles */
extern char net_news_texts[5][768] ;
extern char anser_string[] ;
extern Uint8 dialog_signal ;

Float info_pos[4] = { 89.0f, 241.0f, 396.0f, 550.0f } ;	/* the kinds' names' x */
Float net_news_mes_pos[2] = { 100.0f, 94.0f } ;	/* the message's place */
Float net_news_title_pos[8] = { 100.0f, 94.0f, 540.0f, 65.0f, 320.0f, 70.0f, 320.0f, 410.0f } ;	/* the title, the page and the marks */
Float net_news_list_pos[6] = { 100.0f, 382.0f, 358.0f, 334.0f, 310.0f, 286.0f } ;	/* the list's x, then its first y for each count */

static void tk_eff_mv( PLAYER_WORK *w ) ;
static void tk_eff_mv1( PLAYER_WORK *w ) ;
static void tk_eff_mv3( PLAYER_WORK *w ) ;

/* the kind of news chosen: 0 once one is, -1 until then */
Sint32 nwSetMenu_Infomation( NET_FILE *file )
{
	static const Sint16 no_tbl[4] = { 0x95, 0x9a, 0x9b, 0x9c } ;
	PLAYER_WORK *w ;
	int i ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		tk_bg_set() ;
		w = tk_eff_set( 1, 0x94, tk_eff_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		tk_eff_set( 1, 0xb4, tk_eff_dummy ) ;
		for( i = 0 ; i < news_suu ; i ++ ){
			w = tk_eff_set( 1, no_tbl[i], tk_eff_mv1 ) ;
			/* type: its tab, the kind of news it stands for */
			w->type = i ;
			w->ef_w = ( PLAYER_WORK * )file ;
		}
		w = tk_eff_set( 1, 26, tk_eff_mv3 ) ;
		w->type = 0 ;
		w->ef_w = ( PLAYER_WORK * )file ;
		net_time_disp() ;
		break ;
	case 1 :
		if( Task_bar_ck() ) break ;
		if( tk_lever_ck( &file->sel_no, news_suu - 1, SEL_LR_STOP ) ){
			file->routine_0 = 2 ;
			file->routine_1 = 0 ;
		}
		else if( tk_sw_on_ck( 0x1010 ) ){
			file->routine_0 = 3 ;
			file->routine_1 = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		else if( tk_sw_on_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			return 0 ;
		}
		break ;
	case 2 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->mes_no = 2 ;
			break ;
		case 1 :
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			file->mes_no = 0 ;
			break ;
		}
		break ;
	case 3 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 16 ;
			file->mes_no = 1 ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			return 0 ;
		}
		break ;
	}
	return -1 ;
}

/* the kinds' names and the message of the one chosen */
static void tk_eff_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	char str[32] ;
	Uint8 len ;
	int i ;

	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 0.7f, 0.7f ) ;
	for( i = 0 ; i < news_suu ; i ++ ){
		len = strlen( net_news_kind_name[i] ) ;
		font_print( info_pos[i] - ( Float )len * 8.4f / 2.0f, 65.0f, 858.0f, net_news_kind_name[i] ) ;
	}
	nwDispStr_Html( net_news_mes_pos[0], net_news_mes_pos[1], 858.0f, net_news_kind_mes[file->sel_no] ) ;
}

/* a kind's tab, lit while it is the one chosen */
static void tk_eff_mv1( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		if( w->type == 0 ) w->pos.z = 0.0f ;
		else w->pos.z = -0.5f ;
	case 1 :
		if( file->sel_no == w->type ){
			w->pos.z = 0.0f ;
			w->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
			w->col.g = 0.1875f ;
			w->col.b = 0.0f ;
			w->col.r = 1.0f ;
			w->col.a = 1.0f ;
		}
		else {
			w->pos.z = -0.5f ;
			w->routine_1 = 0 ;
			w->col.r = 1.0f ;
			w->col.a = 1.0f ;
			w->col.b = 1.0f ;
			w->col.g = 1.0f ;
			w->draw_type = OBJ_POS ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the cursor on the choice of a kind */
static void tk_eff_mv3( PLAYER_WORK *w )
{
	static const Float pos_tbl[20] = {	/* x, y and the scale */
		-230.0f, 167.0f, 0.6f, 0.5f, -80.0f, 167.0f, 0.6f, 0.5f, 75.0f, 167.0f, 0.6f, 0.5f,
		230.0f, 167.0f, 0.6f, 0.5f, 140.0f, -200.0f, 1.0f, 0.8f,
	} ;
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	w->pos.x = pos_tbl[16] ;
	w->pos.y = pos_tbl[17] ;
	w->scale.x = pos_tbl[18] ;
	w->scale.y = pos_tbl[19] ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		netInit_Cursor( w ) ;
	case 1 :
		if( file->mes_no ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		if( !file->mes_no ){
			w->routine_0 = 1 ;
			netInit_Cursor( w ) ;
		}
		else tk_kettei_sub( w ) ;
		break ;
	}
}

void net_news_list_disp( PLAYER_WORK *w ) ;
void net_news_list_cursor( PLAYER_WORK *w ) ;

/* the list's page put up */
void nwSetChar_Invitation( NET_FILE *file )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	w = tk_eff_set( 1, 0x9c, net_news_list_disp ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w = tk_eff_set( 1, 56, net_news_list_cursor ) ;
	w->type = 0 ;
	w->ef_w = ( PLAYER_WORK * )file ;
	net_time_disp() ;
}

/* the list of a kind's news, page by page, and the one chosen shown and saved if asked: -2 when
   the player goes back, -1 until then */
Sint32 nwSetMenu_Invitation( NET_FILE *file )
{
	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		nwSetChar_Invitation( file ) ;
		break ;
	case 1 :
		if( Task_bar_ck() ) break ;
		if( tk_sw_on_ck( KEY_UP ) ){
			if( !file->sel_no ){
				if( file->list_no ){
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
					file->routine_0 ++ ;
					file->list_no -- ;
					file->ans_no = 0 ;
					nwReq_InvitationText( file->list_no ) ;
				}
			}
			else {
				file->sel_no -- ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		}
		else if( tk_sw_on_ck( KEY_DOWN ) ){
			if( file->sel_no >= net_news_cnt - 1 ){
				if( file->list_no < net_list_pages - 1 ){
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
					file->routine_0 ++ ;
					file->list_no ++ ;
					file->ans_no = 1 ;
					nwReq_InvitationText( file->list_no ) ;
				}
			}
			else {
				file->sel_no ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				break ;
			}
			break ;
		}
		else {
			if( net_news_cnt ){
				if( tk_sw_on_ck( 0x1010 ) ){
					file->routine_0 = 3 ;
					file->routine_1 = 0 ;
					file->mes_no = 1 ;
					file->timer = 16 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
					break ;
				}
			}
			if( tk_sw_on_ck( KEY_MK ) ){
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				return -2 ;
			}
		}
		break ;
	case 2 :
		file->routine_0 = 1 ;
		file->sel_no = 0 ;
		if( file->ans_no ) break ;
		else {
			if( net_news_cnt == 0 ) break ;
			file->sel_no = net_news_cnt - 1 ;
			break ;
		}
	case 3 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		file->routine_0 ++ ;
		file->routine_1 = 0 ;
		file->mes_no = 0 ;
		break ;
	case 4 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->yes_no = 1 ;
			file->timer = 32 ;
			nwSetEff_FreeDialog2( 20, net_news_texts[file->sel_no], &file->yes_no ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			break ;
		case 2 :
			if( tk_sw_on_ck( 0x1010 ) ){
				dialog_signal = 1 ;
				file->routine_1 ++ ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				tk_erase_dialog( 20 ) ;
			}
			else tk_lever_ck( &file->yes_no, 1, SEL_UD_STOP ) ;
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 ++ ;
				file->timer = 12 ;
				tk_erase_dialog( 20 ) ;
			}
			break ;
		case 4 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			if( file->yes_no ){
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
			}
			else {
				file->routine_0 = 5 ;
				file->routine_1 = 0 ;
				nwReq_InvitationRequest( invitation_button[file->sel_no] ) ;
			}
			break ;
		}
		break ;
	case 5 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 32 ;
			nwSetEff_FreeDialog( 20, anser_string ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->timer = 120 ;
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->timer = 12 ;
			tk_erase_dialog( 20 ) ;
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			break ;
		}
		break ;
	}
	return -1 ;
}

/* the list's title and lines, its page and the marks for the pages before and after */
void net_news_list_disp( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	char str[32] ;
	int i ;

	nwDispStr_Html( net_news_title_pos[0], net_news_title_pos[1], 858.0f, net_list_title ) ;
	for( i = 0 ; i < net_news_cnt ; i ++ ){
		nwDispStr_Html( net_news_list_pos[0], net_news_list_pos[net_news_cnt] + ( Float )i * 24.0f, 858.0f, net_news_titles[i] ) ;
	}
	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	sprintf( str, "%2d^%2d", file->list_no + 1, net_list_pages ) ;
	font_print( net_news_title_pos[2], net_news_title_pos[3], 858.0f, str ) ;
	font_col_set( FONT_YELLOW ) ;
	if( file->list_no ) font_print( net_news_title_pos[4], net_news_title_pos[5], 858.0f, "£" ) ;
	if( file->list_no + 1 < net_list_pages ) font_print( net_news_title_pos[6], net_news_title_pos[7], 858.0f, "¥" ) ;
}

/* the cursor on the list */
void net_news_list_cursor( PLAYER_WORK *w )
{
	static const Float pos_tbl[7] = {	/* its y on each line from the last, then its scale */
		-154.0f, -130.0f, -106.0f, -82.0f, -58.0f, 1.85f, 0.7f,
	} ;
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	if( net_news_cnt && file->routine_0 != 2 ) w->in_screen = 1 ;
	else w->in_screen = 0 ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->draw_type |= OBJ_SCALE ;
		netInit_Cursor( w ) ;
	case 1 :
		w->pos.x = 224.0f ;
		w->pos.y = pos_tbl[net_news_cnt - file->sel_no - 1] ;
		w->pos.z = 1.0f ;
		w->scale.x = pos_tbl[5] ;
		w->scale.y = pos_tbl[6] ;
		if( file->mes_no ){
			w->routine_1 = 2 ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		if( !file->mes_no ) w->routine_1 = 0 ;
		else tk_kettei_sub( w ) ;
		break ;
	}
}

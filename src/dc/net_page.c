/* The network game's pages: the choice of what to do on the network, the pages of a player's
   ranking and money, and the mark of a modem's connection. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_rank_set( Sint8 no, Float x, Float y ) ;	/* the mode's name put up */
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_lever_ck( Sint8 *p, Uint8 max, Uint8 mode ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern Sint32 Task_bar_ck( void ) ;
extern void Set_disp_tour_info( void ) ;
extern void net_time_move( PLAYER_WORK *w ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;

extern Uint8 dialog_act ;
extern Uint8 COM_R_No_0 ;
extern Uint8 COM_R_No_1 ;
extern Uint8 Shot_ptr ;
extern char net_my_handle[18] ;
extern Uint32 USER_MONEY ;	/* the player's money */
extern Uint8 USER_RANK ;
extern Uint32 USER_RANKING ;	/* the player's place in the ranking */
extern Uint32 USER_RANKING_TOTAL ;	/* the players ranked */
extern Uint16 USER_WIN ;
extern Uint16 USER_LOSE ;
extern Uint16 net_room_people[10] ;
extern Uint16 LOBBY_JOIN[10] ;
extern Sint8 TASK_ACT_FLAG ;
extern Sint8 lobby_cursor[3] ;
extern Uint16 wait_join ;
extern char net_srv_lines[2][64] ;
extern Uint8 net_list_pages ;

void net_time_disp( void ) ;
static void tk_eff_invitaion( PLAYER_WORK *w ) ;
static void tk_eff_mv( PLAYER_WORK *w ) ;
static void tk_eff_mv1( PLAYER_WORK *w ) ;
static void tk_eff_mv2( PLAYER_WORK *w ) ;
static void tk_eff_mv3( PLAYER_WORK *w ) ;
void nwSetEff_AutoSelectMark( Sint8 no ) ;

Sint32 net_mdm_mark_on = 0 ;	/* the modem's mark is up */
Float invitation_title[4] = { 165.0f, 327.0f, 305.0f, 327.0f } ;	/* the places of the two lines of a message */
Float rank_pos = 310.0f ;	/* the ranking's x */

/* the choice of what to do on the network: the choice made, or -1 until it is */
Sint32 nwSetMenu_LobbyTop( NET_FILE *file )
{
	PLAYER_WORK *w ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		tk_bg_set() ;
		tk_eff_set( 1, 147, tk_eff_dummy ) ;
		tk_eff_set( 1, 179, tk_eff_dummy ) ;
		tk_eff_set( 1, 15, tk_eff_mv1 ) ;
		if( net_list_pages ) tk_eff_set( 1, 146, tk_eff_invitaion ) ;
		w = tk_eff_set( 1, 26, tk_eff_mv2 ) ;
		w->type = 0 ;
		w->ef_w = (PLAYER_WORK *)file ;
		net_time_disp() ;
		break ;
	case 1 :
		if( Task_bar_ck() == 0 ){
			if( net_list_pages == 0 ) tk_lever_ck( &lobby_cursor[0], 3, SEL_UD_STOP ) ;
			else tk_lever_ck( &lobby_cursor[0], 4, SEL_UD_STOP ) ;
			file->sel_no = lobby_cursor[0] ;
			if( tk_sw_on_ck( 0x1010 ) ){
				file->routine_0 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer < 0 ) return lobby_cursor[0] ;
		break ;
	}
	return -1 ;
}

/* the two lines of a message from the network */
static void tk_eff_invitaion( PLAYER_WORK *w )
{
	Uint8 len ;

	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	len = strlen( net_srv_lines[0] ) ;
	font_print( invitation_title[0] - len * 12 / 2, 327.0f, 858.0f, net_srv_lines[0] ) ;
	font_print( invitation_title[2], invitation_title[3], 858.0f, net_srv_lines[1] ) ;
}

/* the page of the player's ranking */
void tk_dcon_junle_sel( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 1, 12, tk_eff_mv ) ;
	tk_eff_set( 1, 13, tk_eff_dummy ) ;
	tk_eff_set( 1, 158, tk_eff_dummy ) ;
	tk_eff_set( 1, 15, tk_eff_mv1 ) ;
	w = tk_eff_set( 1, 26, tk_eff_mv3 ) ;
	w->type = 1 ;
	w->ef_w = (PLAYER_WORK *)&lobby_cursor[1] ;
	tk_rank_set( USER_RANK, 232.0f, 192.0f ) ;
	Set_disp_tour_info() ;
	net_time_disp() ;
}

/* the page of the player's battles */
void tk_dcon_in_junle( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 1, 12, tk_eff_mv ) ;
	tk_eff_set( 1, 14, tk_eff_dummy ) ;
	tk_eff_set( 1, 159, tk_eff_dummy ) ;
	tk_eff_set( 1, 15, tk_eff_mv1 ) ;
	w = tk_eff_set( 1, 26, tk_eff_mv3 ) ;
	w->type = 2 ;
	w->ef_w = (PLAYER_WORK *)&lobby_cursor[2] ;
	if( USER_WIN + USER_LOSE >= 50 ) tk_eff_set( 1, 21, tk_eff_dummy ) ;
	else nwSetEff_AutoSelectMark( 2 ) ;
	nwSetEff_AutoSelectMark( 1 ) ;
	tk_rank_set( USER_RANK, 232.0f, 192.0f ) ;
	net_time_disp() ;
}

/* the player's name, place in the ranking and, in the tournament, the people in it */
static void tk_eff_mv( PLAYER_WORK *w )
{
	char str[48] ;

	font_col_set( FONT_WHITE ) ;
	font_print( 322.0f, 50.0f, 858.0f, net_my_handle ) ;
	font_col_set( FONT_WHITE ) ;
	sprintf( str, "%8uˆÊ^%8ul’†", USER_RANKING, USER_RANKING_TOTAL ) ;
	font_print( rank_pos, 78.0f, 858.0f, str ) ;
	if( COM_R_No_1 == 1 ){
		font_col_set( FONT_WHITE ) ;
		sprintf( str, "%4dl", net_room_people[0] ) ;
		font_print( 479.0f, 370.0f, 858.0f, str ) ;
	}
}

/* the player's money */
static void tk_eff_mv1( PLAYER_WORK *w )
{
	char str[32] ;
	Uint32 money ;

	font_col_set( FONT_WHITE ) ;
	money = USER_MONEY > 99999999 ? 99999999 : USER_MONEY ;
	sprintf( str, "%8u‰~", money ) ;
	font_print( 430.0f, 405.0f, 858.0f, str ) ;
}

/* the cursor of the network's choice */
static void tk_eff_mv2( PLAYER_WORK *w )
{
	static const Float pos_tbl[5] = { 101.0f, 51.0f, 1.0f, -49.0f, -99.0f } ;
	NET_FILE *file = (NET_FILE *)w->ef_w ;

	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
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

/* the cursor of a page's choice */
static void tk_eff_mv3( PLAYER_WORK *w )
{
	static const Float pos_tbl[3][5] = {
		{ 101.0f, 51.0f, 1.0f, -49.0f, -99.0f },
		{ 75.0f, 25.0f, -25.0f, -75.0f, -125.0f },
		{ 101.0f, 51.0f, 1.0f, -49.0f, -99.0f },
	} ;
	Uint8 *no = (Uint8 *)w->ef_w ;

	w->pos.y = pos_tbl[w->type][*no] ;
	if( !TASK_ACT_FLAG && dialog_act == 0 ){
		if( w->routine_1 < 3 && Shot_ptr ){
			w->routine_1 = 3 ;
			netInit_Cursor( w ) ;
		}
	}
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		netInit_Cursor( w ) ;
	case 1 :
	case 2 :
		tk_bright_sub( w ) ;
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* a choice of the page shown only while it can be made */
static void tk_eff_mv7( PLAYER_WORK *w )
{
	static const Float pos_tbl[6] = { 250.0f, -107.0f, 260.0f, 50.0f, 260.0f, 0.0f } ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	case 1 :
		switch( w->pl_no ){
		case 0 :
			if( COM_R_No_1 == 3 ){
				if( wait_join > 1 ) w->in_screen = 1 ;
				else w->in_screen = 0 ;
			}
			else if( wait_join ) w->in_screen = 1 ;
			else w->in_screen = 0 ;
			break ;
		case 1 :
		case 2 :
			if( LOBBY_JOIN[w->pl_no] ) w->in_screen = 1 ;	/* char_side: here the work's own number */
			else w->in_screen = 0 ;
			break ;
		}
		w->pos.x = pos_tbl[w->pl_no * 2] ;
		w->pos.y = pos_tbl[w->pl_no * 2 + 1] ;
		w->pos.z = 2.0f ;
		break ;
	}
}

void nwSetEff_AutoSelectMark( Sint8 no )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 1, 177, tk_eff_mv7 ) ;
	w->pl_no = no ;
	w->in_screen = 0 ;
}

/* the mark of the modem's connection, put up on the modem */
void net_time_disp( void )
{
	PLAYER_WORK *w ;

	if( COM_R_No_0 != 3 ) return ;
	w = tk_eff_set( 1, 43, net_time_move ) ;
	w->routine_0 = 0 ;
	w->routine_1 = 0 ;
	w->in_screen = 0 ;
	w->draw_type |= OBJ_TRNSL ;
	net_mdm_mark_on = 1 ;
}

void net_mdm_mark_off( void )
{
	net_mdm_mark_on = 0 ;
}

/* The works of a chosen room's page: its name and the people in it, the cursor, the panel slid in
   and out with its own cursor, the arrows of the help and the mark of the entry. */
#include "dc.h"
#include "font.h"

extern void tk_eff_change( PLAYER_WORK *w, Sint16 no ) ;	/* the model drawn */
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern int sprintf( char *s, const char *format, ... ) ;

Uint8 boad_set_ok ;	/* the panel is in */
static Float boad_x_pos ;	/* the panel's x */
extern Uint8 COM_R_No_1 ;
extern Sint8 net_cursor ;	/* the choice under the cursor */
extern Sint8 Cursor_ptr1 ;	/* the panel's choice */
extern Uint8 Shot_ptr ;
extern Uint8 Tournament_status ;	/* the entry's state */
extern Uint8 Tr_matching_chat ;
extern Sint16 CHAT_LOG_VIEW ;	/* the help shown */
extern Sint8 RoomInNo ;	/* the room chosen, on the page */
extern Uint8 PS_shot_flag ;

/* the room's name and the people in it */
void tk_eff_mv( PLAYER_WORK *w )
{
	char str[16] ;
	VEC3 pos[3] = {
		{ 250.0f, 40.0f, 858.0f }, { 433.0f, 40.0f, 858.0f }, { 460.0f, 40.0f, 858.0f },
	} ;

	font_scale_set( 0.75f ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( pos[0].x, pos[0].y, pos[0].z, RoomInfo[RoomInNo].name ) ;
	font_col_set( FONT_YELLOW ) ;
	sprintf( str, "%3d", RoomInfo[RoomInNo].people ) ;
	font_print( pos[1].x, pos[1].y, pos[1].z, str ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( pos[2].x, pos[2].y, pos[2].z, "l" ) ;
	font_scale_set( 1.0f ) ;
}

/* the cursor */
void net_vs_room01_mv( PLAYER_WORK *w )
{
	static Float floor_cursor_tbl[3][3] = {	/* the cursor's place and width on each choice */
		{ -140.0f, -105.0f, 1.0f }, { 170.0f, 100.0f, 1.0f }, { 115.0f, -105.0f, 0.8f },
	} ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.y = w->scale.z = 1.0f ;
		netInit_Cursor( w ) ;
	case 1 :
		w->pos.x = floor_cursor_tbl[net_cursor][0] ;
		w->pos.y = floor_cursor_tbl[net_cursor][1] ;
		w->scale.x = floor_cursor_tbl[net_cursor][2] ;
		if( Shot_ptr ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		tk_kettei_sub( w ) ;
		if( Shot_ptr == 0 ){
			w->routine_0 = 0 ;
			w->in_screen = 1 ;
		}
		break ;
	}
}

/* the panel, slid in on the lobby's menu and out again */
void net_vs_room02_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->in_screen = 0 ;
		w->routine_0 ++ ;
		w->pos.x = -280.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( COM_R_No_1 == 3 ){
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 2 :
		w->pos.x += 280.0f / 30.0f ;
		if( w->pos.x >= 0.0f ){
			w->pos.x = 0.0f ;
			boad_set_ok = 1 ;
			w->routine_0 ++ ;
		}
	case 3 :
		if( COM_R_No_1 == 11 ){
			w->routine_0 = 4 ;
			boad_set_ok = 0 ;
		}
		break ;
	case 4 :
		w->pos.x -= 280.0f / 30.0f ;
		if( w->pos.x <= -280.0f ){
			w->pos.x = -280.0f ;
			boad_set_ok = 0 ;
			w->routine_0 = 0 ;
		}
		if( COM_R_No_1 == 3 ){
			w->in_screen = 1 ;
			w->routine_0 = 2 ;
		}
		break ;
	}
	boad_x_pos = w->pos.x ;
}

/* the panel's cursor, moved with the panel */
void net_vs_room03_mv( PLAYER_WORK *w )
{
	static Float seaech_cursor_tbl[3][3] = {	/* the panel's cursor on each of its choices */
		{ -198.0f, -109.0f, 1.0f }, { -77.0f, -109.0f, 1.0f }, { -77.0f, -109.0f, 1.0f },
	} ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->in_screen = 0 ;
		w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
		w->pos.y = seaech_cursor_tbl[Cursor_ptr1][1] ;
		w->pos.z = 1.7f ;
		w->scale.x = 0.8f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		netInit_Cursor( w ) ;
	case 1 :
		if( boad_set_ok == 1 ){
			w->in_screen = 1 ;
			w->routine_0 ++ ;
			w->pos.x = *seaech_cursor_tbl[Cursor_ptr1] ;	/* the row's first, its x */
		}
		break ;
	case 2 :
		if( PS_shot_flag ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		else {
			tk_bright_sub( w ) ;
			w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
			break ;
		}
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		if( boad_set_ok == 0 ) w->routine_0 = 0 ;
		else {
			w->in_screen = 1 ;
			w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
		}
		break ;
	default :
		return ;
		break ;
	}
	w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
	w->pos.x += boad_x_pos ;
}

/* an arrow of the help, its model changed with the help shown */
void net_vs_room04_mv( PLAYER_WORK *w )
{
	Sint16 no ;

	if( w->dir == 0 ) no = 68 ;
	else no = 176 ;
	switch( w->type ){
	case 0 :
		break ;
	case 1 :
		if( 0 ) ;	/* left out of the build */
		if( Tr_matching_chat == 0 ){
			w->in_screen = 0 ;
			return ;
		}
		w->in_screen = 1 ;
		break ;
	default :
		return ;
		break ;
	}
	if( CHAT_LOG_VIEW != w->pl_no ){
		if( 1 ) w->pl_no = CHAT_LOG_VIEW ;	/* char_side: here the work's own number */
		else w->pl_no = CHAT_LOG_VIEW ;	/* left out of the build */
		tk_eff_change( w, no - ( CHAT_LOG_VIEW ? 1 : 0 ) ) ;
	}
}

/* the mark of the entry, shown while it is made */
void net_vs_room05_mv( PLAYER_WORK *w )
{
	if( Tournament_status != 1 ){
		w->in_screen = 0 ;
		w->routine_0 = 0 ;
	}
	else w->in_screen = 1 ;
}

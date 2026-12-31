/* The page of a lobby's rooms: their names, the people in each and whether it can be entered,
   with the cursor, the page's marks and its numbers. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void Dcon_Work_Init( void ) ;
extern void net_time_disp( void ) ;
extern int sprintf( char *s, const char *format, ... ) ;

extern Uint8 COM_R_No_2 ;
extern Sint8 net_cursor ;	/* the room under the cursor */
extern Uint8 Shot_ptr ;
extern Sint8 RoomPageMax ;	/* the last page */
extern Sint8 RoomPageNo ;	/* the page shown */
extern Sint8 RoomDispCount ;	/* the rooms known on the page */

static void net_vs_room_obj01_mv( PLAYER_WORK *w ) ;
static void net_vs_room_obj02_mv( PLAYER_WORK *w ) ;
static void net_vs_room_obj03_mv( PLAYER_WORK *w ) ;
static void net_vs_room_obj04_mv( PLAYER_WORK *w ) ;
static void net_vs_room_obj05_mv( PLAYER_WORK *w ) ;

static Float room_page_pos_tbl[5] = { 78.0f, 123.0f, 168.0f, 213.0f, 258.0f } ;	/* the page mark's x, by the page */
static Float room_page_pos_tbl2[5] = { 78.0f, 123.0f, 168.0f, 213.0f, 258.0f } ;	/* the pages' numbers' x */
Float net_room_open_pos[3] = { 168.0f, -154.0f, 638.0f } ;	/* the mark of a room that can be entered */
Float net_rooms_dummy[12] = {	/* not read */
	5.8379f, 9.1622f, -18.712f, 9.03f, 9.1622f, -18.712f,
	12.242f, 9.1622f, -18.712f, 15.43f, 9.1622f, -18.712f,
} ;
static VEC3 room_cursor_tbl[10] = {	/* the cursor's place on each room */
	{ 3.0f, 132.5f, 638.0f }, { 3.0f, 101.0f, 638.0f }, { 3.0f, 69.5f, 638.0f },
	{ 3.0f, 37.0f, 638.0f }, { 3.0f, 6.0f, 638.0f }, { 3.0f, -25.0f, 638.0f },
	{ 3.0f, -56.5f, 638.0f }, { 3.0f, -88.0f, 638.0f }, { 3.0f, -120.0f, 638.0f },
	{ 3.0f, -152.5f, 638.0f },
} ;
static char *sonota_tbl = "êl" ;
static char *marubatsu_tbl[2] = { "Åõ", "Å~" } ;	/* a room open, and full */

void net_vs_room_obj_init( void )
{
	Dcon_Work_Init() ;
}

/* the page put up */
void net_vs_room_obj( void )
{
	PLAYER_WORK *w ;
	int i ;

	tk_bg_set() ;
	tk_eff_set( 1, 16, net_vs_room_obj03_mv ) ;
	tk_eff_set( 1, 160, tk_eff_dummy ) ;
	tk_eff_set( 1, 26, net_vs_room_obj01_mv ) ;
	tk_eff_set( 1, 56, net_vs_room_obj02_mv ) ;
	tk_eff_set( 1, 61, net_vs_room_obj04_mv ) ;
	for( i = 0 ; i < 5 ; i ++ ){
		w = tk_eff_set( 1, 60, net_vs_room_obj05_mv ) ;
		w->pl_no = i ;	/* char_side: here the work's own number */
	}
	net_time_disp() ;
}

/* the mark of a room that can be entered */
static void net_vs_room_obj01_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 0.8f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = net_room_open_pos[0] ;
		w->pos.y = net_room_open_pos[1] ;
		netInit_Cursor( w ) ;
	case 1 :
		if( RoomInfo[net_cursor].state == 3 && COM_R_No_2 == 3 ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		tk_bright_sub( w ) ;
		break ;
	}
}

/* the cursor */
static void net_vs_room_obj02_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.03f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->in_screen = 1 ;
		netInit_Cursor( w ) ;
	case 1 :
		tk_bright_sub( w ) ;
		if( COM_R_No_2 >= 3 && COM_R_No_2 <= 6 ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		w->pos.x = room_cursor_tbl[net_cursor].x ;
		w->pos.y = room_cursor_tbl[net_cursor].y ;
		if( Shot_ptr ){
			w->routine_0 = 2 ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 2 :
		if( Shot_ptr == 0 ) w->routine_0 = 0 ;
		else tk_kettei_sub( w ) ;
		break ;
	}
}

/* the rooms' names, the people in each and whether it can be entered */
static void net_vs_room_obj03_mv( PLAYER_WORK *w )
{
	register Sint8 n ;
	register Uint8 i ;
	char str[16] ;
	char **mes ;

	if( RoomDispCount >= 10 ) n = 10 ;
	else n = RoomDispCount ;
	font_zoom_set( 1.0f, 1.0f ) ;
	mes = &sonota_tbl ;
	for( i = 0 ; i < n ; i ++ ){
		font_col_set( FONT_WHITE ) ;
		font_print( 35.0f, 96.0f + i * 31.5f, 858.0f, RoomInfo[i].name ) ;
		font_col_set( 23 ) ;
		sprintf( str, "%3d", RoomInfo[i].people ) ;
		font_print( 278.0f, 96.0f + i * 31.5f, 858.0f, str ) ;
		font_col_set( FONT_WHITE ) ;
		font_print( 315.0f, 96.0f + i * 31.5f, 858.0f, *mes ) ;
		if( RoomInfo[i].state == 3 ){
			font_col_set( 22 ) ;
			font_print( 340.0f, 96.0f + i * 31.5f, 858.0f, marubatsu_tbl[0] ) ;
		}
		else {
			font_col_set( 5 ) ;
			font_print( 340.0f, 96.0f + i * 31.5f, 858.0f, marubatsu_tbl[1] ) ;
		}
	}
}

/* the mark of the page shown */
static void net_vs_room_obj04_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.y = 50.0f ;
		netInit_Cursor( w ) ;
	case 1 :
		if( COM_R_No_2 == 3 ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		w->pos.x = room_page_pos_tbl[RoomPageNo] ;
		tk_bright_sub( w ) ;
		break ;
	}
}

/* a page's number, shown while the page is there */
static void net_vs_room_obj05_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.x = room_page_pos_tbl2[w->pl_no] ;
		w->pos.y = 25.0f ;
		netInit_Cursor( w ) ;
	case 1 :
		if( w->pl_no <= RoomPageMax && COM_R_No_2 == 3 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	}
}

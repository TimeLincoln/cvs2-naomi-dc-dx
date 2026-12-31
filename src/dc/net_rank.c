/* The network's rankings: the choice of a ranking, then its page with the player's own place and
   record and five ranked players at a time, and the cursors on both. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_lever_ck( Uint8 *p, Uint8 max, Uint8 mode ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_time_disp( void ) ;
extern Sint32 Task_bar_ck( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern void nwReq_TopRankingSuu( Uint8 no ) ;
extern void nwReq_TopRankingData( Uint16 page ) ;
extern void font_zoom_set( Float x, Float y ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern void *memset( void *s, int c, unsigned long n ) ;

extern Uint8 top_rank_suu ;	/* the rankings */
extern Uint8 top_rank_now ;	/* the one asked for */
extern char net_rank_name[10][64] ;	/* their names */
extern char net_rank_page[5][768] ;	/* a page's ranked players */
extern Uint16 top_ranker_suu ;	/* the players ranked */
extern Uint32 user_ranking2, user_ranking_total2 ;	/* the player's place, and the players */
extern Uint16 user_win2, user_lose2, user_draw2, user_invalid2, user_battle2, user_battle_point21 ;

Float net_rank_my_lines[13] = {	/* the lines of the player's own record */
	181.0f, 368.0f, 55.0f, 368.0f, 55.0f, 368.0f, 55.0f, 368.0f, 300.0f, 388.0f, 162.0f, 104.0f, 19.2f,
} ;
Float net_rank_text_pos[10] = { 40.0f, 100.0f, 40.0f, 136.0f, 24.0f, 200.0f, 40.0f, 250.0f, 40.0f, 300.0f } ;
Float dcursor_pos[5] = { 1.8f, 0.5f, 220.0f, 95.0f, 19.3f } ;	/* the list's cursor: its scale, x, first y and step */

static void tk_eff_mv( PLAYER_WORK *w ) ;
static void tk_eff_mv3( PLAYER_WORK *w ) ;

/* the rankings: -2 when the player goes back, -1 until then */
Sint32 nwSetMenu_DbRanking( NET_FILE *file )
{
	PLAYER_WORK *w ;
	int n ;

	switch( file->routine_0 ){
	case 0 :
		switch( file->routine_1 ){
		case 0 :
			tk_bg_set() ;
			w = tk_eff_set( 1, 0x97, tk_eff_mv ) ;
			w->ef_w = ( PLAYER_WORK * )file ;
			tk_eff_set( 1, 0xb6, tk_eff_dummy ) ;
			w = tk_eff_set( 1, 56, tk_eff_mv3 ) ;
			w->type = 0 ;
			w->ef_w = ( PLAYER_WORK * )file ;
			w = tk_eff_set( 1, 27, tk_eff_mv3 ) ;
			w->type = 1 ;
			w->ef_w = ( PLAYER_WORK * )file ;
			net_time_disp() ;
			memset( net_rank_page, 0, sizeof( net_rank_page ) ) ;
			if( top_rank_suu > 1 ){
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
				file->disp_page = 0 ;
				break ;
			}
			file->routine_1 ++ ;
			file->disp_page = 1 ;
			nwReq_TopRankingSuu( 0 ) ;
			break ;
		case 1 :
			file->routine_0 = 2 ;
			file->routine_1 = 0 ;
			nwReq_TopRankingData( 1 ) ;
			break ;
		}
		break ;
	case 1 :
		switch( file->routine_1 ){
		case 0 :
			if( Task_bar_ck() ) break ;
			tk_lever_ck( &file->sel_no, top_rank_suu - 1, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				file->routine_1 ++ ;
				file->mes_no = 1 ;
				nwReq_TopRankingSuu( file->sel_no ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				return -2 ;
			}
			break ;
		case 1 :
			file->routine_0 ++ ;
			file->routine_1 = 0 ;
			file->mes_no = 0 ;
			file->list_no = 0 ;
			file->ans_no = 0 ;
			file->disp_page = 1 ;
			nwReq_TopRankingData( 1 ) ;
			break ;
		}
		break ;
	case 2 :
		switch( file->routine_1 ){
		case 0 :
			if( !Task_bar_ck() ){
				tk_lever_ck( &file->ans_no, 3, SEL_LR_STOP ) ;
				if( tk_sw_on_ck( 0x1010 ) ){
					file->routine_1 ++ ;
					file->mes_no = 1 ;
					file->timer = 16 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
					n = ( top_ranker_suu - 1 ) / 5 ;
					switch( file->ans_no ){
					case 0 :
						if( file->list_no == 0 ) break ;
						file->list_no = 0 ;
						nwReq_TopRankingData( file->list_no * 5 + 1 ) ;
						break ;
					case 1 :
						if( file->list_no == 0 ) break ;
						file->list_no -- ;
						nwReq_TopRankingData( file->list_no * 5 + 1 ) ;
						break ;
					case 2 :
						if( file->list_no >= n ) break ;
						file->list_no ++ ;
						nwReq_TopRankingData( file->list_no * 5 + 1 ) ;
						break ;
					case 3 :
						if( file->list_no >= n ) break ;
						file->list_no = n ;
						nwReq_TopRankingData( file->list_no * 5 + 1 ) ;
						break ;
					}
				}
				else if( tk_sw_on_ck( KEY_MK ) ){
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
					if( top_rank_suu <= 1 ) return -2 ;
					file->routine_0 = 1 ;
					file->routine_1 = 0 ;
					file->disp_page = 0 ;
				}
			}
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->mes_no = 0 ;
			file->routine_1 = 0 ;
			break ;
		}
		break ;
	case 3 :
		break ;
	}
	return -1 ;
}

/* the rankings' names, or a ranking's page: its five players and the player's own record */
static void tk_eff_mv( PLAYER_WORK *w )
{
	static const Float pos_tbl[24] = {	/* the ranked players' lines, then the page's title */
		140.0f, 100.0f, 0.0f, 148.0f, 0.0f, 193.0f, 0.0f, 238.0f, 0.0f, 283.0f, 0.0f, 370.0f,
		140.0f, 65.0f, 40.0f, 100.0f, 40.0f, 150.0f, 40.0f, 200.0f, 40.0f, 250.0f, 40.0f, 300.0f,
	} ;
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	Uint8 num[32] ;
	Uint8 str[32] ;
	Uint8 len ;
	int i ;

	switch( file->disp_page ){
	case 0 :
		font_col_set( FONT_CYAN ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
		font_print( net_rank_text_pos[0], net_rank_text_pos[1], 858.0f, "ƒ‰ƒ“ƒLƒ“ƒO‘I‘ð" ) ;
		font_col_set( FONT_WHITE ) ;
		font_zoom_set( 0.8f, 0.8f ) ;
		for( i = 0 ; i < top_rank_suu ; i ++ ){
			font_print( 40.0f, 136.0f + ( Float )i * 19.2f, 858.0f, net_rank_name[i] ) ;
		}
		break ;
	case 1 :
		font_col_set( FONT_WHITE ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
		len = strlen( net_rank_name[top_rank_now] ) ;
		font_print( 320.0f - ( Float )( len * 12 / 2 ), pos_tbl[13], 858.0f, net_rank_name[top_rank_now] ) ;
		nwDispStr_Html( pos_tbl[0], pos_tbl[1], 858.0f, net_rank_page[0] ) ;
		nwDispStr_Html( pos_tbl[0], pos_tbl[3], 858.0f, net_rank_page[1] ) ;
		nwDispStr_Html( pos_tbl[0], pos_tbl[5], 858.0f, net_rank_page[2] ) ;
		nwDispStr_Html( pos_tbl[0], pos_tbl[7], 858.0f, net_rank_page[3] ) ;
		nwDispStr_Html( pos_tbl[0], pos_tbl[9], 858.0f, net_rank_page[4] ) ;
		font_col_set( FONT_WHITE ) ;
		font_zoom_set( 0.8f, 0.8f ) ;	/* columns below in characters of 19.2 dots, 24 at 0.8 */
		sprintf( ( char * )str, "%10u", user_ranking2 ) ;
		font_print( net_rank_my_lines[0] + 0.0f, net_rank_my_lines[1], 858.0f, ( char * )str ) ;
		font_col_set( FONT_WHITE ) ;
		font_print( net_rank_my_lines[0] + 19.2f * 5.0f, net_rank_my_lines[3], 858.0f, "ˆÊ^" ) ;
		sprintf( ( char * )str, "%10u", user_ranking_total2 ) ;
		font_print( net_rank_my_lines[0] + 19.2f * 7.0f, net_rank_my_lines[5], 858.0f, ( char * )str ) ;
		font_print( net_rank_my_lines[0] + 19.2f * 12.0f, net_rank_my_lines[7], 858.0f, "l’†" ) ;
		if( top_rank_now == 0 ){
			if( user_win2 + user_lose2 + user_draw2 < 100000U ){
				sprintf( ( char * )num, "%5d", ( Uint32 )( user_win2 + user_lose2 + user_draw2 ) ) ;
			}
			else strcpy( num, "99999" ) ;
			font_col_set( FONT_WHITE ) ;
			font_print( net_rank_my_lines[10] + 0.0f, net_rank_my_lines[9], 858.0f, ( char * )num ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( net_rank_my_lines[10] + 19.2f * 2.5f, net_rank_my_lines[9], 858.0f, "í" ) ;
			font_col_set( FONT_WHITE ) ;
			sprintf( ( char * )num, "%5d", user_win2 ) ;
			font_print( net_rank_my_lines[10] + 19.2f * 3.5f, net_rank_my_lines[9], 858.0f, ( char * )num ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( net_rank_my_lines[10] + 19.2f * 6.0f, net_rank_my_lines[9], 858.0f, "Ÿ" ) ;
			if( user_lose2 + user_draw2 < 100000U ){
				sprintf( ( char * )num, "%5d", ( Uint32 )( user_lose2 + user_draw2 ) ) ;
			}
			else strcpy( num, "99999" ) ;
			font_col_set( FONT_WHITE ) ;
			font_print( net_rank_my_lines[10] + 19.2f * 7.0f, net_rank_my_lines[9], 858.0f, ( char * )num ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( net_rank_my_lines[10] + 19.2f * 9.5f, net_rank_my_lines[9], 858.0f, "”s" ) ;
			font_col_set( FONT_WHITE ) ;
			sprintf( ( char * )num, "%5d", user_invalid2 ) ;
			font_print( net_rank_my_lines[10] + 19.2f * 10.5f, net_rank_my_lines[9], 858.0f, ( char * )num ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( net_rank_my_lines[10] + 19.2f * 13.0f, net_rank_my_lines[9], 858.0f, "–³Œø" ) ;
		}
		else {
			font_col_set( FONT_WHITE ) ;
			sprintf( ( char * )num, "%5d", user_battle_point21 ) ;
			font_print( net_rank_my_lines[11] + 19.2f * 3.5f, net_rank_my_lines[9], 858.0f, ( char * )num ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( net_rank_my_lines[11] + 19.2f * 6.0f, net_rank_my_lines[9], 858.0f, "‚o‚”‚“" ) ;
			font_col_set( FONT_WHITE ) ;
			sprintf( ( char * )num, "%5d", user_battle2 ) ;
			font_print( net_rank_my_lines[11] + 19.2f * 9.0f, net_rank_my_lines[9], 858.0f, ( char * )num ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( net_rank_my_lines[11] + 19.2f * 11.5f, net_rank_my_lines[9], 858.0f, "ŽQ‰Á" ) ;
			font_col_set( FONT_WHITE ) ;
			sprintf( ( char * )num, "%5d", user_invalid2 ) ;
			font_print( net_rank_my_lines[11] + 19.2f * 13.5f, net_rank_my_lines[9], 858.0f, ( char * )num ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( net_rank_my_lines[11] + 19.2f * 16.0f, net_rank_my_lines[9], 858.0f, "–³Œø" ) ;
		}
		break ;
	}
}

/* the cursor on the rankings (type 0) and on the page's keys (1) */
static void tk_eff_mv3( PLAYER_WORK *w )
{
	static const Float pos_tbl[6] = { -240.0f, -80.0f, 80.0f, 240.0f, -200.0f, 1.0f } ;	/* each key's x, their y and scale */
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	if( w->type == 0 ){
		if( file->disp_page == 0 ){
			w->in_screen = 1 ;
			w->scale.x = dcursor_pos[0] ;
			w->scale.y = dcursor_pos[1] ;
			w->pos.x = dcursor_pos[2] ;
			w->pos.y = dcursor_pos[3] - ( Float )file->sel_no * dcursor_pos[4] ;
		}
		else w->in_screen = 0 ;
	}
	else if( file->disp_page == 1 ){
		w->in_screen = 1 ;
		w->scale.x = 1.0f ;
		w->pos.x = pos_tbl[file->ans_no] ;
		w->pos.y = pos_tbl[4] ;
		w->scale.y = pos_tbl[5] ;
	}
	else w->in_screen = 0 ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->draw_type |= OBJ_SCALE ;
		netInit_Cursor( w ) ;
	case 1 :
		if( file->mes_no ){
			w->routine_1 ++ ;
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

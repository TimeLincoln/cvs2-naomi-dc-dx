/* The network's help: sixteen topics, each a page or more of models, and the server's own topics
   as text, with the marks that show more pages, and the question that ends it. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_change( PLAYER_WORK *w, Sint16 no ) ;	/* the model drawn */
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern Sint8 tk_lever_ck( Uint8 *p, Uint8 a, int b ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Dcon_Work_Init( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_time_disp( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern void net_char_load( Uint8 no ) ;
extern void font_zoom_set( Float x, Float y ) ;

extern Uint8 COM_R_No_0 ;
extern Uint8 reguration_read_num ;	/* the server's topics */
extern char net_topic_title[10][128] ;	/* their titles */
extern char net_topic_text[10][768] ;	/* their texts */
extern Uint8 dialog_signal ;

/* each topic's pages: their count, then their models */
static const Sint16 pages_00[] = { 1, 29 } ;
static const Sint16 pages_01[] = { 1, 30 } ;
static const Sint16 pages_02[] = { 2, 31, 32 } ;
static const Sint16 pages_03[] = { 1, 7 } ;
static const Sint16 pages_04[] = { 1, 28 } ;
static const Sint16 pages_05[] = { 1, 9 } ;
static const Sint16 pages_06[] = { 3, 0, 11, 12 } ;
static const Sint16 pages_07[] = { 1, 13 } ;
static const Sint16 pages_08[] = { 1, 14 } ;
static const Sint16 pages_09[] = { 1, 15 } ;
static const Sint16 pages_10[] = { 4, 16, 17, 18, 19 } ;
static const Sint16 pages_11[] = { 1, 20 } ;
static const Sint16 pages_12[] = { 1, 21 } ;
static const Sint16 pages_13[] = { 2, 22, 23 } ;
static const Sint16 pages_14[] = { 1, 24 } ;
static const Sint16 pages_15[] = { 1, 25 } ;

Float kiyaku_cursor_pos[17] = {	/* the cursor's y on each topic */
	84.0f, 58.0f, 32.0f, -20.0f, -46.0f, -72.0f, -98.0f, -124.0f,
	84.0f, 58.0f, 32.0f, 6.0f, -20.0f, -46.0f, -72.0f, -98.0f, -124.0f,
} ;
Float kiyaku_cursor_pos2[10] = {	/* and on each of the server's */
	109.0f, 85.0f, 61.0f, 37.0f, 13.0f, -11.0f, -35.0f, -59.0f, -83.0f, -107.0f,
} ;
Sint16 kiyaku_tbl[17] = { 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3 } ;	/* the list's model for each */
const Sint16 *sub_kiyaku_tbl[17] = {
	pages_00, pages_01, pages_02, pages_03, pages_04, pages_05, pages_06, pages_07,
	pages_08, pages_09, pages_10, pages_11, pages_12, pages_13, pages_14, pages_15, pages_15,
} ;
char help_exit_str[24] = "PRESS B BUTTON TO EXIT" ;
Float kiyaku_pos[8] = { 100.0f, 94.0f, 540.0f, 65.0f, 1.0f, 1.0f, 0.0f, 0.0f } ;	/* the server's topics' place */
Float yajirusi_pos[10] = {	/* the marks' places */
	296.0f, 355.0f, 296.0f, 85.0f, 296.0f, 52.0f, 296.0f, 400.0f, 370.0f, 418.0f,
} ;
Float agree_cursor_pos[4] = { -148.0f, 148.0f, -180.0f, 1.0f } ;	/* the question's cursor: its x for each answer, its y and scale */

static void tk_eff_mv( PLAYER_WORK *w ) ;
static void tk_eff_waku( PLAYER_WORK *w ) ;
static void tk_eff0_mv( PLAYER_WORK *w ) ;
static void tk_eff1_mv( PLAYER_WORK *w ) ;
static void tk_eff2_mv( PLAYER_WORK *w ) ;
static void tk_eff_cursor1_mv( PLAYER_WORK *w ) ;
static void tk_eff3_mv( PLAYER_WORK *w ) ;
void To_Regulation_Exit( NET_FILE *file, Uint8 end ) ;

/* the help's works put up */
void nwSetChar_RulesAndRegulation( NET_FILE *file )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	if( !file->mode ){
		file->disp_page = 0 ;
		file->disp_kind = 0 ;
		w = tk_eff_set( 6, 2, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->type = 0 ;
		w->in_screen = 1 ;
		w = tk_eff_set( 6, 2, tk_eff1_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->type = 0 ;
		w->in_screen = 0 ;
	}
	else {
		file->routine_1 = 2 ;
		file->routine_2 = 0 ;
		file->disp_page = 0 ;
		file->disp_kind = 2 ;
		w = tk_eff_set( 6, 5, tk_eff2_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->in_screen = 1 ;
		w = tk_eff_set( 6, 34, tk_eff2_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->in_screen = 1 ;
	}
	w = tk_eff_set( 6, 4, tk_eff_waku ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w->type = 0 ;
	w->in_screen = 1 ;
	w = tk_eff_set( 6, 2, tk_eff_mv ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w->type = 0 ;
	w->in_screen = 0 ;
	w = tk_eff_set( 6, 39, tk_eff3_mv ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w->type = 0 ;
	w->in_screen = 0 ;
	if( reguration_read_num ){
		w = tk_eff_set( 6, 33, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->in_screen = 0 ;
		w->type = 1 ;
	}
	w = tk_eff_set( 6, 1, tk_eff_cursor1_mv ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	net_time_disp() ;
}

/* the screen faded out, its textures loaded and the works put up */
static void entry_init( NET_FILE *file )
{
	switch( file->routine_1 ){
	case 0 :
		file->routine_1 ++ ;
		file->timer = 20 ;
		if( COM_R_No_0 != 3 ) break ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 1 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		file->routine_1 ++ ;
		Dcon_Work_Init() ;
		net_char_load( 4 ) ;
		break ;
	case 2 :
		file->routine_0 ++ ;
		file->routine_1 = 0 ;
		nwSetChar_RulesAndRegulation( file ) ;
		if( COM_R_No_0 != 3 ) screen_fade_set( -1, 60, SCREEN_FADE_IN ) ;
		else screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	}
}

/* the topics: one chosen, its pages turned, and the server's topics read */
static void entry_move( NET_FILE *file )
{
	const Sint16 *p ;
	Uint8 n ;

	switch( file->routine_1 ){
	case 0 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			file->mes_no = 0 ;
			file->disp_page = 0 ;
			file->disp_kind = 0 ;
			break ;
		case 1 :
			if( tk_sw_on_ck( 0x1010 ) ){
				file->routine_2 ++ ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				file->routine_0 = 2 ;
				if( 0 ) break ;	/* left out of the build */
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			else if( tk_lever_ck( &file->list_no, !reguration_read_num ? 15 : 16, SEL_UD_STOP ) ) file->mes_no = 1 ;
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			if( file->list_no != 16 ){
				file->routine_1 ++ ;
				file->routine_2 = 0 ;
				file->disp_page = 1 ;
				file->disp_kind = 1 ;
				p = sub_kiyaku_tbl[file->list_no] ;
				file->sel_no = *p ;
				file->ans_no = 0 ;
			}
			else {
				file->routine_1 = 2 ;
				file->routine_2 = 0 ;
				file->disp_page = 0 ;
				file->disp_kind = 2 ;
			}
			break ;
		}
		break ;
	case 1 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			p = sub_kiyaku_tbl[file->list_no] ;
			file->sel_no = *p ;
			file->mes_no = 1 ;
			file->ans_no = 0 ;
			break ;
		case 1 :
			if( tk_sw_on_ck( KEY_MK ) ){
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			else if( tk_lever_ck( &file->ans_no, file->sel_no - 1, SEL_UD_STOP ) ) file->mes_no = 1 ;
			break ;
		}
		break ;
	case 2 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			file->sel_no = 0 ;
			file->ans_no = 0 ;
			file->disp_page = 0 ;
			break ;
		case 1 :
			if( tk_sw_on_ck( 0x1010 ) ){
				file->routine_2 ++ ;
				file->disp_page = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				if( !file->mode ){
					file->routine_0 = 1 ;
					file->routine_1 = 0 ;
					file->routine_2 = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
			}
			else {
				if( 0 ) file->mes_no = 1 ;	/* left out of the build */
				if( !file->mode ) n = reguration_read_num - 1 ;
				else n = reguration_read_num ;
				if( tk_lever_ck( &file->sel_no, n, SEL_UD_STOP ) ){
					if( reguration_read_num == file->sel_no ){
						file->routine_2 = 3 ;
						file->disp_kind = 3 ;
						file->ans_no = 1 ;
					}
				}
			}
			break ;
		case 2 :
			if( tk_sw_on_ck( KEY_MK ) ){
				file->routine_2 = 1 ;
				file->disp_page = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			if( tk_lever_ck( &file->sel_no, reguration_read_num, SEL_UD_STOP ) ){
				if( tk_sw_on_ck( KEY_UP ) ){
					file->routine_2 = 1 ;
					file->disp_kind = 2 ;
					file->sel_no = reguration_read_num - 1 ;
				}
			}
			else if( tk_sw_on_ck( 0x1010 ) ){
				file->mes_no = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				file->routine_2 = !file->ans_no ? 4 : 5 ;
				file->routine_3 = 0 ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				if( !file->ans_no ){
					file->ans_no = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
			}
			else tk_lever_ck( &file->ans_no, 1, SEL_LR_STOP ) ;
			break ;
		case 4 :	/* the question asked: back to the topics, or saved */
			switch( file->routine_3 ){
			case 0 :
				file->routine_3 ++ ;
				file->timer = 16 ;
				break ;
			case 1 :
				file->timer -- ;
				if( file->timer < 0 ){
					file->routine_3 ++ ;
					file->mes_no = 0 ;
					file->yes_no = 1 ;
					file->timer = 32 ;
					tk_disp_dialog2( 25, &file->yes_no ) ;
				}
				break ;
			case 2 :
				file->timer -- ;
				if( file->timer < 0 ) file->routine_3 ++ ;
				break ;
			case 3 :
				tk_lever_ck( &file->yes_no, 1, SEL_UD_STOP ) ;
				if( tk_sw_on_ck( 0x1010 ) ){
					dialog_signal = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
					if( !file->yes_no ){
						file->routine_3 ++ ;
						file->timer = 16 ;
					}
					else {
						file->routine_3 = 6 ;
						file->timer = 16 ;
					}
				}
				else if( tk_sw_on_ck( KEY_MK ) ){
					file->routine_3 = 6 ;
					file->timer = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
				break ;
			case 4 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				To_Regulation_Exit( file, 0 ) ;
				return ;
			case 5 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				To_Regulation_Exit( file, 0 ) ;
				break ;
			case 6 :
				if( 0 ) Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;	/* left out of the build */
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				file->routine_2 = 3 ;
				tk_erase_dialog( 25 ) ;
				break ;
			}
			break ;
		case 5 :
			switch( file->routine_3 ){
			case 0 :
				file->routine_3 ++ ;
				file->timer = 16 ;
				break ;
			case 1 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				file->routine_3 ++ ;
				file->mes_no = 0 ;
				file->yes_no = 1 ;
				file->timer = 32 ;
				tk_disp_dialog2( 38, &file->yes_no ) ;
				break ;
			case 2 :
				file->timer -- ;
				if( file->timer < 0 ) file->routine_3 ++ ;
				break ;
			case 3 :
				tk_lever_ck( &file->yes_no, 1, SEL_UD_STOP ) ;
				if( tk_sw_on_ck( 0x1010 ) ){
					file->routine_3 ++ ;
					file->timer = 16 ;
					dialog_signal = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				}
				else if( tk_sw_on_ck( KEY_MK ) ){
					file->routine_2 = 3 ;
					tk_erase_dialog( 38 ) ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
				break ;
			case 4 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				if( !file->yes_no ){
					file->routine_3 ++ ;
					file->timer = 16 ;
				}
				else {
					file->routine_2 = 3 ;
					tk_erase_dialog( 38 ) ;
				}
				break ;
			case 5 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				To_Regulation_Exit( file, 1 ) ;
				break ;
			}
			break ;
		}
		break ;
	}
}

/* the screen faded out at the end */
static void entry_exit( NET_FILE *file )
{
	switch( file->routine_1 ){
	case 0 :
		if( COM_R_No_0 != 3 ){
			file->routine_1 = 1 ;
			file->timer = 40 ;
			screen_fade_set( -1, 40, SCREEN_FADE_OUT ) ;
			break ;
		}
		file->routine_1 = 2 ;
		break ;
	case 1 :
		if( -- file->timer ) break ;
		file->routine_1 = 2 ;
		Dcon_Work_Init() ;
	case 2 :
		file->routine_0 = 3 ;
		break ;
	}
}

/* the step it ends with */
void To_Regulation_Exit( NET_FILE *file, Uint8 end )
{
	switch( end ){
	case 0 :
		file->routine_0 = 3 ;
		break ;
	case 1 :
		file->routine_0 = 4 ;
		break ;
	}
}

/* the help: 0 or 1 at its end, -1 until then */
Sint16 nwSetMenu_RulesAndRegulation( NET_FILE *file )
{
	switch( file->routine_0 ){
	case 0 :
		entry_init( file ) ;
		break ;
	case 1 :
		entry_move( file ) ;
		break ;
	case 2 :
		entry_exit( file ) ;
		break ;
	case 3 :
		return 0 ;
	case 4 :
		return 1 ;
	}
	return -1 ;
}

/* the server's topics' texts, and the marks */
static void tk_eff_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	char buf[32] ;
	int i ;

	if( file->disp_kind == 2 || file->disp_kind == 3 ){
		if( file->disp_page == 0 ){
			for( i = 0 ; i < reguration_read_num ; i ++ ){
				nwDispStr_Html( kiyaku_pos[0], kiyaku_pos[1] + ( Float )( i * 24 ), 858.0f, net_topic_title[i] ) ;
			}
		}
		else nwDispStr_Html( kiyaku_pos[0], kiyaku_pos[1], 858.0f, net_topic_text[file->sel_no] ) ;
	}
	if( 0 ) font_col_set( 4 ) ;	/* left out of the build */
	font_col_set( 4 ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	if( !file->disp_page ){
		if( !file->disp_kind ){
			if( file->list_no <= 7 ) font_print( yajirusi_pos[0], yajirusi_pos[1], 858.0f, "¥" ) ;
			else font_print( yajirusi_pos[2], yajirusi_pos[3], 858.0f, "£" ) ;
		}
	}
	else if( file->disp_kind == 1 ){
		if( file->ans_no ) font_print( yajirusi_pos[4], yajirusi_pos[5], 858.0f, "£" ) ;
		if( file->ans_no + 1 < file->sel_no ) font_print( yajirusi_pos[6], yajirusi_pos[7], 858.0f, "¥" ) ;
	}
}

/* the title: the topics' or a topic's */
static void tk_eff_waku( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = file->disp_page ;
	case 1 :
		if( w->timer0 == file->disp_page ) break ;
		w->timer0 = file->disp_page ;
		switch( file->disp_page ){
		case 0 :
			tk_eff_change( w, 4 ) ;
			break ;
		case 1 :
			tk_eff_change( w, 6 ) ;
			break ;
		}
		break ;
	}
}

/* the list of topics (type 0), and the server's (1) */
static void tk_eff0_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	case 1 :
		w->in_screen = 0 ;
		if( file->disp_kind ) break ;
		w->in_screen = 1 ;
		if( !w->type ){
			if( !file->mes_no ) break ;
			file->mes_no = 0 ;
			tk_eff_change( w, kiyaku_tbl[file->list_no] ) ;
		}
		else if( reguration_read_num && file->list_no >= 8 ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		break ;
	}
}

/* a topic's page */
static void tk_eff1_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	const Sint16 *p ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	case 1 :
		w->in_screen = 0 ;
		if( file->disp_kind != 1 || !file->mes_no ) break ;
		w->routine_0 ++ ;
		file->mes_no = 0 ;
		p = sub_kiyaku_tbl[file->list_no] ;
		tk_eff_change( w, p[file->ans_no + 1] ) ;
		break ;
	case 2 :
		if( file->disp_kind == 1 ){
			w->in_screen = 1 ;
			if( !file->mes_no ) break ;
			file->mes_no = 0 ;
			p = sub_kiyaku_tbl[file->list_no] ;
			tk_eff_change( w, p[file->ans_no + 1] ) ;
		}
		else {
			w->routine_0 = 1 ;
			w->in_screen = 0 ;
		}
		break ;
	}
}

/* the server's topics' frames */
static void tk_eff2_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( file->disp_page ){
	case 0 :
		w->in_screen = 1 ;
		break ;
	case 1 :
		w->in_screen = 0 ;
		break ;
	}
}

/* the cursor, and the question's */
static void tk_eff_cursor1_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	Float s ;	/* its size, the same both ways */

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.x = 0.0f ;
		w->draw_type |= OBJ_SCALE ;
		s = 1.0f ;
		w->scale.x = s ;
		w->scale.y = s ;
		netInit_Cursor( w ) ;
	case 1 :
		if( file->disp_kind == 3 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
			w->pos.z = 0.05f ;
			netInit_Cursor( w ) ;
			tk_eff_change( w, 26 ) ;
			break ;
		}
		if( !file->disp_page ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		tk_bright_sub( w ) ;
		if( !file->disp_kind ) w->pos.y = kiyaku_cursor_pos[file->list_no] ;
		else w->pos.y = kiyaku_cursor_pos2[file->sel_no] ;
		break ;
	case 2 :
		if( file->disp_kind != 3 ){
			w->routine_0 = 0 ;
			w->in_screen = 0 ;
			w->pos.z = -0.1f ;
			tk_eff_change( w, 1 ) ;
			break ;
		}
		if( !file->mes_no ){
			w->in_screen = 1 ;
			tk_bright_sub( w ) ;
			w->pos.x = agree_cursor_pos[file->ans_no] ;
			w->pos.y = agree_cursor_pos[2] ;
			w->scale.x = agree_cursor_pos[3] ;
			break ;
		}
		w->routine_0 ++ ;
		netInit_Cursor( w ) ;
		break ;
	case 3 :
		if( !file->mes_no ){
			w->routine_0 = 2 ;
			netInit_Cursor( w ) ;
		}
		else tk_kettei_sub( w ) ;
		break ;
	}
}

/* the B button's mark */
static void tk_eff3_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( file->disp_page ){
	case 0 :
		if( !file->mode ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		w->pos.x = 170.0f ;
		w->pos.y = -139.0f ;
		w->pos.z = 0.15f ;
		break ;
	case 1 :
		w->in_screen = 1 ;
		w->pos.x = 180.0f ;
		w->pos.y = -189.0f ;
		w->pos.z = 0.15f ;
		break ;
	}
}

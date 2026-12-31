/* The modem's settings: the dial type, whether an outside line is dialled first and its number,
   chosen on a list, and kept on the memory card. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;

extern void tk_eff_change( PLAYER_WORK *w, Sint16 no ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_lever_ck( Uint8 *p, Uint8 max, Uint8 mode ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void kbdExecServer( void ) ;
extern void Dcon_Work_Init( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kb_input_init( int x, int y, char *str, int max, int kind ) ;
extern Sint32 kb_input_sub( void ) ;
extern void tk_sw_set( void ) ;
extern void pdKbdInit( void ) ;
extern void netfile_save_sub_init( void ) ;
extern int netfile_save_sub( Sint8 slot, Sint8 port ) ;
extern void font_zoom_set( Float x, Float y ) ;

static char net_outside_buf[5] ;	/* the outside line's number, typed */
extern Sint8 net_outside_flag ;	/* an outside line is dialled first */
extern char net_outside_no[] ;	/* its number */
extern Sint8 DialType ;	/* the dial type: 0 tone, 1 pulse */
extern Uint8 kbd_act_flag ;	/* the keyboard is open */
extern Uint8 net_mdm_loaded ;	/* the modem's settings were read from the memory card */
extern Uint8 net_sys_port, net_sys_slot ;	/* the port and the place of the system file */

static void tk_eff_mv( PLAYER_WORK *w ) ;
static void tk_eff_mv1( PLAYER_WORK *w ) ;
void tk_eff_cursor( PLAYER_WORK *w ) ;

/* the modem's settings: 0 when set, -2 when left, -1 until then */
Sint16 nwSetMenu_ModemSetting( NET_FILE *file )
{
	static char *help_str[3][2] = {
		{ "使用されている電話の種類を設定します。", "　" },
		{ "外線発信番号を設定します。", "必要な数字か記号を入力してください。" },
		{ "この設定で登録します。", "　" },
	} ;
	static char **help[3] = { help_str[0], help_str[1], help_str[2] } ;
	static Float num_pos[2] = { 380.0f, 177.0f } ;
	char buf[80] ;
	PLAYER_WORK *w ;
	char **str ;
	int ret ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		Dcon_Work_Init() ;
		pdKbdInit() ;
		memset( net_outside_buf, 0, 5 ) ;
		memcpy( net_outside_buf, net_outside_no, 5 ) ;
		file->ans_no = DialType ;
		file->outside_ans = ( net_outside_flag + 1 ) & 1 ;
		file->timer = 20 ;
		screen_fade_set( -1, 20, SCREEN_FADE_IN ) ;
		tk_bg_set() ;
		tk_eff_set( 3, 22, tk_eff_mv ) ;
		w = tk_eff_set( 5, 23, tk_eff_mv ) ;
		w->pos.z = 0.1f ;
		w = tk_eff_set( 3, 26, tk_eff_cursor ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->type = 0 ;
		w = tk_eff_set( 3, 28, tk_eff_cursor ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->type = 1 ;
		w->pos.z = 0.5f ;
		w = tk_eff_set( 3, file->ans_no + 30, tk_eff_mv1 ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->type = 0 ;
		w->timer0 = file->ans_no ;
		w->pos.z = 0.2f ;
		w = tk_eff_set( 3, file->outside_ans + 32, tk_eff_mv1 ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->type = 1 ;
		w->timer0 = file->outside_ans ;
		w->pos.z = 0.2f ;
		break ;
	case 1 :
		tk_sw_set() ;
		kbdExecServer() ;
		switch( file->routine_1 ){
		case 0 :
			if( -- file->timer ) break ;
			file->routine_1 ++ ;
			file->routine_2 = file->routine_3 = 0 ;
		case 1 :	/* the list */
			switch( file->routine_2 ){
			case 0 :
				tk_lever_ck( &file->list_no, 2, SEL_UD_STOP ) ;
				if( tk_sw_on_ck( 0x1010 ) ){
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
					file->routine_2 ++ ;
					file->timer = 16 ;
					file->mes_no = 1 ;
				}
				else if( tk_sw_on_ck( KEY_MK ) ){
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
					file->routine_0 = 3 ;
					file->routine_1 = 0 ;
					file->routine_2 = 0 ;
				}
				break ;
			case 1 :
				file->timer -- ;
				if( file->timer < 0 ){
					file->routine_2 ++ ;
					file->mes_no = 0 ;
				}
				break ;
			case 2 :
				switch( file->list_no ){
				case 0 :
					file->disp_page = 1 ;
					file->sel_no = file->ans_no ;
					file->routine_1 = 2 ;
					file->routine_2 = 0 ;
					break ;
				case 1 :
					file->disp_page = 1 ;
					file->sel_no = file->outside_ans ;
					file->routine_1 = 2 ;
					file->routine_2 = 0 ;
					break ;
				case 2 :
					file->routine_0 = 2 ;
					file->routine_1 = 0 ;
					file->routine_2 = 0 ;
					break ;
				}
				break ;
			}
			break ;
		case 2 :	/* a setting's choice */
			switch( file->routine_2 ){
			case 0 :
				tk_lever_ck( &file->sel_no, 1, SEL_LR_STOP ) ;
				if( tk_sw_on_ck( 0x1010 ) ){
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
					file->routine_2 ++ ;
					file->timer = 16 ;
					file->disp_kind = 1 ;
				}
				else if( tk_sw_on_ck( KEY_MK ) ){
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
					file->disp_page = 0 ;
					file->routine_0 = 1 ;
					file->routine_1 = 1 ;
					file->routine_2 = 0 ;
				}
				break ;
			case 1 :
				file->timer -- ;
				if( file->timer < 0 ){
					file->routine_2 ++ ;
					file->disp_kind = 0 ;
				}
				break ;
			case 2 :
				if( !file->list_no ) file->ans_no = file->sel_no ;
				else file->outside_ans = file->sel_no ;
				if( file->list_no == 1 && !file->sel_no ){
					file->routine_2 ++ ;
					kb_input_init( 0, 0, net_outside_buf, 4, 7 ) ;
					kb_input_sub() ;
				}
				else {
					file->disp_page = 0 ;
					file->routine_0 = 1 ;
					file->routine_1 = 1 ;
					file->routine_2 = 0 ;
				}
				break ;
			case 3 :	/* the outside line's number typed */
				ret = kb_input_sub() ;
				if( ret == 1 ){
					file->disp_page = 0 ;
					file->routine_1 = 1 ;
					file->routine_2 = 1 ;
					file->routine_2 = 0 ;
				}
				else if( ret == -1 ){
					file->disp_page = 0 ;
					file->routine_1 = 1 ;
					file->routine_2 = 1 ;
					file->routine_2 = 0 ;
				}
				break ;
			}
			break ;
		}
		break ;
	case 2 :	/* kept */
		switch( file->routine_1 ){
		case 0 :
			if( !net_mdm_loaded ){
				file->routine_1 = 2 ;
				memcpy( net_outside_no, net_outside_buf, 5 ) ;
				DialType = file->ans_no ;
				net_outside_flag = ( file->outside_ans + 1 ) & 1 ;
			}
			else {
				file->routine_1 ++ ;
				netfile_save_sub_init() ;
				memcpy( CS_outside_number, net_outside_buf, 5 ) ;
				CS_tone_pulse = file->ans_no ;
				CS_outside_flag = ( file->outside_ans + 1 ) & 1 ;
			}
			break ;
		case 1 :
			if( !( ret = netfile_save_sub( net_sys_port, net_sys_slot ) ) ) break ;
			file->routine_1 ++ ;
			if( ret < 0 ) break ;
			memcpy( net_outside_no, net_outside_buf, 5 ) ;
			DialType = file->ans_no ;
			net_outside_flag = ( file->outside_ans + 1 ) & 1 ;
			break ;
		case 2 :
			file->routine_1 ++ ;
			file->timer = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 3 :
			if( -- file->timer ) break ;
			file->routine_1 ++ ;
			Dcon_Work_Init() ;
		case 4 :
			return 0 ;
		}
		break ;
	case 3 :	/* left */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 = 1 ;
			file->timer = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 1 :
			if( -- file->timer ) break ;
			file->routine_1 = 2 ;
			Dcon_Work_Init() ;
		case 2 :
			return -2 ;
		}
		break ;
	}
	font_col_set( FONT_GREY ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	font_print( num_pos[0], num_pos[1], 858.0f, net_outside_buf ) ;
	if( !kbd_act_flag ){
		font_col_set( FONT_WHITE ) ;
		font_zoom_set( 0.8f, 0.8f ) ;
		str = help[file->list_no] ;
		strcpy( buf, str[0] ) ;
		font_print( ( Float )( 320 - ( Sint32 )strlen( buf ) / 2 * 10 ), 402.0f, 858.0f, buf ) ;
		strcpy( buf, str[1] ) ;
		font_print( ( Float )( 320 - ( Sint32 )strlen( buf ) / 2 * 10 ), 430.0f, 858.0f, buf ) ;
	}
	return -1 ;
}

/* a model that only stands */
static void tk_eff_mv( PLAYER_WORK *w )
{
}

/* a setting's value: the dial type's (type 0) or the outside line's (1) */
static void tk_eff_mv1( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1 :
		if( !w->type ){
			if( w->timer0 != file->ans_no ){
				w->timer0 = file->ans_no ;
				tk_eff_change( w, file->ans_no + 30 ) ;
			}
		}
		else if( w->timer0 != file->outside_ans ){
			w->timer0 = file->outside_ans ;
			tk_eff_change( w, file->outside_ans + 32 ) ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the cursors: the list's (type 0) and a setting's choice (1) */
void tk_eff_cursor( PLAYER_WORK *w )
{
	static const Float list_pos[6] = { -195.0f, 110.0f, -195.0f, 51.0f, 145.0f, -129.0f } ;	/* x and y by setting */
	static const Float choice_pos[6] = { -40.0f, 60.0f, -52.0f, 16.0f, 113.0f, 53.0f } ;	/* x by setting and choice, then y by setting */
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		if( !w->type ) w->in_screen = 1 ;
		else {
			w->in_screen = 0 ;
			w->timer0 = file->disp_page ;
		}
	case 1 :
		if( !w->type ){
			w->pos.x = list_pos[file->list_no * 2] ;
			w->pos.y = list_pos[file->list_no * 2 + 1] ;
		}
		else {
			if( file->disp_page ) w->in_screen = 1 ;
			else w->in_screen = 0 ;
			if( w->timer0 != file->disp_page ){
				w->timer0 = file->disp_page ;
				tk_eff_change( w, file->list_no + 28 ) ;
			}
			w->pos.x = choice_pos[file->list_no * 2 + file->sel_no] ;
			w->pos.y = choice_pos[file->list_no + 4] ;
		}
		if( ( file->mes_no && !w->type ) || ( file->disp_kind && w->type ) ) w->routine_0 ++ ;
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		if( ( !file->mes_no && !w->type ) || ( !file->disp_kind && w->type ) ) w->routine_0 = 1 ;
		else tk_kettei_sub( w ) ;
		break ;
	}
}

/* The name used on the network chosen from the memory card's entries, or typed in, and saved. */
#include "dc.h"
#include "net_wk.h"

extern void *memset( void *s, int c, unsigned long n ) ;
extern char *strcpy( char *s1, const char *s2 ) ;

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_eff_moji( PLAYER_WORK *w ) ;
extern void tk_eff_mv6( PLAYER_WORK *w ) ;
extern void net_time_disp( void ) ;
extern Sint32 tk_lever_ck3( Uint8 *p, Uint8 max, Uint8 mode ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 tk_sw_CANCEL_ck( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kb_input_init( int a, int b, char *str, int c, int d ) ;
extern Sint32 kb_input_sub( void ) ;
extern void check_kinsoku( char *str, int size ) ;

extern Uint8 Net_mode_state ;
extern char net_my_handle[18] ;
extern char net_handle_buf[18] ;
extern char tmp_user_handle[3][18] ;
extern Uint8 user_handle_suu ;
extern Uint8 select_handle ;	/* the entry used */
extern Uint8 dialog_signal ;

/* the name chosen: 1 when it is, 0 when backed out of, -1 while it is chosen */
Sint32 nwSetMenu_InputHandleName( NET_FILE *file )
{
	static Sint8 shut_tbl[4] = { 0, 0, 0, 0 } ;	/* no place of the grid shut */
	static Float unk_tbl[2] = { 50.0f, 50.0f } ;	/* never read */
	PLAYER_WORK *w ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		memset( net_handle_buf, 0, sizeof( net_handle_buf ) ) ;
		strcpy( net_handle_buf, tmp_user_handle[select_handle] ) ;
		tk_bg_set() ;
		w = tk_eff_set( 1, 0x91, tk_eff_moji ) ;
		w->type = 1 ;
		tk_eff_set( 1, 0xb2, tk_eff_dummy ) ;
		w = tk_eff_set( 1, 35, tk_eff_mv6 ) ;
		w->type = 0 ;
		w->ef_w = (PLAYER_WORK *)file ;
		w = tk_eff_set( 1, 26, tk_eff_mv6 ) ;
		w->type = 1 ;
		w->ef_w = (PLAYER_WORK *)file ;
		if( Net_mode_state == 1 || user_handle_suu == 0 ){
			w = tk_eff_set( 1, 28, tk_eff_dummy ) ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.x = -141.0f ;
			w->pos.y = -189.0f ;
			w->pos.z = 1.0f ;
			w->scale.x = 1.64f ;
			w->scale.y = 1.0f ;
		}
		net_time_disp() ;
		break ;
	case 1 :
		tk_lever_ck_tou( &file->sel_no, &file->ans_no, 2, 2, shut_tbl ) ;
		if( Net_mode_state == 1 || user_handle_suu == 0 ) file->sel_no = 1 ;
		if( tk_sw_OK_ck() ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( file->ans_no == 0 ){
				file->routine_0 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
			}
			else if( file->sel_no == 0 && file->ans_no ){
				file->routine_0 = 4 ;
				file->routine_1 = 0 ;
			}
			else if( net_handle_buf[0] == '\0' ){
				file->routine_0 = 5 ;
				file->routine_1 = 0 ;
			}
			else {
				file->routine_0 = 6 ;
				file->routine_1 = 0 ;
			}
		}
		else if( tk_sw_CANCEL_ck() ){
			if( Net_mode_state != 1 && user_handle_suu ){
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				return 0 ;
			}
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		file->mes_no = 0 ;
		file->routine_0 ++ ;
		kb_input_init( 0, 0, net_handle_buf, 16, 3 ) ;
		kb_input_sub() ;
		break ;
	case 3 :
		if( kb_input_sub() ){
			file->routine_0 = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			check_kinsoku( net_handle_buf, 18 ) ;
		}
		break ;
	case 4 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->mes_no = 1 ;
			file->timer = 16 ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			return 0 ;
		}
		break ;
	case 5 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->mes_no = 1 ;
			file->timer = 16 ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->mes_no = 2 ;
			file->timer = 152 ;
			tk_disp_dialog( 18 ) ;
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->timer = 12 ;
			tk_erase_dialog( 18 ) ;
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			break ;
		}
		break ;
	case 6 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->mes_no = 1 ;
			file->timer = 16 ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->mes_no = 2 ;
			file->yes_no = 1 ;
			file->timer = 32 ;
			tk_disp_dialog2( 19, &file->yes_no ) ;
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			break ;
		case 3 :
			tk_lever_ck3( &file->yes_no, 1, SEL_UD_STOP ) ;
			if( tk_sw_OK_ck() ){
				dialog_signal = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				if( file->yes_no == 0 ){
					file->routine_1 ++ ;
					file->timer = 16 ;
				}
				else {
					file->routine_1 = 6 ;
					file->timer = 16 ;
				}
			}
			else if( tk_sw_CANCEL_ck() ){
				file->routine_1 = 6 ;
				file->timer = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 4 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->timer = 12 ;
			tk_erase_dialog( 19 ) ;
			break ;
		case 5 :
			file->timer -- ;
			if( file->timer < 0 ){
				strcpy( net_my_handle, net_handle_buf ) ;
				return 1 ;
			}
			break ;
		case 6 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			tk_erase_dialog( 19 ) ;
			break ;
		}
		break ;
	}
	return -1 ;
}

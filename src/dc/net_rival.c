/* The page of the player's entry and the rivals met: the name, the message and the rivals with
   their games, and the steps that send and fetch them over the network. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"
#include "shinobi.h"
#include "key.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern int strcmp( const char *s1, const char *s2 ) ;

extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint8 tk_kettei_sub( PLAYER_WORK *w ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern void Dcon_Work_Init( void ) ;
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 tk_sw_CANCEL_ck( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kb_input_init( int a, int b, char *str, int c, int d ) ;
extern Sint32 kb_input_sub( void ) ;
extern Sint32 Task_bar_ck( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern Sint32 tk_lever_ck3( Sint8 *p, Uint8 max, Uint8 mode ) ;
extern void Hall_search_request( void ) ;
extern void Koso_message_request( void ) ;
extern void Request_UserSite( void ) ;
extern void Reqest_SiteMovement( void ) ;
extern void Return_BattleApplyMode( void ) ;
extern void Hall_search_return( void ) ;
extern void tk_bg_set( void ) ;
extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void net_time_disp( void ) ;
void Move_SaveDataEdit( Uint8 flag ) ;
void SearchResult( void ) ;
Sint8 rival_answer_wait( Uint8 flag ) ;
int Check_InputLever( Uint8 flag ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strncpy( char *d, const char *s, unsigned long n ) ;
extern void *memset( void *d, int c, unsigned long n ) ;
extern void *memcpy( void *d, const void *s, unsigned long n ) ;

extern char SEARCH_ID[8] ;	/* the player's name */
extern char net_my_mes[128] ;	/* the player's message */
extern Sint8 Hear_Come_Enable ;
extern Uint8 net_mdm_loaded ;	/* the modem's settings were read from the memory card */
extern Sint8 net_sys_port, net_sys_slot ;
extern Uint8 dialog_signal ;
extern Sint8 SearchErrorNo ;	/* the server's answer */
extern char net_riv_id[] ;	/* the rival's name */
extern char net_riv_handle[] ;
extern char anser_string[] ;

static Sint8 net_reg_step ;
static Sint8 net_reg_sel ;	/* the choice under the cursor */
static Sint8 net_reg_send_step ;	/* the step of the page's sending */
static Sint8 net_riv_sel ;	/* the rival under the cursor */
static Sint8 net_riv_first ;	/* the first rival shown */
static Sint32 timer_0 ;	/* the wait before the keyboard */
static Sint8 dialog_no ;	/* the message shown */
static Uint8 signal ;
static Uint8 signal2 ;
static NET_REC tmp_friend_data[50] ;	/* the rivals, as they were before the page */
static Sint8 dialog_no_buff ;

const Uint8 net_reg_cursor_tbl[2][8 * 7] = {	/* the choice the cursor moves to from each, by the key: seven keys a choice */
	{
		0, 2, 1, 4, 4, 1, 3,
		1, 0, 2, 4, 4, 2, 0,
		2, 1, 0, 3, 6, 6, 1,
		3, 5, 4, 7, 2, 0, 5,
		4, 3, 5, 0, 0, 5, 7,
		5, 4, 3, 7, 2, 3, 4,
		6, 1, 0, 2, 7, 7, 2,
		7, 1, 0, 6, 3, 4, 6,
	},
	{
		0, 2, 1, 4, 4, 1, 5,
		1, 0, 2, 5, 5, 2, 0,
		2, 1, 0, 3, 3, 3, 1,
		3, 1, 0, 2, 2, 4, 2,
		4, 5, 5, 0, 0, 5, 3,
		5, 4, 4, 1, 1, 0, 4,
		0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0,
	},
} ;

static Uint8 id_ok = 0 ;	/* the name is whole */
Float net_reg_name_x = 110.0f ;	/* the name's x */
Float net_reg_mes_x = 38.0f ;	/* the message's x */
Float net_riv_cursor_pos[3] = { 161.0f, -59.0f, 54.0f } ;	/* the rivals' cursor: its x, its step and first y */

/* the page's choices set to start from */
void search_init( void )
{
	net_reg_step = 0 ;
	net_reg_send_step = 0 ;
	net_reg_sel = 0 ;
	net_riv_first = 0 ;
	signal = 0 ;
	signal2 = 0 ;
	Dcon_Work_Init() ;
	if( SEARCH_ID[0] && strlen( SEARCH_ID ) == 6 ) id_ok = 1 ;
	else id_ok = 0 ;
	memcpy( tmp_friend_data, net_rival_rec, sizeof( tmp_friend_data ) ) ;
}

/* the page's text and its cursor */
void tk_eff_mv8( PLAYER_WORK *w )
{
	static const Float pos_tbl[2][8 * 4] = {	/* by the page (type): x, y, the work shown and width on each choice */
		{
			-138.0f, 112.0f, 0.0f, 1.0f, -138.0f, 22.0f, 0.0f, 1.0f,
			-240.0f, -160.0f, 1.0f, 0.6f, 162.0f, -175.0f, 0.0f, 1.0f,
			162.0f, 115.0f, 0.0f, 1.0f, 162.0f, -125.0f, 0.0f, 1.0f,
			-140.0f, -160.0f, 1.0f, 0.6f, -40.0f, -160.0f, 1.0f, 0.6f,
		},
		{
			-138.0f, 112.0f, 0.0f, 1.0f, -138.0f, 22.0f, 0.0f, 1.0f,
			-214.0f, -160.0f, 1.0f, 1.1f, -62.0f, -160.0f, 1.0f, 1.1f,
			162.0f, 115.0f, 0.0f, 1.0f, 162.0f, -125.0f, 0.0f, 1.0f,
			-138.0f, -160.0f, 1.0f, 0.8f, -138.0f, -160.0f, 1.0f, 0.8f,
		},
	} ;
	char str[128] ;
	int len ;
	int i ;
	Float *x ;

	if( w->pl_no == 0 ){
		font_col_set( FONT_GREY ) ;
		font_str_zen( SEARCH_ID, str ) ;
		font_print( net_reg_name_x, 161.0f, 858.0f, str ) ;
		font_col_set( FONT_GREY ) ;
		len = strlen( net_my_mes ) ;
		if( 0 ) { len = 128 ; } else { ; }	/* left out of the build */
		x = &net_reg_mes_x ;
		for( i = 0 ; i < 4 ; i ++ ){
			memset( str, 0, 128 ) ;
			if( len <= 0 ) break ;
			if( len < 24 ) strncpy( str, &net_my_mes[i * 24], len ) ;
			else strncpy( str, &net_my_mes[i * 24], 24 ) ;
			len -= 24 ;
			font_print( *x, 250.0f + i * 26.0f, 858.0f, str ) ;
		}
		font_col_set( FONT_GREY ) ;
		for( i = 0 ; i < 3 ; i ++ ){
			font_print( 372.0f, 161.0f + i * 59.0f, 858.0f, net_rival_rec[net_riv_first + i].name ) ;
			font_print( 404.0f, 185.0f + i * 59.0f, 858.0f, net_rival_rec[net_riv_first + i].handle ) ;
			if( net_rival_rec[net_riv_first + i].name[0] != 0 ){
				sprintf( str, "%6dí", net_rival_rec[net_riv_first + i].cnt ) ;
				font_print( 500.0f, 161.0f + i * 59.0f, 858.0f, str ) ;
			}
		}
	}
	w->in_screen = w->pl_no == pos_tbl[w->type][net_reg_sel * 4 + 2] ? 1 : 0 ;	/* char_side: here the work's own number */
	w->scale.x = pos_tbl[w->type][net_reg_sel * 4 + 3] ;
	w->scale.y = 1.0f ;
	w->pos.x = pos_tbl[w->type][net_reg_sel * 4] ;
	w->pos.y = pos_tbl[w->type][net_reg_sel * 4 + 1] ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE ;
		netInit_Cursor( w ) ;
	case 1 :
		if( signal != 0 ){
			w->routine_1 = 2 ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		if( signal != 0 ){
			if( tk_kettei_sub( w ) ){
				w->routine_1 ++ ;
				break ;
			}
			break ;
		}
		w->routine_1 = 1 ;
		netInit_Cursor( w ) ;
		break ;
	case 3 :
		if( signal == 0 ){
			w->routine_1 = 1 ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	}
}

/* the cursor on the rivals */
void tk_eff_mv9( PLAYER_WORK *w )
{
	w->pos.x = net_riv_cursor_pos[0] ;
	w->pos.y = net_riv_cursor_pos[2] + net_riv_sel * net_riv_cursor_pos[1] ;
	if( w->routine_1 < 4 && net_reg_send_step == 0 ){
		w->routine_1 = 4 ;
		netInit_Cursor( w ) ;
	}
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		netInit_Cursor( w ) ;
	case 1 :
		if( signal2 ) w->routine_1 ++ ;
		else tk_bright_sub( w ) ;
	case 2 :
		if( signal2 ){
			if( tk_kettei_sub( w ) ) w->routine_1 ++ ;
		}
		else w->routine_1 = 1 ;
		break ;
	case 3 :
		if( signal2 == 0 ) w->routine_1 = 1 ;
		else tk_bright_sub( w ) ;
		break ;
	default :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the name's page: the name and the cursor */
static void tk_eff_mv7( PLAYER_WORK *w )
{
	static const Float pos_tbl[2 * 4] = {
		-150.0f, -160.0f, 1.0f, 0.7f, 157.0f, -160.0f, 1.0f, 0.7f,
	} ;
	static const Float str_pos[4] = { 250.0f, 117.0f, 176.0f, 178.0f } ;
	char str[128] ;

	font_col_set( FONT_GREY ) ;
	font_str_zen( SEARCH_ID, str ) ;
	font_print( str_pos[0], str_pos[1], 858.0f, str ) ;
	nwDispStr_Html( str_pos[2], str_pos[3], 858.0f, Site_info.place ) ;
	w->pos.x = pos_tbl[net_reg_sel * 4] ;
	w->pos.y = pos_tbl[net_reg_sel * 4 + 1] ;
	w->scale.x = pos_tbl[net_reg_sel * 4 + 3] ;
	w->scale.y = 1.0f ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE ;
		netInit_Cursor( w ) ;
	case 1 :
		if( signal != 0 ){
			w->routine_1 = 2 ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		if( signal == 0 ) w->routine_1 = 0 ;
		else tk_kettei_sub( w ) ;
		break ;
	}
}

/* the name typed on the keyboard */
void Input_UserId( Uint8 flag )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			signal = 1 ;
			timer_0 = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		}
		else net_reg_sel = Check_InputLever( flag ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 < 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
			kb_input_init( 0, 0, SEARCH_ID, 6, 6 ) ;
		}
		break ;
	default :
		if( kb_input_sub() ){
			net_reg_send_step = 0 ;
			if( SEARCH_ID[0] != 0 && strlen( SEARCH_ID ) == 6 ) id_ok = 1 ;
			else id_ok = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	}
}

/* the message typed on the keyboard */
void Input_UserComment( Uint8 flag )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			signal = 1 ;
			timer_0 = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		}
		else net_reg_sel = Check_InputLever( flag ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 < 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
			kb_input_init( 0, 0, net_my_mes, 96, 3 ) ;
		}
		break ;
	default :
		if( kb_input_sub() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	}
}

/* the rivals' page: the cursor over them, a rival's record sent, and a rival struck off */
void Move_SaveDataEdit( Uint8 flag )
{
	int i ;
	int n ;

	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			timer_0 = 16 ;
			signal = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		}
		else net_reg_sel = Check_InputLever( flag ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 < 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
			net_riv_sel = 0 ;
			tk_eff_set( 1, 59, tk_eff_mv9 ) ;
		}
		break ;
	case 2 :
		if( tk_sw_OK_ck() && tmp_friend_data[net_riv_first + net_riv_sel].name[0] ){
			net_reg_send_step ++ ;
			signal2 = 1 ;
			timer_0 = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			Hear_Come_Enable = 0 ;
			break ;
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_riv_sel -- ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			if( net_riv_sel < 0 ){
				if( net_riv_first == 0 ){
					for( i = 0 ; i < 50 ; i ++ ){
						if( tmp_friend_data[i].name[0] == 0 ) break ;
					}
					if( i < 3 ) net_riv_sel = !i ? 0 : i - 1 ;
					else {
						net_riv_first = i - 3 ;
						net_riv_sel = 2 ;
					}
				}
				else {
					net_riv_first -- ;
					net_riv_sel = 0 ;
				}
			}
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_riv_sel ++ ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			if( net_riv_sel > 2 ){
				if( net_riv_first + net_riv_sel >= 50 || tmp_friend_data[net_riv_first + net_riv_sel].name[0] == 0 ){
					net_riv_sel = 0 ;
					net_riv_first = 0 ;
				}
				else {
					net_riv_sel = 2 ;
					net_riv_first ++ ;
				}
			}
			else if( tmp_friend_data[net_riv_first + net_riv_sel].name[0] == 0 ) net_riv_sel -- ;
		}
		break ;
	case 3 :
		timer_0 -- ;
		if( timer_0 < 0 ){
			net_reg_send_step ++ ;
			signal2 = 0 ;
			dialog_no = 1 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_ID_dialog( 60, &dialog_no, &tmp_friend_data[net_riv_first + net_riv_sel] ) ;
		}
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step ++ ;
		break ;
	case 5 :
		if( tk_sw_CANCEL_ck() ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			Hear_Come_Enable = 1 ;
			net_reg_send_step = 7 ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 60 ) ;
		}
		else if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			dialog_signal = 1 ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		else tk_lever_ck3( &dialog_no, 1, SEL_UD ) ;
		break ;
	case 6 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			if( dialog_no == 0 ){
				net_reg_send_step = 8 ;
				dcon_tk_w.timer[0] = 12 ;
				tk_erase_dialog( 60 ) ;
			}
			else {
				net_reg_send_step ++ ;
				Hear_Come_Enable = 1 ;
				dcon_tk_w.timer[0] = 12 ;
				tk_erase_dialog( 60 ) ;
			}
		}
		break ;
	case 7 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 0 ;
		break ;
	case 8 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		memcpy( &tmp_friend_data[net_riv_first + net_riv_sel], &tmp_friend_data[net_riv_first + net_riv_sel + 1],
			( 49 - net_riv_first - net_riv_sel ) * sizeof( NET_REC ) ) ;
		tmp_friend_data[49].name[0] = 0 ;
		tmp_friend_data[49].handle[0] = 0 ;
		tmp_friend_data[49].cnt = 0 ;
		if( !net_mdm_loaded ){
			net_reg_send_step = 0 ;
			Hear_Come_Enable = 1 ;
			memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
		}
		else {
			net_reg_send_step ++ ;
			Hear_Come_Enable = 0 ;
			netfile_save_sub_init() ;
			memcpy( CS_net_Tomodachi, tmp_friend_data, sizeof( CS_net_Tomodachi ) ) ;
		}
		break ;
	case 9 :
		if( ( n = netfile_save_sub( net_sys_port, net_sys_slot ) ) ){
			net_reg_send_step = 0 ;
			Hear_Come_Enable = 1 ;
			if( n < 0 ){
				memcpy( tmp_friend_data, net_rival_rec, sizeof( tmp_friend_data ) ) ;
				memcpy( CS_net_Tomodachi, net_rival_rec, sizeof( CS_net_Tomodachi ) ) ;
			}
			else memcpy( net_rival_rec, CS_net_Tomodachi, sizeof( net_rival_rec ) ) ;
		}
		break ;
	}
}

void search_move_00( void )
{
	Input_UserId( 0 ) ;
}

void search_move_10( void )
{
	Input_UserComment( 0 ) ;
}

/* the entry sent to the server */
void search_move_20( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			if( id_ok ){
				net_reg_send_step ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				timer_0 = 20 ;
				tk_disp_dialog( dialog_no = 53 ) ;
				signal = 1 ;
				Hall_search_request() ;
				break ;
			}
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = Check_InputLever( 0 ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
		}
		break ;
	case 2 :
		switch( rival_answer_wait( 0 ) ){
		case 0 :
			break ;
		default :
			net_reg_send_step = 3 ;
			timer_0 = 16 ;
			tk_erase_dialog( dialog_no ) ;
			break ;
		}
		break ;
	case 3 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, anser_string ) ;
		}
		break ;
	case 4 :
		break ;
	}
}

/* the rivals kept as they were, or put back */
void search_move_30( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			Hear_Come_Enable = 0 ;
			memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
			signal = 1 ;
			return ;
		}
		else net_reg_sel = Check_InputLever( 0 ) ;
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] <= 0 ) net_reg_send_step ++ ;
		break ;
	default :
		net_reg_step = 10 ;
		break ;
	}
}

/* a rival's name taken for the player's own */
void search_move_40( void )
{
	int i ;

	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			timer_0 = 16 ;
			signal = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = Check_InputLever( 0 ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 < 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
			net_riv_sel = 0 ;
			tk_eff_set( 1, 59, tk_eff_mv9 ) ;
		}
		break ;
	case 2 :
		if( tk_sw_OK_ck() && tmp_friend_data[net_riv_first + net_riv_sel].name[0] ){
			net_reg_send_step ++ ;
			signal2 = 1 ;
			timer_0 = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_riv_sel -- ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			if( net_riv_sel < 0 ){
				if( !net_riv_first ){
					for( i = 0 ; i < 50 ; i ++ ){
						if( tmp_friend_data[i].name[0] == 0 ) break ;
					}
					if( i < 3 ) net_riv_sel = !i ? 0 : i - 1 ;
					else {
						net_riv_first = i - 3 ;
						net_riv_sel = 2 ;
					}
				}
				else {
					net_riv_first -- ;
					net_riv_sel = 0 ;
				}
			}
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_riv_sel ++ ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			if( net_riv_sel > 2 ){
				if( net_riv_first + net_riv_sel >= 50 || tmp_friend_data[net_riv_first + net_riv_sel].name[0] == 0 ){
					net_riv_sel = 0 ;
					net_riv_first = 0 ;
				}
				else {
					net_riv_sel = 2 ;
					net_riv_first ++ ;
				}
			}
			else if( tmp_friend_data[net_riv_first + net_riv_sel].name[0] == 0 ) net_riv_sel -- ;
		}
		break ;
	case 3 :
		timer_0 -- ;
		if( timer_0 < 0 ){
			net_reg_send_step = 0 ;
			signal2 = 0 ;
			strcpy( SEARCH_ID, tmp_friend_data[net_riv_first + net_riv_sel].name ) ;
			if( SEARCH_ID[0] && strlen( SEARCH_ID ) == 6 ) id_ok = 1 ;
			else id_ok = 0 ;
		}
		break ;
	}
}

void search_move_50( void )
{
	Move_SaveDataEdit( 0 ) ;
}

/* the player's message sent to the server */
void search_move_60( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			if( id_ok ){
				net_reg_send_step ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				tk_disp_dialog( dialog_no = 92 ) ;
				timer_0 = 20 ;
				signal = 1 ;
				Koso_message_request() ;
			}
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = Check_InputLever( 0 ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
		}
		break ;
	case 2 :
		switch( rival_answer_wait( 0 ) ){
		case 0 :
			break ;
		default :
			net_reg_send_step = 3 ;
			timer_0 = 16 ;
			tk_erase_dialog( dialog_no ) ;
			break ;
		}
		break ;
	case 3 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, anser_string ) ;
		}
		break ;
	case 4 :
		break ;
	}
}

/* the player's entry taken off the server */
void search_move_70( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			if( id_ok ){
				net_reg_send_step ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				timer_0 = 62 ;
				tk_disp_dialog( dialog_no = 114 ) ;
				signal = 1 ;
				Request_UserSite() ;
				break ;
			}
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = Check_InputLever( 0 ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
		}
		break ;
	case 2 :
		switch( rival_answer_wait( 0 ) ){
		case 0 :
			break ;
		case 1 :
			net_reg_send_step = 3 ;
			timer_0 = 16 ;
			tk_erase_dialog( dialog_no ) ;
			break ;
		case 2 :
			net_reg_send_step = 5 ;
			timer_0 = 16 ;
			tk_erase_dialog( dialog_no ) ;
			break ;
		}
		break ;
	case 3 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, anser_string ) ;
			break ;
		}
		break ;
	case 4 :
		break ;
	case 5 :
		net_reg_step ++ ;
		net_reg_send_step = 0 ;
		break ;
	}
}

/* the page of the name: the name kept, or the fight asked for at once */
void SearchResult( void )
{
	PLAYER_WORK *w ;

	switch( net_reg_send_step ){
	case 0 :
		net_reg_send_step ++ ;
		net_reg_sel = 0 ;
		signal = 0 ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		tk_eff_set( 1, 27, tk_eff_mv7 ) ;
		tk_eff_set( 1, 39, tk_eff_dummy ) ;
		tk_eff_set( 1, 0xa8, tk_eff_dummy ) ;
		net_time_disp() ;
		if( Site_info.game == 1 && Site_info.req_kind == 1 && Site_info.room ) break ;
		w = tk_eff_set( 1, 28, tk_eff_dummy ) ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 0.6f ;
		w->scale.y = 1.2f ;
		w->scale.z = 1.0f ;
		w->pos.x = -151.0f ;
		w->pos.y = -160.0f ;
		w->pos.z = 3.15f ;
		net_reg_sel = 1 ;
		break ;
	case 1 :
		if( !net_reg_sel ){
			if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
				net_reg_sel = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		}
		else if( Site_info.game == 1 && Site_info.req_kind == 1 && Site_info.room ){
			if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
				net_reg_sel = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		}
		if( tk_sw_OK_ck() ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( !net_reg_sel ){
				net_reg_send_step ++ ;
				timer_0 = 62 ;
				tk_disp_dialog( dialog_no = 52 ) ;
				signal = 1 ;
				Reqest_SiteMovement() ;
			}
			else {
				signal = 1 ;
				net_reg_send_step = 6 ;
				timer_0 = 16 ;
			}
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		break ;
	case 2 :
		timer_0 -- ;
		if( timer_0 <= 0 ) net_reg_send_step ++ ;
		break ;
	case 3 :
		switch( rival_answer_wait( 0 ) ){
		case 0 :
			break ;
		default :
			net_reg_send_step = 4 ;
			timer_0 = 16 ;
			tk_erase_dialog( dialog_no ) ;
			break ;
		}
		break ;
	case 4 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, anser_string ) ;
		}
		break ;
	case 5 :
		break ;
	case 6 :
		timer_0 -- ;
		if( timer_0 <= 0 ) Return_BattleApplyMode() ;
		break ;
	}
}

/* the page of the player's entry, its choices run */
void search_move( void )
{
	static void ( *func_tbl[8] )( void ) = {
		search_move_00, search_move_10, search_move_20, search_move_30,
		search_move_40, search_move_50, search_move_60, search_move_70,
	} ;
	PLAYER_WORK *w ;

	switch( net_reg_step ){
	case 0 :
		net_reg_step ++ ;
		tk_bg_set() ;
		tk_eff_set( 1, 18, tk_eff_dummy ) ;
		tk_eff_set( 1, 0xa2, tk_eff_dummy ) ;
		if( ( w = tk_eff_set( 1, 26, tk_eff_mv8 ) ) != NULL ){
			w->type = 0 ;
			w->pl_no = 0 ;
		}
		if( ( w = tk_eff_set( 1, 27, tk_eff_mv8 ) ) != NULL ){
			w->type = 0 ;
			w->pl_no = 1 ;
		}
		if( ( w = tk_eff_set( 1, 26, tk_eff_mv8 ) ) != NULL ){
			w->type = 0 ;
			w->pl_no = 2 ;
		}
		net_time_disp() ;
		break ;
	case 1 :
		func_tbl[net_reg_sel]() ;
		break ;
	case 2 :
		SearchResult() ;
		break ;
	default :
		Hear_Come_Enable = 1 ;
		Hall_search_return() ;
		break ;
	}
}

/* the server's answer, as it came */
Sint8 rival_answer_wait( Uint8 flag )
{
	return SearchErrorNo ;
}

void message_move_00( void )
{
	Input_UserId( 1 ) ;
}

void message_move_10( void )
{
	Input_UserComment( 1 ) ;
}

/* the player's message sent to the server, from the second page */
void message_move_20( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			if( id_ok ){
				net_reg_send_step ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				tk_disp_dialog( dialog_no = 92 ) ;
				timer_0 = 20 ;
				signal = 1 ;
				Koso_message_request() ;
			}
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = Check_InputLever( 1 ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
		}
		break ;
	case 2 :
		switch( rival_answer_wait( 0 ) ){
		case 0 :
			break ;
		default :
			net_reg_send_step = 3 ;
			timer_0 = 16 ;
			tk_erase_dialog( dialog_no ) ;
			break ;
		}
		break ;
	case 3 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, anser_string ) ;
		}
		break ;
	case 4 :
		break ;
	}
}

/* the rivals kept as they were, or put back, from the second page */
void message_move_30( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			signal = 1 ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			Hear_Come_Enable = 0 ;
			memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
		}
		else net_reg_sel = Check_InputLever( 1 ) ;
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] <= 0 ) net_reg_send_step ++ ;
		break ;
	default :
		net_reg_step ++ ;
		break ;
	}
}

void message_move_50( void )
{
	Move_SaveDataEdit( 1 ) ;
}

/* the rival just met kept among the rivals, or put among them */
void message_move_40( void )
{
	Sint32 j ;
	Sint32 i ;
	int n ;
	Sint32 found ;

	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			found = 0 ;
			for( j = 0 ; j < 50 ; j ++ ){
				if( strcmp( tmp_friend_data[j].name, net_riv_id ) == 0 ){
					if( strcmp( tmp_friend_data[j].handle, net_riv_handle ) == 0 ) found = 1 ;
				}
			}
			if( !found ){
				net_reg_send_step ++ ;
				timer_0 = 16 ;
				signal = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				break ;
			}
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = Check_InputLever( 1 ) ;
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 < 0 ){
			net_reg_send_step ++ ;
			signal = 0 ;
			dialog_no = 1 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_disp_dialog2( 32, &dialog_no ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		net_reg_send_step ++ ;
		break ;
	case 3 :
		tk_lever_ck3( &dialog_no, 1, SEL_UD_STOP ) ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			dialog_signal = 1 ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		else if( tk_sw_CANCEL_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			tk_erase_dialog( 32 ) ;
			break ;
		}
		break ;
	case 4 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] >= 0 ) return ;
		if( !dialog_no ){
			net_reg_send_step ++ ;
			dcon_tk_w.timer[0] = 32 ;
		}
		else net_reg_send_step = 0 ;
		tk_erase_dialog( 32 ) ;
		return ;
	case 5 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step ++ ;
		found = 0 ;
		for( i = 0 ; i < 50 ; i ++ ){
			if( strcmp( tmp_friend_data[i].name, net_riv_id ) == 0 ){
				strcpy( tmp_friend_data[i].handle, net_riv_handle ) ;
				found = 1 ;
				Hear_Come_Enable = 0 ;
				break ;
			}
			else if( !tmp_friend_data[i].name[0] ){
				strcpy( tmp_friend_data[i].name, net_riv_id ) ;
				strcpy( tmp_friend_data[i].handle, net_riv_handle ) ;
				tmp_friend_data[i].cnt = 0 ;
				found = 1 ;
				Hear_Come_Enable = 0 ;
				break ;
			}
		}
		if( !found ){
			net_reg_send_step = 9 ;
			dcon_tk_w.timer[0] = 332 ;
			tk_disp_dialog( dialog_no_buff = 22 ) ;
		}
		break ;
	case 6 :
		memcpy( CS_net_Tomodachi, tmp_friend_data, sizeof( CS_net_Tomodachi ) ) ;
		if( net_mdm_loaded == 0 ){
			net_reg_send_step = 0 ;
			Hear_Come_Enable = 1 ;
			memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
		}
		else {
			net_reg_send_step ++ ;
			Hear_Come_Enable = 0 ;
			netfile_save_sub_init() ;
		}
		break ;
	case 7 :
		if( ( n = netfile_save_sub( net_sys_port, net_sys_slot ) ) ){
			net_reg_send_step = 0 ;
			Hear_Come_Enable = 1 ;
			if( n < 0 ){
				memcpy( tmp_friend_data, net_rival_rec, sizeof( tmp_friend_data ) ) ;
				memcpy( CS_net_Tomodachi, net_rival_rec, sizeof( CS_net_Tomodachi ) ) ;
			}
			else memcpy( net_rival_rec, CS_net_Tomodachi, sizeof( net_rival_rec ) ) ;
		}
		break ;
	case 8 :
		break ;
	case 9 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step ++ ;
		dcon_tk_w.timer[0] = 32 ;
		tk_erase_dialog( dialog_no_buff ) ;
		break ;
	case 10 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 0 ;
		Hear_Come_Enable = 1 ;
		break ;
	}
}

/* the second page of the player's entry, its choices run; 1 when it is left */
Sint32 message_move( void )
{
	static void ( *func_tbl[7] )( void ) = {
		message_move_00, message_move_10, message_move_20, message_move_30,
		message_move_40, message_move_50, message_move_00,
	} ;
	PLAYER_WORK *w ;

	switch( net_reg_step ){
	case 0 :
		net_reg_step ++ ;
		tk_bg_set() ;
		tk_eff_set( 1, 63, tk_eff_dummy ) ;
		tk_eff_set( 1, 0xac, tk_eff_dummy ) ;
		if( ( w = tk_eff_set( 1, 26, tk_eff_mv8 ) ) != NULL ){
			w->type = 1 ;
			w->pl_no = 0 ;
		}
		if( ( w = tk_eff_set( 1, 27, tk_eff_mv8 ) ) != NULL ){
			w->type = 1 ;
			w->pl_no = 1 ;
		}
		if( ( w = tk_eff_set( 1, 26, tk_eff_mv8 ) ) != NULL ){
			w->type = 1 ;
			w->pl_no = 2 ;
		}
		net_time_disp() ;
		break ;
	case 1 :
		func_tbl[net_reg_sel]() ;
		break ;
	default :
		Hear_Come_Enable = 1 ;
		Hall_search_return() ;
		return 1 ;
	}
	return 0 ;
}

/* the choice the cursor moves to, by the key pressed */
int Check_InputLever( Uint8 flag )
{
	Uint8 k ;

	k = 0 ;
	if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
		k = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
		k = 2 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		k = 3 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		k = 4 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
		k = 6 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_kbd.key == PDD_KEYUS_TAB ){
		k = 5 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	return net_reg_cursor_tbl[flag][net_reg_sel * 7 + k] ;
}

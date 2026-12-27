/* The network game's main: its steps and modes, the menus' keys, the screens' textures, and the
   console's network settings read. */
#include "dc.h"
#include "scr.h"

extern void *memset( void *s, int c, unsigned long n ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void nfInit( int mode ) ;
extern void GameEntrance( int pl_bit ) ;	/* the home attract's: a side starts a game */
extern void scene_file_set( int no ) ;
extern void sdStrVolumeSetN( Uint8 vol ) ;	/* the song's volume */

/* the network library's settings (ntInf) */
extern Sint32 ntInfInit( void *work, Sint32 size ) ;
extern Sint32 ntInfGetNetworkInfo( void *info ) ;
extern void ntInfExit( void ) ;

/* the network game's other modules */
extern void tk_blacklist_init( void ) ;
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void kbdExecServer( void ) ;
extern void Dcon_Work_Init( void ) ;
extern void CpSnd_BGM_fade_out( int a, int b ) ;
extern void CpSnd_BGM_fade_in( int a, int b ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern Sint32 tk_lever_ck( Sint16 *p, Uint8 max, Uint8 mode ) ;
extern void nfExit( void ) ;
extern Sint32 netSetMenu_NetworkMode( void *ask ) ;
extern Sint16 go_kiyaku( void *ask ) ;
extern Sint8 modem_connect_init( void ) ;
extern Sint32 modem_finish( void ) ;
extern Sint8 modem_connect( void ) ;
extern void modem_IO_sync_init( void ) ;
extern Sint8 match_IO_sync( void ) ;

extern NET_WIN dcon_free_w ;
extern Uint8 dialog_act ;
extern Uint8 kbd_act_flag ;
extern Uint8 shutdown_flag ;
extern Uint8 COM_R_No_0 ;
extern Uint8 COM_R_No_1 ;
extern Uint8 COM_R_No_2 ;
extern Uint8 COM_R_No_3 ;
extern Sint8 SYN_RET ;
extern Uint8 Net_mode_state ;
extern Sint16 Vs_Cnt_0 ;
extern Sint16 Vs_Cnt_1 ;
extern char SEARCH_ID[8] ;
extern char net_my_mes[128] ;
extern Sint8 NET_FLAG ;
extern Uint8 vms_check_flag ;
extern NET_ROW NtsDISP_USER_MESS[6] ;
extern NET_ROW NtsDISP_USER_MESS_G[6] ;
extern Uint8 *download_ptr ;
extern Uint16 download_split ;
extern Uint32 download_data_length ;
extern Uint16 read_download_num ;
extern Uint8 net_disp_set ;
extern Uint8 dialog_signal ;

static Sint32 net_inf_ret ;	/* what ntInfInit gave */
static Uint8 unk_8C266694 ;	/* unused */
static NET_ROW keep_mess[6] ;
extern Sint32 net_info_ret ;	/* what reading the settings gave: 0 read, -3 none */
extern NET_INFO net_info ;
extern NET_INFO *net_info_p ;

void dcon_dummy( void ) ;
void dcon_task_init( void ) ;
Sint32 dcon_task( void ) ;
void dcon_exit( void ) ;
void dcon_exit2( void ) ;
void dcon_exit3( void ) ;
void dcon_init( void ) ;
void network_modem_realize( void ) ;
void network_select_menu( void ) ;
void new_connect( void ) ;
void change_connect( void ) ;
void continue_connect( void ) ;
void rules_and_regulation( void ) ;
void mess_setting( void ) ;
void network_data_load( void ) ;
void network_rules_and_regulation( void ) ;
void network_connect( void ) ;
void Set_DirectModemError( Sint8 mes ) ;
void Set_PPPModemError( Uint8 mes ) ;
void tk_sw_set( void ) ;
void net_char_load() ;	/* declared without its parameter: its callers pass an int */
void net_info_init( void ) ;
Sint32 net_info_ck( void ) ;

void dcon_dummy( void )
{
}

/* the network game's work set up */
void dcon_task_init( void )
{
	memset( &dcon_tk_w, 0, sizeof( dcon_tk_w ) ) ;
	tk_blacklist_init() ;
	net_bgm_on = 1 ;
	Play_Junle = 0 ;
	download_ptr = ( Uint8 * )&ReplayWork ;
	read_download_num = 0 ;
	download_data_length = 0x3980 ;
	download_split = 28 ;
	read_download_num = 0x180 ;
}

/* the network game run a frame: 1 back to the menu, 2 to the title */
Sint32 dcon_task( void )
{
	static void ( *net_jmp[] )( void ) = {
		dcon_init, network_modem_realize, network_select_menu, network_data_load, network_rules_and_regulation, network_connect, dcon_dummy, dcon_dummy, dcon_dummy,
	} ;

	tk_sw_set() ;
	switch( dcon_tk_w.r_no[0] ){
	case 0 :
		vms_check_flag = 0 ;
		kbd_act_flag = 0 ;
		dialog_act = 0 ;
		dcon_tk_w.r_no[0] ++ ;
		pdKbdInit() ;
	case 1 :
		kbdExecServer() ;
		net_jmp[dcon_tk_w.r_no[1]]() ;
		break ;
	case 2 :
		NET_R_NO_SET( 0, 0 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		if( !net_bgm_on ){
			bgm_load( BGM_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
			CpSnd_BGM_fade_in( 30, 0 ) ;
			net_bgm_on = 1 ;
		}
		Dcon_Work_Init() ;
		nfExit() ;
		return 2 ;
	case 3 :
		NET_R_NO_SET( 0, 0x201 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		kbd_act_flag = 0 ;
		Dcon_Work_Init() ;
		net_char_load( 0 ) ;
		if( !net_bgm_on ){
			bgm_load( BGM_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
			CpSnd_BGM_fade_in( 30, 0 ) ;
			net_bgm_on = 1 ;
		}
		break ;
	case 4 :
		NET_R_NO_SET( 0, 0 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		Dcon_Work_Init() ;
		bg_set( 1 ) ;
		nfExit() ;
		if( !net_bgm_on ){
			bgm_load( BGM_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
			CpSnd_BGM_fade_in( 30, 0 ) ;
			net_bgm_on = 1 ;
		}
		return 1 ;
	}
	return 0 ;
}

void dcon_exit( void )
{
	dcon_tk_w.r_no[0] = 2 ;
}

void dcon_exit2( void )
{
	dcon_tk_w.r_no[0] = 3 ;
}

void dcon_exit3( void )
{
	dcon_tk_w.r_no[0] = 4 ;
}

/* the files loaded: the first screen's textures */
void dcon_init( void )
{
	if( LoadBusyCheck() ) return ;
	Dcon_Work_Init() ;
	net_char_load( 0 ) ;
	/* the steps cleared, each with a zero of its own (+0) */
	COM_R_No_0 = +0 ;
	COM_R_No_1 = +0 ;
	COM_R_No_2 = +0 ;
	COM_R_No_3 = +0 ;
	dcon_tk_w.r_no[1] ++ ;
	dcon_tk_w.r_no[2] = +0 ;
	dcon_tk_w.r_no[3] = +0 ;
	dcon_tk_w.r_no[4] = +0 ;
	dcon_tk_w.r_no[5] = +0 ;
}

void network_modem_realize( void )
{
	dcon_tk_w.r_no[1] ++ ;
	dcon_tk_w.r_no[2] = 0 ;
	dcon_tk_w.r_no[3] = 0 ;
}

/* the network game's first menu, and the mode chosen there */
void network_select_menu( void )
{
	static void ( *net_2_jmp[] )( void ) = {
		new_connect, continue_connect, rules_and_regulation, change_connect, mess_setting,
	} ;
	Uint8 ret ;

	switch( dcon_tk_w.r_no[2] ){
	case 0 :
		dcon_tk_w.r_no[2] ++ ;
		dcon_tk_w.r_no[3] = 0 ;
		dcon_tk_w.r_no[4] = 0 ;
		NET_FLAG = 0 ;
		Dcon_Work_Init() ;
		memset( &dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
		memset( SEARCH_ID, 0, 8 ) ;
		memset( net_my_mes, 0, sizeof( net_my_mes ) ) ;
		break ;
	case 1 :
		ret = netSetMenu_NetworkMode( &dcon_free_w ) ;
		switch( ret ){
		case 0 :
			Net_mode_state = 1 ;
			dcon_tk_w.r_no[2] ++ ;
			dcon_tk_w.r_no[3] = ret ;
			break ;
		case 1 :
			Net_mode_state = 0 ;
			dcon_tk_w.r_no[2] ++ ;
			dcon_tk_w.r_no[3] = ret ;
			break ;
		case 3 :
			Net_mode_state = 2 ;
			dcon_tk_w.r_no[2] ++ ;
			dcon_tk_w.r_no[3] = ret ;
			break ;
		case 2 :
		case 4 :
			dcon_tk_w.r_no[2] ++ ;
			dcon_tk_w.r_no[3] = ret ;
			break ;
		case 5 :
			dcon_exit() ;
			return ;
		}
		break ;
	case 2 :
		net_2_jmp[dcon_tk_w.r_no[3]]() ;
		break ;
	}
}

/* the network's settings looked at */
void new_connect( void )
{
	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		dcon_tk_w.r_no[4] ++ ;
		Dcon_Work_Init() ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
		network_work.mode = 0 ;
	case 1 :
		switch( netEnter_UserInfomarion( &network_work ) ){
		case 0 :
			dcon_tk_w.r_no[2] = 2 ;
			dcon_tk_w.r_no[3] = 1 ;
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[5] = 0 ;
			break ;
		case 1 :
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[4] = 0 ;
			break ;
		}
		break ;
	}
}

void change_connect( void )
{
	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		dcon_tk_w.r_no[4] ++ ;
		Dcon_Work_Init() ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
		network_work.mode = 1 ;
	case 1 :
		switch( netEnter_UserInfomarion( &network_work ) ){
		case 0 :
			dcon_tk_w.r_no[2] = 2 ;
			dcon_tk_w.r_no[3] = 1 ;
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[5] = 0 ;
			break ;
		case 1 :
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[4] = 0 ;
			break ;
		}
		break ;
	}
}

void continue_connect( void )
{
	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		dcon_tk_w.r_no[4] ++ ;
		Dcon_Work_Init() ;
		memset( &dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
	case 1 :
		dcon_tk_w.r_no[1] ++ ;
		dcon_tk_w.r_no[2] = 0 ;
		dcon_tk_w.r_no[3] = 0 ;
		dcon_tk_w.r_no[4] = 0 ;
		dcon_tk_w.r_no[5] = 0 ;
		break ;
	}
}

void rules_and_regulation( void )
{
	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		dcon_tk_w.r_no[4] ++ ;
		Dcon_Work_Init() ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
	case 1 :
		switch( nwSetMenu_RulesAndRegulation( &network_work ) ){
		case 0 :
			Dcon_Work_Init() ;
			dcon_tk_w.r_no[2] = 0 ;
			net_char_load( dcon_tk_w.r_no[4] = 0 ) ;	/* the step and the texture both 0 */
			break ;
		case -1 :
			break ;
		}
		break ;
	}
}

void mess_setting( void )
{
	Uint32 i ;

	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		dcon_tk_w.r_no[4] ++ ;
		Dcon_Work_Init() ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
		memset( keep_mess, 0, sizeof( keep_mess ) ) ;
		for( i = 0 ; i < 6 ; i ++ ){
			memcpy( NtsDISP_USER_MESS[i].text, NtsDISP_USER_MESS_G[i].text, sizeof( NtsDISP_USER_MESS[i].text ) ) ;
			memcpy( keep_mess[i].text, NtsDISP_USER_MESS_G[i].text, sizeof( keep_mess[i].text ) ) ;
		}
	case 1 :
		switch( nwSetMenu_BalloonMessage( &network_work ) ){
		case 1 :
			dcon_tk_w.r_no[4] ++ ;
			return ;
		case -2 :
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[4] = 0 ;
			return ;
		}
		break ;
	case 2 :
		dcon_tk_w.r_no[4] ++ ;
		memory_card_move_init() ;
		break ;
	case 3 :
		if( memory_card_move( CARD_SYS | CARD_SAVE ) ){
			Dcon_Work_Init() ;
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[4] = 0 ;
			net_char_load( 0 ) ;
		} else {
			net_disp_set = 1 ;
			GameTransSet( scene_disp_c ) ;
		}
		break ;
	}
}

void network_data_load( void )
{
	dcon_tk_w.r_no[1] ++ ;
	dcon_tk_w.r_no[2] = 0 ;
	dcon_tk_w.r_no[3] = 0 ;
	dcon_tk_w.r_no[4] = 0 ;
}

void network_rules_and_regulation( void )
{
	switch( dcon_tk_w.r_no[2] ){
	case 0 :
		dcon_tk_w.r_no[2] ++ ;
		Dcon_Work_Init() ;
		memset( &dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
	case 1 :
		switch( go_kiyaku( &dcon_free_w ) ){
		case 1 :
			dcon_tk_w.r_no[1] ++ ;
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[3] = 0 ;
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[5] = 0 ;
			break ;
		case 2 :
			dcon_tk_w.r_no[1] = 2 ;
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[3] = 0 ;
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[5] = 0 ;
			break ;
		}
		break ;
	}
}

/* the connection, the game over the network, and the ways it ends */
void network_connect( void )
{
	Sint8 ret ;

	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		switch( dcon_tk_w.r_no[5] ){
		case 0 :
			Dcon_Work_Init() ;
			dcon_tk_w.r_no[5] ++ ;
			net_char_load( 1 ) ;
			modem_connect_init() ;
			shutdown_flag = 0 ;
			memset( &dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
			CpSnd_BGM_fade_out( 30, 0 ) ;
			dcon_tk_w.timer[0] = 32 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_bgm_on = 0 ;
			dcon_tk_w.r_no[4] ++ ;
			dcon_tk_w.r_no[5] = 0 ;
			break ;
		}
		break ;
	case 1 :
		ret = modem_connect() ;
		switch( ret ){
		case 0 :
			break ;
		case 1 :
		case 2 :
			break ;
		case 3 :
			dcon_tk_w.r_no[4] ++ ;
			modem_IO_sync_init() ;
			break ;
		case -1 :
			Set_DirectModemError( 37 ) ;
			break ;
		case -2 :
			Set_DirectModemError( 8 ) ;
			break ;
		case -20 :
		case -3 :
			Set_DirectModemError( 8 ) ;
			break ;
		case -4 :
			Set_DirectModemError( 10 ) ;
			break ;
		case -5 :
			Set_DirectModemError( 37 ) ;
			break ;
		case -6 :
			Set_DirectModemError( 8 ) ;
			break ;
		case -18 :
		case -7 :
			Set_DirectModemError( 7 ) ;
			break ;
		case -8 :
			Set_PPPModemError( 75 ) ;
			break ;
		case -9 :
			if( !modem_finish() ) dcon_exit2() ;
			break ;
		case -10 :
			Set_DirectModemError( 68 ) ;
			break ;
		case -16 :
			Set_DirectModemError( 79 ) ;
			break ;
		case -11 :
			dcon_exit3() ;
			break ;
		case -12 :
			dcon_tk_w.timer[0] = 0 ;
			dcon_tk_w.r_no[4] = 14 ;
			dcon_tk_w.r_no[5] = 0 ;
			break ;
		case -13 :
			Set_PPPModemError( 41 ) ;
			break ;
		case -14 :
			Set_PPPModemError( 8 ) ;
			break ;
		case -15 :
			break ;
		case -17 :
			Set_PPPModemError( 80 ) ;
			break ;
		case -19 :
			Set_PPPModemError( 54 ) ;
			break ;
		}
		return ;
	case 2 :
		ret = match_IO_sync() ;
		if( ret < 0 ) Set_DirectModemError( 43 ) ;
		if( SYN_RET == 5 ){
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
			Sys->game_timer = 0 ;
			Sys->system_timer = 0 ;
			Sys->here_disable = 1 ;
			Sys->event_flag = 1 ;
			Sys->continue_on = 0 ;
			Sys->cs_player_flag = 3 ;
			GameEntrance( 3 ) ;
			Work_init_all() ;
			Palette_Init() ;
			Texture_Init() ;
		}
		break ;
	case 3 :
		switch( dcon_tk_w.r_no[5] ){
		case 0 :
			if( modem_finish() ) break ;
			dcon_tk_w.r_no[5] ++ ;
			dcon_tk_w.timer[0] = 900 ;
			screen_init() ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 540 ) break ;
			if( -- dcon_tk_w.timer[0] >= 0 && !tk_sw_on_ck( 0x1010 ) ) break ;
			dcon_tk_w.r_no[5] ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			shutdown_flag = 0 ;
			ret_lobby_init( 0 ) ;
			break ;
		}
		break ;
	case 4 :
		switch( dcon_tk_w.r_no[5] ){
		case 0 :
			screen_fade_set( 0xff000000, 1, SCREEN_FADE_IN ) ;
			dcon_tk_w.r_no[5] ++ ;
			Dcon_Work_Init() ;
			tk_bg_set() ;
			dcon_tk_w.timer[0] = 0 ;
			tk_disp_dialog( dcon_tk_w.mes ) ;
			break ;
		case 1 :
			dcon_tk_w.timer[0] ++ ;
			if( dcon_tk_w.timer[0] >= 480 ){
				dcon_tk_w.r_no[5] ++ ;
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			}
			else if( dcon_tk_w.timer[0] >= 60 && tk_sw_on_ck( KEY_MK ) || tk_sw_on_ck( 0x1010 ) ){
				dcon_tk_w.r_no[5] ++ ;
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			}
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_exit2() ;
			break ;
		}
		break ;
	case 14 :
		switch( dcon_tk_w.r_no[5] ){
		case 0 :
			dcon_tk_w.r_no[5] ++ ;
			Dcon_Work_Init() ;
			tk_bg_set() ;
			Vs_Cnt_0 = 0 ;
			Vs_Cnt_1 = 0 ;
			tk_disp_dialog2( 78, &Vs_Cnt_1 ) ;
			screen_fade_set( 0xff000000, 1, SCREEN_FADE_IN ) ;
		case 1 :
			if( ++ Vs_Cnt_0 < 32 ) break ;
			dcon_tk_w.r_no[5] ++ ;
		case 2 :
			tk_lever_ck( &Vs_Cnt_1, 1, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				dialog_signal = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				Vs_Cnt_0 = 16 ;
				dcon_tk_w.r_no[5] ++ ;
			}
			break ;
		case 3 :
			if( -- Vs_Cnt_0 > 0 ) break ;
			dcon_tk_w.r_no[5] ++ ;
			dcon_tk_w.timer[0] = 20 ;
			if( !Vs_Cnt_1 ) screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			else screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( Vs_Cnt_1 == 0 ) ret_lobby_init( 0 ) ;
			else dcon_exit2() ;
			break ;
		}
	}
}

/* the network game ends with a message */
void Set_DirectModemError( Sint8 mes )
{
	if( COM_R_No_0 == 21 ) NET_FLAG = 3 ;
	dcon_tk_w.r_no[4] = 3 ;
	dcon_tk_w.r_no[5] = 0 ;
	dcon_tk_w.timer[0] = 600 ;
	Dcon_Work_Init() ;
	tk_bg_set() ;
	tk_disp_dialog( mes ) ;
	screen_fade_set( 0xff000000, 1, SCREEN_FADE_IN ) ;
}

/* the message shown, then back to the menu */
void Set_PPPModemError( Uint8 mes )
{
	dcon_tk_w.r_no[4] = 4 ;
	dcon_tk_w.r_no[5] = 0 ;
	dcon_tk_w.mes = mes ;
}

/* the sides' keys for the menus: the R trigger as the A button */
void tk_sw_set( void )
{
	net_pad[0].old = net_pad[0].on ;
	net_pad[0].on = Psw[0].new ;
	net_pad[0].on &= 0x877f ;
	if( port_peri[0]->support & 0x101 ){
		if( net_pad[0].on & 0x40 ) net_pad[0].on = net_pad[0].on & 0xffbf | 0x1000 ;
		if( net_pad[0].old & 0x40 ) net_pad[0].old = net_pad[0].old & 0xffbf | 0x1000 ;
	}
	net_pad[0].trg = ~net_pad[0].old & net_pad[0].on ;
	net_pad[1].on = Psw[1].new ;
	net_pad[1].old = Psw[1].old ;
	if( port_peri[1]->support & 0x101 ){
		if( net_pad[1].on & 0x40 ) net_pad[1].on = net_pad[0].on & 0xffbf | 0x1000 ;
		if( net_pad[1].old & 0x40 ) net_pad[1].old = net_pad[0].old & 0xffbf | 0x1000 ;
	}
	net_pad[1].trg = ~net_pad[1].old & net_pad[1].on ;
}

/* the textures of the network game's screens */
void net_char_load( Uint8 no )
{
	switch( no ){
	case 0 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_1 ) ;
		scene_file_set( SCENE_NET_COMMON ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		ask_file_load() ;
		break ;
	case 1 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_2 ) ;
		scene_file_set( SCENE_NET_COMMON ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		ask_file_load() ;
		break ;
	case 2 :
	case 3 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_RESULT ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		break ;
	case 4 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_HELP ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		break ;
	case 5 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_HOME ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		ask_file_load() ;
		break ;
	}
}

/* the console's network settings read */
void net_info_init( void )
{
	net_info_ret = -3 ;
	if( ( net_inf_ret = ntInfInit( NULL, 0 ) ) == 0 ){
		net_info_ret = ntInfGetNetworkInfo( &net_info_p ) ;
		if( net_info_ret != -3 ){
			net_info = *net_info_p ;
			net_info_p = &net_info ;
		}
		ntInfExit() ;
	}
}

/* the console has network settings */
Sint32 net_info_ck( void )
{
	if( net_info_ret == 0 ) return 1 ;
	return 0 ;
}

/* the words a name may not be (name_code's) */
char *ng_word_tbl[54] = {
	"", "AHO", "AHOAHO", "SEX", "SEXSEX", "HIV", "HIVHIV", "FUC", "FUCFUC",
	"FUK", "FUKFUK", "ASS", "ASSASS", "AUM", "AUMAUM", "DIE", "DIEDIE", "ETA",
	"ETAETA", "IRA", "IRAIRA", "OSI", "OSIOSI", "OSHI", "OSHIOSHI", "PEE", "PEEPEE",
	"PIS", "PISPIS", "PLO", "PLOPLO", "AAA", "AAAA", "AAAAA", "AAAAAA", "AAAAAAA",
	"AAAAAAAA", "666", "KKK", "XXX", "FUCK", "FUCKFUCK", "FUCKYOU", "KILL", "KILLKILL",
	"KILLYOU", "BITCH", "OMEKO", "OMECO", "OMANKO", "OMANCO", "CHINKO", "CHINCO", "KINTAMA"
} ;

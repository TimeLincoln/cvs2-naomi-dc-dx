/* The home game's network mode: its menu of the network game, the modem's settings, the home page, the
   home page's file and the direct line, with its pieces and help. */
#include "dc.h"
#include "scr.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern void demo_exit_sub( void ) ;
extern void sel_item00_set( void ) ;	/* the select's background */
extern void GameEntrance( int pl_bit ) ;	/* the home attract's: a side starts a game */
extern int joy_ok_ck_each( Sint8 id ) ;	/* the side pressed its decide button */
extern int joy_cancel_ck_each( Sint8 id ) ;	/* and its cancel button */
extern void SwitchToPassport( void ) ;	/* the browser started */

/* the network game (net_main.c) */
extern void net_char_load( Uint8 no ) ;
extern Sint32 net_info_ck( void ) ;
extern void dcon_task_init( void ) ;
extern Sint32 dcon_task( void ) ;
extern void tk_sw_set( void ) ;
extern Sint8 modem_connect_init( void ) ;
extern Sint8 modem_connect( void ) ;
extern void modem_IO_sync_init( void ) ;
extern Sint8 match_IO_sync( void ) ;

/* the network game's other modules */
extern Sint32 tk_lever_ck( Sint16 *p, Uint8 max, Uint8 mode ) ;
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Dcon_Work_Init( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern Sint16 nwSetMenu_ModemSetting( NET_FILE *file ) ;	/* the modem's settings: 0 set, -1 still running, -2 left */

extern Sint8 net_outside_flag ;	/* an outside line is dialled first */
extern char net_outside_no[] ;	/* its number */
extern Sint8 DialType ;	/* the dial type: 0 tone, 1 pulse */
extern Uint8 shutdown_flag ;
extern Sint8 COM_RET ;	/* how the connection went: below 0 why it failed */
extern Sint8 SYN_RET ;
extern Uint8 Net_mode_state ;
extern Sint16 Vs_Cnt_0 ;
extern Uint8 net_mdm_kind ;
extern Uint8 net_mdm_loaded ;	/* the modem's settings were read from the memory card */
extern Uint8 net_sys_port, net_sys_slot ;
extern Uint8 net_disp_set ;	/* set when a step chose this frame's drawing */
extern Uint8 net_move_skip ;	/* set when a step moved the works itself */
extern Uint8 dialog_signal ;

void NetworkModeMain( void ) ;
static void network_mode00( void ) ;
static void network_mode01( void ) ;
static void network_mode02( void ) ;
static void network_mode03( void ) ;
static void network_mode04( void ) ;
static int modem_setting( void ) ;
static int net_hp_file( void ) ;
static Uint16 menu_sw_get( void ) ;
static void net_menu_mv( PLAYER_WORK *w ) ;
static void net_menu_mv00( PLAYER_WORK *w ) ;
static void mdl_blink_init( PLAYER_WORK *w ) ;
static void mdl_blink_sub( PLAYER_WORK *w ) ;
static void net_menu_mv01( PLAYER_WORK *w ) ;
static void net_menu_mv02( PLAYER_WORK *w ) ;
static void net_menu_mv03( PLAYER_WORK *w ) ;
static void net_menu_mv04( PLAYER_WORK *w ) ;
static void net_menu_mv05( PLAYER_WORK *w ) ;
static void menu_model_set( void ) ;
static void message_disp( void ) ;
static int netfile_load_move( void ) ;

static Sint8 tmp_buff[4] ;	/* [0] the choice a hand's piece points at, [1] set while it is shown */
static Sint32 unk_8C265830 ;	/* unused */

/****************************************************************/
/*			The network mode, each frame						*/
/****************************************************************/
void NetworkModeMain( void )
{
	static void ( *net_menu_jmp[] )( void ) = {
		network_mode00, network_mode01, network_mode02, network_mode03, network_mode04, network_mode00, network_mode00,
	} ;

	net_disp_set = 0 ;
	net_move_skip = 0 ;
	net_menu_jmp[Sys->r_no_3]() ;
	if( !net_move_skip ){
		Work_move( 5 ) ;
		Work_move( 3 ) ;
	}
	if( !net_disp_set ) GameTransSet( scene_disp_h ) ;
}

/* the menu set up, with the cursor on the network game */
static void network_mode00( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->r_no_7 = 0 ;
	tmp_buff[0] = 0 ;
	tmp_buff[1] = 0 ;
	tmp_buff[2] = 0 ;
	tmp_buff[3] = 0 ;
	Work_init_all() ;
	net_char_load( 5 ) ;
	menu_model_set() ;
	sel_item00_set() ;
}

/* the fade in, then the cursor (Sys->r_no_7) moved over the choices, the home page's left out
   without the console's network settings, and one chosen */
static void network_mode01( void )
{
	Sint32 info ;
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		screen_fade_set( -1, 16, SCREEN_FADE_IN ) ;
		break ;
	case 1:
		if( screen_fade_ck() ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 2:
		Sys->r_no_4 ++ ;
		break ;
	case 3:
		if( joy_cancel_ck_each( ( Sys->cs_player_flag - 1 ) & 1 ) ){
			if( Sys->r_no_7 != 4 ){
				Sys->r_no_7 = 4 ;
				CpSnd_cm_sd_Req( 0x93, 8 ) ;
				break ;
			}
		}
		info = net_info_ck() ;
		if( !Sys->cnt_1 ){
			sw = menu_sw_get() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_1 = 10 ;
				CpSnd_cm_sd_Req( 0x90, 8 ) ;
				if( sw & KEY_UP ){
					Sys->r_no_7 -- ;
					if( Sys->r_no_7 == 2 && !info ) Sys->r_no_7 -- ;
					if( Sys->r_no_7 < 0 ) Sys->r_no_7 = 4 ;
				}
				if( sw & KEY_DOWN ){
					Sys->r_no_7 ++ ;
					if( Sys->r_no_7 == 2 && !info ) Sys->r_no_7 ++ ;
					if( Sys->r_no_7 > 4 ) Sys->r_no_7 = 0 ;
				}
			} else if( joy_ok_ck_each( ( Sys->cs_player_flag - 1 ) & 1 ) ){
				Sys->r_no_4 ++ ;
				CpSnd_cm_sd_Req( 0x92, 8 ) ;
			}
		} else Sys->cnt_1 -- ;
		message_disp() ;
		break ;
	case 4:
		Sys->r_no_4 ++ ;
		if( Sys->r_no_7 == 2 ) screen_fade_set( 0, 16, SCREEN_FADE_OUT ) ;
		else if( Sys->r_no_7 != 4 ) screen_fade_set( -1, 16, SCREEN_FADE_OUT ) ;
		break ;
	case 5:
		if( screen_fade_ck() ) break ;
		Sys->r_no_3 ++ ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		break ;
	}
}

/* the choice run: the network game, the modem's settings, the home page's file, the home page, the
   direct line, or back to the mode menu */
static void network_mode02( void )
{
	switch( Sys->r_no_7 ){
	case 0:
		switch( Sys->r_no_4 ){
		case 0:
			Sys->r_no_4 ++ ;
			Sys->r_no_6 = 0 ;
			dcon_task_init() ;
			break ;
		case 1:
			if( netfile_load_move() ) Sys->r_no_4 ++ ;
			break ;
		case 2:
			switch( dcon_task() ){
			case 0:
				break ;
			case 1:
				demo_exit_sub() ;
				break ;
			case 2:
				Sys->r_no_3 = 0 ;
				Sys->r_no_4 = 0 ;
				Sys->r_no_5 = 0 ;
			}
			break ;
		}
		break ;
	case 1:
		switch( modem_setting() ){
		case 0:
			break ;
		case 1:
			Sys->r_no_7 = 0 ;
			Sys->r_no_4 = 2 ;
			dcon_task_init() ;
			break ;
		case 2:
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
			break ;
		}
		break ;
	case 3:
		if( net_hp_file() ){
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
		}
		break ;
	case 2:
		switch( Sys->r_no_4 ){
		case 0:
			Sys->r_no_4 ++ ;
			break ;
		case 1:
			if( net_info_ck() ) SwitchToPassport() ;
			break ;
		}
		GTrPrint( 240, 176, 1, "HOME  PAGE" ) ;
		break ;
	case 5:
		Sys->r_no_3 = 4 ;
		Sys->r_no_4 = 0 ;
		break ;
	case 4:
		Sys->r_no_3 ++ ;
		screen_fade_set( -1, 16, SCREEN_FADE_OUT ) ;
		break ;
	}
}

/* back to the mode menu once the fade is done */
static void network_mode03( void )
{
	if( !screen_fade_ck() ) demo_exit_sub() ;
}

/* the direct line: the connection made, then the game started for both sides */
static void network_mode04( void )
{
	switch( Sys->r_no_4 ){
	case 0:
		net_mdm_kind = 1 ;
		Sys->r_no_4 ++ ;
		modem_connect_init() ;
		shutdown_flag = 0 ;
		Net_mode_state = 0 ;
		break ;
	case 1:
		modem_connect() ;
		if( COM_RET == 3 ){
			Sys->r_no_4 ++ ;
			modem_IO_sync_init() ;
		} else if( COM_RET < 0 ) GTrPrint( 140, 280, 1, "OOPS! CONNECTION FAILED. (%d)", COM_RET ) ;
		break ;
	case 2:
		match_IO_sync() ;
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
		}
		break ;
	}
}

/* the modem's settings: 1 to go on to the network game, 2 back to the menu */
static int modem_setting( void )
{
	int ret = 0 ;

	switch( Sys->r_no_5 ){
	case 0:
		Sys->r_no_5 ++ ;
		Sys->r_no_6 = 0 ;
		break ;
	case 1:
		if( netfile_load_move() ){
			Sys->r_no_5 ++ ;
			Work_init_all() ;
			Dcon_Work_Init() ;
			net_char_load( 5 ) ;
		}
		break ;
	case 2:
		Sys->r_no_5 ++ ;
		Work_init_all() ;
		Dcon_Work_Init() ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
		nwSetMenu_ModemSetting( &network_work ) ;
		break ;
	case 3:
		switch( nwSetMenu_ModemSetting( &network_work ) ){
		case 0:
			Sys->r_no_5 = 4 ;
			break ;
		case -1:
			break ;
		case -2:
			Sys->r_no_5 = 5 ;
			break ;
		}
		break ;
	case 4:
		Work_init_all() ;
		Sys->r_no_5 = 0 ;
		menu_model_set() ;
		sel_item00_set() ;
		ret = 1 ;
		break ;
	case 5:
		Work_init_all() ;
		Sys->r_no_5 = 0 ;
		menu_model_set() ;
		sel_item00_set() ;
		ret = 2 ;
		break ;
	}
	return ret ;
}

/* the home page's file saved to the memory card, then the menu set up again: 1 once done */
static int net_hp_file( void )
{
	int ret = 0 ;

	switch( Sys->r_no_5 ){
	case 0:
		Sys->r_no_5 ++ ;
		memory_card_move_init() ;
		break ;
	case 1:
		if( memory_card_move( CARD_UPLOAD | CARD_SAVE ) ) Sys->r_no_5 ++ ;
		net_disp_set = 1 ;
		GameTransSet( scene_disp_c ) ;
		break ;
	case 2:
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		nfInit( 2 ) ;
		ask_file_load() ;
		scene_file_set( SCENE_NET_HOME ) ;
		scene_file_set( SCENE_COMMON ) ;
		menu_model_set() ;
		sel_item00_set() ;
		Sys->r_no_5 ++ ;
		break ;
	case 3:
		ret = 1 ;
		break ;
	}
	return ret ;
}

/* the keys pressed or repeated by the sides that may choose */
static Uint16 menu_sw_get( void )
{
	Uint16 sw = 0 ;

	if( Sys->cs_player_flag & 1 ) sw |= Psw[0].repeat | Psw[0].on ;
	if( Sys->cs_player_flag & 2 ) sw |= Psw[1].repeat | Psw[1].on ;
	return sw ;
}

/* the menu's pieces, run by kind (id) */
static void net_menu_mv( PLAYER_WORK *w )
{
	static void ( *net_obj_jmp[] )( PLAYER_WORK *w ) = {
		net_menu_mv00, net_menu_mv01, net_menu_mv02, net_menu_mv03, net_menu_mv04, net_menu_mv05,
	} ;

	/* a model's bytes: id its routine (net_obj_jmp), type its number */
	net_obj_jmp[w->id]( w ) ;
}

/* the title */
static void net_menu_mv00( PLAYER_WORK *w )
{
	static VEC3 net_obj_0_pos[2] = { { 0.0f, -160.0f, -15.0f }, { 0.0f, 0.0f, 0.0f } } ;
	static Sint8 net_obj_0_model[2] = { 11, 22 } ;

	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_POS ;
		w->pos = net_obj_0_pos[w->type] ;
		w->obj_no = net_obj_0_model[w->type] ;
		w->obj = scene_head->obj[net_obj_0_model[w->type]] ;
	}
}

/* a frame's blink started: dark, and growing back */
static void mdl_blink_init( PLAYER_WORK *w )
{
	w->timer1 = 30 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->scale.x = w->scale.y = w->scale.z = 1.0f ;
	w->spd.x = 0.15f / w->timer1 ;
	w->spd.z = 1.0f / w->timer1 ;
}

/* and run, turned back each 30 frames */
static void mdl_blink_sub( PLAYER_WORK *w )
{
	if( -- w->timer1 < 0 ){
		w->timer1 = 30 ;
		w->spd.x = -w->spd.x ;
		w->spd.z = -w->spd.z ;
	} else {
		w->scale.x += w->spd.x ;
		w->scale.y = w->scale.x ;
		w->col.r += w->spd.z ;
		w->col.g = w->col.b = w->col.r ;
	}
}

/* the frames, opened downwards; the first and third blink */
static void net_menu_mv01( PLAYER_WORK *w )
{
	static Uint8 net_obj_1_model[4] = { 12, 13, 14, 15 } ;
	static VEC3 net_obj_1_pos[4] = {
		{ -170.0f, 80.0f, -14.0f }, { -170.0f, 80.0f, -12.0f }, { -170.0f, 80.0f, -13.0f }, { -170.0f, 80.0f, -11.0f },
	} ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->obj_no = net_obj_1_model[w->type] ;
		w->obj = scene_head->obj[net_obj_1_model[w->type]] ;
		w->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		w->pos = net_obj_1_pos[w->type] ;
		w->scale.x = w->scale.z = 1.0f ;
		w->scale.y = 0.0f ;
		w->timer0 = 20 ;
		w->spd.y = 1.0f / w->timer0 ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		break ;
	case 1:
		w->scale.y += w->spd.y ;
		if( -- w->timer0 > 0 ) break ;
		w->scale.y = 1.0f ;
		w->routine_0 ++ ;
		w->draw_type &= ~OBJ_SCALE ;
		if( !w->type || w->type == 2 ) mdl_blink_init( w ) ;
		break ;
	case 2:
		if( !w->type || w->type == 2 ) mdl_blink_sub( w ) ;
		break ;
	}
}

/* a choice's bar, flashing while the cursor is on it */
static void net_menu_mv02( PLAYER_WORK *w )
{
	static Float net_obj_2_y[5] = { 130.0f, 80.0f, 30.0f, -20.0f, -70.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->obj_no = 16 ;
		w->obj = scene_head->obj[16] ;
		w->draw_type |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		w->pos.x = 0.0f ;
		w->pos.z = -15.0f ;
		w->pos.y = net_obj_2_y[w->type] ;
		w->col.r = 1.0f ;
		w->col.g = 0.1875f ;
		w->col.b = 0.0f ;
		break ;
	case 1:
		if( w->type == Sys->r_no_7 ){
			if( !w->routine_1 ){
				w->routine_1 ++ ;
				w->col.r = 1.0f ;
				w->col.a = 1.0f ;
				w->timer0 = 30 ;
				w->spd.x = -1.0f / w->timer0 ;
			}
			w->col.a += w->spd.x ;
			if( -- w->timer0 > 0 ) break ;
			w->timer0 = 30 ;
			w->spd.x = -w->spd.x ;
		} else {
			w->routine_1 = 0 ;
			w->col.r = 0.5f ;
			w->col.a = 1.0f ;
		}
		break ;
	}
}

/* a choice's name, lit while the cursor is on it */
static void net_menu_mv03( PLAYER_WORK *w )
{
	static Uint8 net_obj_3_model[5] = { 17, 18, 19, 20, 21 } ;

	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->obj_no = net_obj_3_model[w->type] ;
		w->obj = scene_head->obj[net_obj_3_model[w->type]] ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
	}
	if( w->type == Sys->r_no_7 ) w->col.r = w->col.g = w->col.b = 1.0f ;
	else w->col.r = w->col.g = w->col.b = 0.5f ;
}

/* a hand pointing at its choice (not set by this mode) */
static void net_menu_mv04( PLAYER_WORK *w )
{
	static VEC3 net_obj_4_pos[4] = {
		{ -40.0f, 113.0f, 0.5f }, { 60.0f, 113.0f, 0.5f }, { -52.0f, 53.0f, 0.5f }, { 16.0f, 53.0f, 0.5f },
	} ;
	PLAYER_WORK *mw = w->ef_w ;

	if( !w->routine_0 ){
		w->in_screen = 0 ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_POS ;
		w->obj_no = w->type + 28 ;
		w->obj = scene_head->obj[w->type + 28] ;
	}
	if( tmp_buff[0] == w->type && tmp_buff[1] ){
		w->in_screen = 1 ;
		w->pos = net_obj_4_pos[w->type * 2 + mw->be_flag] ;
	}
}

/* a model chosen by its master's be_flag (not set by this mode) */
static void net_menu_mv05( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->ef_w ;

	if( !w->routine_0 ){
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		w->timer0 = mw->be_flag ;
		w->obj_no = w->type * 2 + mw->be_flag + 30 ;
		w->obj = scene_head->obj[w->type * 2 + 30 + mw->be_flag] ;
	}
	if( w->timer0 != mw->be_flag ){
		w->obj_no = w->type * 2 + mw->be_flag + 30 ;
		w->obj = scene_head->obj[w->type * 2 + 30 + mw->be_flag] ;
	}
}

/* the menu's pieces: the title, the frames, and each choice's bar and name */
static void menu_model_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = net_menu_mv ;
	w->id = 0 ;
	w->type = 0 ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = net_menu_mv ;
		w->id = 1 ;
		w->type = i ;
	}
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = net_menu_mv ;
		w->id = 2 ;
		w->type = i ;
	}
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = net_menu_mv ;
		w->id = 3 ;
		w->type = i ;
	}
}

/* the choice's help, two lines */
static void message_disp( void )
{
	static char *net_help_str[6][2] = {
		/* the network game: to the game's server, to play over the network */
		{ "\x91\xce\x90\xed\x83\x54\x81\x5b\x83\x6f\x81\x5b\x82\xc9\x90\xda\x91\xb1\x82\xb5\x82\xc4\x92\xca\x90\x4d\x91\xce\x90\xed",
		  "\x82\xf0\x8d\x73\x82\xa4\x8e\x96\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7\x81\x42\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40" },
		/* the modem's settings */
		{ "\x83\x82\x83\x66\x83\x80\x82\xcc\x90\xdd\x92\xe8\x82\xf0\x8d\x73\x82\xa2\x82\xdc\x82\xb7\x81\x42", "\x81\x40" },
		/* the home page: Capcom vs. SNK 2's */
		{ "\x82\x62\x82\x60\x82\x6f\x82\x62\x82\x6e\x82\x6c\x20\x82\x75\x82\x72\x81\x44\x82\x72\x82\x6d\x82\x6a\x20\x82\x51", "\x82\x67\x82\x6f\x82\xd6\x90\xda\x91\xb1\x82\xb5\x82\xdc\x82\xb7\x81\x42" },
		/* its file: the one to send to the home page */
		{ "\x82\x62\x82\x60\x82\x6f\x82\x62\x82\x6e\x82\x6c\x20\x82\x75\x82\x72\x81\x44\x82\x72\x82\x6d\x82\x6a\x20\x82\x51", "\x82\x67\x82\x6f\x82\xd6\x93\x6f\x98\x5e\x82\xb7\x82\xe9\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xf0\x8d\xec\x90\xac\x82\xb5\x82\xdc\x82\xb7\x81\x42" },
		/* back to the mode menu */
		{ "\x83\x82\x81\x5b\x83\x68\x83\x5a\x83\x8c\x83\x4e\x83\x67\x82\xc9\x96\xdf\x82\xe8\x82\xdc\x82\xb7\x81\x42", "\x81\x40" },
		/* the direct line */
		{ "\x8d\xa1\x83\x58\x83\x4f\x8c\x4e\x82\xe0\x82\xbf\x82\xe5\x82\xc1\x82\xaf\x82\xc2\x81\x42", "\x81\x40" },
	} ;
	static char **net_help[6] = {
		net_help_str[0], net_help_str[1], net_help_str[2], net_help_str[3], net_help_str[4], net_help_str[5],
	} ;
	char str[80] ;
	char **msg ;

	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 0.8f, 0.8f ) ;
	msg = net_help[Sys->r_no_7] ;
	strcpy( str, msg[0] ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 372.0f, 11.91f, str ) ;
	strcpy( str, msg[1] ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 400.0f, 11.91f, str ) ;
}

/* the modem opened, its settings read from the memory card: 1 once done, or failed */
static int netfile_load_move( void )
{
	tk_sw_set() ;
	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		Vs_Cnt_0 = 0 ;
		net_mdm_loaded = 0 ;
		net_sys_port = 0 ;
		net_sys_slot = 0 ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		dcon_tk_w.timer[0] = 60 ;
		screen_fade_set( -1, 60, SCREEN_FADE_IN ) ;
		break ;
	case 1:
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			Sys->r_no_6 ++ ;
			dcon_tk_w.timer[0] = 32 ;
			tk_disp_dialog2( 55, &Vs_Cnt_0 ) ;
		}
		break ;
	case 2:
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) Sys->r_no_6 ++ ;
		break ;
	case 3:
		tk_lever_ck( &Vs_Cnt_0, 1, SEL_UD_STOP ) ;
		if( tk_sw_on_ck( 0x1010 ) ){
			dialog_signal = 1 ;
			Sys->r_no_6 ++ ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( tk_sw_on_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			Sys->r_no_6 = 7 ;
			goto close ;
		}
		break ;
	case 4:
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			Sys->r_no_6 ++ ;
		close:
			tk_erase_dialog( 55 ) ;
			dcon_tk_w.timer[0] = 60 ;
			screen_fade_set( -1, 60, SCREEN_FADE_OUT ) ;
		}
		break ;
	case 5:
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			Dcon_Work_Init() ;
			if( !Vs_Cnt_0 ){
				Sys->r_no_6 ++ ;
				memory_card_move_init() ;
			} else return 1 ;
		}
		break ;
	case 6:
		if( memory_card_move( CARD_NET | CARD_LOAD ) ){
			if( mc_w.result >= 0 ){
				net_mdm_loaded = 1 ;
				net_sys_port = mc_w.slot ;
				net_sys_slot = mc_w.port ;
				memcpy( net_rival_rec, CS_net_Tomodachi, sizeof( net_rival_rec ) ) ;
				memcpy( net_outside_no, CS_outside_number, 5 ) ;
				DialType = CS_tone_pulse ;
				net_outside_flag = CS_outside_flag ;
			} else {
				net_mdm_loaded = 0 ;
				net_sys_port = 0 ;
				net_sys_slot = 0 ;
			}
			Sys->r_no_6 ++ ;
			Work_init_all() ;
			return 1 ;
		} else {
			net_disp_set = 1 ;
			GameTransSet( scene_disp_c ) ;
		}
		break ;
	case 7:
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			Sys->r_no_6 ++ ;
			return 1 ;
		}
		break ;
	}
	return 0 ;
}

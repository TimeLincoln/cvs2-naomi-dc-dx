/* The options' button page: each side's six buttons given one of thirteen uses, its pack's vibration on
   or off, and the defaults; its works, run by bt_mode_move. */
#include "dc.h"
#include "scr.h"
#include "key.h"

extern int joy_ok_ck_each( Sint8 id ) ;	/* decide pressed on side's pad */
extern int joy_cancel_ck_each( Sint8 id ) ;

void button_config_move( void ) ;
static void button_conf_input_check( Sint8 id, Sint16 *index ) ;
static int button_conf_pad_check( Sint8 side, Sint16 *cur ) ;
static void restore_button_config( void ) ;
static void bt_mode_move( PLAYER_WORK *w ) ;
static void bt_model_000( PLAYER_WORK *w ) ;
static void bt_model_001( PLAYER_WORK *w ) ;
static void bt_model_002( PLAYER_WORK *w ) ;
static void bt_model_003( PLAYER_WORK *w ) ;
static void bt_model_004( PLAYER_WORK *w ) ;
static void button_set00( void ) ;

/* a work of the page: its routine, its model, its side, its row and which of a row's choices */
typedef struct KEY_OBJ_DATA {
	Sint8	kind ;
	Uint8	model ;
	Sint8	side ;
	Sint8	row ;
	Sint8	no ;
} KEY_OBJ_DATA ;

/* the buttons' colours */
static NLCOLOR col_tbl[5] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 0.3f }, { 1.0f, 0.3f, 1.0f, 0.3f },
	{ 1.0f, 1.0f, 0.3f, 0.3f }, { 1.0f, 0.3f, 0.5f, 1.0f },
} ;

/* each side's buttons' uses and its vibration, as edited */
static Uint16 button_config_buff[2][9] ;

void button_config_move( void )
{
	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		button_config_buff[0][0] = *CS_Option_Work.key_conf[0].key ;
		button_config_buff[0][1] = CS_Option_Work.key_conf[0].key[1] ;
		button_config_buff[0][2] = CS_Option_Work.key_conf[0].key[2] ;
		button_config_buff[0][3] = CS_Option_Work.key_conf[0].key[3] ;
		button_config_buff[0][4] = CS_Option_Work.key_conf[0].key[4] ;
		button_config_buff[0][5] = CS_Option_Work.key_conf[0].key[5] ;
		button_config_buff[0][6] = CS_Option_Work.purupuru & 1 ;
		button_config_buff[1][0] = *CS_Option_Work.key_conf[1].key ;
		button_config_buff[1][1] = CS_Option_Work.key_conf[1].key[1] ;
		button_config_buff[1][2] = CS_Option_Work.key_conf[1].key[2] ;
		button_config_buff[1][3] = CS_Option_Work.key_conf[1].key[3] ;
		button_config_buff[1][4] = CS_Option_Work.key_conf[1].key[4] ;
		button_config_buff[1][5] = CS_Option_Work.key_conf[1].key[5] ;
		button_config_buff[1][6] = CS_Option_Work.purupuru >> 1 ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_KEY ) ;
		scene_file_set( SCENE_COMMON ) ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_6 ++ ;
		Sys->cnt_4 = 20 ;
		Sys->cnt_3 = 0 ;
		option_set_common() ;
		button_set00() ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_0 = Sys->cnt_1 = 0 ;
		Sys->cnt_5 = Sys->cnt_6 = 1 ;
		Sys->cnt_7 = 0 ;
		button_conf_pad_check( 0, &Sys->cnt_0 ) ;
		button_conf_pad_check( 1, &Sys->cnt_1 ) ;
		screen_fade_set( -1, Sys->cnt_4, SCREEN_FADE_IN ) ;
		break ;
	case 2:
		Sys->cnt_4 -- ;
		if( Sys->cnt_4 > 0 ) break ;
		Sys->r_no_6 ++ ;
		break ;
	case 3:
		button_conf_input_check( 0, &Sys->cnt_0 ) ;
		button_conf_input_check( 1, &Sys->cnt_1 ) ;
		break ;
	case 4:
		Sys->r_no_6 ++ ;
		Sys->cnt_4 = 21 ;
		restore_button_config() ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 5:
		Sys->cnt_4 -- ;
		if( Sys->cnt_4 > 0 ) break ;
		option_menu_return() ;
		break ;
	}
}

/* a side's cursor: rows 0 to 5 its buttons, 6 the vibration, 7 the defaults, 8 leave */
static void button_conf_input_check( Sint8 id, Sint16 *index )
{
	Uint16 sw ;

	if( button_conf_pad_check( id, index ) ) return ;
	if( joy_ok_ck_each( id ) ){
		switch( *index ){
		case 8:
			cs_snd_ok( id ) ;
			Sys->r_no_6 = 4 ;
			restore_button_config() ;
			return ;
		case 7:
			cs_snd_ok( id ) ;
			button_config_buff[id][0] = option_def.key_conf[id].key[0] ;
			button_config_buff[id][1] = option_def.key_conf[id].key[1] ;
			button_config_buff[id][2] = option_def.key_conf[id].key[2] ;
			button_config_buff[id][3] = option_def.key_conf[id].key[3] ;
			button_config_buff[id][4] = option_def.key_conf[id].key[4] ;
			button_config_buff[id][5] = option_def.key_conf[id].key[5] ;
			button_config_buff[id][6] = ( option_def.purupuru >> id ) & 1 ;
			restore_button_config() ;
			return ;
		}
	}else if( joy_cancel_ck_each( id ) ){
		cs_snd_can( id ) ;
		*index = 8 ;
		return ;
	}
	if( Sys->cnt_2 > 0 ) Sys->cnt_2 = Sys->cnt_2 - 1 ;
	else Sys->cnt_2 = 0 ;
	sw = Psw[id].repeat | Psw[id].on ;
	if( sw & ( KEY_UP | KEY_DOWN ) ){
		cs_snd_cur3( id ) ;
		if( sw & KEY_UP ) ( *index ) -- ;
		if( sw & KEY_DOWN ) ( *index ) ++ ;
		*index = ( *index + 9 ) % 9 ;
	}else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
		if( *index >= 7 ) return ;
		if( *index == 6 ){
			if( !Sys->cnt_2 ){
				if( sw & KEY_LEFT ){
					if( button_config_buff[id][6] != 1 ){
						Sys->cnt_2 = 60 ;
						button_config_buff[id][6] = 1 ;
						restore_button_config() ;
						Vib_req( id, 1 ) ;
					}
				}
				if( sw & KEY_RIGHT ){
					if( button_config_buff[id][6] != 0 ){
						Sys->cnt_2 = 60 ;
						button_config_buff[id][6] = 0 ;
						restore_button_config() ;
					}
				}
			}
		}else if( sw & KEY_LEFT ){
			Sys->cnt_7 |= 1 << ( id * 4 ) ;
			button_config_buff[id][*index] -- ;
			if( ( Sint16 )button_config_buff[id][*index] < 0 ) button_config_buff[id][*index] = 12 ;
			restore_button_config() ;
		}else if( sw & KEY_RIGHT ){
			Sys->cnt_7 |= 2 << ( id * 4 ) ;
			button_config_buff[id][*index] ++ ;
			if( button_config_buff[id][*index] > 12 ) button_config_buff[id][*index] = 0 ;
			restore_button_config() ;
		}else{
			Sys->cnt_7 &= ~( 15 << ( id * 4 ) ) ;
		}
		if( *index < 7 ) cs_snd_cur4( id ) ;
	}else{
		Sys->cnt_7 &= ~( 15 << ( id * 4 ) ) ;
	}
}

/* a side's pad: the cursor to leave while there is none, to the top once one is put in; 1 while none */
static int button_conf_pad_check( Sint8 side, Sint16 *cur )
{
	Sint16 *p ;

	if( side ) p = &Sys->cnt_6 ;
	else p = &Sys->cnt_5 ;
	if( *p != CS_PadInfo[side].now ){
		*p = CS_PadInfo[side].now ;
		if( CS_PadInfo[side].now ) *cur = 0 ;
		else{
			*cur = 8 ;
			return 1 ;
		}
	}else if( !CS_PadInfo[side].now ) return 1 ;
	return 0 ;
}

/* the options set from the page */
static void restore_button_config( void )
{
	*CS_Option_Work.key_conf[0].key = button_config_buff[0][0] ;
	CS_Option_Work.key_conf[0].key[1] = button_config_buff[0][1] ;
	CS_Option_Work.key_conf[0].key[2] = button_config_buff[0][2] ;
	CS_Option_Work.key_conf[0].key[3] = button_config_buff[0][3] ;
	CS_Option_Work.key_conf[0].key[4] = button_config_buff[0][4] ;
	CS_Option_Work.key_conf[0].key[5] = button_config_buff[0][5] ;
	*CS_Option_Work.key_conf[1].key = button_config_buff[1][0] ;
	CS_Option_Work.key_conf[1].key[1] = button_config_buff[1][1] ;
	CS_Option_Work.key_conf[1].key[2] = button_config_buff[1][2] ;
	CS_Option_Work.key_conf[1].key[3] = button_config_buff[1][3] ;
	CS_Option_Work.key_conf[1].key[4] = button_config_buff[1][4] ;
	CS_Option_Work.key_conf[1].key[5] = button_config_buff[1][5] ;
	CS_Option_Work.purupuru = ( button_config_buff[1][6] & 1 ) << 1 | button_config_buff[0][6] & 1 ;
}

static void bt_mode_move( PLAYER_WORK *w )
{
	static void ( *opt_key_obj_jmp[] )( PLAYER_WORK *w ) = {
		bt_model_000, bt_model_001, bt_model_002, bt_model_003, bt_model_004,
	} ;

	opt_key_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* a side's cursor: wider at the vibration's row, and at leave out to its side */
static void bt_model_000( PLAYER_WORK *w )
{
	static VEC3 scale_tbl[9] = {
		{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 0.8f, 1.0f }, { 1.0f, 0.8f, 1.0f },
		{ 1.155f, 1.0f, 1.0f },
	} ;
	static Float pos_y[9] = { -90.0f, -180.0f, -270.0f, -360.0f, -450.0f, -540.0f, -636.0f, -716.0f, -910.0f } ;
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->cnt_1 ;
	else cur = Sys->cnt_0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->col = op_argb_tbl[1] ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.y = w->scale.z = 1.0f ;
		w->pos.z = 0.0f ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->in_screen = 1 ;
		w->scale = scale_tbl[cur] ;
		if( cur >= 8 ){
			if( MENU_WK( w )->no ) w->pos.x = -51.0f ;
			else w->pos.x = 51.0f ;
		}else w->pos.x = 0.0f ;
		w->pos.y = pos_y[cur] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a button's name: the C and Z buttons' as the pad has them */
static void bt_model_001( PLAYER_WORK *w )
{
	static Sint8 col_no[6] = { 1, 2, 0, 3, 4, 0 } ;	/* each row's colour */
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->cnt_1 ;
	else cur = Sys->cnt_0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_FADE ;
		w->pos.x = MENU_WK( w )->no * 820 ;
		w->pos.z = 0.0f ;
		w->in_screen = 1 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		switch( MENU_WK( w )->sub ){
		case 2:
			if( CS_PadInfo[MENU_WK( w )->no].six_button == 1 ){
				w->obj_no = 11 ;
				w->obj = scene_head->obj[11] ;
			}else{
				w->obj_no = 7 ;
				w->obj = scene_head->obj[7] ;
			}
			break ;
		case 5:
			if( CS_PadInfo[MENU_WK( w )->no].six_button == 1 ){
				w->obj_no = 12 ;
				w->obj = scene_head->obj[12] ;
			}else{
				w->obj_no = 10 ;
				w->obj = scene_head->obj[10] ;
			}
			break ;
		}
		if( cur >= 8 ) w->col = op_argb_tbl[5] ;
		else w->col = col_tbl[col_no[MENU_WK( w )->sub]] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a side's panel */
static void bt_model_002( PLAYER_WORK *w )
{
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->cnt_1 ;
	else cur = Sys->cnt_0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.z = 0.0f ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( cur >= 8 ) w->col = op_argb_tbl[5] ;
		else w->col = op_argb_tbl[0] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the rows' heights */
static Float row_y[9] = { -90.0f, -180.0f, -270.0f, -360.0f, -450.0f, -540.0f, 0.0f, 0.0f, 0.0f } ;

/* a row's choice: a button's use, the vibration's on and off, the defaults and leave */
static void bt_model_003( PLAYER_WORK *w )
{
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->cnt_1 ;
	else cur = Sys->cnt_0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->routine_1 = 0 ;
		w->pos.z = 0.0f ;
		w->pos.x = MENU_WK( w )->no * 820 ;
		w->pos.y = row_y[MENU_WK( w )->sub] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->sub < 6 ){
			w->obj_no = button_config_buff[MENU_WK( w )->no][MENU_WK( w )->sub] + 25 ;
			w->obj = scene_head->obj[button_config_buff[MENU_WK( w )->no][MENU_WK( w )->sub] + 25] ;
		}
		if( cur >= 8 ){
			if( MENU_WK( w )->sub == 8 ) w->col = op_argb_tbl[7] ;
			else w->col = op_argb_tbl[5] ;
		}else if( MENU_WK( w )->item ){
			if( MENU_WK( w )->sub == cur ){
				if( button_config_buff[MENU_WK( w )->no][6] ){
					if( MENU_WK( w )->item == 1 ) op_item_flash_sub( w ) ;
					else w->col = op_argb_tbl[7] ;
				}else{
					if( MENU_WK( w )->item == 2 ) op_item_flash_sub( w ) ;
					else w->col = op_argb_tbl[7] ;
				}
			}else{
				if( button_config_buff[MENU_WK( w )->no][6] ){
					if( MENU_WK( w )->item == 1 ) w->col = op_argb_tbl[8] ;
					else w->col = op_argb_tbl[5] ;
				}else{
					if( MENU_WK( w )->item == 2 ) w->col = op_argb_tbl[8] ;
					else w->col = op_argb_tbl[5] ;
				}
			}
		}else{
			w->col = op_argb_tbl[7] ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the arrows either side of the cursor's use, lit for six frames as it changes */
static void bt_model_004( PLAYER_WORK *w )
{
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->cnt_1 ;
	else cur = Sys->cnt_0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos.x = MENU_WK( w )->no * 820 ;
		w->pos.y = row_y[MENU_WK( w )->sub] ;
		w->timer0 = 0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->in_screen = 0 ;
		if( cur < 8 ){
			if( MENU_WK( w )->sub == ( Uint8 )cur ){
				w->in_screen = 1 ;
				/* the side's key bit, as wide as Sys's cnt_7 */
				if( MENU_WK( w )->item ){
					if( Sys->cnt_7 & ( Sint16 )( 2 << ( MENU_WK( w )->no * 4 ) ) ) w->timer0 = 6 ;
				}else{
					if( Sys->cnt_7 & ( Sint16 )( 1 << ( MENU_WK( w )->no * 4 ) ) ) w->timer0 = 6 ;
				}
				if( w->timer0 ){
					w->timer0 -- ;
					w->col = op_argb_tbl[6] ;
				}else{
					w->col = op_argb_tbl[10] ;
				}
				break ;
			}
		}
		w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's works: the two cursors, then the rest from a table */
static void button_set00( void )
{
	static KEY_OBJ_DATA key_obj_tbl[60] = {
		{ 2, 23, 0, 0, 0 }, { 2, 24, 1, 0, 0 },
		{ 1, 5, 0, 0, 0 }, { 1, 6, 0, 1, 0 }, { 1, 7, 0, 2, 0 }, { 1, 8, 0, 3, 0 }, { 1, 9, 0, 4, 0 }, { 1, 10, 0, 5, 0 },
		{ 1, 5, 1, 0, 0 }, { 1, 6, 1, 1, 0 }, { 1, 7, 1, 2, 0 }, { 1, 8, 1, 3, 0 }, { 1, 9, 1, 4, 0 }, { 1, 10, 1, 5, 0 },
		{ 3, 25, 0, 0, 0 }, { 3, 25, 0, 1, 0 }, { 3, 25, 0, 2, 0 }, { 3, 25, 0, 3, 0 }, { 3, 25, 0, 4, 0 }, { 3, 25, 0, 5, 0 },
		{ 3, 21, 0, 6, 0 }, { 3, 38, 0, 6, 1 }, { 3, 39, 0, 6, 2 }, { 3, 22, 0, 7, 0 }, { 3, 42, 0, 8, 0 },
		{ 3, 25, 1, 0, 0 }, { 3, 25, 1, 1, 0 }, { 3, 25, 1, 2, 0 }, { 3, 25, 1, 3, 0 }, { 3, 25, 1, 4, 0 }, { 3, 25, 1, 5, 0 },
		{ 3, 21, 1, 6, 0 }, { 3, 38, 1, 6, 1 }, { 3, 39, 1, 6, 2 }, { 3, 22, 1, 7, 0 }, { 3, 42, 1, 8, 0 },
		{ 4, 40, 0, 0, 0 }, { 4, 41, 0, 0, 1 }, { 4, 40, 0, 1, 0 }, { 4, 41, 0, 1, 1 }, { 4, 40, 0, 2, 0 }, { 4, 41, 0, 2, 1 },
		{ 4, 40, 0, 3, 0 }, { 4, 41, 0, 3, 1 }, { 4, 40, 0, 4, 0 }, { 4, 41, 0, 4, 1 }, { 4, 40, 0, 5, 0 }, { 4, 41, 0, 5, 1 },
		{ 4, 40, 1, 0, 0 }, { 4, 41, 1, 0, 1 }, { 4, 40, 1, 1, 0 }, { 4, 41, 1, 1, 1 }, { 4, 40, 1, 2, 0 }, { 4, 41, 1, 2, 1 },
		{ 4, 40, 1, 3, 0 }, { 4, 41, 1, 3, 1 }, { 4, 40, 1, 4, 0 }, { 4, 41, 1, 4, 1 }, { 4, 40, 1, 5, 0 }, { 4, 41, 1, 5, 1 },
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = bt_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = i ;
		MENU_WK( w )->no = i ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 0 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[1] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < sizeof( key_obj_tbl ) / sizeof( key_obj_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = bt_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = key_obj_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = key_obj_tbl[i].kind ;
		MENU_WK( w )->no = key_obj_tbl[i].side ;
		MENU_WK( w )->sub = key_obj_tbl[i].row ;
		MENU_WK( w )->item = key_obj_tbl[i].no ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 44 ) ;
}

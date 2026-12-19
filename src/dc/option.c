/* The home game's options: the menu of pages, the game settings' page, and the menus' keys and sounds
   the other home modes share; and the pages' works: a page's panel, and the game settings' and the menu
   of pages' pieces, each run by op_mode_move. */
#include "dc.h"
#include "scr.h"
#include "stg_ef.h"
#include "font.h"

extern int joy_ok_ck_each( Sint8 id ) ;	/* the side pressed its decide button */
extern int joy_cancel_ck_each( Sint8 id ) ;	/* or its cancel button */
extern void button_config_move( void ) ;
extern void demo_exit_sub( void ) ;
extern void sel_item00_set( void ) ;	/* the select's background */

void OptionModeMain( void ) ;
void cs_option_init_sub( void ) ;
static void cs_option_00( void ) ;
static void cs_option_01( void ) ;
static void cs_option_02( void ) ;
void option_menu_return( void ) ;
static void game_option_move( void ) ;
static void restore_game_option( void ) ;
static void cs_option_03( void ) ;
static void cs_option_04( void ) ;
static void cs_option_05( void ) ;
int shot_ok_ck( void ) ;
int shot_ok_ck_no_snd( void ) ;
int shot_ng_ck( void ) ;
int shot_ng_ck_no_snd( void ) ;
Uint16 op_swdata( void ) ;
void cs_snd_cur( int side ) ;
void cs_snd_cur2( int side ) ;
void cs_snd_cur3( int side ) ;
void cs_snd_cur4( int side ) ;
void cs_snd_ok( int side ) ;
void cs_snd_ok2( int side ) ;
void menu_se_ng( int side ) ;
void cs_snd_can( int side ) ;
void menu_se_9a( void ) ;
void op_mode_move( PLAYER_WORK *w ) ;
int op_dead_check( PLAYER_WORK *w ) ;
static void op_model_000( PLAYER_WORK *w ) ;
static void op_model_001( PLAYER_WORK *w ) ;
static void op_model_002( PLAYER_WORK *w ) ;
static void op_model_003( PLAYER_WORK *w ) ;
static void op_model_004_sub( PLAYER_WORK *w ) ;
static void op_model_004( PLAYER_WORK *w ) ;
static void op_model_005_sub( PLAYER_WORK *w ) ;
static void op_model_005( PLAYER_WORK *w ) ;
static void op_model_006_sub( PLAYER_WORK *w ) ;
static void op_model_006( PLAYER_WORK *w ) ;
static void op_model_007( PLAYER_WORK *w ) ;
static void op_model_008( PLAYER_WORK *w ) ;
void option_set_common( void ) ;
void option_set_common_sub( void ) ;

/* the game settings' choices, each one's count */
static Sint8 opt_game_max[13] = { 8, 4, 3, 3, 4, 5, 2, 2, 2, 2, 2, 1, 1 } ;

VEC3 op_p3_tbl[4] = {
	{ 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, -940.0f }, { 0.0f, 0.0f, -930.0f },
} ;
NLCOLOR op_argb_tbl[14] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.168f, 0.0f }, { 1.0f, 1.0f, 0.788f, 0.047f },
	{ 0.7f, 0.149f, 0.066f, 0.0f }, { 1.0f, 0.078f, 0.294f, 1.0f }, { 1.0f, 0.35f, 0.35f, 0.35f },
	{ 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.78f, 0.0f },
	{ 0.5f, 0.0f, 0.0f, 0.0f }, { 0.5f, 0.2f, 0.2f, 0.2f }, { 1.0f, 1.0f, 1.0f, 0.0f },
	{ 1.0f, 1.0f, 0.78f, 0.0f }, { 1.0f, 0.6f, 0.6f, 0.6f },
} ;

OPTION_WORK opt_old_w ;	/* the options as the menu opened */
Sint8 game_option_buff[11] ;	/* the game settings as edited */
Sint8 op_his_clear ;	/* set when what the options save changed elsewhere (the ranking cleared) */
Uint8 rp_from_end ;	/* the replay mode's list came from a replay's end, and goes back to it */

/****************************************************************/
/*			The options, each frame								*/
/****************************************************************/
void OptionModeMain( void )
{
	static void ( *cs_option_main_jmp[] )( void ) = {
		cs_option_00, cs_option_01, cs_option_02, cs_option_03, cs_option_04, cs_option_05,
	} ;

	cs_option_main_jmp[Sys->r_no_3]() ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	GameTransSet( scene_disp_c ) ;
}

/* the scene emptied for a page */
void cs_option_init_sub( void )
{
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 3 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	nfInit( 0 ) ;
}

/* once the mode menu's files are in, the options started */
static void cs_option_00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	op_buff_set() ;
}

/* the menu of pages: routine_2 the page, 7 leave; the sixth only once opened */
static void cs_option_01( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		Sys->cnt_7 = 0 ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_SEL ) ;
		scene_file_set( SCENE_COMMON ) ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 20 ;
		Sys->cnt_3 = 0 ;
		option_set_common() ;
		op_menu_set00() ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		break ;
	case 2:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_4 += 1 ;
		return ;
	case 3:
		if( shot_ok_ck() ){
			if( Sys->r_no_5 == 7 ){
				if( op_change_ck() ){
					AutoSaveInit() ;
					Sys->r_no_3 = 3 ;
					break ;
				}
				Sys->cnt_0 = 60 ;
				Sys->r_no_3 = 4 ;
				break ; break ;
			}
			Sys->r_no_4 ++ ;
		} else if( !Sys->cnt_0 ){
			if( shot_ng_ck_no_snd() ){
				if( Sys->r_no_5 == 7 ) return ;
				Sys->cnt_0 = 8 ;
				Sys->r_no_5 = 7 ;
				cs_snd_can( 0 ) ;
				break ;
			}
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_0 = 8 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ){
					Sys->r_no_5 -- ;
					if( Sys->r_no_5 == 6 && !OPTION_OPEN( side_open ) ) Sys->r_no_5 -- ;
				}
				if( sw & KEY_DOWN ){
					Sys->r_no_5 ++ ;
					if( Sys->r_no_5 == 6 && !OPTION_OPEN( side_open ) ) Sys->r_no_5 ++ ;
				}
				Sys->r_no_5 = ( Sys->r_no_5 + 8 ) % 8 ;
			}
		} else Sys->cnt_0 -- ;
		break ;
	case 4:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 21 ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 5:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_6 = 0 ;
		break ;
	}
}

/* the page chosen */
static void cs_option_02( void )
{
	static void ( *cs_option_02_jp[] )( void ) = {
		game_option_move, button_config_move, sound_option_move, display_adjust_move, memorycard_option_move, history_option_move, extra_option_move,
	} ;

	cs_option_02_jp[Sys->r_no_5]() ;
}

/* a page left: back to the menu of pages */
void option_menu_return( void )
{
	Sys->cnt_3 = 1 ;
	Sys->r_no_3 = 1 ;
	Sys->r_no_4 = 0 ;
	Sys->cnt_2 = 0 ;
}

/* the game settings: timer2 the cursor, 11 the defaults, 12 leave; the eleventh only once opened */
static void game_option_move( void )
{
	Uint16 sw ;

	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_GAME ) ;
		scene_file_set( SCENE_COMMON ) ;
		game_option_buff[0] = CS_Option_Work.nando ;
		game_option_buff[1] = CS_Option_Work.timer_level ;
		game_option_buff[2] = CS_Option_Work.round_1p ;
		game_option_buff[3] = CS_Option_Work.round_2p ;
		game_option_buff[4] = CS_Option_Work.damage_level ;
		game_option_buff[5] = CS_Option_Work.turbo_mode ;
		game_option_buff[6] = CS_Option_Work.quick_select ;
		game_option_buff[7] = CS_Option_Work.quick_continue ;
		game_option_buff[8] = CS_Option_Work.vs_1p ;
		game_option_buff[9] = CS_Option_Work.vs_2p ;
		game_option_buff[10] = CS_Option_Work.edit_groove_flag ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_6 ++ ;
		Sys->cnt_3 = 0 ;
		option_set_common() ;
		option_set00() ;
		Sys->cnt_0 = 20 ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		break ;
	case 2:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_6 ++ ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_0 = 0 ;
		break ;
	case 3:
		if( shot_ok_ck_no_snd() ){
			if( Sys->cnt_2 == 12 ){
				cs_snd_ok( 0 ) ;
				restore_game_option() ;
				Sys->r_no_6 = 4 ;
				break ;
			}
			if( Sys->cnt_2 == 11 ){
				cs_snd_ok( 0 ) ;
				game_option_buff[0] = option_def.nando ;
				game_option_buff[1] = option_def.timer_level ;
				game_option_buff[2] = option_def.round_1p ;
				game_option_buff[3] = option_def.round_2p ;
				game_option_buff[4] = option_def.damage_level ;
				game_option_buff[5] = option_def.turbo_mode ;
				game_option_buff[6] = option_def.quick_select ;
				game_option_buff[7] = option_def.quick_continue ;
				game_option_buff[8] = option_def.vs_1p ;
				game_option_buff[9] = option_def.vs_2p ;
				game_option_buff[10] = option_def.edit_groove_flag ;
				restore_game_option() ;
				break ;
			}
		}
		if( !Sys->cnt_0 ){
			if( shot_ng_ck_no_snd() ){
				if( Sys->cnt_2 == 12 ) return ;
				Sys->cnt_0 = 8 ;
				Sys->cnt_2 = 12 ;
				cs_snd_can( 0 ) ;
				break ;
			}
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_0 = 8 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ){
					Sys->cnt_2 -- ;
					if( Sys->cnt_2 == 10 && !OPTION_OPEN( secret_flag ) ) Sys->cnt_2 -- ;
				} else if( sw & KEY_DOWN ){
					Sys->cnt_2 ++ ;
					if( Sys->cnt_2 == 10 && !OPTION_OPEN( secret_flag ) ) Sys->cnt_2 ++ ;
				}
				Sys->cnt_2 = ( Sys->cnt_2 + 13 ) % 13 ;
			} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( Sys->cnt_2 < 11 ) cs_snd_cur2( 0 ) ;
				if( sw & KEY_LEFT ) game_option_buff[Sys->cnt_2] -- ;
				if( sw & KEY_RIGHT ) game_option_buff[Sys->cnt_2] ++ ;
				game_option_buff[Sys->cnt_2] = ( game_option_buff[Sys->cnt_2] + opt_game_max[Sys->cnt_2] ) % opt_game_max[Sys->cnt_2] ;
				restore_game_option() ;
			}
		} else Sys->cnt_0 -- ;
		break ;
	case 4:
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 21 ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		restore_game_option() ;
		break ;
	case 5:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		option_menu_return() ;
		break ;
	}
}

/* the game settings as edited, kept in the options */
static void restore_game_option( void )
{
	CS_Option_Work.nando = game_option_buff[0] ;
	CS_Option_Work.timer_level = game_option_buff[1] ;
	CS_Option_Work.round_1p = game_option_buff[2] ;
	CS_Option_Work.round_2p = game_option_buff[3] ;
	CS_Option_Work.damage_level = game_option_buff[4] ;
	CS_Option_Work.turbo_mode = game_option_buff[5] ;
	CS_Option_Work.quick_select = game_option_buff[6] ;
	CS_Option_Work.quick_continue = game_option_buff[7] ;
	CS_Option_Work.vs_1p = game_option_buff[8] ;
	CS_Option_Work.vs_2p = game_option_buff[9] ;
	CS_Option_Work.edit_groove_flag = game_option_buff[10] ;
}

/* the changed options saved */
static void cs_option_03( void )
{
	if( AutoSave() ) return ;
	Sys->cnt_0 = 60 ;
	Sys->r_no_3 ++ ;
}

/* a wait, then the fade out */
static void cs_option_04( void )
{
	if( Sys->cnt_0 == 31 ){
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		Sys->r_no_3 ++ ;
	}
	Sys->cnt_0 -- ;
}

/* once faded out, back to the mode menu */
static void cs_option_05( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 > 0 ) return ;
	Sys->r_no_1 = 0 ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 3 ) ;
	demo_exit_sub() ;
}

/****************************************************************/
/*			The home menus' keys and sounds						*/
/****************************************************************/
/* decide pressed on a side that may, with its sound */
int shot_ok_ck( void )
{
	int work = 0 ;

	if( ( Sys->cs_player_flag & 1 ) && joy_ok_ck_each( 0 ) ){
		cs_snd_ok( 0 ) ;
		work = 1 ;
	}
	if( ( Sys->cs_player_flag & 2 ) && joy_ok_ck_each( 1 ) ){
		cs_snd_ok( 0 ) ;
		work = 1 ;
	}
	return work ;
}

/* decide pressed on a side that may */
int shot_ok_ck_no_snd( void )
{
	int work = 0 ;

	if( ( Sys->cs_player_flag & 1 ) && joy_ok_ck_each( 0 ) ) work = 1 ;
	if( ( Sys->cs_player_flag & 2 ) && joy_ok_ck_each( 1 ) ) work = 1 ;
	return work ;
}

/* cancel pressed on a side that may, with its sound */
int shot_ng_ck( void )
{
	int work = 0 ;

	if( ( Sys->cs_player_flag & 1 ) && joy_cancel_ck_each( 0 ) ){
		cs_snd_can( 0 ) ;
		work = 1 ;
	}
	if( ( Sys->cs_player_flag & 2 ) && joy_cancel_ck_each( 1 ) ){
		cs_snd_can( 0 ) ;
		work = 1 ;
	}
	return work ;
}

/* cancel pressed on a side that may */
int shot_ng_ck_no_snd( void )
{
	int work = 0 ;

	if( ( Sys->cs_player_flag & 1 ) && joy_cancel_ck_each( 0 ) ) work = 1 ;
	if( ( Sys->cs_player_flag & 2 ) && joy_cancel_ck_each( 1 ) ) work = 1 ;
	return work ;
}

/* the keys pressed or repeated on the sides that may */
Uint16 op_swdata( void )
{
	Uint16 sw_w = 0 ;

	if( Sys->cs_player_flag & 1 ) sw_w |= Psw[0].repeat | Psw[0].on ;
	if( Sys->cs_player_flag & 2 ) sw_w |= Psw[1].repeat | Psw[1].on ;
	return sw_w ;
}

/* the sounds: the cursor moved, a choice changed, decided, refused and cancelled, each in two sets;
   the _side ones from the side's speaker */
void cs_snd_cur( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x95, 8 ) ;
	else CpSnd_cm_sd_Req( 0x90, 8 ) ;
}

void cs_snd_cur2( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x96, 8 ) ;
	else CpSnd_cm_sd_Req( 0x91, 8 ) ;
}

void cs_snd_cur3( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x95, 14 ) ;
	else CpSnd_cm_sd_Req( 0x90, 1 ) ;
}

void cs_snd_cur4( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x96, 14 ) ;
	else CpSnd_cm_sd_Req( 0x91, 1 ) ;
}

void cs_snd_ok( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x97, 8 ) ;
	else CpSnd_cm_sd_Req( 0x92, 8 ) ;
}

void cs_snd_ok2( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x97, 14 ) ;
	else CpSnd_cm_sd_Req( 0x92, 1 ) ;
}

void menu_se_ng( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x99, 8 ) ;
	else CpSnd_cm_sd_Req( 0x94, 8 ) ;
}

void cs_snd_can( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x98, 8 ) ;
	else CpSnd_cm_sd_Req( 0x93, 8 ) ;
}

/* sound 0x9a, which no menu plays */
void menu_se_9a( void )
{
	CpSnd_cm_sd_Req( 0x9a, 8 ) ;
}

/****************************************************************/
/*			The options' works									*/
/****************************************************************/
void op_mode_move( PLAYER_WORK *w )
{
	static void ( *opt_obj_jmp[] )( PLAYER_WORK *w ) = {
		op_model_000, op_model_001, op_model_002, op_model_003, op_model_004, op_model_005, op_model_006, op_model_007, op_model_008,
	} ;

	/* a model's bytes: id its routine (opt_obj_jmp); type, type0 and dir the line or page it stands for */
	opt_obj_jmp[w->id]( w ) ;
}

/* 1, with the work ended, once a page is left */
int op_dead_check( PLAYER_WORK *w )
{
	if( Sys->cnt_3 ){
		w->routine_0 = 99 ;
		w->in_screen = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* shown until the page is left */
static void op_model_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		op_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a model played through its type frames, type0 each, from model rate_x (of the first scene, with dir) */
static void op_model_001( PLAYER_WORK *w )
{
	static Sint16 opt_anim_tbl[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 } ;
	Sint16 no ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer1 = w->type0 * w->type ;
		w->timer0 = 0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( ++ w->timer0 >= w->timer1 ) w->timer0 = 0 ;
		no = stg_mdlmove_calc( opt_anim_tbl, w->timer1, w->timer0, w->type ) ;
		no += ( Sint16 )w->rate_x ;
		if( w->dir ){
			w->obj_no = no ;
			w->obj = common_head->obj[no] ;
		} else {
			w->obj_no = no ;
			w->obj = scene_head->obj[no] ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the game settings' cursor */
static void op_model_002( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->type = Sys->cnt_2 ;
		w->pos.y = -( Sys->cnt_2 * 80.5f ) ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( w->type == Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		w->type = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = -( Sys->cnt_2 * 80.5f ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the game settings' mark spun in beside the cursor, then turning */
static void op_model_003( PLAYER_WORK *w )
{
	static Float pos_y[13] = {
		430.0f, 354.0f, 278.6f, 202.6f, 126.8f, 51.0f, -24.5f, -100.0f, -176.0f, -251.5f, -327.0f, -403.0f,
		-478.5f,
	} ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = -750.0f ;
		w->spd.y = 426.0f ;
		w->spd.z = -880.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.x = -750.0f ;
			w->pos.z = -880.0f ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = pos_y[Sys->cnt_2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a game setting's name (dir), lit under the cursor */
static void op_model_004_sub( PLAYER_WORK *w )
{
	if( w->dir == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
	else w->col = op_argb_tbl[5] ;
}

static void op_model_004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->type = Sys->cnt_2 ;
		op_model_004_sub( w ) ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( w->type == Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		w->type = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		op_model_004_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a game setting's value (type of setting dir): flashing when it is set and under the cursor,
   lit under the cursor, marked when set */
static void op_model_005_sub( PLAYER_WORK *w )
{
	if( w->dir == Sys->cnt_2 ){
		if( w->type == game_option_buff[Sys->cnt_2] ) op_item_flash_sub( w ) ;
		else w->col = op_argb_tbl[7] ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
	} else {
		if( w->type == game_option_buff[w->dir] ) w->col = op_argb_tbl[8] ;
		else w->col = op_argb_tbl[5] ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
	}
}

static void op_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->type0 = Sys->cnt_2 ;
		w->routine_1 = 0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( w->type0 != ( Uint8 )Sys->cnt_2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			w->type0 = Sys->cnt_2 ;
			break ;
		}
		op_model_005_sub( w ) ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		op_model_005_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a page's name (dir) in the menu of pages, lit under the cursor */
static void op_model_006_sub( PLAYER_WORK *w )
{
	if( w->dir == Sys->r_no_5 ) w->col = op_argb_tbl[7] ;
	else w->col = op_argb_tbl[5] ;
}

static void op_model_006( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->type = Sys->r_no_5 ;
		op_model_006_sub( w ) ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( w->type == Sys->r_no_5 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		w->type = Sys->r_no_5 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		op_model_006_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the menu of pages' cursor */
static void op_model_007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->type = Sys->r_no_5 ;
		w->pos.y = -( Sys->r_no_5 * 122 ) ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( w->type == Sys->r_no_5 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		w->type = Sys->r_no_5 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 = 1 ;
			w->pos.y = -( Sys->r_no_5 * 122 ) ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the menu of pages' mark spun in beside the cursor, then turning */
static void op_model_008( PLAYER_WORK *w )
{
	static VEC2 pos_xy[8] = {
		{ -420.0f, 390.0f }, { -610.0f, 276.0f }, { -460.0f, 162.0f }, { -480.0f, 48.0f },
		{ -420.0f, -68.0f }, { -300.0f, -180.0f }, { -440.0f, -296.0f }, { -220.0f, -410.0f },
	} ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = pos_xy[Sys->r_no_5].x ;
		w->spd.y = pos_xy[Sys->r_no_5].y ;
		w->spd.z = -880.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.z = -880.0f ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.x = pos_xy[Sys->r_no_5].x ;
		w->pos.y = pos_xy[Sys->r_no_5].y ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a page's screen: its works, and the select's background */
void option_set_common( void )
{
	option_set_common_sub() ;
	sel_item00_set() ;
}

/* the pieces every page has */
void option_set_common_sub( void )
{
	/* the model and the colour */
	static struct {
		Sint32	model;
		Sint8	col;
	} obj_tbl[3] = { { 2, 0 }, { 3, 4 }, { 4, 0 } } ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( obj_tbl ) / sizeof( obj_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_mode_move ;
		w->draw_type = OBJ_POS ;
		w->in_screen = 0 ;
		w->rate_x = obj_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = 0 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[obj_tbl[i].col] ;
		if( w->col.r != 1.0f || w->col.g != 1.0f || w->col.b != 1.0f ) w->draw_type |= OBJ_FADE ;
		if( w->col.a != 1.0f ) w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->dir = 0 ;
	}
}

/* a page's see-through panel */
void option_bg_set( Sint32 model )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = op_mode_move ;
	w->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
	w->in_screen = 0 ;
	w->rate_x = model ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	w->id = 0 ;
	w->pos = op_p3_tbl[2] ;
	w->rot = op_p3_tbl[1] ;
	w->col = op_argb_tbl[3] ;
	w->timer1 = w->timer0 = 0 ;
}

/* the game settings' page: the cursor and its mark, the settings' names and their values (the
   eleventh setting's once opened) */
void option_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} game_tbl[2] = { { 0, 2, 1 }, { 1, 3, 2 } } ;
	/* the names: the model and the setting */
	static struct {
		Sint32	model;
		Sint8	no;
	} game_name_tbl[19] = {
		{ 5, 0 }, { 6, 0 }, { 15, 0 }, { 16, 1 }, { 21, 2 }, { 25, 3 }, { 29, 4 }, { 30, 4 }, { 35, 4 },
		{ 36, 5 }, { 37, 5 }, { 43, 5 }, { 44, 6 }, { 47, 7 }, { 50, 8 }, { 53, 9 }, { 59, 11 },
		{ 60, 12 }, { 56, 10 },
	} ;
	/* the values: the model, the value and the setting */
	static struct {
		Sint32	model;
		Sint8	val;
		Sint8	no;
	} game_val_tbl[37] = {
		{ 7, 0, 0 }, { 8, 1, 0 }, { 9, 2, 0 }, { 10, 3, 0 }, { 11, 4, 0 }, { 12, 5, 0 }, { 13, 6, 0 },
		{ 14, 7, 0 }, { 17, 0, 1 }, { 18, 1, 1 }, { 19, 2, 1 }, { 20, 3, 1 }, { 22, 0, 2 }, { 23, 1, 2 },
		{ 24, 2, 2 }, { 26, 0, 3 }, { 27, 1, 3 }, { 28, 2, 3 }, { 31, 0, 4 }, { 32, 1, 4 }, { 33, 2, 4 },
		{ 34, 3, 4 }, { 38, 0, 5 }, { 39, 1, 5 }, { 40, 2, 5 }, { 41, 3, 5 }, { 42, 4, 5 }, { 45, 0, 6 },
		{ 46, 1, 6 }, { 48, 0, 7 }, { 49, 1, 7 }, { 51, 0, 8 }, { 52, 1, 8 }, { 54, 0, 9 }, { 55, 1, 9 },
		{ 57, 0, 10 }, { 58, 1, 10 },
	} ;
	PLAYER_WORK *w ;
	int i, n ;

	for( i = 0 ; i < sizeof( game_tbl ) / sizeof( game_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_mode_move ;
		w->draw_type = OBJ_POS ;
		w->in_screen = 0 ;
		w->rate_x = game_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = game_tbl[i].kind ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[game_tbl[i].col] ;
		if( w->col.r != 1.0f || w->col.g != 1.0f || w->col.b != 1.0f ) w->draw_type |= OBJ_FADE ;
		if( w->col.a != 1.0f ) w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->dir = 0 ;
	}
	n = 19 ;
	if( !OPTION_OPEN( secret_flag ) ) n -- ;
	for( i = 0 ; i < n ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = game_name_tbl[i].model ;
		w->dir = game_name_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = 4 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( w->dir == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	n = 37 ;
	if( !OPTION_OPEN( secret_flag ) ) n = 35 ;
	for( i = 0 ; i < n ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = game_val_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->type = game_val_tbl[i].val ;
		w->dir = game_val_tbl[i].no ;
		w->id = 5 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( w->dir == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 61 ) ;
}

/* the menu of pages: the cursor and its mark, and the pages' names (the sixth's once opened) */
void op_menu_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} sel_tbl[2] = { { 0, 7, 1 }, { 1, 8, 2 } } ;
	/* the names: the model and the page */
	static struct {
		Sint32	model;
		Sint8	no;
	} sel_name_tbl[8] = {
		{ 5, 0 }, { 7, 1 }, { 8, 2 }, { 9, 3 }, { 10, 4 }, { 11, 5 }, { 12, 7 }, { 6, 6 },
	} ;
	PLAYER_WORK *w ;
	int i, j, n ;

	for( i = 0 ; i < sizeof( sel_tbl ) / sizeof( sel_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_mode_move ;
		w->in_screen = 0 ;
		w->rate_x = sel_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = sel_tbl[i].kind ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[sel_tbl[i].col] ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->dir = 0 ;
	}
	n = 8 ;
	if( !OPTION_OPEN( side_open ) ) n -- ;
	for( j = 0 ; j < n ; j ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = sel_name_tbl[j].model ;
		w->dir = sel_name_tbl[j].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = 6 ;
		w->pos = op_p3_tbl[0] ;
		if( w->rate_x == 6 ) w->pos.y = -2.0f ;
		w->rot = op_p3_tbl[1] ;
		if( w->dir == Sys->r_no_5 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 13 ) ;
}

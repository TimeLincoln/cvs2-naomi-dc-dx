/* The options' sound page: the output, the music and the sounds on or off, and the music test with
   each song's name; its works, run by op_sound_move. */
#include "dc.h"
#include "scr.h"
#include "effect.h"
#include "key.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern void sdStreamFadeOutN( Uint16 timer ) ;
extern void option_sound_set( void ) ;	/* the sound output set from CS_Option_Work.sound_type */

void sound_option_move( void ) ;
static void op_sound_add( Sint8 add ) ;
static void op_sound_enable_sub( Sint8 add ) ;
static void op_sound_move( PLAYER_WORK *w ) ;
static void op_sound_000( PLAYER_WORK *w ) ;
static void op_sound_001( PLAYER_WORK *w ) ;
static void op_sound_002( PLAYER_WORK *w ) ;
static void op_sound_003( PLAYER_WORK *w ) ;
static void op_sound_004_sub( PLAYER_WORK *w ) ;
static void op_sound_004( PLAYER_WORK *w ) ;
static void op_sound_005( PLAYER_WORK *w ) ;
static void op_sound_006( PLAYER_WORK *w ) ;
static void op_sound_set00( void ) ;
static void sound_window_set( void ) ;

/* the music test's songs: each one's name, in two lines or three */
static char *bgm_str[72] = {
	"OPENING", "\x81@",
	"GROOVE SELECT", "\x81@",
	"PLAYER SELECT", "ver.1",
	"PLAYER SELECT", "ver.2",
	"RATIO SELECT", " ",
	"VS.", "\x81@",
	"Location is Aomori", "NEBUTA",
	"Location is Shanghai", "Wicked Fight",
	"Location is Nairobi", "Find your way",
	"Location is Kinderdijk", "Fight with the wind",
	"Location is London", "This is true love makin'",
	"Location is Barentsburg", "Happiness",
	"Location is New York", "Stimulation",
	"Location is Osaka1", "Wipe out",
	"Location is Osaka2", "True spirit",
	"Theme of S_GOUKI", "Theme of GOUKI remix",
	"Theme of G_RUGAL", "The lord GOD",
	"Theme of Training Stage", "Real eyes",
	"WIN ", "ver.1",
	"WIN ", "ver.2",
	"WIN ", "ver.3",
	"WIN ", "ver.final",
	"WIN noise", " ",
	"HERE COMES", "A NEW CHALLENGER", "for HUMAN",
	"HERE COMES", "A NEW CHALLENGER", "for CPU",
	"CONTINUE", " ",
	"NAME ENTRY", " ",
	"GAME OVER", " ",
	"RANKING", " ",
	"MODE SELECT", " ",
	"DEMO", "ver.1",
	"DEMO", "ver.2",
	"ENDING", "ver.1",
	"ENDING", "ver.2",
	"STAFF ROLL", " ",
} ;
static char **bgm_name[35] = {
	&bgm_str[0], &bgm_str[2], &bgm_str[4], &bgm_str[6], &bgm_str[8], &bgm_str[10], &bgm_str[12],
	&bgm_str[14], &bgm_str[16], &bgm_str[18], &bgm_str[20], &bgm_str[22], &bgm_str[24], &bgm_str[26],
	&bgm_str[28], &bgm_str[30], &bgm_str[32], &bgm_str[34], &bgm_str[36], &bgm_str[38], &bgm_str[40],
	&bgm_str[42], &bgm_str[44], &bgm_str[46], &bgm_str[49], &bgm_str[52], &bgm_str[54], &bgm_str[56],
	&bgm_str[58], &bgm_str[60], &bgm_str[62], &bgm_str[64], &bgm_str[66], &bgm_str[68], &bgm_str[70],
} ;
/* each song's number */
static Uint8 bgm_no[35] = {
	12, 13, 14, 15, 16, 17, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 18, 19, 20, 21, 28, 26, 27, 22, 23, 24,
	25, 29, 31, 32, 34, 35, 36,
} ;
/* the songs left out until opened */
static Uint8 bgm_ng[6] = { 8, 31, 32, 9, 10, 35 } ;
static Uint8 bgm_ng2[4] = { 8, 9, 10, 35 } ;

static Sint8 opt_snd_w[3] ;	/* the output, the music and the sounds as the page opened, each 0 on */
static Sint8 opt_snd_play ;	/* set while the music test's song plays */

void sound_option_move( void )
{
	Uint16 sw ;

	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_SND ) ;
		scene_file_set( SCENE_COMMON ) ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 20 ;
		Sys->cnt_3 = 0 ;
		Sys->cnt_1 = 0 ;
		option_set_common() ;
		op_sound_set00() ;
		opt_snd_w[0] = CS_Option_Work.sound_type ^ 1 ;
		opt_snd_w[1] = CS_Option_Work.bgm_on ^ 1 ;
		opt_snd_w[2] = CS_Option_Work.se_on ^ 1 ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		break ;
	case 2:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_6 ++ ;
		break ;
	case 3:
		if( shot_ok_ck_no_snd() ){
			if( Sys->cnt_2 == 5 ){
				if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x92, 8 ) ;
				Sys->r_no_6 = 7 ;
				break ;
			}
			switch( Sys->cnt_2 ){
			case 3:
				if( CS_Option_Work.bgm_on ){
					if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x92, 8 ) ;
					Sys->r_no_6 = 4 ;
					sound_window_set() ;
					Sys->cnt_0 = 30 ;
					sdStreamFadeOutN( 30 ) ;
				} else if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x94, 8 ) ;
				break ;
			case 4:
				if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x92, 8 ) ;
				CS_Option_Work.bgm_on = CS_Option_Work.se_on = 1 ;
				break ;
			}
		}
		if( !Sys->cnt_0 ){
			if( shot_ng_ck_no_snd() ){
				Sys->cnt_0 = 8 ;
				if( Sys->cnt_2 != 5 ){
					if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x93, 8 ) ;
					Sys->cnt_2 = 5 ;
					break ;
				}
			}
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_0 = 8 ;
				if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x90, 8 ) ;
				if( sw & KEY_UP ) Sys->cnt_2 -- ;
				if( sw & KEY_DOWN ) Sys->cnt_2 ++ ;
				Sys->cnt_2 = ( Sys->cnt_2 + 6 ) % 6 ;
			} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				switch( Sys->cnt_2 ){
				case 0:
					if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x91, 8 ) ;
					if( sw & KEY_LEFT ) opt_snd_w[0] -- ;
					if( sw & KEY_RIGHT ) opt_snd_w[0] ++ ;
					opt_snd_w[0] &= 1 ;
					break ;
				case 1:
					if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x91, 8 ) ;
					if( sw & KEY_LEFT ) CS_Option_Work.bgm_on -- ;
					if( sw & KEY_RIGHT ) CS_Option_Work.bgm_on ++ ;
					CS_Option_Work.bgm_on &= 1 ;
					break ;
				case 2:
					if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x91, 8 ) ;
					if( sw & KEY_LEFT ) CS_Option_Work.se_on -- ;
					if( sw & KEY_RIGHT ) CS_Option_Work.se_on ++ ;
					CS_Option_Work.se_on &= 1 ;
					break ;
				}
			}
		} else Sys->cnt_0 -- ;
		break ;
	case 4:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_6 = 5 ;
		opt_snd_play = 0 ;
		Sys->cnt_0 = 30 ;
	case 5:
		if( Sys->cnt_0 > 0 ){
			Sys->cnt_0 -- ;
			break ;
		}
		if( shot_ng_ck_no_snd() ){
			if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x93, 8 ) ;
			Sys->r_no_6 = 6 ;
			Sys->cnt_0 = 30 ;
			if( !opt_snd_w[1] ){
				bgm_load( BGM_MENU ) ;
				s3l_fade_in_set( 30 ) ;
			} else sdStreamStopN() ;
			break ;
		}
		if( shot_ok_ck_no_snd() ){
			if( !opt_snd_play ){
				opt_snd_play = 1 ;
				song_req( bgm_no[Sys->cnt_1] ) ;
				return ;
			}
		} else {
			sw = op_swdata() ;
			if( !( sw & ( KEY_LEFT | KEY_RIGHT ) ) ) break ;
			if( !opt_snd_w[2] ) CpSnd_cm_sd_Req2( 0x90, 8 ) ;
			if( sw & KEY_LEFT ) op_sound_enable_sub( -1 ) ;
			if( sw & KEY_RIGHT ) op_sound_enable_sub( 1 ) ;
			if( opt_snd_play == 0 ) break ;
		}
		opt_snd_play = 0 ;
		sdStreamStopN() ;
		Sys->cnt_0 = 30 ;
		break ;
	case 6:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 <= 0 ) Sys->r_no_6 = 3 ;
		break ;
	case 7:
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 21 ;
		if( CS_Option_Work.bgm_on != ( opt_snd_w[1] ^ 1 ) ){
			if( CS_Option_Work.bgm_on ) bgm_load( BGM_MENU ) ;
			else sdStreamStopN() ;
		}
		if( CS_Option_Work.sound_type != ( opt_snd_w[0] ^ 1 ) ){
			CS_Option_Work.sound_type = opt_snd_w[0] ^ 1 ;
			option_sound_set() ;
		}
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 8:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		option_menu_return() ;
		break ;
	}
}

/* the music test's song stepped by add */
static void op_sound_add( Sint8 add )
{
	Sys->cnt_1 += add ;
	Sys->cnt_1 = ( Sys->cnt_1 + 35 ) % 35 ;
}

/* the same, past the songs not yet opened */
static void op_sound_enable_sub( Sint8 add )
{
	Sint8 sec, i, n ;

	switch( sec = OPTION_OPEN( code_open ) , OPTION_STAGES ){	/* sec read in the switch's test */
	case 0:
	default:
		while( 1 ){
			n = 0 ;
			op_sound_add( add ) ;
			for( i = 0 ; i < 6 ; i ++ ) if( bgm_ng[i] != bgm_no[Sys->cnt_1] ) n ++ ;
			if( n == 6 ) break ;
		}
		break ;
	case 1:
		if( sec ){
			while( 1 ){
				n = 0 ;
				op_sound_add( add ) ;
				for( i = 1 ; i < 3 ; i ++ ) if( bgm_ng[i] != bgm_no[Sys->cnt_1] ) n ++ ;
				if( n == 2 ) break ;
			}
		} else {
			while( 1 ){
				n = 0 ;
				op_sound_add( add ) ;
				for( i = 1 ; i < 6 ; i ++ ) if( bgm_ng[i] != bgm_no[Sys->cnt_1] ) n ++ ;
				if( n == 5 ) break ;
			}
		}
		break ;
	case 2:
		if( sec ){
			while( 1 ){
				n = 0 ;
				op_sound_add( add ) ;
				for( i = 0 ; i < 1 ; i ++ ) if( bgm_ng2[i] != bgm_no[Sys->cnt_1] ) n ++ ;
				if( n == 1 ) break ;
			}
		} else {
			while( 1 ){
				n = 0 ;
				op_sound_add( add ) ;
				for( i = 0 ; i < 4 ; i ++ ) if( bgm_ng2[i] != bgm_no[Sys->cnt_1] ) n ++ ;
				if( n == 4 ) break ;
			}
		}
		break ;
	case 3:
		if( sec ) op_sound_add( add ) ;
		else {
			while( 1 ){
				n = 0 ;
				op_sound_add( add ) ;
				for( i = 3 ; i < 6 ; i ++ ) if( bgm_ng[i] != bgm_no[Sys->cnt_1] ) n ++ ;
				if( n == 3 ) break ;
			}
		}
		break ;
	}
}

static void op_sound_move( PLAYER_WORK *w )
{
	static void ( *opt_snd_obj_jmp[] )( PLAYER_WORK *w ) = {
		op_sound_000, op_sound_001, op_sound_002, op_sound_003, op_sound_004, op_sound_005,
		op_sound_006,
	} ;

	opt_snd_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* the panel */
static void op_sound_000( PLAYER_WORK *w )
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

/* the cursor: it moves to its row after six frames */
static void op_sound_001( PLAYER_WORK *w )
{
	static Float pos_y[6] = { 0.0f, -160.0f, -320.0f, -480.0f, -640.0f, -800.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		w->pos.y = pos_y[Sys->cnt_2] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = pos_y[Sys->cnt_2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor's mark: it turns in to its row, then spins there */
static void op_sound_002( PLAYER_WORK *w )
{
	static Float pos_y[6] = { 365.0f, 214.0f, 62.0f, -88.0f, -238.0f, -388.0f } ;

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
		w->pos.x = -10.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 550.0f ;
		w->spd.x = -730.0f ;
		w->spd.y = 365.0f ;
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
			w->pos.x = -730.0f ;
			w->pos.z = -880.0f ;
		} else {
			w->rot.x = w->rot.x - w->acc.x ;
			w->rot.y = w->rot.y - w->acc.y ;
			w->pos.x = w->pos.x + w->spd.x ;
			w->pos.y = w->pos.y + w->spd.y ;
			w->pos.z = w->pos.z + w->spd.z ;
		}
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

/* a setting's name, lit while the cursor is on it */
static void op_sound_003( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a setting's choice: lit when it is the setting's, and pulsing under the cursor */
static void op_sound_004_sub( PLAYER_WORK *w )
{
	Sint8 val ;

	switch( MENU_WK( w )->item ){
	case 0:
		val = opt_snd_w[0] ;
		break ;
	case 1:
		val = CS_Option_Work.bgm_on ^ 1 ;
		break ;
	case 2:
		val = CS_Option_Work.se_on ^ 1 ;
		break ;
	}
	if( MENU_WK( w )->item == Sys->cnt_2 ){
		if( MENU_WK( w )->no == val ) op_item_flash_sub( w ) ;
		else w->col = op_argb_tbl[7] ;
	} else if( MENU_WK( w )->no == val ) w->col = op_argb_tbl[8] ;
	else w->col = op_argb_tbl[5] ;
}

/* a setting's choice */
static void op_sound_004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		if( MENU_WK( w )->item == 2 ) w->pos.y = -160.0f ;
		MENU_WK( w )->sub = Sys->cnt_2 ;
		w->routine_1 = 0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->sub != ( Uint8 )Sys->cnt_2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = Sys->cnt_2 ;
			break ;
		}
		op_sound_004_sub( w ) ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		op_sound_004_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void op_sound_005( PLAYER_WORK *w )
{
}

/* the music test's song's name, while it is open */
static void op_sound_006( PLAYER_WORK *w )
{
	char str[80] ;
	char **name ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( Sys->r_no_6 != 5 && Sys->r_no_6 != 4 ){
			w->routine_0 = 99 ;
			w->in_screen = 0 ;
			break ;
		}
		font_col_set( FONT_WHITE ) ;
		name = bgm_name[Sys->cnt_1] ;
		strcpy( str, name[0] ) ;
		font_print( 0x1ce - ( int )strlen( str ) / 2 * 10, 310.0f, 11.91f, str ) ;
		strcpy( str, name[1] ) ;
		font_print( 0x1ce - ( int )strlen( str ) / 2 * 10, 338.0f, 11.91f, str ) ;
		if( Sys->cnt_1 == 23 || Sys->cnt_1 == 24 ){
			strcpy( str, name[2] ) ;
			font_print( 0x1ce - ( int )strlen( str ) / 2 * 10, 366.0f, 11.91f, str ) ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void op_sound_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} snd_tbl[2] = { { 0, 1, 1 }, { 1, 2, 2 } } ;
	/* the choices: the model, the choice and the setting */
	static struct {
		Sint32	model;
		Sint8	val;
		Sint8	no;
	} snd_val_tbl[6] = { { 11, 0, 0 }, { 12, 1, 0 }, { 13, 0, 1 }, { 14, 1, 1 }, { 13, 0, 2 }, { 14, 1, 2 } } ;
	PLAYER_WORK *w ;
	int i ;
	int j ;

	for( i = 0 ; i < sizeof( snd_tbl ) / sizeof( snd_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_sound_move ;
		w->draw_type = OBJ_POS ;
		w->in_screen = 0 ;
		w->rate_x = snd_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = snd_tbl[i].kind ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[snd_tbl[i].col] ;
		if( w->col.r != 1.0f || w->col.g != 1.0f || w->col.b != 1.0f ) w->draw_type |= OBJ_FADE ;
		if( w->col.a != 1.0f ) w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	for( j = 0 ; j < 6 ; j ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_sound_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = j + 5 ;
		MENU_WK( w )->item = j ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 3 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < sizeof( snd_val_tbl ) / sizeof( snd_val_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = op_sound_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = snd_val_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->no = snd_val_tbl[i].val ;
		MENU_WK( w )->item = snd_val_tbl[i].no ;
		MENU_WK( w )->type = 4 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 30 ) ;
}

/* the work that shows the music test's song */
static void sound_window_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 1 ) ) == NULL ) return ;
	w->jmp_addr = op_sound_move ;
	w->draw_type = OBJ_POS ;
	w->in_screen = 0 ;
	w->rate_x = 31 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->type = 6 ;
	w->pos = op_p3_tbl[0] ;
	w->rot = op_p3_tbl[1] ;
}

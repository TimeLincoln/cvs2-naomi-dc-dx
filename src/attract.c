/* Task 1, the attract: the ranking, the opening and a computer-played fight in turn, and with
   credits in the title, until a player starts. Its coin, credit and copyright messages. */
#include "work.h"
#include "o_sub1.h"
#include "naomi.h"
#include "scr.h"
#include "op.h"
#include "key.h"

extern void win_box_disp( NLVERTEX01 *vt ) ;	/* a box from corner vt[0] to vt[1], in vt[0]'s colour */
extern void *memset( void *s, int c, unsigned long n ) ;
extern unsigned long strlen( const char *s ) ;

#ifdef TARGET_DC
#include "font.h"

extern int CS_SoftResetCheck( int game ) ;
extern void CS_PauseInit( void ) ;
extern void auto_load( void ) ;	/* the save data read from the memory card */
extern void ngp_link_start( void ) ;	/* the link to the Neo Geo Pocket's Card Fighters 2 started */
extern int ngp_link_ck( void ) ;	/* 1 once it is linked, 0 while it waits, else an error */
extern void CS_SecretOpen( void ) ;	/* every secret of the options opened */
#endif
#ifdef CVS2_REV2
extern int player_face_type_check( int side, int groove ) ;	/* 1 for the S, N and K grooves, and for a side's edited one like them */
#endif

static Sint8 coin_blink ;	/* the coin messages blink: 1 shown */
static Sint8 coin_timer ;	/* and the frames to the next blink */

static void demo_init( void ) ;
static void demo_rank( void ) ;
static void demo_demo( void ) ;
static void demo_play( void ) ;
static void demo_wait( void ) ;
static void demo_play00( void ) ;
static void demo_play01( void ) ;
static void demo_wait00( void ) ;
static void demo_wait01( void ) ;
static void demo_spr_work_pull( int no ) ;
static void demo_spr_work_move( PLAYER_WORK *w ) ;
#ifdef TARGET_DC
static void demo_auto( void ) ;
static void ngp_check( void ) ;
static void attract_link_init( void ) ;
static void attract_link_wait( void ) ;
static void attract_link_disp( void ) ;
static void attract_link_end( void ) ;
static void demo_flush( void ) ;
static void attract_logo_init( void ) ;
static void attract_logo_move( void ) ;
static void demo_acc( void ) ;
static void demo_adx( void ) ;
static void demo_adx00( void ) ;
static void demo_adx01( void ) ;
static void demo_pal( void ) ;
static void demo_wait02( void ) ;
extern void GameEntrance( int pl_bit ) ;	/* the home menu's and the network's too */
extern void patch_version_disp( void ) ;
#else
static void start_ck( void ) ;
static void GameEntrance( int pl_bit ) ;
#endif

/****************************************************************/
/*			Task 1: the attract, until a coin goes in or, in	*/
/*			free play, a player starts							*/
/****************************************************************/
void MainDemo( void )
{
	static void ( *main_demo_jmp[] )( void ) = {
		demo_init,
		demo_rank,
		demo_demo,
		demo_rank,
		demo_play,
		demo_wait,
#ifdef TARGET_DC
		demo_auto,
		demo_flush,
		demo_acc,
		demo_adx,
		demo_pal,
		ngp_check,
#endif
	} ;

	main_demo_jmp[Sys->r_no_1]() ;
	Rnd() ;
#ifdef TARGET_DC
	if( CS_SoftResetCheck( 0 ) ) return ;
	if( Sys->game_status == PLAY_DEMO ){
		if( ( Psw[0].on & KEY_START || Psw[1].on & KEY_START )
		 && Sys->r_no_1 != 6 && Sys->r_no_1 != 7 && Sys->r_no_1 != 8 && Sys->r_no_1 != 9
		 && Sys->r_no_1 != 10 && Sys->r_no_1 != 5 && Sys->r_no_1 != 11 ){
			Sys->r_no_1 = 5 ;
			Sys->r_no_2 = 0 ;
		}
	}
#else
	test_sw_ck() ;
	if( Sys->game_status == PLAY_DEMO && Sys->r_no_1 != 5 ){
		if( credit_conf->CoinFlag != NLA_FREEPLAY ){
			if( ( credit_info.Player[0].Credit != 0 ) | ( credit_info.Player[0].Remain != 0 )
			 | ( credit_info.Player[1].Credit != 0 ) | ( credit_info.Player[1].Remain != 0 ) ){
				Sys->r_no_1 = 5 ;
				Sys->r_no_2 = 0 ;
			}
		}
		else start_ck() ;
	}
#endif
}

/*==============================================================*/
/*			The attract's set-up								*/
/*==============================================================*/
static void demo_init( void )
{
	Sys->r_no_1 ++ ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->game_status = PLAY_DEMO ;
	Sys->slow_busy_flag = 0 ;
	Sys->no_attend_flag = 0 ;
	Sys->cs_mode_flag = HOME_ARCADE ;
	if( !Sys->demo_init_load ){
		Sys->demo_init_load = 1 ;
		scene_file_load( SCENE_RANKING ) ;
		scene_file_load( SCENE_OPENING_6 ) ;
	}
	if( Sys->next_demo_no ){
		Sys->r_no_1 = Sys->next_demo_no ;
		Sys->next_demo_no = 0 ;
	}
	memset( &SystemWork.stage, 0, SYS_HALF ) ;
	Work_init_all() ;
#ifdef TARGET_DC
	CS_ResetStop = 0 ;
	CS_ConfigSet() ;
#endif
	coin_blink = 1 ;
	coin_timer = 20 ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	light_set( 0 ) ;
	fog_init( 0 ) ;
#ifndef TARGET_DC
	nlaChangeCreditSequence( 0, NLA_SEQUENCE_START ) ;
	nlaChangeCreditSequence( 1, NLA_SEQUENCE_START ) ;
#endif
	Palette_Init() ;
	Texture_Init() ;
	screen_init() ;
	load_init() ;
}

/*==============================================================*/
static void demo_demo( void )
{
	AdDemoMain() ;
}

/*==============================================================*/
/*			The computer plays a fight							*/
/*==============================================================*/
static void demo_play( void )
{
	static void ( *demo_play_jmp[] )( void ) = {
		demo_play00,
		demo_play01,
	} ;

	demo_play_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_play00( void )
{
	PLAYER_WORK *pl ;
	int i ;

	if( LoadBusyCheck() ) return ;
	CS_GameConfigSet() ;
#ifdef TARGET_DC
	CS_PauseInit() ;
#endif
	Work_init_all() ;
	Palette_Init() ;
	Texture_Init() ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	sdStreamStopN() ;
	scene_load( SCENE_EFFECT ) ;
	scene_load( SCENE_STAGE ) ;
	scene_load( SCENE_TITLE_SPR ) ;
	char_tex_top = 16 ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
#ifdef CVS2_REV2
		Player_work_init( i ) ;
#endif
		pl->team_no = 0 ;
		pl->round_win_cnt = 0 ;
		pl->keep_sp_gauge = 0 ;
		pl->pl_id = i ;
		pl->pl_ism_flag = pl->groove = Rnd() % 6 ;
		if( pl->pl_ism_flag == 1 ) pl->pl_ism_flag = pl->groove = 3 ;
#ifdef CVS2_REV2
		pl->snk_groove = player_face_type_check( pl->pl_id, pl->groove ) ;
#else
		Player_work_init( i ) ;
#endif
		pl_data_set( pl ) ;
		char_init( &char_data[pl->pl_id] ) ;
	}
	player_work[0].pl_flag = 1 ;
	player_work[1].pl_flag = 2 ;
	player_work[0].vs_player = &player_work[1] ;
	player_work[1].vs_player = &player_work[0] ;
	player_work[0].pl_enemy_flag = 1 ;
	player_work[1].pl_enemy_flag = 1 ;
	memset( &SystemWork.stage, 0, SYS_HALF ) ;
	round_work_init() ;
	Sys->pit_off_flag = 1 ;
	Sys->appear_skip = 1 ;
	Sys->nando1 = 7 ;
	Sys->round_timer0 = 0 ;
	nando_init() ;
	stg_sound_load() ;
	pl_sound_load() ;
	camera_init( 1 ) ;
	bg_set( stage_type + 8 ) ;
	fog_set_stage() ;
	light_set_stage() ;
	stage_set_init() ;
	demo_spr_work_pull( 4 ) ;
	Sys->r_no_2 ++ ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 1800 ;
	PlDemoMove() ;
}

/*==============================================================*/
static void demo_play01( void )
{
	demo_insert_disp() ;
	demo_credit_disp() ;
	PlDemoMove() ;
	GameTransSet( scene_disp_e ) ;
	GameTransSet( attract_disp ) ;
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_1 = Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5
			= Sys->r_no_6 = Sys->r_no_7 = 0 ;
		sdStreamStopN() ;
		se_all_off() ;
	}
}

/*==============================================================*/
/*			The ranking											*/
/*==============================================================*/
static void demo_rank( void )
{
	demo_insert_disp() ;
	demo_credit_disp() ;
	Ranking_demo() ;
}

#ifdef TARGET_DC
/*==============================================================*/
/*			The save data read from the memory card				*/
/*==============================================================*/
static void demo_auto( void )
{
	auto_load() ;
}

/*==============================================================*/
/*			The link to Card Fighters 2							*/
/*==============================================================*/
static void ngp_check( void )
{
	static void ( *ngp_check_jmp[] )( void ) = {
		attract_link_init,
		attract_link_wait,
		attract_link_disp,
		attract_link_end,
	} ;

	ngp_check_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void attract_link_init( void )
{
	Sys->r_no_2 ++ ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 120 ;
	ngp_link_start() ;
}

/*==============================================================*/
/*			Linked, the secrets opened; else no message			*/
/*==============================================================*/
static void attract_link_wait( void )
{
	int ret ;

	if( ( ret = ngp_link_ck() ) == 0 ) return ;
	if( ret == 1 ){
		Sys->r_no_2 ++ ;
		CS_SecretOpen() ;
	}
	else Sys->r_no_2 += 2 ;
}

/*==============================================================*/
/*			"Card Fighters 2's link confirmed." and "All the	*/
/*			secret factors opened.", for a while				*/
/*==============================================================*/
static void attract_link_disp( void )
{
	font_print( 100.0f, 214.0f, 0.9f, "\x83\x4a\x81\x5b\x83\x68\x83\x74\x83\x40\x83\x43\x83\x5e\x81\x5b\x83\x59\x82\x51\x82\xcc\x90\xda\x91\xb1\x82\xf0\x8a\x6d\x94\x46\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81\x42" ) ;
	font_print( 100.0f, 246.0f, 0.9f, "\x83\x56\x81\x5b\x83\x4e\x83\x8c\x83\x62\x83\x67\x83\x74\x83\x40\x83\x4e\x83\x5e\x81\x5b\x82\xf0\x91\x53\x82\xc4\x8a\x4a\x95\xfa\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81\x42" ) ;
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 7 ;
		Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	}
}

/*==============================================================*/
static void attract_link_end( void )
{
	Sys->r_no_1 = 7 ;
	Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
}

/*==============================================================*/
/*			A logo (scene 66), faded in from black and out to	*/
/*			white												*/
/*==============================================================*/
static void demo_flush( void )
{
	static void ( *demo_flush_jmp[] )( void ) = {
		attract_logo_init,
		attract_logo_move,
	} ;

	demo_flush_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void attract_logo_init( void )
{
	Sys->r_no_2 ++ ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 300 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	bg_set( 0 ) ;
	screen_init() ;
	screen_fade_set( 0xff000000, 30, SCREEN_FADE_IN ) ;
	scene_file_set( SCENE_LOGO ) ;
	demo_spr_work_pull( 2 ) ;
}

/*==============================================================*/
static void attract_logo_move( void )
{
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
	if( Sys->cnt_0 == 40 ) screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 8 ;
		Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
		bg_set( 1 ) ;
	}
}

/*==============================================================*/
static void demo_acc( void )
{
	Sys->r_no_1 = 9 ;
	Sys->r_no_2 = 0 ;
}

/*==============================================================*/
/*			ADX's logo (scene 64), faded in from white and out	*/
/*			to black; then the attract's start					*/
/*==============================================================*/
static void demo_adx( void )
{
	static void ( *demo_adx_jmp[] )( void ) = {
		demo_adx00,
		demo_adx01,
	} ;

	demo_adx_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_adx00( void )
{
	Sys->r_no_2 ++ ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 300 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	bg_set( 0 ) ;
	screen_init() ;
	screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
	scene_file_set( SCENE_ADX_LOGO ) ;
	demo_spr_work_pull( 3 ) ;
}

/*==============================================================*/
static void demo_adx01( void )
{
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
	if( Sys->cnt_0 == 40 ) screen_fade_set( 0xff000000, 30, SCREEN_FADE_OUT ) ;
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
		bg_set( 0 ) ;
	}
}

/*==============================================================*/
static void demo_pal( void )
{
	Sys->r_no_1 = 6 ;
	Sys->r_no_2 = 0 ;
}

#endif

/*==============================================================*/
/*			The title, with credits in							*/
/*==============================================================*/
static void demo_wait( void )
{
	static void ( *attract_coin_jmp[] )( void ) = {
		demo_wait00,
		demo_wait01,
#ifdef TARGET_DC
		demo_wait02,
#endif
	} ;

	attract_coin_jmp[Sys->r_no_2]() ;
	demo_insert_disp() ;
	demo_credit_disp() ;
#ifdef TARGET_DC
	patch_version_disp() ;
#endif
}

/*==============================================================*/
static void demo_wait00( void )
{
	Sys->r_no_2 ++ ;
#ifdef TARGET_DC
	Sys->cnt_0 = 1800 ;
	Sys->cs_mode_flag = HOME_ARCADE ;
	CS_ResetStop = 0 ;
#endif
	load_init() ;
	sdStreamStopN() ;
	se_all_off() ;
	op_sound_load() ;
	TitleLogoDispInit() ;
	screen_fade_set( -1, 40, SCREEN_FADE_IN ) ;
}

/*==============================================================*/
static void demo_wait01( void )
{
#ifdef TARGET_DC
	if( -- Sys->cnt_0 < 0 ){
		Sys->r_no_1 = Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6
			= Sys->r_no_7 = 0 ;
		Sys->demo_loop_cnt = 0 ;
		Sys->demo_rank_type = 0 ;
		Sys->demo_rank_cnt = 0 ;
		Work_init_all() ;
		return ;
	}
	if( ( Psw[0].on | Psw[1].on ) & KEY_START ){
		Sys->r_no_2 ++ ;
		Sys->cnt_0 = 10 ;
		sdStreamStopN() ;
		se_all_off() ;
		CreditSd( 1 ) ;
		screen_fade_set( -1, 10, SCREEN_FADE_OUT ) ;
	}
#else
	start_ck() ;
#endif
	TitleLogoCamMove() ;
	Work_move( 0 ) ;
	Work_move( 1 ) ;
	GameTransSet( scene_disp ) ;
#ifndef TARGET_DC
	GameTransSet( attract_disp ) ;
#endif
	copyright_disp() ;
}

#ifdef TARGET_DC
/*==============================================================*/
/*			Start pressed: the title fades, then the home menu	*/
/*==============================================================*/
static void demo_wait02( void )
{
	if( -- Sys->cnt_0 < 0 ){
		Sys->game_status = PLAY_TEST ;
		Sys->r_no_0 = 3 ;
		Sys->r_no_1 = Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6
			= Sys->r_no_7 = Sys->cnt_0 = Sys->cnt_1 = Sys->cnt_2 = Sys->cnt_3 = 0 ;
	}
	Work_move( 0 ) ;
	Work_move( 1 ) ;
	GameTransSet( scene_disp ) ;
	copyright_disp() ;
}
#endif

/*==============================================================*/
/*			A work of list 5 that does nothing					*/
/*==============================================================*/
static void demo_spr_work_pull( int no )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = demo_spr_work_move ;
	w->in_screen = 1 ;
	w->draw_type = OBJ_SPR_TBL ;
	w->obj_no = no ;
	w->pos.x = w->pos.y = 0.0f ;
	w->pos.z = 9.0f ;
}

/*==============================================================*/
static void demo_spr_work_move( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The copyright										*/
/****************************************************************/
void copyright_disp( void )
{
	if( Sys->country_flag == NLA_COUNTRY_USA ){
		GTrPrint( 8, 0x180, 9, "^JCAPCOM CO., LTD. 2001," ) ;
		GTrPrint( 8, 0x190, 9, "^JCAPCOM U.S.A.,INC. 2001 ALL RIGHTS RESERVED." ) ;
		GTrPrint( 8, 0x1a0, 9, "^JSNK 2001" ) ;
	}
	else {
		GTrPrint( 24, 0x190, 9, "^JCAPCOM CO., LTD. 2001 ALL RIGHTS RESERVED." ) ;
		GTrPrint( 24, 0x1a0, 9, "^JSNK 2001" ) ;
	}
}

/****************************************************************/
/*			The match's kind, in a box							*/
/****************************************************************/
void attract_disp( void )
{
#ifndef TARGET_DC
	static char *match_str[] = {
		"RATIO  MATCH",
		"SINGLE MATCH",
		"3 on 3 MATCH",
	} ;

	NLVERTEX01 vt[2] ;

	if( Sys->pass_open ){
		GTrPrint( 0x1b8, 50, 16, match_str[Sys->battle_type] ) ;
		vt[0].x = 426.0f ;
		vt[1].x = 622.0f ;
		vt[0].y = 36.0f ;
		vt[1].y = 78.0f ;
		vt[0].z = vt[1].z = 10.1f ;
		vt[0].col = vt[1].col = 0xffffffff ;
		win_box_disp( vt ) ;
		vt[0].x = 430.0f ;
		vt[1].x = 618.0f ;
		vt[0].y = 40.0f ;
		vt[1].y = 74.0f ;
		vt[0].z = vt[1].z = 10.0f ;
		vt[0].col = vt[1].col = 0xff000000 ;
		win_box_disp( vt ) ;
	}
#endif
}

#ifndef TARGET_DC
/*==============================================================*/
/*			A side with credit enough starts the game			*/
/*==============================================================*/
static void start_ck( void )
{
	Sint8 side = 0 ;

	if( Psw[0].on & KEY_START ) side += credit_enough_ck( 0, 0 ) ;
	if( side && Sys->here_disable ) goto skip ;
	if( Psw[1].on & KEY_START ) side += credit_enough_ck( 1, 0 ) ;
skip:
	if( side != 0 ){
		GameEntrance( side ) ;
		GameTransReset() ;
	}
}

#endif
/*==============================================================*/
void GameEntrance( int pl_bit )
{
	int i ;

	if( Sys->event_flag ) pl_bit = 3 ;
	Sys->player_flag = pl_bit ;
	Sys->sanka_flag = pl_bit ;
	Sys->game_status = PLAY_GAME ;
	for( i = 0 ; i < 2 ; i ++ ) Player_work_init_sys( i ) ;
	if( Sys->player_flag & 1 ) player_work[0].pl_r_no_0 = ENTRY_PLAY ;
	if( Sys->player_flag & 2 ) player_work[1].pl_r_no_0 = ENTRY_PLAY ;
	player_work[0].pl_flag = 1 ;
	player_work[1].pl_flag = 2 ;
	Sys->r_no_0 = 2 ;
	Sys->r_no_1 = Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6
		= Sys->r_no_7 = Sys->cnt_0 = Sys->cnt_1 = Sys->cnt_2 = Sys->cnt_3 = 0 ;
}

#ifdef CVS2_REV2
/*==============================================================*/
/*			The version, at the top right (none on the US disc)	*/
/*==============================================================*/
void patch_version_disp( void )
{
#ifdef TARGET_DC
	if( Sys->game_status == PLAY_DEMO ){
		if( Sys->patch_ver[0] ) GTrPrint( 0x1ea, 60, 9, "VER.%d.%02d", Sys->patch_ver[0], Sys->patch_ver[1] ) ;
	}
	else if( Sys->patch_ver_use[0] ) GTrPrint( 0x1ea, 110, 9, "VER.%d.%02d", Sys->patch_ver_use[0], Sys->patch_ver_use[1] ) ;
#endif
}

#endif
/****************************************************************/
/*			Each side's credits									*/
/****************************************************************/
void demo_credit_disp( void )
{
#ifndef TARGET_DC
	if( credit_conf->CoinFlag != NLA_FREEPLAY ){
		GTrPrint( 16, 0x1b4, 9, "%s", credit_str1 ) ;
		if( credit_conf->ChuteType ){
			GTrPrint( ( 44 - strlen( credit_str2 ) ) * 14, 0x1b4, 9, "%s", credit_str2 ) ;
		}
	}
#endif
}

/****************************************************************/
/*			Insert a coin, or press start, blinking				*/
/****************************************************************/
void demo_insert_disp( void )
{
	coin_timer -- ;
	if( coin_timer == 0 ){
		coin_blink = 1 - coin_blink ;
		if( coin_blink == 0 ) coin_timer = 15 ;
		else coin_timer = 20 ;
	}
#ifdef TARGET_DC
	if( coin_blink == 1 ) GTrPrint( 0xc2, 0x160, 9, "PRESS START BUTTON" ) ;
#else
	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		if( coin_blink == 1 ) GTrPrint( 0x101, 0x160, 9, "FREE PLAY" ) ;
		return ;
	} else if( !credit_conf->ChuteType ){
		if( credit_info.Player[0].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) GTrPrint( 0xc2, 0x160, 9, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[0].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) GTrPrint( 0xbb, 0x160, 9, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[0].Credit ){
				if( coin_blink == 1 ) GTrPrint( 0xc2, 0x170, 9, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) GTrPrint( 0xde, 0x160, 9, "INSERT COIN(S)" ) ;
		}
	} else {
		if( credit_info.Player[0].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) GTrPrint( 16, 0x160, 9, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[0].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) GTrPrint( 16, 0x160, 9, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[0].Credit ){
				if( coin_blink == 1 ) GTrPrint( 16, 0x170, 9, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) GTrPrint( 16, 0x160, 9, "INSERT COIN(S)" ) ;
		}
		if( credit_info.Player[1].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) GTrPrint( 0x17a, 0x160, 9, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[1].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) GTrPrint( 0x16c, 0x160, 9, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[1].Credit ){
				if( coin_blink == 1 ) GTrPrint( 0x17a, 0x170, 9, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) GTrPrint( 0x1b2, 0x160, 9, "INSERT COIN(S)" ) ;
		}
	}
#endif
}

/****************************************************************/
/*			The stage and the two fighters of the ranking's		*/
/*			fight, at random									*/
/****************************************************************/
void play_demo_work_set( void )
{
	static Uint8 demo_pl_tbl0[32] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x20,
		0x21, 0x23, 0x24, 0x25, 0x2c, 0x2f, 0x21, 0x23, 0x24, 0x25, 0x2c, 0x2f, 0x0a, 0x0d, 0x0e, 0x00,
	} ;
	static Uint8 demo_pl_tbl1[32] = {
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x22,
		0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x1e, 0x22, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x16, 0x19,
	} ;

	Uint8 pl_buff ;
#ifdef CVS2_REV2
	PLAYER_WORK *w ;
	int i, j ;
#endif

	stage_type = Rnd() % 6 ;
#ifdef TARGET_US
	if( stage_type == 1 ) stage_type = 6 ;	/* the US disc's never picks stage 1 */
#endif
	Player_work_init_sys( 0 ) ;
	pl_buff = demo_pl_tbl0[Rnd() & 31] ;
	if( pl_buff == 15 || pl_buff == 31 || pl_buff == 45 || pl_buff == 46 ) pl_buff = 0 ;
	player_work[0].load_pl_type = pl_buff ;
	Player_work_init_sys( 1 ) ;
	pl_buff = demo_pl_tbl1[Rnd() & 31] ;
	if( pl_buff == 15 || pl_buff == 31 || pl_buff == 45 || pl_buff == 46 ) pl_buff = 16 ;
	player_work[1].load_pl_type = pl_buff ;
#ifdef CVS2_REV2
	/* each side a team of one, its character first and -1 after it */
	for( i = 0 ; i < 2 ; i ++ ){
		w = &player_work[i] ;
		w->team_cnt = 1 ;
		for( j = 0 ; j < 4 ; j ++ ){
			w->team_pl_type[j] = -1 ;
			w->team_order[j] = -1 ;
			w->team_color[j] = -1 ;
			w->team_ratio[j] = 0 ;
		}
		w->team_pl_type[0] = w->load_pl_type ;
		w->team_order[0] = 0 ;
		w->team_color[0] = 0 ;
		w->team_ratio[0] = 3 ;
	}
#endif
}

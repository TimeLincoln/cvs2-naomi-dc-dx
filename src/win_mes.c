/* The win scene after a match won: the winner's words, then the next match, the continue or the hidden
   fighter; and the bosses, a hidden fighter after the fourth match and the last boss after the fifth. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "o_sub1.h"
#include "font.h"
#ifdef TARGET_DC
#include "dc.h"
#endif

extern Sint32 Dm20_set( void ) ;
#ifdef TARGET_DC
extern SW_WORK net_game_sw[2] ;	/* each side's keys in the network game */
#endif
extern const Uint8 pl_sex_tbl[] ;	/* by character: 1 a woman; picks the line's colour */
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern void Dm06_set( void ) ;
Sint16 mes_kind ;	/* the winner's words: 0 to its partner, 1 about a boss, 2 its own */
static Sint16 win_mes_lines ;	/* their lines, 1 or 2 */
static Sint16 win_mes_chr ;	/* the partner or boss they are about */
static Sint32 *win_mes_tbl ;	/* their lines, from the file's start */
static Sint8 win_mes_step ;
static Sint16 win_mes_timer ;	/* the frames to the next letters */
static Sint16 win_mes_len[2] ;	/* each line's letters */
static Sint16 win_mes_cnt[2] ;	/* and those shown */
static char win_mes_str0[80], win_mes_str1[80] ;	/* the lines as far as shown */
static char *win_mes_dst0, *win_mes_src0, *win_mes_dst1, *win_mes_src1 ;
static Sint8 mes_end ;	/* the words are all shown */
#if defined( HOST_PORT ) && defined( TARGET_DC )
#define WIN_MES_WAIT	260	/* longer than any words take, in English or Japanese */
static Sint16 win_mes_wait ;	/* the frames until they count as shown, when two players read two languages */
#endif
/* the home game's screens after a match (play_end.c); unused on the arcade */
char end_str0[16], end_str1[16] ;	/* each side's line */
Sint8 end_cursor ;	/* the menu's choice */
Float end_step ;	/* the cursor's step down, a line at a time */

/* the head of the country's file of the winners' words */
typedef struct {
	Sint32	mes ;	/* 000: each character's messages' tables of lines, from the file's start */
	Sint32	lines ;	/* 004: each character's messages' counts of lines */
	Sint32	no ;	/* 008: the message about another character: from 8 a boss, from 56 a partner */
} WIN_HEAD ;
#ifdef CVS2_REV2
#define MES_ADRS	RAM_ADRS( 0x0c800000 )
#else
#define MES_ADRS	RAM_ADRS( 0x0c8b0000 )
#endif
#define win_head	( ( WIN_HEAD * )MES_ADRS )
/* the head as words: [0] the messages' tables, [1] their counts of lines (WIN_HEAD's mes and lines) */
#define MES_TBL	( ( Sint32 * )MES_ADRS )

#ifdef CVS2_REV2
extern int player_face_type_check( int side, int groove ) ;	/* s_play.c: 1 for an SNK groove */
#else
extern int player_face_type_check( int groove ) ;	/* s_play.c: 1 for an SNK groove */
#endif
extern Sint8 Pl_color_set( int side, int no ) ;	/* s_play.c: a computer member's colour */
extern void ToSelect( void ) ;
extern void CpuHereMain( void ) ;	/* sel_join.c: a side joining in the win scene */
void CpuHereCheck( PLAYER_WORK *pl ) ;
void boss_select_set( Sint8 no ) ;
void BossBattleCheck( void ) ;
void BossBattleSet( PLAYER_WORK *pl ) ;
void win_main( void ) ;
static void win_demo00( void ) ;
static void win_demo01( void ) ;
static void win_demo02( void ) ;
static void win_demo03( void ) ;
static void win_demo04( void ) ;
static void win_demo05( void ) ;
static void win_demo06( void ) ;
static void set_mess_adrs( Sint8 chr, Uint16 no ) ;
static char *get_mess_adrs( Sint8 no ) ;
static void win_message( int flag ) ;

/* by the winner, its partner's line's colour when the partner is Chang */
static Uint8 win_col_tbl[PL_MAX] = {
	7, 7, 7, 7, 7, 11, 7, 11,
	7, 11, 7, 7, 7, 7, 7, 7,
	11, 7, 11, 7, 7, 11, 7, 7,
	11, 11, 11, 7, 7, 11, 11, 7,
	7, 11, 7, 11, 11, 7, 11, 11,
	11, 11, 11, 7, 7, 7, 7, 7,
} ;

/*==============================================================*/
/*			The bosses: a hidden fighter after the fourth		*/
/*			match, and the last boss after the fifth			*/
/*==============================================================*/
/* a hidden fighter for the fifth match, when a side has played well enough */
void CpuHereCheck( PLAYER_WORK *pl )
{
	PLAYER_WORK *em ;
	int chr, i ;

	Sys->cpu_here_flag = 0 ;
	if( Sys->boss_mode_flag ) return ;
	if( pl->code_flag ) goto end ;
	em = pl->vs_player ;
	if( pl->pl_demo_bit & 1 ){
		if( pl->pl_demo_bit & 64 ) return ;
		stage_type = Sys->boss_stage ;
	} else {
		if( Sys->r_no_2 != 2 ) return ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag ) return ;
#endif
		if( Sys->win_player == -1 ) return ;
		if( Sys->entry_flag == 3 ) return ;
		if( Sys->boss_demo_flag ) return ;
		if( pl->my_stage_num != 4 ) return ;
		if( pl->pl_enemy_flag ) return ;
		if( pl->pl_demo_bit & 64 ) return ;
		if( pl->boss_ng_flag ) return ;
		if( pl->first_atck_cnt > 5 ) return ;
		if( Sys->sp_em_cnt[pl->pl_id] > 2 ) return ;
		if( !pl->provoke_cnt ) Sys->boss_tbl_no = Rnd() & 3 ;
		else Sys->boss_tbl_no = ( pl->provoke_cnt - 1 ) & 3 ;
		Sys->boss_stage = stage_type ;
	}
	chr = Sys->boss_tbl_no & 1 ? PL_GEESE : PL_BISON ;
	Sys->cpu_here_flag = 1 ;
	em->groove = Rnd() % 6 ;
#ifdef CVS2_REV2
	em->snk_groove = player_face_type_check( em->pl_id, em->groove ) ;
#else
	em->snk_groove = player_face_type_check( em->groove ) ;
#endif
	em->team_cnt = 1 ;
	em->team_order[0] = 0 ;
	em->team_pl_type[0] = chr ;
	if( Sys->battle_type == BATTLE_SINGLE ) em->team_ratio[0] = 1 ;
	else em->team_ratio[0] = 3 ;
	em->team_color[0] = Pl_color_set( em->pl_id, 0 ) ;
	for( i = 1 ; i < 4 ; i ++ ){
		em->team_order[i] = -1 ;
		em->team_pl_type[i] = -1 ;
		em->team_ratio[i] = 0 ;
		em->team_color[i] = 0 ;
	}
end :
	;
}

/* the last boss no (as boss_tbl) straight after the fourth match, for the side that started
   alone; unused, and empty on the arcade */
void boss_select_set( Sint8 no )
{
#ifdef TARGET_DC
	PLAYER_WORK *w ;

	if( Sys->win_player == -1 ) return ;
	if( Sys->vs_flag ) return ;
	if( Sys->cpu_here_flag ) return ;
	if( Sys->entry_flag == 3 ) return ;
	if( !Sys->entry_flag ) return ;
	if( !Sys->stage_clr_flag ) return ;
	if( Sys->boss_mode_flag ) return ;
	w = Sys->player_flag == 1 ? &player_work[0] : &player_work[1] ;
	if( w->code_flag ) return ;
	if( w->my_stage_num != 4 ) return ;
	if( w->pl_enemy_flag ) return ;
	w->pl_demo_bit |= 1 ;
	w->pl_demo_bit |= 2 ;
	w->pl_demo_bit |= 64 ;
	w->pl_demo_bit |= 32 ;
	switch( no ){
	case 0 :
		Sys->boss_demo_flag = 1 ;
		break ;
	case 1 :
		Sys->boss_demo_flag = 1 ;
		break ;
	case 2 :
		Sys->boss_demo_flag = 2 ;
		break ;
	case 3 :
		Sys->boss_demo_flag = 2 ;
		break ;
	}
	Sys->boss_talk_no = no ;
	Sys->next_ending = 0 ;
	Sys->boss_set_flag = 1 ;
#endif
}

/* the last boss, when the winner has played well enough: 2 the stronger one */
void BossBattleCheck( void )
{
	PLAYER_WORK *w ;
	int n, chr ;

	Sys->boss_demo_flag = 0 ;
	if( Sys->r_no_2 != 2 ) return ;
	if( Sys->boss_mode_flag ) return ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag ) return ;
#endif
	if( Sys->win_player == -1 ) return ;
	if( Sys->vs_flag ) return ;
	if( Sys->cpu_here_flag ) return ;
	w = &player_work[Sys->win_player] ;
	if( w->code_flag ) return ;
	if( Sys->stage != 4 ) return ;
	if( w->pl_enemy_flag ) return ;
	if( w->pl_demo_bit & 2 ) return ;
	n = 0 ;
	if( w->pl_demo_bit & 1 && w->pl_demo_bit & 32 ) n ++ ;
	if( w->gp_point + w->score >= 1500000 ) n ++ ;
	if( Sys->charisma_cnt[w->pl_id] >= 1 ) n ++ ;
	if( n >= 2 ){
		Sys->boss_demo_flag = 2 ;
	} else {
		n = 0 ;
		if( w->pl_demo_bit & 1 ) n ++ ;
		if( w->gp_point + w->score >= 1000000 ) n ++ ;
		if( Sys->charisma_cnt[w->pl_id] + Sys->sp_com_cnt[w->pl_id] >= 4 || Sys->sp_kcom_cnt[w->pl_id] >= 2 ) n ++ ;
		if( n < 2 ) return ;
		Sys->boss_demo_flag = 1 ;
	}
	if( 0 ) w->pl_demo_bit |= 2 ;	/* left out of the build */
	w->pl_demo_bit |= 2 ;
	if( Sys->boss_tbl_no < 2 ){
		chr = ( Sys->boss_demo_flag == 1 ) ? PL_AKUMA : PL_SHIN_GOUKI ;
	} else {
		chr = ( Sys->boss_demo_flag == 1 ) ? PL_RUGAL : PL_GOD_RUGAL ;
	}
	switch( chr ){
	case 13 :
		Sys->boss_talk_no = 0 ;
		break ;
	case 25 :
		Sys->boss_talk_no = 1 ;
		break ;
	case 45 :
		Sys->boss_talk_no = 2 ;
		break ;
	case 46 :
		Sys->boss_talk_no = 3 ;
		break ;
	}
}

/* the last boss's team: itself alone */
void BossBattleSet( PLAYER_WORK *pl )
{
	static Sint8 boss_tbl[4] = { 13, 25, 45, 46 } ;
	PLAYER_WORK *em ;
	int i ;

	em = pl->vs_player ;
	stage_type = Sys->boss_talk_no < 2 ? 8 : 9 ;
	em->groove = Rnd() % 6 ;
#ifdef CVS2_REV2
	em->snk_groove = player_face_type_check( em->pl_id, em->groove ) ;
#else
	em->snk_groove = player_face_type_check( em->groove ) ;
#endif
	em->team_cnt = 1 ;
	em->team_order[0] = 0 ;
	em->team_pl_type[0] = boss_tbl[Sys->boss_talk_no & 3] ;
	if( Sys->battle_type == BATTLE_SINGLE ) em->team_ratio[0] = 1 ;
	else em->team_ratio[0] = 3 ;
	em->team_color[0] = Pl_color_set( em->pl_id, 0 ) ;
	for( i = 1 ; i < 4 ; i ++ ){
		em->team_order[i] = -1 ;
		em->team_pl_type[i] = -1 ;
		em->team_ratio[i] = -1 ;
		em->team_color[i] = -1 ;
	}
	if( !Sys->one_coin_flag ){
		Sys->nando1 = 7 ;
		nando_init() ;
	}
}

/*==============================================================*/
/*			The win scene: the winner's words, then the next	*/
/*			match, the continue, or the hidden fighter			*/
/*==============================================================*/
void win_main( void )
{
	static void ( *win_jmp[7] )( void ) = {
		win_demo00, win_demo01, win_demo02, win_demo03, win_demo04, win_demo05, win_demo06,
	} ;

	win_jmp[Sys->r_no_4]() ;
}

/* the scene's files and music, and the winner's words picked */
static void win_demo00( void )
{
	PLAYER_WORK *w ;
	Sint8 *no_tbl ;
	Sint8 i ;
	int chr, n, key ;

#ifdef CVS2_REV2
	if( LoadBusyCheck() ) return ;
#endif
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	light_set( 0 ) ;
	fog_init( 0 ) ;
	if( Sys->back_load_flag ){
#ifdef CVS2_REV2
		memcpy( ( void * )MES_ADRS, ( void * )RAM_ADRS( 0x0c500000 ), 0x190000 ) ;
#endif
		scene_load( SCENE_RESULT_1 ) ;
		scene_load( SCENE_COMMON ) ;
		if( Sys->boss_mode_flag || !Sys->continue_on || !Sys->entry_flag || Sys->event_flag ){
			scene_load( SCENE_RESULT_2 ) ;
			ex_sound_load2() ;
		}
#ifdef CVS2_REV2
		if( Sys->entry_flag && !Sys->event_flag ){
			scene_file_req( SCENE_VS ) ;
			scene_file_req( SCENE_STAGE ) ;
			load_req_player_face( 1 << ( 1 - Sys->win_player ) ) ;
		}
#ifdef TARGET_DC
		else if( Sys->easy_continue ) scene_file_req( SCENE_VS ) ;
#endif
#else
		country_file_req() ;
#endif
#ifdef TARGET_US
		Sys->r_no_4 ++ ;	/* the US disc's steps on in each arm */
#endif
	} else {
		scene_file_set( SCENE_RESULT_1 ) ;
		scene_load( SCENE_COMMON ) ;
		if( Sys->boss_mode_flag || !Sys->continue_on || !Sys->entry_flag || Sys->event_flag ){
			scene_file_set( SCENE_RESULT_2 ) ;
			ex_sound_load2() ;
		}
		country_file_load() ;
#ifdef TARGET_US
		Sys->r_no_4 ++ ;
#endif
	}
#ifndef TARGET_US
	Sys->r_no_4 ++ ;
#endif
	Sys->cnt_3 = 0 ;
	Sys->cnt_4 = 0 ;
	Sys->no_attend_flag = 1 ;
	if( !Sys->entry_flag || Sys->event_flag ) Sys->name_entry_off = 1 ;
	screen_fade_set( 0, 32, SCREEN_WIPE_IN_A ) ;
	Dm06_set() ;
#ifdef TARGET_DC
	if( Sys->entry_flag && Sys->entry_flag != 3 && !Sys->cs_mode_flag ){
		w = ( Sys->entry_flag == 1 ) ? &player_work[0] : &player_work[1] ;
		if( w->my_stage_num == 4 ) n = BGM_WIN4 ;
		else n = Rnd() % 3 + BGM_WIN1 ;
	} else n = Rnd() % 3 + BGM_WIN1 ;
	bgm_load( n ) ;
#else
	if( Sys->entry_flag && Sys->entry_flag != 3 ){
		w = ( Sys->entry_flag == 1 ) ? &player_work[0] : &player_work[1] ;
		if( w->my_stage_num == 4 ) n = BGM_WIN4 ;
		else n = Rnd() % 3 + BGM_WIN1 ;
	} else n = Rnd() % 3 + BGM_WIN1 ;
	bgm_req( n ) ;
#endif
	win_mes_step = mes_end = 0 ;
	do {	/* the message picked: a once-through block, left by break */
		n = Rnd() & 7 ;
		w = &player_work[Sys->win_player] ;
		chr = w->team_pl_type[w->team_order[w->team_no]] ;
		key = MES_TBL[2] ;	/* the head's offset of the words about others */
		no_tbl = ( Sint8 * )( key + MES_ADRS ) ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag != HOME_NETWORK ) key = w->sys_sw_buff->new & KEY_BUTTON ;
		else key = net_game_sw[Sys->win_player].new & KEY_BUTTON ;
#else
		if( !Sys->country_flag ) key = w->sys_sw_buff->new & KEY_BUTTON ;
		else goto mes_win ;
#endif
		if( key ){
			if( key == KEY_LP ) n = 0 ;
			if( key == KEY_MP ) n = 1 ;
			if( key == KEY_LK ) n = 2 ;
			if( key == KEY_MK ) n = 3 ;
			if( key == ( KEY_LP | KEY_MP ) ) n = 4 ;
			if( key == ( KEY_LK | KEY_MK ) ) n = 5 ;
			if( key == ( KEY_LP | KEY_LK ) ) n = 6 ;
			if( key == ( KEY_MP | KEY_MK ) ) n = 7 ;
			if( key == KEY_HP ) n = 8 ;
			if( key == KEY_HK ) n = 9 ;
		}
		switch( chr ){
		case 13 :
			if( Rnd() & 1 || n == 8 ) goto mes_boss ;
			goto mes_win ;
		case 15 :
		case 31 :
		case 45 :
		case 46 :
			goto mes_win ;
		}
		if( w->team_cnt == 1 || Sys->battle_type == BATTLE_SINGLE ){
			if( !key ) goto mes_win ;
			if( Rnd() & 1 || n == 8 ) goto mes_boss ;
			goto mes_win ;
		}
		if( n == 8 ) goto mes_boss ;
		if( n == 9 ) goto mes_pair ;
		if( key ) goto mes_win ;
		mes_kind = Rnd() % 3 ;
		if( mes_kind == 1 ) goto mes_boss ;
		if( mes_kind == 2 ) goto mes_win ;
	mes_pair :
		mes_kind = 0 ;
		i = ( w->team_no + 1 ) % w->team_cnt ;
		n = w->team_pl_type[w->team_order[i]] ;
		if( n == 15 || n == 31 || n == 45 || n == 46 ) goto mes_win ;
		set_mess_adrs( chr, *( n + 56 + no_tbl ) ) ;
		win_mes_chr = n ;
		break ;
	mes_win :
		n &= 7 ;
		mes_kind = 2 ;
		set_mess_adrs( chr, n ) ;
		break ;
	mes_boss :
		n = Sys->last_enemy ;
		mes_kind = 1 ;
		win_mes_chr = n ;
		set_mess_adrs( chr, *( n + 8 + no_tbl ) ) ;
	} while( 0 ) ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_NETWORK ) com_load_set( 0 ) ;
#endif
	nfInit( 0 ) ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* the fade in, and two seconds; the hidden fighter's challenge next */
static void win_demo01( void )
{
	PLAYER_WORK *w ;

#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			break ;
		case 0 :
			GameTransSet( scene_disp_e ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	}
#endif
	if( Sys->here_busy_flag ) return ;
	Sys->cnt_3 ++ ;
	if( Sys->cpu_here_flag ) Sys->no_attend_flag = 1 ;
	if( !Sys->entry_flag || Sys->event_flag ){
		Sys->no_attend_flag = 1 ;
		Sys->name_entry_off = 1 ;
	} else Sys->no_attend_flag = 0 ;
	if( !screen_fade_ck() ){
#ifdef TARGET_DC
		if( Sys->cs_mode_flag != HOME_NETWORK && Clear_demo_cut() ) Sys->cnt_3 = 119 ;
#else
		if( Clear_demo_cut() ) Sys->cnt_3 = 119 ;
#endif
		if( Sys->cnt_3 == 120 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_4 = 900 ;
			if( !Sys->boss_mode_flag ){
				if( Sys->entry_flag && !Sys->event_flag ) Sys->no_attend_flag = 0 ;
			}
			if( Sys->cpu_here_flag ){
				w = Sys->entry_flag == 1 ? &player_work[0] : &player_work[1] ;
				if( !( w->pl_demo_bit & 1 ) && !w->code_flag ){
					w->pl_demo_bit |= 1 ;
					Sys->r_no_4 = 5 ;
					Sys->no_attend_flag = 1 ;
					Sys->here_r_no = 0 ;
					Sys->here_busy_flag = 0 ;
				}
			}
		}
	}
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* the words, then the next match, the continue or the game's end */
static void win_demo02( void )
{
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			break ;
		case 0 :
			win_message( 0 ) ;
			GameTransSet( scene_disp_e ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	}
#endif
	if( Sys->here_busy_flag ) return ;
	if( !Sys->entry_flag || Sys->event_flag ){
		Sys->no_attend_flag = 1 ;
		Sys->name_entry_off = 1 ;
	} else Sys->no_attend_flag = 0 ;
	if( mes_end && Clear_demo_cut() ) Sys->cnt_4 = 4 ;
	if( -- Sys->cnt_4 < 0 ){
		if( Sys->entry_flag ) Sys->r_no_4 ++ ;
		else {
			if( Sys->boss_mode_flag ){
				Sys->r_no_2 = 5 ;
				Sys->r_no_3 = 1 ;
				Sys->r_no_4 = 0 ;
			} else {
				if( Sys->continue_on ) Sys->r_no_2 = 3 ;
				else Sys->r_no_2 = 5 ;
				Sys->r_no_3 = Sys->r_no_4 = 0 ;
			}
			Sys->complete_cnt = 0 ;
		}
	}
	win_message( 1 ) ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* a player won: the words a while longer */
static void win_demo03( void )
{
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			break ;
		case 0 :
			win_message( 0 ) ;
			GameTransSet( scene_disp_e ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	}
#endif
	if( Sys->here_busy_flag ) return ;
	if( !Sys->entry_flag || Sys->event_flag ){
		Sys->no_attend_flag = 1 ;
		Sys->name_entry_off = 1 ;
	} else Sys->no_attend_flag = 0 ;
	Sys->cnt_3 ++ ;
#ifdef TARGET_DC
	if( Sys->cnt_3 == 300 ) bgm_load( BGM_NOIS ) ;
	if( Clear_demo_cut() || Sys->cnt_3 == 350 ){
		Sys->r_no_5 = 0 ;
		Sys->no_attend_flag = 1 ;
		Sys->r_no_4 ++ ;
		Work_move( 5 ) ;
		GameTransSet( scene_disp_e ) ;
		if( Sys->cs_mode_flag == HOME_NETWORK ) com_load_set( 1 ) ;
		return ;
	}
	win_message( 1 ) ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
#else
	if( Sys->cnt_3 == 300 ) bgm_req( BGM_NOIS ) ;
	if( Clear_demo_cut() || Sys->cnt_3 == 350 ){
		Sys->r_no_5 = 0 ;
		Sys->no_attend_flag = 1 ;
		Sys->r_no_4 ++ ;
	} else win_message( 1 ) ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
#endif
}

/* the fade out, then the next match */
static void win_demo04( void )
{
	PLAYER_WORK *w ;

	if( !Sys->r_no_5 ){
		screen_fade_set( 0, 0, SCREEN_WIPE_OUT_A ) ;
		Sys->r_no_5 ++ ;
		Sys->cnt_5 = 39 ;
	} else if( Sys->r_no_5 == 1 ){
		if( -- Sys->cnt_5 < 0 ) Sys->r_no_5 ++ ;
	} else {
		w = &player_work[Sys->win_player] ;
		w->team_order[0] = 0 ;
		w->team_order[1] = 1 ;
		w->team_order[2] = 2 ;
		Work_init_all() ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag == HOME_NETWORK ){
			Sys->r_no_3 = 6 ;
			Sys->r_no_4 = 0 ;
			if( Sys->rebattle_flag ) ToSelect() ;
		} else {
			Sys->r_no_3 = 0 ;
			Sys->r_no_4 = 0 ;
		}
#else
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
#endif
		Sys->r_no_5 = 0 ;
		Sys->cnt_3 = 0 ;
		Sys->cnt_4 = 0 ;
		Sys->cnt_5 = 0 ;
		Sys->no_attend_flag = 1 ;
		sdStreamStopN() ;
	}
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* the hidden fighter's challenge */
static void win_demo05( void )
{
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
	CpuHereMain() ;
}

/* its talk */
static void win_demo06( void )
{
	if( Dm20_set() ) Sys->r_no_4 = 4 ;
}

/* a character's message no: its lines and their count */
static void set_mess_adrs( Sint8 chr, Uint16 no )
{
	Sint32 * volatile top, *tbl ;	/* top: kept in the frame */
	Sint32 ofs ;
	Sint8 *cnt ;

	tbl = ( Sint32 * )( MES_TBL[0] + MES_ADRS ) ;
	top = tbl ;
	ofs = top[chr] ;
	tbl = ( Sint32 * )( ofs + MES_ADRS ) ;
	ofs = tbl[no] ;
	win_mes_tbl = tbl = ( Sint32 * )( ofs + MES_ADRS ) ;
	tbl = ( Sint32 * )( MES_TBL[1] + MES_ADRS ) ;
	ofs = tbl[chr] ;
	cnt = ( Sint8 * )( ofs + MES_ADRS ) ;
	win_mes_lines = cnt[no] ;
}

/* its line no */
static char *get_mess_adrs( Sint8 no )
{
	char *str ;

	str = ( char * )win_mes_tbl[no] ;
	str += MES_ADRS ;
	return str ;
}

/* the message, a letter at a time (two in Japan), then all of it at Start */
static void win_message( int flag )
{
	PLAYER_WORK *w ;
	char *src ;
	int col, i, n, chr ;
	char str[80] ;

	w = &player_work[Sys->win_player] ;
	col = pl_sex_tbl[w->team_pl_type[w->team_order[w->team_no]]] ;
	if( Sys->cnt_3 < 120 ) return ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
	if( flag && win_mes_wait > 0 ) win_mes_wait -- ;
#endif
	switch( win_mes_step ){
	case 0 :
#ifdef CVS2_REV2
		memset( win_mes_str0, 0, sizeof( win_mes_str0 ) ) ;
		memset( win_mes_str1, 0, sizeof( win_mes_str1 ) ) ;
		if( !flag ) break ;
		win_mes_step ++ ;
#else
		if( !flag ) break ;
		win_mes_step ++ ;
		memset( win_mes_str0, 0, sizeof( win_mes_str0 ) ) ;
		memset( win_mes_str1, 0, sizeof( win_mes_str1 ) ) ;
#endif
		win_mes_timer = 0 ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
		win_mes_wait = host_mixed_text ? WIN_MES_WAIT : 0 ;
#endif
		win_mes_cnt[0] = win_mes_cnt[1] = 0 ;
		win_mes_dst0 = win_mes_str0 ;
		win_mes_dst1 = win_mes_str1 ;
		switch( mes_kind ){
		case 0 :
			src = get_mess_adrs( 0 ) ;
			win_mes_len[0] = strlen( src ) ;
			win_mes_src0 = src ;
			src = get_mess_adrs( 1 ) ;
			win_mes_len[1] = strlen( src ) ;
			win_mes_src1 = src ;
			break ;
		case 1 :
		case 2 :
			src = get_mess_adrs( 0 ) ;
			win_mes_len[0] = strlen( src ) ;
			win_mes_src0 = src ;
			if( win_mes_lines == 2 ){
				src = get_mess_adrs( 1 ) ;
				win_mes_len[1] = strlen( src ) ;
				win_mes_src1 = src ;
			} else win_mes_len[1] = 0 ;
			break ;
		}
	case 1 :
		if( flag ){
			if( Clear_demo_cut() ){
				win_mes_step = 4 ;
				break ;
			}
			win_mes_timer -- ;
		}
		if( win_mes_timer <= 0 ){
#ifdef TARGET_DC
			win_mes_timer = 4 ;
			for( i = 0 ; i < 2 ; i ++ ){
				if( win_mes_len[0] == win_mes_cnt[0] ){
					win_mes_step ++ ;
					break ;
				} else {
					*win_mes_dst0 ++ = *win_mes_src0 ++ ;
					win_mes_cnt[0] ++ ;
					if( win_mes_dst0[-1] == ' ' ) break ;
				}
			}
#else
			if( !Sys->country_flag ){
				win_mes_timer = 4 ;
				for( i = 0 ; i < 2 ; i ++ ){
					if( win_mes_len[0] == win_mes_cnt[0] ){
						win_mes_step ++ ;
						break ;
					} else {
						*win_mes_dst0 ++ = *win_mes_src0 ++ ;
						win_mes_cnt[0] ++ ;
						if( win_mes_dst0[-1] == ' ' ) break ;
					}
				}
			} else {
				win_mes_timer = 2 ;
				if( win_mes_len[0] == win_mes_cnt[0] ) win_mes_step ++ ;
				else {
					*win_mes_dst0 ++ = *win_mes_src0 ++ ;
					win_mes_cnt[0] ++ ;
				}
			}
#endif
		}
		break ;
	case 2 :
		if( flag ){
			if( Clear_demo_cut() ){
				win_mes_step = 4 ;
				break ;
			}
			win_mes_timer -- ;
		}
		if( win_mes_timer <= 0 ){
#ifdef TARGET_DC
			win_mes_timer = 4 ;
			for( i = 0 ; i < 2 ; i ++ ){
				if( win_mes_len[1] == win_mes_cnt[1] ){
					win_mes_step ++ ;
					break ;
				} else {
					*win_mes_dst1 ++ = *win_mes_src1 ++ ;
					win_mes_cnt[1] ++ ;
					if( win_mes_dst1[-1] == ' ' ) break ;
				}
			}
#else
			if( !Sys->country_flag ){
				win_mes_timer = 4 ;
				for( i = 0 ; i < 2 ; i ++ ){
					if( win_mes_len[1] == win_mes_cnt[1] ){
						win_mes_step ++ ;
						break ;
					} else {
						*win_mes_dst1 ++ = *win_mes_src1 ++ ;
						win_mes_cnt[1] ++ ;
						if( win_mes_dst1[-1] == ' ' ) break ;
					}
				}
			} else {
				win_mes_timer = 2 ;
				if( win_mes_len[1] == win_mes_cnt[1] ) win_mes_step ++ ;
				else {
					*win_mes_dst1 ++ = *win_mes_src1 ++ ;
					win_mes_cnt[1] ++ ;
				}
			}
#endif
		}
		break ;
	case 3 :
#if defined( HOST_PORT ) && defined( TARGET_DC )
		if( win_mes_wait > 0 ){
			if( flag && Clear_demo_cut() ) win_mes_step = 4 ;
			break ;
		}
#endif
		mes_end = 1 ;
		break ;
	case 4 :
		for( i = win_mes_cnt[0] ; i < win_mes_len[0] ; i ++ ){
			*win_mes_dst0 ++ = *win_mes_src0 ++ ;
			win_mes_cnt[0] ++ ;
		}
		for( i = win_mes_cnt[1] ; i < win_mes_len[1] ; i ++ ){
			*win_mes_dst1 ++ = *win_mes_src1 ++ ;
			win_mes_cnt[1] ++ ;
		}
		mes_end = 1 ;
		break ;
	}
#ifdef TARGET_DC
	switch( mes_kind ){
	case 0 :
		strcpy( str, win_mes_str0 ) ;
		if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ){
			n = ( w->team_no + 1 ) % w->team_cnt ;
			chr = w->team_pl_type[w->team_order[n]] ;
			if( chr == PL_VEGA || chr == PL_CHANG ) font_col_set( 11 ) ;
			else font_col_set( col * 2 + 6 ) ;
		} else font_col_set( col * 2 + 6 ) ;
		font_print( ( 40 - win_mes_len[0] ) * 5 + 108, 300.0f, 13.0f, str ) ;
		col = pl_sex_tbl[w->team_pl_type[w->team_order[( w->team_no + 1 ) % w->team_cnt]]] ;
		strcpy( str, win_mes_str1 ) ;
		n = ( w->team_no + 1 ) % w->team_cnt ;
		chr = w->team_pl_type[w->team_order[n]] ;
		if( chr == PL_CHANG ) font_col_set( win_col_tbl[w->team_pl_type[w->team_order[w->team_no]]] ) ;
		else font_col_set( col * 2 + 7 ) ;
		font_print( ( 40 - win_mes_len[1] ) * 5 + 154, 380.0f, 13.0f, str ) ;
		break ;
	case 1 :
		strcpy( str, win_mes_str0 ) ;
		font_col_set( col * 2 + 7 ) ;
		if( win_mes_lines == 2 ){
			font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 352.0f, 13.0f, str ) ;
			strcpy( str, win_mes_str1 ) ;
			if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ) font_col_set( 10 ) ;
			font_print( ( 40 - win_mes_len[1] ) * 5 + 122, 386.0f, 13.0f, str ) ;
		} else {
			font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 372.0f, 13.0f, str ) ;
		}
		break ;
	case 2 :
		strcpy( str, win_mes_str0 ) ;
		font_col_set( ( col << 1 ) + 6 ) ;	/* the sex's first colour, as a shift */
		if( win_mes_lines == 2 ){
			font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 354.0f, 13.0f, str ) ;
			strcpy( str, win_mes_str1 ) ;
			if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ) font_col_set( 10 ) ;
			font_print( ( 40 - win_mes_len[1] ) * 5 + 122, 388.0f, 13.0f, str ) ;
		} else {
			font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 372.0f, 13.0f, str ) ;
		}
		break ;
	}
#else
	switch( mes_kind ){
	case 0 :
		strcpy( str, win_mes_str0 ) ;
		if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ){
			n = ( w->team_no + 1 ) % w->team_cnt ;
			chr = w->team_pl_type[w->team_order[n]] ;
			if( chr == PL_VEGA || chr == PL_CHANG ) font_col_set( 11 ) ;
			else font_col_set( col * 2 + 6 ) ;
		} else font_col_set( col * 2 + 6 ) ;
		if( !Sys->country_flag ) font_print( ( 40 - win_mes_len[0] ) * 5 + 108, 300.0f, 13.0f, str ) ;
		else font_print( 108.0f, 300.0f, 13.0f, str ) ;
		col = pl_sex_tbl[w->team_pl_type[w->team_order[( w->team_no + 1 ) % w->team_cnt]]] ;
		strcpy( str, win_mes_str1 ) ;
		n = ( w->team_no + 1 ) % w->team_cnt ;
		chr = w->team_pl_type[w->team_order[n]] ;
		if( chr == PL_CHANG ) font_col_set( win_col_tbl[w->team_pl_type[w->team_order[w->team_no]]] ) ;
		else font_col_set( col * 2 + 7 ) ;
		if( !Sys->country_flag ) font_print( ( 40 - win_mes_len[1] ) * 5 + 154, 380.0f, 13.0f, str ) ;
		else font_print( 154.0f, 380.0f, 13.0f, str ) ;
		break ;
	case 1 :
		strcpy( str, win_mes_str0 ) ;
		font_col_set( col * 2 + 7 ) ;
		if( win_mes_lines == 2 ){
			if( !Sys->country_flag ) font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 352.0f, 13.0f, str ) ;
			else font_print( 122.0f, 352.0f, 13.0f, str ) ;
			strcpy( str, win_mes_str1 ) ;
			if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ) font_col_set( 10 ) ;
			if( !Sys->country_flag ) font_print( ( 40 - win_mes_len[1] ) * 5 + 122, 386.0f, 13.0f, str ) ;
			else font_print( 122.0f, 386.0f, 13.0f, str ) ;
		} else {
			if( !Sys->country_flag ) font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 372.0f, 13.0f, str ) ;
			else font_print( 122.0f, 372.0f, 13.0f, str ) ;
		}
		break ;
	case 2 :
		strcpy( str, win_mes_str0 ) ;
		font_col_set( ( col << 1 ) + 6 ) ;	/* the sex's first colour, as a shift */
		if( win_mes_lines == 2 ){
			if( !Sys->country_flag ) font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 354.0f, 13.0f, str ) ;
			else font_print( 122.0f, 354.0f, 13.0f, str ) ;
			strcpy( str, win_mes_str1 ) ;
			if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ) font_col_set( 10 ) ;
			if( !Sys->country_flag ) font_print( ( 40 - win_mes_len[1] ) * 5 + 122, 388.0f, 13.0f, str ) ;
			else font_print( 122.0f, 388.0f, 13.0f, str ) ;
		} else {
			if( !Sys->country_flag ) font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 372.0f, 13.0f, str ) ;
			else font_print( 122.0f, 372.0f, 13.0f, str ) ;
		}
		break ;
	}
#endif
}

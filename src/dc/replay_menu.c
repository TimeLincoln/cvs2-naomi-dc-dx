/* The home game's replay mode: the replays on the memory card listed, one chosen and loaded to be
   played, or the last match's replay saved. */
#include "dc.h"
#include "scr.h"

extern void GameEntrance( int pl_bit ) ;	/* the home attract's: a side starts a game */
extern void CS_SoftReset( int trans ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern int vms_rd_save( int port, int no ) ;
extern int vms_rd_load( int port, int no ) ;
extern int vms_rd_head_load( int port, int no ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern int vms_check_unit( void ) ;	/* the cards in the ports */
extern void demo_exit_sub( void ) ;

extern Sint8 nt_f ;
extern Uint8 rp_from_end ;

/* each replay file's head on the card, as the list shows it */

/* a list work's own data, over its fields from 0a0 */
typedef struct RP_LOCAL {
	Sint8	kind ;		/* 000: the row's kind: 0 none, 1 a replay, 2 the place to save to */
	Sint8	no ;		/* 001: the file it shows */
	Sint8	old ;		/* 002: and the one it showed before */
} RP_LOCAL ;

#define RP_WK( w )	( ( RP_LOCAL * )&( w )->table_bin )

/* a list's model's own data, kept from type */
typedef struct RP_OBJ {
	Sint8	kind ;		/* 000: its routine, in replay_work_move's table */
	Uint8	row ;		/* 001: the row it is on */
	Sint8	unk_02 ;
	Sint8	part ;		/* 003: its place in its table of models */
} RP_OBJ ;

#define RP_OBJ_WK( w )	( ( RP_OBJ * )&( w )->type )

/* a team's fighter's mark's own data, kept from range_u */
typedef struct RP_MARK {
	Uint8	place ;		/* 000: its place, in mark_pos */
} RP_MARK ;

#define RP_MARK_WK( w )	( ( RP_MARK * )&( w )->range_u )

/* a list work's start: its model, its routine, its place and its row */
typedef struct RP_OBJ_DATA {
	Uint8	model ;
	Sint8	kind ;
	Sint8	pos ;
	Sint8	no ;
} RP_OBJ_DATA ;

void ReplayModeMain( void ) ;
static void cs_replay00_sub( void ) ;
static void cs_replay00( void ) ;
static void cs_replay01( void ) ;
static void cs_replay02( void ) ;
static void cs_replay03( void ) ;
static void cs_replay04( void ) ;
static int gr_load_func( void ) ;
static void rp_head_load( void ) ;
static void gr_vm_data_set( Sint8 save ) ;
static int vm_left_check( void ) ;
static void left_check( void ) ;
static int gr_data_sel( void ) ;
static int gr_decision_sub( Sint8 msg ) ;
static int yn_sub( void ) ;
static void yn_disp( void ) ;
Sint8 replay_save_move( void ) ;
Sint8 replay_copy_move( void ) ;
static int gr_save_func( void ) ;
static void replay_work_move( PLAYER_WORK *w ) ;
static int gr_dead_check( PLAYER_WORK *w ) ;
static void gr_move0000( PLAYER_WORK *w ) ;
static void gr_move0001( PLAYER_WORK *w ) ;
static void gr_move0002( PLAYER_WORK *w ) ;
static void gr_move0003( PLAYER_WORK *w ) ;
static void gr_col_set3( PLAYER_WORK *w ) ;
static void gr_col_set33( PLAYER_WORK *w ) ;
static void gr_col_set33_init( PLAYER_WORK *w ) ;
static void gr_col_set33_init2( PLAYER_WORK *w ) ;
static void num_char_col_chk( PLAYER_WORK *w ) ;
static void gr_move0004( PLAYER_WORK *w ) ;
static void gr_move0005( PLAYER_WORK *w ) ;
static void gr_move0006( PLAYER_WORK *w ) ;
static void gr_move0007( PLAYER_WORK *w ) ;
static void gr_move0008( PLAYER_WORK *w ) ;
static void gr_face_rewrite( PLAYER_WORK *w, Uint8 chr ) ;
static void gr_face_hide( PLAYER_WORK *w, Uint8 n ) ;
static void replay_set00( Sint8 no ) ;
static void replay_set01( Sint8 no ) ;
static void replay_set02( void ) ;
static void gr_mes_disp( void ) ;

static Sint8 rp_msg ;	/* the message shown */
static Sint8 gr_mes_on ;	/* the list is shown */
static Sint8 rp_exit_no ;	/* where the mode goes: 0 to 2 the mode menu, 3 a reset, 4 and 5 its start again */
static Sint8 rp_end ;	/* set as the mode ends */
static Sint8 rp_used ;	/* the replays on the card */
static Sint8 rp_top ;	/* the first file shown */
static Sint8 rp_cur ;	/* the file at the cursor */
static Sint8 gr_data_ix ;	/* the cursor's row, 0 to 2 */
static Sint8 rp_num ;	/* the files in the list */
static Sint8 rp_new ;	/* the list ends with a place to save to */
static Sint8 gr_yn_f ;	/* the yes or no chosen */
static Sint8 rp_head_cnt ;	/* the files' heads read */
static Sint8 rp_err_cnt ;	/* and those the card failed on */
static Sint8 gr_dec_timer ;

/* the messages under the list, two lines each */
static char *rp_mes[25] = {
	"　", "　", "　",
	"セーブするファイルを選んでください。", "　",
	"ロードするファイルを選んでください。", "　",
	"ロードしました", "　",
	"試合の再戦を行います。", "　",
	"現在のゲームプレイをセーブします。", "　",
	"タイトル画面に戻ります。", "　",
	"セーブ中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"ロード中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"ファイルがありません", "　",
	"コピー中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"コピーするファイルを選んでください。", "　",
} ;
static char **msg_tbl[19] = {
	&rp_mes[0], &rp_mes[3], &rp_mes[5], &rp_mes[7], &rp_mes[9], &rp_mes[11], &rp_mes[13],
	&card_mes[4], &rp_mes[15], &card_mes[18], &card_mes[22], &card_mes[24],
	&card_mes[26], &card_mes[28], &rp_mes[17], &rp_mes[19], &card_mes[74],
	&rp_mes[21], &rp_mes[23],
} ;

/* the questions asked */
static char *ask_mes[4] = {
	"セーブしますか？",
	"すでにファイルが存在します。上書きしますか？",
	"ロードしますか？",
	"コピーしますか？",
} ;
static char **ask_tbl[4] = { &ask_mes[0], &ask_mes[1], &ask_mes[2], &ask_mes[0] } ;

/* the places of a team's marks in a row */
static VEC3 mark_pos[4] = {
	{ 0.0f, 0.0f, -90.0f }, { 8.314f, -8.314f, -90.0f }, { 16.628f, 0.0f, -90.0f }, { 12.679f, -3.949f, -90.0f },
} ;

/* the mode's task */
void ReplayModeMain( void )
{
	static void ( *step_tbl[5] )( void ) = { cs_replay00, cs_replay01, cs_replay02, cs_replay03, cs_replay04 } ;

	step_tbl[Sys->r_no_3]() ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	gr_mes_disp() ;
	GameTransSet( scene_disp_c ) ;
}

static void cs_replay00_sub( void )
{
	gr_mes_on = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 3 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	nfInit( 0 ) ;
	scene_file_set( SCENE_REPLAY_MENU ) ;
	scene_file_set( SCENE_COMMON ) ;
	scene_load( SCENE_FADE ) ;
}

static void cs_replay00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 = 2 ;
	Sys->r_no_4 = 0 ;
	nt_f = 0 ;
	cs_replay00_sub() ;
}

static void cs_replay01( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 = 2 ;
	cs_replay00_sub() ;
	cs_replay02() ;
}

static void cs_replay02( void )
{
	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		memory_card_move_init() ;
		nt_f = 0 ;
		gr_dec_timer = 0 ;
		rp_msg = 0 ;
		break ;
	case 1:
		if( memory_card_move( CARD_REPLAY | CARD_LOAD ) ){
			if( mc_w.result < 0 ){
				rp_exit_no = 1 ;
				Sys->r_no_3 = 4 ;
				Sys->cnt_0 = 1 ;
				Sys->r_no_4 = 0 ;
				rp_msg = 0 ;
			}else{
				Sys->r_no_4 ++ ;
			}
		}
		break ;
	case 2:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_4 ++ ;
		cs_replay00_sub() ;
	case 3:
		Sys->r_no_4 ++ ;
		rp_end = 0 ;
		rp_head_cnt = 0 ;
		rp_err_cnt = 0 ;
		gr_mes_on = 0 ;
	case 4:
		rp_head_load() ;
		if( rp_err_cnt >= 10 ){
			rp_exit_no = 1 ;
			Sys->r_no_3 = 4 ;
			Sys->cnt_0 = 40 ;
			Sys->r_no_4 = 0 ;
			rp_msg = 0 ;
		}else if( rp_head_cnt >= 10 ){
			Sys->r_no_4 ++ ;
			gr_dec_timer = 0 ;
			gr_vm_data_set( 0 ) ;
			sel_item00_set() ;
			replay_set00( 0 ) ;
			rp_msg = 0 ;
			Sys->cnt_0 = 10 ;
			screen_fade_set( -1, 10, SCREEN_FADE_IN ) ;
		}
		break ;
	case 5:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_1 = 0 ;
		left_check() ;
		replay_set02() ;
		break ;
	case 6:
		Sys->r_no_4 ++ ;
		gr_mes_on = 1 ;
	case 7:
		rp_msg = 2 ;
		if( vm_left_check() ){
			rp_exit_no = 1 ;
			Sys->r_no_3 = 4 ;
			Sys->cnt_0 = 40 ;
			Sys->r_no_4 = 0 ;
			rp_msg = 0 ;
		}else if( shot_ng_ck() ){
			Sys->r_no_4 = 12 ;
		}else if( gr_data_sel() ){
			Sys->r_no_4 = 8 ;
			Sys->cnt_2 = 0 ;
			replay_set01( 0 ) ;
			gr_dec_timer = 20 ;
		}
		break ;
	case 8:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 4 ;
			Sys->cnt_0 = 40 ;
			Sys->r_no_4 = 0 ;
			rp_msg = 0 ;
			break ;
		}
		switch( gr_decision_sub( 2 ) ){
		case 0:
			break ;
		case 1:
			Sys->r_no_4 = 9 ;
			Sys->cnt_2 = 0 ;
			break ;
		case -1:
			Sys->r_no_4 = 7 ;
			Sys->cnt_1 = 0 ;
			break ;
		}
		break ;
	case 9:
		switch( gr_load_func() ){
		case 0:
			break ;
		case 1:
			Sys->r_no_4 = 11 ;
			rp_msg = 3 ;
			screen_fade_set( 0, 40, SCREEN_WIPE_OUT_A ) ;
			break ;
		case -1:
			Sys->r_no_4 = 10 ;
			break ;
		}
		break ;
	case 10:
		if( vm_left_check() ){
			rp_exit_no = 1 ;
			Sys->r_no_3 = 4 ;
			Sys->cnt_0 = 40 ;
			Sys->r_no_4 = 0 ;
			rp_msg = 0 ;
			break ;
		}
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->r_no_4 = 7 ;
			Sys->cnt_1 = 0 ;
			rp_msg = 0 ;
		}
		break ;
	case 11:
		rp_msg = 3 ;
		if( screen_fade_ck() ) break ;
		Sys->r_no_3 = 4 ;
		Sys->here_disable = 1 ;
		Sys->event_flag = 1 ;
		Sys->continue_on = 0 ;
		GameEntrance( 3 ) ;
		break ;
	case 12:
		if( vm_left_check() ){
			rp_exit_no = 1 ;
			Sys->r_no_3 = 4 ;
			Sys->cnt_0 = 40 ;
			Sys->r_no_4 = 0 ;
			rp_msg = 0 ;
			break ;
		}else{
			rp_exit_no = 5 ;
			Sys->r_no_3 = 4 ;
			Sys->cnt_0 = 40 ;
			Sys->r_no_4 = 0 ;
			rp_msg = 0 ;
		}
		break ;
	}
	if( gr_dec_timer ) gr_dec_timer -- ;
}

static void cs_replay03( void )
{
}

/* the mode's end, after its fade */
static void cs_replay04( void )
{
	if( Sys->cnt_0 == 31 ){
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		gr_mes_on = 0 ;
	}
	if( -- Sys->cnt_0 != 0 ) return ;
	rp_end = 1 ;
	rp_msg = 0 ;
	switch( rp_exit_no ){
	case 4:
	case 5:
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		break ;
	case 3:
		CS_SoftReset( 1 ) ;
		break ;
	case 6:
		break ;
	case 0:
	case 2:
	case 1:
		if( rp_from_end ){
			Sys->r_no_0 = 2 ;
			Sys->r_no_1 = 1 ;
			Sys->r_no_2 = 2 ;
			Sys->r_no_3 = 8 ;
			Sys->r_no_4 = 0 ;
			ToReplayResult() ;
			rp_from_end = 0 ;
			Sys->game_status = PLAY_GAME ;
		}else{
			demo_exit_sub() ;
		}
		break ;
	}
}

/* the replay at the cursor loaded: 1 done, -1 failed, 0 still running */
static int gr_load_func( void )
{
	int rc, ret, unit ;
	Sint16 n ;

	unit = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	ret = 0 ;
	rp_msg = 14 ;
	if( ( rc = vms_rd_load( unit, rp_cur ) ) != -1 ){
		if( rc == 0 ){
			ret = 1 ;
		}else{
			if( vm_left_check() ){
				rp_exit_no = 1 ;
				Sys->r_no_3 = 4 ;
				Sys->cnt_0 = 40 ;
				Sys->r_no_4 = 0 ;
				rp_msg = 0 ;
				return -1 ;
			}
			ret = -1 ;
			if( rc == BU_ERR_NOT_FOUND ){
				rp_msg = 15 ;
			}else{
				rp_msg = 10 ;
				if( CS_Option_Work.auto_save_flag ){
					if( Sys->auto_drive & 1 ) n = mc_w.port + 4 ;
					else n = mc_w.port ;
					if( Sys->auto_drive == card_unit_tbl[n] ){
						CS_Option_Work.auto_save_flag = 0 ;
						rp_msg = 11 ;
					}
				}
			}
		}
	}
	return ret ;
}

/* the next file's head read */
static void rp_head_load( void )
{
	int rc, unit ;

	unit = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	if( ( rc = vms_rd_head_load( unit, rp_head_cnt ) ) == -1 ) return ;
	rp_head_cnt ++ ;
	if( rc == BU_ERR_NOT_FOUND ) rp_err_cnt ++ ;
}

/* the files counted, and with save set a place to save to */
static void gr_vm_data_set( Sint8 save )
{
	Sint16 i ;

	rp_used = 0 ;
	rp_top = 0 ;
	gr_data_ix = 0 ;
	rp_cur = 0 ;
	for( i = 0 ; i < 10 ; i ++ ){
		if( rp_file[i].be_flag == 1 ) rp_used ++ ;
	}
	rp_num = 10 ;
	for( i = 9 ; i >= 0 ; i -- ){
		if( rp_file[i].be_flag == 1 ) break ;
		else rp_num -- ;
	}
	if( save ){
		if( mc_w.result == 2 ) rp_new = 0 ;
		else if( rp_used >= 10 ) rp_new = 0 ;
		else rp_new = 1 ;
		if( rp_new ){
			for( i = 0 ; i < 10 ; i ++ ){
				if( rp_file[i].be_flag == 0 ){
					rp_file[i].be_flag = 2 ;
					break ;
				}
			}
			if( i < rp_used ) rp_new = 0 ;
		}
		rp_num += rp_new ;
	}else{
		rp_new = 0 ;
	}
}

/* 1 if the card chosen is gone */
static int vm_left_check( void )
{
	int n, u ;

	n = mc_w.slot * 4 + mc_w.port ;
	u = vms_check_unit() ;
	if( u & ( 1 << card_unit_tbl[n] ) ) return 0 ;
	return 1 ;
}

/* the cursor on the first replay */
static void left_check( void )
{
	Sint8 i ;

	for( i = 0 ; i < 10 ; i ++ ){
		if( rp_file[i].be_flag ) break ;
	}
	gr_data_ix = i % 3 ;
	rp_cur = i ;
	rp_top = rp_cur - gr_data_ix ;
}

/* the cursor moved over the replays: 1 once one is chosen */
static int gr_data_sel( void )
{
	Uint16 sw ;
	Sint8 i, k, top, cur, pos ;

	if( !Sys->cnt_1 ){
		sw = op_swdata() ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			Sys->cnt_1 = 8 ;
			cur = rp_cur ;
			top = rp_top ;
			pos = gr_data_ix ;
			if( sw & KEY_UP ){
				for( i = 0 ; i < rp_num ; i ++ ){
					gr_data_ix -- ;
					rp_cur -- ;
					if( rp_num > 3 ){
						rp_cur = ( rp_cur + rp_num ) % rp_num ;
					}else if( rp_cur < 0 ){
						for( k = 0 ; k < 3 ; k ++ ){
							if( rp_file[k].be_flag ) break ;
						}
						rp_cur = k ;
						gr_data_ix = k ;
					}
					if( rp_file[rp_cur].be_flag ) break ;
				}
			}
			if( gr_data_ix < 0 ){
				gr_data_ix = 0 ;
				rp_top = ( rp_cur + rp_num ) % rp_num ;
			}
			if( !( sw & KEY_DOWN ) ) goto down_end ;
			do {
				gr_data_ix ++ ;
				rp_cur ++ ;
				k = rp_num ;
				if( rp_num > 3 ){
					rp_cur = ( rp_cur + k ) % k ;
				}else if( rp_cur >= k ){
					rp_cur = -- k ;
					gr_data_ix = k ;
				}
			} while( !rp_file[rp_cur].be_flag ) ;
		down_end :
			if( gr_data_ix >= 3 ){
				gr_data_ix = 2 ;
				rp_top = ( rp_cur + rp_num - 2 ) % rp_num ;
			}
			if( cur != rp_cur ){
				cs_snd_cur( 0 ) ;
			}else{
				rp_cur = cur ;
				rp_top = top ;
				gr_data_ix = pos ;
			}
		}else if( shot_ok_ck() ){
			return 1 ;
		}
	}else{
		Sys->cnt_1 -- ;
	}
	return 0 ;
}

/* a question with its yes and no: 1 yes, -1 no, 0 not yet */
static int gr_decision_sub( Sint8 msg )
{
	char **mes ;
	int ret ;
	char buf[80] ;

	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		gr_yn_f = 1 ;
		Sys->cnt_1 = 0 ;
		rp_msg = 0 ;
	case 1:
		ret = yn_sub() ;
		break ;
	}
	yn_disp() ;
	mes = ask_tbl[msg] ;
	strcpy( buf, *mes ) ;
	gfDisp_yu( 320 - ( int )strlen( buf ) / 2 * 10, 366.0f, FONT_WHITE, buf ) ;
	return ret ;
}

/* yes or no chosen: 1 yes, -1 no or cancelled, 0 not yet */
static int yn_sub( void )
{
	int ret ;
	Uint16 sw ;

	ret = 0 ;
	if( !Sys->cnt_1 ){
		sw = op_swdata() ;
		if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			cs_snd_cur2( 0 ) ;
			Sys->cnt_1 = 8 ;
			if( sw & KEY_LEFT ) gr_yn_f -- ;
			if( sw & KEY_RIGHT ) gr_yn_f ++ ;
			gr_yn_f &= 1 ;
		}else if( shot_ok_ck() ){
			if( !gr_yn_f ) ret = 1 ;
			else ret = -1 ;
		}else if( shot_ng_ck() ){
			ret = -1 ;
		}
	}else{
		Sys->cnt_1 -- ;
	}
	return ret ;
}

static void yn_disp( void )
{
	yes_no_disp_yu( gr_yn_f, 394 ) ;
}

/* the last match's replay saved to the card chosen: where it went once done, 0 until then */
Sint8 replay_save_move( void )
{
	Sint8 ret ;
	int no ;

	ret = 0 ;
	switch( Sys->r_no_5 ){
	case 0:
		Sys->r_no_5 ++ ;
		gr_dec_timer = 0 ;
		gr_mes_on = 0 ;
		rp_msg = 0 ;
		memory_card_move_init() ;
	case 1:
		if( memory_card_move( CARD_REPLAY | CARD_SAVE ) ){
			if( mc_w.result < 0 ){
				Sys->r_no_5 = 14 ;
				Sys->cnt_0 = 1 ;
				rp_exit_no = 2 ;
			}else{
				Sys->r_no_5 ++ ;
			}
		}
		break ;
	case 2:
		if( LoadBusyCheck() ) return 0 ;
		cs_replay00_sub() ;
		Sys->r_no_5 ++ ;
		rp_end = 0 ;
		gr_mes_on = 0 ;
		rp_head_cnt = 0 ;
		rp_err_cnt = 0 ;
	case 3:
		rp_head_load() ;
		if( rp_head_cnt >= 10 ){
			Sys->r_no_5 ++ ;
			gr_vm_data_set( 1 ) ;
			sel_item00_set() ;
			replay_set00( 1 ) ;
			rp_msg = 0 ;
			Sys->cnt_0 = 30 ;
			screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		}
		break ;
	case 4:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_5 ++ ;
		Sys->cnt_1 = 0 ;
		left_check() ;
		replay_set02() ;
	case 5:
		Sys->r_no_5 ++ ;
		gr_mes_on = 1 ;
	case 6:
		rp_msg = 1 ;
		if( vm_left_check() ){
			Sys->r_no_5 = 13 ;
			rp_exit_no = -1 ;
			rp_msg = 0 ;
			break ;
		}
		if( shot_ng_ck() ){
			Sys->r_no_5 = 12 ;
			break ;
		}
		if( gr_data_sel() ){
			Sys->r_no_5 = 7 ;
			Sys->cnt_2 = 0 ;
			if( rp_file[rp_cur].be_flag != 2 ) replay_set01( 1 ) ;
			gr_dec_timer = 20 ;
		}
		break ;
	case 7:
		if( vm_left_check() ){
			Sys->r_no_5 = 13 ;
			rp_exit_no = -1 ;
			rp_msg = 0 ;
			break ;
		}
		if( ( mc_w.mode & CARD_STEP ) == CARD_SAVE2 ) no = gr_decision_sub( 3 ) ;
		else no = gr_decision_sub( 0 ) ;
		switch( no ){
		case 0:
			break ;
		case 1:
			if( mc_w.result != 2 ){
				if( rp_file[rp_cur].be_flag == 2 ){
					Sys->r_no_5 = 9 ;
					break ;
				}
			}
			Sys->r_no_5 = 8 ;
			Sys->cnt_2 = 0 ;
			break ;
		case -1:
			Sys->r_no_5 = 6 ;
			Sys->cnt_1 = 0 ;
			break ;
		}
		break ;
	case 8:
		if( vm_left_check() ){
			Sys->r_no_5 = 13 ;
			rp_exit_no = -1 ;
			rp_msg = 0 ;
			break ;
		}
		switch( gr_decision_sub( 1 ) ){
		case 0:
			break ;
		case 1:
			Sys->r_no_5 = 9 ;
			break ;
		case -1:
			Sys->r_no_5 = 6 ;
			Sys->cnt_1 = 0 ;
			break ;
		}
		break ;
	case 9:
		switch( gr_save_func() ){
		case 0:
			break ;
		case 1:
			Sys->r_no_5 = 11 ;
			rp_msg = 9 ;
			break ;
		case -1:
			Sys->r_no_5 = 10 ;
			break ;
		}
		break ;
	case 10:
		if( vm_left_check() ){
			Sys->r_no_5 = 13 ;
			rp_exit_no = -1 ;
			break ;
		}
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->r_no_5 = 6 ;
			Sys->cnt_1 = 0 ;
			rp_msg = 0 ;
		}
		break ;
	case 11:
		Sys->r_no_5 = 13 ;
		rp_exit_no = 1 ;
		break ;
	case 12:
		if( vm_left_check() ){
			Sys->r_no_5 = 13 ;
			rp_exit_no = -1 ;
			rp_msg = 0 ;
			break ;
		}
		Sys->r_no_5 = 13 ;
		rp_exit_no = -1 ;
		rp_msg = 0 ;
		break ;
	case 13:
		Sys->r_no_5 = 14 ;
		Sys->cnt_0 = 31 ;
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		break ;
	case 14:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 < 0 ){
			Sys->r_no_5 = 0 ;
			Sys->cnt_0 = 0 ;
			Sys->cnt_1 = 0 ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_3 = 0 ;
			Sys->cnt_4 = 0 ;
			Sys->cnt_5 = 0 ;
			Sys->cnt_6 = 0 ;
			ret = rp_exit_no ;
			rp_end = 0 ;
			gr_mes_on = 0 ;
			rp_msg = 0 ;
		}
		break ;
	}
	if( gr_dec_timer ) gr_dec_timer -- ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	gr_mes_disp() ;
	GameTransSet( scene_disp_c ) ;
	return ret ;
}

/* the replay's save as a task of its own: the card chosen first */
Sint8 replay_copy_move( void )
{
	Sint8 ret ;

	ret = 0 ;
	switch( Sys->r_no_5 ){
	case 0:
		Sys->r_no_5 ++ ;
		gr_dec_timer = 0 ;
		memory_card_move_init() ;
	case 1:
		if( memory_card_move( CARD_REPLAY | CARD_SAVE2 ) ){
			if( mc_w.result < 0 ){
				Sys->r_no_5 = 14 ;
				rp_exit_no = 2 ;
			}else{
				Sys->r_no_5 ++ ;
			}
		}
		Work_move( 5 ) ;
		Work_move( 3 ) ;
		GameTransSet( scene_disp_c ) ;
		break ;
	default:
		ret = replay_save_move() ;
		break ;
	}
	return ret ;
}

/* the replay saved to the place at the cursor: 1 done, -1 failed, 0 still running */
static int gr_save_func( void )
{
	int rc, ret, unit ;
	Sint8 n ;

	unit = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	rp_msg = 8 ;
	ret = 0 ;
	if( ( rc = vms_rd_save( unit, rp_cur ) ) != -1 ){
		if( rc == 0 ){
			ret = 1 ;
			rp_file[rp_cur] = ReplayWork.info ;
		}else{
			ret = -1 ;
			rp_msg = 12 ;
			if( CS_Option_Work.auto_save_flag ){
				if( Sys->auto_drive & 1 ) n = mc_w.port + 4 ;
				else n = mc_w.port ;
				if( Sys->auto_drive == card_unit_tbl[n] ){
					CS_Option_Work.auto_save_flag = 0 ;
					rp_msg = 13 ;
				}
			}
		}
	}
	return ret ;
}

/* the list's works */
static void replay_work_move( PLAYER_WORK *w )
{
	static void ( *obj_tbl[9] )( PLAYER_WORK *w ) = {
		gr_move0000, gr_move0001, gr_move0002, gr_move0003, gr_move0004, gr_move0005, gr_move0006, gr_move0007, gr_move0008,
	} ;

	obj_tbl[RP_OBJ_WK( w )->kind]( w ) ;
}

/* 1 once the mode has ended: the work is hidden and freed */
static int gr_dead_check( PLAYER_WORK *w )
{
	if( rp_end ){
		w->routine_0 = 99 ;
		w->in_screen = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the list's frame */
static void gr_move0000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		break ;
	case 1:
		if( gr_dead_check( w ) ) break ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor, lit while a replay is chosen */
static void gr_move0001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_FADE ;
		w->in_screen = 1 ;
		w->pos.x = 0.38f ;
	case 1:
		if( gr_dead_check( w ) ) break ;
		w->pos.y = -( gr_data_ix * 21 ) ;
		if( gr_dec_timer ){
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		}else{
			w->col.r = 1.0f ;
			w->col.g = 0.784f ;
			w->col.b = 0.0f ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row of the list: the file it shows, and its kind */
static void gr_move0002( PLAYER_WORK *w )
{
	static Sint8 kind_tbl[4] = { 0, 1, 2, 0 } ;
	RP_LOCAL *d ;

	d = RP_WK( w ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		break ;
	case 1:
		if( gr_dead_check( w ) ) break ;
		d->old = d->no ;
		if( rp_num > 3 ) d->no = ( rp_top + RP_OBJ_WK( w )->row ) % rp_num ;
		else d->no = rp_top + RP_OBJ_WK( w )->row ;
		d->kind = kind_tbl[rp_file[d->no].be_flag] ;
		break ;
	case 99:
		break ;
	}
}

/* a part of a row: its number, the date's digits, the match's kind, the teams' marks and grooves */
static void gr_move0003( PLAYER_WORK *w )
{
	Uint8 n8 ;
	Uint16 n16 ;
	PLAYER_WORK *pw ;
	RP_LOCAL *d ;

	pw = w->master_add ;
	d = RP_WK( pw ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		switch( RP_OBJ_WK( w )->part ){
		case 0:
		case 1:
			w->draw_type |= OBJ_SCALE ;
			w->scale.x = 1.5f ;
			w->scale.y = 1.5f ;
			w->scale.z = 1.0f ;
			break ;
		case 19:
			w->draw_type |= OBJ_TRNSL | OBJ_FADE ;
			gr_col_set33_init( w ) ;
			break ;
		}
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		break ;
	case 1:
		if( gr_dead_check( w ) ) break ;
		if( RP_OBJ_WK( w )->part == 24 || RP_OBJ_WK( w )->part == 25 ) gr_col_set33( w ) ;
		else gr_col_set3( w ) ;
		switch( d->kind ){
		case 0:
			w->in_screen = 0 ;
			break ;
		case 1:
			w->in_screen = 1 ;
			switch( RP_OBJ_WK( w )->part ){
			case 0:
				n8 = ( d->no + 1 ) / 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 1:
				n8 = ( d->no + 1 ) % 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 2:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				break ;
			case 3:
				w->in_screen = 0 ;
				break ;
			case 4:
				n16 = rp_file[d->no].year ;
				n16 = n16 / 1000 ;
				w->obj_no = w->rate_x + n16 ;
				w->obj = scene_head->obj[n16 + w->rate_x] ;
				num_char_col_chk( w ) ;
				break ;
			case 5:
				n16 = rp_file[d->no].year ;
				n16 = ( n16 = n16 / 100 ) % 10 ;	/* the hundreds */
				w->obj_no = w->rate_x + n16 ;
				w->obj = scene_head->obj[n16 + w->rate_x] ;
				num_char_col_chk( w ) ;
				break ;
			case 6:
				n16 = rp_file[d->no].year ;
				n16 = ( n16 = n16 / 10 ) % 10 ;	/* the tens */
				w->obj_no = w->rate_x + n16 ;
				w->obj = scene_head->obj[n16 + w->rate_x] ;
				num_char_col_chk( w ) ;
				break ;
			case 7:
				n16 = rp_file[d->no].year ;
				n16 = n16 % 10 ;
				w->obj_no = w->rate_x + n16 ;
				w->obj = scene_head->obj[n16 + w->rate_x] ;
				num_char_col_chk( w ) ;
				break ;
			case 8:
				n8 = rp_file[d->no].month ;
				n8 = n8 / 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 9:
				n8 = rp_file[d->no].month ;
				n8 = n8 % 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 10:
				n8 = rp_file[d->no].day ;
				n8 = n8 / 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 11:
				n8 = rp_file[d->no].day ;
				n8 = n8 % 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 12:
				n8 = rp_file[d->no].hour ;
				n8 = n8 / 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 13:
				n8 = rp_file[d->no].hour ;
				n8 = n8 % 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 14:
				n8 = rp_file[d->no].minute ;
				n8 = n8 / 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 15:
				n8 = rp_file[d->no].minute ;
				n8 = n8 % 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				num_char_col_chk( w ) ;
				break ;
			case 16:
			case 20:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				num_char_col_chk( w ) ;
				break ;
			case 17:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				break ;
			case 18:
				n8 = 2 - ( rp_file[d->no].battle_type & 15 ) ;
				w->obj_no = n8 + 4 ;
				w->obj = scene_head->obj[n8 + 4] ;
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				num_char_col_chk( w ) ;
				break ;
			case 19:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				n8 = 2 - ( rp_file[d->no].battle_type & 15 ) ;
				w->obj_no = n8 + 59 ;
				w->obj = scene_head->obj[n8 + 59] ;
				break ;
			case 21:
			case 22:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				if( ( rp_file[d->no].battle_type & 15 ) == 1 ){
					w->pos.x = ( RP_OBJ_WK( w )->part - 21 ) * 38.01f ;
					w->obj_no = 12 ;
					w->obj = scene_head->obj[12] ;
				}else{
					w->pos.x = ( RP_OBJ_WK( w )->part - 21 ) * 38 ;
					w->obj_no = 11 ;
					w->obj = scene_head->obj[11] ;
				}
				break ;
			case 23:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				switch( rp_file[d->no].battle_type & 0x30 ){	/* over them, the port's tag and assists (o_sub1.c) */
				case 0x00:
					w->obj_no = 69 ;
					w->obj = scene_head->obj[69] ;
					break ;
				case 0x10:
					w->obj_no = 68 ;
					w->obj = scene_head->obj[68] ;
					break ;
				case 0x20:
					w->obj_no = 67 ;
					w->obj = scene_head->obj[67] ;
					break ;
				}
				break ;
			case 24:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				if( rp_file[d->no].winner < 0 ){
					w->in_screen = 0 ;
					break ;
				}
				w->draw_type |= OBJ_TRNSL ;
				if( ( rp_file[d->no].battle_type & 15 ) == 1 ){
					if( !rp_file[d->no].winner ){
						w->pos.z = -89.995f ;
						if( RP_OBJ_WK( w )->row != gr_data_ix ){
							w->in_screen = 0 ;
						}else{
							w->obj_no = 14 ;
							w->obj = scene_head->obj[14] ;
						}
					}else{
						w->pos.z = -89.99f ;
						w->obj_no = 71 ;
						w->obj = scene_head->obj[71] ;
						if( RP_OBJ_WK( w )->row == gr_data_ix ){
							if( gr_dec_timer ) w->col.a = 0.0f ;
							else w->col.a = 1.0f ;
						}
					}
				}else{
					if( !rp_file[d->no].winner ){
						w->pos.z = -89.995f ;
						if( RP_OBJ_WK( w )->row != gr_data_ix ){
							w->in_screen = 0 ;
						}else{
							w->obj_no = 13 ;
							w->obj = scene_head->obj[13] ;
						}
					}else{
						w->pos.z = -89.99f ;
						w->obj_no = 70 ;
						w->obj = scene_head->obj[70] ;
						if( gr_dec_timer && RP_OBJ_WK( w )->row == gr_data_ix ) w->col.a = 0.0f ;
						else w->col.a = 1.0f ;
					}
				}
				break ;
			case 25:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				if( rp_file[d->no].winner < 0 ){
					w->in_screen = 0 ;
					break ;
				}
				w->draw_type |= OBJ_TRNSL ;
				if( ( rp_file[d->no].battle_type & 15 ) == 1 ){
					w->pos.x = 38.01f ;
					if( rp_file[d->no].winner ){
						w->pos.z = -89.995f ;
						if( RP_OBJ_WK( w )->row != gr_data_ix ){
							w->in_screen = 0 ;
						}else{
							w->obj_no = 14 ;
							w->obj = scene_head->obj[14] ;
						}
					}else{
						w->pos.z = -89.99f ;
						w->obj_no = 71 ;
						w->obj = scene_head->obj[71] ;
						if( gr_dec_timer && RP_OBJ_WK( w )->row == gr_data_ix ) w->col.a = 0.0f ;
						else w->col.a = 1.0f ;
					}
				}else{
					w->pos.x = 38.0f ;
					if( rp_file[d->no].winner ){
						w->pos.z = -89.995f ;
						if( RP_OBJ_WK( w )->row != gr_data_ix ){
							w->in_screen = 0 ;
						}else{
							w->obj_no = 13 ;
							w->obj = scene_head->obj[13] ;
						}
					}else{
						w->pos.z = -89.99f ;
						if( RP_OBJ_WK( w )->part == 25 ){
							w->obj_no = 70 ;
							w->obj = scene_head->obj[70] ;
						}
						if( gr_dec_timer && RP_OBJ_WK( w )->row == gr_data_ix ) w->col.a = 0.0f ;
						else w->col.a = 1.0f ;
					}
				}
				break ;
			case 26:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				if( rp_file[d->no].winner < 0 ){
					w->in_screen = 0 ;
					break ;
				}
				if( ( rp_file[d->no].battle_type & 15 ) == 1 ){
					if( !rp_file[d->no].winner ){
						if( RP_OBJ_WK( w )->row == gr_data_ix ){
							w->in_screen = 0 ;
						}else{
							w->draw_type &= ~OBJ_TRNSL ;
						}
					}else{
						w->draw_type |= OBJ_TRNSL ;
						if( RP_OBJ_WK( w )->row == gr_data_ix ){
							if( gr_dec_timer ) w->col.a = 0.0f ;
							else w->col.a = 1.0f ;
						}
					}
				}else{
					if( !rp_file[d->no].winner ){
						if( RP_OBJ_WK( w )->row == gr_data_ix ){
							w->in_screen = 0 ;
						}else{
							w->draw_type &= ~OBJ_TRNSL ;
						}
					}else{
						w->draw_type |= OBJ_TRNSL ;
						if( gr_dec_timer && RP_OBJ_WK( w )->row == gr_data_ix ) w->col.a = 0.0f ;
						else w->col.a = 1.0f ;
					}
				}
				break ;
			case 27:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				if( rp_file[d->no].winner < 0 ){
					w->in_screen = 0 ;
					break ;
				}
				if( ( rp_file[d->no].battle_type & 15 ) == 1 ){
					w->pos.x = 38.01f ;
					if( rp_file[d->no].winner ){
						if( RP_OBJ_WK( w )->row == gr_data_ix ){
							w->in_screen = 0 ;
						}else{
							w->draw_type &= ~OBJ_TRNSL ;
						}
					}else{
						w->draw_type |= OBJ_TRNSL ;
						if( gr_dec_timer && RP_OBJ_WK( w )->row == gr_data_ix ) w->col.a = 0.0f ;
						else w->col.a = 1.0f ;
					}
				}else{
					w->pos.x = 38.0f ;
					if( rp_file[d->no].winner ){
						if( RP_OBJ_WK( w )->row == gr_data_ix ){
							w->in_screen = 0 ;
						}else{
							w->draw_type &= ~OBJ_TRNSL ;
						}
					}else{
						w->draw_type |= OBJ_TRNSL ;
						if( gr_dec_timer && RP_OBJ_WK( w )->row == gr_data_ix ) w->col.a = 0.0f ;
						else w->col.a = 1.0f ;
					}
				}
				break ;
			case 28:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				n8 = rp_file[d->no].groove & 15 ;
				if( n8 > 6 ) n8 = 6 ;
				w->obj_no = n8 + 73 ;
				w->obj = scene_head->obj[n8 + 73] ;
				break ;
			case 29:
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				n8 = ( rp_file[d->no].groove & 0xf0 ) / 16 ;
				if( n8 > 6 ) n8 = 6 ;
				if( ( rp_file[d->no].battle_type & 15 ) == 1 ) w->pos.x = 38.01f ;
				else w->pos.x = 38.0f ;
				w->obj_no = n8 + 73 ;
				w->obj = scene_head->obj[n8 + 73] ;
				break ;
			}
			break ;
		case 2:
			switch( RP_OBJ_WK( w )->part ){
			case 0:
				w->in_screen = 1 ;
				n8 = ( d->no + 1 ) / 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				break ;
			case 1:
				w->in_screen = 1 ;
				n8 = ( d->no + 1 ) % 10 ;
				w->obj_no = n8 + w->rate_x ;
				w->obj = scene_head->obj[w->rate_x + n8] ;
				break ;
			case 3:
			case 20:
				w->in_screen = 1 ;
				w->pos.y = -( RP_OBJ_WK( w )->row * 21.0f ) ;
				break ;
			default:
				w->in_screen = 0 ;
				break ;
			}
			break ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a part's colour: lit where the row at the cursor holds a replay */
static void gr_col_set3( PLAYER_WORK *w )
{
	Sint8 n ;

	n = ( RP_OBJ_WK( w )->row + rp_top ) % rp_num ;
	if( rp_file[n].be_flag ){
		if( RP_OBJ_WK( w )->row == gr_data_ix ){
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		}else{
			w->col.r = 0.6f ;
			w->col.g = 0.6f ;
			w->col.b = 0.6f ;
		}
	}else{
		w->col.r = 0.6f ;
		w->col.g = 0.6f ;
		w->col.b = 0.6f ;
	}
}

/* the marks at the cursor's row, blinking */
static void gr_col_set33( PLAYER_WORK *w )
{
	Sint8 n ;

	n = ( RP_OBJ_WK( w )->row + rp_top ) % rp_num ;
	if( rp_file[n].be_flag ){
		if( RP_OBJ_WK( w )->row == gr_data_ix ){
			if( w->timer1 ) gr_col_set33_init( w ) ;
			w->timer0 ++ ;
			if( w->timer0 > 30 ){
				w->timer0 = 0 ;
			}else{
				w->col.a = nlSin( ( int )( w->timer0 * 393216.0f / 360.0f + 0.5f ) & 0xffff ) ;
			}
		}else{
			gr_col_set33_init2( w ) ;
		}
	}else{
		gr_col_set33_init2( w ) ;
	}
}

static void gr_col_set33_init( PLAYER_WORK *w )
{
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->col.a = 1.0f ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

static void gr_col_set33_init2( PLAYER_WORK *w )
{
	w->timer0 = 0 ;
	w->timer1 = 1 ;
	w->col.a = 1.0f ;
	w->col.r = 0.6f ;
	w->col.g = 0.6f ;
	w->col.b = 0.6f ;
}

/* the cursor's row in half light while a replay is chosen */
static void num_char_col_chk( PLAYER_WORK *w )
{
	if( gr_dec_timer && RP_OBJ_WK( w )->row == gr_data_ix ){
		w->col.r = 0.5f ;
		w->col.g = 0.5f ;
		w->col.b = 0.5f ;
	}
}

static void gr_move0004( PLAYER_WORK *w )
{
}

/* the arrows at the list's top and bottom, shown while there are more files than rows */
static void gr_move0005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->spd = w->pos ;
	case 1:
		if( gr_dead_check( w ) ) break ;
		switch( RP_OBJ_WK( w )->row ){
		case 0:
		case 2:
			break ;
		case 1:
			if( rp_num > 3 && gr_data_ix == 0 ) w->routine_3 = 0 ;
			else w->routine_3 = 1 ;
			arrow_flash_move( w, 0 ) ;
			break ;
		case 3:
			if( rp_num > 3 && gr_data_ix == 2 ) w->routine_3 = 0 ;
			else w->routine_3 = 1 ;
			arrow_flash_move( w, 1 ) ;
			break ;
		}
		if( rp_num > 3 ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a mark of a team's fighter in a row */
static void gr_move0006( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	RP_LOCAL *d ;
	Uint8 chr ;
	Uint8 n ;
	int side ;

	pw = w->master_add ;
	d = RP_WK( pw ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos = mark_pos[RP_MARK_WK( w )->place] ;
		break ;
	case 1:
		if( gr_dead_check( w ) ) break ;
		gr_col_set3( w ) ;
		switch( d->kind ){
		case 0:
		case 2:
			w->in_screen = 0 ;
			break ;
		case 1:
			n = rp_file[d->no].pl_num[0] ;	/* read, and not used */
			side = w->pl_no ;
			chr = rp_file[d->no].pl_type[side][w->utimer] ;
			w->pos = mark_pos[RP_MARK_WK( w )->place] ;
#ifdef HOST_PORT
			switch( rp_file[d->no].pl_num[w->pl_no] == 2 ? 0 : rp_file[d->no].battle_type & 15 ){	/* a 2 on 2's two faces as a ratio team's */
#else
			switch( rp_file[d->no].battle_type & 15 ){
#endif
			case 0:
				switch( rp_file[d->no].pl_num[w->pl_no] ){
				case 1:
					switch( w->utimer ){
					case 0:
						gr_face_hide( w, 0 ) ;
						break ;
					case 1:
						chr = rp_file[d->no].pl_type[w->pl_no][0] ;
						gr_face_rewrite( w, chr ) ;
						break ;
					case 2:
						gr_face_hide( w, 1 ) ;
						break ;
					}
					break ;
				case 2:
					switch( w->utimer ){
					case 0:
						gr_face_hide( w, 0 ) ;
						break ;
					case 1:
						chr = rp_file[d->no].pl_type[w->pl_no][0] ;
						gr_face_rewrite( w, chr ) ;
						break ;
					case 2:
						chr = rp_file[d->no].pl_type[w->pl_no][1] ;
						gr_face_rewrite( w, chr ) ;
						break ;
					}
					break ;
				case 3:
					gr_face_rewrite( w, chr ) ;
					break ;
				}
				break ;
			case 1:
				if( w->utimer != 1 ){
					w->in_screen = 0 ;
				}else{
					w->pos = mark_pos[3] ;
					chr = rp_file[d->no].pl_type[w->pl_no][0] ;
					gr_face_rewrite( w, chr ) ;
				}
				break ;
			case 2:
				gr_face_rewrite( w, chr ) ;
				break ;
			}
			break ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void gr_move0007( PLAYER_WORK *w )
{
}

/* the chosen row's bar, gone once its time is up */
static void gr_move0008( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( gr_dead_check( w ) ) break ;
		if( gr_dec_timer ) break ;
		w->routine_0 = 99 ;
		w->in_screen = 0 ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a fighter's face, a part of the faces' texture */
static void gr_face_rewrite( PLAYER_WORK *w, Uint8 chr )
{
	Sint8 hi, lo ;

	w->in_screen = 1 ;
	w->rate_x = RP_OBJ_WK( w )->row * 6 + w->pl_no * 3 + 40 ;
	hi = chr >> 4 ;
	lo = chr % 16 ;
	w->draw_type |= OBJ_UV_SCROLL ;
	w->scroll_u = lo % 4 * 64.0f / 256.0f ;
	w->scroll_v = lo / 4 * 64.0f / 256.0f ;
	w->obj_no = hi + w->rate_x ;
	w->obj = scene_head->obj[hi + w->rate_x] ;
	w->pl_type = chr ;
}

/* the mark of a place no fighter took */
static void gr_face_hide( PLAYER_WORK *w, Uint8 n )
{
	static Float pos_x[4] = { 0.0f, 16.628f, 38.0f, 54.628f } ;	/* each side's two */

	w->in_screen = 1 ;
	w->obj_no = 58 ;
	w->obj = scene_head->obj[58] ;
	w->draw_type &= ~OBJ_UV_SCROLL ;
	w->pos.x = pos_x[w->pl_no * 2 + n] ;
	w->pos.y = -( RP_OBJ_WK( w )->row * 21 ) ;
}

/* the places of the list's parts */
static VEC3 obj_pos[70] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, -4.0f, -14.0f }, { 0.0f, -21.0f, 0.0f }, { 0.0f, -42.0f, 0.0f },
	{ 11.5f, -5.0f, -92.0f }, { 17.5f, -5.0f, -92.0f },
	{ 4.0f, 0.0f, -92.0f }, { 8.0f, 0.0f, -92.02f }, { 12.0f, 0.0f, -92.03f }, { 18.0f, 0.0f, -92.0f },
	{ 22.0f, 0.0f, -92.01f }, { 28.0f, 0.0f, -92.0f }, { 32.0f, 0.0f, -92.01f }, { 38.0f, 0.0f, -92.0f },
	{ 42.0f, 0.0f, -92.01f }, { 48.0f, 0.0f, -92.0f }, { 52.0f, 0.0f, -92.01f },
	{ 11.5f, -26.1f, -92.0f }, { 17.5f, -26.1f, -92.0f },
	{ -0.8f, -21.0f, -92.0f }, { 4.0f, -21.0f, -92.01f }, { 8.0f, -21.0f, -92.02f }, { 12.0f, -21.0f, -92.03f },
	{ 18.0f, -21.0f, -92.0f }, { 22.0f, -21.0f, -92.01f }, { 28.0f, -21.0f, -92.0f }, { 32.0f, -21.0f, -92.01f },
	{ 38.0f, -21.0f, -92.0f }, { 42.0f, -21.0f, -92.01f }, { 48.0f, -21.0f, -92.0f }, { 52.0f, -21.0f, -92.01f },
	{ 11.5f, -47.1f, -92.0f }, { 17.5f, -47.1f, -92.0f },
	{ -0.8f, -42.0f, -92.0f }, { 4.0f, -42.0f, -92.01f }, { 8.0f, -42.0f, -92.02f }, { 12.0f, -42.0f, -92.03f },
	{ 18.0f, -42.0f, -92.0f }, { 22.0f, -42.0f, -92.01f }, { 28.0f, -42.0f, -92.0f }, { 32.0f, -42.0f, -92.01f },
	{ 38.0f, -42.0f, -92.0f }, { 42.0f, -42.0f, -92.01f }, { 48.0f, -42.0f, -92.0f }, { 52.0f, -42.0f, -92.01f },
	{ -0.9f, 0.0f, -11.01f }, { -0.45f, 0.0f, -11.0f }, { 4.376f, 4.376f, 0.0f }, { 4.376f, 4.376f, 0.0f },
	{ 0.0f, 0.0f, -112.5f }, { 0.0f, 0.0f, -94.0f }, { 0.0f, 0.0f, -10.99f }, { 0.0f, 0.0f, -11.01f },
	{ 0.0f, 0.0f, -111.99f }, { 0.0f, 0.0f, -112.0f }, { 0.0f, 0.0f, -98.0f }, { 0.0f, 0.0f, -89.0f },
	{ 0.0f, 0.0f, -92.0f }, { 0.0f, 0.0f, -92.01f }, { 0.0f, 0.0f, -92.5f }, { 0.0f, 0.0f, -90.01f },
	{ 38.0f, 0.0f, -90.01f }, { 0.0f, 0.0f, -91.9f }, { 0.0f, 0.0f, -89.99f }, { 38.0f, 0.0f, -89.99f },
	{ 0.0f, 0.0f, -89.985f }, { 38.0f, 0.0f, -89.985f }, { 0.0f, 0.0f, -90.025f }, { 38.01f, 0.0f, -90.025f },
	{ -0.8f, 0.0f, -92.0f },
} ;

/* the list's works: its frame, then each row's parts and its teams' marks */
static void replay_set00( Sint8 no )
{
	static RP_OBJ_DATA head_tbl[10] = {
		{ 0, 0, 49, 0 }, { 1, 0, 1, 0 }, { 2, 0, 50, 0 }, { 62, 0, 54, 0 }, { 63, 0, 53, 0 },
		{ 64, 0, 53, 0 }, { 16, 5, 55, 0 }, { 16, 5, 55, 1 }, { 17, 5, 55, 2 }, { 17, 5, 55, 3 },
	} ;
	static RP_OBJ_DATA row_tbl[3][30] = {
		{
			{ 20, 3, 4, 0 }, { 20, 3, 5, 0 }, { 9, 3, 56, 0 }, { 10, 3, 57, 0 }, { 20, 3, 69, 0 },
			{ 20, 3, 6, 0 }, { 20, 3, 7, 0 }, { 20, 3, 8, 0 }, { 20, 3, 9, 0 }, { 20, 3, 10, 0 },
			{ 20, 3, 11, 0 }, { 20, 3, 12, 0 }, { 20, 3, 13, 0 }, { 20, 3, 14, 0 }, { 20, 3, 15, 0 },
			{ 20, 3, 16, 0 }, { 7, 3, 58, 0 }, { 8, 3, 57, 0 }, { 4, 3, 57, 0 }, { 59, 3, 59, 0 },
			{ 3, 3, 57, 0 }, { 13, 3, 60, 0 }, { 13, 3, 61, 0 }, { 67, 3, 62, 0 }, { 70, 3, 63, 0 },
			{ 70, 3, 64, 0 }, { 72, 3, 65, 0 }, { 72, 3, 66, 0 }, { 73, 3, 67, 0 }, { 73, 3, 68, 0 },
		},
		{
			{ 20, 3, 17, 1 }, { 20, 3, 18, 1 }, { 9, 3, 56, 1 }, { 10, 3, 57, 1 }, { 20, 3, 19, 1 },
			{ 20, 3, 20, 1 }, { 20, 3, 21, 1 }, { 20, 3, 22, 1 }, { 20, 3, 23, 1 }, { 20, 3, 24, 1 },
			{ 20, 3, 25, 1 }, { 20, 3, 26, 1 }, { 20, 3, 27, 1 }, { 20, 3, 28, 1 }, { 20, 3, 29, 1 },
			{ 20, 3, 30, 1 }, { 7, 3, 58, 1 }, { 8, 3, 57, 1 }, { 4, 3, 57, 1 }, { 59, 3, 59, 1 },
			{ 3, 3, 57, 1 }, { 13, 3, 60, 1 }, { 13, 3, 61, 1 }, { 67, 3, 62, 1 }, { 70, 3, 63, 1 },
			{ 70, 3, 64, 1 }, { 72, 3, 65, 1 }, { 72, 3, 66, 1 }, { 73, 3, 67, 1 }, { 73, 3, 68, 1 },
		},
		{
			{ 20, 3, 31, 2 }, { 20, 3, 32, 2 }, { 9, 3, 56, 2 }, { 10, 3, 57, 2 }, { 20, 3, 33, 2 },
			{ 20, 3, 34, 2 }, { 20, 3, 35, 2 }, { 20, 3, 36, 2 }, { 20, 3, 37, 2 }, { 20, 3, 38, 2 },
			{ 20, 3, 39, 2 }, { 20, 3, 40, 2 }, { 20, 3, 41, 2 }, { 20, 3, 42, 2 }, { 20, 3, 43, 2 },
			{ 20, 3, 44, 2 }, { 7, 3, 58, 2 }, { 8, 3, 57, 2 }, { 4, 3, 57, 2 }, { 59, 3, 59, 2 },
			{ 3, 3, 57, 2 }, { 13, 3, 60, 2 }, { 13, 3, 61, 2 }, { 67, 3, 62, 2 }, { 70, 3, 63, 2 },
			{ 70, 3, 64, 2 }, { 72, 3, 65, 2 }, { 72, 3, 66, 2 }, { 73, 3, 67, 2 }, { 73, 3, 68, 2 },
		},
	} ;
	static RP_OBJ_DATA mark_tbl[3][6] = {
		{ { 40, 6, 0, 0 }, { 40, 6, 1, 0 }, { 40, 6, 2, 0 }, { 43, 6, 0, 0 }, { 43, 6, 1, 0 }, { 43, 6, 2, 0 } },
		{ { 46, 6, 0, 1 }, { 46, 6, 1, 1 }, { 46, 6, 2, 1 }, { 49, 6, 0, 1 }, { 49, 6, 1, 1 }, { 49, 6, 2, 1 } },
		{ { 52, 6, 0, 2 }, { 52, 6, 1, 2 }, { 52, 6, 2, 2 }, { 55, 6, 0, 2 }, { 55, 6, 1, 2 }, { 55, 6, 2, 2 } },
	} ;
	PLAYER_WORK *w, *pw ;
	RP_LOCAL *d ;
	RP_OBJ_DATA *p ;
	int i, j ;

	p = head_tbl ;
	for( i = 0 ; i < sizeof( head_tbl ) / sizeof( head_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->in_screen = 1 ;
		w->jmp_addr = replay_work_move ;
		RP_OBJ_WK( w )->part = i ;
		RP_OBJ_WK( w )->unk_02 = no ;
		RP_OBJ_WK( w )->kind = p->kind ;
		w->rate_x = p->model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->pos = obj_pos[p->pos] ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		RP_OBJ_WK( w )->row = p->no ;
		w->draw_type = OBJ_POS ;
		w->col.a = 1.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
	for( i = 0 ; i < 3 ; i ++ ){
		p = row_tbl[i] ;
		if( ( pw = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		pw->in_screen = 0 ;
		pw->jmp_addr = replay_work_move ;
		RP_OBJ_WK( pw )->part = i ;
		RP_OBJ_WK( pw )->unk_02 = no ;
		RP_OBJ_WK( pw )->kind = 2 ;
		RP_OBJ_WK( pw )->row = i ;
		d = RP_WK( pw ) ;
		d->no = -1 ;
		d->old = -1 ;
		for( j = 0 ; j < 30 ; j ++, p ++ ){
			if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
			w->in_screen = 1 ;
			w->jmp_addr = replay_work_move ;
			w->master_add = pw ;
			RP_OBJ_WK( w )->part = j ;
			RP_OBJ_WK( w )->unk_02 = no ;
			RP_OBJ_WK( w )->kind = p->kind ;
			w->rate_x = p->model ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			w->pos = obj_pos[p->pos] ;
			RP_OBJ_WK( w )->row = p->no ;
			w->draw_type = OBJ_POS | OBJ_FADE ;
			w->col.a = 1.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		}
		p = mark_tbl[i] ;
		for( j = 0 ; j < 6 ; j ++, p ++ ){
			if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
			w->in_screen = 1 ;
			w->jmp_addr = replay_work_move ;
			w->master_add = pw ;
			RP_OBJ_WK( w )->part = j ;
			RP_OBJ_WK( w )->unk_02 = no ;
			RP_OBJ_WK( w )->kind = p->kind ;
			w->rate_x = p->model ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			RP_MARK_WK( w )->place = p->pos ;
			w->pos = mark_pos[p->pos] ;
			RP_OBJ_WK( w )->row = p->no ;
			w->draw_type = OBJ_POS | OBJ_FADE ;
			w->col.a = 1.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->pl_no = j / 3 ;
			w->utimer = j % 3 ;
		}
	}
}

/* the chosen row's bar */
static void replay_set01( Sint8 no )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->in_screen = 1 ;
		w->jmp_addr = replay_work_move ;
		RP_OBJ_WK( w )->part = i ;
		RP_OBJ_WK( w )->unk_02 = no ;
		RP_OBJ_WK( w )->kind = 8 ;
		if( ( rp_file[rp_cur].battle_type & 15 ) == 1 ){
			w->rate_x = 14 ;
			w->pos.x = i * 38.01f ;
		}else{
			w->rate_x = 13 ;
			w->pos.x = i * 38 ;
		}
		w->pos.y = -( gr_data_ix * 21 ) ;
		w->pos.z = -89.995f ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->draw_type = OBJ_POS ;
	}
}

/* the cursor */
static void replay_set02( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->in_screen = 1 ;
	w->jmp_addr = replay_work_move ;
	RP_OBJ_WK( w )->part = 0 ;
	RP_OBJ_WK( w )->unk_02 = 0 ;
	RP_OBJ_WK( w )->kind = 1 ;
	w->rate_x = 15 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	w->pos = obj_pos[0] ;
	w->pos.z = -93.0f ;
	RP_OBJ_WK( w )->row = 0 ;
	w->draw_type = OBJ_POS ;
	w->col.a = 1.0f ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* the message under the list, two lines */
static void gr_mes_disp( void )
{
	char buf[80] ;
	char **mes ;

	if( !gr_mes_on ) return ;
	mes = msg_tbl[rp_msg] ;
	strcpy( buf, mes[0] ) ;
	gfDisp_yu( 320 - ( int )strlen( buf ) / 2 * 10, 366.0f, FONT_WHITE, buf ) ;
	strcpy( buf, mes[1] ) ;
	gfDisp_yu( 320 - ( int )strlen( buf ) / 2 * 10, 394.0f, FONT_WHITE, buf ) ;
}

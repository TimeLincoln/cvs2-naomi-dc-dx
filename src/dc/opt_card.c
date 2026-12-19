/* The options' memory card page (save, load, the auto save and leave), and the memory card's work
   that it and the other menus run: a card chosen, the file read or written and the messages shown;
   the auto save, and the card's works. */
#include "dc.h"
#include "scr.h"
#include "key.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern int vms_check_unit( void ) ;	/* the cards in the eight places, a bit each */
extern int vms_port_sys_ck( int port ) ;
extern int vms_port_net_ck( int port ) ;
extern int vms_port_free_30( int port ) ;
extern int vms_check_sys_file( void ) ;	/* the cards with each file, a bit each */
extern int vms_check_net_file( void ) ;
extern int vms_check_upl_file( void ) ;
extern int vms_check_rd_file( void ) ;
extern int vms_check_free_12( void ) ;	/* the cards with room for each file, a bit each */
extern int vms_check_free_6( void ) ;
extern int vms_check_free_4( void ) ;
extern int vms_sys_load( int port ) ;
extern int vms_sys_load22( int port, int x ) ;
extern int vms_sys_load23( int port, int x ) ;
extern int vms_sys_load24( int port, int x ) ;
extern int vms_sys_load25( int port, int x ) ;
extern int vms_net_load( int port ) ;
extern int vms_sys_save( int port ) ;
extern int vms_sys_save22( int port, int x ) ;
extern int vms_sys_save24( int port, int x ) ;
extern int vms_net_save( int port ) ;
extern int vms_upl_save( int port ) ;
extern char *strcat( char *s1, const char *s2 ) ;
extern int joy_ok_ck( void ) ;
extern int joy_cancel_ck( void ) ;
extern void win_box_disp( NLVERTEX01 *vt ) ;

static void memory_card00_sub( void ) ;
static void op_bgm_check( void ) ;
static void no_vm_err_sub( void ) ;
static void data_load_sub2( int no, int bits ) ;
static int card_auto_ck( void ) ;
static void mc_loading_sub( void ) ;
static void card_net_load( int no ) ;
static void mc_saving_sub( void ) ;
static void card_sys_save( int no ) ;
static void card_free_ck( int no ) ;
static void card_over_ask( int no ) ;
static void card_sys_save_go( int no ) ;
static void card_edit_save( int no ) ;
static void card_edit_load( int no ) ;
static void card_edit_save_go( int no ) ;
static void card_edit2_save( int no ) ;
static void card_edit2_load( int no ) ;
static void card_edit2_save_go( int no ) ;
static void data_save_sub2( int no ) ;
static void card_net_save( int no, int flag ) ;
static void card_net_free_ck( int no, Sint8 flag ) ;
static void card_net_save_go( int no, Sint8 flag ) ;
static void vm_port_ck( void ) ;
static void vm_disp_ck( PLAYER_WORK *w ) ;
static void card_port_move( Sint16 add ) ;
static int vm_ok_ck( void ) ;
static int card_unit_ck( int no ) ;
static int card_slot_find( void ) ;
static void mc_mes_disp( void ) ;
static int netfile_save_common( int no, Sint8 flag ) ;
static void card_net_new( void ) ;
static void mc_card_move( PLAYER_WORK *w ) ;
static void mc_card_move_0000( PLAYER_WORK *w ) ;
static int vm_col_set( PLAYER_WORK *w ) ;
static void mc_card_move_0001( PLAYER_WORK *w ) ;
static void mc_card_move_0002( PLAYER_WORK *w ) ;
static void mc_card_move_0003( PLAYER_WORK *w ) ;
static void mc_card_move_0004_sub( PLAYER_WORK *w ) ;
static void mc_card_move_0004( PLAYER_WORK *w ) ;
static void mc_card_move_0005( PLAYER_WORK *w ) ;
static void mc_card_move_0006( PLAYER_WORK *w ) ;
static void mc_card_move_0007( PLAYER_WORK *w ) ;
static void mc_card_set00( void ) ;
static void mc_card_set01( Sint8 load ) ;
static void mc_card_yn_set( void ) ;
static int auto_save10( void ) ;
static int auto_save00( void ) ;
static int auto_save01( void ) ;
static int auto_save02( void ) ;
static int auto_save03( void ) ;
static int auto_save04( void ) ;
static int auto_save05( void ) ;
static int auto_save06( void ) ;
static int auto_save07( void ) ;
static int auto_save08( void ) ;
static int auto_save09( void ) ;
static int auto_save0a( void ) ;
static int auto_save0b( void ) ;
static Float card_str_w( char *str ) ;
static void auto_mes_disp( Uint8 no ) ;
static void auto_save_window( void ) ;

/* a work of the card's screens: its routine, its model, its row and which of a row's choices or
   its place */
typedef struct CARD_OBJ_DATA {
	Sint8	model ;
	Sint8	kind ;
	Sint8	row ;
	Uint8	no ;
} CARD_OBJ_DATA ;

/* each socket's and port's card, as vms numbers them */
Sint8 card_unit_tbl[8] = { 0, 2, 4, 6, 1, 3, 5, 7 } ;

/* the port of each card */
static Sint8 card_port_tbl[8] = { 0, 0, 1, 1, 2, 2, 3, 3 } ;

/* the card's messages, two lines each */
char *card_mes[84] = {
	"　", "　",
	"メモリーカードを選択してください", "　",
	"メモリーカードがささっていません", "　",
	"ロードするメモリーカードを選んでください", " 　　年　　月　　日　　     ",
	"ロードしますか？", "　",
	"ロード中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"ロードしました", "　",
	"セーブしますか？", "　",
	"セーブ中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"セーブしました", "　",
	"メモリーカードがささっていません", "　",
	"正しくロードできませんでした", "　",
	"正しくロードできませんでした", "オートセーブを解除します",
	"正しくセーブできませんでした", "　",
	"正しくセーブできませんでした", "オートセーブを解除します",
	"システムファイルがありません", "　",
	"セーブするメモリーカードを選んでください", " 　　年　　月　　日　　     ",
	"空きブロックが不足しています", "　",
	"セーブを行うには　　ブロックの", "空きがあるメモリーカードが必要です",
	"すでにファイルが存在します。上書きしますか？", "　",
	"　リプレイファイルがありません", "　",
	"システムファイルがありません", "　",
	"セーブするメモリーカードを選んでください", "　　年  　月  　日",
	"通信ゲームファイルがありません", "　",
	"　作成を行うには　　ブロックの", "空きがあるメモリーカードが必要です",
	"正しく作成できませんでした", "　",
	"作成しました", "　",
	"作成しますか？", "　",
	"　作成中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"コンバートを行うには", "メモリーカードが必要です",
	"ＣＡＰＣＯＭ　ＶＳ．ＳＮＫの", "ファイルがありません",
	"ロードするＣＡＰＣＯＭ　ＶＳ．ＳＮＫの", "ファイルが必要です",
	"グルーヴエディットファイルがありません　", "　",
	"　", "シークレットファクターをダウンロードします",
	"コピーするメモリーカードを選んでください", " 　　年　　月　　日　　     ",
	"コピーしますか？", "　",
	"コピーを行うには　　ブロックの", "空きがあるメモリーカードが必要です",
	"コピーしました", "　",
	"ダウンロードファイルがありません", "　",
	"システムファイルがありません", "正しくセーブできませんでした",
	"ロードしました。以後、このメモリーカードに", "オートセーブされます。抜き差しをしないでください。",
	"作成しました。以後、このメモリーカードに", "オートセーブされます。抜き差しをしないでください。",
} ;

static char **card_msg_tbl[42] = {
	&card_mes[0], &card_mes[2], &card_mes[4], &card_mes[6], &card_mes[8], &card_mes[10],
	&card_mes[12], &card_mes[14], &card_mes[16], &card_mes[18], &card_mes[20], &card_mes[22],
	&card_mes[24], &card_mes[26], &card_mes[28], &card_mes[30], &card_mes[32], &card_mes[34],
	&card_mes[36], &card_mes[38], &card_mes[40], &card_mes[42], &card_mes[44], &card_mes[46],
	&card_mes[48], &card_mes[50], &card_mes[52], &card_mes[54], &card_mes[56], &card_mes[58],
	&card_mes[60], &card_mes[62], &card_mes[64], &card_mes[66], &card_mes[68], &card_mes[70],
	&card_mes[72], &card_mes[74], &card_mes[76], &card_mes[78], &card_mes[80], &card_mes[82],
} ;

/* the auto save's messages and the secrets', a line or more each */
char *card_info_mes[34] = {
	"ポート　　　のメモリーカードを使用します", "オートセーブ中です…電源を切ったり",
	"メモリーカードを抜いたりしないでください", "すでにファイルが存在します",
	"上書きしますか？", "空きブロックが不足しています",
	"セーブ行うには    ブロックの", "空きがあるメモリーカードが必要です",
	"正しくセーブできませんでした", "オートセーブを解除します",
	"オートセーブできませんでした", "オートセーブを解除します",
	"セーブしました", "ポート　　　のメモリーカードが抜かれています",
	"オートセーブを解除します", "　　　　　　　  が追加されました",
	" ", "ゲームシステムを自由に組替えて",
	"　　　　 を作ろう！", "プレイヤーキャラクターに",
	"　　　　　　　 が追加されました", " ",
	"　　　　　　　　　　  が追加されました", " ",
	"アーケードモードを選択するときに", "　　　　　　　　  を押しながら",
	"決定ボタンを押せば ＯＫ！！", " ",
	"　　　　　　　　　　　  が追加されました", " ",
	"体力ゲージなど特殊な設定が変更できるぞ！", "　　　　　　　　　　　　　　　 での",
	"エディットポイントが無制限 になりました", " ",
} ;

char **card_info_tbl[13] = {
	&card_info_mes[0], &card_info_mes[1], &card_info_mes[3], &card_info_mes[5], &card_info_mes[8], &card_info_mes[10],
	&card_info_mes[12], &card_info_mes[13], &card_info_mes[15], &card_info_mes[19], &card_info_mes[22], &card_info_mes[27],
	&card_info_mes[31],
} ;

Sint8 card_info_lines[13] = { 1, 2, 2, 3, 2, 2, 1, 2, 4, 3, 5, 4, 3 } ;

Sint8 card_auto ;	/* the auto save, as the page edits it */
Sint8 card_msg_no ;	/* the message shown */
Sint8 mc_mes_on ;	/* set while the message is shown */
Sint8 mc_yn_f ;	/* the yes and no cursor, -1 while there is no question */
Sint8 card_sel_end ;	/* set once the card is chosen or the choice left */
Sint8 bgm_work ;	/* the music setting as the page opened */
Sint32 card_unit ;	/* the cards in the eight places, a bit each; -1 while not known */
CARD_WORK mc_w ;
VMS_DATE card_date ;
static Sint8 card_secret_no ;	/* the secret told */
static Sint32 unk_8C265950[3] ;	/* unused */

/* the page: Sys->cnt_2 the row, 0 save, 1 load, 2 the auto save and 3 leave */
void memorycard_option_move( void )
{
	Uint16 sw ;

	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_CARD ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->cnt_2 &= 3 ;
		break ;
	case 1:
		if( LoadBusyCheck() ) break ;
		else {
			Sys->r_no_6 ++ ;
			card_auto = CS_Option_Work.auto_save_flag ;
			bgm_work = CS_Option_Work.bgm_on ;
			mc_mes_on = 0 ;
			Sys->cnt_3 = 0 ;
			option_set_common() ;
			mc_card_set00() ;
			Sys->cnt_0 = 20 ;
			screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
			break ;
		}
	case 2:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 0 ;
		break ;
	case 3:
		if( shot_ok_ck_no_snd() ){
			switch( Sys->cnt_2 ){
			case 0:
			case 1:
				cs_snd_ok( 0 ) ;
				Sys->r_no_6 = 4 ;
				memory_card_move_init() ;
				return ;
				break ;
			case 3:
				cs_snd_ok( 0 ) ;
				Sys->r_no_6 = 7 ;
				return ;
				break ;
			}
		}
		if( !Sys->cnt_0 ){
			if( shot_ng_ck_no_snd() ){
				if( Sys->cnt_2 != 3 ){
					Sys->cnt_0 = 8 ;
					cs_snd_can( 0 ) ;
					Sys->cnt_2 = 3 ;
					break ;
				}
			}
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_0 = 8 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ) Sys->cnt_2 -- ;
				if( sw & KEY_DOWN ) Sys->cnt_2 ++ ;
				Sys->cnt_2 = ( Sys->cnt_2 + 4 ) % 4 ;
			}else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( Sys->cnt_2 == 2 ){
					cs_snd_cur2( 0 ) ;
					if( sw & KEY_LEFT ) card_auto -- ;
					if( sw & KEY_RIGHT ) card_auto ++ ;
					card_auto &= 1 ;
					CS_Option_Work.auto_save_flag = card_auto ;
				}
			}
		}else Sys->cnt_0 -- ;
		break ;
	case 4:
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 21 ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 5:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 == 10 ) Sys->cnt_3 = 1 ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_6 ++ ;
	case 6:
		if( Sys->cnt_2 == 0 ? !memory_card_move( CARD_SYS | CARD_SAVE ) : !memory_card_move( CARD_SYS | CARD_LOAD ) ) break ;
		Sys->r_no_6 = 0 ;
		op_buff_set() ;
		op_bgm_check() ;
		break ;
	case 7:
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 21 ;
		CS_Option_Work.auto_save_flag = card_auto ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 8:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		option_menu_return() ;
		break ;
	}
}

/* the scene emptied for the card's screen */
static void memory_card00_sub( void )
{
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 3 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_CARD ) ;
	scene_file_set( SCENE_COMMON ) ;
	nfInit( 0 ) ;
	Sys->cnt_3 = 0 ;
}

/* the music started or stopped when a load changed its setting */
static void op_bgm_check( void )
{
	if( bgm_work != CS_Option_Work.bgm_on ){
		if( CS_Option_Work.bgm_on ) bgm_load( BGM_MENU ) ;
		else sdStreamStopN() ;
	}
}

/* the card's work, run each frame from memory_card_move_init until it returns 1: mode's high four bits the
   file (CARD_SYS to CARD_UPLOAD; no menu asks for 0x30 or 0x50), its low four the step (CARD_LOAD,
   CARD_SAVE or CARD_SAVE2) */
int memory_card_move( Sint8 mode )
{
	int ret ;
	int unit ;
	Uint16 sw ;

	ret = 0 ;
	vm_port_ck() ;
	unit = card_unit ;
	switch( Sys->cnt_4 ){
	case 0:
		Sys->cnt_4 ++ ;
		card_auto = CS_Option_Work.auto_save_flag ;
		memory_card00_sub() ;
		mc_mes_on = 0 ;
		if( CS_Option_Work.auto_save_flag ){
			if( Sys->auto_drive & 1 ) mc_w.slot = 1 ;
			else mc_w.slot = 0 ;
			mc_w.port = card_port_tbl[Sys->auto_drive] ;
		}else{
			mc_w.slot = mc_w.port = 0 ;
		}
		mc_w.mode = mode ;
		mc_w.result = -1 ;
		card_slot_find() ;
		Sys->cnt_3 = 0 ;
		if( mc_w.mode & CARD_STEP ) mc_card_set01( 0 ) ;
		else mc_card_set01( 1 ) ;
		Sys->cnt_5 = 30 ;
		screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		break ;
	case 1:
		if( -- Sys->cnt_5 ) break ;
		Sys->cnt_4 ++ ;
		card_sel_end = 0 ;
	case 2:
		mc_mes_on = 1 ;
		Sys->cnt_4 ++ ;
	case 3:
		if( card_unit == -1 ) break ;
		if( card_unit == 0 ){
			no_vm_err_sub() ;
			break ;
		}
		switch( mc_w.mode & CARD_STEP ){
		case 0:
			card_msg_no = 3 ;
			break ;
		case 1:
		case 2:
			card_msg_no = 16 ;
			break ;
		}
		if( shot_ng_ck() ){
			Sys->cnt_4 = 9 ;
			card_sel_end = 1 ;
			break ;
		}
		if( !Sys->cnt_6 ){
			sw = op_swdata() ;
			if( ( card_unit & 0xaa ) && ( card_unit & 0x55 ) ){
				if( sw & ( KEY_UP | KEY_DOWN ) ){
					Sys->cnt_6 = 8 ;
					cs_snd_cur( 0 ) ;
					if( sw & KEY_UP ) mc_w.slot -- ;
					if( sw & KEY_DOWN ) mc_w.slot ++ ;
					mc_w.slot &= 1 ;
				}
			}else if( card_unit & 0x55 ) mc_w.slot = 0 ;
			else mc_w.slot = 1 ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_6 = 8 ;
				if( sw & KEY_LEFT ) card_port_move( -1 ) ;
				if( sw & KEY_RIGHT ) card_port_move( 1 ) ;
			}
			if( shot_ok_ck() ){
				switch( mc_w.mode & CARD_FILE ){
				case CARD_SYS:
				case CARD_COL:
					Sys->cnt_4 = 4 ;
					Sys->cnt_6 = 0 ;
					mc_yn_f = 1 ;
					mc_card_yn_set() ;
					break ;
				case CARD_GROOVE:
					if( mc_w.mode & CARD_STEP ){
						Sys->cnt_4 = 5 ;
						Sys->cnt_7 = 0 ;
					}else{
						Sys->cnt_4 = 4 ;
						Sys->cnt_6 = 0 ;
						mc_yn_f = 1 ;
						mc_card_yn_set() ;
					}
					break ;
				default:
					Sys->cnt_4 = 5 ;
					Sys->cnt_7 = 0 ;
					break ;
				}
			}
		}else Sys->cnt_6 -- ;
		if( !card_slot_find() ) Sys->cnt_6 = 0 ;
		vms_date_get( card_unit_tbl[mc_w.slot * 4 + mc_w.port], &card_date ) ;
		break ;
	case 4:
		if( unit == -1 ) break ;
		if( card_unit == 0 || !vm_ok_ck() ){
			no_vm_err_sub() ;
			mc_yn_f = -1 ;
			break ;
		}
		switch( mc_w.mode & CARD_STEP ){
		case 0:
			card_msg_no = 4 ;
			break ;
		case 1:
		case 2:
			if( ( mc_w.mode & CARD_FILE ) == CARD_NET ) card_msg_no = 27 ;
			else card_msg_no = 7 ;
			break ;
		}
		if( !Sys->cnt_6 ){
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_6 = 8 ;
				cs_snd_cur2( 0 ) ;
				if( sw & KEY_LEFT ) mc_yn_f -- ;
				if( sw & KEY_RIGHT ) mc_yn_f ++ ;
				mc_yn_f &= 1 ;
			}else if( shot_ok_ck() ){
				if( mc_yn_f ) Sys->cnt_4 = 3 ;
				else{
					Sys->cnt_4 = 5 ;
					Sys->cnt_7 = 0 ;
				}
				mc_yn_f = -1 ;
			}else if( shot_ng_ck() ){
				Sys->cnt_4 = 3 ;
				mc_yn_f = -1 ;
				card_sel_end = 0 ;
			}
		}else Sys->cnt_6 -- ;
		break ;
	case 5:
		card_msg_no = 0 ;
		if( ( mc_w.mode & CARD_STEP ) == CARD_LOAD ) mc_loading_sub() ;
		else mc_saving_sub() ;
		break ;
	case 6:
		if( unit == -1 ) break ;
		if( card_msg_no == 2 ){
			if( unit ){
				Sys->cnt_4 = 3 ;
				card_sel_end = 0 ;
				mc_w.result = -1 ;
				break ;
			}
			if( shot_ok_ck() || shot_ng_ck() ){
				switch( mc_w.mode & CARD_STEP ){
				case 0:
					Sys->cnt_4 = 9 ;
					Sys->cnt_6 = 0 ;
					card_sel_end = 1 ;
					break ;
				case 1:
				case 2:
					Sys->cnt_4 = 7 ;
					if( ( mc_w.mode & CARD_FILE ) == CARD_NET ) card_msg_no = 24 ;
					else card_msg_no = 18 ;
					break ;
				}
			}
		}else if( shot_ok_ck() || shot_ng_ck() ){
			if( card_msg_no == 17 ){
				if( ( mc_w.mode & CARD_FILE ) == CARD_NET ) card_msg_no = 24 ;
				else card_msg_no = 18 ;
			}else{
				Sys->cnt_4 = 3 ;
				Sys->cnt_6 = 0 ;
				card_sel_end = 0 ;
			}
		}
		break ;
	case 7:
		if( unit == -1 ) break ;
		if( unit ){
			Sys->cnt_4 = 3 ;
			card_sel_end = 0 ;
			mc_w.result = -1 ;
			break ;
		}
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->cnt_4 = 9 ;
			Sys->cnt_6 = 0 ;
			card_sel_end = 1 ;
		}
		break ;
	case 8:
		switch( mc_w.mode & CARD_STEP ){
		case 0:
			if( ( mc_w.mode & CARD_FILE ) == CARD_NET ){
				if( card_msg_no == 28 || card_msg_no == 41 ) card_msg_no = 41 ;
				else card_msg_no = 40 ;
			}else card_msg_no = 6 ;
			break ;
		case 1:
		case 2:
			switch( mc_w.mode & CARD_FILE ){
			case CARD_NET:
			case CARD_UPLOAD:
				card_msg_no = 26 ;
				break ;
			default:
				card_msg_no = 9 ;
				break ;
			}
			break ;
		}
		if( shot_ok_ck() ) Sys->cnt_4 = 9 ;
		else if( shot_ng_ck() ) Sys->cnt_4 = 9 ;
		vms_date_get( card_unit_tbl[mc_w.slot * 4 + mc_w.port], &card_date ) ;
		break ;
	case 9:
		Sys->cnt_4 ++ ;
		Sys->cnt_5 = 60 ;
	case 10:
		mc_mes_on = 0 ;
		if( Sys->cnt_5 == 31 ) screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		if( -- Sys->cnt_5 ) break ;
		ret = 1 ;
		mc_yn_f = -1 ;
		Sys->cnt_5 = 0 ;
		Sys->cnt_6 = 0 ;
		Sys->cnt_4 = 0 ;
		Sys->cnt_7 = 0 ;
		break ;
	}
	mc_mes_disp() ;
	return ret ;
}

/* no card: the message, and the work's result */
static void no_vm_err_sub( void )
{
	card_msg_no = 2 ;
	Sys->cnt_4 = 6 ;
	mc_w.result = -2 ;
}

/* a card checked for replays: bits the cards with them */
static void data_load_sub2( int no, int bits )
{
	if( bits & ( 1 << no ) ){
		Sys->cnt_4 = 9 ;
		mc_w.result = 1 ;
	}else{
		Sys->cnt_4 = 6 ;
		switch( mc_w.mode & CARD_FILE ){
		case CARD_REPLAY:
			card_msg_no = 20 ;
			break ;
		default:
			card_msg_no = 15 ;
			break ;
		}
	}
}

/* 1, with the auto save turned off, when the card that failed is the auto save's */
static int card_auto_ck( void )
{
	int ret ;
	Sint16 n ;

	if( Sys->cs_mode_flag == HOME_NETWORK ) return 0 ;
	ret = 0 ;
	if( CS_Option_Work.auto_save_flag ){
		if( Sys->auto_drive & 1 ) n = mc_w.port + 4 ;
		else n = mc_w.port ;
		if( Sys->auto_drive == card_unit_tbl[n] ){
			ret = 1 ;
			card_auto = 0 ;
			CS_Option_Work.auto_save_flag = 0 ;
		}
	}
	return ret ;
}

/* the file read */
static void mc_loading_sub( void )
{
	int no ;
	int rc ;

	no = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	switch( mc_w.mode & CARD_FILE ){
	case CARD_SYS:
	case CARD_UPLOAD:
		card_msg_no = 5 ;
		if( ( rc = vms_sys_load( no ) ) == -1 ) break ;
		else if( rc == 0 ){
			Sys->cnt_4 = 8 ;
			mc_w.result = 1 ;
			CS_ConfigSet() ;
			break ;
		}
		Sys->cnt_4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ){
			switch( mc_w.mode & CARD_FILE ){
			case CARD_SYS:
				card_msg_no = 15 ;
				break ;
			case CARD_UPLOAD:
				card_msg_no = 38 ;
				break ;
			}
		}else if( card_auto_ck() ) card_msg_no = 12 ;
		else card_msg_no = 11 ;
		break ;
	case CARD_REPLAY:
		data_load_sub2( no, vms_check_rd_file() ) ;
		break ;
	case CARD_COL:
	case 0x30:
		card_msg_no = 5 ;
		if( ( rc = vms_sys_load22( no, mc_id ) ) == -1 ) break ;
		else if( rc == 0 ){
			Sys->cnt_4 = 8 ;
			mc_w.result = 1 ;
			break ;
		}
		Sys->cnt_4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ) card_msg_no = 21 ;
		else if( card_auto_ck() ) card_msg_no = 12 ;
		else card_msg_no = 11 ;
		break ;
	case CARD_NET:
		card_net_load( no ) ;
		break ;
	case CARD_GROOVE:
		card_msg_no = 5 ;
		if( ( rc = vms_sys_load24( no, mc_id ) ) == -1 ) break ;
		if( rc == 0 ){
			mc_w.result = 1 ;
			Sys->cnt_4 = 8 ;
			mc_w.result = 1 ;
			break ;
		}
		Sys->cnt_4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ) card_msg_no = 32 ;
		else if( card_auto_ck() ) card_msg_no = 12 ;
		else card_msg_no = 11 ;
		break ;
	}
}

/* the network file read, in Sys->cnt_7's steps; missing, it is made after a question */
static void card_net_load( int no )
{
	int free ;
	int rc ;
	Uint16 sw ;

	switch( Sys->cnt_7 ){
	case 0:
		free = vms_port_net_ck( no ) ;
		if( card_unit_ck( no ) ){
			if( free > 0 ){
				Sys->cnt_7 ++ ;
			}else{
				Sys->cnt_7 = 2 ;
				card_msg_no = 23 ;
				Sys->cnt_6 = 90 ;
			}
		}else{
			Sys->cnt_4 = 6 ;
			card_msg_no = 2 ;
		}
		break ;
	case 1:
		card_msg_no = 5 ;
		rc = vms_net_load( no ) ;
		if( rc == -1 ) break ;
		if( rc == 0 ){
			mc_w.result = 1 ;
			Sys->cnt_4 = 8 ;
		}else if( rc == BU_ERR_NOT_FOUND ){
			Sys->cnt_7 ++ ;
			card_msg_no = 23 ;
			Sys->cnt_6 = 90 ;
		}else{
			Sys->cnt_4 = 6 ;
			if( card_auto_ck() ) card_msg_no = 12 ;
			else card_msg_no = 11 ;
		}
		break ;
	case 2:
		card_msg_no = 23 ;
		Sys->cnt_6 -- ;
		if( Sys->cnt_6 > 0 ) break ;
		if( card_unit == 0 || !card_unit_ck( no ) ){
			no_vm_err_sub() ;
			break ;
		}
		Sys->cnt_7 ++ ;
		Sys->cnt_6 = 0 ;
		mc_yn_f = 1 ;
		mc_card_yn_set() ;
		break ;
	case 3:
		card_msg_no = 27 ;
		if( card_unit == 0 || !card_unit_ck( no ) ){
			no_vm_err_sub() ;
			mc_yn_f = -1 ;
			break ;
		}
		sw = op_swdata() ;
		if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			cs_snd_cur2( 0 ) ;
			if( sw & KEY_LEFT ) mc_yn_f -- ;
			if( sw & KEY_RIGHT ) mc_yn_f ++ ;
			mc_yn_f &= 1 ;
		}else if( shot_ok_ck() ){
			card_msg_no = 0 ;
			if( mc_yn_f ){
				Sys->cnt_4 = 9 ;
				mc_w.result = -1 ;
			}else Sys->cnt_7 ++ ;
			mc_yn_f = -1 ;
		}else if( shot_ng_ck() ){
			mc_yn_f = -1 ;
			card_msg_no = 0 ;
			Sys->cnt_4 = 9 ;
			mc_w.result = -1 ;
		}
		break ;
	case 4:
		card_net_free_ck( no, 0 ) ;
		break ;
	case 5:
		Sys->cnt_7 = 6 ;
		mc_yn_f = -1 ;
	case 6:
		card_net_save_go( no, 0 ) ;
		break ;
	}
}

/* the file written */
static void mc_saving_sub( void )
{
	int no ;

	no = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	switch( mc_w.mode & CARD_FILE ){
	case CARD_SYS:
	case 0x30:
		card_sys_save( no ) ;
		break ;
	case CARD_REPLAY:
		data_save_sub2( no ) ;
		break ;
	case CARD_COL:
		card_edit_save( no ) ;
		break ;
	case CARD_NET:
		card_net_save( no, 0 ) ;
		break ;
	case CARD_GROOVE:
		card_edit2_save( no ) ;
		break ;
	case CARD_UPLOAD:
		card_net_save( no, 1 ) ;
		break ;
	}
}

/* the system file written, in Sys->cnt_7's steps */
static void card_sys_save( int no )
{
	static void ( *card_sys_save_jmp[] )( int no ) = {
		card_free_ck, card_over_ask, card_sys_save_go,
	} ;

	card_sys_save_jmp[Sys->cnt_7]( no ) ;
}

/* the card checked for room and for the file: the question when the file is there */
static void card_free_ck( int no )
{
	int rc ;

	vm_port_ck() ;
	if( card_unit == -1 ) return ;
	rc = vms_check_free_12() ;
	if( card_unit_ck( no ) ){
		if( rc & ( 1 << no ) ){
			CS_Option_Work.auto_save_flag = card_auto ;
			Sys->cnt_6 = 0 ;
			rc = vms_check_sys_file() ;
			if( !( rc & ( 1 << no ) ) ){
				Sys->cnt_7 = 2 ;
				mc_w.result = -1 ;
			}else{
				Sys->cnt_7 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}
		}else{
			rc = vms_check_sys_file() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_7 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}else{
				Sys->cnt_4 = 6 ;
				card_msg_no = 17 ;
			}
		}
	}else{
		Sys->cnt_4 = 6 ;
		card_msg_no = 2 ;
	}
}

/* the file there written over after a yes */
static void card_over_ask( int no )
{
	Uint16 sw ;

	vm_port_ck() ;
	if( card_unit == -1 ) return ;
	if( !card_unit_ck( no ) ){
		no_vm_err_sub() ;
		mc_yn_f = -1 ;
		return ;
	}
	card_msg_no = 19 ;
	if( !Sys->cnt_6 ){
		sw = op_swdata() ;
		if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			Sys->cnt_6 = 8 ;
			cs_snd_cur2( 0 ) ;
			if( sw & KEY_LEFT ) mc_yn_f -- ;
			if( sw & KEY_RIGHT ) mc_yn_f ++ ;
			mc_yn_f &= 1 ;
		}else if( shot_ok_ck() ){
			if( mc_yn_f ) Sys->cnt_4 = 3 ;
			else{
				Sys->cnt_7 ++ ;
				mc_w.result = 2 ;
			}
			mc_yn_f = -1 ;
		}else if( shot_ng_ck() ){
			Sys->cnt_4 = 3 ;
			mc_yn_f = -1 ;
		}
	}else Sys->cnt_6 -- ;
}

static void card_sys_save_go( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_save( no ) ) == -1 ) return ;
	if( rc == 0 ){
		Sys->cnt_4 = 8 ;
		if( mc_w.result < 0 ) mc_w.result = 1 ;
	} else {
		Sys->cnt_4 = 6 ;
		if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

/* an edit written into the system file: the file read first */
static void card_edit_save( int no )
{
	static void ( *card_edit_save_jmp[] )( int no ) = {
		card_free_ck, card_over_ask, card_edit_load, card_edit_save_go,
	} ;

	card_edit_save_jmp[Sys->cnt_7]( no ) ;
}

static void card_edit_load( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_load23( no, mc_id ) ) == -1 ) return ;
	if( rc == 0 ) Sys->cnt_7 ++ ;
	else {
		Sys->cnt_4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ) card_msg_no = 39 ;
		else if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

static void card_edit_save_go( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_save22( no, mc_id ) ) == -1 ) return ;
	if( rc == 0 ){
		Sys->cnt_4 = 8 ;
		if( mc_w.result < 0 ) mc_w.result = 1 ;
	} else {
		Sys->cnt_4 = 6 ;
		if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

/* the other edit written */
static void card_edit2_save( int no )
{
	static void ( *card_edit2_save_jmp[] )( int no ) = {
		card_free_ck, card_over_ask, card_edit2_load, card_edit2_save_go,
	} ;

	card_edit2_save_jmp[Sys->cnt_7]( no ) ;
}

static void card_edit2_load( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_load25( no, mc_id ) ) == -1 ) return ;
	if( rc == 0 ) Sys->cnt_7 ++ ;
	else {
		Sys->cnt_4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ) card_msg_no = 39 ;
		else if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

static void card_edit2_save_go( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_save24( no, mc_id ) ) == -1 ) return ;
	if( rc == 0 ){
		Sys->cnt_4 = 8 ;
		if( mc_w.result < 0 ) mc_w.result = 1 ;
	} else {
		Sys->cnt_4 = 6 ;
		if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

/* a card checked for a replay's room (the replay mode writes it) */
static void data_save_sub2( int no )
{
	int free ;
	int rc ;

	vm_port_ck() ;
	if( card_unit == -1 ) return ;
	else {
		free = vms_port_free_30( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		if( !card_unit_ck( no ) ){
			Sys->cnt_4 = 6 ;
			card_msg_no = 2 ;
			return ;
		}
		if( free > 0 ){
			Sys->cnt_4 = 9 ;
			mc_w.result = 1 ;
		} else {
			rc = vms_check_rd_file() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_4 = 9 ;
				mc_w.result = 2 ;
			} else {
				Sys->cnt_4 = 6 ;
				card_msg_no = 17 ;
			}
		}
	}
}

/* the network file written, or with flag the upload file */
static void card_net_save( int no, int flag )
{
	static void ( *card_net_save_jmp[] )() = {
		card_net_free_ck, card_over_ask, card_net_save_go,
	} ;

	card_net_save_jmp[Sys->cnt_7]( no, flag ) ;
}

static void card_net_free_ck( int no, Sint8 flag )
{
	int rc ;

	vm_port_ck() ;
	if( card_unit == -1 ) return ;
	if( flag ) rc = vms_check_free_4() ;
	else rc = vms_check_free_6() ;
	if( !card_unit_ck( no ) ){
		Sys->cnt_4 = 6 ;
		card_msg_no = 2 ;
	}else if( rc & ( 1 << no ) ){
		Sys->cnt_6 = 0 ;
		if( flag ) rc = vms_check_upl_file() ;
		else rc = vms_check_net_file() ;
		if( flag ){
			if( !( rc & ( 1 << no ) ) ){
				Sys->cnt_7 += 2 ;
				mc_w.result = -1 ;
			}else{
				Sys->cnt_7 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}
		}else{
			if( !( rc & ( 1 << no ) ) ) card_net_new() ;
			Sys->cnt_7 += 2 ;
			mc_w.result = -1 ;
		}
	}else{
		if( flag ) rc = vms_check_upl_file() ;
		else rc = vms_check_net_file() ;
		if( rc & ( 1 << no ) ){
			Sys->cnt_7 ++ ;
			mc_yn_f = 1 ;
			mc_card_yn_set() ;
		}else{
			Sys->cnt_4 = 6 ;
			card_msg_no = 17 ;
		}
	}
}

static void card_net_save_go( int no, Sint8 flag )
{
	int rc ;

	card_msg_no = 28 ;
	if( flag ) rc = vms_upl_save( no ) ;
	else rc = vms_net_save( no ) ;
	if( rc == -1 ) return ;
	if( rc == 0 ){
		Sys->cnt_4 = 8 ;
		if( mc_w.result < 0 ) mc_w.result = 1 ;
	} else {
		Sys->cnt_4 = 6 ;
		card_msg_no = 25 ;
	}
}

/* the cards in the ports looked at again */
static void vm_port_ck( void )
{
	card_unit = vms_check_unit() ;
}

/* a work shown while its card is in */
static void vm_disp_ck( PLAYER_WORK *w )
{
	if( card_unit & ( 1 << card_unit_tbl[MENU_WK( w )->sub] ) ) w->in_screen = 1 ;
	else w->in_screen = 0 ;
}

/* the port moved to the next one with a card in the socket chosen */
static void card_port_move( Sint16 add )
{
	Sint8 old ;
	Sint8 i ;

	old = mc_w.port ;
	for( i = 0 ; i < 4 ; i ++ ){
		mc_w.port += add ;
		mc_w.port &= 3 ;
		if( vm_ok_ck() ) break ;
	}
	if( mc_w.port != old ) cs_snd_cur2( 0 ) ;
}

/* 1 when the card chosen is in */
static int vm_ok_ck( void )
{
	Sint8 n ;

	n = mc_w.slot * 4 + mc_w.port ;
	if( card_unit & ( 1 << card_unit_tbl[n] ) ) return 1 ;
	return 0 ;
}

/* 1 when card no is in */
static int card_unit_ck( int no )
{
	if( card_unit & ( 1 << no ) ) return 1 ;
	return 0 ;
}

/* the first port with a card in the socket chosen, unless the card chosen is in; 0 with none */
static int card_slot_find( void )
{
	Sint8 i, n ;

	if( vm_ok_ck() ) return 1 ;
	if( mc_w.slot ){
		if( !( card_unit & 0xaa ) ) return 0 ;
	}else if( !( card_unit & 0x55 ) ) return 0 ;
	n = mc_w.slot * 4 ;
	for( i = n ; i < n + 4 ; i ++ ){
		if( card_unit & ( 1 << card_unit_tbl[i] ) ){
			mc_w.port = i - mc_w.slot * 4 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the message's two lines, centred; with the card chosen's date, or the blocks a file needs */
static void mc_mes_disp( void )
{
	char **mes ;
	char str[80] ;
	Float x ;
	int n ;

	if( !mc_mes_on ) return ;
	mes = card_msg_tbl[card_msg_no] ;
	strcpy( str, mes[0] ) ;
	switch( card_msg_no ){
	case 3:
	case 16:
	case 22:
	case 34:
		x = 320.0f - ( int )strlen( str ) / 2 * 10.0f ;
		gfDisp_yu( x, 350.0f, FONT_WHITE, str ) ;
		if( Sys->cs_mode_flag == HOME_NETWORK ) break ;
		if( vms_port_sys_ck( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) <= 0 ) break ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - ( int )strlen( str ) / 2 * 10.0f ;
		gfDisp_yu( x, 378.0f, FONT_WHITE, str ) ;
		n = card_date.year ;
		sprintf( str, "%4d", n ) ;
		gfDisp_yu( x, 378.0f, FONT_WHITE, str ) ;
		n = card_date.month ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x + 80.0f, 378.0f, FONT_WHITE, str ) ;
		n = card_date.day ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x + 146.66667f, 378.0f, FONT_WHITE, str ) ;
		n = card_date.hour ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x + 213.33333f, 378.0f, FONT_WHITE, str ) ;
		gfDisp_yu( x + 240.0f, 378.0f, FONT_WHITE, ":" ) ;
		n = card_date.minute ;
		if( n < 10 ){
			sprintf( str, "%1d", 0 ) ;
			gfDisp_yu( x + 253.33333f, 378.0f, FONT_WHITE, str ) ;
			sprintf( str, "%1d", n ) ;
			gfDisp_yu( x + 266.66666f, 378.0f, FONT_WHITE, str ) ;
		}else{
			sprintf( str, "%2d", n ) ;
			gfDisp_yu( x + 253.33333f, 378.0f, FONT_WHITE, str ) ;
		}
		break ;
	case 18:
	case 24:
	case 36:
		x = 320 - ( int )strlen( str ) / 2 * 10 ;
		gfDisp_yu( x, 350.0f, FONT_WHITE, str ) ;
		switch( mc_w.mode & CARD_FILE ){
		case CARD_SYS:
		case CARD_COL:
		case 0x30:
		case 0x50:
		case CARD_GROOVE:
			sprintf( str, "%2d", 12 ) ;
			break ;
		case CARD_REPLAY:
			sprintf( str, "%2d", 30 ) ;
			break ;
		case CARD_NET:
			sprintf( str, "%2d", 9 ) ;
			break ;
		case CARD_UPLOAD:
			sprintf( str, "%2d", 4 ) ;
			break ;
		}
		gfDisp_yu( x + 180.0f, 350.0f, FONT_YELLOW, str ) ;
		strcpy( str, mes[1] ) ;
		gfDisp_yu( 320 - ( int )strlen( str ) / 2 * 10, 378.0f, FONT_WHITE, str ) ;
		break ;
	default:
		x = 320 - ( int )strlen( str ) / 2 * 10 ;
		gfDisp_yu( x, 350.0f, FONT_WHITE, str ) ;
		strcpy( str, mes[1] ) ;
		x = 320 - ( int )strlen( str ) / 2 * 10 ;
		gfDisp_yu( x, 378.0f, FONT_WHITE, str ) ;
		break ;
	}
}

/* the card's work started */
void memory_card_move_init( void )
{
	Sys->cnt_4 = 0 ;
	Sys->cnt_5 = 0 ;
	Sys->cnt_6 = 0 ;
	Sys->cnt_7 = 0 ;
}

/* and the auto save's, with no message */
void netfile_save_sub_init( void )
{
	Sys->cnt_4 = 0 ;
	Sys->cnt_5 = 0 ;
	Sys->cnt_6 = 0 ;
	Sys->cnt_7 = 0 ;
	card_msg_no = 0 ;
}

/* the auto save of the network file, to the card of a socket and port; run each frame, 1 once
   saved, -1 with no card and -2 when it failed */
int netfile_save_sub( Sint8 slot, Sint8 port )
{
	int no ;

	mc_w.mode = CARD_NET | CARD_SAVE ;
	no = card_unit_tbl[slot * 4 + port] ;
	return netfile_save_common( no, 0 ) ;
}

/* and of the system file */
int card_sys_auto( Sint8 slot, Sint8 port )
{
	int no ;

	mc_w.mode = CARD_SYS | CARD_SAVE ;
	no = card_unit_tbl[slot * 4 + port] ;
	return netfile_save_common( no, 1 ) ;
}

static int netfile_save_common( int no, Sint8 flag )
{
	int ret ;
	int rc ;

	ret = 0 ;
	vm_port_ck() ;
	switch( Sys->cnt_4 ){
	case 0:
		if( card_unit == -1 ) break ;
		if( flag ) rc = vms_port_sys_ck( no ) ;
		else rc = vms_port_net_ck( no ) ;
		if( !card_unit_ck( no ) ){
			if( flag ) card_msg_no = 121 ;
			else card_msg_no = 44 ;
			Sys->cnt_4 = 5 ;
			tk_disp_dialog( card_msg_no ) ;
		}else if( rc > 0 ){
			Sys->cnt_4 = 3 ;
			Sys->cnt_6 = 32 ;
			if( flag ) card_msg_no = 34 ;
			else card_msg_no = 49 ;
			tk_disp_dialog( card_msg_no ) ;
		}else{
			if( flag ) rc = vms_check_free_12() ;
			else rc = vms_check_free_6() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_4 = 3 ;
				Sys->cnt_6 = 32 ;
				if( flag ) card_msg_no = 34 ;
				else{
					card_msg_no = 49 ;
					card_net_new() ;
				}
				tk_disp_dialog( card_msg_no ) ;
			}else{
				if( flag ) card_msg_no = 120 ;
				else card_msg_no = 45 ;
				Sys->cnt_4 = 5 ;
				tk_disp_dialog( card_msg_no ) ;
			}
		}
		break ;
	case 1:
	case 2:
	case 3:
		if( Sys->cnt_6 > 0 ){
			Sys->cnt_6 -- ;
			break ;
		}
		Sys->cnt_6 = 0 ;
		if( flag ) rc = vms_sys_save( no ) ;
		else rc = vms_net_save( no ) ;
		if( rc == -1 ) break ;
		else {
			Sys->cnt_6 = 12 ;
			tk_erase_dialog( card_msg_no ) ;
			Sys->cnt_4 = 4 ;
			if( rc == 0 ) card_msg_no = 50 ;
			else card_msg_no = 35 ;
			break ;
		}
	case 4:
		if( Sys->cnt_6 <= 0 ){
			Sys->cnt_4 = 6 ;
			tk_disp_dialog( card_msg_no ) ;
			break ;
		}
		Sys->cnt_6 -- ;
		break ;
	case 5:
	case 6:
		Sys->cnt_5 ++ ;
		if( Sys->cnt_5 > 180 ) Sys->cnt_4 = 7 ;
		break ;
	case 7:
		Sys->cnt_4 = 8 ;
		tk_erase_dialog( card_msg_no ) ;
		Sys->cnt_6 = 12 ;
		break ;
	case 8:
		Sys->cnt_6 -- ;
		if( Sys->cnt_6 > 0 ) break ;
		switch( card_msg_no ){
		case 44:
		case 121:
			ret = -1 ;
			break ;
		case 50:
			ret = 1 ;
			break ;
		default:
			ret = -2 ;
			break ;
		}
		netfile_save_sub_init() ;
		break ;
	}
	return ret ;
}

/* a new network file: the rivals and its records cleared */
static void card_net_new( void )
{
	Sint8 i ;

	memset( CS_net_Tomodachi, 0, sizeof( CS_net_Tomodachi ) ) ;
	memset( CS_net_BlackList, 0, sizeof( CS_net_BlackList ) ) ;
	memset( CS_net_BlackList2, 0, sizeof( CS_net_BlackList2 ) ) ;
	CS_tone_pulse = 0 ;
	CS_outside_flag = 0 ;
	for( i = 0 ; i < 16 ; i ++ ) CS_outside_number[i] = 0 ;
}

static void mc_card_move( PLAYER_WORK *w )
{
	static void ( *card_obj_jmp[] )( PLAYER_WORK *w ) = {
		mc_card_move_0000, mc_card_move_0001, mc_card_move_0002, mc_card_move_0003, mc_card_move_0004, mc_card_move_0005, mc_card_move_0006, mc_card_move_0007,
	} ;

	card_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* a card's mark, shown while it is in: lit while it is chosen */
static void mc_card_move_0000( PLAYER_WORK *w )
{
	int sel ;

	vm_disp_ck( w ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		sel = vm_col_set( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* 1, lit, when the work's card (unk_01, 0xff none) is the one chosen */
static int vm_col_set( PLAYER_WORK *w )
{
	Sint16 n ;

	if( MENU_WK( w )->sub == 0xff ) return 0 ;
	if( card_sel_end ) n = 99 ;
	else if( mc_w.slot ) n = mc_w.port + 4 ;
	else n = mc_w.port ;
	if( MENU_WK( w )->sub == n ){
		w->col = op_argb_tbl[0] ;
		return 1 ;
	}
	w->col = op_argb_tbl[5] ;
	return 0 ;
}

/* a part that stays */
static void mc_card_move_0001( PLAYER_WORK *w )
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

/* a socket's name, lit while it is chosen */
static void mc_card_move_0002( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->sub == mc_w.slot ) w->col = op_argb_tbl[0] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row of the page, lit under the cursor once it has rested six frames */
static void mc_card_move_0003( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		if( MENU_WK( w )->sub == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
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
		if( MENU_WK( w )->sub == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* an auto save choice's colour: flashing when it is set and under the cursor */
static void mc_card_move_0004_sub( PLAYER_WORK *w )
{
	if( MENU_WK( w )->sub == Sys->cnt_2 ){
		if( MENU_WK( w )->item == card_auto ) op_item_flash_sub( w ) ;
		else w->col = op_argb_tbl[10] ;
	}else if( MENU_WK( w )->item == card_auto ) w->col = op_argb_tbl[8] ;
	else w->col = op_argb_tbl[5] ;
}

/* the auto save's on and off */
static void mc_card_move_0004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		w->routine_1 = 0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no != Sys->cnt_2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->no = Sys->cnt_2 ;
			break ;
		}
		mc_card_move_0004_sub( w ) ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		mc_card_move_0004_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's cursor */
static void mc_card_move_0005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
		w->col = op_argb_tbl[1] ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		w->pos.y = -( Sys->cnt_2 * 250 ) ;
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
		w->pos.y = -( Sys->cnt_2 * 250 ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's mark: it flies in turning to its row, then turns there */
static void mc_card_move_0006( PLAYER_WORK *w )
{
	static Float pos_tbl[4][2] = { { -300.0f, 346.0f }, { -300.0f, 110.0f }, { -700.0f, -126.0f }, { -180.0f, -362.0f } } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y | OBJ_FADE ;
		w->col = op_argb_tbl[2] ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = pos_tbl[Sys->cnt_2][0] ;
		w->spd.y = pos_tbl[Sys->cnt_2][1] ;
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
		w->pos.x = pos_tbl[Sys->cnt_2][0] ;
		w->pos.y = pos_tbl[Sys->cnt_2][1] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the yes and no, while there is a question */
static void mc_card_move_0007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( op_dead_check( w ) ) break ;
		if( mc_yn_f < 0 ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			break ;
		}
		yes_no_disp_yu( mc_yn_f, 378 ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's works */
static void mc_card_set00( void )
{
	static CARD_OBJ_DATA card_obj_tbl[8] = {
		{ 5, 3, 0, 0 }, { 6, 3, 1, 0 }, { 7, 3, 2, 0 }, { 11, 3, 3, 0 }, { 8, 4, 2, 0 }, { 10, 4, 2, 1 },
		{ 0, 5, 0, 0 }, { 1, 6, 0, 1 },
	} ;
	PLAYER_WORK *w ;
	CARD_OBJ_DATA *p ;
	Sint8 i ;

	i = 0 ;
	p = card_obj_tbl ;
	while( i < sizeof( card_obj_tbl ) / sizeof( card_obj_tbl[0] ) ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = mc_card_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = p->model ;
		MENU_WK( w )->type = p->kind ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->sub = p->row ;
		MENU_WK( w )->item = p->no ;
		w->col = op_argb_tbl[0] ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		i ++, p ++ ;
	}
	option_bg_set( 12 ) ;
}

/* the card's screen's works: the eight cards' marks, the sockets, the title of a load or a save */
static void mc_card_set01( Sint8 load )
{
	static CARD_OBJ_DATA card_slot_tbl[21] = {
		{ 4, 1, 0, 0 }, { 9, 0, 0, 0 }, { 9, 0, 1, 1 }, { 9, 0, 2, 2 }, { 9, 0, 3, 3 }, { 9, 0, 4, 4 },
		{ 9, 0, 5, 5 }, { 9, 0, 6, 6 }, { 9, 0, 7, 7 }, { 5, 2, 0, 0 }, { 6, 2, 1, 0 }, { 7, 2, 0, 0 },
		{ 8, 2, 1, 0 }, { 10, 0, 0, 0 }, { 11, 0, 1, 0 }, { 12, 0, 2, 0 }, { 13, 0, 3, 0 }, { 10, 0, 4, 8 },
		{ 11, 0, 5, 8 }, { 12, 0, 6, 8 }, { 13, 0, 7, 8 },
	} ;
	static CARD_OBJ_DATA card_title_tbl[2] = { { 2, 1, 0, 0 }, { 16, 1, 0, 0 } } ;
	static VEC3 card_pos_tbl[9] = {
		{ 0.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 0.0f }, { 600.0f, 0.0f, 0.0f },
		{ 0.0f, -307.0f, 0.0f }, { 200.0f, -307.0f, 0.0f }, { 400.0f, -307.0f, 0.0f }, { 600.0f, -307.0f, 0.0f },
		{ 0.0f, -304.0f, 0.0f },
	} ;
	PLAYER_WORK *w ;
	CARD_OBJ_DATA *p ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( card_slot_tbl ) / sizeof( card_slot_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = mc_card_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = ( p = &card_slot_tbl[i] )->model ;
		MENU_WK( w )->type = p->kind ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->sub = p->row ;
		w->col = op_argb_tbl[0] ;
		w->pos = card_pos_tbl[p->no] ;
		w->rot = op_p3_tbl[1] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	/* the cursor: i is the loop's end here, so it is always lit */
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = mc_card_move ;
	w->draw_type = OBJ_POS | OBJ_FADE ;
	w->in_screen = 0 ;
	w->rate_x = 0 ;
	MENU_WK( w )->type = 1 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->sub = 0 ;
	if( i ) w->col = op_argb_tbl[7] ;
	else{
		w->col = op_argb_tbl[9] ;
		w->draw_type |= OBJ_TRNSL ;
	}
	w->pos = card_pos_tbl[0] ;
	w->rot = op_p3_tbl[1] ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = mc_card_move ;
	w->draw_type = OBJ_POS | OBJ_FADE ;
	w->in_screen = 0 ;
	MENU_WK( w )->type = 1 ;
	w->rate_x = 3 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	w->col = op_argb_tbl[4] ;
	w->pos = op_p3_tbl[0] ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = mc_card_move ;
	w->draw_type = OBJ_POS | OBJ_FADE ;
	w->in_screen = 0 ;
	w->rate_x = ( p = &card_title_tbl[load] )->model ;
	MENU_WK( w )->type = p->kind ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->sub = p->row ;
	w->col = op_argb_tbl[0] ;
	w->pos = op_p3_tbl[p->no] ;
	w->rot = op_p3_tbl[1] ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	sel_item00_set() ;
	option_bg_set( 17 ) ;
}

/* the yes and no's work */
static void mc_card_yn_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = mc_card_move ;
	w->draw_type = 0 ;
	w->in_screen = 0 ;
	MENU_WK( w )->type = 7 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
}

/* the save as the options are left, with the secrets newly opened told first: Sys->r_no_6 the
   step; 0 once done */
int AutoSave( void )
{
	static int ( *auto_save_jmp[] )( void ) = {
		auto_save00, auto_save01, auto_save02, auto_save03, auto_save04, auto_save05, auto_save06,
		auto_save07, auto_save08, auto_save09, auto_save0a, auto_save0b, auto_save10,
	} ;

	int ret ;

	ret = auto_save_jmp[Sys->r_no_6]() ;
	return ret ;
}

/* a secret told until a button is pressed, then the next one; then the save if the auto save is on */
static int auto_save10( void )
{
	int i ;
	Uint16 sw ;

	auto_mes_disp( card_secret_no + 8 ) ;
	if( !Sys->cnt_0 ){
		if( Sys->new_open ){
			Sys->cnt_0 = 600 ;
			for( i = 0 ; i < 5 ; i ++ ){
				if( Sys->new_open & 1 << i ){
					card_secret_no = i ;
					Sys->new_open &= ~( 1 << i ) ;
					break ;
				}
			}
		}else if( CS_Option_Work.auto_save_flag == 0 ){
			Sys->vm_busy_flag = 0 ;
			return 0 ;
		}else Sys->r_no_6 = 1 ;
	}else{
		sw = 0 ;
		if( Sys->cs_player_flag & 1 ) sw = Psw[0].on & KEY_BUTTON ;
		if( Sys->cs_player_flag & 2 ) sw = Psw[1].on & KEY_BUTTON ;
		if( sw ) Sys->cnt_0 = 0 ;
		else Sys->cnt_0 -- ;
	}
	auto_save_window() ;
	return 1 ;
}

/* the secrets newly opened set in the options, and the first one told; or the save started */
static int auto_save00( void )
{
	int i ;

	Sys->vm_busy_flag = 1 ;
	if( Sys->new_open ){
		Sys->r_no_6 = 12 ;
		Sys->cnt_0 = 600 ;
		card_secret_no = 0 ;
		if( Sys->new_open & 1 ){
			CS_Option_Work.secret_flag = 1 ;
			CS_Option_Work.secret_stage |= 1 ;
			CS_Option_Work.edit_groove_flag = 1 ;
		}
		if( Sys->new_open & 2 ){
			chr_open_bit[1] |= 1 << ( Sys->last_enemy - 32 ) ;
			CS_Option_Work.secret_stage |= 2 ;
		}
		if( Sys->new_open & 4 ) CS_Option_Work.code_open = 1 ;
		if( Sys->new_open & 8 ) CS_Option_Work.side_open = 1 ;
		if( Sys->new_open & 16 ) CS_Option_Work.point_free = 1 ;
		for( i = 0 ; i < 5 ; i ++ ){
			if( Sys->new_open & 1 << i ){
				card_secret_no = i ;
				Sys->new_open &= ~( 1 << i ) ;
				break ;
			}
		}
	}else{
		if( CS_Option_Work.auto_save_flag == 0 ){
			Sys->vm_busy_flag = 0 ;
			return 0 ;
		}
		Sys->r_no_6 = 1 ;
	}
	nfInit( 0 ) ;
	return 1 ;
}

/* the card used looked at for the system file */
static int auto_save01( void )
{
	int rc ;

	rc = vms_port_sys_ck( Sys->auto_drive ) ;
	if( rc != -1 ){
		if( rc ){
			if( Sys->auto_load_ok && !Sys->auto_check_out ){
				Sys->r_no_6 = 6 ;
			}else{
				Sys->r_no_6 = 2 ;
				Sys->cnt_1 = 1 ;
			}
		}else{
			Sys->auto_load_ok = 0 ;
			Sys->auto_check_out = 0 ;
			Sys->r_no_6 = 3 ;
			Sys->cnt_1 = 1 ;
		}
	}
	auto_save_window() ;
	return 1 ;
}

/* the question: the file written over or not (Sys->cnt_1 0 yes, 1 no) */
static int auto_save02( void )
{
	int yes, no ;
	Uint16 sw ;

	Sys->vm_busy_flag = 0 ;
	sw = Psw[0].repeat | Psw[1].repeat | Psw[0].on | Psw[1].on ;
	if( joy_ok_ck() ){
		if( Sys->cnt_1 == 0 ){
			Sys->r_no_6 = 6 ;
			Sys->vm_busy_flag = 1 ;
		}else{
			Sys->r_no_6 = 10 ;
			Sys->cnt_0 = 60 ;
			Sys->vm_busy_flag = 0 ;
		}
	}else if( joy_cancel_ck() ){
		Sys->cnt_1 = 1 ;
	}else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
		Sys->cnt_1 ^= 1 ;
	}
	auto_mes_disp( 0x80 ) ;
	auto_mes_disp( 2 ) ;
	if( !Sys->cnt_1 ){
		yes = 17 ;
		no = 20 ;
	}else{
		yes = 20 ;
		no = 17 ;
	}
	GTrPrint( 0x13b, 0xf8, 16, "/" ) ;
	GTrPrint( 0x10e, 0xf8, yes, "YES" ) ;
	GTrPrint( 0x14a, 0xf8, no, "NO" ) ;
	auto_save_window() ;
	return 1 ;
}

/* no system file there: the first card with one used */
static int auto_save03( void )
{
	int rc ;
	int i ;

	if( ( rc = vms_check_sys_file() ) != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( rc >> i & 1 ) break ;
			}
			Sys->auto_drive = i ;
			Sys->r_no_6 = 2 ;
			Sys->cnt_1 = 1 ;
		}else Sys->r_no_6 = 4 ;
	}
	auto_save_window() ;
	return 1 ;
}

/* none with one: the first card in */
static int auto_save04( void )
{
	int rc ;
	int i ;

	rc = vms_check_unit() ;
	if( rc != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( rc >> i & 1 ) break ;
			}
			Sys->auto_drive = i ;
			Sys->r_no_6 = 5 ;
			Sys->cnt_1 = 1 ;
		}else{
			Sys->auto_drive = 0 ;
			Sys->cnt_0 = 60 ;
			Sys->r_no_6 = 9 ;
			Sys->vm_busy_flag = 0 ;
		}
	}
	auto_save_window() ;
	return 1 ;
}

/* the card checked for room */
static int auto_save05( void )
{
	int rc ;
	int i ;

	rc = vms_check_free_12() ;
	if( rc != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( rc >> i & 1 ) break ;
			}
			if( Sys->auto_drive == i ) Sys->r_no_6 = 6 ;
			else Sys->r_no_6 = 7 ;
		}else Sys->r_no_6 = 7 ;
	}
	auto_save_window() ;
	return 1 ;
}

/* the system file written */
static int auto_save06( void )
{
	int rc ;

	auto_mes_disp( 1 ) ;
	if( ( rc = vms_sys_save( Sys->auto_drive ) ) != -1 ){
		if( rc == 0 ){
			Sys->r_no_6 = 11 ;
			Sys->cnt_0 = 60 ;
		}else{
			Sys->cnt_0 = 60 ;
			Sys->r_no_6 = 8 ;
			Sys->vm_busy_flag = 0 ;
		}
	}
	auto_save_window() ;
	return 1 ;
}

/* no room: the auto save turned off */
static int auto_save07( void )
{
	auto_mes_disp( 3 ) ;
	if( !Sys->cnt_0 || joy_ok_ck() || joy_cancel_ck() ){
		CS_Option_Work.auto_save_flag = 0 ;
		Sys->r_no_6 = 8 ;
		Sys->vm_busy_flag = 0 ;
	}else Sys->cnt_0 -- ;
	auto_save_window() ;
	return 1 ;
}

/* the save failed */
static int auto_save08( void )
{
	auto_mes_disp( 4 ) ;
	if( joy_ok_ck() || joy_cancel_ck() ){
		CS_Option_Work.auto_save_flag = 0 ;
		Sys->vm_busy_flag = 0 ;
		return 0 ;
	}
	auto_save_window() ;
	return 1 ;
}

/* the card was pulled out */
static int auto_save09( void )
{
	auto_mes_disp( 7 ) ;
	if( !Sys->cnt_0 || joy_ok_ck() || joy_cancel_ck() ){
		CS_Option_Work.auto_save_flag = 0 ;
		Sys->vm_busy_flag = 0 ;
		return 0 ;
	} else Sys->cnt_0 -- ;
	auto_save_window() ;
	return 1 ;
}

/* not written over: the auto save turned off */
static int auto_save0a( void )
{
	auto_mes_disp( 5 ) ;
	if( joy_ok_ck() || joy_cancel_ck() ){
		CS_Option_Work.auto_save_flag = 0 ;
		Sys->vm_busy_flag = 0 ;
		return 0 ;
	}
	auto_save_window() ;
	return 1 ;
}

/* saved */
static int auto_save0b( void )
{
	auto_mes_disp( 6 ) ;
	if( !Sys->cnt_0 || joy_ok_ck() || joy_cancel_ck() ){
		Sys->auto_load_ok = 1 ;
		Sys->auto_check_out = 0 ;
		Sys->vm_busy_flag = 0 ;
		return 0 ;
	}else{
		Sys->cnt_0 -- ;
		auto_save_window() ;
		return 1 ;
	}
}

/* half a line's width on the screen */
static Float card_str_w( char *str )
{
	int n ;
	int i ;
	Float w ;

	n = strlen( str ) ;
	w = 0.0f ;
	for( i = 0 ; i < n ; i ++ ){
		if( font_han_ck( str[i] ) ) w += 13.333333f ;
		else{
			w += 20.0f ;
			i ++ ;
		}
	}
	return w / 2.0f ;
}

/* message no of card_info_tbl, its lines centred in the box; 0x80 the card's line alone, lower.
   The secrets' (8 on) have their names coloured over the blanks left for them. */
static void auto_mes_disp( Uint8 no )
{
	char **mes ;
	char str[80] ;
	Float x ;
	Float y ;
	int i ;
	char *s ;	/* the buffer again, for a second line's width */

	mes = card_info_tbl[no & 127] ;
	y = 178.0f - card_info_lines[no & 127] / 4.0f * 28.0f ;
	switch( no ){
	case 0x80:
		y += 56.0f ;
		goto port ;	/* the card's line alone, lower */
	case 1:
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[1] ;
		i = 0 ;
		while( i < card_info_lines[1] ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
			i ++ ;
		}
	case 0:
	port:
		mes = card_info_tbl[0] ;
		y += 56.0f ;
		strcpy( str, mes[0] ) ;
		font_col_set( FONT_WHITE ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y, 11.91f, str ) ;
		switch( Sys->auto_drive >> 1 ){
		case 0:
			strcpy( str, "Ａ－" ) ;
			break ;
		case 1:
			strcpy( str, "Ｂ－" ) ;
			break ;
		case 2:
			strcpy( str, "Ｃ－" ) ;
			break ;
		case 3:
			strcpy( str, "Ｄ－" ) ;
			break ;
		}
		if( Sys->auto_drive & 1 ) strcat( str, "２" ) ;
		else strcat( str, "１" ) ;
		font_col_set( FONT_YELLOW ) ;
		font_print( x + 60.0f, y, 11.91f, str ) ;
		break ;
	case 3:
		font_col_set( FONT_YELLOW ) ;
		strcpy( str, "１２" ) ;
		font_print( 160.0f, y + 28.0f, 11.91f, str ) ;
		font_col_set( FONT_WHITE ) ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 7:
		font_col_set( FONT_WHITE ) ;
		strcpy( str, mes[0] ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y, 11.91f, str ) ;
		switch( Sys->auto_drive >> 1 ){
		case 0:
			strcpy( str, "Ａ－" ) ;
			break ;
		case 1:
			strcpy( str, "Ｂ－" ) ;
			break ;
		case 2:
			strcpy( str, "Ｃ－" ) ;
			break ;
		case 3:
			strcpy( str, "Ｄ－" ) ;
			break ;
		}
		if( Sys->auto_drive & 1 ) strcat( str, "２" ) ;
		else strcat( str, "１" ) ;
		font_col_set( FONT_YELLOW ) ;
		font_print( x + 60.0f, y, 11.91f, str ) ;
		y += 28.0f ;
		font_col_set( FONT_WHITE ) ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y, 11.91f, str ) ;
		break ;
	case 8:
		font_col_set( FONT_RED ) ;
		y += 28.0f ;
		mes = card_info_tbl[8] ;
		strcpy( str, mes[0] ) ;
		x = 320.0f - card_str_w( s = str ) ;
		font_print( x, y, 11.91f, "GROOVE EDIT MODE" ) ;
		strcpy( str, mes[3] ) ;
		x = 320.0f - card_str_w( s ) ;
		font_print( x, y + 84.0f, 11.91f, "EX.GROOVE" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[8] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 9:
		y += 48.0f ;
		font_col_set( FONT_RED ) ;
		mes = card_info_tbl[9] ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - card_str_w( str ) ;
		if( Sys->last_enemy == PL_SHIN_GOUKI ) font_print( x, y + 28.0f, 11.91f, "Ｓ．ＧＯＵＫＩ" ) ;
		else font_print( x, y + 28.0f, 11.91f, "Ｇ．ＲＵＧＡＬ" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[9] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 10:
		font_col_set( FONT_RED ) ;
		y += 28.0f ;
		mes = card_info_tbl[10] ;
		strcpy( str, mes[0] ) ;
		x = 320.0f - card_str_w( s = str ) ;
		font_print( x, y, 11.91f, "ＢＯＳＳ ＢＡＴＴＬＥ" ) ;
		strcpy( str, mes[3] ) ;
		x = 320.0f - card_str_w( s ) ;
		font_print( x, y + 84.0f, 11.91f, "ＸボタンとＹボタン" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[10] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 11:
		y += 24.0f ;
		font_col_set( FONT_RED ) ;
		mes = card_info_tbl[11] ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y + 28.0f, 11.91f, "ＥＸＴＲＡ ＯＰＴＩＯＮ" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[11] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 12:
		y += 56.0f ;
		font_col_set( FONT_RED ) ;
		mes = card_info_tbl[12] ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y, 11.91f, "ＧＲＯＯＶＥ ＥＤＩＴ ＭＯＤＥ" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[12] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	default:
		font_col_set( FONT_WHITE ) ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	}
}

/* the save started */
void AutoSaveInit( void )
{
	Sys->r_no_6 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_0 = 0 ;	/* cleared twice */
}

/* the messages' box */
static void auto_save_window( void )
{
	NLVERTEX01 vt[2] ;

	vt[0].x = 98.0f ;
	vt[0].y = 98.0f ;
	vt[1].x = 542.0f ;
	vt[1].y = 382.0f ;
	vt[0].z = vt[1].z = 11.92f ;
	vt[0].col = vt[1].col = 0xff000000 ;
	win_box_disp( vt ) ;
	vt[0].x = 96.0f ;
	vt[0].y = 96.0f ;
	vt[1].x = 544.0f ;
	vt[1].y = 384.0f ;
	vt[0].z = vt[1].z = 11.93f ;
	vt[0].col = vt[1].col = 0xffffffff ;
	win_box_disp( vt ) ;
}

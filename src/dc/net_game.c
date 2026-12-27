/* The network game's steps, from the log-in to the tournament: the log-in (the lobby's state cleared,
   the server's reply and news, its files taken and saved); the lobby (the server's menus, the entries
   on the memory card made, changed and erased, the files taken and checked, the match made with a
   rival); the settings' later steps and the network game's menu; mode 1's menu of games; mode 2's list
   of rooms, ten to a page; mode 9, in the room chosen; then mode 3 after its first step, modes 4 to 6
   and 14 to 20, each set up as it is entered, the fight's calls, the lists of names, the entries and
   the tournament (its lobby, the gallery and the draw shown a page at a time), the line to the other
   side lost, the way out of the network game, the timers and the line watched each frame; and the
   server's commands, read from the socket, sent to it, and answered. */
#include "dc.h"
#include "shinobi.h"
#include "font.h"
#include "scr.h"
#include "system.h"
#include "work.h"
#include "key.h"

#define NET_FILE_BUFF	( ( Uint8 * )RAM_ADRS( 0x0C510000 ) )	/* where a file from the server is kept */

extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
extern void *memset( void *s, int c, unsigned long n ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern char *strncpy( char *s1, const char *s2, unsigned long n ) ;
extern int strncmp( const char *s1, const char *s2, unsigned long n ) ;
extern char *strstr( const char *s1, const char *s2 ) ;
extern int sprintf( char *s, const char *fmt, ... ) ;
extern void sdStreamStopN( void ) ;
extern void bg_set( int no ) ;	/* the background colour, by number */
extern void sdStrVolumeSetN( Uint8 vol ) ;	/* the song's volume */
extern Sint32 ppp_close( void ) ;
extern Sint32 modem_finish( void ) ;
extern int sock_close( int s ) ;	/* the socket closed */
extern void get_net_vsconf( void *data ) ;
extern void net_rule_set( void *data ) ;
extern void ReBattle_Max_Set( void ) ;

/* the network library's sockets */
typedef struct fd_set {
	Uint32	fds_bits[8];
} fd_set;

struct timeval {
	long	tv_sec;
	long	tv_usec;
};

extern void bzero( void *s, int n ) ;
extern int select( int n, fd_set *rd, fd_set *wr, fd_set *ex, struct timeval *tm ) ;
extern int sock_read( int s, void *buf, int n ) ;
extern int sock_write( int s, void *buf, int n ) ;

/* the network game's other modules */
extern void net_char_load( Uint8 no ) ;
extern void nwInit_ProgressBar( Uint8 steps ) ;
extern void nwAdd_ProgressBar( void ) ;
extern void nwSetMax_ProgressBar( void ) ;
extern void nwSetEff_CapcomInfomation( void ) ;
extern void nwSetEff_RankUpDown( Uint8 flag ) ;
extern void tk_dcon_junle_sel( void ) ;
extern void tk_dcon_in_junle( void ) ;
extern void net_vs_room_obj_init( void ) ;
extern void net_vs_room_obj( void ) ;
extern void net_vs_room_set( void ) ;
extern void search_init( void ) ;
extern void search_move( void ) ;
extern Sint32 message_move( void ) ;
extern void nwSetEff_AutoFight( int mode, Sint8 *p ) ;
extern void tk_disp_dialog5( Sint8 *p ) ;
extern void vs_char_set( void ) ;
extern void Set_DispPrivateStatus( void ) ;
extern void tk_tournament_entrance( void ) ;
extern void tk_tournament_lobby( void ) ;
extern void tk_tournament_gallery( void ) ;
extern void set_tournament( void ) ;
extern void set_rest_time( void ) ;
extern Sint32 nwSetMenu_Invitation( NET_FILE *file ) ;
extern Sint32 Calc_DownloadChecksum( Uint8 *data ) ;
extern void dummy_fade_in( Uint32 col, int a, int time ) ;
extern void dummy_fade_out( Uint32 col, int a, int time ) ;
extern Sint8 tk_lever_ck( void *p, Uint8 a, int b ) ;
extern Sint8 tk_ns_lever_ck( Sint8 *p, int a, int b ) ;
extern Sint32 tk_lever_ck4( Sint8 *p, Uint8 max, Uint8 mode, Sint8 *shut ) ;
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 tk_sw_CANCEL_ck( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Dcon_Work_Init( void ) ;
extern void CpSnd_BGM_fade_out( int a, int b ) ;
extern void CpSnd_BGM_fade_out2( int a, int b ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kbd_exit( void ) ;
extern Sint32 kb_input_ck( void ) ;
extern void kb_input_init( int a, int b, char *str, int c, int d ) ;
extern Sint32 kb_input_sub( void ) ;
extern Sint32 check_chat_kinsoku( char *str ) ;
extern void nwInit_UserProfile( void ) ;
extern void nwSetChar_RulesAndRegulation( NET_FILE *file ) ;
extern void chat_msg_add( char *a, char *b, char *c, Uint8 d, Uint8 e, Uint8 f, Uint8 g ) ;
extern void chat_msg_clean( void ) ;
extern void chat_msg_disp( void ) ;
extern void data_init_1line( void ) ;
extern void data_set_1line( void ) ;
extern void change_cm_disp( void ) ;
extern void set_net_vsconf( void *data ) ;
extern void net_rule_default( void *data ) ;
extern void net_patch_start( void ) ;

extern const char net_version[] ;	/* the game's version */
extern const char *sys_version ;	/* the game's version (system.c) */
static Uint8 platform = 0 ;
static Uint8 unk_8C1C0ABD[3] = { 0, 0, 0 } ;	/* unused */
static Sint8 crule = 1 ;
static Uint8 unk_8C1C0AC1[3] = { 0, 0, 0 } ;	/* unused */
static const char *net_version_p = net_version ;	/* the game's version, as 0x6820 sends it */
static Sint8 net_menu_shut[10] = { 0, 0, 0, 0, 0, 0, 0, -1, 0, 0 } ;	/* the menu's five choices, open (0) or shut (-1); then again, the third shut */
static NET_PKT send_work ;	/* the command to send */
static NET_HDR net_hdr ;	/* the command read: its header */
static Uint8 recv_work[768] ;	/* and what follows it */
static fd_set net_fds ;
static struct timeval net_tv ;
static Uint8 net_back_routine_0, net_back_routine_1, net_back_routine_2, net_back_routine_3 ;	/* the steps to go back to */
static AvepppStatus net_ppp_stat ;
static Sint8 lobby_sound ;
static Uint8 unk_8C2674E1[3] ;	/* unused */
static char message_black_list[30][32] ;
static char search_black_list[30][32] ;
static Uint8 unk_8C267C64 ;	/* unused */
static Uint8 get_entry_block ;	/* the draw's page asked for */
static Uint8 net_warning ;	/* why the line was lost */
static Uint16 upload_surplus ;
static Uint16 upload_one_length ;
static Uint8 form_tournament ;
static Sint8 Read_pub_number ;
static Sint8 Read_pub_loop ;
static Sint8 Read_pub_ctr ;
static Sint16 Disp_pub_timer ;
static Uint8 unk_8C267C72 ;	/* unused */
static Uint8 publicity_req_timer ;
static Uint8 tbar_r_no ;
static Sint8 tbar_yes_no ;
static Sint16 tbar_timer ;
static Uint32 net_cmd_left ;	/* the bytes of the command still to read */
static char encode_buff[128] ;	/* a string coded */
static NET_LINE display_buffer[50] ;	/* the text's lines */
static NET_LINE *dp ;	/* the line read or drawn */
static NET_LINE *dp_before ;	/* the line before it */
static Float html_x ;	/* where the text is drawn */
static Float html_y ;	/* where the text is drawn */
static Float html_z ;	/* where the text is drawn */
static Float html_default_x ;	/* where it starts */
static Float html_default_y ;	/* where it starts */
static int html_color ;	/* the colour, from 1 */
static int html_size ;	/* the size */
static char *html_string_ptr ;	/* the text read */
static Uint8 html_end_flag ;	/* 1 the text is done, 2 a tag is not closed */
static Uint8 html_tag_flag ;	/* the tag read */
static Uint16 html_line_len ;	/* the line's letters */
static Uint8 html_layout ;	/* the line's place: 5 centre, 6 left, 7 right */
static char disp_buffer[768] ;	/* the line drawn */
static char tag_buffer[30] ;	/* the tag read */
static Uint32 tag_flag ;	/* the line's tags */
static Float x_pos ;	/* the letters before the line */
static int net_line_no ;
static char unk_8C2682AC[768] ;	/* unused */
extern Uint8 kbd_act_flag ;
extern Sint8 net_outside_flag ;	/* an outside line is dialled first */
extern char net_outside_no[] ;	/* its number */
extern Sint8 DialType ;	/* the dial type: 0 tone, 1 pulse */
extern Uint8 net_line_up ;	/* the line is open */
extern Uint8 COM_R_No_0 ;	/* the connection's step */
extern Uint8 COM_R_No_1 ;
extern Uint8 COM_R_No_2 ;
extern Uint8 COM_R_No_3 ;
extern Uint8 COM_R_No_4 ;
extern Uint8 COM_R_No_5 ;
extern Uint8 COM_R_No_6 ;
extern Uint8 COM_R_No_Logout ;
extern Uint8 net_line_close_step ;	/* the line's closing step */
extern Sint8 COM_RET ;	/* how the connection went: below 0 why it failed */
extern Uint8 Net_mode_state ;
extern Sint16 Vs_Cnt_0 ;
extern Sint16 Vs_Cnt_1 ;
extern Sint16 Vs_Cnt_3 ;
extern Uint8 net_exit_flag ;	/* set while the network game closes: no reset */
extern char net_dial_no[] ;	/* the number dialled */
extern Sint8 net_cursor ;	/* the room under the cursor */
extern Sint8 Cursor_ptr1 ;
extern Uint8 Shot_ptr ;
extern Uint8 My_Partner_Type ;
extern Uint16 Today_Battle ;
extern Uint16 Today_Win ;
extern Uint16 Today_Lose ;
extern Uint16 Today_Draw ;
extern Uint8 Rank_Old ;
extern Sint8 Hear_Come_Enable ;
extern Uint8 Tour_reentry_flag ;
extern Uint8 Tournament_status ;	/* the entry's state */
extern Uint8 Tr_matching_chat ;
extern Uint8 Tour_exit_flag ;
extern Uint8 Tour_start_flag ;
extern Uint16 TOURNAMENT_NUMBER ;
extern Sint16 rest_entry_time ;	/* the seconds left */
extern Sint8 rest_entry_ctr ;
extern char net_lobby_mes[128] ;
extern char net_tour_text[128] ;
extern char net_entry_text[128] ;
extern char net_draw_buf[128] ;
extern Uint8 ENTRY_SUU ;
extern Uint8 ENTRY_MAX ;	/* the entries */
extern Uint8 DispBlockNumber ;
extern Uint8 DispBlockLevel ;
extern Uint8 CurrentBlockType ;
extern Sint8 EntryPageMax ;
extern Sint8 EntryPageNo ;
extern Uint8 FirstEntryNo ;
extern Uint8 EntryDispCount ;
extern NET_ENTRY net_my_entry ;	/* our own entry */
extern NET_ENTRY net_entry_list[10] ;
extern NET_ENTRY net_tour_entry[16][8] ;
extern NET_ENTRY net_draw_round_2[2][8] ;
extern NET_ENTRY net_draw_round_3[1][8] ;
extern NET_ENTRY net_tour_top[2] ;
extern NET_ENTRY *DispEntryPtr ;	/* the draw's page shown */
extern int net_sock ;	/* the socket to the game's server */
extern NET_USER user_prof ;	/* the player's details */
extern char net_my_id[8] ;
extern char net_my_handle[18] ;
extern char net_fight_time[] ;
extern char net_my_data[] ;
extern Uint16 BATTLE_CNT ;	/* the games played */
extern Uint16 WIN_CNT ;	/* won, lost and drawn */
extern Uint16 LOSE_CNT ;	/* won, lost and drawn */
extern Uint16 DRAW_CNT ;	/* won, lost and drawn */
extern Uint32 USER_MONEY ;
extern Uint8 USER_RANK ;
extern Uint32 USER_RANKING ;
extern Uint32 USER_RANKING_TOTAL ;
extern Uint16 USER_WIN ;
extern Uint16 USER_LOSE ;
extern Uint16 USER_DRAW ;
extern Uint16 USER_INVALID ;
extern Uint16 USER_BATTLE ;
extern Uint32 USER_BATTLE_POINT1 ;
extern Uint32 USER_BATTLE_POINT2 ;
extern char net_riv_id[] ;	/* the rival's name */
extern char net_riv_handle[] ;
extern char net_riv_mes[128] ;
extern Uint16 net_riv_rank ;
extern Uint16 VS_USER_WIN ;
extern Uint16 VS_USER_LOSE ;
extern Uint16 VS_USER_DRAW ;
extern Uint16 VS_USER_INVALID ;
extern char net_riv_data[] ;
extern char CHAT_USER_ID[8] ;
extern char net_caller_handle[18] ;
extern char net_caller_mes[128] ;
extern Uint8 net_caller_col1 ;
extern Uint8 net_caller_col2 ;
extern Uint8 net_caller_col3 ;
extern Uint8 net_caller_col0 ;
extern char net_kbd_text[128] ;
extern Sint16 CHAT_LOG_VIEW ;	/* the help shown */
extern Uint8 manager_message_flag ;
extern char net_srv_title[18] ;
extern char net_srv_mes[128] ;
extern Uint16 net_room_people[10] ;
extern Uint16 LOBBY_JOIN[10] ;	/* [0] the people in the tournament's lobby */
extern Sint8 SearchErrorNo ;
extern char SEARCH_ID[8] ;
extern char net_my_mes[128] ;
extern Uint8 VS_USER_FAIL ;
extern Sint8 NET_FLAG ;
extern NET_ROOM RoomInfo[10] ;
extern Sint8 RoomPageMax ;	/* the last page */
extern Sint8 RoomPageNo ;	/* the page shown */
extern Sint8 FirstRoomNo ;	/* the first room shown */
extern Sint8 RoomDispCount ;	/* the rooms known on the page */
extern Sint8 RoomErrorFlag ;
extern Sint8 RoomInNo ;	/* the room chosen, on the page */
extern Sint16 ROOM_SUU ;	/* the rooms */
extern char net_rules[250] ;
extern Sint32 BATTLE_SCORE ;
extern Sint8 TASK_ACT_FLAG ;
extern Uint8 TASK_ENABLE ;
extern Sint16 ROOM_EXIT_FLAG ;
extern Uint8 isp_connect_flag ;
extern Sint32 isp_connect_timer ;
extern Sint16 isp_ping_timer ;
extern Uint16 isp_ping_flag ;
extern Sint32 isp_rest_timer ;
extern Sint16 DISCONNECT_FLAG ;
extern Sint32 VS_SEARCH_FLAG ;	/* a fight's call: 1 made, 2 answered */
extern Sint8 HC_R_No_0 ;	/* its step */
extern Sint8 HC_R_No_1 ;
extern Sint8 HC_R_No_2 ;
extern Sint8 HC_R_No_3 ;
extern Sint8 HC_cursor ;
extern Sint8 HC_cursor1 ;
extern Sint16 HC_timer ;
extern Sint16 HC_ng_timer ;
extern Uint8 HC_ng_flag ;
extern Uint8 HC_input_ok ;
extern Uint8 HC_input_signal ;
extern Sint8 PUB_R_No_0 ;
extern Sint8 PUB_R_No_1 ;
extern Sint8 PUB_R_No_2 ;
extern NET_LISTS NetPub ;
extern NET_BUF *NET_PUB_PTR ;	/* the lists' buffer */
extern Sint8 Wait_cancel_flag ;
extern Uint8 PS_shot_flag ;
extern Sint8 lobby_cursor[3] ;
extern Uint16 wait_join ;
extern Uint8 warning_status ;
extern char net_news_title[64] ;	/* the news's title */
extern char warning_message[768] ;	/* the server's news */
extern Sint16 warning_message_timer ;	/* the seconds the news is shown */
extern Sint8 warning_message_ctr ;	/* the frames of a second */
extern char net_handle_buf[18] ;
extern char net_entry_id[3][8] ;	/* the entries' names, from the memory card */
extern char tmp_user_handle[3][18] ;
extern Uint8 user_handle_suu ;
extern Uint8 select_handle ;	/* the entry used */
extern Uint8 news_suu ;	/* the news kept */
extern Uint8 read_news_num ;
extern Uint8 write_news_num ;
extern char net_news_kind_name[4][64] ;
extern char net_news_kind_mes[4][768] ;
extern Uint8 *download_ptr ;	/* the file's bytes, as they are checked or sent */
extern Uint8 download_suu ;
extern char net_file_line[3][768] ;
extern char net_file_name[3][128] ;
extern Uint16 download_split ;	/* the file's whole blocks */
extern Uint32 download_data_length ;	/* the file's size */
extern Uint32 download_checksum ;	/* its sum */
extern Uint16 read_download_num ;	/* the blocks sent */
extern Uint8 net_echo_b1 ;
extern Uint8 net_echo_b2 ;
extern Uint16 data_ping_number ;
extern char net_echo_str[128] ;
extern Uint8 top_rank_suu ;
extern Uint8 top_rank_now ;
extern char net_rank_name[10][64] ;
extern Uint16 top_ranker_suu ;
extern char net_rank_page[5][768] ;
extern Uint16 read_top_ranker_num ;	/* the page asked for */
extern Uint16 read_top_ranker_suu ;	/* the last page */
extern Uint32 user_ranking2 ;
extern Uint32 user_ranking_total2 ;
extern Uint8 user_rank2 ;
extern Uint16 user_win2 ;
extern Uint16 user_lose2 ;
extern Uint16 user_draw2 ;
extern Uint16 user_invalid2 ;
extern Uint16 user_battle2 ;
extern Uint32 user_battle_point21 ;
extern Uint32 user_battle_point22 ;
extern Uint8 free_request_num ;	/* the news taken */
extern char net_srv_lines[2][64] ;
extern char net_list_title[768] ;
extern Uint8 net_list_pages ;
extern Uint8 net_news_cnt ;	/* the news listed */
extern Uint8 invitation_button[5] ;	/* their numbers */
extern char net_news_titles[5][128] ;
extern char net_news_texts[5][768] ;
extern Uint8 reguration_read_num ;	/* the server's topics, taken so far */
extern char reguration_version_now[8] ;
extern char reguration_version_agree[8] ;
extern char net_topic_title[10][128] ;
extern char net_topic_text[10][768] ;
extern Uint8 reguration_renew_flag ;
extern char anser_string[] ;
extern Uint8 call_sign_type ;
extern Uint8 net_disp_set ;
extern Uint8 net_char_change ;
extern Sint16 device1 ;
extern Sint16 device2 ;
extern Sint16 device3 ;
extern char game_version_now[] ;	/* a version: ours, then the server's */
extern Uint8 dialog_signal ;

void lobby_act_00_00( void ) ;
void lobby_act_00_01( void ) ;
void lobby_act_00_02( void ) ;
void lobby_act_00_03( void ) ;
void lobby_act_00_04( void ) ;
void lobby_act_00_05( void ) ;
void lobby_act_00_06( void ) ;
void lobby_act_00_07( void ) ;
void lobby_act_00_08( void ) ;
void lobby_act_00_09( void ) ;
void lobby_act_00_10( void ) ;
void lobby_act_21_00( void ) ;
void lobby_act_21_01( void ) ;
void lobby_act_21_02( void ) ;
void lobby_act_21_03( void ) ;
void lobby_act_22_00( void ) ;
void lobby_act_22_01( void ) ;
void lobby_act_23_00( void ) ;
void lobby_act_23_01( void ) ;
void lobby_act_23_02( void ) ;
void lobby_act_24_00( void ) ;
void lobby_act_24_01( void ) ;
void lobby_act_24_02( void ) ;
void lobby_act_25_00( void ) ;
void lobby_act_25_01( void ) ;
void lobby_act_25_02( void ) ;
void lobby_act_25_03( void ) ;
void lobby_act_26_00( void ) ;
void lobby_act_26_01( void ) ;
void lobby_act_26_02( void ) ;
void lobby_act_26_03( void ) ;
void lobby_act_27_00( void ) ;
void lobby_act_27_01( void ) ;
void lobby_act_27_02( void ) ;
void lobby_act_28_00( void ) ;
void lobby_act_28_01( void ) ;
void lobby_act_28_02( void ) ;
void lobby_act_28_03( void ) ;
void lobby_act_13_00( void ) ;
void lobby_act_13_01( void ) ;
void lobby_act_13_02( void ) ;
void lobby_act_13_03( void ) ;
void lobby_act_13_04( void ) ;
void lobby_act_13_05( void ) ;
void lobby_act_01_00( void ) ;
void lobby_act_01_01( void ) ;
void lobby_act_01_02( void ) ;
void lobby_act_01_03( void ) ;
void lobby_act_01_04( void ) ;
void lobby_act_01_05( void ) ;
void lobby_act_01_06( void ) ;
void lobby_act_02_00( void ) ;
void lobby_act_02_01( void ) ;
void lobby_act_02_02( void ) ;
void lobby_act_02_03( void ) ;
void lobby_act_02_04( void ) ;
void lobby_act_02_05( void ) ;
void lobby_act_02_06( void ) ;
void lobby_act_11_00( void ) ;
void lobby_act_11_01( void ) ;
void lobby_act_11_02( void ) ;
void lobby_act_11_03( void ) ;
void lobby_act_11_04( void ) ;
void lobby_act_11_05( void ) ;
void lobby_act_11_06( void ) ;
void lobby_act_03_00( void ) ;
void lobby_act_03_01( void ) ;
void lobby_act_03_02( void ) ;
void lobby_act_04_00( void ) ;
void lobby_act_04_01( void ) ;
void lobby_act_04_02( void ) ;
void lobby_act_04_03( void ) ;
void lobby_act_04_04( void ) ;
void lobby_act_04_05( void ) ;
void lobby_act_05_00( void ) ;
void lobby_act_05_01( void ) ;
void lobby_act_05_02( void ) ;
void lobby_act_05_03( void ) ;
void To_ReadyBattle( void ) ;
void lobby_act_16( void ) ;
void lobby_act_16_00( void ) ;
void lobby_act_16_01( void ) ;
void lobby_act_16_02( void ) ;
void lobby_act_16_03( void ) ;
Sint32 Check_CallSign( void ) ;
void lobby_act_10_00( void ) ;
void lobby_act_10_01( void ) ;
void lobby_act_10_02( void ) ;
void lobby_act_10_03( void ) ;
void lobby_act_10x_00( void ) ;
void lobby_act_10x_01( void ) ;
void lobby_act_10x_02( void ) ;
void lobby_act_10x_03( void ) ;
void lobby_act_10x_04( void ) ;
void lobby_act_10x_05( void ) ;
void lobby_act_10x_06( void ) ;
void lobby_act_10xx_00( void ) ;
void lobby_act_10xx_01( void ) ;
Sint32 tk_blacklist_check( char list[][32], char *name ) ;
Sint32 tk_blacklist_add( char list[][32], char *name ) ;
void lobby_act_08_00( void ) ;
void lobby_act_08_01( void ) ;
void lobby_act_08_02( void ) ;
void tk_logout_init( void ) ;
Sint32 tk_logout( void ) ;
void To_JunleTopPage( Uint8 a ) ;
void lobby_act_09( void ) ;
void To_VsUserLost( void ) ;
void lobby_act_14_00( void ) ;
void lobby_act_14_01( void ) ;
void lobby_act_14_02( void ) ;
void lobby_act_14_03( void ) ;
void To_DirectConnect( void ) ;
void lobby_act_15( void ) ;
void lobby_act_17_00( void ) ;
void lobby_act_17_01( void ) ;
void lobby_act_17_02( void ) ;
void lobby_act_17_03( void ) ;
void lobby_act_17_04( void ) ;
void To_TournamentExit( void ) ;
void lobby_act_17_05( void ) ;
void lobby_act_17_06( void ) ;
void lobby_act_17_07( void ) ;
void lobby_act_17_08( void ) ;
void To_TournamentFailure( void ) ;
void lobby_act_17_09( void ) ;
void To_TournamentClose( void ) ;
void lobby_act_17_10( void ) ;
void DispTourLobbyString( void ) ;
void lobby_act_18_00( void ) ;
void lobby_act_18_01( void ) ;
void lobby_act_18_02( void ) ;
void lobby_act_18_03( void ) ;
void lobby_act_18_04( void ) ;
void To_TournamentStart( void ) ;
void lobby_act_18_05( void ) ;
void lobby_act_18_06( void ) ;
void To_tournament_reentry( Uint8 mode ) ;
void DispTourLobbyString2( void ) ;
void DispGalleryString( void ) ;
void To_TournamentGallery( void ) ;
void Ck_key_gallery( void ) ;
void Ck_key_tour_schedule( void ) ;
void Ck_key_tour_chat( void ) ;
void Set_DispEntryPtr( void ) ;
void Tournament_page_sub( void ) ;
Uint16 Block2LevelBlock( Uint8 kind, Uint8 no ) ;
Uint8 GetMaxLevel( void ) ;
Sint8 GetMaxBlockNumber( Uint8 kind ) ;
Sint8 GetMaxLine( Uint8 kind ) ;
void lobby_act_search( void ) ;
void To_ErrorLogOut( Uint8 mes ) ;
void Set_ErrorDialog( Sint8 mes ) ;
void task_bar_sub_return_game( void ) ;
Sint32 Task_bar_ck( void ) ;
void edit_chat_msg( void ) ;
void send_publicity_data( void ) ;
Sint32 Check_RequestResult( void ) ;
void GetAnserString( void ) ;
Sint32 Check_RecvData( Uint16 *cmd ) ;
void recv_three_data( Uint16 *cmd ) ;
void recv_data_lost( Uint16 *cmd ) ;
void Scrap_RecvData( void ) ;
void Send_LineCheck( void ) ;
void Send_LogOut( void ) ;
void Acc_ShotDown( void ) ;
void Acc_VsUserLost( void ) ;
void Send_Ans_ConnectionId( void ) ;
void Acc_WarningMessage( void ) ;
void Send_Ans_WarningMessage( void ) ;
void Send_LoginType( void ) ;
void Acc_UserHandle( void ) ;
void Acc_UserRegistResult( void ) ;
void Send_UserHandle( void ) ;
void Send_StartLogin( void ) ;
void Send_PlatformCode( void ) ;
void Send_CountryCode( void ) ;
void Send_GameCode( Uint8 no ) ;
void Send_GameVersion( void ) ;
void Send_BattleResult( void ) ;
void Send_ReplayHeader( void ) ;
void Send_ReplayData( Uint16 size ) ;
void Send_ReplayFooter( void ) ;
void Send_ReplayPing( void ) ;
void Send_EncodeStart( void ) ;
void Send_UserTelephone( void ) ;
void Send_UserName( void ) ;
void Send_UserAddress( void ) ;
void Send_UserCallNumber( void ) ;
void Send_UserAge( void ) ;
void Send_UserMailAddress( void ) ;
void Send_UserDirectMail( void ) ;
void Send_UserWork( void ) ;
void Send_EndUserRegist( void ) ;
void Acc_KDDICharges( void ) ;
void Acc_RankRanking( void ) ;
void Acc_WinLose( void ) ;
void Send_StartLobby( void ) ;
void Send_Req_KDDICharges( void ) ;
void Send_GameParamater( void ) ;
void Send_Req_RankRanking( Sint8 no ) ;
void Send_Req_WinLose( Sint8 no ) ;
void Send_DeviceData( void ) ;
Sint32 Unit2ClientUnit( Uint8 n, Uint16 no ) ;
void Acc_PlazaJoin( void ) ;
void Acc_PlazaRemove( void ) ;
Sint32 Acc_SiteMovement( void ) ;
void Send_Req_PlazaJoin( Sint16 no ) ;
void Send_Req_PlazaEntry( Sint16 no ) ;
void Send_Req_GoToTop( void ) ;
void Send_Req_SiteMovement( void ) ;
void Acc_LobbyJoin( void ) ;
void Send_Req_LobbyJoin( Sint16 no ) ;
void Send_Req_LobbyEntry( Sint16 no ) ;
void Send_Req_PlazaExit( void ) ;
void Acc_RoomMax( void ) ;
void Acc_RoomTitle( void ) ;
void Acc_RoomJoin( void ) ;
void Acc_RoomStatus( void ) ;
void Acc_LobbyRemove( void ) ;
void Send_Req_RoomMax( void ) ;
void Send_Req_RoomTitle( Sint16 no ) ;
void Send_Req_RoomJoin( Sint16 no ) ;
void Send_Req_RoomStatus( Sint16 no ) ;
void Send_Req_RoomEntry( Sint16 no ) ;
void Send_Req_LobbyExit( void ) ;
void Acc_RoomRemove( void ) ;
void Acc_WaitJoin( void ) ;
void Send_Req_RoomExit( void ) ;
void Send_Req_MatchingEntry( void ) ;
void Send_Req_MatchingEntryCancel( void ) ;
void Send_Req_WaitJoin( void ) ;
void Acc_ChatMessage( void ) ;
Sint32 Acc_UserSite( void ) ;
void Acc_ManagerMessage( void ) ;
void Acc_CallSign( void ) ;
Sint32 Acc_Ans_CallRequest( void ) ;
void Send_ChatMessage( void ) ;
void Send_Req_UserSite( void ) ;
void Send_Ans_ManagerMessage( Sint8 no ) ;
void Send_CallRequest( Sint8 no ) ;
void Send_Ans_CallSigh( Sint8 no ) ;
void Acc_PlayerSide( void ) ;
void Acc_VsPlayerInfomation( void ) ;
void Acc_RuleData( void ) ;
void Acc_BattleCode( void ) ;
void Acc_MatchingTelNumber( void ) ;
void Send_Req_PlayerSide( Sint8 no ) ;
void Send_Req_VsPlayerInfomation( void ) ;
void Send_Req_RuleData( void ) ;
void Send_Req_BattleCode( void ) ;
void Send_Req_MatchingTelNumber( void ) ;
void Acc_NewsTag( void ) ;
void Acc_NewsText( void ) ;
void Send_Req_NewsTag( void ) ;
void Send_Req_NewsText( Uint8 no ) ;
void Acc_DownLoadTag( void ) ;
void Acc_DownLoadHeader( void ) ;
void Acc_DownLoadData( void ) ;
void Acc_DownLoadPing( void ) ;
void Send_Req_DownLoadTag( void ) ;
void Send_Req_DownLoadData( Uint8 no ) ;
void Send_DownLoadPing( void ) ;
void Acc_PatchInfomation( void ) ;
void Acc_PatchHeader( void ) ;
void Acc_PatchData( void ) ;
void Acc_PatchPing( void ) ;
void Send_Req_PatchData( void ) ;
void Send_PatchPing( void ) ;
void Acc_TopRankingTag( void ) ;
void Acc_TopRankingSuu( void ) ;
void Acc_TopRanking( void ) ;
void Send_Req_TopRankingTag( void ) ;
void Send_Req_TopRankingSuu( Uint8 no ) ;
void Send_Req_TopRanking( Uint8 no, Uint16 page, Uint16 n ) ;
void Acc_InvitationTag( void ) ;
void Acc_InvitationText( void ) ;
void Acc_Ans_InvitationAgree( void ) ;
void Acc_InvitationButton( void ) ;
void Send_Req_InvitationTag( void ) ;
void Send_Req_InvitationText( Uint8 no ) ;
void Send_Req_InvitationAgree( Uint8 no ) ;
void Send_Req_InvitationButton( Uint8 no ) ;
void Acc_RegurationHeader( void ) ;
void Acc_RegurationText( Uint8 no ) ;
void Acc_RegurationFooter( void ) ;
void Acc_Ans_RegurationAgree( void ) ;
void Send_Req_RegurationHeader( void ) ;
void Send_RegurationAgree( void ) ;
void Acc_PubInfomation( void ) ;
void Acc_PubTextData( void ) ;
void Acc_PubTime( void ) ;
void Acc_PubGraphHeader( void ) ;
void Acc_PubGraphData( void ) ;
void Acc_PubWallHeader( void ) ;
void Acc_PubWallData( void ) ;
void Send_Req_PubInfomation( void ) ;
void Send_Req_PubTextData( Sint8 no ) ;
void Send_Req_PubTime( Sint8 no ) ;
void Send_Req_PubGraphData( Sint8 no ) ;
void Send_Req_PubWallData( Sint8 no ) ;
void Send_Req_TourEntry( void ) ;
void Send_Req_TrMyEntry( void ) ;
void Send_Req_FightTournament( void ) ;
void Send_Req_TrEndSignal( void ) ;
void Send_BattleResultTournament( void ) ;
void Send_Req_TournamentStatus( void ) ;
void Send_Req_TrEntryJoin( void ) ;
void Send_Req_TrEntryList( Uint8 no ) ;
void Send_Req_TrBattleInfomation( void ) ;
void Send_Req_TrInfomation( void ) ;
void Send_Req_TrTitle( void ) ;
void Send_Req_TrGameRule( void ) ;
void Send_Req_TournamentBlock( Uint8 no ) ;
void Send_Req_TrEntryTime( void ) ;
Sint32 Acc_TourEntry( void ) ;
Sint32 Acc_TrEntryAgain( void ) ;
void Acc_TrMyEntry( void ) ;
Sint32 Acc_FightAnswerTour( void ) ;
Sint32 Acc_TrEndSignal( void ) ;
void Acc_TournamentStatus( void ) ;
void Acc_TourEntryJoin( void ) ;
void Acc_TrEntryList( Sint32 no ) ;
void Acc_TrBattleInfomation( void ) ;
void Acc_TrInfomation( void ) ;
void Acc_TourTitle( void ) ;
void Acc_TrGameRule( void ) ;
void Acc_TournamentBlock( void ) ;
void Acc_TrEntryTime( void ) ;
void Acc_TrStartSignal( void ) ;
void Acc_TrEntryListAuto( Sint32 no ) ;
void nwReload_LobbyChar( Uint8 flag ) ;

/* the lobby's state cleared before the log-in */
void lobby_act_00_00( void )
{
	COM_R_No_2 ++ ;
	memset( net_entry_id, 0, 24 ) ;
	memset( tmp_user_handle, 0, 54 ) ;
	memset( warning_message, 0, 768 ) ;
	manager_message_flag = 0 ;
	net_list_pages = 0 ;
	memset( net_srv_lines, 0, 128 ) ;
	memset( net_list_title, 0, 768 ) ;
	memset( reguration_version_now, 0, 8 ) ;
	net_char_change = 0 ;
	isp_connect_timer = 0 ;
	isp_connect_flag = 1 ;
	isp_rest_timer = 54000 ;
	form_tournament = lobby_cursor[0] = lobby_cursor[1] = lobby_cursor[2] = 0 ;
	VS_SEARCH_FLAG = 0 ;
	VS_USER_FAIL = 0 ;
	memset( net_rules, 0, 250 ) ;
	memset( net_riv_handle, 0, 18 ) ;
	memset( net_riv_mes, 0, 128 ) ;
	memset( net_caller_handle, 0, 18 ) ;
	memset( net_kbd_text, 0, 128 ) ;
	memset( net_caller_mes, 0, 128 ) ;
	ROOM_EXIT_FLAG = TASK_ACT_FLAG = 0 ;
	TASK_ENABLE = 1 ;
	Hear_Come_Enable = 1 ;
	if( Net_mode_state != 3 ){
		Today_Win = Today_Lose = Today_Draw = Today_Battle = 0 ;
	}
	Tour_reentry_flag = 128 ;
	Tour_start_flag = 0 ;
	ENTRY_SUU = 0 ;
	ENTRY_MAX = 0 ;
	rest_entry_time = 0 ;
	rest_entry_ctr = 60 ;
	memset( net_lobby_mes, 0, 128 ) ;
	wait_join = 0 ;
	memset( net_room_people, 0, 20 ) ;
	memset( LOBBY_JOIN, 0, 20 ) ;
	publicity_req_timer = 30 ;
	PUB_R_No_0 = 0 ;
	PUB_R_No_1 = 0 ;
	PUB_R_No_2 = 0 ;
	Read_pub_ctr = 0 ;
	data_init_1line() ;
	HC_ng_flag = 0 ;
	HC_input_ok = 0 ;
	HC_input_signal = 0 ;
	HC_ng_timer = 0 ;
	HC_cursor = 0 ;
	HC_cursor1 = 0 ;
	HC_R_No_0 = 0 ;
	HC_R_No_1 = 0 ;
	HC_R_No_2 = 0 ;
	HC_R_No_3 = 0 ;
}

/* the log-in: the server's reply, then its news shown until the time is up and A is pressed */
void lobby_act_00_01( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOGIN :
			Send_Ans_ConnectionId() ;
			break ;
		case NC_LOGIN_NEWS :
			Acc_WarningMessage() ;
			if( warning_message[0] == 0 ){
				COM_R_No_3 = 5 ;
			} else {
				COM_R_No_3 ++ ;
				warning_message_ctr = 60 ;
				dcon_tk_w.timer[0] = 12 ;
				tk_erase_dialog( 24 ) ;
			}
			break ;
		case NC_LOGIN_KIND :
			COM_R_No_3 = 5 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			if( warning_status == 0 ){
				dcon_tk_w.timer[0] = 312 ;
				nwSetEff_FreeDialog( 20, warning_message ) ;
			} else {
				To_ErrorLogOut( 3 ) ;
			}
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		if( warning_message_timer ){
			warning_message_ctr -- ;
			if( warning_message_ctr <= 0 ){
				warning_message_ctr = 60 ;
				warning_message_timer -- ;
				if( warning_message_timer < 0 ) warning_message_timer = 0 ;
			}
		} else {
			if( tk_sw_on_ck( 0x1010 ) ){
				COM_R_No_3 ++ ;
				Send_Ans_WarningMessage() ;
			}
			font_col_set( FONT_YELLOW ) ;
			font_zoom_set( 1.0f, 1.0f ) ;
			font_print( 188.0f, 372.0f, 2.0f, "Ａボタンを押して下さい" ) ;
		}
		break ;
	case 4 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOGIN_KIND :
			COM_R_No_3 = 5 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 5 :
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the files the server sends: taken block by block, saved when they are new, then the next step
   by the connection's kind */
void lobby_act_00_02( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		reguration_renew_flag = 0 ;
		Send_Req_RegurationHeader() ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_TOPIC_VER :
			reguration_read_num = 0 ;
			if( Check_RequestResult() == 0 ){
				Acc_RegurationHeader() ;
				break ;
			}
			COM_R_No_3 = 7 ;
			break ;
		case NC_TOPIC :
			Acc_RegurationText( reguration_read_num ) ;
			reguration_read_num ++ ;
			break ;
		case NC_TOPIC_END :
			Acc_RegurationFooter() ;
			if( Net_mode_state == 3 || strncmp( reguration_version_now, reguration_version_agree, 4 ) == 0 ){
				COM_R_No_3 = 7 ;
			} else {
				COM_R_No_3 ++ ;
				reguration_renew_flag = 1 ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		COM_R_No_3 ++ ;
		Dcon_Work_Init() ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
		network_work.mode = 1 ;
		nwSetMenu_RulesAndRegulation( &network_work ) ;
		break ;
	case 3 :
		Scrap_RecvData() ;
		switch( nwSetMenu_RulesAndRegulation( &network_work ) ){
		case 0 :
			COM_R_No_3 ++ ;
			Send_RegurationAgree() ;
			break ;
		case 1 :
			To_ErrorLogOut( 0 ) ;
			break ;
		case -1 :
			break ;
		}
		break ;
	case 4 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_TOPIC_SEEN :
			Acc_Ans_RegurationAgree() ;
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
		break ;
	case 5 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			nwReload_LobbyChar( 0 ) ;
			tk_bg_set() ;
			dcon_tk_w.timer[0] = 212 ;
			nwSetEff_FreeDialog( 20, anser_string ) ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		break ;
	case 6 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || ( dcon_tk_w.timer[0] < 120 && tk_sw_on_ck( 0x1010 ) ) ) COM_R_No_3 ++ ;
		break ;
	case 7 :
		COM_R_No_3 ++ ;
		break ;
	case 8 :
		Scrap_RecvData() ;
		COM_R_No_3 ++ ;
		break ;
	case 9 :
		Send_LoginType() ;
		switch( Net_mode_state ){
		case 0 :
			COM_R_No_2 = 4 ;
			break ;
		case 1 :
		case 2 :
			COM_R_No_2 = 3 ;
			break ;
		case 3 :
			COM_R_No_2 = 7 ;
			break ;
		default :
			return ;
		}
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the server's menu of entries, until the lobby is chosen */
void lobby_act_00_03( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			Dcon_Work_Init() ;
			tk_bg_set() ;
			dcon_tk_w.timer[0] = 32 ;
			tk_disp_dialog( 81 ) ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			nwInit_ProgressBar( 9 ) ;
		}
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_USER_TEL :
			Send_EncodeStart() ;
			Send_UserTelephone() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_USER_NAME :
			Send_UserName() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_USER_ADDRESS :
			Send_UserAddress() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_USER_TEL2 :
			Send_UserCallNumber() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_USER_AGE :
			Send_UserAge() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_USER_MAIL :
			Send_UserMailAddress() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_USER_WANT :
			Send_UserDirectMail() ;
			nwAdd_ProgressBar() ;
			break ;
		case 0x6138 :
			Send_UserWork() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_USER_END :
			Send_EndUserRegist() ;
			nwSetMax_ProgressBar() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* the entry: the server's answer, then the entries read from the memory card */
void lobby_act_00_04( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		select_handle = 0 ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_ID_LIST :
			Acc_UserHandle() ;
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			Dcon_Work_Init() ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		break ;
	case 3 :
		if( Net_mode_state == 1 || user_handle_suu == 0 ){
			COM_R_No_2 = 5 ;
			COM_R_No_3 = 0 ;
			return ;
		}
		COM_R_No_3 ++ ;
		Dcon_Work_Init() ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
		nwSetMenu_SelectHandleName( &network_work ) ;
		break ;
	case 4 :
		Scrap_RecvData() ;
		switch( nwSetMenu_SelectHandleName( &network_work ) ){
		case 0 :
			COM_R_No_2 = 7 ;
			COM_R_No_3 = 0 ;
			select_handle = network_work.sel_no ;
			strncpy( net_my_id, net_entry_id[select_handle], 6 ) ;
			strcpy( net_my_handle, tmp_user_handle[select_handle] ) ;
			break ;
		case 1 :
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			select_handle = network_work.sel_no ;
			strncpy( net_my_id, net_entry_id[select_handle], 6 ) ;
			strcpy( net_my_handle, tmp_user_handle[select_handle] ) ;
			break ;
		case -1 :
			break ;
		case -2 :
			break ;
		}
		break ;
	case 5 :
		break ;
	}
}

/* the entry chosen on the memory card, its name sent */
void lobby_act_00_05( void )
{
	Scrap_RecvData() ;
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Dcon_Work_Init() ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
		nwSetMenu_InputHandleName( &network_work ) ;
		break ;
	case 1 :
		switch( nwSetMenu_InputHandleName( &network_work ) ){
		case 1 :
			COM_R_No_2 = 6 ;
			COM_R_No_3 = 0 ;
			switch( Net_mode_state ){
			case 0 :
			case 2 :
				if( net_entry_id[select_handle][0] ) strncpy( net_my_id, net_entry_id[select_handle], 6 ) ;
				else strncpy( net_my_id, "******", 6 ) ;
				break ;
			case 1 :
				strncpy( net_my_id, "******", 6 ) ;
				break ;
			default :
				return ;
			}
			strcpy( net_my_handle, net_handle_buf ) ;
			Send_UserHandle() ;
			break ;
		case -1 :
			return ;
		case 0 :
		case -2 :
			COM_R_No_2 = 4 ;
			COM_R_No_3 = 3 ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the server's answer to the name */
void lobby_act_00_06( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_MY_ID :
			COM_R_No_3 ++ ;
			Acc_UserRegistResult() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 1 :
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the lobby's menus, and a file sent to the server block by block after its sum */
void lobby_act_00_07( void )
{
	Uint16 cmd ;
	Uint32 i ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			Dcon_Work_Init() ;
			tk_bg_set() ;
			dcon_tk_w.timer[0] = 32 ;
			tk_disp_dialog( 81 ) ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			Send_StartLogin() ;
			nwInit_ProgressBar( 17 ) ;
		}
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case 0x6114 :
			Send_PlatformCode() ;
			nwAdd_ProgressBar() ;
			break ;
		case 0x6115 :
			Send_CountryCode() ;
			nwAdd_ProgressBar() ;
			break ;
		case 0x6116 :
			Send_GameCode( crule ) ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_VERSION :
			Send_GameVersion() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_RESULT :
			Send_BattleResult() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_UPLOAD_HEAD :
			COM_R_No_3 ++ ;
			download_checksum = 0 ;
			read_download_num = 0 ;
			upload_surplus = 0 ;
			download_ptr = ( Uint8 * )&ReplayWork ;
			download_data_length = 0x3980 ;
			for( i = 0 ; i < download_data_length ; i ++ ){
				download_checksum += *download_ptr ;
				download_ptr ++ ;
			}
			download_ptr = ( Uint8 * )&ReplayWork ;
			upload_one_length = 0x200 ;
			download_split = download_data_length / upload_one_length ;
			upload_surplus = download_data_length % upload_one_length ;
			Send_ReplayHeader() ;
			break ;
		case NC_LOBBY_DONE :
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			nwAdd_ProgressBar() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 4 :
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_LOBBY_DONE :
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				return ;
			default :
				recv_data_lost( &cmd ) ;
				break ;
			}
		}
		Send_ReplayData( upload_one_length ) ;
		read_download_num ++ ;
		if( read_download_num >= download_split ){
			if( !upload_surplus ){
				COM_R_No_3 = 3 ;
				Send_ReplayFooter() ;
			} else {
				upload_one_length = upload_surplus ;
				upload_surplus = 0 ;
			}
		} else if( ( read_download_num & 3 ) == 0 ){
			COM_R_No_3 = 5 ;
			Send_ReplayPing() ;
		}
		break ;
	case 5 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOBBY_DONE :
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			return ;
		case NC_UPLOAD_ACK :
			COM_R_No_3 = 4 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* the lobby: the server's commands, the news kept, until a match is made */
void lobby_act_00_08( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Send_Req_NewsTag() ;
		nwAdd_ProgressBar() ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS_KINDS :
			Acc_NewsTag() ;
			if( news_suu ){
				read_news_num = 0 ;
				Send_Req_NewsText( 0 ) ;
				nwAdd_ProgressBar() ;
				break ;
			}
			Send_Req_KDDICharges() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_NEWS_KIND_MES :
			Acc_NewsText() ;
			read_news_num ++ ;
			if( news_suu > read_news_num ){
				Send_Req_NewsText( read_news_num ) ;
				break ;
			}
			if( warning_message[0] ){
				strcpy( net_news_kind_name[news_suu], net_news_title ) ;
				strcpy( net_news_kind_mes[news_suu], warning_message ) ;
				news_suu ++ ;
			}
			Send_Req_KDDICharges() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_MONEY :
			Acc_KDDICharges() ;
			Send_Req_DownLoadTag() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_FILE_LIST :
			Acc_DownLoadTag() ;
			set_net_vsconf( net_my_data ) ;
			Send_GameParamater() ;
			Send_Req_InvitationTag() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_SRV_LINES :
			if( Check_RequestResult() == 0 ) Acc_InvitationTag() ;
			Send_Req_PatchData() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_PATCH_VER :
			if( Check_RequestResult() == 0 ){
				download_ptr = patch_buf ;
				Acc_PatchInfomation() ;
				break ;
			}
			Send_Req_TrInfomation() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_PATCH_HEAD :
			Acc_PatchHeader() ;
			break ;
		case NC_PATCH_BLOCK :
			if( download_data_length <= 0x800 ) Acc_PatchData() ;
			break ;
		case NC_PATCH_ECHO :
			Acc_PatchPing() ;
			Send_PatchPing() ;
			break ;
		case NC_PATCH_END :
			if( Calc_DownloadChecksum( patch_buf ) == 0 ){
				Send_Req_PatchData() ;
				break ;
			}
			net_patch_start() ;
			Send_Req_TrInfomation() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_LOBBY_MES :
			Acc_TrInfomation() ;
			Send_Req_TrEntryJoin() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_ENTRY_CNT :
			Acc_TourEntryJoin() ;
			top_rank_now = 0 ;
			Send_Req_RankRanking( 0 ) ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_RANK :
			Acc_RankRanking() ;
			top_rank_now = 0 ;
			Send_Req_WinLose( 0 ) ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_RECORD :
			Acc_WinLose() ;
			Send_DeviceData() ;
			Send_Req_TopRankingTag() ;
			nwAdd_ProgressBar() ;
			break ;
		case NC_RANK_NAMES :
			Acc_TopRankingTag() ;
			if( Play_Junle && Net_mode_state == 3 ) Send_BattleResultTournament() ;
			else COM_R_No_3 ++ ;
			break ;
		case NC_ENTRY :
			COM_R_No_3 ++ ;
			Acc_TrEntryAgain() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		nwSetMax_ProgressBar() ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the match made: the screen faded, the rival shown until the time is up or A is pressed */
void lobby_act_00_09( void )
{
	Scrap_RecvData() ;
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) COM_R_No_3 ++ ;
		break ;
	case 2 :
		COM_R_No_3 ++ ;
		Dcon_Work_Init() ;
		nwSetEff_CapcomInfomation() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 300 ;
		}
		break ;
	case 4 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || ( dcon_tk_w.timer[0] < 240 && tk_sw_on_ck( 0x1010 ) ) ) COM_R_No_3 ++ ;
		break ;
	case 5 :
		Send_StartLobby() ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the rival's line taken: the game set up to play them */
void lobby_act_00_10( void )
{
	Scrap_RecvData() ;
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		if( USER_RANK < 20 && USER_RANK != Rank_Old && Net_mode_state == 3 ){
			Dcon_Work_Init() ;
			screen_init() ;
			if( USER_RANK > Rank_Old ) nwSetEff_RankUpDown( 0 ) ;
			else nwSetEff_RankUpDown( 1 ) ;
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 300 ;
		} else {
			COM_R_No_3 = 4 ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		}
		break ;
	case 3 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
	case 4 :
		Dcon_Work_Init() ;
		Net_mode_state = 3 ;
		Rank_Old = USER_RANK ;
		net_rule_default( net_rules ) ;
		lobby_sound = 0 ;
		bgm_load( BGM_MENU ) ;
		if( ( Tour_reentry_flag & 0x80 ) == 0 ){
			if( Tour_reentry_flag != 4 ) To_tournament_reentry( 0 ) ;
			else To_tournament_reentry( 2 ) ;
		} else {
			Send_Req_TrEntryJoin() ;
			Send_Req_TrEntryTime() ;
			COM_R_No_1 = 21 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		break ;
	}
}

/* the network's settings: their first step, the entries read from the memory card */
void lobby_act_21_00( void )
{
	COM_R_No_2 = 1 ;
	form_tournament = 0 ;
	Dcon_Work_Init() ;
	memset( &network_work, 0, sizeof( network_work ) ) ;
	nwSetMenu_LobbyTop( &network_work ) ;
}

/* the entries read from the memory card, until the reading ends */
void lobby_act_21_01( void )
{
	if( Check_CallSign() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_LobbyTop( &network_work ) ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	case -1 :
		break ;
	}
}

/* the setting chosen: the network game's mode it leads to */
void lobby_act_21_02( void )
{
	Scrap_RecvData() ;
	lobby_cursor[1] = 0 ;
	switch( lobby_cursor[0] ){
	case 0 :
		COM_R_No_1 = 13 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	case 1 :
		COM_R_No_1 = 22 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	case 2 :
		COM_R_No_1 = 23 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	case 3 :
		COM_R_No_1 = 24 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	case 4 :
		COM_R_No_1 = 28 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the settings' menu again from its top */
void lobby_act_21_03( void )
{
	lobby_cursor[0] = lobby_cursor[1] = lobby_cursor[2] = 0 ;
	lobby_act_21_00() ;
}

/* a new entry: the memory card's work cleared, the entry made */
void lobby_act_22_00( void )
{
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	read_news_num = 0 ;
	write_news_num = 0 ;
	Dcon_Work_Init() ;
	memset( &network_work, 0, sizeof( network_work ) ) ;
	nfInit( 3 ) ;
	nwSetMenu_Infomation( &network_work ) ;
}

/* the entry made, until it ends */
void lobby_act_22_01( void )
{
	if( Check_CallSign() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_Infomation( &network_work ) ){
	case 0 :
		COM_R_No_1 = 21 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	case -1 :
		break ;
	}
}

/* an entry changed: the memory card's work cleared */
void lobby_act_23_00( void )
{
	COM_R_No_2 ++ ;
	memset( &network_work, 0, sizeof( network_work ) ) ;
	nfInit( 3 ) ;
	nwSetMenu_RulesAndRegulation( &network_work ) ;
}

/* the entry changed, until it ends; then the screen fades */
void lobby_act_23_01( void )
{
	if( Check_CallSign() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_RulesAndRegulation( &network_work ) ){
	case 0 :
		COM_R_No_2 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case -1 :
		break ;
	}
}

/* the fade, then back to the settings' menu */
void lobby_act_23_02( void )
{
	dcon_tk_w.timer[0] -- ;
	if( dcon_tk_w.timer[0] < 0 ){
		nwReload_LobbyChar( 1 ) ;
		COM_R_No_1 = 21 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
	}
}

/* an entry erased: the one chosen */
void lobby_act_24_00( void )
{
	COM_R_No_2 = 1 ;
	Dcon_Work_Init() ;
	memset( &network_work, 0, sizeof( network_work ) ) ;
	network_work.sel_no = lobby_cursor[1] ;
	nwSetMenu_DataBase( &network_work ) ;
}

/* the entry erased, until it ends */
void lobby_act_24_01( void )
{
	if( Check_CallSign() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_DataBase( &network_work ) ){
	case 0 :
	case 1 :
	case 2 :
		lobby_cursor[1] = network_work.sel_no ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	case 3 :
	case -2 :
		COM_R_No_1 = 21 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	case -1 :
		break ;
	}
}

/* the entry erased: the mode the setting chosen leads to */
void lobby_act_24_02( void )
{
	switch( lobby_cursor[1] ){
	case 0 :
		COM_R_No_1 = 25 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	case 1 :
		COM_R_No_1 = 26 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	case 2 :
		COM_R_No_1 = 27 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* an entry checked: the memory card's work cleared */
void lobby_act_25_00( void )
{
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	Dcon_Work_Init() ;
	memset( &network_work, 0, sizeof( network_work ) ) ;
	nfInit( 3 ) ;
	nwSetMenu_DbRanking( &network_work ) ;
}

/* the entry checked, until it ends */
void lobby_act_25_01( void )
{
	if( Check_CallSign() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_DbRanking( &network_work ) ){
	case -1 :
		break ;
	case -2 :
		COM_R_No_1 = 24 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the server's list asked for, then its first pages */
void lobby_act_25_02( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Send_Req_TopRankingTag() ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_RANK_NAMES :
			Acc_TopRankingTag() ;
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			read_top_ranker_num = 1 ;
			read_top_ranker_suu = 5 ;
			Send_Req_TopRanking( 0, 1, 1 ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* a list's item asked for */
void nwReq_TopRankingSuu( Uint8 no )
{
	COM_R_No_2 = 3 ;
	COM_R_No_3 = 0 ;
	top_rank_now = no ;
	Send_Req_TopRankingSuu( no ) ;
}

/* a list's pages asked for, five from the one given */
void nwReq_TopRankingData( Uint16 page )
{
	COM_R_No_2 = 3 ;
	COM_R_No_3 = 0 ;
	read_top_ranker_num = page ;
	read_top_ranker_suu = page + 4 ;
	memset( net_rank_page, 0, sizeof( net_rank_page ) ) ;
	Send_Req_TopRanking( top_rank_now, read_top_ranker_num, 1 ) ;
}

/* the server's answers to the list, page by page */
void lobby_act_25_03( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_RANK_PLAYERS :
			Acc_TopRankingSuu() ;
			Send_Req_RankRanking( top_rank_now ) ;
			break ;
		case NC_RANK :
			Acc_RankRanking() ;
			Send_Req_WinLose( top_rank_now ) ;
			break ;
		case NC_RECORD :
			Acc_WinLose() ;
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			break ;
		case NC_RANK_PAGE :
			if( Check_RequestResult() == 0 ){
				Acc_TopRanking() ;
				read_top_ranker_num ++ ;
				if( read_top_ranker_num > read_top_ranker_suu ){
					COM_R_No_2 = 1 ;
					COM_R_No_3 = 0 ;
				} else {
					Send_Req_TopRanking( top_rank_now, read_top_ranker_num, 1 ) ;
				}
			} else {
				COM_R_No_2 = 1 ;
				COM_R_No_3 = 0 ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* an entry sent: the memory card's work cleared */
void lobby_act_26_00( void )
{
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	memset( &network_work, 0, sizeof( network_work ) ) ;
	nwSetMenu_DbDownLoad( &network_work ) ;
}

/* the entry sent, until it ends */
void lobby_act_26_01( void )
{
	if( Check_CallSign() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_DbDownLoad( &network_work ) ){
	case -1 :
		break ;
	case 1 :
	case -2 :
		Hear_Come_Enable = 1 ;
		COM_R_No_1 = 24 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the server's files asked for */
void lobby_act_26_02( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Send_Req_DownLoadTag() ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_FILE_LIST :
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			Acc_DownLoadTag() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* file no asked for: taken into its buffer from the start */
void nwReq_DownLoadData( Uint8 no )
{
	COM_R_No_2 = 3 ;
	COM_R_No_3 = 0 ;
	download_ptr = NET_FILE_BUFF ;
	read_download_num = 0 ;
	Send_Req_DownLoadData( no ) ;
}

/* the file taken, block by block */
void lobby_act_26_03( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_FILE_HEAD :
			if( Check_RequestResult() == 0 ){
				Acc_DownLoadHeader() ;
				nwInit_ProgressBar( download_split ) ;
				break ;
			}
			network_work.file_err = 1 ;
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			break ;
		case NC_FILE_BLOCK :
			if( Check_RequestResult() == 0 ){
				Acc_DownLoadData() ;
				nwAdd_ProgressBar() ;
			} else {
				network_work.file_err = 1 ;
				COM_R_No_2 = 1 ;
				COM_R_No_3 = 0 ;
			}
			break ;
		case NC_FILE_END :
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			nwSetMax_ProgressBar() ;
			break ;
		case NC_FILE_ECHO :
			Acc_DownLoadPing() ;
			Send_DownLoadPing() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the file saved: the memory card's work cleared */
void lobby_act_27_00( void )
{
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	memset( &network_work, 0, sizeof( network_work ) ) ;
	nwSetMenu_BalloonMessage( &network_work ) ;
}

/* the file saved, until it ends */
void lobby_act_27_01( void )
{
	if( Check_CallSign() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_BalloonMessage( &network_work ) ){
	case -1 :
		break ;
	case 0 :
	case 1 :
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	case -2 :
		COM_R_No_1 = 24 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the way back: the screen faded, the memory card asked for, the entry erased */
void lobby_act_27_02( void )
{
	Scrap_RecvData() ;
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		set_net_vsconf( net_my_data ) ;
		Send_GameParamater() ;
		memory_card_move_init() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xffffffff, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) COM_R_No_3 ++ ;
		break ;
	case 2 :
		net_char_change = 1 ;
		if( memory_card_move( CARD_SYS | CARD_SAVE ) ){
			COM_R_No_3 ++ ;
			Dcon_Work_Init() ;
			nwReload_LobbyChar( 1 ) ;
			memset( &network_work, 0, sizeof( network_work ) ) ;
			network_work.sel_no = lobby_cursor[1] ;
			nwSetMenu_DataBase( &network_work ) ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xffffffff, 20, SCREEN_FADE_IN ) ;
		} else {
			net_disp_set = 1 ;
			GameTransSet( scene_disp_c ) ;
		}
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_1 = 24 ;
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
		}
		break ;
	}
}

/* the server's news: the memory card's work and the lists cleared */
void lobby_act_28_00( void )
{
	COM_R_No_2 = 2 ;
	COM_R_No_3 = 0 ;
	Dcon_Work_Init() ;
	memset( &network_work, 0, sizeof( network_work ) ) ;
	memset( net_list_title, 0, sizeof( net_list_title ) ) ;
	memset( invitation_button, 0, sizeof( invitation_button ) ) ;
	memset( net_news_titles, 0, sizeof( net_news_titles ) ) ;
	net_news_cnt = 0 ;
	nfInit( 3 ) ;
	nwSetMenu_Invitation( &network_work ) ;
}

/* the memory card, until it ends */
void lobby_act_28_01( void )
{
	if( Check_CallSign() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_Invitation( &network_work ) ){
	case -1 :
		break ;
	case -2 :
		COM_R_No_1 = 21 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* list no of the news asked for, the lists cleared */
void nwReq_InvitationText( Uint8 no )
{
	COM_R_No_2 = 2 ;
	COM_R_No_3 = 1 ;
	memset( net_list_title, 0, sizeof( net_list_title ) ) ;
	memset( invitation_button, 0, sizeof( invitation_button ) ) ;
	memset( net_news_titles, 0, sizeof( net_news_titles ) ) ;
	net_news_cnt = 0 ;
	Send_Req_InvitationText( no ) ;
}

/* the list of the news, then each of them in turn */
void lobby_act_28_02( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Send_Req_InvitationText( 0 ) ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS_LIST :
			Acc_InvitationText() ;
			if( net_news_cnt ){
				COM_R_No_3 ++ ;
				free_request_num = 1 ;
				Send_Req_InvitationButton( invitation_button[0] ) ;
			} else {
				COM_R_No_2 = 1 ;
				COM_R_No_3 = 0 ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS :
			Acc_InvitationButton() ;
			free_request_num ++ ;
			if( free_request_num <= net_news_cnt ){
				Send_Req_InvitationButton( invitation_button[free_request_num - 1] ) ;
			} else {
				COM_R_No_2 = 1 ;
				COM_R_No_3 = 0 ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* the news shown asked for (no is not read) */
void nwReq_InvitationRequest( Uint8 no )
{
	COM_R_No_2 = 3 ;
	COM_R_No_3 = 0 ;
	Send_Req_InvitationAgree( no ) ;
}

/* the server's answer to the news shown */
void lobby_act_28_03( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS_ANS :
			Acc_Ans_InvitationAgree() ;
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the network game's menu: its first step, the menus set up */
void lobby_act_13_00( void )
{
	Scrap_RecvData() ;
	Dcon_Work_Init() ;
	COM_R_No_2 = 1 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	Shot_ptr = 0 ;
	lobby_sound = 0 ;
	form_tournament = 0 ;
	tk_dcon_junle_sel() ;
	set_rest_time() ;
	Send_Req_PlazaJoin( 1 ) ;
	Send_Req_TrEntryJoin() ;
	Send_Req_TrEntryTime() ;
	Send_Req_TournamentStatus() ;
}

/* the menu up: the server's messages, then a choice made or the way back to the settings */
void lobby_act_13_01( void )
{
	Uint16 cmd ;

	if( Check_CallSign() ) return ;
	dcon_tk_w.timer[0] = 0 ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status != 1 ) rest_entry_time = 0 ;
			Send_Req_TrInfomation() ;
			Send_Req_TrEntryJoin() ;
			break ;
		case NC_LOBBY_MES :
			Acc_TrInfomation() ;
			break ;
		case NC_ENTRY_CNT :
			Acc_TourEntryJoin() ;
			break ;
		case NC_GAME_PEOPLE :
			Acc_PlazaJoin() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( tk_sw_on_ck( 0x1010 ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		COM_R_No_2 ++ ;
		Shot_ptr = 1 ;
		dcon_tk_w.timer[0] = 0 ;
	} else if( tk_sw_on_ck( KEY_MK ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		COM_R_No_1 = 21 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
	} else {
		tk_lever_ck( &lobby_cursor[1], 1, SEL_UD_STOP ) ;
	}
}

/* the choice sent to the server */
void lobby_act_13_02( void )
{
	Scrap_RecvData() ;
	My_Partner_Type = 0 ;
	Play_Junle = lobby_cursor[1] ;
	dcon_tk_w.timer[0] = 0 ;
	switch( lobby_cursor[1] ){
	case 0 :
	case 1 :
		Send_Req_PlazaEntry( lobby_cursor[1] + 1 ) ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the server's answer to the choice */
void lobby_act_13_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_MENU_SEL :
		if( Check_RequestResult() == 0 ){
			if( !Play_Junle ){
				COM_R_No_1 = 1 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				COM_R_No_4 = 0 ;
			} else {
				COM_R_No_2 ++ ;
				Send_Req_TournamentStatus() ;
			}
		} else {
			COM_R_No_1 = 13 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
			lobby_cursor[1] = 0 ;
		}
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the server's word to go on */
void lobby_act_13_04( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_ENTRY_STATE :
		Acc_TournamentStatus() ;
		COM_R_No_1 = 17 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the menu again, its cursor on the first choice or, after a game, the second */
void lobby_act_13_05( void )
{
	if( form_tournament == 0 ){
		lobby_cursor[0] = lobby_cursor[1] = lobby_cursor[2] = 0 ;
	} else {
		lobby_cursor[0] = 0 ;
		lobby_cursor[1] = 1 ;
		lobby_cursor[2] = 0 ;
	}
	lobby_act_13_00() ;
}

/* mode 1: its first step */
void lobby_act_01_00( void )
{
	COM_R_No_2 ++ ;
	Shot_ptr = 0 ;
}

/* the menu set up */
void lobby_act_01_01( void )
{
	Scrap_RecvData() ;
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	tk_dcon_in_junle() ;
	Send_Req_PlazaJoin( 1 ) ;
	memset( LOBBY_JOIN, 0, sizeof( LOBBY_JOIN ) ) ;
	Send_Req_LobbyJoin( 2 ) ;
	Send_Req_LobbyJoin( 3 ) ;
}

/* a frame's wait */
void lobby_act_01_02( void )
{
	Scrap_RecvData() ;
	COM_R_No_2 ++ ;
}

/* the menu up: the server's messages, then a game chosen or the way back */
void lobby_act_01_03( void )
{
	Uint16 cmd ;
	Sint8 *tbl ;

	if( Check_CallSign() ) return ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALL_ANS :
			Acc_CallSign() ;
			return ;
		case NC_GAME_PEOPLE :
			Acc_PlazaJoin() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_GAMES_OUT :
			Acc_PlazaRemove() ;
			COM_R_No_2 = 6 ;
			COM_R_No_3 = 0 ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( tk_sw_on_ck( 0x1010 ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		COM_R_No_2 ++ ;
		Shot_ptr = 1 ;
		dcon_tk_w.timer[0] = 16 ;
	} else if( tk_sw_on_ck( KEY_MK ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		COM_R_No_2 = 6 ;
		COM_R_No_3 = 2 ;
	} else {
		tbl = net_menu_shut ;
		if( USER_WIN + USER_LOSE >= 50 ) tk_lever_ck4( &lobby_cursor[2], 4, SEL_UD_STOP, tbl + 5 ) ;
		else tk_lever_ck4( &lobby_cursor[2], 4, SEL_UD_STOP, tbl ) ;
	}
}

/* the game chosen: after the wait, the mode that plays it */
void lobby_act_01_04( void )
{
	Scrap_RecvData() ;
	if( !lobby_cursor[2] ){
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		Send_Req_LobbyEntry( 1 ) ;
		return ;
	}
	dcon_tk_w.timer[0] -- ;
	if( dcon_tk_w.timer[0] < 0 ){
		dcon_tk_w.timer[0] = 0 ;
		Dcon_Work_Init() ;
		switch( lobby_cursor[2] ){
		case 1 :
			COM_R_No_1 = 5 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			net_cursor = 0 ;
			Shot_ptr = 0 ;
			Wait_cancel_flag = 0 ;
			nwSetEff_AutoFight( 1, &net_cursor ) ;
			break ;
		case 2 :
			COM_R_No_1 = 6 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			net_cursor = 0 ;
			Shot_ptr = 0 ;
			Wait_cancel_flag = 0 ;
			nwSetEff_AutoFight( 2, &net_cursor ) ;
			break ;
		case 3 :
			COM_R_No_1 = 7 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			net_cursor = 0 ;
			Shot_ptr = 0 ;
			VS_USER_FAIL = 0 ;
			search_init() ;
			search_move() ;
			break ;
		case 4 :
			COM_R_No_1 = 8 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			net_cursor = 0 ;
			Shot_ptr = 0 ;
			lobby_act_08_00() ;
			break ;
		}
	}
}

/* the server's answer to the game chosen */
void lobby_act_01_05( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_GAME_SEL :
		if( Check_RequestResult() == 0 ){
			COM_R_No_1 = 2 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
			FirstRoomNo = 1 ;
			RoomDispCount = 0 ;
			RoomPageNo = 0 ;
			RoomErrorFlag = 0 ;
			net_cursor = 0 ;
			Shot_ptr = 0 ;
			wait_join = 0 ;
		} else {
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			lobby_cursor[2] = 0 ;
			dcon_tk_w.timer[0] = 0 ;
		}
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the way back: a message shown, the server told, its answer */
void lobby_act_01_06( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 92 ;
		nwSetEff_FreeDialog( 20, anser_string ) ;
	case 1 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
	case 2 :
		COM_R_No_3 ++ ;
		Send_Req_PlazaExit() ;
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_GAMES_EXIT :
			if( Check_RequestResult() == 0 ){
				COM_R_No_1 = 13 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				lobby_cursor[2] = 0 ;
				dcon_tk_w.timer[0] = 0 ;
			} else {
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				lobby_cursor[2] = 0 ;
				dcon_tk_w.timer[0] = 0 ;
				tk_erase_dialog( 20 ) ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* mode 2: the list of rooms cleared, from the page shown */
void lobby_act_02_00( void )
{
	Scrap_RecvData() ;
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	FirstRoomNo = RoomPageNo * 10 + 1 ;
	RoomDispCount = 0 ;
	RoomErrorFlag = 0 ;
	net_cursor = 0 ;
	Shot_ptr = 0 ;
	wait_join = 0 ;
	memset( RoomInfo, 0, sizeof( RoomInfo ) ) ;
	Send_Req_RoomMax() ;
	Dcon_Work_Init() ;
	net_vs_room_obj_init() ;
	net_vs_room_obj() ;
}

/* the server's count of the rooms, the page kept in the list */
void lobby_act_02_01( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_ROOM_CNT :
		COM_R_No_2 ++ ;
		Acc_RoomMax() ;
		RoomPageMax = ( ROOM_SUU - 1 ) / 10 ;
		if( FirstRoomNo > ROOM_SUU - 9 ) FirstRoomNo = ROOM_SUU - ROOM_SUU % 10 + 1 ;
		if( RoomPageMax < RoomPageNo ){
			RoomPageNo = RoomPageMax ;
			FirstRoomNo = RoomPageNo * 10 + 1 ;
		}
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the page's rooms asked for one by one, then the server's answers */
void lobby_act_02_02( void )
{
	Uint16 cmd ;
	Sint32 i, no, ok ;
	Uint16 n ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		RoomDispCount = 0 ;
		memset( RoomInfo, 0, sizeof( RoomInfo ) ) ;
		for( i = 0 ; i < 10 ; i ++ ){
			RoomInfo[i].no = FirstRoomNo + i ;
			RoomInfo[i].known = 0 ;
		}
		dcon_tk_w.timer[0] = RoomDispCount ;
	case 1 :
		no = FirstRoomNo + dcon_tk_w.timer[0] ;
		Send_Req_RoomJoin( no ) ;
		Send_Req_RoomStatus( no ) ;
		Send_Req_RoomTitle( no ) ;
		no ++ ;
		dcon_tk_w.timer[0] ++ ;
		i = no - FirstRoomNo ;
		if( no > ROOM_SUU || i > 9 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 0 ;
		}
		break ;
	case 2 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_ROOM_PEOPLE :
			if( !Check_RequestResult() ) Acc_RoomJoin() ;
			else {
				COM_R_No_3 ++ ;
				return ;
			}
			break ;
		case NC_ROOM_STATE :
			if( !Check_RequestResult() ) Acc_RoomStatus() ;
			else {
				COM_R_No_3 ++ ;
				return ;
			}
			break ;
		case NC_ROOM_NAME :
			if( !Check_RequestResult() ) Acc_RoomTitle() ;
			else {
				COM_R_No_3 ++ ;
				return ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		ok = 1 ;
		RoomDispCount = 0 ;
		i = 0 ;
		if( ok ) do {	/* ok tested before the first pass too */
			no = FirstRoomNo + i ;
			if( no > ROOM_SUU ) break ;
			n = Unit2ClientUnit( 10, no ) ;
			if( ( RoomInfo[n].known & 7 ) != 7 ){
				ok = 0 ;
				break ;
			}
			RoomDispCount ++ ;
			if( ++ i >= 10 ) break ;
		} while( ok ) ;
		if( ok ){
			FirstRoomNo += 10 ;
			if( FirstRoomNo > ROOM_SUU ) FirstRoomNo = ROOM_SUU ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
		}
		break ;
	case 3 :
		FirstRoomNo += 10 ;
		if( FirstRoomNo > ROOM_SUU ) FirstRoomNo = ROOM_SUU ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the list up: the server's messages, then a room chosen, another page or the way back */
void lobby_act_02_03( void )
{
	Uint16 cmd ;

	if( Check_CallSign() ) return ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_CALL_ANS :
			Acc_CallSign() ;
			return ;
		case NC_ROOMS_OUT :
			Acc_LobbyRemove() ;
			COM_R_No_2 = 6 ;
			COM_R_No_3 = 0 ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( tk_sw_on_ck( 0x1010 ) ){
		if( RoomInfo[net_cursor].state == 4 ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			COM_R_No_2 = 5 ;
			COM_R_No_3 = 0 ;
			RoomErrorFlag = 1 ;
			Shot_ptr = 1 ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 72 ) ;
		} else if( RoomInfo[net_cursor].state == 7 ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			COM_R_No_2 = 5 ;
			COM_R_No_3 = 0 ;
			RoomErrorFlag = 2 ;
			Shot_ptr = 1 ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 71 ) ;
		} else {
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			Send_Req_RoomEntry( RoomInfo[net_cursor].no ) ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
			COM_R_No_5 = 0 ;
			Shot_ptr = 1 ;
			RoomErrorFlag = 0 ;
			RoomInNo = net_cursor ;
			CHAT_LOG_VIEW = 0 ;
			dcon_tk_w.timer[0] = 0 ;
		}
	} else if( tk_sw_on_ck( KEY_MK ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		COM_R_No_2 = 6 ;
		COM_R_No_3 = 2 ;
	} else if( tk_lever_ck( &RoomPageNo, RoomPageMax, SEL_LR_STOP ) ){
		COM_R_No_2 = 2 ;
		COM_R_No_3 = 0 ;
		net_cursor = 0 ;
		FirstRoomNo = RoomPageNo * 10 + 1 ;
		RoomDispCount = 0 ;
	} else {
		if( !RoomDispCount ) return ;
		tk_lever_ck( &net_cursor, RoomDispCount - 1, SEL_UD_STOP ) ;
	}
}

/* the server's answer to the room chosen */
void lobby_act_02_04( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_ROOM_SEL :
		if( Check_RequestResult() == 0 ){
			COM_R_No_1 = 11 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			return ;
		} else {
			GetAnserString() ;
			COM_R_No_2 = 5 ;
			COM_R_No_3 = 0 ;
			RoomErrorFlag = 3 ;
			Shot_ptr = 0 ;
			Vs_Cnt_0 = 0 ;
			nwSetEff_FreeDialog( 20, anser_string ) ;
		}
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* in the room: the server's messages until the wait ends or a key is pressed, then the way out */
void lobby_act_02_05( void )
{
	Uint16 cmd ;

	if( Check_CallSign() ) return ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_CALL_ANS :
			Acc_CallSign() ;
			Vs_Cnt_0 = 600 ;
			RoomErrorFlag = 0 ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Vs_Cnt_0 ++ >= 600 || Vs_Cnt_0 >= 60 && tk_sw_on_ck( 0x1030 ) ){
		COM_R_No_2 = 3 ;
		COM_R_No_3 = 0 ;
		Shot_ptr = 0 ;
		if( RoomErrorFlag == 1 ) tk_erase_dialog( 72 ) ;
		else if( RoomErrorFlag == 2 ) tk_erase_dialog( 71 ) ;
		else tk_erase_dialog( 20 ) ;
		RoomErrorFlag = 0 ;
	}
}

/* the way back: a message shown, the server told, its answer */
void lobby_act_02_06( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 92 ;
		nwSetEff_FreeDialog( 20, anser_string ) ;
	case 1 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
	case 2 :
		COM_R_No_3 ++ ;
		Send_Req_LobbyExit() ;
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_ROOMS_EXIT :
			if( Check_RequestResult() == 0 ){
				COM_R_No_1 = 1 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				lobby_cursor[2] = 0 ;
				dcon_tk_w.timer[0] = 0 ;
			} else {
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				lobby_cursor[2] = 0 ;
				dcon_tk_w.timer[0] = 0 ;
				tk_erase_dialog( 20 ) ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* mode 9: its first step */
void lobby_act_11_00( void )
{
	COM_R_No_2 ++ ;
	chat_msg_clean() ;
}

/* mode 9: the cursor cleared */
void lobby_act_11_01( void )
{
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	net_cursor = 0 ;
	wait_join = 0 ;
	net_vs_room_set() ;
}

/* the room set up */
void lobby_act_11_02( void )
{
	chat_msg_disp() ;
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	CHAT_LOG_VIEW = 0 ;
	Shot_ptr = 0 ;
	dcon_tk_w.timer[0] = 0 ;
	Send_Req_TournamentStatus() ;
	Send_Req_RoomJoin( RoomInfo[RoomInNo].no ) ;
	Send_Req_WaitJoin() ;
}

/* in the room: the server's messages, the help, a choice or the way back; the second choice's window */
void lobby_act_11_03( void )
{
	Uint16 cmd ;

	if( Check_CallSign() ) return ;
	chat_msg_disp() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_REQ_CNT :
			Acc_WaitJoin() ;
			break ;
		case NC_CALL_ANS :
			Acc_CallSign() ;
			return ;
		case NC_ROOM_OUT :
			Acc_RoomRemove() ;
			COM_R_No_2 = 6 ;
			COM_R_No_3 = 0 ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( COM_R_No_4 == 0 ){
		if( tk_sw_on_ck( 0xc00 ) || net_kbd.shift_new & PDD_KEY_CTRL_LGUI ){
			CHAT_LOG_VIEW ^= 1 ;
		} else if( CHAT_LOG_VIEW && tk_sw_on_ck( KEY_MK ) ){
			CHAT_LOG_VIEW = 0 ;
			return ;
		}
		if( CHAT_LOG_VIEW ){
			if( tk_sw_on_ck( KEY_MK ) ) CHAT_LOG_VIEW = 0 ;
			else return ;
		}
		if( tk_sw_on_ck( 0x1010 ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			switch( net_cursor ){
			case 0 :
				COM_R_No_2 = 4 ;
				COM_R_No_3 = 0 ;
				Shot_ptr = 1 ;
				dcon_tk_w.timer[0] = 16 ;
				break ;
			case 2 :
				COM_R_No_2 = 5 ;
				COM_R_No_3 = 0 ;
				Shot_ptr = 1 ;
				dcon_tk_w.timer[0] = 16 ;
				break ;
			case 1 :
				COM_R_No_4 ++ ;
				COM_R_No_5 = 0 ;
				break ;
			}
		} else if( tk_sw_on_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			COM_R_No_2 = 6 ;
			COM_R_No_3 = 2 ;
		} else if( kb_input_ck() ){
			COM_R_No_4 ++ ;
			COM_R_No_5 = 0 ;
			edit_chat_msg() ;
		} else {
			if( tk_sw_on_ck( KEY_LEFT ) ){
				if( net_cursor == 2 ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			} else if( tk_sw_on_ck( KEY_RIGHT ) ){
				if( !net_cursor ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			}
		}
	}
	else edit_chat_msg() ;
}

/* the first choice: after the wait, mode 4 */
void lobby_act_11_04( void )
{
	Uint16 cmd ;

	chat_msg_disp() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_REQ_CNT :
			Acc_WaitJoin() ;
			break ;
		case NC_ROOM_OUT :
			Acc_RoomRemove() ;
			COM_R_No_2 = 6 ;
			COM_R_No_3 = 0 ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	dcon_tk_w.timer[0] -- ;
	if( dcon_tk_w.timer[0] < 0 ){
		COM_R_No_1 = 4 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		net_cursor = 0 ;
		Shot_ptr = 0 ;
		VS_USER_FAIL = 0 ;
		Dcon_Work_Init() ;
		search_init() ;
		search_move() ;
		dcon_tk_w.timer[0] = 0 ;
	}
}

/* the third choice: after the wait, mode 3 */
void lobby_act_11_05( void )
{
	Uint16 cmd ;

	chat_msg_disp() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_REQ_CNT :
			Acc_WaitJoin() ;
			break ;
		case NC_ROOM_OUT :
			Acc_RoomRemove() ;
			COM_R_No_2 = 6 ;
			COM_R_No_3 = 0 ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	dcon_tk_w.timer[0] -- ;
	if( dcon_tk_w.timer[0] < 0 ){
		COM_R_No_1 = 3 ;
		COM_R_No_2 = 0 ;
		Shot_ptr = 0 ;
		Cursor_ptr1 = 0 ;
		PS_shot_flag = 0 ;
		VS_USER_FAIL = 0 ;
		Send_Req_MatchingEntry() ;
		wait_join ++ ;
	}
}

/* the way back: a message shown, the server told, its answer */
void lobby_act_11_06( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 92 ;
		nwSetEff_FreeDialog( 20, anser_string ) ;
	case 1 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
	case 2 :
		COM_R_No_3 ++ ;
		Send_Req_RoomExit() ;
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_EXIT :
			if( Check_RequestResult() == 0 ){
				COM_R_No_1 = 2 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
			} else {
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				tk_erase_dialog( 20 ) ;
			}
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_REQ_CNT :
			Acc_WaitJoin() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* mode 3: the server's messages, then the second choice's window, the choice or the cursor */
void lobby_act_03_00( void )
{
	Uint16 cmd ;

	chat_msg_disp() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_REQ_CNT :
			Acc_WaitJoin() ;
			break ;
		case NC_MATCH :
			To_ReadyBattle() ;
			return ;
		case NC_WAIT :
			if( Check_RequestResult() == 0 ){
			} else {
				COM_R_No_1 = 11 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
			}
			break ;
		case NC_ROOM_OUT :
			Acc_RoomRemove() ;
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			return ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			}
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( COM_R_No_4 ){
		edit_chat_msg() ;
		return ;
	}
	if( tk_sw_on_ck( 0x1010 ) && Cursor_ptr1 == 2 ){
		Send_Req_MatchingEntryCancel() ;
		COM_R_No_2 ++ ;
		PS_shot_flag = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	} else if( kb_input_ck() ){
		COM_R_No_4 ++ ;
		COM_R_No_5 = 0 ;
	} else if( tk_sw_on_ck( KEY_LEFT ) ){
		if( Cursor_ptr1 == 2 ){
			Cursor_ptr1 = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
	} else if( tk_sw_on_ck( KEY_RIGHT ) || tk_sw_on_ck( KEY_MK ) ){
		if( !Cursor_ptr1 ){
			Cursor_ptr1 = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
	}
}

/* waiting: the server's messages, the answer to the fight asked for */
void lobby_act_03_01( void )
{
	Uint16 cmd ;

	chat_msg_disp() ;
	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_CALLED :
		Acc_ChatMessage() ;
		break ;
	case NC_ENTRY_STATE :
		Acc_TournamentStatus() ;
		break ;
	case NC_ROOM_PEOPLE :
		Acc_RoomJoin() ;
		break ;
	case NC_MATCH :
		To_ReadyBattle() ;
		return ;
	case NC_WAIT :
		if( Check_RequestResult() == 0 ){
			COM_R_No_1 = 11 ;
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			if( wait_join ) wait_join -- ;
		} else {
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
		}
		break ;
	case NC_ROOM_OUT :
		Acc_RoomRemove() ;
		COM_R_No_2 = 2 ;
		COM_R_No_3 = 0 ;
		return ;
	default :
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the fight called off: the server's messages, a message shown, the server told */
void lobby_act_03_02( void )
{
	Uint16 cmd ;

	chat_msg_disp() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_REQ_CNT :
			Acc_WaitJoin() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_MATCH :
			To_ReadyBattle() ;
			return ;
		case NC_ROOM_EXIT :
			if( Check_RequestResult() == 0 ){
				COM_R_No_1 = 2 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
			} else {
				COM_R_No_1 = 11 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
			}
			return ;
		case NC_WAIT :
			if( Check_RequestResult() == 0 ){
				COM_R_No_3 = 3 ;
			} else {
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 92 ;
		nwSetEff_FreeDialog( 20, anser_string ) ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
		tk_erase_dialog( 20 ) ;
		Send_Req_MatchingEntryCancel() ;
		break ;
	case 2 :
		break ;
	case 3 :
		COM_R_No_3 ++ ;
		Send_Req_RoomExit() ;
		break ;
	case 4 :
		break ;
	}
}

/* the server's answers: the next step */
void Hall_search_request( void )
{
	Send_CallRequest( 0 ) ;
	COM_R_No_2 ++ ;
	SearchErrorNo = COM_R_No_3 = 0 ;
}

void Koso_message_request( void )
{
	Send_CallRequest( 1 ) ;
	if( VS_SEARCH_FLAG == 0 ){
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
	} else {
		HC_R_No_0 ++ ;
		HC_R_No_1 = 0 ;
	}
	SearchErrorNo = 0 ;
}

void Request_UserSite( void )
{
	Send_Req_UserSite() ;
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	SearchErrorNo = 0 ;
}

void Reqest_SiteMovement( void )
{
	Send_Req_SiteMovement() ;
	COM_R_No_2 = 4 ;
	COM_R_No_3 = 0 ;
	SearchErrorNo = 0 ;
}

/* back to the room the fight was asked from */
void Move_PreferenceRoom( void )
{
	Uint16 no ;

	COM_R_No_1 = 11 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	net_cursor = 0 ;
	dcon_tk_w.timer[0] = 0 ;
	wait_join = 0 ;
	RoomErrorFlag = 0 ;
	Dcon_Work_Init() ;
	net_vs_room_set() ;
	CHAT_LOG_VIEW = 0 ;
	chat_msg_clean() ;
	memset( RoomInfo, 0, sizeof( RoomInfo ) ) ;
	no = Unit2ClientUnit( 10, Site_info.room ) ;
	RoomInfo[no].no = Site_info.room ;
	RoomInfo[no].known = 0 ;
	RoomInNo = no ;
	RoomPageNo = ( Site_info.room - 1 ) / 10 ;
	Send_Req_TournamentStatus() ;
	Send_Req_RoomTitle( Site_info.room ) ;
	Send_Req_RoomJoin( Site_info.room ) ;
}

/* the mode's first step again */
void Return_BattleApplyMode( void )
{
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	SearchErrorNo = 0 ;
	search_init() ;
	search_move() ;
}

/* the fight off: back to the room, or to mode 1 */
void Hall_search_return( void )
{
	if( VS_SEARCH_FLAG == 0 ){
		if( COM_R_No_1 != 7 ){
			COM_R_No_2 = 3 ;
			COM_R_No_3 = 0 ;
			wait_join = 0 ;
			Send_Req_TournamentStatus() ;
			Send_Req_WaitJoin() ;
		} else {
			COM_R_No_1 = 1 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
		}
		ROOM_EXIT_FLAG = 0 ;
	} else {
		switch( VS_SEARCH_FLAG ){
		case 1 :
			HC_R_No_0 = 3 ;
			break ;
		default :
			HC_R_No_0 = 7 ;
			break ;
		}
		HC_R_No_1 = 0 ;
	}
}

/* mode 4: the server's messages until the fight is ready */
void lobby_act_04_00( void )
{
	Uint16 cmd ;
	char buf[8] ;	/* not used */

	if( Check_CallSign() ) return ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_CALL_ANS :
			if( Hear_Come_Enable ){
				Acc_CallSign() ;
				return ;
			} else Send_Ans_CallSigh( 2 ) ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
			break ;
		}
	}
	search_move() ;
}

/* the fight asked for: the answer, then the wait for a key or the time */
void lobby_act_04_01( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_MATCH :
			To_ReadyBattle() ;
			return ;
		case NC_FIND :
			if( Acc_UserSite() ){
				dcon_tk_w.timer[0] = 600 ;
				COM_R_No_3 = 1 ;
				SearchErrorNo = 1 ;
				return ;
			}
			dcon_tk_w.timer[0] = 600 ;
			COM_R_No_2 = 4 ;
			COM_R_No_3 = 0 ;
			SearchErrorNo = 2 ;
			return ;
		case NC_CALL :
			if( Acc_Ans_CallRequest() ){
				dcon_tk_w.timer[0] = 600 ;
				COM_R_No_3 = 1 ;
				SearchErrorNo = 1 ;
				return ;
			} else {
				dcon_tk_w.timer[0] = 600 ;
				COM_R_No_3 = 1 ;
				SearchErrorNo = 1 ;
				return ;
			}
		case NC_FIGHT_REQ :
			if( Acc_SiteMovement() ){ }
			dcon_tk_w.timer[0] = 600 ;
			COM_R_No_3 = 1 ;
			SearchErrorNo = 1 ;
			return ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			default :
				if( VS_USER_FAIL ){
					To_VsUserLost() ;
					return ;
				} else recv_data_lost( &cmd ) ;
			}
		}
		if( -- dcon_tk_w.timer[0] < 0 ){
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			VS_USER_FAIL = 0 ;
			return ;
		}
		if( dcon_tk_w.timer[0] < 540 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			VS_USER_FAIL = 0 ;
			return ;
		}
		break ;
	}
	search_move() ;
}

/* the screen faded out, then the mode's first step */
void lobby_act_04_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
		break ;
	case 1 :
		if( ++ dcon_tk_w.timer[0] >= 20 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 0 ;
			Dcon_Work_Init() ;
			search_init() ;
			search_move() ;
		}
		break ;
	case 2 :
		if( ++ dcon_tk_w.timer[0] >= 20 ){
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
		}
		break ;
	}
}

/* back to the room's mode */
void lobby_act_04_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
	}
	COM_R_No_1 = 11 ;
	COM_R_No_2 = 1 ;
	COM_R_No_3 = 0 ;
	net_cursor = 0 ;
}

/* the answer to the fight, then the wait for a key or the time */
void lobby_act_04_04( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_FIGHT_REQ :
			if( Acc_SiteMovement() ){
				dcon_tk_w.timer[0] = 600 ;
				COM_R_No_3 = 1 ;
				SearchErrorNo = 2 ;
			} else {
				dcon_tk_w.timer[0] = 600 ;
				COM_R_No_3 = 1 ;
				SearchErrorNo = 1 ;
			}
			return ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			default :
				if( VS_USER_FAIL ){
					To_VsUserLost() ;
					return ;
				} else recv_data_lost( &cmd ) ;
			}
		}
		if( -- dcon_tk_w.timer[0] >= 0 ){
			if( dcon_tk_w.timer[0] >= 540 || !( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ) break ;
		}
		if( SearchErrorNo == 1 ) Move_PreferenceRoom() ;
		else {
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			Dcon_Work_Init() ;
			search_init() ;
			search_move() ;
		}
		VS_USER_FAIL = 0 ;
		return ;
	default :
		break ;
	}
	search_move() ;
}

/* the screen faded out, then the mode's first step */
void lobby_act_04_05( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
		break ;
	case 1 :
		if( ++ dcon_tk_w.timer[0] >= 20 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 0 ;
			Dcon_Work_Init() ;
			search_init() ;
			search_move() ;
		}
		break ;
	case 2 :
		if( ++ dcon_tk_w.timer[0] >= 20 ){
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
		}
		break ;
	}
}

/* modes 5 and 6: the kind of fight sent, the server's answer */
void lobby_act_05_00( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		VS_USER_FAIL = 0 ;
		if( COM_R_No_1 == 5 ){
			Site_info.game = 1 ;
			Site_info.req_kind = 2 ;
		} else {
			Site_info.game = 1 ;
			Site_info.req_kind = 3 ;
		}
		Site_info.room = 1 ;
		Send_Req_SiteMovement() ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_FIGHT_REQ :
			if( Check_RequestResult() == 0 ){
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				Send_Req_MatchingEntry() ;
				break ;
			} else {
				COM_R_No_1 = 1 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
			}
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* waiting for a fight: the server's messages, the cursor, the fight asked for */
void lobby_act_05_01( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_MATCH :
			To_ReadyBattle() ;
			break ;
		case NC_WAIT :
			if( Check_RequestResult() == 0 ) COM_R_No_3 = 1 ;
			else {
				COM_R_No_2 = 3 ;
				COM_R_No_3 = 0 ;
				dcon_tk_w.timer[0] = 0 ;
			}
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
		return ;
	}
	if( tk_sw_on_ck( KEY_LEFT ) && net_cursor ){
		net_cursor = 0 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( KEY_RIGHT ) && !net_cursor || tk_sw_on_ck( KEY_MK ) && !net_cursor ){
		net_cursor = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( 0x1010 ) && net_cursor && COM_R_No_3 ){
		Send_Req_MatchingEntryCancel() ;
		COM_R_No_2 = 2 ;
		COM_R_No_3 = 0 ;
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		Wait_cancel_flag = 1 ;
	}
}

/* the fight asked for: the server's answer */
void lobby_act_05_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_LOBBY_PEOPLE :
		Acc_LobbyJoin() ;
		break ;
	case NC_MATCH :
		To_ReadyBattle() ;
		break ;
	case NC_WAIT :
		if( Check_RequestResult() == 0 ){
			COM_R_No_2 = 3 ;
			COM_R_No_3 = 0 ;
			dcon_tk_w.timer[0] = 0 ;
			Wait_cancel_flag = 2 ;
		} else {
			COM_R_No_2 -- ;
			Wait_cancel_flag = 0 ;
		}
		break ;
	default :
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the wait called off: the server told, its answer */
void lobby_act_05_03( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Site_info.game = 1 ;
		Site_info.req_kind = 0 ;
		Site_info.room = 0 ;
		Send_Req_SiteMovement() ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_FIGHT_REQ :
			if( Check_RequestResult() == 0 ){
				COM_R_No_1 = 1 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
			}
			return ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* the line to the other side lost: mode 16 */
void To_ReadyBattle( void )
{
	COM_R_No_1 = 16 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	BATTLE_CNT = WIN_CNT = LOSE_CNT = DRAW_CNT = 0 ;
	BATTLE_SCORE = 0 ;
}

/* mode 16: its steps */
void lobby_act_16( void )
{
	static void ( *net_16_jmp[] )( void ) = {
		lobby_act_16_00, lobby_act_16_01, lobby_act_16_02, lobby_act_16_03,
	} ;

	net_16_jmp[COM_R_No_2]() ;
}

/* the message that the line was lost, and its menu */
void lobby_act_16_00( void )
{
	Uint16 cmd ;

	COM_R_No_2 ++ ;
	net_cursor = 3 ;
	dcon_tk_w.timer[0] = 600 ;
	PS_shot_flag = 0 ;
	Dcon_Work_Init() ;
	tk_disp_dialog5( &net_cursor ) ;
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	if( VS_USER_FAIL ) To_VsUserLost() ;
}

/* the menu: a choice, or the time up */
void lobby_act_16_01( void )
{
	Uint16 cmd ;

	dcon_tk_w.timer[0] -- ;
	if( tk_sw_on_ck( 0x1010 ) || dcon_tk_w.timer[0] <= 0 ){
		COM_R_No_2 ++ ;
		PS_shot_flag = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		Send_Req_PlayerSide( net_cursor ) ;
	} else if( tk_sw_on_ck( KEY_LEFT ) ){
		if( net_cursor == 3 ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_cursor == 2 ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
	} else if( tk_sw_on_ck( KEY_RIGHT ) ){
		if( net_cursor == 3 ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_cursor == 1 ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
	}
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	if( VS_USER_FAIL ) To_VsUserLost() ;
}

/* the server's answers to the choice, then the screen faded out */
void lobby_act_16_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_SIDE :
			Acc_PlayerSide() ;
			Send_Req_VsPlayerInfomation() ;
			break ;
		case NC_RIVAL :
			Acc_VsPlayerInfomation() ;
			Send_Req_RuleData() ;
			break ;
		case NC_RULES :
			Acc_RuleData() ;
			Send_Req_BattleCode() ;
			break ;
		case NC_FIGHT_TIME :
			Acc_BattleCode() ;
			USER_PL_ID -- ;
			if( !USER_PL_ID ){
				Send_Req_MatchingTelNumber() ;
				break ;
			}
			COM_R_No_2 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		case NC_DIAL_NO :
			Acc_MatchingTelNumber() ;
			COM_R_No_2 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( VS_USER_FAIL ) To_VsUserLost() ;
}

/* after the fade, the network game's menu again */
void lobby_act_16_03( void )
{
	Uint16 cmd ;

	dcon_tk_w.timer[0] -- ;
	if( dcon_tk_w.timer[0] < 0 ){
		To_DirectConnect() ;
		Dcon_Work_Init() ;
		vs_char_set() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		return ;
	}
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	if( VS_USER_FAIL ) To_VsUserLost() ;
}

/* the line to the server lost or a fight's call to answer: 1 when the step is taken over */
Sint32 Check_CallSign( void )
{
	if( VS_SEARCH_FLAG || manager_message_flag && Hear_Come_Enable ){
		lobby_act_search() ;
		return 1 ;
	}
	return 0 ;
}

/* the fight's call: a key, then its count */
void lobby_act_10_00( void )
{
	switch( HC_R_No_1 ){
	case 0 :
		if( herecome_open( 0 ) == 0 ) return ;
		HC_R_No_1 ++ ;
		HC_timer = 10 ;
		break ;
	case 1 :
		HC_timer -- ;
		if( HC_timer ) return ;
		HC_R_No_0 ++ ;
		HC_R_No_1 = 0 ;
		HC_timer = 0 ;
		HC_ng_timer = 1800 ;
		break ;
	}
}

VEC3 net_sec_pos = { 498.0f, 140.0f, 1.0f } ;	/* where the seconds left are shown */

/* the fight's call: the server's messages, the choice and the seconds left */
void lobby_act_10_01( void )
{
	Uint16 cmd ;
	char buf[32] ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
	}
	if( tk_ns_lever_ck( &HC_cursor, 2, SEL_LR_STOP ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( KEY_MK ) && ( HC_cursor == 0 || HC_cursor == 1 ) ){
		HC_cursor = 2 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	sprintf( buf, "%2d", HC_ng_timer / 60 ) ;
	font_print( 498.0f, net_sec_pos.y, 858.0f, buf ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	HC_ng_timer -- ;
	if( HC_ng_timer <= 0 ){
		HC_ng_flag = 1 ;
		HC_cursor = 2 ;
	}
	if( tk_sw_on_ck( 0x1010 ) || HC_ng_flag ){
		HC_R_No_0 ++ ;
		HC_input_signal = 1 ;
		dcon_tk_w.timer[0] = 16 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	}
}

/* the fight's call answered, after the wait */
void lobby_act_10_02( void )
{
	dcon_tk_w.timer[0] -- ;
	if( dcon_tk_w.timer[0] < 0 ){
		HC_input_signal = 0 ;
		if( !HC_cursor && !HC_ng_flag ){
			To_ReadyBattle() ;
			Play_Junle = 0 ;
			Send_Ans_CallSigh( 1 ) ;
		} else if( HC_cursor == 1 && !HC_ng_flag ){
			HC_R_No_0 = 4 ;
			HC_R_No_1 = 0 ;
			Send_Ans_CallSigh( 0 ) ;
		} else if( HC_cursor == 2 || HC_ng_flag ){
			HC_R_No_0 = 3 ;
			Send_Ans_CallSigh( 0 ) ;
		}
	}
}

/* a mode set up as it is entered */
void lobby_act_10_03( void )
{
	dcon_tk_w.timer[0] = 0 ;
	VS_SEARCH_FLAG = 0 ;
	HC_ng_flag = 0 ;
	HC_input_ok = 0 ;
	HC_input_signal = 0 ;
	HC_ng_timer = 0 ;
	HC_cursor = 0 ;
	HC_cursor1 = 0 ;
	HC_R_No_0 = 0 ;
	HC_R_No_1 = 0 ;
	HC_R_No_2 = 0 ;
	HC_R_No_3 = 0 ;
	Dcon_Work_Init() ;
	screen_init() ;
	switch( COM_R_No_1 ){
	case 1 :
		tk_dcon_in_junle() ;
		break ;
	case 2 :
		net_vs_room_obj_init() ;
		net_vs_room_obj() ;
		break ;
	case 11 :
		wait_join = 0 ;
		Send_Req_WaitJoin() ;
		net_vs_room_set() ;
		COM_R_No_4 = 0 ;
		COM_R_No_3 = 0 ;
		memset( net_kbd_text, 0, 128 ) ;
		Send_Req_RoomJoin( RoomInfo[RoomInNo].no ) ;
		break ;
	case 3 :
		break ;
	case 4 :
	case 7 :
		search_init() ;
		search_move() ;
		break ;
	case 5 :
		break ;
	case 6 :
		break ;
	case 8 :
		Set_DispPrivateStatus() ;
		break ;
	case 13 :
		tk_dcon_junle_sel() ;
		break ;
	case 17 :
	case 18 :
	case 19 :
	case 20 :
		break ;
	case 21 :
		memset( &network_work, 0, sizeof( network_work ) ) ;
		nwSetMenu_LobbyTop( &network_work ) ;
		break ;
	case 24 :
		memset( &network_work, 0, sizeof( network_work ) ) ;
		network_work.sel_no = lobby_cursor[1] ;
		nwSetMenu_DataBase( &network_work ) ;
		break ;
	case 22 :
		memset( &network_work, 0, sizeof( network_work ) ) ;
		nwSetMenu_Infomation( &network_work ) ;
		break ;
	case 23 :
		memset( &network_work, 0, sizeof( network_work ) ) ;
		network_work.routine_0 = 1 ;
		nwSetChar_RulesAndRegulation( &network_work ) ;
		break ;
	case 25 :
		memset( &network_work, 0, sizeof( network_work ) ) ;
		nwSetMenu_DbRanking( &network_work ) ;
		break ;
	case 26 :
		memset( &network_work, 0, sizeof( network_work ) ) ;
		nwSetMenu_DbDownLoad( &network_work ) ;
		break ;
	case 27 :
		memset( &network_work, 0, sizeof( network_work ) ) ;
		nwSetMenu_BalloonMessage( &network_work ) ;
		break ;
	case 28 :
		COM_R_No_2 = 2 ;
		COM_R_No_3 = 0 ;
		memset( &network_work, 0, sizeof( network_work ) ) ;
		memset( net_list_title, 0, 0x300 ) ;
		memset( invitation_button, 0, 5 ) ;
		memset( net_news_titles, 0, 0x280 ) ;
		net_news_cnt = 0 ;
		nwSetMenu_Invitation( &network_work ) ;
		break ;
	}
}

/* the call from the other side: a key, then its count and the name checked */
void lobby_act_10x_00( void )
{
	switch( HC_R_No_1 ){
	case 0 :
		if( herecome_open( 0 ) == 0 ) return ;
		HC_R_No_1 ++ ;
		HC_timer = 10 ;
		Send_Ans_CallSigh( 1 ) ;
		break ;
	case 1 :
		HC_timer -- ;
		if( HC_timer ) break ;
		HC_R_No_0 ++ ;
		HC_R_No_1 = 0 ;
		HC_timer = 0 ;
		if( strncmp( net_riv_id, "CAPCOM", 6 ) ) HC_cursor = 0 ;
		else HC_cursor = 2 ;
		memcpy( SEARCH_ID, net_riv_id, 6 ) ;
		break ;
	}
}

/* the call: the server's messages and the choice, then after the wait its answer */
void lobby_act_10x_01( void )
{
	Uint16 cmd ;

	switch( HC_R_No_1 ){
	case 0 :
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_STATE :
				Acc_RoomStatus() ;
				break ;
			case NC_ROOM_PEOPLE :
				Acc_RoomJoin() ;
				break ;
			case NC_LOBBY_PEOPLE :
				Acc_LobbyJoin() ;
				break ;
			default :
				if( VS_USER_FAIL ){
					To_VsUserLost() ;
					return ;
				} else recv_data_lost( &cmd ) ;
			}
		}
		if( strncmp( net_riv_id, "CAPCOM", 6 ) && tk_ns_lever_ck( &HC_cursor, 2, SEL_LR_STOP ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_MK ) && ( HC_cursor == 0 || HC_cursor == 1 ) ){
			HC_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( 0x1010 ) ){
			HC_R_No_1 ++ ;
			HC_input_signal = 1 ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] >= 0 ) return ;
		HC_input_signal = 0 ;
		switch( HC_cursor ){
		case 0 :
			HC_R_No_0 ++ ;
			HC_R_No_1 = 0 ;
			break ;
		case 1 :
			HC_R_No_0 = 6 ;
			HC_R_No_1 = 0 ;
			break ;
		case 2 :
			Hall_search_return() ;
			break ;
		}
		break ;
	}
}

/* the server's messages, then a short wait */
void lobby_act_10x_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
	}
	switch( HC_R_No_1 ){
	case 0 :
		HC_R_No_1 ++ ;
		dcon_tk_w.timer[0] = 12 ;
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		HC_R_No_0 ++ ;
		HC_R_No_1 = 0 ;
		HC_cursor = 0 ;
		search_init() ;
		message_move() ;
		break ;
	}
}

/* the server's messages */
void lobby_act_10x_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
	}
	message_move() ;
}

/* the answer to the call, then the wait for a key or the time */
void lobby_act_10x_04( void )
{
	Uint16 cmd ;

	switch( HC_R_No_1 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_CALL :
			if( Acc_Ans_CallRequest() ){
				HC_R_No_1 ++ ;
				SearchErrorNo = 2 ;
				dcon_tk_w.timer[0] = 300 ;
			} else {
				HC_R_No_1 ++ ;
				SearchErrorNo = 1 ;
				dcon_tk_w.timer[0] = 300 ;
			}
			return ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_STATE :
				Acc_RoomStatus() ;
				break ;
			case NC_LOBBY_PEOPLE :
				Acc_LobbyJoin() ;
				break ;
			case NC_ROOM_PEOPLE :
				Acc_RoomJoin() ;
				break ;
			default :
				if( VS_USER_FAIL ){
					To_VsUserLost() ;
					return ;
				} else recv_data_lost( &cmd ) ;
			}
		}
		if( -- dcon_tk_w.timer[0] < 0 ){
			HC_R_No_0 ++ ;
			HC_R_No_1 = 0 ;
			VS_USER_FAIL = 0 ;
			if( SearchErrorNo == 1 ) Hall_search_return() ;
			return ;
		}
		if( dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			HC_R_No_0 ++ ;
			HC_R_No_1 = 0 ;
			VS_USER_FAIL = 0 ;
			if( SearchErrorNo == 1 ) Hall_search_return() ;
			return ;
		}
		break ;
	}
	message_move() ;
}

/* the server's messages, then the screen faded out */
void lobby_act_10x_05( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
	}
	switch( HC_R_No_1 ){
	case 0 :
		HC_R_No_1 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		break ;
	case 1 :
		if( ++ dcon_tk_w.timer[0] < 20 ) return ;
		HC_R_No_1 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		Dcon_Work_Init() ;
		search_init() ;
		message_move() ;
		break ;
	case 2 :
		if( ++ dcon_tk_w.timer[0] >= 20 ){
			HC_R_No_0 = 3 ;
			HC_R_No_1 = 0 ;
		}
		break ;
	}
}

/* the name asked about: kept off or let on, with its messages */
void lobby_act_10x_06( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	switch( HC_R_No_1 ){
	case 0 :
		HC_R_No_1 ++ ;
		HC_cursor1 = 1 ;
		dcon_tk_w.timer[0] = 32 ;
		if( VS_SEARCH_FLAG == 1 ) tk_disp_dialog2( 96, &HC_cursor1 ) ;
		else tk_disp_dialog2( 93, &HC_cursor1 ) ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) HC_R_No_1 ++ ;
		break ;
	case 2 :
		if( tk_ns_lever_ck( &HC_cursor1, 1, SEL_UD_STOP ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_MK ) && !HC_cursor1 ){
			HC_cursor1 = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( 0x1010 ) ){
			dialog_signal = 1 ;
			HC_R_No_1 ++ ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			if( HC_cursor1 ){
				Hall_search_return() ;
				break ;
			}
			HC_R_No_1 = 4 ;
			dcon_tk_w.timer[0] = 12 ;
			if( VS_SEARCH_FLAG == 1 ) tk_erase_dialog( 96 ) ;
			else tk_erase_dialog( 93 ) ;
			if( ( VS_SEARCH_FLAG == 1 ? tk_blacklist_add( search_black_list, net_riv_id ) : tk_blacklist_add( message_black_list, net_riv_id ) ) == 0 ) break ;
			HC_R_No_1 = 5 ;
		}
		break ;
	case 4 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		HC_R_No_1 = 6 ;
		dcon_tk_w.timer[0] = 332 ;
		if( VS_SEARCH_FLAG == 1 ) tk_disp_dialog( 97 ) ;
		else tk_disp_dialog( 94 ) ;
		break ;
	case 5 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		HC_R_No_1 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		tk_disp_dialog( 111 ) ;
		break ;
	case 6 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 298 && tk_sw_on_ck( 0x1030 ) ) Hall_search_return() ;
		break ;
	}
}

/* the call sent: a key, then the seconds left shown */
void lobby_act_10xx_00( void )
{
	char buf[32] ;

	switch( HC_R_No_1 ){
	case 0 :
		HC_R_No_1 ++ ;
		fight_appear() ;
		Send_Ans_ManagerMessage( 0 ) ;
		break ;
	case 1 :
		if( herecome_open( 0 ) == 0 ) return ;
		HC_R_No_1 ++ ;
		HC_timer = 600 ;
		break ;
	case 2 :
		HC_timer -- ;
		if( HC_timer == 0 ){
			HC_R_No_0 ++ ;
			HC_R_No_1 = 0 ;
			HC_timer = 0 ;
			HC_cursor = 0 ;
		}
		font_col_set( FONT_WHITE ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
		sprintf( buf, "%2d", HC_timer / 60 ) ;
		font_print( 498.0f, net_sec_pos.y, 858.0f, buf ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
		break ;
	}
}

/* the call sent: the server's messages and the choice, then after the wait the mode set up again */
void lobby_act_10xx_01( void )
{
	Uint16 cmd ;

	switch( HC_R_No_1 ){
	case 0 :
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_STATE :
				Acc_RoomStatus() ;
				break ;
			case NC_ROOM_PEOPLE :
				Acc_RoomJoin() ;
				break ;
			case NC_LOBBY_PEOPLE :
				Acc_LobbyJoin() ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
			}
		}
		if( tk_ns_lever_ck( &HC_cursor, 1, SEL_LR_STOP ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_MK ) && !HC_cursor ){
			HC_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( 0x1010 ) && HC_cursor == 1 ){
			HC_R_No_1 ++ ;
			HC_input_signal = 1 ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			HC_input_signal = 0 ;
			Send_Ans_ManagerMessage( 1 ) ;
			manager_message_flag = 0 ;
			lobby_act_10_03() ;
		}
		break ;
	}
}

/* both lists of names cleared */
void tk_blacklist_init( void )
{
	memset( message_black_list, 0, sizeof( message_black_list ) ) ;
	memset( search_black_list, 0, sizeof( search_black_list ) ) ;
}

/* 1 when the name is on the list */
Sint32 tk_blacklist_check( char list[][32], char *name )
{
	int i ;

	for( i = 0 ; i < 30 ; i ++ ){
		if( list[i][0] ){
			if( strncmp( list[i], name, 6 ) == 0 ) return 1 ;
		}
	}
	return 0 ;
}

/* the name put on the list: 1 when it is full */
Sint32 tk_blacklist_add( char list[][32], char *name )
{
	int i ;

	for( i = 0 ; i < 30 ; i ++ ){
		if( list[i][0] == 0 ){
			strcpy( list[i], name ) ;
			return 0 ;
		}
	}
	return 1 ;
}

/* mode 8: the step to the help */
void lobby_act_08_00( void )
{
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	Set_DispPrivateStatus() ;
}

/* mode 8: the help shown until A or B is pressed */
void lobby_act_08_01( void )
{
	Uint16 cmd ;

	if( Check_CallSign() ) return ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALL_ANS :
			Acc_CallSign() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( tk_sw_on_ck( 0x1010 ) ){
		COM_R_No_2 ++ ;
		Shot_ptr = 1 ;
		dcon_tk_w.timer[0] = 16 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	} else if( tk_sw_on_ck( KEY_MK ) ){
		COM_R_No_2 ++ ;
		dcon_tk_w.timer[0] = 16 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
	}
}

/* mode 8: after the wait, mode 1 */
void lobby_act_08_02( void )
{
	Scrap_RecvData() ;
	if( -- dcon_tk_w.timer[0] == 0 ){
		COM_R_No_1 = 1 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		dcon_tk_w.timer[0] = 0 ;
	}
}

/* the way out of the network game: asked, the line closed, the music and the screen faded */
void lobby_act_09_00( void )
{
	net_exit_flag = 1 ;
	Scrap_RecvData() ;
	switch( COM_R_No_4 ){
	case 0 :
		COM_R_No_4 ++ ;
		COM_R_No_3 = 0 ;
		Vs_Cnt_0 = 1 ;
		screen_init() ;
		tk_disp_dialog2( 33, &Vs_Cnt_0 ) ;
		dcon_tk_w.timer[0] = 0 ;
	case 1 :
		if( dcon_tk_w.timer[0] ++ < 32 ) break ;
		COM_R_No_4 ++ ;
	case 2 :
		if( tk_sw_on_ck( 0x1010 ) ){
			dialog_signal = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( Vs_Cnt_0 == 0 ){
				COM_R_No_4 ++ ;
				break ;
			}
			COM_R_No_0 = net_back_routine_0 ;
			COM_R_No_1 = net_back_routine_1 ;
			COM_R_No_2 = net_back_routine_2 ;
			COM_R_No_3 = net_back_routine_3 ;
			COM_R_No_4 = 0 ;
			COM_R_No_5 = 0 ;
			ROOM_EXIT_FLAG = 0 ;
			tk_erase_dialog( 33 ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			COM_R_No_0 = net_back_routine_0 ;
			COM_R_No_1 = net_back_routine_1 ;
			COM_R_No_2 = net_back_routine_2 ;
			COM_R_No_3 = net_back_routine_3 ;
			COM_R_No_4 = 0 ;
			COM_R_No_5 = 0 ;
			ROOM_EXIT_FLAG = 0 ;
			tk_erase_dialog( 33 ) ;
			break ;
		}
		tk_lever_ck( &Vs_Cnt_0, 1, SEL_UD_STOP ) ;
		break ;
	case 3 :
		COM_R_No_4 ++ ;
		screen_init() ;
		if( net_warning == 0 ){
			dcon_tk_w.timer[0] = 20 ;
			CpSnd_BGM_fade_out( 30, 0 ) ;
			screen_fade_set( 0xffffffff, 20, SCREEN_FADE_OUT ) ;
		} else {
			dcon_tk_w.timer[0] = 1 ;
			sdStrVolumeSetN( 0 ) ;
		}
		net_bgm_on = 0 ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_4 ++ ;
		Dcon_Work_Init() ;
		bg_set( 1 ) ;
		tk_logout_init() ;
		break ;
	case 5 :
		COM_R_No_4 ++ ;
		if( !net_warning ){
			Vs_Cnt_1 = 10 ;
			break ;
		}
		Vs_Cnt_1 = 600 ;
		dummy_fade_in( 0xff000000, 0, 20 ) ;
		tk_bg_set() ;
		Set_ErrorDialog( net_warning ) ;
		break ;
	case 6 :
		if( tk_logout() ) COM_R_No_4 ++ ;
		break ;
	case 7 :
		if( net_warning == 0 ){
			COM_R_No_0 = 16 ;
			COM_R_No_1 = 0 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
			bg_set( 1 ) ;
			COM_RET = -11 ;
			break ;
		}
		if( tk_sw_on_ck( 0x1010 ) ){
			COM_R_No_4 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xffffffff, 20, SCREEN_FADE_OUT ) ;
		}
		break ;
	case 8 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_0 = 16 ;
		COM_R_No_1 = 0 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		COM_RET = -9 ;
		net_warning = 0 ;
		bg_set( 1 ) ;
		break ;
	}
}

/* the network game closed, step by step: 1 when it is */
int net_exit_ck( void )
{
	net_exit_flag = 1 ;
	if( !net_line_up ){
		if( modem_finish() == 0 ){
			net_exit_flag = 0 ;
			return 1 ;
		} else return 0 ;
	}
	switch( net_exit_step ){
	case 0 :
		net_exit_step ++ ;
		tk_logout_init() ;
		break ;
	case 1 :
		if( tk_logout() ) net_exit_step ++ ;
		break ;
	case 2 :
		if( modem_finish() == 0 ) net_exit_step ++ ;
		break ;
	case 3 :
		net_exit_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the line's closing started */
void tk_logout_init( void )
{
	COM_R_No_Logout = 0 ;
	net_line_close_step = 0 ;
}

/* the line closed, step by step: 1 when it is */
Sint32 tk_logout( void )
{
	Sint32 ret = 0 ;

	net_exit_flag = 1 ;
	switch( COM_R_No_Logout ){
	case 0 :
		COM_R_No_Logout ++ ;
		sdStreamStopN() ;
		break ;
	case 1 :
		COM_R_No_Logout ++ ;
		Send_LogOut() ;
		break ;
	case 2 :
		COM_R_No_Logout ++ ;
		Vs_Cnt_0 = 60 ;
		sock_close( net_sock ) ;
		break ;
	case 3 :
		if( -- Vs_Cnt_0 < 0 ){
			COM_R_No_Logout ++ ;
			net_line_close_step = 0 ;
		}
		break ;
	case 4 :
		if( ppp_close() ){
			sdStreamStopN() ;
			ret = 1 ;
		}
		break ;
	}
	return ret ;
}

/* back to mode 9's second step */
void To_TopPage( void )
{
	Dcon_Work_Init() ;
	kbd_act_flag = 0 ;
	COM_R_No_1 = 9 ;
	COM_R_No_2 = 1 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
}

/* the server asked, its answer; or a message, then back to the steps kept */
void lobby_act_09_01( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Send_Req_GoToTop() ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case 0x6208 :
			if( Check_RequestResult() == 0 ){
				COM_R_No_1 = 21 ;
				COM_R_No_2 = 3 ;
				COM_R_No_3 = 0 ;
				ROOM_EXIT_FLAG = 0 ;
			} else {
				To_ErrorLogOut( 2 ) ;
			}
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 20 ) ;
		}
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_0 = net_back_routine_0 ;
			COM_R_No_1 = net_back_routine_1 ;
			COM_R_No_2 = net_back_routine_2 ;
			COM_R_No_3 = net_back_routine_3 ;
			COM_R_No_4 = 0 ;
			COM_R_No_5 = 0 ;
			ROOM_EXIT_FLAG = 0 ;
		}
		break ;
	}
}

/* back to mode 9's third step: 0 the screen cleared */
void To_JunleTopPage( Uint8 a )
{
	if( a == 0 ){
		Dcon_Work_Init() ;
		form_tournament = 0 ;
	} else {
		form_tournament = 1 ;
	}
	kbd_act_flag = 0 ;
	COM_R_No_1 = 9 ;
	COM_R_No_2 = 2 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
}

/* the server asked, its answer; or a message, then back to the steps kept */
void lobby_act_09_02( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Send_Req_GoToTop() ;
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case 0x6208 :
			if( Check_RequestResult() == 0 ){
				COM_R_No_1 = 13 ;
				COM_R_No_2 = 5 ;
				COM_R_No_3 = 0 ;
				ROOM_EXIT_FLAG = 0 ;
			} else {
				To_ErrorLogOut( 2 ) ;
			}
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 20 ) ;
		}
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ){
			COM_R_No_0 = net_back_routine_0 ;
			COM_R_No_1 = net_back_routine_1 ;
			COM_R_No_2 = net_back_routine_2 ;
			COM_R_No_3 = net_back_routine_3 ;
			COM_R_No_4 = 0 ;
			COM_R_No_5 = 0 ;
			ROOM_EXIT_FLAG = 0 ;
		}
		break ;
	}
}

/* the way out of the network game, or the server asked */
void lobby_act_09( void )
{
	if( !COM_R_No_2 ) lobby_act_09_00() ;
	else if( COM_R_No_2 == 1 ) lobby_act_09_01() ;
	else lobby_act_09_02() ;
}

/* mode 14: the call or the line given up, its work cleared */
void To_VsUserLost( void )
{
	COM_R_No_1 = 14 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	VS_SEARCH_FLAG = 0 ;
	VS_USER_FAIL = 0 ;
	HC_ng_flag = 0 ;
	HC_input_ok = 0 ;
	HC_input_signal = 0 ;
	HC_ng_timer = 0 ;
	HC_cursor = 0 ;
	HC_cursor1 = 0 ;
	HC_R_No_0 = 0 ;
	HC_R_No_1 = 0 ;
	HC_R_No_2 = 0 ;
	HC_R_No_3 = 0 ;
}

/* mode 14: the music stopped and the screen faded out */
void lobby_act_14_00( void )
{
	COM_R_No_2 ++ ;
	sdStrVolumeSetN( 0 ) ;
	net_bgm_on = 0 ;
	screen_fade_set( 0xff000000, 1, SCREEN_FADE_OUT ) ;
}

/* the message that the line was lost, faded in */
void lobby_act_14_01( void )
{
	COM_R_No_2 ++ ;
	Vs_Cnt_0 = 0 ;
	Dcon_Work_Init() ;
	tk_bg_set() ;
	tk_disp_dialog( 74 ) ;
	dcon_tk_w.timer[0] = 20 ;
	screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
}

/* the message shown until the time or a key */
void lobby_act_14_02( void )
{
	if( Vs_Cnt_0 ++ >= 600 || Vs_Cnt_0 >= 152 && tk_sw_on_ck( 0x1030 ) ){
		COM_R_No_2 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
	}
}

/* after the fade, back to the room's menu with its music */
void lobby_act_14_03( void )
{
	if( -- dcon_tk_w.timer[0] ) return ;
	if( Play_Junle ) To_tournament_reentry( 3 ) ;
	else {
		To_TopPage() ;
		net_bgm_on = 1 ;
		lobby_sound = 0 ;
		bgm_load( BGM_MENU ) ;
	}
}

/* mode 15: the network game left */
void To_DirectConnect( void )
{
	COM_R_No_1 = 15 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	COM_R_No_6 = 0 ;
	Vs_Cnt_0 = 300 ;
}

/* mode 15: the music faded, then the network game's work reset */
void lobby_act_15( void )
{
	Scrap_RecvData() ;
	switch( COM_R_No_3 ){
	case 0 :
		if( -- Vs_Cnt_0 >= 0 ) break ;
		COM_R_No_3 ++ ;
		Vs_Cnt_0 = 15 ;
		CpSnd_BGM_fade_out2( 15, 0 ) ;
		net_bgm_on = 0 ;
	case 1 :
		if( -- Vs_Cnt_0 >= 0 ) break ;
		if( !Play_Junle ){
			lobby_sound = 0 ;
			bgm_load( BGM_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
		}
		/* the network game cleared, block by block: its steps, the call, the scores, the rival */
		COM_R_No_0 = 4 ;
		COM_R_No_6 = 0 ;
		COM_R_No_5 = 0 ;
		COM_R_No_4 = 0 ;
steps :
		COM_R_No_3 = 0 ;
		COM_R_No_2 = 0 ;
		COM_R_No_1 = 0 ;
call :
		VS_SEARCH_FLAG = 0 ;
		Send_LogOut() ;
		NET_FLAG = 1 ;
		DRAW_CNT = 0 ;
		LOSE_CNT = 0 ;
		WIN_CNT = 0 ;
		BATTLE_CNT = 0 ;
rival :
		BATTLE_SCORE = 0 ;
		get_net_vsconf( net_riv_data ) ;
		net_rule_set( net_rules ) ;
		ReBattle_Max_Set() ;
		break ;
	}
}

/* "entries open" shown while the entries are taken */
void DispTourEntranceString( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( 16 ) ;
	if( Tournament_status ) font_print( 394.0f, 48.0f, 858.0f, "エントリー受付中" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the entry's work cleared, then the entry's first step */
void lobby_act_17_00( void )
{
	Scrap_RecvData() ;
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	memset( net_tour_entry, 0, sizeof( net_tour_entry ) ) ;
	memset( net_draw_round_2, 0, sizeof( net_draw_round_2 ) ) ;
	memset( net_draw_round_3, 0, sizeof( net_draw_round_3 ) ) ;
	memset( net_draw_buf, 0, sizeof( net_draw_buf ) ) ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	memset( net_tour_text, 0, sizeof( net_tour_text ) ) ;
	memset( net_entry_text, 0, sizeof( net_entry_text ) ) ;
	net_cursor = 0 ;
	Shot_ptr = 0 ;
	Tour_exit_flag = 0 ;
	Tr_matching_chat = 0 ;
	Tour_start_flag = 0 ;
	lobby_sound = 0 ;
	FirstEntryNo = 1 ;
	EntryDispCount = 0 ;
	EntryPageNo = 0 ;
	switch( Tournament_status ){
	case 0 :
	case 1 :
		Send_Req_TrTitle() ;
		tk_tournament_entrance() ;
		break ;
	case 2 :
	case 3 :
		To_TournamentGallery() ;
		break ;
	}
}

/* the entry: the server's messages */
void lobby_act_17_01( void )
{
	Uint16 cmd ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_TOUR_TEXT :
			Acc_TourTitle() ;
			Send_Req_TrGameRule() ;
			break ;
		case NC_ENTRY_TEXT :
			Acc_TrGameRule() ;
			COM_R_No_2 ++ ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the entry: its list asked for, or its menu */
void lobby_act_17_02( void )
{
	DispTourEntranceString() ;
	if( Tournament_status == 1 ){
		COM_R_No_2 ++ ;
		Send_Req_TrEntryList( FirstEntryNo ) ;
	} else {
		COM_R_No_2 += 2 ;
		Send_Req_TournamentStatus() ;
	}
}

/* the entry: the list's pages taken from the server */
void lobby_act_17_03( void )
{
	Uint16 cmd ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_NO :
			Acc_TrEntryList( 0 ) ;
			FirstEntryNo ++ ;
			EntryDispCount ++ ;
			if( FirstEntryNo > ENTRY_MAX || EntryDispCount > 7 ) COM_R_No_2 ++ ;
			else COM_R_No_2 -- ;
			break ;
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			To_TournamentGallery() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the entry's menu: the server's messages, the choice, the keys and the keyboard */
void lobby_act_17_04( void )
{
	Uint16 cmd ;
	Uint8 kind ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			kind = Tournament_status ;
			Acc_TournamentStatus() ;
			if( kind == 1 && Tournament_status == 0 ){
				To_TournamentFailure() ;
			} else if( kind == 0 && Tournament_status == 1 ){
				FirstEntryNo = 1 ;
				EntryDispCount = 0 ;
				EntryPageNo = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
			} else if( Tournament_status == 2 ){
				To_TournamentGallery() ;
			}
			return ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			To_TournamentGallery() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( net_cursor ){
	case 0 :
		if( tk_sw_OK_ck() ){
			Shot_ptr = 1 ;
			dcon_tk_w.timer[0] = 20 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( Tournament_status == 0 ){
				COM_R_No_2 = 8 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 104 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 104 ) ;
			} else {
				Send_Req_TourEntry() ;
				COM_R_No_2 += 2 ;
				COM_R_No_3 = 0 ;
			}
		} else if( tk_sw_CANCEL_ck() ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( tk_sw_OK_ck() ){
			Shot_ptr = 1 ;
			dcon_tk_w.timer[0] = 20 ;
			To_TournamentExit() ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 2 :
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			if( Tournament_status == 1 ){
				if( ++ EntryPageNo > EntryPageMax ){
					EntryPageNo = EntryPageMax ;
					break ;
				}
				FirstEntryNo = EntryPageNo * 8 + 1 ;
				EntryDispCount = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			if( Tournament_status == 1 ){
				if( -- EntryPageNo < 0 ){
					EntryPageNo = 0 ;
					break ;
				}
				FirstEntryNo = EntryPageNo * 8 + 1 ;
				EntryDispCount = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		} else if( tk_sw_CANCEL_ck() ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			return ;
		} else if( net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	}
}

/* mode 17: the entry's message, kept from the mode it was called in */
void To_TournamentExit( void )
{
	RoomErrorFlag = COM_R_No_1 ;
	COM_R_No_1 = 17 ;
	COM_R_No_2 = 5 ;
	COM_R_No_3 = 0 ;
	Send_Req_TournamentStatus() ;
}

/* mode 17: the mode called from shown, the server's messages */
void lobby_act_17_05( void )
{
	Uint16 cmd ;

	if( RoomErrorFlag == 17 ) DispTourEntranceString() ;
	else if( RoomErrorFlag == 18 ) DispTourLobbyString() ;
	else if( RoomErrorFlag == 19 ) DispTourLobbyString2() ;
	else if( RoomErrorFlag == 20 ) DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			Send_Req_TrInfomation() ;
			Send_Req_TrEntryJoin() ;
			break ;
		case NC_LOBBY_MES :
			Acc_TrInfomation() ;
			if( lobby_sound ){
				sdStrVolumeSetN( 0 ) ;
				net_bgm_on = 1 ;
				lobby_sound = 0 ;
				bgm_load( BGM_MENU ) ;
			}
			To_JunleTopPage( 1 ) ;
			RoomErrorFlag = 0 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the entry sent: the server's answer */
void lobby_act_17_06( void )
{
	Uint16 cmd ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY :
			switch( Acc_TourEntry() ){
			case 1 :
				COM_R_No_2 = 8 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 103 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 103 ) ;
				break ;
			case 0 :
				Tournament_status = 1 ;
				COM_R_No_1 = 18 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				dcon_tk_w.timer[0] = 0 ;
				return ;
			case 2 :
				COM_R_No_2 = 8 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 105 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 105 ) ;
				break ;
			case 3 :
				Tournament_status = 0 ;
				COM_R_No_2 = 8 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 104 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 104 ) ;
				break ;
			case 4 :
				break ;
			}
			Send_Req_TournamentStatus() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* mode 18 */
void lobby_act_17_07( void )
{
	Scrap_RecvData() ;
	COM_R_No_1 = 18 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
}

/* the entry's message: the server's messages, then after a key or the time the step it leads to */
void lobby_act_17_08( void )
{
	Uint16 cmd ;
	Uint8 kind ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			kind = Tournament_status ;
			Acc_TournamentStatus() ;
			if( kind == 1 && Tournament_status == 0 ){
				COM_R_No_3 = 2 ;
				dcon_tk_w.timer[0] = 32 ;
				tk_erase_dialog( RoomErrorFlag ) ;
			} else if( kind == 0 && Tournament_status == 1 ){
				COM_R_No_3 = 3 ;
				dcon_tk_w.timer[0] = 32 ;
				tk_erase_dialog( RoomErrorFlag ) ;
			} else if( Tournament_status == 2 ){
				COM_R_No_3 = 1 ;
				dcon_tk_w.timer[0] = 32 ;
				tk_erase_dialog( RoomErrorFlag ) ;
			}
			break ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			COM_R_No_3 = 1 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( RoomErrorFlag ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		if( Vs_Cnt_0 ++ >= 300 || Vs_Cnt_0 >= 60 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_2 = 4 ;
			COM_R_No_3 = 0 ;
			tk_erase_dialog( RoomErrorFlag ) ;
			Send_Req_TournamentStatus() ;
			Shot_ptr = 0 ;
			RoomErrorFlag = 0 ;
		}
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ){
			To_TournamentGallery() ;
			Shot_ptr = 0 ;
			RoomErrorFlag = 0 ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ){
			To_TournamentFailure() ;
			RoomErrorFlag = 0 ;
			Shot_ptr = 0 ;
		}
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ){
			FirstEntryNo = 1 ;
			EntryDispCount = 0 ;
			EntryPageNo = 0 ;
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
			RoomErrorFlag = 0 ;
			Shot_ptr = 0 ;
		}
		break ;
	}
}

/* mode 17's ninth step: the entries closed */
void To_TournamentFailure( void )
{
	COM_R_No_1 = 17 ;
	COM_R_No_2 = 9 ;
	COM_R_No_3 = 0 ;
	Tr_matching_chat = 0 ;
	kbd_exit() ;
	CHAT_LOG_VIEW = 0 ;
	rest_entry_time = 0 ;
	Vs_Cnt_0 = 0 ;
	tk_disp_dialog( 109 ) ;
}

/* the entries closed: the server's messages, the message, then back to the room */
void lobby_act_17_09( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		Scrap_RecvData() ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				Send_Req_TrInfomation() ;
				break ;
			case NC_LOBBY_MES :
				Acc_TrInfomation() ;
				COM_R_No_3 ++ ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 109 ) ;
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ) To_JunleTopPage( 1 ) ;
		break ;
	}
}

/* mode 17's tenth step: the tournament closed */
void To_TournamentClose( void )
{
	COM_R_No_1 = 17 ;
	COM_R_No_2 = 10 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	Tournament_status = 0 ;
	Tour_exit_flag = 1 ;
	kbd_exit() ;
	CHAT_LOG_VIEW = 0 ;
	Vs_Cnt_0 = 0 ;
	tk_disp_dialog( 107 ) ;
}

/* the tournament closed: the server's messages, the message, then back to the room with its music */
void lobby_act_17_10( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		Scrap_RecvData() ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				Send_Req_TrInfomation() ;
				break ;
			case NC_LOBBY_MES :
				Acc_TrInfomation() ;
				COM_R_No_3 ++ ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 107 ) ;
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			if( lobby_sound ){
				sdStrVolumeSetN( 0 ) ;
				net_bgm_on = 1 ;
				lobby_sound = 0 ;
				bgm_load( BGM_MENU ) ;
			}
			To_JunleTopPage( 1 ) ;
		}
		break ;
	}
}

/* the tournament's state shown */
void DispTourLobbyString( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( 16 ) ;
	if( Tr_matching_chat ) font_print( 392.0f, 37.0f, 858.0f, "登録状況" ) ;
	else if( Tour_start_flag == 0 ) font_print( 392.0f, 37.0f, 858.0f, "エントリーリスト" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the tournament: its work cleared, then its first page asked for */
void lobby_act_18_00( void )
{
	Scrap_RecvData() ;
	COM_R_No_2 = 2 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	Dcon_Work_Init() ;
	Send_Req_LobbyEntry( 1 ) ;
	FirstEntryNo = 1 ;
	EntryDispCount = 0 ;
	EntryPageNo = 0 ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	net_cursor = 0 ;
	Shot_ptr = 0 ;
	Tr_matching_chat = 0 ;
	RoomErrorFlag = 0 ;
	CHAT_LOG_VIEW = 0 ;
	chat_msg_clean() ;
	tk_tournament_lobby() ;
}

/* the tournament: back to its second step */
void lobby_act_18_01( void )
{
	COM_R_No_2 = 2 ;
}

/* the tournament: its list asked for */
void lobby_act_18_02( void )
{
	COM_R_No_2 ++ ;
	DispTourLobbyString() ;
	Send_Req_TrEntryList( FirstEntryNo ) ;
}

/* the tournament: the list's pages taken from the server */
void lobby_act_18_03( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_NO :
			Acc_TrEntryList( 0 ) ;
			FirstEntryNo ++ ;
			EntryDispCount ++ ;
			if( FirstEntryNo > ENTRY_MAX || EntryDispCount > 7 ) COM_R_No_2 ++ ;
			else COM_R_No_2 -- ;
			break ;
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			To_TournamentStart() ;
			return ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the tournament: the server's messages, then its table or its fights */
void lobby_act_18_04( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			To_TournamentStart() ;
			return ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	if( !Tr_matching_chat ){
		Ck_key_tour_schedule() ;
	} else {
		chat_msg_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* the tournament started: its music and its message */
void To_TournamentStart( void )
{
	COM_R_No_2 = 5 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	kbd_exit() ;
	CHAT_LOG_VIEW = 0 ;
	rest_entry_time = 0 ;
	Tr_matching_chat = 0 ;
	net_cursor = 0 ;
	sdStrVolumeSetN( 0 ) ;
	net_bgm_on = 1 ;
	lobby_sound = 1 ;
	bgm_load( BGM_SEL2 ) ;
	dcon_tk_w.timer[0] = 152 ;
	tk_disp_dialog( 98 ) ;
}

/* the tournament started: its draw taken from the server, a page at a time */
void lobby_act_18_05( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	switch( COM_R_No_3 ){
	case 0 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		else {
			COM_R_No_3 ++ ;
			Send_Req_TrMyEntry() ;
			break ;
		}
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_MY_ENTRY :
			Acc_TrMyEntry() ;
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 98 ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		else {
			COM_R_No_3 ++ ;
			get_entry_block = 1 ;
			Send_Req_TournamentBlock( 1 ) ;
			dcon_tk_w.timer[0] = 152 ;
			tk_disp_dialog( 99 ) ;
			break ;
		}
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_DRAW_BLOCK :
			Acc_TournamentBlock() ;
			get_entry_block ++ ;
			if( get_entry_block > ENTRY_MAX / 8 ){
				COM_R_No_3 ++ ;
				Tour_start_flag = 1 ;
				DispBlockNumber = net_my_entry.block ;
				DispBlockLevel = 1 ;
				Set_DispEntryPtr() ;
				set_tournament() ;
			} else {
				Send_Req_TournamentBlock( get_entry_block ) ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
		break ;
	case 4 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		else {
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			Vs_Cnt_0 = 90 ;
			tk_erase_dialog( 99 ) ;
			break ;
		}
	}
}

/* the tournament started: after the message, its table */
void lobby_act_18_06( void )
{
	Scrap_RecvData() ;
	Vs_Cnt_0 -- ;
	if( Vs_Cnt_0 == 0 ){
		COM_R_No_2 ++ ;
		Send_Req_FightTournament() ;
	}
}

/* mode 18: the server's answer to the entry */
void lobby_act_18_07( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_MATCH :
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		kbd_exit() ;
		CHAT_LOG_VIEW = 0 ;
		Vs_Cnt_0 = 0 ;
		tk_disp_dialog( 101 ) ;
		return ;
	case NC_TOUR_STATE :
		switch( Acc_FightAnswerTour() ){
		case 1 :
		case 2 :
		case 4 :
			break ;
		case 0 :
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			kbd_exit() ;
			CHAT_LOG_VIEW = 0 ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 101 ) ;
			return ;
		case 3 :
			COM_R_No_2 += 2 ;
			COM_R_No_3 = 0 ;
			kbd_exit() ;
			CHAT_LOG_VIEW = 0 ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 100 ) ;
			return ;
		}
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* mode 18: the entry refused, then back to the network game's menu */
void lobby_act_18_08( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 152 ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 60 && tk_sw_on_ck( 0x1030 ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 101 ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ) To_ReadyBattle() ;
		break ;
	}
}

/* mode 18: the entry taken, then into the tournament's lobby */
void lobby_act_18_09( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Vs_Cnt_0 ++ >= 180 || Vs_Cnt_0 >= 60 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
		Send_Req_FightTournament() ;
		To_tournament_reentry( 1 ) ;
		tk_erase_dialog( 100 ) ;
	}
}

/* mode 19, the tournament's lobby, set up: 0 from the entry, 1 back from the draw, 2 to wait, 3 back
   from a fight */
void To_tournament_reentry( Uint8 mode )
{
	Scrap_RecvData() ;
	COM_R_No_1 = 19 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	FirstEntryNo = 1 ;
	EntryDispCount = 0 ;
	EntryPageNo = 0 ;
	DispBlockLevel = 1 ;
	DispBlockNumber = 1 ;
	CurrentBlockType = 8 ;
	Vs_Cnt_3 = 60 ;
	RoomErrorFlag = 0 ;
	net_cursor = 0 ;
	Shot_ptr = 0 ;
	Tour_start_flag = 1 ;
	Tr_matching_chat = 0 ;
	Tour_exit_flag = 0 ;
	CHAT_LOG_VIEW = 0 ;
	chat_msg_clean() ;
	switch( mode ){
	case 0 :
		COM_R_No_2 = 0 ;
		Send_Req_PlazaEntry( 2 ) ;
		Send_Req_LobbyEntry( 1 ) ;
		Send_Req_LobbyJoin( 1 ) ;
		Dcon_Work_Init() ;
		DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
		DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
		Set_DispEntryPtr() ;
		set_tournament() ;
		tk_tournament_lobby() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 1 :
		COM_R_No_2 = 1 ;
		Send_Req_TrBattleInfomation() ;
		Send_Req_LobbyJoin( 1 ) ;
		DispBlockLevel = 1 ;
		DispBlockNumber = net_my_entry.block ;
		Set_DispEntryPtr() ;
		break ;
	case 2 :
		COM_R_No_2 = 6 ;
		break ;
	case 3 :
		COM_R_No_2 = 0 ;
		Vs_Cnt_3 = 10 ;
		WIN_CNT = 1 ;
		Send_BattleResultTournament() ;
		Send_Req_LobbyJoin( 1 ) ;
		Dcon_Work_Init() ;
		DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
		DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
		Set_DispEntryPtr() ;
		set_tournament() ;
		net_bgm_on = 1 ;
		lobby_sound = 1 ;
		bgm_load( BGM_SEL2 ) ;
		tk_tournament_lobby() ;
		break ;
	}
}

/* the people in the tournament's lobby */
void DispTourLobbyString2( void )
{
	char buf[48] ;

	font_zoom_set( 0.8f, 0.8f ) ;
	font_col_set( FONT_GREY ) ;
	sprintf( buf, "%s%3d%s", "トーナメントロビー ", LOBBY_JOIN[0], "人" ) ;
	font_print( 372.0f, 38.0f, 858.0f, buf ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* mode 19: the lobby's first seconds */
void lobby_act_19_00( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	Vs_Cnt_3 -- ;
	if( !Vs_Cnt_3 ){
		COM_R_No_2 ++ ;
		Send_Req_FightTournament() ;
		Send_Req_TrBattleInfomation() ;
	}
}

/* mode 19: the lobby, the server's messages and the draw looked at */
void lobby_act_19_01( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			Send_Req_TrEndSignal() ;
			break ;
		case NC_MATCH :
			COM_R_No_2 = 4 ;
			COM_R_No_3 = 0 ;
			kbd_exit() ;
			CHAT_LOG_VIEW = 0 ;
			DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
			DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
			Set_DispEntryPtr() ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 102 ) ;
			return ;
		case NC_TOUR_STATE :
			switch( Acc_FightAnswerTour() ){
			case 0 :
				COM_R_No_2 = 4 ;
				COM_R_No_3 = 0 ;
				kbd_exit() ;
				CHAT_LOG_VIEW = 0 ;
				DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
				DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
				Set_DispEntryPtr() ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 102 ) ;
				return ;
			case 1 :
				Tour_exit_flag = 1 ;
				break ;
			case 2 :
				break ;
			case 3 :
				Send_Req_TrBattleInfomation() ;
				COM_R_No_2 = 5 ;
				COM_R_No_3 = 0 ;
				Tr_matching_chat = 0 ;
				kbd_exit() ;
				CHAT_LOG_VIEW = 0 ;
				DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
				DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
				Set_DispEntryPtr() ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 100 ) ;
				return ;
			case 4 :
				break ;
			}
			break ;
		case NC_TOUR_TOP :
			switch( ret = Acc_TrEndSignal() ){
			case 0 :
				break ;
			case 1 :
			case 2 :
				Send_Req_TrBattleInfomation() ;
				if( ret == 1 ) RoomErrorFlag = 28 ;
				else RoomErrorFlag = 110 ;
				Tournament_status = 3 ;
				Tour_exit_flag = 1 ;
				Tr_matching_chat = 0 ;
				kbd_exit() ;
				CHAT_LOG_VIEW = 0 ;
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				COM_R_No_4 = 0 ;
				COM_R_No_5 = 0 ;
				net_cursor = 0 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 106 ) ;
				return ;
			}
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	if( !Tr_matching_chat ) Ck_key_tour_schedule() ;
	else {
		chat_msg_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* mode 19: the fight's result told, then the next */
void lobby_act_19_02( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 180 ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 12 ;
		tk_erase_dialog( 106 ) ;
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		tk_disp_dialog( RoomErrorFlag ) ;
		DispBlockLevel = GetMaxLevel() ;
		DispBlockNumber = 1 ;
		Set_DispEntryPtr() ;
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( !dcon_tk_w.timer[0] || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			Send_Req_TournamentStatus() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			tk_erase_dialog( RoomErrorFlag ) ;
			RoomErrorFlag = 0 ;
		}
		break ;
	}
}

/* mode 19: the draw looked at while waiting */
void lobby_act_19_03( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			To_TournamentClose() ;
			return ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	if( !Tr_matching_chat ) Ck_key_tour_schedule() ;
	else {
		chat_msg_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* mode 19: out of the tournament, then back to the network game's menu */
void lobby_act_19_04( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 152 ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 60 && tk_sw_on_ck( 0x1030 ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 102 ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) return ;
		COM_R_No_3 ++ ;
		Tr_matching_chat = 0 ;
		dcon_tk_w.timer[0] = 30 ;
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ) To_ReadyBattle() ;
		break ;
	}
}

/* mode 19: the fight's call, then back to the lobby */
void lobby_act_19_05( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Vs_Cnt_0 ++ >= 300 || Vs_Cnt_0 >= 60 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
		Send_Req_FightTournament() ;
		COM_R_No_2 = 1 ;
		COM_R_No_3 = 0 ;
		tk_erase_dialog( 100 ) ;
	}
}

/* mode 19: the tournament won, its result sent, then the network game's menu */
void lobby_act_19_06( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		Scrap_RecvData() ;
		COM_R_No_3 ++ ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		tk_disp_dialog( 108 ) ;
		sdStrVolumeSetN( 0 ) ;
		net_bgm_on = 0 ;
		dcon_tk_w.timer[0] = 320 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				Send_Req_TrInfomation() ;
				break ;
			case NC_LOBBY_MES :
				Acc_TrInfomation() ;
				COM_R_No_3 ++ ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 240 && tk_sw_on_ck( 0x1030 ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 108 ) ;
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			To_JunleTopPage( 1 ) ;
			net_bgm_on = 1 ;
			lobby_sound = 0 ;
			bgm_load( BGM_MENU ) ;
		}
		break ;
	}
}

/* to mode 19's last step, the tournament over */
void To_TournamentExit2( void )
{
	RoomErrorFlag = COM_R_No_2 ;
	COM_R_No_1 = 19 ;
	COM_R_No_2 = 7 ;
	COM_R_No_3 = 0 ;
	Send_Req_TournamentStatus() ;
}

/* mode 19: leaving the tournament asked, yes or no */
void lobby_act_19_07( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		case NC_TOUR_TOP :
			switch( ret = Acc_TrEndSignal() ){
			case 1 :
			case 2 :
				if( RoomErrorFlag == 3 ) break ;
				else {
					Send_Req_TrBattleInfomation() ;
					if( ret == 1 ) RoomErrorFlag = 28 ;
					else RoomErrorFlag = 110 ;
					COM_R_No_3 = 5 ;
					dcon_tk_w.timer[0] = 32 ;
					tk_erase_dialog( 113 ) ;
					return ;
				}
			}
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ){
				COM_R_No_3 = 6 ;
				dcon_tk_w.timer[0] = 32 ;
				tk_erase_dialog( 113 ) ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			COM_R_No_3 = 6 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 113 ) ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Cursor_ptr1 = 1 ;
		dcon_tk_w.timer[0] = 32 ;
		tk_disp_dialog2( 113, &Cursor_ptr1 ) ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
		break ;
	case 2 :
		if( tk_sw_OK_ck() ){
			dialog_signal = 1 ;
			if( !Cursor_ptr1 ) COM_R_No_3 ++ ;
			else COM_R_No_3 += 2 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 113 ) ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( tk_sw_CANCEL_ck() ){
			if( Cursor_ptr1 == 0 ) Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			Cursor_ptr1 = 1 ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			if( Cursor_ptr1 ) Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			Cursor_ptr1 = 0 ;
		} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			if( Cursor_ptr1 == 0 ) Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			Cursor_ptr1 = 1 ;
		} else if( net_kbd.key == PDD_KEYUS_TAB ){
			Cursor_ptr1 ++ ;
			Cursor_ptr1 &= 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		RoomErrorFlag = 0 ;
		To_TournamentExit() ;
		break ;
	case 4 :
		COM_R_No_1 = 19 ;
		COM_R_No_2 = RoomErrorFlag ;
		COM_R_No_3 = 0 ;
		Shot_ptr = 0 ;
		RoomErrorFlag = 0 ;
		break ;
	case 5 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		Tournament_status = 3 ;
		Tr_matching_chat = 0 ;
		COM_R_No_2 = 2 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		COM_R_No_5 = 0 ;
		net_cursor = 0 ;
		Shot_ptr = 0 ;
		Vs_Cnt_0 = 0 ;
		tk_disp_dialog( 106 ) ;
		break ;
	case 6 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		Shot_ptr = 0 ;
		RoomErrorFlag = 0 ;
		To_TournamentClose() ;
		break ;
	}
}

/* the gallery's title */
void DispGalleryString( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 392.0f, 37.0f, 858.0f, "ギャラリーモード" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* mode 20, the gallery, set up */
void To_TournamentGallery( void )
{
	COM_R_No_1 = 20 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	net_cursor = 0 ;
	Tr_matching_chat = 0 ;
	kbd_exit() ;
	CHAT_LOG_VIEW = 0 ;
	rest_entry_time = 0 ;
}

/* mode 20: the gallery's screen set up */
void lobby_act_20_00( void )
{
	Scrap_RecvData() ;
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	Dcon_Work_Init() ;
	FirstEntryNo = 1 ;
	EntryDispCount = 0 ;
	EntryPageNo = 0 ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	net_cursor = 3 ;
	Shot_ptr = 0 ;
	Tr_matching_chat = 0 ;
	RoomErrorFlag = 0 ;
	CHAT_LOG_VIEW = 0 ;
	chat_msg_clean() ;
	Tour_exit_flag = 1 ;
	Send_Req_TrTitle() ;
	tk_tournament_gallery() ;
}

/* mode 20: waiting for the server's word that the gallery is open */
void lobby_act_20_01( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_TOUR_TEXT :
			Acc_TourTitle() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			dcon_tk_w.timer[0] = 332 ;
			tk_disp_dialog( 112 ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* mode 20: the message, then the draw's pages from the server */
void lobby_act_20_02( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	switch( COM_R_No_3 ){
	case 0 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( !dcon_tk_w.timer[0] || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 112 ) ;
		}
		break ;
	case 1 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			COM_R_No_3 ++ ;
			get_entry_block = 1 ;
			Send_Req_TournamentBlock( 1 ) ;
			dcon_tk_w.timer[0] = 152 ;
			tk_disp_dialog( 99 ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				if( Tournament_status == 0 ) COM_R_No_3 ++ ;
				break ;
			case NC_DRAW_BLOCK :
				Acc_TournamentBlock() ;
				get_entry_block ++ ;
				if( get_entry_block > ENTRY_MAX / 8 ){
					COM_R_No_3 ++ ;
					Tour_start_flag = 1 ;
					net_my_entry.block = 0 ;
					net_my_entry.place = 0 ;
					DispBlockNumber = 1 ;
					DispBlockLevel = 1 ;
					Set_DispEntryPtr() ;
					set_tournament() ;
				} else Send_Req_TournamentBlock( get_entry_block ) ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
			}
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			Send_Req_TrBattleInfomation() ;
			Send_Req_TournamentStatus() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			dcon_tk_w.timer[0] = 120 ;
			tk_erase_dialog( 99 ) ;
		}
		break ;
	}
}

/* mode 20: the draw looked at */
void lobby_act_20_03( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			Send_Req_TrEndSignal() ;
			break ;
		case NC_TOUR_TOP :
			switch( ret = Acc_TrEndSignal() ){
			case 0 :
				break ;
			case 1 :
			case 2 :
				Send_Req_TrBattleInfomation() ;
				if( ret == 1 ) RoomErrorFlag = 28 ;
				else RoomErrorFlag = 110 ;
				Tournament_status = 3 ;
				Tour_exit_flag = 1 ;
				Tr_matching_chat = 0 ;
				kbd_exit() ;
				CHAT_LOG_VIEW = 0 ;
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				COM_R_No_4 = 0 ;
				COM_R_No_5 = 0 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 106 ) ;
				return ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	Ck_key_gallery() ;
}

/* mode 20: the fight's result told, then the next */
void lobby_act_20_04( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Vs_Cnt_0 = 180 ;
		break ;
	case 1 :
		Vs_Cnt_0 -- ;
		if( Vs_Cnt_0 != 0 ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 12 ;
		tk_erase_dialog( 106 ) ;
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		tk_disp_dialog( RoomErrorFlag ) ;
		DispBlockLevel = GetMaxLevel() ;
		DispBlockNumber = 1 ;
		Set_DispEntryPtr() ;
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( !dcon_tk_w.timer[0] || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			Send_Req_TournamentStatus() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			tk_erase_dialog( RoomErrorFlag ) ;
			RoomErrorFlag = 0 ;
		}
		break ;
	}
}

/* mode 20: the draw looked at after a fight */
void lobby_act_20_05( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			To_TournamentClose() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	Ck_key_gallery() ;
}

/* the gallery's draw: the cursor between the buttons and the draw */
void Ck_key_gallery( void )
{
	switch( net_cursor ){
	case 0 :
	case 1 :
	case 2 :
		if( tk_sw_OK_ck() ){
			Shot_ptr = 1 ;
			To_TournamentExit() ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		if( tk_sw_CANCEL_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else Tournament_page_sub() ;
		break ;
	}
}

/* the lobby's draw: the cursor between the buttons and the draw, and the draw's pages */
void Ck_key_tour_schedule( void )
{
	switch( net_cursor ){
	case 0 :
		if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( tk_sw_OK_ck() ){
			COM_R_No_3 = 0 ;
			Tr_matching_chat = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( Tour_exit_flag && ( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ) ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_kbd.key == PDD_KEYUS_TAB ){
			if( !( net_kbd.shift & KB_SHIFT ) ){
				if( !Tour_exit_flag ){
					net_cursor = 3 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			} else {
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		}
		break ;
	case 2 :
		if( tk_sw_OK_ck() ){
			Shot_ptr = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( COM_R_No_1 == 18 ) To_TournamentExit() ;
			else To_TournamentExit2() ;
		} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		if( COM_R_No_1 == 18 ){
			if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
				net_cursor = 2 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			} else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
				if( ++ EntryPageNo > EntryPageMax ){
					EntryPageNo = EntryPageMax ;
					return ;
				}
				FirstEntryNo = EntryPageNo * 8 + 1 ;
				EntryDispCount = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
				if( -- EntryPageNo < 0 ){
					EntryPageNo = 0 ;
					break ;
				}
				FirstEntryNo = EntryPageNo * 8 + 1 ;
				EntryDispCount = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			} else if( net_kbd.key == PDD_KEYUS_TAB ){
				if( net_kbd.shift & KB_SHIFT ){
					if( !Tour_exit_flag ) net_cursor = 1 ;
					else net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			}
		} else {
			if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
				net_cursor = 2 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			} else if( net_kbd.key == PDD_KEYUS_TAB ){
				if( net_kbd.shift & KB_SHIFT ){
					if( !Tour_exit_flag ) net_cursor = 1 ;
					else net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			} else Tournament_page_sub() ;
		}
		break ;
	}
}

/* the lobby's draw while the chat is open: its keyboard, the menu, the cursor */
void Ck_key_tour_chat( void )
{
	if( !COM_R_No_4 ){
		if( tk_sw_on_ck( 0xc00 ) || net_kbd.shift_new & PDD_KEY_CTRL_LGUI ) CHAT_LOG_VIEW ^= 1 ;
		else if( CHAT_LOG_VIEW && tk_sw_on_ck( KEY_MK ) ){
			CHAT_LOG_VIEW = 0 ;
			return ;
		}
		if( CHAT_LOG_VIEW ){
			if( tk_sw_on_ck( KEY_MK ) ) CHAT_LOG_VIEW = 0 ;
			else return ;
		}
		if( ( Tr_matching_chat && net_cursor == 1 || tk_sw_on_ck( 0x200 ) ) && kb_input_ck() ){
			COM_R_No_4 ++ ;
			COM_R_No_5 = 0 ;
		}
		else {
			switch( net_cursor ){
			case 0 :
				if( tk_sw_OK_ck() ){
					COM_R_No_3 = 0 ;
					Tr_matching_chat = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				} else if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				} else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
					net_cursor = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB ){
					if( net_kbd.shift & KB_SHIFT ){
						if( !Tour_exit_flag ) net_cursor = 1 ;
						else net_cursor = 2 ;
						Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
					} else {
						net_cursor = 1 ;
						Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
					}
				}
				break ;
			case 1 :
				if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				} else if( Tour_exit_flag && ( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ) ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB ){
					if( !( net_kbd.shift & KB_SHIFT ) ){
						if( !Tour_exit_flag ) net_cursor = 0 ;
						else net_cursor = 2 ;
					} else net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
				break ;
			case 2 :
				if( tk_sw_OK_ck() ){
					Shot_ptr = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
					if( COM_R_No_1 == 18 ) To_TournamentExit() ;
					else To_TournamentExit2() ;
				} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
					net_cursor = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
				break ;
			}
			return ;
		}
	}
	edit_chat_msg() ;
}

/* the draw's page shown, from its kind and number */
void Set_DispEntryPtr( void )
{
	if( DispBlockLevel == 0 ) DispBlockLevel = 1 ;
	if( DispBlockNumber == 0 ) DispBlockNumber = 1 ;
	DispBlockLevel &= 3 ;
	if( DispBlockLevel == 1 ) DispEntryPtr = net_tour_entry[DispBlockNumber - 1] ;
	else if( DispBlockLevel == 2 ) DispEntryPtr = net_draw_round_2[DispBlockNumber - 1] ;
	else DispEntryPtr = net_draw_round_3[DispBlockNumber - 1] ;
	CurrentBlockType = GetMaxLine( DispBlockLevel ) ;
}

/* the draw's pages turned */
void Tournament_page_sub( void )
{
	Uint8 max ;

	max = GetMaxBlockNumber( DispBlockLevel ) ;
	if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		if( ++ DispBlockNumber > max ){
			DispBlockLevel ++ ;
			if( DispBlockLevel > GetMaxLevel() ){
				DispBlockLevel = GetMaxLevel() ;
				DispBlockNumber = max ;
				Set_DispEntryPtr() ;
				return ;
			}
			DispBlockNumber = 1 ;
		}
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		if( -- DispBlockNumber < 1 ){
			if( DispBlockLevel >= 2 ){
				DispBlockLevel -- ;
				DispBlockNumber = GetMaxBlockNumber( DispBlockLevel ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
			else DispBlockNumber = 1 ;
		}
		else Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	Set_DispEntryPtr() ;
}

/* the page of a block's draw: kinds 0 and 1 its own number, 2 one page for eight, 3 the first */
Uint16 Block2LevelBlock( Uint8 kind, Uint8 no )
{
	if( !kind || kind == 1 ) kind = no ;
	else if( kind == 2 ) kind = ( no - 1 ) / 8 + 1 ;
	else if( kind == 3 ) kind = 1 ;
	return kind ;
}

/* the kinds of the draw's pages, by the entries */
Uint8 GetMaxLevel( void )
{
	Uint8 n ;

	switch( ENTRY_MAX ){
	case 8 :
		n = 1 ;
		break ;
	case 16 :
		n = 2 ;
		break ;
	case 32 :
		n = 2 ;
		break ;
	case 64 :
		n = 2 ;
		break ;
	case 128 :
		n = 3 ;
		break ;
	default :
		n = 1 ;
		break ;
	}
	return n ;
}

/* the pages of a kind, by the entries */
Sint8 GetMaxBlockNumber( Uint8 kind )
{
	static Sint8 page_tbl[4][5] = {
		{ 1, 1, 1, 1, 1, },
		{ 1, 2, 4, 8, 16, },
		{ 1, 1, 1, 1, 2, },
		{ 1, 1, 1, 1, 1, },
	} ;
	Uint8 i ;

	switch( ENTRY_MAX ){
	case 8 :
		i = 0 ;
		break ;
	case 16 :
		i = 1 ;
		break ;
	case 32 :
		i = 2 ;
		break ;
	case 64 :
		i = 3 ;
		break ;
	case 128 :
		i = 4 ;
		break ;
	default :
		i = 0 ;
		break ;
	}
	return page_tbl[kind][i] ;
}

/* the places on a page of a kind, by the entries */
Sint8 GetMaxLine( Uint8 kind )
{
	static Sint8 place_tbl[4][5] = {
		{ 8, 8, 8, 8, 8, },
		{ 8, 8, 8, 8, 8, },
		{ 8, 2, 4, 8, 8, },
		{ 8, 2, 4, 8, 2, },
	} ;
	Uint8 i ;

	switch( ENTRY_MAX ){
	case 8 :
		i = 0 ;
		break ;
	case 16 :
		i = 1 ;
		break ;
	case 32 :
		i = 2 ;
		break ;
	case 64 :
		i = 3 ;
		break ;
	case 128 :
		i = 4 ;
		break ;
	default :
		i = 0 ;
		break ;
	}
	return place_tbl[kind][i] ;
}

/* mode 0, the log in and the lobby: its steps */
void lobby_act_00( void )
{
	static void ( *net_0_jmp[] )( void ) = {
		lobby_act_00_00, lobby_act_00_01, lobby_act_00_02, lobby_act_00_03, lobby_act_00_04, lobby_act_00_05,
		lobby_act_00_06, lobby_act_00_07, lobby_act_00_08, lobby_act_00_09, lobby_act_00_10,
	} ;

	net_0_jmp[COM_R_No_2]() ;
}

/* mode 1, the rooms: its steps */
void lobby_act_01( void )
{
	static void ( *net_1_jmp[] )( void ) = {
		lobby_act_01_00, lobby_act_01_01, lobby_act_01_02, lobby_act_01_03, lobby_act_01_04, lobby_act_01_05, lobby_act_01_06,
	} ;

	net_1_jmp[COM_R_No_2]() ;
}

/* mode 2, a room's list: its steps */
void lobby_act_02( void )
{
	static void ( *net_2_jmp[] )( void ) = {
		lobby_act_02_00, lobby_act_02_01, lobby_act_02_02, lobby_act_02_03, lobby_act_02_04, lobby_act_02_05, lobby_act_02_06,
	} ;

	net_2_jmp[COM_R_No_2]() ;
}

/* mode 3: its steps */
void lobby_act_03( void )
{
	static void ( *net_3_jmp[] )( void ) = {
		lobby_act_03_00, lobby_act_03_01, lobby_act_03_02,
	} ;

	net_3_jmp[COM_R_No_2]() ;
}

/* mode 4: its steps */
void lobby_act_04( void )
{
	static void ( *net_4_jmp[] )( void ) = {
		lobby_act_04_00, lobby_act_04_01, lobby_act_04_02, lobby_act_04_03, lobby_act_04_04, lobby_act_04_05,
	} ;

	net_4_jmp[COM_R_No_2]() ;
}

/* mode 5: its steps */
void lobby_act_05( void )
{
	static void ( *net_5_jmp[] )( void ) = {
		lobby_act_05_00, lobby_act_05_01, lobby_act_05_02, lobby_act_05_03,
	} ;

	net_5_jmp[COM_R_No_2]() ;
}

/* mode 6: its steps */
void lobby_act_06( void )
{
	static void ( *net_6_jmp[] )( void ) = {
		lobby_act_05_00, lobby_act_05_01, lobby_act_05_02, lobby_act_05_03,
	} ;

	net_6_jmp[COM_R_No_2]() ;
}

/* mode 7: its steps */
void lobby_act_07( void )
{
	static void ( *net_7_jmp[] )( void ) = {
		lobby_act_04_00, lobby_act_04_01, lobby_act_04_02, lobby_act_04_03, lobby_act_04_04, lobby_act_04_05,
	} ;

	net_7_jmp[COM_R_No_2]() ;
}

/* mode 8: its steps */
void lobby_act_08( void )
{
	static void ( *net_8_jmp[] )( void ) = {
		lobby_act_08_00, lobby_act_08_01, lobby_act_08_02,
	} ;

	net_8_jmp[COM_R_No_2]() ;
}

/* mode 11: its steps */
void lobby_act_11( void )
{
	static void ( *net_11_jmp[] )( void ) = {
		lobby_act_11_00, lobby_act_11_01, lobby_act_11_02, lobby_act_11_03, lobby_act_11_04, lobby_act_11_05, lobby_act_11_06,
	} ;

	net_11_jmp[COM_R_No_2]() ;
}

/* mode 13, the network game's menu: its steps */
void lobby_act_13( void )
{
	static void ( *net_13_jmp[] )( void ) = {
		lobby_act_13_00, lobby_act_13_01, lobby_act_13_02, lobby_act_13_03, lobby_act_13_04, lobby_act_13_05,
	} ;

	net_13_jmp[COM_R_No_2]() ;
}

/* mode 14: its steps, and the server's commands */
void lobby_act_14( void )
{
	static void ( *net_14_jmp[] )( void ) = {
		lobby_act_14_00, lobby_act_14_01, lobby_act_14_02, lobby_act_14_03,
	} ;

	net_14_jmp[COM_R_No_2]() ;
	Scrap_RecvData() ;
}

/* mode 17: its steps */
void lobby_act_17( void )
{
	static void ( *net_17_jmp[] )( void ) = {
		lobby_act_17_00, lobby_act_17_01, lobby_act_17_02, lobby_act_17_03, lobby_act_17_04, lobby_act_17_05,
		lobby_act_17_06, lobby_act_17_07, lobby_act_17_08, lobby_act_17_09, lobby_act_17_10,
	} ;

	net_17_jmp[COM_R_No_2]() ;
}

/* mode 18: its steps */
void lobby_act_18( void )
{
	static void ( *net_18_jmp[] )( void ) = {
		lobby_act_18_00, lobby_act_18_01, lobby_act_18_02, lobby_act_18_03, lobby_act_18_04, lobby_act_18_05,
		lobby_act_18_06, lobby_act_18_07, lobby_act_18_08, lobby_act_18_09,
	} ;

	net_18_jmp[COM_R_No_2]() ;
}

/* mode 19: its steps */
void lobby_act_19( void )
{
	static void ( *net_19_jmp[] )( void ) = {
		lobby_act_19_00, lobby_act_19_01, lobby_act_19_02, lobby_act_19_03, lobby_act_19_04, lobby_act_19_05,
		lobby_act_19_06, lobby_act_19_07,
	} ;

	net_19_jmp[COM_R_No_2]() ;
}

/* mode 20: its steps */
void lobby_act_20( void )
{
	static void ( *net_20_jmp[] )( void ) = {
		lobby_act_20_00, lobby_act_20_01, lobby_act_20_02, lobby_act_20_03, lobby_act_20_04, lobby_act_20_05,
	} ;

	net_20_jmp[COM_R_No_2]() ;
}

/* mode 21: its steps */
void lobby_act_21( void )
{
	static void ( *net_21_jmp[] )( void ) = {
		lobby_act_21_00, lobby_act_21_01, lobby_act_21_02, lobby_act_21_03,
	} ;

	net_21_jmp[COM_R_No_2]() ;
}

/* mode 22: its steps */
void lobby_act_22( void )
{
	static void ( *net_22_jmp[] )( void ) = {
		lobby_act_22_00, lobby_act_22_01,
	} ;

	net_22_jmp[COM_R_No_2]() ;
}

/* mode 23: its steps */
void lobby_act_23( void )
{
	static void ( *net_23_jmp[] )( void ) = {
		lobby_act_23_00, lobby_act_23_01, lobby_act_23_02,
	} ;

	net_23_jmp[COM_R_No_2]() ;
}

/* mode 24: its steps */
void lobby_act_24( void )
{
	static void ( *net_24_jmp[] )( void ) = {
		lobby_act_24_00, lobby_act_24_01, lobby_act_24_02,
	} ;

	net_24_jmp[COM_R_No_2]() ;
}

/* mode 25: its steps */
void lobby_act_25( void )
{
	static void ( *net_25_jmp[] )( void ) = {
		lobby_act_25_00, lobby_act_25_01, lobby_act_25_02, lobby_act_25_03,
	} ;

	net_25_jmp[COM_R_No_2]() ;
}

/* mode 26: its steps */
void lobby_act_26( void )
{
	static void ( *net_26_jmp[] )( void ) = {
		lobby_act_26_00, lobby_act_26_01, lobby_act_26_02, lobby_act_26_03,
	} ;

	net_26_jmp[COM_R_No_2]() ;
}

/* mode 27: its steps */
void lobby_act_27( void )
{
	static void ( *net_27_jmp[] )( void ) = {
		lobby_act_27_00, lobby_act_27_01, lobby_act_27_02,
	} ;

	net_27_jmp[COM_R_No_2]() ;
}

/* mode 28: its steps */
void lobby_act_28( void )
{
	static void ( *net_28_jmp[] )( void ) = {
		lobby_act_28_00, lobby_act_28_01, lobby_act_28_02, lobby_act_28_03,
	} ;

	net_28_jmp[COM_R_No_2]() ;
}

/* a fight's call: its steps, made, answered, or the tournament's */
void lobby_act_search( void )
{
	static void ( *call_0_jmp[] )( void ) = {
		lobby_act_10_00, lobby_act_10_01, lobby_act_10_02, lobby_act_10_03, lobby_act_10x_06,
	} ;
	static void ( *call_1_jmp[] )( void ) = {
		lobby_act_10x_00, lobby_act_10x_01, lobby_act_10x_02, lobby_act_10x_03, lobby_act_10x_04, lobby_act_10x_05,
		lobby_act_10x_06, lobby_act_10_03,
	} ;
	static void ( *call_2_jmp[] )( void ) = {
		lobby_act_10xx_00, lobby_act_10xx_01, lobby_act_10_03,
	} ;

	switch( VS_SEARCH_FLAG ){
	case 1 :
		call_0_jmp[HC_R_No_0]() ;
		return ;
	case 2 :
		call_1_jmp[HC_R_No_0]() ;
		return ;
	default :
		if( manager_message_flag == 0 ) break ;
		call_2_jmp[HC_R_No_0]() ;
		return ;
	}
}

/* the network game's frame: the timers, the line and the server watched, then the mode run */
void internet_lobby_act( void )
{
	static void ( *net_mode_jmp[] )( void ) = {
		lobby_act_00, lobby_act_01, lobby_act_02, lobby_act_03, lobby_act_04, lobby_act_05,
		lobby_act_06, lobby_act_07, lobby_act_08, lobby_act_09, lobby_act_09, lobby_act_11,
		lobby_act_09, lobby_act_13, lobby_act_14, lobby_act_15, lobby_act_16, lobby_act_17,
		lobby_act_18, lobby_act_19, lobby_act_20, lobby_act_21, lobby_act_22, lobby_act_23,
		lobby_act_24, lobby_act_25, lobby_act_26, lobby_act_27, lobby_act_28,
	} ;

	if( isp_connect_flag ) isp_connect_timer ++ ;
	rest_entry_ctr -- ;
	if( rest_entry_ctr <= 0 ){
		rest_entry_ctr = 60 ;
		rest_entry_time -- ;
		if( rest_entry_time < 0 ) rest_entry_time = 0 ;
	}
	change_cm_disp() ;
	if( !DISCONNECT_FLAG && Sys->vm_busy_flag == 0 ){
		if( COM_R_No_1 != 9 && !net_warning ){
			if( net_pad[0].on || net_kbd.now ) isp_rest_timer = 54000 ;
			if( -- isp_rest_timer < 0 ) To_ErrorLogOut( 1 ) ;
		}
		if( net_warning == 0 ){
			if( -- isp_ping_timer < 0 ){
				if( isp_ping_flag == 0 ){
					isp_ping_timer = 0 ;
					To_ErrorLogOut( 2 ) ;
				} else {
					isp_ping_timer = 7200 ;
					isp_ping_flag = 0 ;
				}
			} else {
				AvepppGetStatus( &net_ppp_stat ) ;
				if( net_ppp_stat.phase == AvepppConnectDisconnected ) To_ErrorLogOut( 2 ) ;
			}
		}
	} else if( DISCONNECT_FLAG >= 0 && !Sys->vm_busy_flag ){
		DISCONNECT_FLAG = -1 ;
		To_ErrorLogOut( 3 ) ;
	}
	if( PUB_R_No_0 == 10 ){
		if( COM_R_No_1 == 11 || COM_R_No_1 == 3 || COM_R_No_1 == 4 ){
			publicity_req_timer -- ;
			if( !publicity_req_timer ){
				publicity_req_timer = 60 ;
				Disp_pub_timer -- ;
				if( Disp_pub_timer < 0 ){
					PUB_R_No_0 = 0 ;
					publicity_req_timer = 30 ;
					send_publicity_data() ;
				}
			}
		}
	} else {
		publicity_req_timer -- ;
		if( !publicity_req_timer ){
			publicity_req_timer = 30 ;
			send_publicity_data() ;
		}
	}
	net_mode_jmp[COM_R_No_1]() ;
}

/* the line lost: why, and the network game's way out */
void To_ErrorLogOut( Uint8 mes )
{
	if( net_char_change ) nwReload_LobbyChar( 0 ) ;
	COM_R_No_1 = 9 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 3 ;
	net_warning = mes ;
	DISCONNECT_FLAG = -1 ;
}

/* the message of why the line was lost */
void Set_ErrorDialog( Sint8 mes )
{
	switch( mes ){
	case 0 :
		break ;
	case 1 :
		tk_disp_dialog( 42 ) ;
		break ;
	case 2 :
		tk_disp_dialog( 17 ) ;
		break ;
	case 3 :
		nwSetEff_FreeDialog( 0, warning_message ) ;
		break ;
	}
}

/* the menu of the way out of the network game */
void task_bar_sub_return_game( void )
{
	switch( tbar_r_no ){
	case 0 :
		tbar_r_no ++ ;
		tbar_yes_no = 1 ;
		tbar_timer = 32 ;
		tk_disp_dialog2( 33, &tbar_yes_no ) ;
	case 1 :
		tbar_timer -- ;
		if( tbar_timer < 0 ) tbar_r_no ++ ;
		break ;
	case 2 :
		if( tk_sw_on_ck( 0x1010 ) ){
			dialog_signal = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( !tbar_yes_no ){
				COM_R_No_1 = 9 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				COM_R_No_4 = 3 ;
				TASK_ACT_FLAG = 0 ;
				ROOM_EXIT_FLAG = 0 ;
			} else {
				tbar_r_no ++ ;
				tbar_timer = 16 ;
			}
		} else if( tk_sw_on_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			tbar_r_no ++ ;
			tbar_timer = 0 ;
		} else {
			tk_lever_ck( &tbar_yes_no, 1, SEL_UD_STOP ) ;
		}
		break ;
	case 3 :
		tbar_timer -- ;
		if( tbar_timer >= 0 ) break ;
		else {
			TASK_ACT_FLAG = 0 ;
			ROOM_EXIT_FLAG = 0 ;
			tk_erase_dialog( 33 ) ;
			break ;
		}
	}
}

/* the way out asked for with the start button: 1 when a step is taken over */
Sint32 Task_bar_ck( void )
{
	register Sint32 ret ;	/* the answer kept in a register of its own */

	if( COM_R_No_0 != 3 ) return 0 ;
	if( VS_SEARCH_FLAG == 0 && TASK_ENABLE && !kbd_act_flag && Hear_Come_Enable ){
		if( !TASK_ACT_FLAG && ROOM_EXIT_FLAG == 0 && tk_sw_on_ck( 0x100 ) ) tk_taskbar_disp() ;
	}
	ret = TASK_ACT_FLAG ;
	switch( TASK_ACT_FLAG ){
	case 0 :
	case 1 :
		tbar_r_no = 0 ;
		form_tournament = 0 ;
		break ;
	case 2 :
		net_back_routine_0 = COM_R_No_0 ;
		net_back_routine_1 = COM_R_No_1 ;
		net_back_routine_2 = COM_R_No_2 ;
		net_back_routine_3 = COM_R_No_3 ;
		switch( ROOM_EXIT_FLAG ){
		case 1 :
			TASK_ACT_FLAG = 0 ;
			COM_R_No_1 = 9 ;
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
			ret = 1 ;
			break ;
		case 2 :
			TASK_ACT_FLAG = 0 ;
			COM_R_No_1 = 9 ;
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
			ret = 1 ;
			break ;
		case 3 :
			task_bar_sub_return_game() ;
			ret = 1 ;
			break ;
		}
		break ;
	}
	return ret ;
}

/* the text keyed in for the server, and sent */
void edit_chat_msg( void )
{
	static float kb_y_tbl[] = { 0.0f } ;	/* the keyboard's y, a table of one */
	Sint32 ret ;

	if( !COM_R_No_5 ){
		COM_R_No_5 ++ ;
		kb_input_init( 0, kb_y_tbl[0], net_kbd_text, 34, 3 ) ;
	} else if( COM_R_No_5 == 1 ){
		ret = kb_input_sub() ;
		if( ret == 0 ) return ;
		if( check_chat_kinsoku( net_kbd_text ) ){
			if( ret >= 0 && (Sint32)strlen( net_kbd_text ) >= 1 ) Send_ChatMessage() ;
		}
		COM_R_No_5 ++ ;
		memset( net_kbd_text, 0, sizeof( net_kbd_text ) ) ;
	} else {
		COM_R_No_4 = 0 ;
		COM_R_No_5 = 0 ;
	}
}

/* the server's lists, as its answers come: each sent on, and the rest asked for */
void read_publicity_data( Uint16 *cmd )
{
	switch( PUB_R_No_0 ){
	case 0 :
		break ;
	case 1 :
		if( *cmd == NC_LIST_KIND ){
			PUB_R_No_0 ++ ;
			Acc_PubInfomation() ;
		}
		break ;
	case 2 :
		break ;
	case 3 :
		if( *cmd == NC_LIST_SEC ){
			PUB_R_No_0 ++ ;
			Acc_PubTime() ;
		}
		break ;
	case 4 :
		break ;
	case 5 :
		if( *cmd == NC_LIST1_SIZE ){
			Acc_PubGraphHeader() ;
			if( NetPub.pages1 ){
				Read_pub_ctr = 0 ;
				Read_pub_loop = NetPub.pages1 ;
				NetPub.size1 = 0 ;
			} else {
				PUB_R_No_0 = 6 ;
				publicity_req_timer = 30 ;
			}
		} else if( *cmd == NC_LIST1_PAGE ){
			Acc_PubGraphData() ;
			Read_pub_ctr ++ ;
			if( Read_pub_loop - 1 >= Read_pub_ctr ) break ;
			PUB_R_No_0 ++ ;
		}
		break ;
	case 6 :
		break ;
	case 7 :
		if( *cmd == NC_LIST2_SIZE ){
			Acc_PubWallHeader() ;
			if( NetPub.pages2 ){
				Read_pub_ctr = 0 ;
				Read_pub_loop = NetPub.pages2 ;
				NetPub.size2 = 0 ;
			} else {
				PUB_R_No_0 = 8 ;
				publicity_req_timer = 30 ;
			}
		} else if( *cmd == NC_LIST2_PAGE ){
			Acc_PubWallData() ;
			Read_pub_ctr ++ ;
			if( Read_pub_loop - 1 >= Read_pub_ctr ) break ;
			PUB_R_No_0 ++ ;
		}
		break ;
	case 8 :
		break ;
	case 9 :
		if( *cmd == NC_LIST_TEXT ){
			PUB_R_No_0 ++ ;
			Acc_PubTextData() ;
			data_set_1line() ;
		}
		break ;
	case 10 :
		break ;
	}
}

/* the server's lists asked for, one at a time */
void send_publicity_data( void )
{
	if( COM_R_No_1 == 0 || COM_R_No_1 == 9 ) return ;
	switch( PUB_R_No_0 ){
	case 0 :
		Send_Req_PubInfomation() ;
		PUB_R_No_0 ++ ;
		Read_pub_loop = 0 ;
		Read_pub_ctr = 0 ;
		memset( NET_PUB_PTR->list1, 0, sizeof( NET_PUB_PTR->list1 ) ) ;
		memset( NET_PUB_PTR->list2, 0, sizeof( NET_PUB_PTR->list2 ) ) ;
		memset( NET_PUB_PTR->text, 0, sizeof( NET_PUB_PTR->text ) ) ;
		memset( NET_PUB_PTR->text_head, 0, sizeof( NET_PUB_PTR->text_head ) ) ;
		NetPub.list1 = NET_PUB_PTR->list1 ;
		NetPub.list2 = NET_PUB_PTR->list2 ;
		break ;
	case 1 :
		break ;
	case 2 :
		PUB_R_No_0 ++ ;
		Send_Req_PubTime( Read_pub_number ) ;
		break ;
	case 3 :
		break ;
	case 4 :
		PUB_R_No_0 ++ ;
		Send_Req_PubGraphData( Read_pub_number ) ;
		break ;
	case 5 :
		break ;
	case 6 :
		PUB_R_No_0 ++ ;
		Send_Req_PubWallData( Read_pub_number ) ;
		break ;
	case 7 :
		break ;
	case 8 :
		PUB_R_No_0 ++ ;
		Send_Req_PubTextData( Read_pub_number ) ;
		break ;
	case 9 :
		break ;
	case 10 :
		break ;
	}
}

/* a byte read from a command: the place after it */
Uint8 *GetRecvData8( void *dst, void *src )
{
	Uint8 *d = dst ;
	Uint8 *s = src ;

	*d = *s ;
	return s + 1 ;
}

/* a word read, high byte first */
Uint8 *GetRecvData16( void *dst, void *src )
{
	Uint8 *d = dst ;
	Uint8 *s = src ;

	d[1] = s[0] ;
	d[0] = s[1] ;
	return s + 2 ;
}

/* a long word read, high byte first */
Uint8 *GetRecvData32( void *dst, void *src )
{
	Uint8 *d = dst ;
	Uint8 *s = src ;

	d[3] = s[0] ;
	d[2] = s[1] ;
	d[1] = s[2] ;
	d[0] = s[3] ;
	return s + 4 ;
}

/* a string read, after its length */
Uint8 *GetRecvDataString( char *dst, Uint8 *src )
{
	Uint16 n ;

	n = src[0] << 8 ;
	n |= src[1] ;
	memcpy( dst, src + 2, n ) ;
	dst[n] = '\0' ;
	return src + n + 2 ;
}

/* bytes read, as many as asked */
Uint8 *GetRecvDataOption( void *dst, Uint8 *src, Uint16 n )
{
	memcpy( dst, src, n ) ;
	return src + n ;
}

/* bytes read, after their length */
Uint8 *GetRecvDataOption2( void *dst, Uint8 *src )
{
	Uint16 n ;

	n = src[0] << 8 ;
	n |= src[1] ;
	memcpy( dst, src + 2, n ) ;
	return src + n + 2 ;
}

/* the answer of the command read: its result */
Sint32 Check_RequestResult( void )
{
	return net_hdr.result ;
}

void GetAnserString( void )
{
	GetRecvDataString( anser_string, recv_work ) ;
}

/* a command from the server, when one has come: 1 one came */
Sint32 Check_RecvData( Uint16 *cmd )
{
	bzero( &net_fds, sizeof( net_fds ) ) ;
	net_fds.fds_bits[net_sock / 32U] |= 1 << net_sock % 32U ;
	net_tv.tv_sec = 0 ;
	net_tv.tv_usec = 0 ;
	if( select( net_sock + 1, &net_fds, NULL, NULL, &net_tv ) > 0 ){
		if( net_fds.fds_bits[net_sock / 32U] & 1 << net_sock % 32U ){
			recv_three_data( cmd ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* a command read, and those the network game always answers */
void recv_three_data( Uint16 *cmd )
{
	Uint8 side ;
	char name[8] ;
	Sint32 i ;

	memset( recv_work, 0, sizeof( recv_work ) ) ;
	sock_read( net_sock, &net_hdr, 12 ) ;
	*cmd = net_hdr.cmd[0] << 8 ;
	*cmd |= net_hdr.cmd[1] ;
	net_cmd_left = ( Uint16 )( net_hdr.len[0] << 8 ) ;
	net_cmd_left += net_hdr.len[1] ;
	net_cmd_left &= 0xffff ;
	for( i = 0 ; net_cmd_left > 0 ; net_cmd_left --, i ++ ){
		sock_read( net_sock, &recv_work[i], 1 ) ;
	}
	*cmd = net_hdr.cmd[0] << 8 ;
	*cmd |= net_hdr.cmd[1] ;
	switch( *cmd ){
	case NC_ALIVE :
		isp_ping_flag = 1 ;
		Send_LineCheck() ;
		break ;
	case NC_SRV_EXIT :
		Acc_VsUserLost() ;
		break ;
	case NC_SRV_END :
		if( DISCONNECT_FLAG >= 0 ){
			DISCONNECT_FLAG = 1 ;
			Acc_ShotDown() ;
		}
		break ;
	case NC_SRV_MES :
		Acc_ManagerMessage() ;
		break ;
	case NC_LIST_KIND :
	case NC_LIST_SEC :
	case NC_LIST1_SIZE :
	case NC_LIST1_PAGE :
	case NC_LIST2_SIZE :
	case NC_LIST2_PAGE :
	case NC_LIST_TEXT :
		read_publicity_data( cmd ) ;
		break ;
	case NC_CALL_ANS :
		memset( &name, 0, sizeof( name ) ) ;
		GetRecvData8( &side, recv_work ) ;
		GetRecvDataOption( name, recv_work + 3, 6 ) ;
		if( !side ){
			if( tk_blacklist_check( search_black_list, name ) ){
				*cmd = 0 ;
				Send_Ans_CallSigh( 3 ) ;
			}
		} else {
			if( tk_blacklist_check( message_black_list, name ) ){
				*cmd = 0 ;
				Send_Ans_CallSigh( 3 ) ;
			}
		}
		break ;
	}
}

/* the rival's names */
void search_data_get( void )
{
	Uint8 *p ;

	p = GetRecvData8( &call_sign_type, recv_work ) ;
	p = GetRecvDataString( net_riv_id, p ) ;
	p = GetRecvDataString( net_riv_handle, p ) ;
	p = GetRecvDataString( net_riv_mes, p ) ;
}

/* a command not looked for */
void recv_data_lost( Uint16 *cmd )
{
	switch( *cmd ){
	case NC_CALL_ANS :
		Send_Ans_CallSigh( 2 ) ;
		break ;
	case NC_ENTRY_STATE :
		if( COM_R_No_1 != 17 && COM_R_No_1 != 18 && COM_R_No_1 != 19 && COM_R_No_1 != 20 ) Acc_TournamentStatus() ;
		break ;
	case NC_ENTRY_CNT :
		Acc_TourEntryJoin() ;
		break ;
	case NC_SEC_LEFT :
		Acc_TrEntryTime() ;
		break ;
	case NC_LOBBY_PEOPLE :
		Acc_LobbyJoin() ;
		break ;
	}
}

/* the server's commands read */
void Scrap_RecvData( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
}

/* a command to send begun */
void SetSendCommand( NET_PKT *p, Uint16 cmd )
{
	memset( p->body, 0, sizeof( p->body ) ) ;
	p->hdr.cmd[0] = cmd >> 8 ;
	p->hdr.cmd[1] = cmd >> 0 ;
	p->size = 0 ;
	p->len = 0 ;
	p->hdr.unk_00 = 8 ;
	p->hdr.unk_01 = 1 ;
	p->hdr.unk_09[0] = 0xff ;
	p->hdr.unk_09[1] = 0xff ;
	p->hdr.unk_09[2] = 0xff ;
	p->hdr.kind = 0 ;
	p->hdr.result = 0 ;
}

void SetSendCategory( NET_PKT *p, Uint8 kind )
{
	p->hdr.kind = kind ;
}

/* its length put in its header */
void SetSendCommandLen( NET_PKT *p )
{
	p->hdr.len[0] = p->len >> 8 ;
	p->hdr.len[1] = p->len ;
}

/* a byte added */
void SetSendData8( NET_PKT *p, Uint8 c )
{
	Uint8 *d = &p->body[p->len] ;

	d[0] = c ;
	p->size ++ ;
	p->len ++ ;
}

/* a word added, high byte first */
void SetSendData16( NET_PKT *p, Uint16 w )
{
	Uint8 *d = &p->body[p->len] ;

	d[0] = w >> 8 ;
	d[1] = w >> 0 ;
	p->size += 2 ;
	p->len += 2 ;
}

/* a long word added, high byte first */
void SetSendData32( NET_PKT *p, Uint32 l )
{
	Uint8 *d = &p->body[p->len] ;

	d[0] = l >> 24 ;
	d[1] = l >> 16 ;
	d[2] = l >> 8 ;
	d[3] = l ;
	p->size += 4 ;
	p->len += 4 ;
}

/* bytes added */
void SetSendStringData( NET_PKT *p, void *src, Uint16 n )
{
	Uint8 *d = &p->body[p->len] ;

	memcpy( d, src, n ) ;
	p->size += n ;
	p->len += n ;
}

/* bytes added after their length */
void SetSendStringData2( register NET_PKT *p, void *src, Uint16 n )
{
	SetSendData16( p, n ) ;
	SetSendStringData( p, src, n ) ;
}

/* the command sent: its header, then what follows */
void Write_Socket( NET_PKT *p )
{
	sock_write( net_sock, &p->hdr, 12 ) ;
	sock_write( net_sock, p->body, p->size ) ;
}

/* a string coded with the key, into encode_buff */
void Encode( char *dst, char *src, Sint8 n )
{
	static const char key[] = "\x46\xcf\x2d\x55" ;
	Sint32 i, k ;

	memset( encode_buff, 0, sizeof( encode_buff ) ) ;
	k = 0 ;
	i = 0 ;
	while( i < n ){
		dst[i] = key[k] ^ src[i] ;
		k ++ ;
		k &= 3 ;
		i ++ ;
	}
}

/* the line kept: answered */
void Send_LineCheck( void )
{
	SetSendCommand( &send_work, NC_ALIVE ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_LogOut( void )
{
	SetSendCommand( &send_work, NC_LINE_CLOSE ) ;
	SetSendCategory( &send_work, 16 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the server's message that the game ends */
void Acc_ShotDown( void )
{
	GetRecvDataString( warning_message, recv_work ) ;
}

/* the server's way out */
void Acc_VsUserLost( void )
{
	VS_USER_FAIL = 1 ;
}

void Send_Ans_ConnectionId( void )
{
	SetSendCommand( &send_work, NC_LOGIN ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the server's news */
void Acc_WarningMessage( void )
{
	Uint8 *p ;

	p = GetRecvData8( &warning_status, recv_work ) ;
	p = GetRecvDataString( net_news_title, p ) ;
	p = GetRecvDataString( warning_message, p ) ;
	p = GetRecvData16( &warning_message_timer, p ) ;
}

void Send_Ans_WarningMessage( void )
{
	SetSendCommand( &send_work, NC_LOGIN_NEWS ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_LoginType( void )
{
	SetSendCommand( &send_work, NC_LOGIN_KIND ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, Net_mode_state ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the entries' names */
void Acc_UserHandle( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = GetRecvData8( &user_handle_suu, recv_work ) ;
	for( i = 0 ; i < user_handle_suu ; i ++ ){
		p = GetRecvDataOption2( net_entry_id[i], p ) ;
		p = GetRecvDataOption2( tmp_user_handle[i], p ) ;
	}
}

void Acc_UserRegistResult( void )
{
	Uint8 *p ;

	p = GetRecvDataOption2( net_my_id, recv_work ) ;
}

void Send_UserHandle( void )
{
	SetSendCommand( &send_work, NC_MY_ID ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendStringData2( &send_work, net_my_id, 6 ) ;
	SetSendStringData2( &send_work, net_my_handle, strlen( net_my_handle ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_StartLogin( void )
{
	SetSendCommand( &send_work, NC_LOBBY_ID ) ;
	SetSendCategory( &send_work, 16 ) ;
	SetSendStringData2( &send_work, net_my_id, strlen( net_my_id ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_PlatformCode( void )
{
	SetSendCommand( &send_work, 0x6114 ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, platform ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_CountryCode( void )
{
	SetSendCommand( &send_work, 0x6115 ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, 0 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_GameCode( Uint8 no )
{
	SetSendCommand( &send_work, 0x6116 ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the game's version */
void Send_GameVersion( void )
{
	SetSendCommand( &send_work, NC_VERSION ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, net_version, 4 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* a fight's result */
void Send_BattleResult( void )
{
	Uint8 a, b ;

	switch( CS_net_rule->net_no_record ){
	case 0 :
		a = 0 ;
		b = 0 ;
		break ;
	case 1 :
		a = 1 ;
		b = 0 ;
		break ;
	}
	SetSendCommand( &send_work, NC_RESULT ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, net_fight_time, 14 ) ;
	SetSendData8( &send_work, Play_Junle ) ;
	SetSendData8( &send_work, BATTLE_CNT ) ;
	SetSendData8( &send_work, WIN_CNT ) ;
	SetSendData8( &send_work, LOSE_CNT ) ;
	SetSendData8( &send_work, DRAW_CNT ) ;
	SetSendData8( &send_work, NET_FLAG ) ;
	SetSendData32( &send_work, BATTLE_SCORE ) ;
	SetSendData8( &send_work, a ) ;
	SetSendData8( &send_work, b ) ;
	SetSendData8( &send_work, 0 ) ;
	SetSendData8( &send_work, 0 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
	NET_FLAG = 0 ;
}

/* a file sent: its size and sum */
void Send_ReplayHeader( void )
{
	SetSendCommand( &send_work, NC_UPLOAD_HEAD ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData16( &send_work, download_split ) ;
	SetSendData32( &send_work, download_data_length ) ;
	SetSendData32( &send_work, download_checksum ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* a block of the file sent */
void Send_ReplayData( Uint16 size )
{
	SetSendCommand( &send_work, NC_UPLOAD_BLOCK ) ;
	SetSendCategory( &send_work, 16 ) ;
	SetSendData16( &send_work, read_download_num ) ;
	SetSendStringData2( &send_work, download_ptr, size ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
	download_ptr += size ;
}

void Send_ReplayFooter( void )
{
	SetSendCommand( &send_work, NC_UPLOAD_END ) ;
	SetSendCategory( &send_work, 16 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_ReplayPing( void )
{
	SetSendCommand( &send_work, NC_UPLOAD_ACK ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, read_download_num ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_EncodeStart( void )
{
	SetSendCommand( &send_work, NC_USER_BEGIN ) ;
	SetSendCategory( &send_work, 16 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the player's details, each coded */
void Send_UserTelephone( void )
{
	Encode( encode_buff, user_prof.tel, strlen( user_prof.tel ) ) ;
	SetSendCommand( &send_work, NC_USER_TEL ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, encode_buff, strlen( encode_buff ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_UserName( void )
{
	Encode( encode_buff, user_prof.name, strlen( user_prof.name ) ) ;
	SetSendCommand( &send_work, NC_USER_NAME ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, encode_buff, strlen( encode_buff ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_UserAddress( void )
{
	char buf[128] ;

	memset( buf, 0, sizeof( buf ) ) ;
	memset( buf, ' ', 7 ) ;
	strncpy( buf, user_prof.zip_code, strlen( user_prof.zip_code ) ) ;
	strncpy( &buf[7], user_prof.address, strlen( user_prof.address ) ) ;
	Encode( encode_buff, buf, strlen( buf ) ) ;
	SetSendCommand( &send_work, NC_USER_ADDRESS ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, encode_buff, strlen( encode_buff ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_UserCallNumber( void )
{
	Encode( encode_buff, user_prof.tel2, strlen( user_prof.tel2 ) ) ;
	SetSendCommand( &send_work, NC_USER_TEL2 ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, encode_buff, strlen( encode_buff ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_UserAge( void )
{
	SetSendCommand( &send_work, NC_USER_AGE ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, user_prof.age ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_UserMailAddress( void )
{
	Encode( encode_buff, user_prof.mail, strlen( user_prof.mail ) ) ;
	SetSendCommand( &send_work, NC_USER_MAIL ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, encode_buff, strlen( encode_buff ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_UserDirectMail( void )
{
	SetSendCommand( &send_work, NC_USER_WANT ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, user_prof.no_want ? 0 : 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_UserWork( void )
{
	Encode( encode_buff, user_prof.note, strlen( user_prof.note ) ) ;
	SetSendCommand( &send_work, 0x6138 ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, encode_buff, strlen( encode_buff ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_EndUserRegist( void )
{
	SetSendCommand( &send_work, NC_USER_END ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_KDDICharges( void )
{
	GetRecvData32( &USER_MONEY, recv_work ) ;
}

/* the player's record */
void Acc_RankRanking( void )
{
	Uint8 *p ;

	p = GetRecvData8( &user_rank2, recv_work ) ;
	p = GetRecvData32( &user_ranking2, p ) ;
	GetRecvData32( &user_ranking_total2, p ) ;
	if( !top_rank_now ){
		USER_RANK = user_rank2 ;
		USER_RANKING = user_ranking2 ;
		USER_RANKING_TOTAL = user_ranking_total2 ;
	}
}

void Acc_WinLose( void )
{
	Uint8 *p ;

	p = GetRecvData16( &user_battle2, recv_work ) ;
	p = GetRecvData16( &user_win2, p ) ;
	p = GetRecvData16( &user_lose2, p ) ;
	p = GetRecvData16( &user_draw2, p ) ;
	p = GetRecvData16( &user_invalid2, p ) ;
	p = GetRecvData32( &user_battle_point21, p ) ;
	GetRecvData32( &user_battle_point22, p ) ;
	if( !top_rank_now ){
		USER_BATTLE = user_battle2 ;
		USER_WIN = user_win2 ;
		USER_LOSE = user_lose2 ;
		USER_DRAW = user_draw2 ;
		USER_INVALID = user_invalid2 ;
		USER_BATTLE_POINT1 = user_battle_point21 ;
		USER_BATTLE_POINT2 = user_battle_point22 ;
	}
}

void Send_StartLobby( void )
{
	SetSendCommand( &send_work, NC_RIVAL_SHOWN ) ;
	SetSendCategory( &send_work, 16 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_KDDICharges( void )
{
	SetSendCommand( &send_work, NC_MONEY ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_GameParamater( void )
{
	SetSendCommand( &send_work, NC_MY_DATA ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendStringData2( &send_work, net_my_data, 640 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_RankRanking( Sint8 no )
{
	SetSendCommand( &send_work, NC_RANK ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_WinLose( Sint8 no )
{
	SetSendCommand( &send_work, NC_RECORD ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the controls: a keyboard in the fourth port */
void Send_DeviceData( void )
{
	device1 = 0 ;
	device2 = 0 ;
	if( port_peri[3]->info->type & PDD_DEVTYPE_KEYBOARD ) device3 = 1 ;
	else device3 = 0 ;
	SetSendCommand( &send_work, NC_CONTROLS ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, device1 ) ;
	SetSendData16( &send_work, device2 ) ;
	SetSendData16( &send_work, device3 ) ;
	SetSendData16( &send_work, 0 ) ;
	SetSendData16( &send_work, 0 ) ;
	SetSendData16( &send_work, 0 ) ;
	SetSendData16( &send_work, 0 ) ;
	SetSendData16( &send_work, 0 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* a number's place among n on a page */
Sint32 Unit2ClientUnit( Uint8 n, Uint16 no )
{
	Uint16 i ;

	if( no > n ) i = ( no - 1 ) % n ;
	else i = no - 1 ;
	return i ;
}

/* a room's people */
void Acc_PlazaJoin( void )
{
	Uint16 no ;
	Uint8 *p ;

	p = GetRecvData16( &no, recv_work ) ;
	p = GetRecvData16( &net_room_people[no - 1], p ) ;
}

void Acc_PlazaRemove( void )
{
	GetRecvDataString( anser_string, recv_work ) ;
}

Sint32 Acc_SiteMovement( void )
{
	GetRecvDataString( anser_string, recv_work ) ;
	return net_hdr.result ;
}

void Send_Req_PlazaJoin( Sint16 no )
{
	SetSendCommand( &send_work, NC_GAME_PEOPLE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_PlazaEntry( Sint16 no )
{
	SetSendCommand( &send_work, NC_MENU_SEL ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_GoToTop( void )
{
	SetSendCommand( &send_work, 0x6208 ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the fight asked for */
void Send_Req_SiteMovement( void )
{
	NET_REQ *req = &Site_info ;

	SetSendCommand( &send_work, NC_FIGHT_REQ ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, req->game ) ;
	SetSendData16( &send_work, req->req_kind ) ;
	SetSendData16( &send_work, req->room ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the people of the tournament's lobby */
void Acc_LobbyJoin( void )
{
	Uint16 no ;
	Uint8 *p ;

	p = GetRecvData16( &no, recv_work ) ;
	p = GetRecvData16( &LOBBY_JOIN[no - 1], p ) ;
}

void Send_Req_LobbyJoin( Sint16 no )
{
	SetSendCommand( &send_work, NC_LOBBY_PEOPLE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_LobbyEntry( Sint16 no )
{
	SetSendCommand( &send_work, NC_GAME_SEL ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_PlazaExit( void )
{
	SetSendCommand( &send_work, NC_GAMES_EXIT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_RoomMax( void )
{
	GetRecvData16( &ROOM_SUU, recv_work ) ;
}

/* a room's name */
void Acc_RoomTitle( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	GetRecvData16( &no, recv_work ) ;
	i = Unit2ClientUnit( 10, no ) ;
	room = &RoomInfo[i] ;
	if( room->no == no ){
		room->known |= 4 ;
		GetRecvDataString( room->name, &recv_work[2] ) ;
	}
}

void Acc_RoomJoin( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	GetRecvData16( &no, recv_work ) ;
	i = Unit2ClientUnit( 10, no ) ;
	room = &RoomInfo[i] ;
	if( room->no == no ){
		room->known |= 1 ;
		GetRecvData16( &room->people, &recv_work[2] ) ;
	}
}

void Acc_RoomStatus( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	GetRecvData16( &no, recv_work ) ;
	i = Unit2ClientUnit( 10, no ) ;
	room = &RoomInfo[i] ;
	if( room->no == no ){
		room->known |= 2 ;
		GetRecvData8( &room->state, &recv_work[2] ) ;
	}
}

void Acc_LobbyRemove( void )
{
	GetRecvDataString( anser_string, recv_work ) ;
}

void Send_Req_RoomMax( void )
{
	SetSendCommand( &send_work, NC_ROOM_CNT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_RoomTitle( Sint16 no )
{
	SetSendCommand( &send_work, NC_ROOM_NAME ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_RoomJoin( Sint16 no )
{
	SetSendCommand( &send_work, NC_ROOM_PEOPLE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_RoomStatus( Sint16 no )
{
	SetSendCommand( &send_work, NC_ROOM_STATE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_RoomEntry( Sint16 no )
{
	SetSendCommand( &send_work, NC_ROOM_SEL ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData16( &send_work, no ) ;
	SetSendData16( &send_work, 0 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_LobbyExit( void )
{
	SetSendCommand( &send_work, NC_ROOMS_EXIT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_RoomRemove( void )
{
	GetRecvDataString( anser_string, recv_work ) ;
}

void Acc_WaitJoin( void )
{
	GetRecvData16( &wait_join, recv_work ) ;
}

void Send_Req_RoomExit( void )
{
	SetSendCommand( &send_work, NC_ROOM_EXIT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_MatchingEntry( void )
{
	SetSendCommand( &send_work, NC_WAIT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_MatchingEntryCancel( void )
{
	SetSendCommand( &send_work, NC_WAIT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, 0 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_WaitJoin( void )
{
	SetSendCommand( &send_work, NC_REQ_CNT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* a fight's call: who calls */
void Acc_ChatMessage( void )
{
	Uint8 *p ;

	p = GetRecvDataString( CHAT_USER_ID, recv_work ) ;
	p = GetRecvDataString( net_caller_handle, p ) ;
	p = GetRecvDataString( net_caller_mes, p ) ;
	p = GetRecvData8( &net_caller_col0, p ) ;
	p = GetRecvData8( &net_caller_col1, p ) ;
	p = GetRecvData8( &net_caller_col2, p ) ;
	GetRecvData8( &net_caller_col3, p ) ;
	chat_msg_add( CHAT_USER_ID, net_caller_handle, net_caller_mes, net_caller_col0, net_caller_col1, net_caller_col2, net_caller_col3 ) ;
}

/* the fight asked for, as the server answers: its room's place */
Sint32 Acc_UserSite( void )
{
	NET_REQ *req = &Site_info ;
	Uint8 *p ;
	Uint8 c ;

	if( net_hdr.result ){
		GetRecvDataString( anser_string, recv_work ) ;
	} else {
		p = GetRecvData16( &Site_info.game, recv_work ) ;
		p = GetRecvData16( &Site_info.req_kind, p ) ;
		p = GetRecvData16( &Site_info.room, p ) ;
		p = GetRecvData8( &Site_info.find_ans, p ) ;
		p = GetRecvData8( &c, p ) ;
		p = GetRecvDataString( Site_info.place, p ) ;
		return req->find_ans ;
	}
	return net_hdr.result ;
}

/* a message to all, from the server */
void Acc_ManagerMessage( void )
{
	Uint8 *p ;

	manager_message_flag = 1 ;
	p = GetRecvDataString( net_srv_title, recv_work ) ;
	p = GetRecvDataString( net_srv_mes, p ) ;
}

/* a fight's call made */
void Acc_CallSign( void )
{
	search_data_get() ;
	VS_SEARCH_FLAG = call_sign_type + 1 ;
	fight_appear() ;
}

Sint32 Acc_Ans_CallRequest( void )
{
	GetRecvDataString( anser_string, recv_work ) ;
	return net_hdr.result ;
}

/* the text keyed in, sent */
void Send_ChatMessage( void )
{
	SetSendCommand( &send_work, NC_TEXT ) ;
	SetSendCategory( &send_work, 16 ) ;
	SetSendStringData2( &send_work, net_kbd_text, strlen( net_kbd_text ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_UserSite( void )
{
	SetSendCommand( &send_work, NC_FIND ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendStringData2( &send_work, SEARCH_ID, strlen( SEARCH_ID ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Ans_ManagerMessage( Sint8 no )
{
	SetSendCommand( &send_work, NC_SRV_MES ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendStringData2( &send_work, net_my_id, strlen( net_my_id ) ) ;
	SetSendStringData2( &send_work, net_srv_mes, strlen( net_srv_mes ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_CallRequest( Sint8 no )
{
	memcpy( net_riv_id, SEARCH_ID, 6 ) ;
	SetSendCommand( &send_work, NC_CALL ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendStringData2( &send_work, net_riv_id, strlen( net_riv_id ) ) ;
	SetSendStringData2( &send_work, net_my_mes, strlen( net_my_mes ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* a fight's call answered */
void Send_Ans_CallSigh( Sint8 no )
{
	SetSendCommand( &send_work, NC_CALL_ANS ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_PlayerSide( void )
{
	GetRecvData8( &USER_PL_ID, recv_work ) ;
}

/* the rival and the fight's rules */
void Acc_VsPlayerInfomation( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_riv_id, recv_work ) ;
	p = GetRecvDataString( net_riv_handle, p ) ;
	p = GetRecvDataOption2( net_riv_data, p ) ;
	p = GetRecvData16( &net_riv_rank, p ) ;
	p = GetRecvData16( &VS_USER_WIN, p ) ;
	p = GetRecvData16( &VS_USER_LOSE, p ) ;
	p = GetRecvData16( &VS_USER_DRAW, p ) ;
	p = GetRecvData16( &VS_USER_INVALID, p ) ;
}

void Acc_RuleData( void )
{
	GetRecvDataOption2( net_rules, recv_work ) ;
}

void Acc_BattleCode( void )
{
	GetRecvDataString( net_fight_time, recv_work ) ;
}

void Acc_MatchingTelNumber( void )
{
	GetRecvDataString( net_dial_no, recv_work ) ;
}

void Send_Req_PlayerSide( Sint8 no )
{
	SetSendCommand( &send_work, NC_SIDE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_VsPlayerInfomation( void )
{
	SetSendCommand( &send_work, NC_RIVAL ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_RuleData( void )
{
	SetSendCommand( &send_work, NC_RULES ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_BattleCode( void )
{
	SetSendCommand( &send_work, NC_FIGHT_TIME ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_MatchingTelNumber( void )
{
	SetSendCommand( &send_work, NC_DIAL_NO ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* a list of names */
void Acc_NewsTag( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = GetRecvData8( &news_suu, recv_work ) ;
	for( i = 0 ; i < news_suu ; i ++ ) p = GetRecvDataString( net_news_kind_name[i], p ) ;
}

void Acc_NewsText( void )
{
	GetRecvDataString( net_news_kind_mes[read_news_num], recv_work ) ;
}

void Send_Req_NewsTag( void )
{
	SetSendCommand( &send_work, NC_NEWS_KINDS ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_NewsText( Uint8 no )
{
	SetSendCommand( &send_work, NC_NEWS_KIND_MES ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

/* the files' names and notes */
void Acc_DownLoadTag( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = GetRecvData8( &download_suu, recv_work ) ;
	for( i = 0 ; i < download_suu ; i ++ ){
		p = GetRecvDataString( net_file_name[i], p ) ;
		p = GetRecvDataString( net_file_line[i], p ) ;
	}
}

/* a file to come: its size and sum */
void Acc_DownLoadHeader( void )
{
	Uint8 *p ;

	p = GetRecvData16( &download_split, recv_work ) ;
	p = GetRecvData32( &download_data_length, p ) ;
	p = GetRecvData32( &download_checksum, p ) ;
}

/* a block of the file */
void Acc_DownLoadData( void )
{
	Uint16 size ;
	Uint16 no ;
	Uint8 *p ;

	p = GetRecvData16( &no, recv_work ) ;
	p = GetRecvData16( &size, p ) ;
	GetRecvDataOption( download_ptr, p, size ) ;
	download_ptr += size ;
}

void Acc_DownLoadPing( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_echo_str, recv_work ) ;
	p = GetRecvData16( &data_ping_number, p ) ;
}

void Send_Req_DownLoadTag( void )
{
	SetSendCommand( &send_work, NC_FILE_LIST ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_DownLoadData( Uint8 no )
{
	SetSendCommand( &send_work, NC_FILE_HEAD ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendStringData2( &send_work, net_file_name[no], strlen( net_file_name[no] ) ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_DownLoadPing( void )
{
	SetSendCommand( &send_work, NC_FILE_ECHO ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendStringData2( &send_work, net_echo_str, strlen( net_echo_str ) ) ;
	SetSendData16( &send_work, data_ping_number ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_PatchInfomation( void )
{
	Uint8 *p ;

	p = GetRecvDataString( game_version_now, recv_work ) ;
}

void Acc_PatchHeader( void )
{
	Uint8 *p ;

	p = GetRecvData16( &download_split, recv_work ) ;
	p = GetRecvData32( &download_data_length, p ) ;
	p = GetRecvData32( &download_checksum, p ) ;
}

void Acc_PatchData( void )
{
	Uint16 size ;
	Uint16 no ;
	Uint8 *p ;

	p = GetRecvData16( &no, recv_work ) ;
	p = GetRecvData16( &size, p ) ;
	GetRecvDataOption( download_ptr, p, size ) ;
	download_ptr += size ;
}

void Acc_PatchPing( void )
{
	Uint8 *p ;

	p = GetRecvData8( &net_echo_b1, recv_work ) ;
	p = GetRecvData8( &net_echo_b2, p ) ;
	p = GetRecvData16( &data_ping_number, p ) ;
}

void Send_Req_PatchData( void )
{
	SetSendCommand( &send_work, NC_PATCH_VER ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, platform ) ;
	SetSendData8( &send_work, crule ) ;
	SetSendStringData2( &send_work, game_version_now, 4 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_PatchPing( void )
{
	SetSendCommand( &send_work, NC_PATCH_ECHO ) ;
	SetSendCategory( &send_work, 2 ) ;
	SetSendData8( &send_work, net_echo_b1 ) ;
	SetSendData8( &send_work, net_echo_b2 ) ;
	SetSendData16( &send_work, data_ping_number ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_TopRankingTag( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = GetRecvData8( &top_rank_suu, recv_work ) ;
	for( i = 0 ; i < top_rank_suu ; i ++ ) p = GetRecvDataString( net_rank_name[i], p ) ;
}

void Acc_TopRankingSuu( void )
{
	GetRecvData16( &top_ranker_suu, recv_work ) ;
}

void Acc_TopRanking( void )
{
	Uint16 no ;
	Sint32 n ;
	Uint8 *p ;

	p = GetRecvData16( &no, recv_work ) ;
	n = Unit2ClientUnit( 5, read_top_ranker_num ) ;
	p = GetRecvDataString( net_rank_page[n], p ) ;
}

void Send_Req_TopRankingTag( void )
{
	SetSendCommand( &send_work, NC_RANK_NAMES ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TopRankingSuu( Uint8 no )
{
	SetSendCommand( &send_work, NC_RANK_PLAYERS ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TopRanking( Uint8 no, Uint16 page, Uint16 n )
{
	SetSendCommand( &send_work, NC_RANK_PAGE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendData16( &send_work, page ) ;
	SetSendData16( &send_work, n ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_InvitationTag( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_srv_lines[0], recv_work ) ;
	p = GetRecvDataString( net_srv_lines[1], p ) ;
	p = GetRecvData8( &net_list_pages, p ) ;
}

void Acc_InvitationText( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = GetRecvDataString( net_list_title, recv_work ) ;
	p = GetRecvData8( &net_news_cnt, p ) ;
	if( net_news_cnt ){
		if( net_news_cnt >= 5 ) net_news_cnt = 5 ;
		for( i = 0 ; i < net_news_cnt ; i ++ ) p = GetRecvData8( &invitation_button[i], p ) ;
	}
}

void Acc_Ans_InvitationAgree( void )
{
	GetRecvDataString( anser_string, recv_work ) ;
}

void Acc_InvitationButton( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_news_titles[free_request_num - 1], recv_work ) ;
	p = GetRecvDataString( net_news_texts[free_request_num - 1], p ) ;
}

void Send_Req_InvitationTag( void )
{
	SetSendCommand( &send_work, NC_SRV_LINES ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_InvitationText( Uint8 no )
{
	SetSendCommand( &send_work, NC_NEWS_LIST ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_InvitationAgree( Uint8 no )
{
	SetSendCommand( &send_work, NC_NEWS_ANS ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_InvitationButton( Uint8 no )
{
	SetSendCommand( &send_work, NC_NEWS ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_RegurationHeader( void )
{
	Uint8 *p ;

	p = GetRecvDataString( reguration_version_now, recv_work ) ;
	p = GetRecvDataString( reguration_version_agree, p ) ;
}

void Acc_RegurationText( Uint8 no )
{
	Uint8 *p ;

	p = GetRecvDataString( net_topic_title[no], recv_work ) ;
	p = GetRecvDataString( net_topic_text[no], p ) ;
}

void Acc_RegurationFooter( void )
{
}

void Acc_Ans_RegurationAgree( void )
{
	GetRecvDataString( anser_string, recv_work ) ;
}

void Send_Req_RegurationHeader( void )
{
	SetSendCommand( &send_work, NC_TOPIC_VER ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendStringData2( &send_work, net_version_p, 4 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_RegurationAgree( void )
{
	SetSendCommand( &send_work, NC_TOPIC_SEEN ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendStringData2( &send_work, reguration_version_now, 4 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Acc_PubInfomation( void )
{
	GetRecvData8( &Read_pub_number, recv_work ) ;
}

void Acc_PubTextData( void )
{
	GetRecvDataString( NET_PUB_PTR->text, recv_work ) ;
}

void Acc_PubTime( void )
{
	GetRecvData16( &Disp_pub_timer, recv_work ) ;
}

/* the first list's pages and size */
void Acc_PubGraphHeader( void )
{
	Uint8 *p ;

	p = GetRecvData16( &NetPub.pages1, recv_work ) ;
	p = GetRecvData32( &NetPub.total1, p ) ;
}

/* a page of the first list, added to what has come */
void Acc_PubGraphData( void )
{
	Uint8 *p ;
	Uint16 n ;
	Uint16 page ;

	p = GetRecvData16( &page, recv_work ) ;
	p = GetRecvData16( &n, p ) ;
	NetPub.size1 += n ;
	if( NetPub.size1 <= 0x900 ){
		GetRecvDataOption( NetPub.list1, p, n ) ;
		NetPub.list1 += n ;
	}
}

/* the second list's pages and size */
void Acc_PubWallHeader( void )
{
	Uint8 *p ;

	p = GetRecvData16( &NetPub.pages2, recv_work ) ;
	p = GetRecvData32( &NetPub.total2, p ) ;
}

/* a page of the second list */
void Acc_PubWallData( void )
{
	Uint8 *p ;
	Uint16 n ;
	Uint16 page ;

	p = GetRecvData16( &page, recv_work ) ;
	p = GetRecvData16( &n, p ) ;
	NetPub.size2 += n ;
	if( NetPub.size2 <= 0x300 ){
		GetRecvDataOption( NetPub.list2, p, n ) ;
		NetPub.list2 += n ;
	}
}

void Send_Req_PubInfomation( void )
{
	SetSendCommand( &send_work, NC_LIST_KIND ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_PubTextData( Sint8 no )
{
	SetSendCommand( &send_work, NC_LIST_TEXT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_PubTime( Sint8 no )
{
	SetSendCommand( &send_work, NC_LIST_SEC ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_PubGraphData( Sint8 no )
{
	SetSendCommand( &send_work, NC_LIST1_SIZE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_PubWallData( Sint8 no )
{
	SetSendCommand( &send_work, NC_LIST2_SIZE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TourEntry( void )
{
	SetSendCommand( &send_work, NC_ENTRY ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrMyEntry( void )
{
	SetSendCommand( &send_work, NC_MY_ENTRY ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_FightTournament( void )
{
	SetSendCommand( &send_work, NC_TOUR_STATE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrEndSignal( void )
{
	SetSendCommand( &send_work, NC_TOUR_TOP ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_BattleResultTournament( void )
{
	Uint8 c ;

	if( WIN_CNT == 0 ) c = 0 ;
	else c = 1 ;
	SetSendCommand( &send_work, NC_TOUR_BACK ) ;
	SetSendCategory( &send_work, 16 ) ;
	SetSendData8( &send_work, c ) ;
	SetSendData16( &send_work, TOURNAMENT_NUMBER ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TournamentStatus( void )
{
	SetSendCommand( &send_work, NC_ENTRY_STATE ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrEntryJoin( void )
{
	SetSendCommand( &send_work, NC_ENTRY_CNT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrEntryList( Uint8 no )
{
	SetSendCommand( &send_work, NC_ENTRY_NO ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrBattleInfomation( void )
{
	SetSendCommand( &send_work, NC_DRAW ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrInfomation( void )
{
	SetSendCommand( &send_work, NC_LOBBY_MES ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrTitle( void )
{
	SetSendCommand( &send_work, NC_TOUR_TEXT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrGameRule( void )
{
	SetSendCommand( &send_work, NC_ENTRY_TEXT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TournamentBlock( Uint8 no )
{
	SetSendCommand( &send_work, NC_DRAW_BLOCK ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendData8( &send_work, no ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

void Send_Req_TrEntryTime( void )
{
	SetSendCommand( &send_work, NC_SEC_LEFT ) ;
	SetSendCategory( &send_work, 1 ) ;
	SetSendCommandLen( &send_work ) ;
	Write_Socket( &send_work ) ;
}

Sint32 Acc_TourEntry( void )
{
	Uint8 c ;

	GetRecvData8( &c, recv_work ) ;
	return c ;
}

Sint32 Acc_TrEntryAgain( void )
{
	memcpy( &Tour_reentry_flag, recv_work, 1 ) ;
	return Tour_reentry_flag ;
}

/* our own entry's place and marks */
void Acc_TrMyEntry( void )
{
	Uint8 *p ;

	p = GetRecvData8( &net_my_entry.block, recv_work ) ;
	p = GetRecvData8( &net_my_entry.place, p ) ;
	p = GetRecvData8( &net_my_entry.round, p ) ;
	p = GetRecvData8( &net_my_entry.win, p ) ;
	p = GetRecvData8( &net_my_entry.out, p ) ;
}

Sint32 Acc_FightAnswerTour( void )
{
	Uint8 c ;

	memcpy( &c, recv_work, 1 ) ;
	return c ;
}

Sint32 Acc_TrEndSignal( void )
{
	Uint8 *p ;
	Uint8 c ;

	p = GetRecvData8( &c, recv_work ) ;
	p = GetRecvData8( &net_tour_top[0].block, p ) ;
	p = GetRecvData8( &net_tour_top[0].place, p ) ;
	p = GetRecvData8( &net_tour_top[1].block, p ) ;
	p = GetRecvData8( &net_tour_top[1].place, p ) ;
	return c ;
}

void Acc_TournamentStatus( void )
{
	Tournament_status = recv_work[0] ;
}

void Acc_TourEntryJoin( void )
{
	Uint8 n ;

	ENTRY_MAX = recv_work[0] ;
	n = recv_work[1] ;
	if( !n || ENTRY_SUU < n ) ENTRY_SUU = n ;
	EntryPageMax = ( ENTRY_MAX - 1 ) / 8 ;
}

void Acc_TrEntryList( Sint32 no )
{
	Uint8 *p ;
	Uint8 c ;

	p = GetRecvData8( &c, recv_work ) ;
	if( FirstEntryNo == c ){
		net_entry_list[EntryDispCount].place = c ;
		p = GetRecvDataString( net_entry_list[EntryDispCount].id, p ) ;
		p = GetRecvDataString( net_entry_list[EntryDispCount].handle, p ) ;
	}
}

/* the draw: each block's players, and those who went on to the second and third rounds */
void Acc_TrBattleInfomation( void )
{
	int i, j, k ;
	Uint8 cnt, lo, hi, round, no ;

	memset( net_draw_round_2, 0, sizeof( net_draw_round_2 ) ) ;
	memset( net_draw_round_3, 0, sizeof( net_draw_round_3 ) ) ;
	GetRecvDataOption( &net_draw_buf, &recv_work[2], sizeof( net_draw_buf ) ) ;
	cnt = ENTRY_MAX ;
	if( ENTRY_MAX <= 8 ) cnt = 8 ;
	k = 0 ;
	for( i = 0 ; i < cnt / 8 ; i ++ ){
		for( j = 0 ; j < 8 ; j ++ ){
			lo = net_draw_buf[k] & 15 ;
			hi = net_draw_buf[k] >> 7 & 1 ;
			k ++ ;
			if( 0 ) hi = 15 ;	/* left out of the build */
			if( lo <= 2 ) round = 1 ;
			else if( lo <= 5 ) round = 2 ;
			else round = 3 ;
			net_tour_entry[i][j].win = lo ;
			net_tour_entry[i][j].out = hi ;
			net_tour_entry[i][j].round = round ;
			if( round == 2 ){
				no = net_tour_entry[i][j].block ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7] = net_tour_entry[i][j] ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7].win = lo - 3 ;
			}
			else if( round == 3 ){
				no = net_tour_entry[i][j].block ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7] = net_tour_entry[i][j] ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7].win = lo - 3 ;
				net_draw_round_3[0][( no - 1 ) / 8] = net_tour_entry[i][j] ;
				net_draw_round_3[0][( no - 1 ) / 8].win = lo - 6 ;
			}
		}
	}
}

void Acc_TrInfomation( void )
{
	Uint8 *p ;
	Uint8 c ;

	p = GetRecvData8( &c, recv_work ) ;
	p = GetRecvDataString( net_lobby_mes, p ) ;
}

void Acc_TourTitle( void )
{
	GetRecvDataString( net_tour_text, recv_work ) ;
}

void Acc_TrGameRule( void )
{
	GetRecvDataString( net_entry_text, recv_work ) ;
}

/* a block of the draw: its eight players' names */
void Acc_TournamentBlock( void )
{
	Uint8 *p ;
	Uint8 c ;
	int j ;
	NET_ENTRY *e ;

	p = GetRecvData8( &c, recv_work ) ;
	for( j = 0 ; j < 8 ; j ++ ){
		e = &net_tour_entry[c - 1][j] ;
		e->block = c ;
		e->place = j + 1 ;
		p = GetRecvDataString( e->id, p ) ;
		p = GetRecvDataString( e->handle, p ) ;
	}
}

void Acc_TrEntryTime( void )
{
	Uint16 w ;

	GetRecvData16( &w, recv_work ) ;
	if( w ){
		rest_entry_time = w ;
		rest_entry_ctr = 60 ;
	}
}

void Acc_TrStartSignal( void )
{
	GetRecvData16( &TOURNAMENT_NUMBER, recv_work ) ;
}

void Acc_TrEntryListAuto( Sint32 no )
{
	Uint8 *p ;
	Uint8 c ;

	p = GetRecvData8( &c, recv_work ) ;
	if( EntryPageNo * 8 < c && c < EntryPageNo * 8 + 9 ){
		net_entry_list[( c - 1 ) & 7].place = c ;
		p = GetRecvDataString( net_entry_list[( c - 1 ) & 7].id, p ) ;
		p = GetRecvDataString( net_entry_list[( c - 1 ) & 7].handle, p ) ;
	}
}

/* the server's texts with tags: <BODY>, <SIZE=n>, <COLOR=n>, <BR>, <CENTER>, <LEFT>, <RIGHT>, <LF=n>
   and <END>, cut into lines and drawn */

/* a tag's name, after its '<': up to its '>', or END if there is none */
void Split_TagCode( void )
{
	char *p ;
	Uint16 n ;

	p = tag_buffer ;
	memset( tag_buffer, 0, sizeof( tag_buffer ) ) ;
	n = 0 ;
	while( 1 ){
		if( ( *p = *html_string_ptr ) == '>' ) break ;
		else {
			n ++ ;
			html_string_ptr ++ ;
			p ++ ;
			if( n >= 25 || SJIS_1ST( (Uint8)*html_string_ptr ) ){
				memset( tag_buffer, 0, sizeof( tag_buffer ) ) ;
				strcpy( tag_buffer, "END" ) ;
				html_end_flag = 2 ;
				return ;
			}
		}
	}
	html_string_ptr ++ ;
}

const char net_version[] = "1000" ;	/* the game's version */

char *net_tag_test[10] = {	/* texts to try the tags with */
	"<BODY><CENTER>てすと<COLOR=1>てすとてすと<BR>",
	"<BODY><COLOR=0>黒<COLOR=1>赤<COLOR=2>緑<COLOR=3>黄<BR>",
	"<BODY><COLOR=4>青<COLOR=5>桃<COLOR=6>空<COLOR=7>白<BR>",
	"<BODY><COLOR=4>ABC<COLOR=5>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
	"<BODY><COLOR=4>\\<<COLOR=5>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
	"<BODY><COLOR=4>あ\\<<COLOR=5>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
	"<BODY><RIGHT>黒<COLOR=1>赤<COLOR=2>緑<COLOR=3>黄<BR>",
	"<BODY><RIGHT>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
	"<BODY><CENTER>黒<COLOR=1>赤<COLOR=2>緑<COLOR=3>黄<BR>",
	"<BODY><CENTER>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
} ;
char net_game_dummy[] = "<C" ;	/* not read */

/* the tag read: its bit in the line, and its number */
void Analysis_TagCode( void )
{
	static char *tag_tbl[10] = {
		"DUMMY", "BODY", "SIZE", "COLOR", "BR", "CENTER", "LEFT", "RIGHT", "END", "LF",
	} ;
	char buf[8] ;
	int no ;

	for( no = 0 ; no < 10 ; no ++ ){
		if( strstr( tag_buffer, tag_tbl[no] ) ) break ;
	}
	switch( no ){
	case 1 :
		dp->tags |= 0x01 ;
		break ;
	case 4 :
		dp->tags |= 0x08 ;
		break ;
	case 5 :
		dp->tags |= 0x10 ;
		break ;
	case 6 :
		dp->tags |= 0x20 ;
		break ;
	case 7 :
		dp->tags |= 0x40 ;
		break ;
	case 8 :
		dp->tags |= 0x80 ;
		break ;
	case 2 :
		dp->tags |= 0x02 ;
		dp->size = tag_buffer[5] - '0' ;
		if( dp->size > 10 ) dp->size = 5 ;
		break ;
	case 3 :
		memset( buf, 0, sizeof( buf ) ) ;
		dp->tags |= 0x04 ;
		if( tag_buffer[6] >= '0' && tag_buffer[6] <= '9' ) dp->col = tag_buffer[6] - '0' ;
		else if( tag_buffer[6] >= 'a' && tag_buffer[6] <= 'f' ) dp->col = tag_buffer[6] - 'a' + 10 ;
		else dp->col = tag_buffer[6] - 'A' + 10 ;
		if( dp->col > 15 ) dp->col = 7 ;
		break ;
	case 9 :
		dp->tags |= 0x100 ;
		dp->lf = tag_buffer[3] - '0' ;
		if( dp->lf > 9 ) dp->lf = 9 ;
		break ;
	default :
		break ;
	}
	html_tag_flag = no ;
}

/* the tags at the cursor, up to a <BR>, <END> or <LF> */
void check_halfcode( void )
{
	int c ;

	if( *html_string_ptr == '\\' ) return ;
	if( *html_string_ptr != '<' ) return ;
	do {
		c = (Uint8)*html_string_ptr ;
		if( SJIS_1ST( c ) ) return ;
		if( c != '<' ) return ;
		html_string_ptr ++ ;
		Split_TagCode() ;
		Analysis_TagCode() ;
	} while( !( dp->tags & 0x188 ) ) ;
}

/* the text cut into lines, up to a <BR>, <END> or <LF> */
void Analysis_StringData( void )
{
	Uint8 n ;
	int c ;

	memset( display_buffer, 0, sizeof( display_buffer ) ) ;
	dp_before = dp = display_buffer ;
	html_line_len = 0 ;
	html_tag_flag = 0 ;
	n = 0 ;
	while( html_tag_flag != 4 && html_tag_flag != 8 && html_tag_flag != 9 ){
		for( ; ; ){
			if( n > 30 ){
				html_end_flag = 1 ;
				return ;
			}
			c = (Uint8)*html_string_ptr ;
			if( !SJIS_1ST( c ) ){
				if( *html_string_ptr == '\0' ){
					html_end_flag = 1 ;
					return ;
				}
				html_tag_flag = 0 ;
				check_halfcode() ;
				if( html_tag_flag == 0 ){
					html_line_len ++ ;
					if( *html_string_ptr == '\\' ){
						html_string_ptr += 1 ;
						dp->tags = 1 ;
						dp->str = html_string_ptr ;
						dp->len = 1 ;
						dp_before = dp ;
						dp ++ ;
						n ++ ;
					} else {
						html_string_ptr ++ ;
						dp_before->len ++ ;
					}
				}
				else {
					if( html_tag_flag == 8 || html_tag_flag == 4 || html_tag_flag == 9 ){
						if( html_end_flag != 2 && html_tag_flag == 8 ) html_end_flag = 1 ;
						return ;
					}
					if( *html_string_ptr == '\\' ){
						html_string_ptr ++ ;
						dp->len = 1 ;
						html_line_len ++ ;
					}
					else dp->len = 0 ;
					dp->str = html_string_ptr ;
					dp_before = dp ;
					dp ++ ;
					n ++ ;
				}
			}
			else {
				html_string_ptr += 2 ;
				dp_before->len += 2 ;
				html_line_len += 2 ;
			}
		}
	}
}

/* the lines drawn, with their tags' sizes, colours and places */
void Display_StringData( void )
{
	static Uint8 col_tbl[16] = {
		0x1f, 0x02, 0x18, 0x04, 0x15, 0x19, 0x03, 0x00,
		0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
	} ;
	static Float size_tbl[11] = {
		0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.1f, 1.2f, 1.3f, 1.4f, 1.5f,
	} ;
	int no ;
	int i ;

	if( html_end_flag == 2 ) return ;
	dp = display_buffer ;
	for( i = 0 ; i < 30 ; i ++ ){
		if( !dp->len && !dp->tags ) return ;
		tag_flag = dp->tags ;
		for( no = 1 ; no < 17 ; no = no + 1 ){
			if( tag_flag & 1 ){
				tag_flag = tag_flag >> 1 ;
				switch( no ){
				case 1 :
					switch( html_layout ){
					case 5 :
						x_pos = 18 - ( html_line_len >> 1 ) ;
						html_x = html_default_x + size_tbl[html_size] / 2.0f * x_pos * 24.0f ;
						break ;
					case 6 :
						html_x = html_default_x ;
						break ;
					case 7 :
						x_pos = 36 - html_line_len ;
						html_x = html_default_x + size_tbl[html_size] / 2.0f * x_pos * 24.0f ;
						break ;
					}
					break ;
				case 4 :
					html_x = html_default_x ;
					html_y += size_tbl[html_size] * 24.0f ;
					break ;
				case 5 :
					html_layout = 5 ;
					x_pos = 18 - ( html_line_len >> 1 ) ;
					html_x = html_default_x + size_tbl[html_size] / 2.0f * x_pos * 24.0f ;
					break ;
				case 6 :
					html_layout = 6 ;
					html_x = html_default_x ;
					break ;
				case 7 :
					html_layout = 7 ;
					x_pos = 36 - html_line_len ;
					html_x = html_default_x + size_tbl[html_size] / 2.0f * x_pos * 24.0f ;
					break ;
				case 8 :
					return ;
				case 2 :
					html_size = dp->size ;
					break ;
				case 3 :
					font_col_set( col_tbl[dp->col] ) ;
					break ;
				case 9 :
					html_x = html_default_x ;
					html_y += size_tbl[html_size] * dp->lf * 24.0f ;
					break ;
				}
			}
			else {
				tag_flag = tag_flag >> 1 ;
				if( tag_flag == 0 ) break ;
			}
		}
		if( dp->len && dp->str ){
			memset( disp_buffer, 0, sizeof( disp_buffer ) ) ;
			memcpy( disp_buffer, dp->str, dp->len ) ;
			disp_buffer[dp->len] = '\0' ;
			font_zoom_set( size_tbl[html_size], size_tbl[html_size] ) ;
			font_print( html_x, html_y, html_z, disp_buffer ) ;
			html_x += size_tbl[html_size] / 2.0f * dp->len * 24.0f ;
		}
		dp ++ ;
	}
}

/* a text with tags drawn at x, y */
void nwDispStr_Html( Float x, Float y, Float z, char *str )
{
	if( SJIS_1ST( (Uint8)*str ) ) return ;
	html_x = x ;
	html_y = y ;
	html_z = z ;
	html_default_x = x ;
	html_default_y = y ;
	html_color = 0 ;
	html_size = 5 ;
	html_layout = 6 ;
	html_string_ptr = str ;
	html_end_flag = 0 ;
	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	for( net_line_no = 0 ; net_line_no < 13 ; net_line_no ++ ){
		Analysis_StringData() ;
		Display_StringData() ;
		if( html_end_flag ) break ;
	}
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the server's text made into page no: each letter after its colour */
void nwChange_Html2CmString( int no )
{
	NET_LINE *line ;
	char *dst ;
	int i, j ;

	html_color = 8 ;
	html_size = 5 ;
	html_string_ptr = &NET_PUB_PTR->text[0] ;
	html_end_flag = 0 ;
	Analysis_StringData() ;
	if( html_end_flag == 2 ) return ;
	line = display_buffer ;
	dst = NET_PUB_PTR->page_text[no] ;
	for( i = 0 ; i < 50 ; i ++ ){
		for( j = 0 ; j < 16 ; j ++ ){
			if( line->tags >> j & 1 ){
				switch( j + 1 ){
				case 1 :
					break ;
				case 8 :
					return ;
				case 3 :
					html_color = line->col + 1 ;
					break ;
				}
			}
		}
		if( line->len && line->str ){
			while( line->len ){
				*dst ++ = html_color ;
				if( !SJIS_1ST( (Uint8)*line->str ) ){
					*dst ++ = *line->str ++ ;
					line->len -- ;
				}
				else {
					*dst ++ = *line->str ++ ;
					*dst ++ = *line->str ++ ;
					line->len -= 2 ;
				}
			}
		}
		line ++ ;
	}
}

/* a text of news for Capcom's Gundam game, which no routine reads */
char net_gundam_ad[] = "<BODY><COLOR=2>起動戦士<COLOR=6>ガンダム　<COLOR=1>連邦<COLOR=2>ｖｓ<COLOR=4>ジオン　　<COLOR=7>今秋発売予定！　　最大４人同時プレイ！連邦軍とジオン軍にわかれて２対２のチームバトル！　１ｓｔガンダムに登場したモビルスーツがすべて使用可能！<END>" ;

/* the font's colour for each of the banner's text colours */
Uint8 cm_col_tbl[8] = { 0x1f, 0x02, 0x18, 0x04, 0x15, 0x19, 0x03, 0x00 } ;

/* the save data's buffers set, and the settings from them */
void CS_Network_init( void )
{
	get_net_vsconf( net_riv_data ) ;
	net_rule_set( net_rules ) ;
}

/* the home game's work cleared */
void nwInit_WorkReset( void )
{
	nwInit_UserProfile() ;
	reguration_read_num = 0 ;
	memset( net_topic_title, 0, sizeof( net_topic_title ) ) ;
	memset( net_topic_text, 0, sizeof( net_topic_text ) ) ;
	memset( net_outside_no, 0, 5 ) ;
	DialType = 0 ;
	net_outside_flag = 0 ;
	memset( net_rival_rec, 0, sizeof( net_rival_rec ) ) ;
	memset( game_version_now, 0, 8 ) ;
	strcpy( game_version_now, sys_version ) ;
}

void nwInit_WorkSoftReset( void )
{
	net_exit_step = 0 ;
	net_kbd.key = 0 ;
}

void nwReload_LobbyChar( Uint8 flag )
{
	net_char_change = 0 ;
	Dcon_Work_Init() ;
	net_char_load( 1 ) ;
	data_init_1line() ;
	if( flag ){
		PUB_R_No_0 = 10 ;
		Disp_pub_timer = 60 ;
		publicity_req_timer = 60 ;
	}
}

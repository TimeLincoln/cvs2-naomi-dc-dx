/* A file from the network saved to the memory card: the choice of one of the files to take, asked
   yes or no, the file asked of the server and its sum checked, then saved, with the messages on the
   way, the list's lines and its cursor. */
#include "dc.h"
#include "scr.h"

#define NET_FILE_BUFF	( ( Uint8 * )RAM_ADRS( 0x0C510000 ) )	/* where a file from the server is kept */

extern PLAYER_WORK *tk_eff_set( Uint8 kind, Sint16 no, void ( *func )( PLAYER_WORK *w ) ) ;	/* this module declared the kind unsigned */
extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_lever_ck( Uint8 *p, Uint8 max, Uint8 mode ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_time_disp( void ) ;
extern Sint32 Task_bar_ck( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern void nwReload_LobbyChar( Uint8 flag ) ;
extern void nwErase_ProgressBar( void ) ;
extern Sint32 replay_save_move( void ) ;	/* the last match's replay saved: nonzero once done */
extern void nwReq_DownLoadData( Uint8 no ) ;
extern void download_data_set( int kind, void *data ) ;
extern char *strstr( const char *s1, const char *s2 ) ;

extern Sint8 Hear_Come_Enable ;
extern Uint8 *download_ptr ;	/* the file's bytes, as they are checked or sent */
extern Uint8 download_suu ;	/* the files to take */
extern char net_file_line[3][768] ;	/* their lines */
extern char net_file_name[3][128] ;	/* and their names */
extern Uint32 download_data_length ;	/* the file's size */
extern Uint32 download_checksum ;	/* its sum */
extern Uint8 net_disp_set ;	/* set when a step chose this frame's drawing */
extern Uint8 net_move_skip ;	/* set when a step moved the works itself */
extern Uint8 net_char_change ;
extern Uint8 dialog_signal ;

Float net_save_dummy[4] = { 0.0f, 0.0f, 0.0f, 0.0f } ;	/* not read */
Float download_pos[6] = { 104.0f, 115.0f, 104.0f, 229.0f, 104.0f, 343.0f } ;	/* the files' lines */

void Set_DownLoadChar( NET_FILE *file ) ;
Sint32 Calc_DownloadChecksum( Uint8 *p ) ;
static void tk_eff_mv( PLAYER_WORK *w ) ;
static void tk_eff_mv3( PLAYER_WORK *w ) ;

/* a file saved: 1 when the player goes back, -1 until then */
Sint32 nwSetMenu_DbDownLoad( NET_FILE *file )
{
	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		Set_DownLoadChar( file ) ;
		break ;
	case 1 :
		Hear_Come_Enable = 1 ;
		if( !Task_bar_ck() ){
			tk_lever_ck( &file->sel_no, download_suu, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				file->routine_0 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				if( file->sel_no != download_suu ){
					file->sel_no = download_suu ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
			}
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		if( file->sel_no != download_suu ){
			file->routine_0 ++ ;
			file->routine_1 = 0 ;
			file->mes_no = 0 ;
		}
		else return 1 ;
		break ;
	case 3 :	/* asked yes or no */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			Hear_Come_Enable = 0 ;
			file->yes_no = 1 ;
			file->timer = 32 ;
			tk_disp_dialog2( 4, &file->yes_no ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer < 0 ) file->routine_1 ++ ;
			break ;
		case 2 :
			tk_lever_ck( &file->yes_no, 1, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				dialog_signal = 1 ;
				file->routine_1 ++ ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( KEY_MK ) ){
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				tk_erase_dialog( 4 ) ;
			}
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 ++ ;
				file->timer = 12 ;
				tk_erase_dialog( 4 ) ;
			}
			break ;
		case 4 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			if( !file->yes_no ){
				file->routine_0 ++ ;
				file->routine_1 = 0 ;
			}
			else {
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
			}
			break ;
		}
		break ;
	case 4 :	/* the file asked of the server and checked */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 32 ;
			tk_disp_dialog( 6 ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->file_err = 0 ;
			nwReq_DownLoadData( file->sel_no ) ;
			break ;
		case 2 :
			file->routine_1 ++ ;
			file->timer = 30 ;
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->timer = 12 ;
			tk_erase_dialog( 6 ) ;
			nwErase_ProgressBar() ;
			break ;
		case 4 :
			file->timer -- ;
			if( file->timer < 0 ){
				if( !Calc_DownloadChecksum( NET_FILE_BUFF ) || file->file_err ){
					file->routine_0 ++ ;
					file->routine_1 = 0 ;
					Hear_Come_Enable = 1 ;
				}
				else {
					file->routine_0 = 6 ;
					file->routine_1 = 0 ;
				}
			}
			break ;
		}
		break ;
	case 5 :	/* it did not come */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 152 ;
			tk_disp_dialog( 9 ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 ++ ;
				file->timer = 12 ;
				tk_erase_dialog( 9 ) ;
			}
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			break ;
		}
		break ;
	case 6 :	/* it came */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 92 ;
			tk_disp_dialog( 13 ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 ++ ;
				file->timer = 12 ;
				tk_erase_dialog( 13 ) ;
			}
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 7 ;
			file->routine_1 = 0 ;
			break ;
		}
		break ;
	case 7 :	/* saved to the memory card */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			Sys->r_no_5 = 0 ;
			memory_card_move_init() ;
			if( strstr( net_file_name[file->sel_no], ".SYS" ) ) file->mode = 0 ;
			else file->mode = 1 ;
			file->timer = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			download_data_set( file->mode, NET_FILE_BUFF ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			break ;
		case 2 :
			if( !file->mode ){
				net_char_change = 1 ;
				if( !memory_card_move( CARD_SYS | CARD_SAVE ) ){
					net_disp_set = 1 ;
					GameTransSet( scene_disp_c ) ;
					return -1 ;
				}
			}
			else {
				net_move_skip = 1 ;
				net_disp_set = 1 ;
				net_char_change = 1 ;
				if( !replay_save_move() ) return -1 ;
			}
			file->routine_1 ++ ;
			nwReload_LobbyChar( 1 ) ;
			Set_DownLoadChar( file ) ;
			file->timer = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_IN ) ;
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			Hear_Come_Enable = 1 ;
			break ;
		}
		break ;
	}
	return -1 ;
}

/* the list put up, its slots without a file shut */
void Set_DownLoadChar( NET_FILE *file )
{
	static const Float pos_tbl[3] = { 0.0f, 35.0f, -80.0f } ;	/* each slot's y */
	PLAYER_WORK *w ;
	int i ;

	tk_bg_set() ;
	tk_eff_set( 1, 0x99, tk_eff_mv ) ;
	tk_eff_set( 1, 0xb7, tk_eff_dummy ) ;
	w = tk_eff_set( 1, 0x98, tk_eff_mv3 ) ;
	w->type = 0 ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w = tk_eff_set( 1, 26, tk_eff_mv3 ) ;
	w->type = 1 ;
	w->ef_w = ( PLAYER_WORK * )file ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( download_suu <= i ){
			w = tk_eff_set( 1, 28, tk_eff_dummy ) ;
			w->in_screen = 1 ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.x = 0.0f ;
			w->pos.y = pos_tbl[i] ;
			w->pos.z = 1.5f ;
			w->scale.x = 1.8f ;
			w->scale.y = 1.0f ;
		}
	}
	net_time_disp() ;
}

/* the file's sum checked: 1 when it is right */
Sint32 Calc_DownloadChecksum( Uint8 *p )
{
	Uint32 sum ;
	Uint32 i ;

	download_ptr = p ;
	sum = 0 ;
	for( i = 0 ; i < download_data_length ; i ++ ){
		sum += *download_ptr ;
		download_ptr ++ ;
	}
	if( download_checksum == sum ) return 1 ;
	return 0 ;
}

/* the files' lines */
static void tk_eff_mv( PLAYER_WORK *w )
{
	nwDispStr_Html( download_pos[0], download_pos[1], 858.0f, net_file_line[0] ) ;
	nwDispStr_Html( download_pos[2], download_pos[3], 858.0f, net_file_line[1] ) ;
	nwDispStr_Html( download_pos[4], download_pos[5], 858.0f, net_file_line[2] ) ;
}

/* the cursor on the files (type 0) and on going back (1) */
static void tk_eff_mv3( PLAYER_WORK *w )
{
	static const Float pos_tbl[5] = { 0.0f, -115.0f, -230.0f, -196.0f, 1.0f } ;	/* its y on each file, then on going back and its scale */
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	if( w->type && file->sel_no == download_suu ){
		w->in_screen = 1 ;
		w->pos.x = 140.0f ;
		w->pos.y = pos_tbl[3] ;
		w->scale.x = 1.0f ;
		w->scale.y = pos_tbl[4] ;
	}
	else if( !w->type && file->sel_no < download_suu ){
		w->in_screen = 1 ;
		w->pos.x = 0.0f ;
		w->pos.y = pos_tbl[file->sel_no] ;
	}
	else w->in_screen = 0 ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		netInit_Cursor( w ) ;
	case 1 :
	case 2 :
		if( file->mes_no ){
			w->routine_1 = 3 ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 3 :
		if( !file->mes_no ) w->routine_1 = 0 ;
		else tk_kettei_sub( w ) ;
		break ;
	}
}

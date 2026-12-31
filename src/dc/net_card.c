/* The network game's gauge of what is loaded, the memory card's entries listed, and the choice of
   an entry: its steps, its works and its keys. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern int sprintf( char *s, const char *fmt, ... ) ;

/* the works of the network game's screens */
extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern Sint32 tk_lever_ck( Uint8 *p, Uint8 max, Uint8 mode ) ;	/* a choice moved by the keys */
extern void net_time_disp( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern void tk_eff_mv3( PLAYER_WORK *w ) ;
extern void tk_eff_mv5( PLAYER_WORK *w ) ;
extern void tk_eff_mv4( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;

static Float progress_rate ;	/* the gauge's step */
static Float progress_bar_ptr ;	/* the gauge, 0 to 100; 200 and more closes it */
extern char net_handle_buf[18] ;
extern char net_entry_id[3][8] ;	/* the entries' names, from the memory card */
extern char tmp_user_handle[3][18] ;
extern Uint8 select_handle ;	/* the entry used */
extern char net_news_kind_mes[4][768] ;

void tk_bar_mv( PLAYER_WORK *w ) ;
void tk_eff_moji( PLAYER_WORK *w ) ;

Float bar_str_pos[8] = { 195.0f, 320.0f, 410.0f, 320.0f, 268.0f, 358.0f, 340.0f, 358.0f } ;
Float net_card_dummy[6] = { 0.8f, 110.0f, 110.0f, 110.0f, 110.0f, 19.25f } ;	/* not read */
Float net_card_names_pos[8] = { 155.0f, 155.0f, 144.0f, 177.0f, 224.0f, 257.0f, 304.0f, 336.0f } ;

/* the gauge put up, to be filled in steps */
void nwInit_ProgressBar( Uint8 steps )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 1, 41, tk_bar_mv ) ;
	w->ef_w = (PLAYER_WORK *)&progress_bar_ptr ;
	w->type = 0 ;
	w = tk_eff_set( 1, 40, tk_bar_mv ) ;
	w->ef_w = (PLAYER_WORK *)&progress_bar_ptr ;
	w->type = 1 ;
	w->draw_type |= OBJ_SCALE ;
	w->scale.x = 0.0f ;
	w->scale.y = w->scale.z = 1.0f ;
	w->pos.x = -120.0f ;
	progress_rate = 100.0f / steps ;
	progress_bar_ptr = 0.0f ;
}

/* a step more of the gauge */
void nwAdd_ProgressBar( void )
{
	if( progress_bar_ptr <= 200.0f ){
		progress_bar_ptr += progress_rate ;
		if( progress_bar_ptr >= 100.0f ) progress_bar_ptr = 100.0f ;
	}
}

/* the gauge full */
void nwSetMax_ProgressBar( void )
{
	progress_bar_ptr = 100.0f ;
}

/* the gauge closed */
void nwErase_ProgressBar( void )
{
	progress_bar_ptr = 255.0f ;
}

/* the gauge's works: its bar scaled, and the percent shown */
void tk_bar_mv( PLAYER_WORK *w )
{
	Float *p ;
	char zen[32] ;
	char str[32] ;

	p = (Float *)w->ef_w ;
	if( *p >= 200.0f ){
		tk_eff_release( w ) ;
		return ;
	}
	if( w->type == 0 ) return ;
	w->scale.x = *p * 1.0f / 100.0f ;
	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	sprintf( &str[0], "%3d", (Uint8)*p ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_print( bar_str_pos[4], bar_str_pos[5], 2.0f, &zen[0] ) ;
	font_print( bar_str_pos[6], bar_str_pos[7], 2.0f, "“" ) ;
}

/* the entries' screen */
void nwSetEff_CapcomInfomation( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	w = tk_eff_set( 1, 8, tk_eff_moji ) ;
	w->type = 2 ;
	w = tk_eff_set( 1, 24, tk_eff_dummy ) ;
	w->pos.y = 15.0f ;
	net_time_disp() ;
}

/* the entries' names written: all three, the one used, or the news */
void tk_eff_moji( PLAYER_WORK *w )
{
	char zen[32] ;
	char str[32] ;

	switch( w->type ){
	case 0 :
		font_col_set( 17 ) ;
		font_str_zen( net_entry_id[0], zen ) ;
		font_print( net_card_names_pos[0], net_card_names_pos[2], 858.0f, zen ) ;
		font_col_set( FONT_GREY ) ;
		font_print( net_card_names_pos[1], net_card_names_pos[3], 858.0f, tmp_user_handle[0] ) ;
		if( net_entry_id[1][0] ){
			font_col_set( 17 ) ;
			font_str_zen( net_entry_id[1], zen ) ;
			font_print( net_card_names_pos[0], net_card_names_pos[4], 858.0f, zen ) ;
			font_col_set( FONT_GREY ) ;
			font_print( net_card_names_pos[1], net_card_names_pos[5], 858.0f, tmp_user_handle[1] ) ;
		}
		else {
			font_col_set( FONT_GREY ) ;
			font_print( net_card_names_pos[0], net_card_names_pos[4], 858.0f, "–¢“o˜^" ) ;
			font_print( net_card_names_pos[1], net_card_names_pos[5], 858.0f, "–¢“o˜^" ) ;
		}
		if( net_entry_id[2][0] ){
			font_col_set( 17 ) ;
			font_str_zen( net_entry_id[2], zen ) ;
			font_print( net_card_names_pos[0], net_card_names_pos[6], 858.0f, zen ) ;
			font_col_set( FONT_GREY ) ;
			font_print( net_card_names_pos[1], net_card_names_pos[7], 858.0f, tmp_user_handle[2] ) ;
		}
		else {
			font_col_set( FONT_GREY ) ;
			font_print( net_card_names_pos[0], net_card_names_pos[6], 858.0f, "–¢“o˜^" ) ;
			font_print( net_card_names_pos[1], net_card_names_pos[7], 858.0f, "–¢“o˜^" ) ;
		}
		break ;
	case 1 :
		if( net_entry_id[select_handle][0] ){
			font_col_set( 17 ) ;
			font_str_zen( net_entry_id[select_handle], zen ) ;
			font_print( 90.0f, 134.0f, 858.0f, zen ) ;
		}
		else {
			font_col_set( FONT_GREY ) ;
			font_print( 90.0f, 134.0f, 858.0f, "–¢“o˜^" ) ;
		}
		font_col_set( FONT_GREY ) ;
		font_print( 90.0f, 273.0f, 858.0f, net_handle_buf ) ;
		break ;
	case 2 :
		nwDispStr_Html( 104.0f, 84.0f, 2.0f, net_news_kind_mes[0] ) ;
		break ;
	}
}

/* an entry chosen from the memory card's: the entry, or -1 while it is chosen */
Sint32 nwSetMenu_SelectHandleName( NET_FILE *file )
{
	PLAYER_WORK *w ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		tk_bg_set() ;
		w = tk_eff_set( 1, 0x90, tk_eff_moji ) ;
		w->type = 0 ;
		if( 0 ) w->type = 0 ;	/* left out of the build */
		w = tk_eff_set( 1, 0x8f, tk_eff_mv3 ) ;
		w->ef_w = (PLAYER_WORK *)file ;
		w = tk_eff_set( 1, 62, tk_eff_mv4 ) ;
		w->ef_w = (PLAYER_WORK *)file ;
		w = tk_eff_set( 1, 0xab, tk_eff_mv4 ) ;
		w->ef_w = (PLAYER_WORK *)file ;
		w = tk_eff_set( 1, 26, tk_eff_mv5 ) ;
		w->ef_w = (PLAYER_WORK *)file ;
		net_time_disp() ;
		break ;
	case 1 :
		tk_lever_ck( &file->sel_no, 2, SEL_UD_STOP ) ;
		if( tk_sw_on_ck( 0x1010 ) ){
			file->routine_0 ++ ;
			file->mes_no = 1 ;
			file->timer = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		if( tmp_user_handle[file->sel_no][0] == '\0' ){
			file->routine_0 = 5 ;
			file->ans_no = 1 ;
			file->mes_no = 0 ;
			file->timer = 0 ;
		}
		else {
			file->routine_0 ++ ;
			file->mes_no = 2 ;
		}
		break ;
	case 3 :
		if( file->mes_no == 3 ){
			file->routine_0 ++ ;
			file->ans_no = 0 ;
		}
		break ;
	case 4 :
		tk_lever_ck( &file->ans_no, 1, SEL_LR ) ;
		if( tk_sw_on_ck( 0x1010 ) ){
			file->routine_0 ++ ;
			file->mes_no = 4 ;
			file->timer = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		else if( tk_sw_on_ck( KEY_MK ) ){
			file->routine_0 = 1 ;
			file->mes_no = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		}
		break ;
	case 5 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		return file->ans_no ;
	}
	return -1 ;
}

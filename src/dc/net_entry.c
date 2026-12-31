/* The tournament's lobby: its pages put up, the counts of the players in the lobby and in the
   tournament, the entry members, the draw with each player's place and round, and the time left to
   enter. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_eff_change( PLAYER_WORK *w, Sint16 no ) ;	/* the model drawn */
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void net_time_disp( void ) ;
extern void nwSetEff_ChatExplain( Uint8 flag ) ;
extern Uint8 GetMaxLevel( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern void font_zoom_set( Float x, Float y ) ;	/* the letters' scale, times the font's own */
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;

extern Uint8 COM_R_No_1 ;
extern Uint8 COM_R_No_2 ;
extern Uint8 kbd_act_flag ;
extern Sint8 net_cursor ;	/* the choice under the cursor */
extern Uint8 Shot_ptr ;
extern Uint8 Tournament_status ;	/* the entry's state */
extern Uint8 Tr_matching_chat ;
extern Uint8 Tour_exit_flag ;
extern Uint8 Tour_start_flag ;
extern Uint16 rest_entry_time ;
extern char net_lobby_mes[128] ;
extern char net_tour_text[128] ;
extern char net_entry_text[128] ;
extern Uint8 ENTRY_SUU ;
extern Uint8 ENTRY_MAX ;	/* the entries */
extern Uint8 DispBlockNumber ;
extern Uint8 DispBlockLevel ;
extern Uint8 CurrentBlockType ;
extern NET_ENTRY net_my_entry ;	/* our own entry */
extern NET_ENTRY net_entry_list[10] ;
extern NET_ENTRY *DispEntryPtr ;	/* the draw's page shown */
extern Uint16 net_room_people[10] ;
extern Sint8 TASK_ACT_FLAG ;

Float unk_8C1C1494[4] = { 0.0f, 1.0f, 1.0f, -120.0f } ;

char *net_entry_mes[4] = { "エントリーメンバー", "開催準備中", "しばらく", "お待ちください" } ;

static void tk_eff_mv( PLAYER_WORK *w ) ;
static void tk_cursor_mv( PLAYER_WORK *w ) ;
static void tk_string_mv( PLAYER_WORK *w ) ;
void tk_mask_mv_00( PLAYER_WORK *w ) ;
void set_rest_time( void ) ;

/* the tournament's lobby put up */
void tk_tournament_entrance( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 1, 31, tk_eff_dummy ) ;
	tk_eff_set( 1, 0xa5, tk_eff_dummy ) ;
	if( ( w = tk_eff_set( 1, 0, tk_eff_mv ) ) != NULL ) w->type = 3 ;
	if( ( w = tk_eff_set( 1, 0, tk_string_mv ) ) != NULL ) w->type = 1 ;
	if( ( w = tk_eff_set( 1, 27, tk_cursor_mv ) ) != NULL ) w->type = 0 ;
	net_time_disp() ;
	set_rest_time() ;
}

/* the page of the tournament's entry put up */
void tk_tournament_lobby( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	if( ( w = tk_eff_set( 1, 32, tk_eff_mv ) ) != NULL ){
		w->in_screen = 1 ;
		w->type = 1 ;
	}
	if( ( w = tk_eff_set( 1, 0xa6, tk_eff_mv ) ) != NULL ){
		w->in_screen = 1 ;
		w->type = 1 ;
	}
	if( ( w = tk_eff_set( 1, 33, tk_eff_mv ) ) != NULL ){
		w->in_screen = 0 ;
		w->type = 2 ;
	}
	if( ( w = tk_eff_set( 1, 0xa7, tk_eff_mv ) ) != NULL ){
		w->in_screen = 0 ;
		w->type = 2 ;
	}
	nwSetEff_ChatExplain( 1 ) ;
	if( ( w = tk_eff_set( 1, 0, tk_eff_mv ) ) != NULL ) w->type = 3 ;
	if( ( w = tk_eff_set( 1, 0, tk_string_mv ) ) != NULL ) w->type = 2 ;
	if( ( w = tk_eff_set( 1, 34, tk_eff_mv ) ) != NULL ) w->type = 4 ;
	if( ( w = tk_eff_set( 1, 27, tk_cursor_mv ) ) != NULL ) w->type = 1 ;
	net_time_disp() ;
	set_rest_time() ;
}

/* the page of the tournament's draw put up */
void tk_tournament_gallery( void )
{
	PLAYER_WORK *w ;
	int i ;

	tk_bg_set() ;
	if( ( w = tk_eff_set( 1, 32, tk_eff_mv ) ) != NULL ){
		w->in_screen = 1 ;
		w->type = 1 ;
	}
	if( ( w = tk_eff_set( 1, 0xa6, tk_eff_mv ) ) != NULL ){
		w->in_screen = 1 ;
		w->type = 1 ;
	}
	if( ( w = tk_eff_set( 1, 0, tk_string_mv ) ) != NULL ) w->type = 2 ;
	if( ( w = tk_eff_set( 1, 34, tk_eff_mv ) ) != NULL ) w->type = 4 ;
	if( ( w = tk_eff_set( 1, 27, tk_cursor_mv ) ) != NULL ) w->type = 1 ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = tk_eff_set( 1, 57, tk_mask_mv_00 ) ) != NULL ) w->type = i ;
	}
	net_time_disp() ;
}

void tk_eff_mv_00( PLAYER_WORK *w ) ;
void tk_eff_mv_01( PLAYER_WORK *w ) ;
void tk_eff_mv_02( PLAYER_WORK *w ) ;
void tk_eff_mv_03( PLAYER_WORK *w ) ;
void tk_eff_mv_04( PLAYER_WORK *w ) ;

/* the lobby's pictures and words, run by kind */
static void tk_eff_mv( PLAYER_WORK *w )
{
	static void ( *func_tbl[5] )( PLAYER_WORK *w ) = {
		tk_eff_mv_00, tk_eff_mv_01, tk_eff_mv_02, tk_eff_mv_03, tk_eff_mv_04,
	} ;

	/* a piece's bytes: type which of the routine's pieces (func_tbl); in the draw's, type0 its part */
	func_tbl[w->type]( w ) ;
}

void tk_eff_mv_00( PLAYER_WORK *w )
{
}

/* a picture shown while the entry is open */
void tk_eff_mv_01( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->in_screen = w->routine_0 = 1 ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( !Tr_matching_chat ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
}

/* a picture shown once the entry is closed */
void tk_eff_mv_02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->in_screen = w->routine_0 = 1 ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( !Tr_matching_chat ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
}

/* the counts of the entry, the entry members, or the word to wait */
void tk_eff_mv_03( PLAYER_WORK *w )
{
	char str[48] ;
	Uint8 col ;
	Float y ;
	int i ;

	w->in_screen = 0 ;
	if( Tour_start_flag ){
		tk_eff_release( w ) ;
		return ;
	}
	font_scale_set( 0.95f ) ;
	if( Tournament_status != 0 ){
		if( Tr_matching_chat == 0 ) y = 287.5f ;
		else y = 38.0f ;
		if( ENTRY_SUU > ENTRY_MAX / 2 ) col = 17 ;
		else col = 16 ;
		font_col_set( 17 ) ;
		sprintf( str, "   ／%3d", ENTRY_MAX ) ;
		font_print( 500.0f, y, 858.0f, str ) ;
		font_col_set( col ) ;
		sprintf( str, "%3d", ENTRY_SUU ) ;
		font_print( 500.0f, y, 858.0f, str ) ;
		if( Tr_matching_chat ) return ;
		font_zoom_set( 1.0f, 1.0f ) ;
		font_col_set( FONT_GREY ) ;
		for( i = 0 ; i < 8 ; i ++ ){
			if( !net_entry_list[i].place ) continue ;
			sprintf( str, "%3d:%s", net_entry_list[i].place, &net_entry_list[i].handle[0] ) ;
			font_print( 370.0f, 84.0f + ( Float )i * 25.5f, 858.0f, str ) ;
		}
	}
	else {
		font_col_set( FONT_GREY ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
		font_print( 428.0f, 135.0f, 858.0f, net_entry_mes[1] ) ;
		font_print( 440.0f, 165.0f, 858.0f, net_entry_mes[2] ) ;
		font_print( 405.0f, 195.0f, 858.0f, net_entry_mes[3] ) ;
	}
}

/* a picture shown once the draw is made */
void tk_eff_mv_04( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->in_screen = w->routine_0 = 1 ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( !Tour_exit_flag ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
}

void tk_cursor_mv_00( PLAYER_WORK *w ) ;
void tk_cursor_mv_01( PLAYER_WORK *w ) ;

/* the cursor, run by its page */
static void tk_cursor_mv( PLAYER_WORK *w )
{
	static void ( *func_tbl[2] )( PLAYER_WORK *w ) = { tk_cursor_mv_00, tk_cursor_mv_01 } ;

	func_tbl[w->type]( w ) ;
}

/* the cursor on the lobby's choices */
void tk_cursor_mv_00( PLAYER_WORK *w )
{
	static const Float pos_tbl[9] = {	/* x, y and width on each choice */
		103.0f, -175.0f, 1.0f, 235.0f, -175.0f, 1.0f, 168.0f, -100.0f, 2.0f,
	} ;

	switch( w->routine_0 ){
	case 0 :
		w->in_screen = w->routine_0 = 1 ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		netInit_Cursor( w ) ;
	case 1 :
		if( COM_R_No_1 == 17 && COM_R_No_2 <= 3 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		tk_bright_sub( w ) ;
		w->pos.x = pos_tbl[net_cursor * 3] ;
		w->pos.y = pos_tbl[net_cursor * 3 + 1] ;
		w->scale.x = pos_tbl[net_cursor * 3 + 2] ;
		if( Shot_ptr ){
			w->routine_0 = 2 ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 2 :
	case 3 :
		tk_kettei_sub( w ) ;
		if( Shot_ptr == 0 ){
			w->routine_0 = 1 ;
			netInit_Cursor( w ) ;
		}
		break ;
	}
}

/* the cursor on the entry's choices */
void tk_cursor_mv_01( PLAYER_WORK *w )
{
	static const Float pos_tbl[12] = {	/* x, y and width on each choice */
		80.0f, -175.0f, 0.6f, 167.0f, -175.0f, 0.6f, 255.0f, -175.0f, 0.6f, 168.0f, -99.0f, 2.0f,
	} ;

	switch( w->routine_0 ){
	case 0 :
		w->in_screen = w->routine_0 = 1 ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		netInit_Cursor( w ) ;
	case 1 :
		if( COM_R_No_1 == 18 && COM_R_No_2 <= 3 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		tk_bright_sub( w ) ;
		w->pos.x = pos_tbl[net_cursor * 3] ;
		w->pos.y = pos_tbl[net_cursor * 3 + 1] ;
		w->scale.x = pos_tbl[net_cursor * 3 + 2] ;
		if( Shot_ptr ){
			w->routine_0 = 2 ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 2 :
	case 3 :
		tk_kettei_sub( w ) ;
		if( Shot_ptr == 0 ){
			w->routine_0 = 1 ;
			netInit_Cursor( w ) ;
		}
		break ;
	}
}

void tk_string_mv_00( PLAYER_WORK *w ) ;
void tk_string_mv_01( PLAYER_WORK *w ) ;
void tk_string_mv_02( PLAYER_WORK *w ) ;

/* the page's words, run by its page */
static void tk_string_mv( PLAYER_WORK *w )
{
	static void ( *func_tbl[3] )( PLAYER_WORK *w ) = { tk_string_mv_00, tk_string_mv_01, tk_string_mv_02 } ;

	func_tbl[w->type]( w ) ;
}

/* the lobby's words: its message and the players in the lobby and in the tournament */
void tk_string_mv_00( PLAYER_WORK *w )
{
	char str[100] ;

	w->in_screen = 0 ;
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( FONT_WHITE ) ;
	nwDispStr_Html( 44.0f, 254.0f, 858.0f, net_lobby_mes ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( FONT_WHITE ) ;
	sprintf( str, "%s%4d%s", "通　常　対　戦（接　続　人　数）　　　　", net_room_people[0], "人" ) ;
	font_print( 44.0f, 327.0f, 858.0f, str ) ;
	sprintf( str, "%s%3d%s%3d%s", "トーナメント　（エントリー状況）　", ENTRY_SUU, "人／", ENTRY_MAX, "人" ) ;
	font_print( 44.0f, 355.0f, 858.0f, str ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the entry's words */
void tk_string_mv_01( PLAYER_WORK *w )
{
	char str[256] ;

	w->in_screen = 0 ;
	nwDispStr_Html( 22.0f, 37.0f, 858.0f, net_tour_text ) ;
	nwDispStr_Html( 48.0f, 103.0f, 858.0f, net_entry_text ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the draw's words and the names on its page */
void tk_string_mv_02( PLAYER_WORK *w )
{
	char str[48] ;
	char buf[256] ;
	Uint8 i ;

	w->in_screen = 0 ;
	nwDispStr_Html( 22.0f, 37.0f, 858.0f, net_tour_text ) ;
	if( !Tour_start_flag ) return ;
	if( Tr_matching_chat ) return ;
	for( i = 0 ; i < 8 ; i ++ ){
		if( DispEntryPtr[i].out ) font_col_set( 16 ) ;
		else font_col_set( FONT_GREY ) ;
		sprintf( str, "%s", &DispEntryPtr[i].handle[0] ) ;
		font_print( 414.0f, 84.0f + ( Float )i * 25.5f, 858.0f, str ) ;
	}
}

/* the draw's words put up */
void Set_disp_tour_info( void )
{
	PLAYER_WORK *w ;

	if( ( w = tk_eff_set( 1, 0, tk_string_mv ) ) != NULL ) w->type = 0 ;
}

/* a mark on the draw's page */
void tk_mask_mv_00( PLAYER_WORK *w )
{
	static const Float pos_tbl[6] = { 80.0f, -175.0f, 167.0f, -175.0f, 255.0f, -175.0f } ;	/* x and y of each */

	switch( w->routine_0 ){
	case 0 :
		w->in_screen = w->routine_0 = 1 ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 0.32f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = pos_tbl[w->type * 2] ;
		w->pos.y = pos_tbl[w->type * 2 + 1] ;
	case 1 :
	case 2 :
	case 3 :
		break ;
	}
}

static Uint8 tournament_char_tbl[4][2] = { { 90, 89 }, { 99, 98 }, { 104, 103 }, { 0, 0 } } ;	/* the models of each part of the draw */
Float net_draw_scroll_0[4] = { 0.0f, 0.2f, 0.35f, 0.5f } ;
Float net_draw_scroll_1[3] = { 0.0f, 0.25f, 0.5f } ;
Float net_draw_scroll_2[2] = { 0.0f, 0.5f } ;
static Float *win_tex_u_tbl[3] = { net_draw_scroll_0, net_draw_scroll_1, net_draw_scroll_2 } ;	/* the scroll of each round won */
Float net_draw_line_y_0[8] = { 120.0f, 80.0f, 40.0f, 0.0f, -40.0f, -80.0f, -120.0f, -160.0f } ;
Float net_draw_line_y_1[4] = { 100.0f, 20.0f, -60.0f, -140.0f } ;
Float net_draw_line_y_2[2] = { 60.0f, -100.0f } ;
static Float *tk_tor_num_tbl[3] = { net_draw_line_y_0, net_draw_line_y_1, net_draw_line_y_2 } ;	/* the lines' y on each part of the draw */
static Float tk_tor_ent_tbl[8] = { 147.0f, 121.0f, 95.5f, 70.0f, 44.0f, 18.0f, -8.0f, -35.0f } ;
static Uint8 change_current_tbl[9] = { 0, 0, 2, 0, 1, 0, 0, 0, 0 } ;	/* the part of the draw for the players entered */
static Float my_name_cursor_tbl[8] = { 147.0f, 120.0f, 95.0f, 69.0f, 44.0f, 18.0f, -8.0f, -33.0f } ;
Float unk_8C1C15A4 = 0.0f ;
Float tr_pos[2] = { 10.0f, 0.0f } ;

/* the texture's scroll set from a fraction */
void tournament_uv( PLAYER_WORK *w, Float v, Uint8 no )
{
	if( ( w->scroll_u = ( v < 0.0f ) ? -v : v ) >= 1.0f ) w->scroll_u -= 1.0f ;
	w->scroll_v = 0.0f ;
}

/* a player's round on the draw, shown on the draw's block */
void tk_tournament_mv( PLAYER_WORK *w )
{
	Float *tbl ;
	int n ;

	if( Tr_matching_chat || change_current_tbl[CurrentBlockType] != w->type0 ){
		w->in_screen = 0 ;
		return ;
	}
	w->in_screen = 1 ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 = 1 ;
		w->draw_type |= OBJ_UV_SCROLL ;
		w->timer0 = -1 ;
	case 1 :
		if( w->timer0 == DispEntryPtr[w->type].win ) break ;
		w->timer0 = DispEntryPtr[w->type].win ;
		tbl = win_tex_u_tbl[w->type0] ;
		n = DispEntryPtr[w->type].win ;
		if( n > 3 ) n = 3 ;
		tournament_uv( w, tbl[n], w->type + tournament_char_tbl[w->type0][0] ) ;
		break ;
	}
}

/* a player's name on the draw, by the block */
void tk_block_mv( PLAYER_WORK *w )
{
	Float *tbl ;

	if( Tr_matching_chat != 0 ){
		w->in_screen = 0 ;
		return ;
	}
	switch( w->type0 ){
	case 0 :
		tbl = tk_tor_num_tbl[change_current_tbl[CurrentBlockType]] ;
		if( CurrentBlockType > w->type && DispEntryPtr[w->type].block ){
			if( DispEntryPtr[w->type].block <= 16 ){
				w->pos.y = tbl[w->type] ;
				w->in_screen = 1 ;
				tk_eff_change( w, DispEntryPtr[w->type].block + 116 ) ;
				return ;
			}
		}
		w->in_screen = 0 ;
		break ;
	case 1 :
		if( CurrentBlockType > w->type && DispEntryPtr[w->type].block ){
			if( DispEntryPtr[w->type].block <= 16 ){
				w->in_screen = 1 ;
				tk_eff_change( w, DispEntryPtr[w->type].block + 116 ) ;
				return ;
			}
		}
		w->in_screen = 0 ;
		break ;
	}
}

/* a player's place in the block on the draw */
void tk_number_mv( PLAYER_WORK *w )
{
	Float *tbl ;

	if( Tr_matching_chat ){
		w->in_screen = 0 ;
		return ;
	}
	switch( w->type0 ){
	case 0 :
		tbl = tk_tor_num_tbl[change_current_tbl[CurrentBlockType]] ;
		if( CurrentBlockType > w->type && DispEntryPtr[w->type].place ){
			if( DispEntryPtr[w->type].place <= 8 ){
				w->in_screen = 1 ;
				w->pos.y = tbl[w->type] ;
				tk_eff_change( w, DispEntryPtr[w->type].place + 107 ) ;
				return ;
			}
		}
		w->in_screen = 0 ;
		break ;
	case 1 :
		if( CurrentBlockType > w->type && DispEntryPtr[w->type].place ){
			if( DispEntryPtr[w->type].place <= 8 ){
				w->in_screen = 1 ;
				tk_eff_change( w, DispEntryPtr[w->type].place + 107 ) ;
				return ;
			}
		}
		w->in_screen = 0 ;
		break ;
	}
}

/* a part of the draw shown on the block's page */
void tk_dummy_mv( PLAYER_WORK *w )
{
	if( Tr_matching_chat || change_current_tbl[CurrentBlockType] != w->type0 ) w->in_screen = 0 ;
	else w->in_screen = 1 ;
}

/* the mark of the player's own block or the final */
void tk_medal_mv( PLAYER_WORK *w )
{
	int no ;

	if( Tr_matching_chat ) w->in_screen = 0 ;
	else {
		w->in_screen = 1 ;
		if( DispBlockLevel != GetMaxLevel() ) no = 0x85 ;
		else if( DispBlockLevel == 3 ) no = 0x8d ;
		else no = 0x86 ;
		if( w->in_screen ) tk_eff_change( w, no ) ;
	}
}

/* the mark of the player's own round */
void tk_tor_plate_mv( PLAYER_WORK *w )
{
	if( Tr_matching_chat ) w->in_screen = 0 ;
	else {
		w->in_screen = 1 ;
		if( DispBlockLevel == GetMaxLevel() && DispBlockLevel != 1 ) tk_eff_change( w, 0x8c ) ;
		else tk_eff_change( w, 116 ) ;
	}
}

/* the mark of the player's block on the final's page */
void tk_tor_honsen_mv( PLAYER_WORK *w )
{
	int no ;

	if( Tr_matching_chat ){
		w->in_screen = 0 ;
		return ;
	}
	w->in_screen = 1 ;
	if( GetMaxLevel() == 3 ){
		if( DispBlockLevel == 1 ) no = 0x88 ;
		else if( DispBlockLevel == 2 ) no = 0x89 ;
		else w->in_screen = 0 ;
	}
	else if( DispBlockLevel == 1 ) no = 0x89 ;
	else w->in_screen = 0 ;
	if( w->in_screen ) tk_eff_change( w, no ) ;
}

/* the player's block, or the final's side */
void tk_tor_number_mv( PLAYER_WORK *w )
{
	int no ;

	if( Tr_matching_chat ){
		w->in_screen = 0 ;
		return ;
	}
	w->in_screen = 1 ;
	if( GetMaxLevel() == 3 ){
		switch( DispBlockLevel ){
		case 1 :
			if( DispBlockNumber > 16 ) w->in_screen = 0 ;
			else no = DispBlockNumber + 116 ;
			break ;
		case 2 :
			if( DispBlockNumber == 1 ) no = 0x8a ;
			else no = 0x8b ;
			break ;
		default :
			w->in_screen = 0 ;
			break ;
		}
	}
	else if( DispBlockLevel == 1 ){
		if( DispBlockNumber <= 16 ) no = DispBlockNumber + 116 ;
		else w->in_screen = 0 ;
	}
	else w->in_screen = 0 ;
	if( w->in_screen ) tk_eff_change( w, no ) ;
}

/* the mark on the player's own line of the draw */
void tk_tor_waku_mv( PLAYER_WORK *w )
{
	int i ;

	w->pos.x = tr_pos[0] ;
	w->pos.y = tr_pos[1] ;
	if( Tr_matching_chat || !net_my_entry.block || !net_my_entry.place ){
		w->in_screen = 0 ;
		return ;
	}
	for( i = 0 ; i < CurrentBlockType ; i ++ ){
		if( DispEntryPtr[i].block == net_my_entry.block && DispEntryPtr[i].place == net_my_entry.place ){
			w->in_screen = 1 ;
			w->pos.y = my_name_cursor_tbl[i] ;
			return ;
		}
	}
	w->in_screen = 0 ;
}

/* the mark on a line of the draw whose player is out */
void tk_lose_mv( PLAYER_WORK *w )
{
	Float *tbl ;

	if( !Tr_matching_chat ){
		if( CurrentBlockType > w->type && DispEntryPtr[w->type].out ){
			w->in_screen = 1 ;
			tbl = tk_tor_num_tbl[change_current_tbl[CurrentBlockType]] ;
			w->pos.y = tbl[w->type] ;
		}
		else w->in_screen = 0 ;
	}
	else w->in_screen = 0 ;
}

/* the draw's page put up: each line of the blocks, of the semi-finals and of the final */
void set_tournament( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 8 ; i ++ ){
		if( ( w = tk_eff_set( 1, tournament_char_tbl[0][0] + i, tk_tournament_mv ) ) != NULL ){
			w->type = i ;
			w->type0 = 0 ;
			w->in_screen = 0 ;
		}
		if( ( w = tk_eff_set( 1, 117, tk_block_mv ) ) != NULL ){
			w->type = i ;
			w->in_screen = 0 ;
			w->type0 = 0 ;
			w->pos.x = -272.0f ;
		}
		if( ( w = tk_eff_set( 1, 108, tk_number_mv ) ) != NULL ){
			w->type = i ;
			w->in_screen = 0 ;
			w->type0 = 0 ;
			w->pos.x = -242.0f ;
		}
		if( ( w = tk_eff_set( 1, 117, tk_block_mv ) ) != NULL ){
			w->type = i ;
			w->in_screen = 0 ;
			w->type0 = 1 ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.y = tk_tor_ent_tbl[w->type] ;
			w->pos.x = 60.0f ;
			w->scale.x = w->scale.y = 0.55f ;
			w->scale.z = 1.0f ;
		}
		if( ( w = tk_eff_set( 1, 108, tk_number_mv ) ) != NULL ){
			w->type = i ;
			w->in_screen = 0 ;
			w->type0 = 1 ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.y = tk_tor_ent_tbl[w->type] ;
			w->pos.x = 80.0f ;
			w->scale.x = w->scale.y = 0.55f ;
			w->scale.z = 1.0f ;
		}
		if( ( w = tk_eff_set( 1, 66, tk_lose_mv ) ) != NULL ){
			w->type = i ;
			w->pos.x = -255.0f ;
			w->in_screen = 0 ;
		}
	}
	w = tk_eff_set( 1, tournament_char_tbl[0][1], tk_dummy_mv ) ;
	w->type0 = 0 ;
	w->in_screen = 0 ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = tk_eff_set( 1, tournament_char_tbl[1][0] + i, tk_tournament_mv ) ) != NULL ){
			w->type = i ;
			w->type0 = 1 ;
			w->in_screen = 0 ;
		}
	}
	w = tk_eff_set( 1, tournament_char_tbl[1][1], tk_dummy_mv ) ;
	w->type0 = 1 ;
	w->in_screen = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = tk_eff_set( 1, tournament_char_tbl[2][0] + i, tk_tournament_mv ) ) != NULL ){
			w->type = i ;
			w->type0 = 2 ;
			w->in_screen = 0 ;
		}
	}
	w = tk_eff_set( 1, tournament_char_tbl[2][1], tk_dummy_mv ) ;
	w->in_screen = 0 ;
	w->type0 = 2 ;
	if( ( w = tk_eff_set( 1, 0x85, tk_medal_mv ) ) != NULL ){
		w->in_screen = 0 ;
	}
	if( ( w = tk_eff_set( 1, 116, tk_tor_plate_mv ) ) != NULL ){
		w->in_screen = 0 ;
		w->pos.x = -80.0f ;
		w->pos.y = 120.0f ;
	}
	if( ( w = tk_eff_set( 1, 0x89, tk_tor_honsen_mv ) ) != NULL ){
		w->in_screen = 0 ;
		w->pos.x = -80.0f ;
		w->pos.y = 120.0f ;
	}
	if( ( w = tk_eff_set( 1, 0x8a, tk_tor_number_mv ) ) != NULL ){
		w->in_screen = 0 ;
		w->pos.x = -80.0f ;
		w->pos.y = 120.0f ;
	}
	if( ( w = tk_eff_set( 1, 58, tk_tor_waku_mv ) ) != NULL ){
		w->in_screen = 0 ;
		w->pos.x = 0.0f ;
		w->pos.z = 0.5f ;
	}
}

/* the time left to enter the tournament */
void rest_time_move( PLAYER_WORK *w )
{
	char str[32] ;
	int min, sec ;
	int len, n ;

	if( TASK_ACT_FLAG != 0 || rest_entry_time == 0 || kbd_act_flag != 0 ){
		w->in_screen = 0 ;
		return ;
	}
	w->in_screen = 1 ;
	min = rest_entry_time / 60 ;
	len = rest_entry_time - min * 60 ;
	sec = len / 10 ;
	sec *= 10 ;
	if( min > 9999 ) min = 9999 ;
	if( min == 0 ) sprintf( &str[0], "まもなくエントリー受付終了" ) ;
	else sprintf( &str[0], "受付終了まで 約 %4d分%02d秒", min, sec ) ;
	for( n = 1 ; n < 4 ; n ++ ){
		min /= 10 ;
		if( min < 1 ) break ;
	}
	len = strlen( str ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( 350.0f - ( Float )len * 12.0f / 2.0f, 435.0f, 754.0f, str ) ;
}

/* the time left put up */
void set_rest_time( void )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 1, 43, rest_time_move ) ;
	w->draw_type |= OBJ_SCALE ;
	w->pos.x = 28.0f ;
	w->pos.y = -207.0f ;
	w->scale.x = 2.15f ;
	w->scale.y = w->scale.z = 1.0f ;
}

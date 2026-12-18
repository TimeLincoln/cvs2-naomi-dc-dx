/* The network fight's quick messages: start and a button sends one of six, shown over the side
   that sent it. The arcade keeps the routines, empty. */
#include "work.h"
#include "key.h"
#ifdef TARGET_DC
#include "font.h"
#include "scr.h"

extern void win_box_disp( NLVERTEX01 *vt ) ;
extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */

static void serifu_move_sub( Sint8 side ) ;
static void serifu_window( Sint8 side ) ;
static void serifu_window_sub( Float x, Float y, Float z, Float w, Float h, Uint32 col ) ;

/****************************************************************/
/*			The quick messages: none showing					*/
/****************************************************************/
void net_msg_init( void )
{
	player_work[0].quick_msg_no = 0 ;
	player_work[1].quick_msg_no = 0 ;
	player_work[0].quick_msg_timer = 180 ;
	player_work[1].quick_msg_timer = 180 ;
	nfInit( 1 ) ;
}

/****************************************************************/
/*			In a network fight, each side's quick message		*/
/*			asked for											*/
/****************************************************************/
void SerifuMove( void )
{
	if( Sys->game_status != PLAY_GAME ) return ;
	if( CS_Pause_Work.pause_flag ) return ;
	if( screen_fade_ck() ) return ;
	if( Sys->quick_msg_flag && Sys->cs_mode_flag == HOME_NETWORK ){
		serifu_move_sub( 0 ) ;
		serifu_move_sub( 1 ) ;
	}
}

/****************************************************************/
/*			In a network fight, each side's quick message		*/
/*			shown in its window									*/
/****************************************************************/
void net_msg_disp( void )
{
	PLAYER_WORK *pl ;
	char *msg ;
	char str[17] ;
	int i, j ;

	if( Sys->game_status != PLAY_GAME ) return ;
	if( CS_Pause_Work.pause_flag ) return ;
	if( screen_fade_ck() ) return ;
	if( Sys->cs_mode_flag != HOME_NETWORK ) return ;
	if( !Sys->quick_msg_flag ) return ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		if( !pl->quick_msg_no ) continue ;
		if( pl->pl_enemy_flag ) continue ;
		if( USER_PL_ID == i ) msg = quick_msg[pl->quick_msg_no - 1] ;
		else msg = CS_net_vsconf->msg[pl->quick_msg_no - 1] ;
		for( j = 0 ; j < 16 ; j ++ ) str[j] = msg[j] ;
		str[16] = 0 ;
		font_col_set( FONT_WHITE ) ;
		font_print( i * 280 + 100, 90.0f, 3.9f, str ) ;
		serifu_window( i ) ;
	}
}

/****************************************************************/
/*			A side's quick message: start and a button picks	*/
/*			one, left on 180 frames								*/
/****************************************************************/
static void serifu_move_sub( Sint8 side )
{
	PLAYER_WORK *pl ;
	Uint16 sw ;
	Sint8 no ;

	pl = &player_work[side] ;
	no = 0 ;
	if( ( sw = pl->sys_sw_buff->on & KEY_BUTTON ) && ( pl->sys_sw_buff->new & KEY_START ) ){
		if( sw & KEY_LP ) no = 1 ;
		if( sw & KEY_MP ) no = 2 ;
		if( sw & KEY_HP ) no = 5 ;
		if( sw & KEY_LK ) no = 3 ;
		if( sw & KEY_MK ) no = 4 ;
		if( sw & KEY_HK ) no = 6 ;
		pl->quick_msg_no = no ;
		pl->quick_msg_timer = 180 ;
	}
	else if( pl->quick_msg_timer ) pl->quick_msg_timer -- ;
	else pl->quick_msg_no = 0 ;
}

/****************************************************************/
/*			A quick message's window: black, in a white frame	*/
/****************************************************************/
static void serifu_window( Sint8 side )
{
	serifu_window_sub( side * 280 + 96, 84.0f, 4.0f, 168.0f, 32.0f, 0xff000000 ) ;
	serifu_window_sub( side * 280 + 94, 82.0f, 4.1f, 172.0f, 36.0f, 0xffffffff ) ;
}

/****************************************************************/
/*			A box of one colour								*/
/****************************************************************/
static void serifu_window_sub( Float x, Float y, Float z, Float w, Float h, Uint32 col )
{
	NLVERTEX01 vt[2] ;

	vt[0].x = x ;
	vt[0].y = y ;
	vt[1].x = x + w ;
	vt[1].y = y + h ;
	vt[0].z = vt[1].z = z ;
	vt[0].col = vt[1].col = col ;
	win_box_disp( vt ) ;
}
#else
/****************************************************************/
/*			The quick messages: none on the arcade				*/
/****************************************************************/
void net_msg_init( void )
{
}

/****************************************************************/
void SerifuMove( void )
{
}

/****************************************************************/
void net_msg_disp( void )
{
}
#endif

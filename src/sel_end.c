/* The select's last step: each side shares its team's ratio among its members, then the select
   waits, fades and ends. */
#include "system.h"
#include "scr.h"
#include "key.h"
#include "work.h"
#include "select.h"

extern void sel_item00_set( void ) ;

static void ratio_sel_sub( PLAYER_WORK *w ) ;
static void ratio_sub_init( PLAYER_WORK *w ) ;
static void ratio_sub_wait( PLAYER_WORK *w ) ;
static void ratio_sub_sel( PLAYER_WORK *w ) ;
static void ratio_sub_dec( PLAYER_WORK *w ) ;
static void ratio_sub_end( PLAYER_WORK *w ) ;
static void ratio_ratio_adjust( PLAYER_WORK *w ) ;

/* each member's ratio, less one, by the team's members and the side's choice */
Sint8 sel_ratio_tbl[3][3][3] = {
	{ { 3, -1, -1 }, { 3, -1, -1 }, { 3, -1, -1 } },
	{ { 1, 1, -1 }, { 2, 0, -1 }, { 0, 2, -1 } },
	{ { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } },
} ;

/****************************************************************/
/*			The ratios chosen, the wait and the fade			*/
/****************************************************************/
void ratio_select( void )
{
	int i ;

	switch( SelectWork.r_no[2] ){
	case 0:
		SelectWork.r_no[2] ++ ;
		SelectWork.free_timer0 = 1200 ;
		ratio_ratio_adjust( &player_work[0] ) ;
		ratio_ratio_adjust( &player_work[1] ) ;
		sel_item00_set() ;
		dm02_00_set() ;
		dm02_00_set2() ;
		break ;
	case 1:
		if( SelectWork.sel_timer > 120 ){
			SelectWork.free_timer0 -- ;
			if( SelectWork.free_timer0 <= 0 ) SelectWork.free_timer0 = 0 ;
		}
		for( i = 0 ; i < 2 ; i ++ ) ratio_sel_sub( &player_work[i] ) ;
		if( SelectWork.end_ratio == 3 ){
			SelectWork.r_no[2] ++ ;
			if( SelectWork.sel_timer < 120 ) SelectWork.free_timer0 = 160 - SelectWork.sel_timer ;
			else SelectWork.free_timer0 = 40 ;
		}
		break ;
	case 2:
		SelectWork.free_timer0 -- ;
		if( ( Sint16 )SelectWork.free_timer0 <= 0 ){
			SelectWork.r_no[2] ++ ;
			screen_fade_set( 0, 40, SCREEN_WIPE_OUT_A ) ;
		}
		break ;
	case 3:
		if( screen_fade_ck() == 0 ){
			SelectWork.free_timer0 = 0 ;
			SelectWork.end_ratio = 48 ;
		}
		break ;
	}
}

/****************************************************************/
/*			A side's step in the ratio's choice					*/
/****************************************************************/
static void ratio_sel_sub( PLAYER_WORK *w )
{
	static void ( *sel_end_jmp[] )( PLAYER_WORK *w ) = {
		ratio_sub_init, ratio_sub_wait, ratio_sub_sel, ratio_sub_dec, ratio_sub_end,
	} ;

	sel_end_jmp[SelectWork.pl_r_no[w->pl_id]]( w ) ;
}

/*--------------------------------------------------------------*/
/*			A side that chooses starts at its first choice; a	*/
/*			side with no choice is done at once					*/
/*--------------------------------------------------------------*/
static void ratio_sub_init( PLAYER_WORK *w )
{
	SelectWork.pl_r_no[w->pl_id] ++ ;
	if( !ratio_sel_pl_check( w ) || !ratio_sel_team_check( w ) ){
		SelectWork.pl_r_no[w->pl_id] = 3 ;
		dm02_00_set4( w ) ;
	} else SelectWork.ratio_ratio[w->pl_id] = 0 ;
}

/*--------------------------------------------------------------*/
/*			The wait till the select has run 120 frames			*/
/*--------------------------------------------------------------*/
static void ratio_sub_wait( PLAYER_WORK *w )
{
	if( SelectWork.sel_timer > 120 ) SelectWork.pl_r_no[w->pl_id] ++ ;
}

/*--------------------------------------------------------------*/
/*			The choice moved left and right, and chosen; the	*/
/*			time running out chooses it							*/
/*--------------------------------------------------------------*/
static void ratio_sub_sel( PLAYER_WORK *w )
{
	if( SelectWork.free_timer0 <= 0 ){
		SelectWork.pl_r_no[w->pl_id] ++ ;
		dm02_00_set4( w ) ;
		return ;
	}
	if( !SelectWork.free_timer1[w->pl_id] ){
		if( w->sys_sw_buff->on & ( KEY_START | KEY_BUTTON ) ){
			SelectWork.pl_r_no[w->pl_id] ++ ;
			dm02_00_set4( w ) ;
		} else if( ( w->sys_sw_buff->on | w->sys_sw_buff->repeat ) & KEY_LEFT ){
			SelectWork.ratio_ratio[w->pl_id] -- ;
			SelectWork.free_timer1[w->pl_id] = 1 ;
			CpSnd_sl_vo_Req( w->pl_id << 2, 8, 0 ) ;
		} else if( ( w->sys_sw_buff->on | w->sys_sw_buff->repeat ) & KEY_RIGHT ){
			SelectWork.ratio_ratio[w->pl_id] ++ ;
			SelectWork.free_timer1[w->pl_id] = 1 ;
			CpSnd_sl_vo_Req( w->pl_id << 2, 8, 0 ) ;
		}
		SelectWork.ratio_ratio[w->pl_id] = ( SelectWork.ratio_ratio[w->pl_id] + 3 ) % 3 ;
	} else SelectWork.free_timer1[w->pl_id] -- ;
}

/*--------------------------------------------------------------*/
/*			The side done, its members' ratios set from its		*/
/*			choice												*/
/*--------------------------------------------------------------*/
static void ratio_sub_dec( PLAYER_WORK *w )
{
	int i ;

	SelectWork.pl_r_no[w->pl_id] ++ ;
	SelectWork.end_ratio |= 1 << w->pl_id ;
	if( Sys->entry_flag & w->pl_flag ) return ;
	for( i = 0 ; i < 3 ; i ++ ) w->team_ratio[i] = sel_ratio_tbl[w->team_cnt - 1][SelectWork.ratio_ratio[w->pl_id]][i] ;
}

/*--------------------------------------------------------------*/
/*			Done												*/
/*--------------------------------------------------------------*/
static void ratio_sub_end( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			A side's first choice, the one its members' ratios	*/
/*			already give										*/
/****************************************************************/
static void ratio_ratio_adjust( PLAYER_WORK *w )
{
	Sint8 ret ;

	ret = ratio_sel_team_check( w ) ;
	if( !ret ) SelectWork.ratio_ratio[w->pl_id] = 0 ;
	if( Sys->entry_flag & w->pl_flag ) return ;
	if( Sys->sanka_flag & ( 1 << w->pl_id ) ) return ;
	switch( w->team_cnt ){
	case 1:
		SelectWork.ratio_ratio[w->pl_id] = 0 ;
		break ;
	case 2:
		switch( w->team_ratio[0] ){
		case 2:
			SelectWork.ratio_ratio[w->pl_id] = 1 ;
			break ;
		case 0:
			SelectWork.ratio_ratio[w->pl_id] = 2 ;
			break ;
		case 1:
		default:
			SelectWork.ratio_ratio[w->pl_id] = 0 ;
			break ;
		}
		break ;
	case 3:
		switch( w->team_ratio[0] ){
		case 0:
			if( w->team_ratio[1] == 1 ) SelectWork.ratio_ratio[w->pl_id] = 1 ;
			else SelectWork.ratio_ratio[w->pl_id] = 2 ;
			break ;
		case 1:
		default:
			SelectWork.ratio_ratio[w->pl_id] = 0 ;
			break ;
		}
		break ;
	default:
		w->team_cnt = 1 ;
		w->team_pl_type[0] = PL_RYU ;
		SelectWork.ratio_ratio[w->pl_id] = 0 ;
		break ;
	}
}

/****************************************************************/
/*			Set if the side started the game					*/
/****************************************************************/
Sint8 ratio_sel_pl_check( PLAYER_WORK *w )
{
	if( Sys->sanka_flag & ( 1 << w->pl_id ) ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			Set if the side's team has a ratio to share			*/
/****************************************************************/
Sint8 ratio_sel_team_check( PLAYER_WORK *w )
{
	if( w->team_cnt == 1 ) return 0 ;
	return 1 ;
}

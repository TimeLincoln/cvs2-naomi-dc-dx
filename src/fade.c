/* The screen's fades: a colour over the screen that clears or covers it over a number of frames,
   and the wipe between scenes, nine bars of list 9 that close over the screen and open again. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "pl_work.h"

extern void *memset( void *s, int c, unsigned long n ) ;
extern void sound_lock( void ) ;
extern void sound_unlock( void ) ;

/* the fade's drawing goes on the second queue on the Dreamcast */
#ifdef CVS2_REV2
#define FADE_TRANS_SET( func )	SysTransSet( func )
#else
#define FADE_TRANS_SET( func )	GameTransSet( func )
#endif

static void screen_fade_in( void ) ;
static void screen_fade_out( void ) ;
static void screen_stop_in( void ) ;
static void screen_stop_out( void ) ;
static void screen_stop_here( void ) ;
static void screen_wipe_in( void ) ;
static void screen_wipe_out( void ) ;
static void wipe_in00( void ) ;
static void wipe_in01( void ) ;
static void wipe_in02( void ) ;
static void wipe_out00( void ) ;
static void wipe_out01( void ) ;
static void wipe_out02( void ) ;
static void wipe_screen_mv( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Stop the fade and the wipe							*/
/****************************************************************/
void screen_init( void )
{
	memset( &ScreenWork, 0, sizeof( ScreenWork ) ) ;
	Work_chain_init( 9 ) ;
}

/****************************************************************/
/*			Start a fade of colour color over count frames,	*/
/*			of the kind type									*/
/****************************************************************/
void screen_fade_set( Uint32 color, Uint32 count, int type )
{
	SCREEN_WORK *fw = &ScreenWork ;

	fw->in_screen = 1 ;
	fw->color = color ;
	fw->timer = count ;
	fw->count = count ;
	fw->type = type ;
	fw->wipe_r_no = 0 ;
	if( type < SCREEN_STOP_IN ) return ;
	FADE_TRANS_SET( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_FADE_IN: the colour clears				*/
/*--------------------------------------------------------------*/
static void screen_fade_in( void )
{
	SCREEN_WORK *fw = &ScreenWork ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->timer > 0 ) fw->timer -- ;
	cnt = fw->timer ;
	if( !cnt ){
		fw->in_screen = 0 ;
		return ;
	}
	alpha = cnt * 255 / fw->count ;
	fw->color &= 0xffffff ;
	fw->color |= ( Uint8 )alpha << 24 ;
	FADE_TRANS_SET( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_FADE_OUT: the colour covers the screen	*/
/*--------------------------------------------------------------*/
static void screen_fade_out( void )
{
	SCREEN_WORK *fw = &ScreenWork ;
	Uint32 alpha ;

	if( fw->timer > 0 ) fw->timer -- ;
	alpha = ( fw->count - fw->timer ) * 255 / fw->count ;
	fw->color &= 0xffffff ;
	fw->color |= ( Uint8 )alpha << 24 ;
	FADE_TRANS_SET( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_STOP_IN: the same, not drawn				*/
/*--------------------------------------------------------------*/
static void screen_stop_in( void )
{
	SCREEN_WORK *fw = &ScreenWork ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->timer > 0 ) fw->timer -- ;
	cnt = fw->timer ;
	if( !cnt ){
		fw->in_screen = 0 ;
		return ;
	}
	alpha = cnt * 255 / fw->count ;
	fw->color &= 0xffffff ;
	fw->color |= ( Uint8 )alpha << 24 ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_STOP_OUT: the same, not drawn, and it ends	*/
/*--------------------------------------------------------------*/
static void screen_stop_out( void )
{
	SCREEN_WORK *fw = &ScreenWork ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->timer > 0 ) fw->timer -- ;
	cnt = fw->timer ;
	if( !cnt ){
		fw->in_screen = 0 ;
		return ;
	}
	alpha = ( fw->count - cnt ) * 255 / fw->count ;
	fw->color &= 0xffffff ;
	fw->color |= ( Uint8 )alpha << 24 ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_STOP_HERE: nothing							*/
/*--------------------------------------------------------------*/
static void screen_stop_here( void )
{
}

/*--------------------------------------------------------------*/
/*			SCREEN_WIPE_IN_A: the wipe closes over the screen	*/
/*--------------------------------------------------------------*/
static void screen_wipe_in( void )
{
	static void ( *wipe_in_jmp[] )( void ) = {
		wipe_in00, wipe_in01, wipe_in02,
	} ;

	Sys->no_attend_flag = 1 ;
	wipe_in_jmp[ScreenWork.wipe_r_no]() ;
	FADE_TRANS_SET( scene_disp_i ) ;
}

/*--------------------------------------------------------------*/
/*			The bars set, closing								*/
/*--------------------------------------------------------------*/
static void wipe_in00( void )
{
	PLAYER_WORK *w ;
	int i ;

#ifndef CVS2_REV2
	scene_load( SCENE_FADE ) ;
#endif
	Work_chain_init( 9 ) ;
	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = Pull_work( NULL, 9, 0 ) ) == NULL ) return ;
		w->jmp_addr = wipe_screen_mv ;
		/* a wipe piece's bytes: type its number, id 1 as the wipe opens */
		w->type = i ;
		w->id = 0 ;
	}
	ScreenWork.timer = 32 ;
	ScreenWork.wipe_r_no ++ ;
	Work_move( 9 ) ;
}

/*--------------------------------------------------------------*/
/*			The bars close										*/
/*--------------------------------------------------------------*/
static void wipe_in01( void )
{
	if( ScreenWork.timer <= 1 ) ScreenWork.wipe_r_no ++ ;
	else ScreenWork.timer -- ;
	Work_move( 9 ) ;
}

/*--------------------------------------------------------------*/
/*			Closed: the fade ends								*/
/*--------------------------------------------------------------*/
static void wipe_in02( void )
{
	ScreenWork.wipe_r_no = 0 ;
	ScreenWork.timer = 0 ;
	ScreenWork.in_screen = 0 ;
	if( Sys->entry_flag ) Sys->no_attend_flag = 0 ;
	screen_init() ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_WIPE_OUT_A: the wipe opens					*/
/*--------------------------------------------------------------*/
static void screen_wipe_out( void )
{
	static void ( *wipe_out_jmp[] )( void ) = {
		wipe_out00, wipe_out01, wipe_out02,
	} ;

	Sys->no_attend_flag = 1 ;
	wipe_out_jmp[ScreenWork.wipe_r_no]() ;
	FADE_TRANS_SET( scene_disp_i ) ;
}

/*--------------------------------------------------------------*/
/*			The bars set, opening, and the sounds stopped		*/
/*--------------------------------------------------------------*/
static void wipe_out00( void )
{
	PLAYER_WORK *w ;
	int i ;

#ifndef CVS2_REV2
	scene_load( SCENE_FADE ) ;
#endif
	Work_chain_init( 9 ) ;
	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = Pull_work( NULL, 9, 0 ) ) == NULL ) return ;
		w->jmp_addr = wipe_screen_mv ;
		w->type = i ;
		w->id = 1 ;
	}
	se_all_off() ;
	CpSnd_cm_sd_Req( 158, 8 ) ;
	sound_lock() ;
	ScreenWork.timer = 40 ;
	ScreenWork.wipe_r_no ++ ;
	Work_move( 9 ) ;
}

/*--------------------------------------------------------------*/
/*			The bars open										*/
/*--------------------------------------------------------------*/
static void wipe_out01( void )
{
	if( ScreenWork.timer <= 1 ) ScreenWork.wipe_r_no ++ ;
	else ScreenWork.timer -- ;
	Work_move( 9 ) ;
}

/*--------------------------------------------------------------*/
/*			Open: the sounds may start again					*/
/*--------------------------------------------------------------*/
static void wipe_out02( void )
{
	sound_unlock() ;
	ScreenWork.timer = 0 ;
	Work_move( 9 ) ;
}

/****************************************************************/
/*			Run the fade, by its kind							*/
/****************************************************************/
void screen_move( void )
{
	static void ( *screen_move_jmp[] )( void ) = {
		screen_fade_in, screen_fade_out, screen_stop_in, screen_stop_out, screen_stop_here, screen_wipe_in, screen_wipe_out,
	} ;

	if( !ScreenWork.in_screen ) return ;
	screen_move_jmp[ScreenWork.type]() ;
}

/****************************************************************/
/*			The frames the fade has left						*/
/****************************************************************/
Uint32 screen_fade_ck( void )
{
	return ScreenWork.timer ;
}

/****************************************************************/
/*			A bar of the wipe: it waits, then slides in or out	*/
/*			across the screen									*/
/****************************************************************/
static void wipe_screen_mv( PLAYER_WORK *w )
{
	static VEC3 wipe_pos[9] = {
		{ -0.852f, 0.0f, -0.8f },
		{ -0.568f, 0.0f, -0.8f },
		{ -0.284f, 0.0f, -0.8f },
		{ 0.0f, 0.0f, -0.8f },
		{ 0.284f, 0.0f, -0.8f },
		{ 0.568f, 0.0f, -0.8f },
		{ 0.852f, 0.0f, -0.8f },
		{ -1.15f, 0.0f, -0.8f },
		{ 1.15f, 0.0f, -0.8f },
	} ;
	static Sint16 wipe_time[9] = { 30, 25, 20, 15, 10, 5, 0, 0, 0 } ;
	static Sint16 wipe_wait[2][9] = {
		{ 0, 4, 8, 12, 10, 6, 2, 0, 0 },
		{ 12, 8, 4, 0, 2, 6, 10, 0, 0 },
	} ;

	if( w->id ){
		switch( w->routine_0 ){
		case 0:
			w->timer0 = 0 ;
			w->timer1 = 0 ;
			w->routine_0 = w->routine_0 + 1 ;
			w->in_screen = 1 ;
			w->draw_type |= OBJ_POS ;
			w->obj_no = 0 ;
			w->obj = fade_head->obj[0] ;
			w->pos = wipe_pos[7] ;
			if( w->type > 6 ){
				w->routine_0 = 3 ;
				break ;
			}
			w->spd.x = ( wipe_pos[w->type].x - w->pos.x ) / 5.0f ;
			w->timer0 = wipe_time[w->type] ;
			w->timer1 = 5 ;
			break ;
		case 1:
			if( -- w->timer0 < 0 ) w->routine_0 ++ ;
			break ;
		case 2:
			w->pos.x += w->spd.x ;
			if( -- w->timer1 <= 0 ) w->routine_0 ++ ;
			break ;
		case 3:
			break ;
		}
	} else {
		switch( w->routine_0 ){
		case 0:
			w->timer0 = 0 ;
			w->timer1 = 0 ;
			w->routine_0 = w->routine_0 + 1 ;
			w->in_screen = 1 ;
			w->draw_type |= OBJ_POS ;
			w->obj_no = 0 ;
			w->obj = fade_head->obj[0] ;
			w->pos = wipe_pos[w->type] ;
			if( w->type > 6 ){
				w->routine_0 = 3 ;
				break ;
			}
			w->timer0 = wipe_wait[0][w->type] * 2 ;
			w->timer1 = ( 24 - wipe_wait[1][w->type] * 2 ) / 2 ;
			if( w->type > 3 ) w->spd.x = ( wipe_pos[8].x - w->pos.x ) / w->timer1 ;
			else w->spd.x = ( wipe_pos[7].x - w->pos.x ) / w->timer1 ;
			break ;
		case 1:
			if( -- w->timer0 < 0 ) w->routine_0 ++ ;
			break ;
		case 2:
			w->pos.x += w->spd.x ;
			if( -- w->timer1 <= 0 ) w->routine_0 ++ ;
			break ;
		case 3:
			break ;
		}
	}
}

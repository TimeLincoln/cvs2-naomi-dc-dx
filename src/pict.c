/* A scene that shows scene 19's picture for 300 frames, fades it out and goes on to the game
   over. Nothing in the game starts it. */
#include "system.h"
#include "work.h"
#include "scr.h"

#ifdef TARGET_DC
extern void scene_file_req( int no ) ;
#endif

void pict_main( void ) ;
static void pict_0( void ) ;
static void pict_1( void ) ;
static void pict_2( void ) ;
static void pict_ef( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The scene, run each frame							*/
/****************************************************************/
void pict_main( void )
{
	static void ( *pict_jmp[3] )( void ) = {
		pict_0, pict_1, pict_2,
	} ;

	pict_jmp[Sys->r_no_3]() ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/*==============================================================*/
/*			The start, with the picture's files					*/
/*==============================================================*/
static void pict_0( void )
{
	PLAYER_WORK *ew ;

	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->cnt_0 = Sys->cnt_1 = Sys->cnt_2 = Sys->cnt_3 = Sys->cnt_4 = Sys->cnt_5 = Sys->cnt_6 = Sys->cnt_7 = 0 ;
	Sys->no_attend_flag = 1 ;
	Sys->name_entry_off = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
#ifdef CVS2_REV2
	if( Sys->back_load_flag ){
		scene_file_req( SCENE_RESULT_1 ) ;
		scene_file_req( SCENE_RESULT_2 ) ;
	}
#endif
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	screen_init() ;
	scene_file_set( SCENE_PICT ) ;
	Sys->cnt_0 = 300 ;
	if( ( ew = Pull_work( NULL, 5, 0 ) ) != NULL ) ew->jmp_addr = pict_ef ;
}

/*==============================================================*/
/*			The picture's time, then its fade					*/
/*==============================================================*/
static void pict_1( void )
{
	if( -- Sys->cnt_0 >= 0 ) return ;
	Sys->r_no_3 ++ ;
	screen_fade_set( 0xff000000, 16, SCREEN_FADE_OUT ) ;
}

/*==============================================================*/
/*			The fade done: on to the game over					*/
/*==============================================================*/
static void pict_2( void )
{
	if( screen_fade_ck() ) return ;
	Work_init_all() ;
	Sys->r_no_2 = 5 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->entry_flag = 0 ;
}

/* the picture: the scene's first model */
static void pict_ef( PLAYER_WORK *ew )
{
	if( ew->routine_0 ) return ;
	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->obj_no = 0 ;
	ew->obj = scene_head->obj[0] ;
}

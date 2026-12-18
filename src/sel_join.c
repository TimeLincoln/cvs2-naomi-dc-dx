/* A side joining the fight: the fight stopped, the "new challenger" sign and its flash, and the
   select next; in the win scene, for the hidden fighter. */
#include "system.h"
#include "work.h"
#include "scr.h"

void HereDemoMain( void ) ;
static void here_demo00( void ) ;
static void here_demo01( void ) ;
static void here_demo02( void ) ;
static void here_demo03( void ) ;
static void here_demo05( void ) ;
void CpuHereMain( void ) ;
static void cpu_here00( void ) ;
static void cpu_here05( void ) ;
static void here_work_move( PLAYER_WORK *w ) ;
static void here_work_0000( PLAYER_WORK *w ) ;
static void here_work_0001( PLAYER_WORK *w ) ;
static void here_col_chg( PLAYER_WORK *w ) ;
static void here_work_0002( PLAYER_WORK *w ) ;
static void here_display_control_set( void ) ;
static void here_come_set( PLAYER_WORK *mw ) ;
static void here_flash_set( PLAYER_WORK *mw ) ;

/*==============================================================*/
/*			A side joining the fight: the fight stops, the		*/
/*			"new challenger" sign, and the select next			*/
/*==============================================================*/
/* the sign's letters' colours: as they come, lit, flashed and the fourth unused */
static NLCOLOR join_col_tbl[4] = {
	{ 1.0f, 1.0f, 0.784f, 0.0f },
	{ 1.0f, 1.0f, 1.0f, 0.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 0.0f, 1.0f, 1.0f, 1.0f },
} ;

void HereDemoMain( void )
{
	static void ( *here_demo_jmp[] )( void ) = {
		here_demo00, here_demo01, here_demo02, here_demo03, here_demo05,
	} ;

	reload_flag = 0 ;
	here_demo_jmp[Sys->here_r_no]() ;
}

/* the fight stopped, the sign set */
static void here_demo00( void )
{
	Sys->here_r_no ++ ;
	Sys->slow_busy_flag = 1 ;
	Sys->here_timer = 60 ;
	sound_all_off() ;
#ifdef CVS2_REV2
	load_init() ;
#endif
#ifdef TARGET_DC
	bgm_load( BGM_HER1 ) ;
#else
	bgm_req( BGM_HER1 ) ;
#endif
	here_display_control_set() ;
}

/* the fight's works cleared */
static void here_demo01( void )
{
	if( -- Sys->here_timer == 0 ){
		Sys->here_r_no ++ ;
		Sys->here_timer = 62 ;
		bg_set( 0 ) ;
		Work_chain_init( 0 ) ;
		Work_chain_init( 1 ) ;
		Work_chain_init( 2 ) ;
		Work_chain_init( 3 ) ;
		Work_chain_init( 4 ) ;
		Work_chain_init( 5 ) ;
		Work_chain_init( 6 ) ;
		Work_chain_init( 7 ) ;
		Hitck_init() ;
		Player_work_init( 0 ) ;
		Player_work_init( 1 ) ;
		WorkStackClear() ;
	}
}

static void here_demo02( void )
{
	if( -- Sys->here_timer == 0 ){
		Sys->here_r_no ++ ;
		Sys->here_timer = 10 ;
	}
}

static void here_demo03( void )
{
	if( -- Sys->here_timer == 0 ){
		Sys->here_r_no = 4 ;
		Sys->here_timer = 180 ;
	}
}

/* the select next */
static void here_demo05( void )
{
	if( -- Sys->here_timer == 0 ){
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->here_r_no = 0 ;
		Sys->here_busy_flag = 0 ;
		Sys->slow_busy_flag = 0 ;
		Sys->no_attend_flag = 1 ;
		screen_init() ;
	}
}

/* the same in the win scene, for the hidden fighter */
void CpuHereMain( void )
{
	static void ( *win_join_jmp[] )( void ) = {
		cpu_here00, here_demo01, here_demo02, here_demo03, cpu_here05,
	} ;

	reload_flag = 0 ;
	win_join_jmp[Sys->here_r_no]() ;
	Work_move( 8 ) ;
	GameTransSet( scene_disp_f ) ;
}

static void cpu_here00( void )
{
	Sys->here_r_no ++ ;
	Sys->slow_busy_flag = 1 ;
	Sys->here_timer = 60 ;
	sound_all_off() ;
#ifdef TARGET_DC
	bgm_load( BGM_HER2 ) ;
#else
	bgm_req( BGM_HER2 ) ;
#endif
	here_display_control_set() ;
}

static void cpu_here05( void )
{
	if( -- Sys->here_timer == 0 ){
		Sys->r_no_4 = 4 ;
		Sys->here_r_no = 0 ;
		Sys->here_busy_flag = 0 ;
		Sys->slow_busy_flag = 0 ;
		Sys->no_attend_flag = 1 ;
		Work_init_all() ;
		screen_init() ;
	}
}

/* the sign's works, by their kind */
static void here_work_move( PLAYER_WORK *w )
{
	static void ( *join_ef_jmp[] )( PLAYER_WORK *w ) = {
		here_work_0000, here_work_0001, here_work_0002,
	} ;

	/* a model's bytes: id its routine (join_ef_jmp), type its number, dir the step its times are read at */
	join_ef_jmp[w->id]( w ) ;
}

/* the sign's back: faded in, then blinked while the fight's works are cleared */
static void here_work_0000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = 60 ;
		w->spd.x = 0.99f / w->timer0 ;
	case 1 :
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->col.a = 0.99f ;
			w->in_screen = 1 ;
			w->draw_type = OBJ_FADE | OBJ_BOX ;
			w->col.a = 1.0f ;
		} else {
			w->col.a = w->col.a + w->spd.x ;
		}
		break ;
	case 2 :
		if( Sys->here_r_no >= 3 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
			w->timer1 = 2 ;
		}
		break ;
	case 3 :
		if( Sys->here_r_no != 3 ){
			w->routine_0 ++ ;
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
		} else {
			w->timer0 ++ ;
			if( w->timer0 >= w->timer1 ){
				w->timer0 = 0 ;
				w->col.r -= 1.0f ;
				if( w->col.r < 0.0f ) w->col.r = 1.0f ;
				w->col.g = w->col.b = w->col.r ;
			}
		}
		break ;
	case 4 :
		break ;
	}
}

/* a letter: slid in, then in turn to its place, lit as it comes */
static void here_work_0001( PLAYER_WORK *w )
{
	/* the places a letter goes to in turn: the first three's from the right, the rest's from the left */
	static float join_r_tbl[10] = { 160.0f, 10.0f, -15.19f, -21.18f, -22.51f, -7.0f, 0.0f, 0.54999995f, 7.78f, 27.0f } ;
	static float join_l_tbl[10] = { -160.0f, -10.0f, 15.26f, 21.29f, 22.62f, 7.0f, 0.0f, 0.54999995f, 7.78f, 27.0f } ;
	static Sint16 join_time_tbl[10] = { 0, 39, 47, 50, 52, 58, 59, 214, 224, 239 } ;

	switch( w->routine_0 ){
	case 0 :
		if( Sys->here_r_no < 2 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = w->timer1 = 0 ;
		w->dir = 0 ;
		w->routine_1 = 0 ;
	case 1 :
		w->timer1 ++ ;
		here_col_chg( w ) ;
		if( w->timer1 >= join_time_tbl[w->dir] ){
			w->dir ++ ;
			if( w->type >= 3 ) w->acc.y = ( join_l_tbl[w->dir] - w->rot.y ) / ( join_time_tbl[w->dir] - w->timer1 ) ;
			else w->acc.y = ( join_r_tbl[w->dir] - w->rot.y ) / ( join_time_tbl[w->dir] - w->timer1 ) ;
		}
		if( w->timer1 > 179 ){
			w->routine_0 ++ ;
			w->acc.z = 0.0f ;
		} else {
			w->rot.y = w->rot.y + w->acc.y ;
		}
		break ;
	case 2 :
		w->timer1 ++ ;
		here_col_chg( w ) ;
		if( w->timer1 >= join_time_tbl[w->dir] ){
			w->dir ++ ;
			if( w->dir >= 10 ){
				w->routine_0 ++ ;
				w->in_screen = 0 ;
				break ;
			}
			if( w->type >= 3 ) w->acc.z = ( join_l_tbl[w->dir] - w->pos.z ) / ( join_time_tbl[w->dir] - w->timer1 ) ;
			else w->acc.z = ( join_r_tbl[w->dir] - w->pos.z ) / ( join_time_tbl[w->dir] - w->timer1 ) ;
		}
		w->pos.z = w->pos.z + w->acc.z ;
		break ;
	case 3 :
		break ;
	}
}

/* a letter's colour: lit, then flashed */
static void here_col_chg( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		if( w->timer1 < 60 ) break ;
		w->routine_1 ++ ;
		if( !w->type ) here_flash_set( w ) ;
		w->spd.x = ( join_col_tbl[1].r - w->col.r ) / ( 61 - w->timer1 ) ;
		w->spd.y = ( join_col_tbl[1].g - w->col.g ) / ( 61 - w->timer1 ) ;
		w->spd.z = ( join_col_tbl[1].b - w->col.b ) / ( 61 - w->timer1 ) ;
	case 1 :
		if( w->timer1 >= 61 ){
			w->routine_1 ++ ;
			w->spd.x = ( join_col_tbl[2].r - w->col.r ) / ( 62 - w->timer1 ) ;
			w->spd.y = ( join_col_tbl[2].g - w->col.g ) / ( 62 - w->timer1 ) ;
			w->spd.z = ( join_col_tbl[2].b - w->col.b ) / ( 62 - w->timer1 ) ;
			break ;
		}
		w->col.r = w->col.r + w->spd.x ;
		w->col.g = w->col.g + w->spd.y ;
		w->col.b = w->col.b + w->spd.z ;
		break ;
	case 2 :
		if( w->timer1 > 62 ) w->routine_1 ++ ;
		else {
			w->col.r = w->col.r + w->spd.x ;
			w->col.g = w->col.g + w->spd.y ;
			w->col.b = w->col.b + w->spd.z ;
		}
		break ;
	case 3 :
		break ;
	}
}

/* the flash over the first letter, faded in on it */
static void here_work_0002( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_TRNSL ;
		w->col.a = 0.0f ;
		w->timer0 = 2 ;
		w->acc.x = 1.0f / w->timer0 ;
		break ;
	case 1 :
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->col.a = 1.0f ;
		} else {
			w->col.a = w->col.a + w->acc.x ;
		}
		w->pos.z = mw->pos.z ;
		break ;
	case 2 :
		w->pos.z = mw->pos.z ;
		w->in_screen = mw->in_screen ;
		break ;
	}
}

/* the sign: its back, then its letters */
static void here_display_control_set( void )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 8, 1 ) ) == NULL ) return ;
	ew->jmp_addr = here_work_move ;
	ew->id = 0 ;
	ew->in_screen = 0 ;
	ew->draw_type = OBJ_TRNSL | OBJ_FADE | OBJ_BOX ;
	ew->pos.z = 2.0f ;
	ew->col.a = 0.0f ;
	ew->col.r = 0.0f ;
	ew->col.g = 0.0f ;
	ew->col.b = 0.0f ;
	here_come_set( ew ) ;
}

/* the sign's seven letters, each from its side */
static void here_come_set( PLAYER_WORK *mw )
{
	static float join_start_x[7] = { 160.0f, 160.0f, 160.0f, -160.0f, -160.0f, -160.0f, -160.0f } ;
	PLAYER_WORK *ew ;
	Sint8 i ;

	for( i = 0 ; i < 7 ; i ++ ){
		if( ( ew = Pull_work( NULL, 8, 1 ) ) == NULL ) return ;
		ew->jmp_addr = here_work_move ;
		ew->in_screen = 0 ;
		ew->type = 0 ;
		ew->id = 1 ;
		ew->dir = 0 ;
		ew->draw_type = OBJ_POS | OBJ_ROT_Y | OBJ_FADE ;
		ew->rate_x = i ;
		ew->obj_no = ew->rate_x ;
		ew->obj = join_head->obj[( Sint16 )ew->rate_x] ;
		ew->type = i ;
		ew->pos.x = 0.0f ;
		ew->pos.y = 0.0f ;
		ew->pos.z = 0.0f ;
		ew->rot.x = 0.0f ;
		ew->rot.y = join_start_x[i] ;
		ew->spd.y = 0.0f ;
		ew->rot.z = 0.0f ;
		ew->col = join_col_tbl[0] ;
		ew->master_add = mw ;
	}
}

/* the flash, over the first letter */
static void here_flash_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 8, 1 ) ) == NULL ) return ;
	ew->jmp_addr = here_work_move ;
	ew->in_screen = 0 ;
	ew->type = 0 ;
	ew->id = 2 ;
	ew->dir = 0 ;
	ew->draw_type = OBJ_POS | OBJ_FADE ;
	ew->rate_x = 7 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = join_head->obj[( Sint16 )ew->rate_x] ;
	ew->pos.x = 0.0f ;
	ew->pos.y = 0.0f ;
	ew->pos.z = 0.0f ;
	ew->col = join_col_tbl[0] ;
	ew->master_add = mw ;
}

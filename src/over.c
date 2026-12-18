/* The game over scene: its two words that come in and part, the score, the background, and the
   name entry's board of letters for a side whose score is ranked. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "nl.h"

#ifdef CVS2_REV2
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
#endif
#ifdef TARGET_DC
extern int AutoSave( void ) ;	/* the save run: 0 once done */
extern void AutoSaveInit( void ) ;	/* the save started */
#endif

static void gameover_load( void ) ;
static void gameover_init( void ) ;
static void gameover_move( void ) ;
static void gameover_save( void ) ;
static void gameover_exit( void ) ;
static void gover_set_0000( PLAYER_WORK *ew ) ;
static void gover_set_0001( PLAYER_WORK *ew ) ;
static void gemeover_set00( void ) ;
static void gemeover_set01( void ) ;
static void sand_storm_set( void ) ;
static void sand_storm( PLAYER_WORK *ew ) ;
static void name_entry_set( void ) ;
static void name_entry_set2( void ) ;
static void mdl_pos_set( PLAYER_WORK *ew, VEC3 *v ) ;
static void mdl_rot_set( PLAYER_WORK *ew, VEC3 *v ) ;
static void rate_add( PLAYER_WORK *ew ) ;
static void name_entry_move( PLAYER_WORK *ew ) ;
static void entry_mv00( PLAYER_WORK *ew ) ;
static void entry_mv02( PLAYER_WORK *ew ) ;
static void entry_mv03( PLAYER_WORK *ew ) ;

static Sint8 over_side ;	/* the side whose score is shown */
static Sint32 over_score ;	/* and the score */

/* the two words' places, sizes and turns: where they come in from, where they stop, and where
   they part to */
static VEC3 over_pos[6] = {
	{ 11.0f, 1.5f, -9.9f }, { 5.8f, 1.5f, -9.9f }, { 5.8f, 0.0f, -9.9f },
	{ -11.0f, -1.5f, -9.9f }, { -5.25f, -1.5f, -9.9f }, { -5.25f, 0.0f, -9.9f },
} ;
static VEC3 over_scale[6] = {
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 2.0f, 0.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 2.0f, 0.0f, 1.0f },
} ;
static VEC3 over_rot[6] = {
	{ 0.0f, 45.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, -45.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;

/* the name entry's board: the rank's and the grooves' models, and the board's and the letters'
   places and turns as they come in and go */
static Sint16 over_name_no[9] = { 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, } ;
static VEC3 over_name_pos[3] = {
	{ -16.0f, 4.5f, -8.7f }, { -10.0f, 3.0f, -8.7f }, { -10.0f, 3.0f, -8.7f },
} ;
static VEC3 over_name_rot[3] = {
	{ 0.0f, -35.0f, -20.0f }, { 0.0f, 0.0f, -20.0f }, { 0.0f, 3.0f, -20.0f },
} ;
static VEC3 over_letter_pos[12] = {
	{ -7.2085f, 0.7762f, -2.4569f }, { 0.7063f, -1.4431f, -8.7f }, { 0.6948f, -1.4361f, -9.3083f },
	{ -5.669f, 0.2159f, -1.3098f }, { 2.6397f, -2.1271f, -8.7f }, { 2.6272f, -2.1183f, -9.413f },
	{ -4.1295f, -0.3444f, -0.1626f }, { 4.5191f, -2.8112f, -8.7f }, { 4.504f, -2.8014f, -9.5176f },
	{ -2.1943f, -1.0488f, 1.0786f }, { 6.3985f, -3.4952f, -8.7f }, { 6.3808f, -3.4854f, -9.6223f },
} ;
static VEC3 over_letter_rot[3] = {
	{ 0.0f, -35.0f, -20.0f }, { 0.0f, 0.0f, -20.0f }, { 0.0f, 3.0f, -20.0f },
} ;

/* each letter's model, 0xff for none */
static Uint8 over_letter_no[56] = {
	0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,
	0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x30, 0x2e, 0x00, 0x01, 0x02, 0x03,
	0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x24, 0x37, 0x2f, 0x29, 0xff, 0x3c, 0x3e, 0x43, 0x42, 0x38,
	0x40, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
} ;

/****************************************************************/
/*			The game over scene, run each frame					*/
/****************************************************************/
void GameoverMainMove( void )
{
	static void ( *gameover_main_jmp[5] )( void ) = {
		gameover_load, gameover_init, gameover_move, gameover_save, gameover_exit,
	} ;

	gameover_main_jmp[Sys->r_no_3]() ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/*==============================================================*/
/*			The start with the scene's files and set-up			*/
/*==============================================================*/
static void gameover_load( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 = 2 ;
	Sys->no_attend_flag = 1 ;
	Sys->name_entry_off = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	screen_init() ;
#ifdef CVS2_REV2
	if( Sys->back_load_flag ){
		memcpy( ( void * )RAM_ADRS( 0x0c860000 ), ( void * )RAM_ADRS( 0x0c560000 ), 0x130000 ) ;
		scene_load( SCENE_COMMON ) ;
		scene_load( SCENE_RESULT_1 ) ;
		scene_load( SCENE_RESULT_2 ) ;
	} else {
		scene_load( SCENE_COMMON ) ;
		scene_file_set( SCENE_RESULT_1 ) ;
		scene_file_set( SCENE_RESULT_2 ) ;
	}
#else
	scene_file_set( SCENE_COMMON ) ;
	scene_file_set( SCENE_RESULT_1 ) ;
	scene_file_set( SCENE_RESULT_2 ) ;
#endif
	ex_sound_load2() ;
#ifdef CVS2_REV2
	if( !Sys->next_ending ){
		if( Sys->player_flag & 1 ) over_side = 0 ;
		else over_side = 1 ;
	} else {
		over_side = Sys->end_pl_id ;
	}
#else
	if( Sys->player_flag & 1 ) over_side = 0 ;
	else over_side = 1 ;
#endif
#ifdef CVS2_REV2
	over_score = player_work[over_side].rank.score ;
#else
	over_score = player_work[over_side].gp_point ;
#endif
}

/*==============================================================*/
/*			The start, from the continue						*/
/*==============================================================*/
static void gameover_init( void )
{
	Sys->r_no_3 ++ ;
	Sys->no_attend_flag = 1 ;
	Sys->name_entry_off = 1 ;
#ifndef TARGET_DC
	if( Sys->event_flag ) screen_fade_set( 0, 32, SCREEN_WIPE_IN_A ) ;
#endif
#ifdef CVS2_REV2
	if( !Sys->next_ending ){
		if( Sys->player_flag & 1 ) over_side = 0 ;
		else over_side = 1 ;
	} else {
		over_side = Sys->end_pl_id ;
	}
#else
	if( Sys->player_flag & 1 ) over_side = 0 ;
	else over_side = 1 ;
#endif
#ifdef CVS2_REV2
	over_score = player_work[over_side].rank.score ;
#else
	over_score = player_work[over_side].gp_point ;
#endif
	if( Sys->boss_mode_flag || !Sys->continue_on ) continue_fade() ;
}

/*==============================================================*/
/*			The words and the score, then the name entry for a	*/
/*			side in it											*/
/*==============================================================*/
static void gameover_move( void )
{
	int side ;	/* worked out and not used */

	switch( Sys->r_no_4 ){
	case 0 :
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 30 ;
		break ;
	case 1 :
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_0 = 120 ;
			if( ( Sys->player_flag || Sys->name_ent_flag ) && !Sys->event_flag ){
				if( Sys->name_ent_flag & 1 ) side = 0 ;
				else side = 1 ;
				if( Sys->name_ent_flag ){
					Sys->r_no_4 ++ ;
					Sys->cnt_0 = 120 ;
					name_entry_set() ;
#ifdef TARGET_DC
					bgm_load( BGM_NAME ) ;
#else
					bgm_req( BGM_NAME ) ;
#endif
					break ;
				}
				Sys->name_entry_off = 0 ;
			}
			sand_storm_set() ;
#ifdef TARGET_DC
			bgm_load( BGM_OVER ) ;
#else
			bgm_req( BGM_OVER ) ;
#endif
			break ;	/* each way out of the wait ends in a break, as the name entry's */
		}
		break ;
	case 2 :
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 = 6 ;
			Sys->cnt_0 = 240 ;
		}
		if( Sys->cnt_0 == 60 ){
			gemeover_set00() ;
			gemeover_set01() ;
		}
		break ;
	case 3 :
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->name_entry_off = 0 ;
		}
		break ;
	case 4 :
		if( Sys->player_flag & 1 ) side = 0 ;
		else side = 1 ;
		if( !Sys->name_ent_flag ){
			Sys->cnt_0 = 120 ;
			Sys->r_no_4 ++ ;
			sand_storm_set() ;
#ifdef TARGET_DC
			bgm_load( BGM_OVER ) ;
#else
			bgm_req( BGM_OVER ) ;
#endif
		}
		break ;
	case 5 :
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_0 = 240 ;
		}
		if( Sys->cnt_0 == 60 ){
			gemeover_set00() ;
			gemeover_set01() ;
		}
		break ;
	case 6 :
		if( -- Sys->cnt_0 <= 0 ){
			Work_init_all() ;
			Sys->r_no_3 ++ ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_6 = 0 ;
			Sys->r_no_7 = 0 ;
#ifdef TARGET_DC
			AutoSaveInit() ;
#endif
		}
		break ;
	}
}

/*==============================================================*/
/*			On to the end (on the DC, once the save is done)	*/
/*==============================================================*/
static void gameover_save( void )
{
#ifdef TARGET_DC
	if( AutoSave() ) return ;
#endif
	Sys->r_no_3 ++ ;
}

/*==============================================================*/
/*			On to the attract									*/
/*==============================================================*/
static void gameover_exit( void )
{
	sdStreamStopN() ;
	Sys->r_no_2 = 6 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	if( !Sys->demo_loop_cnt ) Sys->next_demo_no = 1 ;
	else Sys->next_demo_no = 3 ;
}

/****************************************************************/
/*			A model's frame, by its kind						*/
/****************************************************************/
static void gover_set_move( PLAYER_WORK *ew )
{
	static void ( *gover_move_jp[2] )( PLAYER_WORK *ew ) = {
		gover_set_0000, gover_set_0001,
	} ;

	/* an effect's bytes: id its routine (gover_move_jp), type its number, type0 its row */
	gover_move_jp[ew->id]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: a word, which comes in turning, and parts	*/
/*			from the other as it grows wide						*/
/*==============================================================*/
static void gover_set_0000( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 60 ;
		ew->spd.x = ( over_pos[ew->type * 3 + 1].x - ew->pos.x ) / ew->timer0 ;
		ew->spd.y = ( over_pos[ew->type * 3 + 1].y - ew->pos.y ) / ew->timer0 ;
		ew->spd.z = ( over_pos[ew->type * 3 + 1].z - ew->pos.z ) / ew->timer0 ;
		ew->acc.y = ( over_rot[ew->type * 3 + 1].y - ew->rot.y ) / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 60 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
			ew->rot.y = ew->rot.y + ew->acc.y ;
		}
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 60 ;
			ew->spd.x = ( over_pos[ew->type * 3 + 2].x - ew->pos.x ) / ew->timer0 ;
			ew->spd.y = ( over_pos[ew->type * 3 + 2].y - ew->pos.y ) / ew->timer0 ;
			ew->spd.z = ( over_pos[ew->type * 3 + 2].z - ew->pos.z ) / ew->timer0 ;
			ew->acc.x = ( over_scale[ew->type * 3 + 2].x - ew->scale.x ) / ew->timer0 ;
			ew->acc.y = ( over_scale[ew->type * 3 + 2].y - ew->scale.y ) / ew->timer0 ;
			ew->acc.z = ( over_scale[ew->type * 3 + 2].z - ew->scale.z ) / ew->timer0 ;
		}
		break ;
	case 3 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
			ew->scale.x = ew->scale.x + ew->acc.x ;
			ew->scale.y = ew->scale.y + ew->acc.y ;
			ew->scale.z = ew->scale.z + ew->acc.z ;
		}
		break ;
	case 4 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 1: a letter or a digit of the score, which		*/
/*			fades in and out									*/
/*==============================================================*/
static void gover_set_0001( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = 0.0f ;
		ew->in_screen = 1 ;
		ew->timer0 = 60 ;
		ew->spd.x = 1.0f / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 60 ;
			ew->col.a = 1.0f ;
		} else {
			ew->col.a = ew->col.a + ew->spd.x ;
		}
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 90 ;
			ew->spd.x = 1.0f / ew->timer0 ;
		}
		break ;
	case 3 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->col.a = ew->col.a - ew->spd.x ;
		}
		break ;
	case 4 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The two words										*/
/*==============================================================*/
static void gemeover_set00( void )
{
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gover_set_move ;
		w->in_screen = 0 ;
		w->id = 0 ;
		w->type = i ;
		w->pos = over_pos[i * 3] ;
		w->rot = over_rot[i * 3] ;
		w->scale = over_scale[i * 3] ;
		w->rate_x = i + 0xf8 ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->draw_type = OBJ_POS | OBJ_ROT_Y | OBJ_SCALE ;
	}
}

/* the score's letters' places and models, and its digits' sizes and places */
static Float over_word_x[8] = {
	-6.298f, -4.9184f, -2.9957f, -1.6128f, -0.3087f, 1.0536f, 2.5129f, 3.6759f,
} ;
static VEC3 over_digit_scale[7] = {
	{ 0.63f, 0.63f, 0.63f }, { 0.63f, 0.63f, 0.63f }, { 0.63f, 0.63f, 0.63f }, { 0.63f, 0.63f, 0.63f },
	{ 0.441f, 0.441f, 0.441f }, { 0.441f, 0.441f, 0.441f }, { 0.441f, 0.441f, 0.441f },
} ;
static Float over_digit_x[8] = {
	-1.7128f, -0.3488f, 0.9992f, 2.3672f, 4.3392f, 5.3072f, 6.2352f, 3.688f,
} ;
static Sint32 over_word_no[8] = { 0x7e, 0x87, 0x89, 0x7c, 0x8a, 0x8c, 0x83, 0x8b, } ;

/*==============================================================*/
/*			The score: its word, its sign, its seven digits		*/
/*			and its mark										*/
/*==============================================================*/
static void gemeover_set01( void )
{
	PLAYER_WORK *w ;
	Sint32 score, div, n ;
	int i ;

	if( Sys->event_flag ) return ;
#ifdef CVS2_REV2
	if( Sys->vs_flag ) return ;
#endif
	for( i = 0 ; i < 8 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gover_set_move ;
		w->in_screen = 0 ;
		w->id = 1 ;
		w->pos.x = over_word_x[i] ;
		w->pos.y = -3.66f ;
		w->pos.z = -9.9f ;
		w->rot = over_rot[5] ;
		w->scale.x = 0.63f ;
		w->scale.y = 0.63f ;
		w->scale.z = 0.63f ;
		w->rate_x = over_word_no[i] ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 0.0f ;
		w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
	}
	score = over_score ;
	if( score < 0 ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gover_set_move ;
		w->in_screen = 0 ;
		w->id = 1 ;
		w->pos.x = -3.024f ;
		w->pos.y = -5.0f ;
		w->pos.z = -9.9f ;
		w->rot = over_rot[5] ;
		w->scale = over_digit_scale[0] ;
		w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->rate_x = 0x9d ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
		score = -score ;
	}
	div = 1000000 ;
	for( i = 0 ; i < 7 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gover_set_move ;
		w->in_screen = 0 ;
		w->id = 1 ;
		w->pos.x = over_digit_x[i] ;
		w->pos.y = -5.0f ;
		w->pos.z = -9.9f ;
		w->rot = over_rot[5] ;
		w->scale = over_digit_scale[i] ;
		w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		n = score / div ;
		n %= 10 ;
		score -= n * div ;
		div /= 10 ;
		n += 110 ;
		w->rate_x = n ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
	}
	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->jmp_addr = gover_set_move ;
	w->in_screen = 0 ;
	w->id = 1 ;
	w->pos.x = 3.496f ;
	w->pos.y = -5.0f ;
	w->pos.z = -9.9f ;
	w->rot = over_rot[5] ;
	w->scale = over_digit_scale[0] ;
	w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
	w->rate_x = 0x9e ;
	w->obj_no = w->rate_x ;
	w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
}

/*==============================================================*/
/*			The background										*/
/*==============================================================*/
static void sand_storm_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->jmp_addr = sand_storm ;
	Sys->cnt_3 = -1 ;
}

/*==============================================================*/
/*			The background's texture, swaying					*/
/*==============================================================*/
static void sand_storm( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->timer1 = 0 ;
		ew->draw_type |= OBJ_POS | OBJ_UV_SCROLL ;
		ew->in_screen = 1 ;
		ew->spd.x = 0.00390625f ;
		ew->spd.y = 0.00390625f ;
		ew->pos.z = -10.0f ;
		ew->obj_no = 65 ;
		ew->obj = scene_head->obj[65] ;
		break ;
	case 1 :
		ew->scroll_u = ew->spd.x * nlSin( ( int )( ew->timer1 * 65536.0f / 360.0f + 0.5f ) & 0xffff ) * 16.0f ;
		ew->scroll_v = ew->spd.y * nlCos( ( int )( ew->timer1 * 65536.0f / 360.0f + 0.5f ) & 0xffff ) * 16.0f ;
		ew->timer1 += 0x200 ;
		break ;
	}
}

/*==============================================================*/
/*			The name entry's board: its rank and groove, the	*/
/*			letters and the wheels of letters by them			*/
/*==============================================================*/
static void name_entry_set( void )
{
	PLAYER_WORK *pw, *w ;
	int i, j ;

	if( Sys->name_ent_flag & 1 ) pw = &player_work[0] ;
	else pw = &player_work[1] ;
	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->jmp_addr = name_entry_move ;
	w->id = 0 ;
	w->type = 0 ;
	w->type0 = 0 ;
	w->ef_w = pw ;
	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->jmp_addr = name_entry_move ;
	w->id = 0 ;
	w->type = 1 ;
	w->type0 = pw->rank.groove ;
	w->ef_w = pw ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = name_entry_move ;
		w->id = 1 ;
		w->type = i ;
		w->type0 = 0 ;
		w->ef_w = pw ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = name_entry_move ;
		w->id = 2 ;
		w->type = i ;
		w->type0 = 0 ;
		w->ef_w = pw ;
	}
	for( j = 1 ; j < 8 ; j ++ ){
		for( i = 0 ; i < 3 ; i ++ ){
			if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
			w->jmp_addr = name_entry_move ;
			w->id = 2 ;
			w->type = i ;
			w->type0 = j ;
			w->ef_w = pw ;
		}
	}
	name_entry_set2() ;
}

/*==============================================================*/
/*			The lights over the name's three letters			*/
/*==============================================================*/
static void name_entry_set2( void )
{
	PLAYER_WORK *pw, *w ;
	Sint8 side ;
	int i ;

	if( Sys->name_ent_flag & 1 ){
		pw = &player_work[0] ;
		side = 1 ;
	} else {
		pw = &player_work[1] ;
		side = 2 ;
	}
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = name_entry_move ;
		w->id = 3 ;
		w->type = i ;
		w->type0 = 0 ;
		w->ef_w = pw ;
		w->pl_type = side ;
	}
}

/*==============================================================*/
/*			A move from v[0] to v[1] over timer0's frames		*/
/*==============================================================*/
static void mdl_pos_set( PLAYER_WORK *ew, VEC3 *v )
{
	ew->pos.x = v[0].x ;
	ew->pos.y = v[0].y ;
	ew->pos.z = v[0].z ;
	ew->spd.x = ( v[1].x - v[0].x ) / ew->timer0 ;
	ew->spd.y = ( v[1].y - v[0].y ) / ew->timer0 ;
	ew->spd.z = ( v[1].z - v[0].z ) / ew->timer0 ;
}

/*==============================================================*/
/*			And a turn										*/
/*==============================================================*/
static void mdl_rot_set( PLAYER_WORK *ew, VEC3 *v )
{
	ew->rot.x = 0.0f ;
	ew->rot.y = v[0].y ;
	ew->rot.z = v[0].z ;
	ew->acc.y = ( v[1].y - v[0].y ) / ew->timer0 ;
	ew->acc.z = ( v[1].z - v[0].z ) / ew->timer0 ;
}

/*==============================================================*/
/*			The move and turn's frame							*/
/*==============================================================*/
static void rate_add( PLAYER_WORK *ew )
{
	ew->pos.x += ew->spd.x ;
	ew->pos.y += ew->spd.y ;
	ew->pos.z += ew->spd.z ;
	ew->rot.y += ew->acc.y ;
	ew->rot.z += ew->acc.z ;
}

/****************************************************************/
/*			A model of the name entry's board, by its kind		*/
/****************************************************************/
static void name_entry_move( PLAYER_WORK *ew )
{
	switch( ew->id ){
	case 0 :
	case 1 :
		entry_mv00( ew ) ;
		break ;
	case 2 :
		entry_mv02( ew ) ;
		break ;
	case 3 :
		entry_mv03( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kinds 0 and 1: the rank, the groove and the rank's	*/
/*			number												*/
/*==============================================================*/
static void entry_mv00( PLAYER_WORK *ew )
{
	PLAYER_WORK *pw = ew->ef_w ;
	Uint16 n ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 120 ;
		ew->draw_type |= OBJ_POS | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_TRNSL ;
		ew->col.a = 1.0f ;
		mdl_pos_set( ew, &over_name_pos[0] ) ;
		mdl_rot_set( ew, &over_name_rot[0] ) ;
		if( !ew->id ){
			n = over_name_no[ew->type + ew->type0] ;
		} else {
			switch( ew->type ){
			case 0 :
				if( pw->pl_disp_rank < 9 ) ew->in_screen = 0 ;
				else n = ( pw->pl_disp_rank + 1 ) / 10 + 90 ;
				break ;
			case 1 :
				n = ( pw->pl_disp_rank + 1 ) % 10 + 100 ;
				break ;
			case 2 :
				if( pw->pl_disp_rank < 3 ) n = pw->pl_disp_rank + 0xfa ;
				else n = 0xfd ;
				break ;
			}
		}
		ew->obj_no = n ;
		ew->obj = cont_head->obj[n] ;
		break ;
	case 1 :
		rate_add( ew ) ;
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			Sys->name_entry_off = 0 ;
		}
		break ;
	case 2 :
		if( pw->pl_r_no_2 == 5 ){
			ew->routine_0 ++ ;
			ew->timer0 = 20 ;
		}
		break ;
	case 3 :
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 100 ;
			ew->acc.x = -1.0f / ew->timer0 ;
			mdl_pos_set( ew, &over_name_pos[1] ) ;
			mdl_rot_set( ew, &over_name_rot[1] ) ;
		}
		break ;
	case 4 :
		rate_add( ew ) ;
		ew->col.a += ew->acc.x ;
		if( -- ew->timer0 <= 0 ){
			Push_work( ew ) ;
		}
		break ;
	}
}

/* each wheel's row's height and side, and its letter's step from the name's */
static Float over_row_y[9] = { 0.0f, -4.0f, -2.0f, 2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f, } ;
static Float over_row_x[9] = { 0.0f, -2.0f, -1.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, } ;
static Sint8 over_row_ofs[9] = { 0, 2, 1, -1, -2, -3, -4, -5, -6, } ;
/* the lights' places */
static VEC3 over_light_pos[3] = {
	{ 0.7063f, -1.4431f, -8.6f }, { 2.6397f, -2.1271f, -8.6f }, { 4.5191f, -2.8112f, -8.6f },
} ;

/*==============================================================*/
/*			Kind 2: a letter of the name (row 0) or of the		*/
/*			wheel round it										*/
/*==============================================================*/
static void entry_mv02( PLAYER_WORK *ew )
{
	PLAYER_WORK *pw = ew->ef_w ;
	Sint32 c ;
	Uint16 n ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 120 ;
		ew->draw_type |= OBJ_POS | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE | OBJ_TRNSL | OBJ_FADE ;
		ew->col.a = 1.0f ;
		mdl_pos_set( ew, &over_letter_pos[ew->type * 3] ) ;
		mdl_rot_set( ew, &over_letter_rot[0] ) ;
		ew->pos.y += over_row_y[ew->type0] ;
		if( !ew->type0 ){
			ew->scale.x = 1.0f ;
			ew->scale.y = 1.0f ;
			ew->scale.z = 1.0f ;
			ew->col.g = 1.0f ;
			ew->col.r = 1.0f ;
			ew->col.b = 0.0f ;
			break ;
		}
		ew->scale.x = 0.7f ;
		ew->scale.y = 0.7f ;
		ew->scale.z = 0.7f ;
		ew->col.r = ew->col.g = ew->col.b = 0.5f ;
		ew->pos.x += over_row_x[ew->type0] ;
		ew->pos.z -= 0.1f ;
		break ;
	case 1 :
		rate_add( ew ) ;
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
		}
		break ;
	case 2 :
		if( pw->pl_r_no_2 == 5 ){
			ew->routine_0 ++ ;
			ew->timer0 = 20 ;
		}
		break ;
	case 3 :
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 100 ;
			ew->acc.x = -1.0f / ew->timer0 ;
			mdl_pos_set( ew, &over_letter_pos[ew->type * 3 + 1] ) ;
			mdl_rot_set( ew, &over_letter_rot[1] ) ;
			ew->pos.y += over_row_y[ew->type0] ;
			if( ew->type0 ){
				ew->pos.x += over_row_x[ew->type0] ;
				ew->pos.z -= 0.1f ;
			}
		}
		break ;
	case 4 :
		rate_add( ew ) ;
		ew->col.a += ew->acc.x ;
		if( -- ew->timer0 <= 0 ){
			Push_work( ew ) ;
			return ;
		}
		break ;
	}
	ew->in_screen = 1 ;
	switch( ew->type0 ){
	case 0 :
		n = over_letter_no[pw->rank.name[ew->type]] ;
		break ;
	default :
		c = pw->rank.name[ew->type] + over_row_ofs[ew->type0] ;
		if( c < 0 ) c += 50 ;
		if( c > 49 ) c -= 50 ;
		n = over_letter_no[c] ;
		break ;
	}
	if( n == 0xff ) ew->in_screen = 0 ;
	if( !ew->type0 && pw->pl_r_no_2 != 5 && pw->pl_r_no_2 == ew->type && !pw->pl_r_no_3 ){
		n = 60 ;
		ew->in_screen = 1 ;
	}
	ew->obj_no = n + 110 ;
	ew->obj = cont_head->obj[n + 110] ;
}

/*==============================================================*/
/*			Kind 3: a light over a letter of the name as it is	*/
/*			entered, which brightens and fades					*/
/*==============================================================*/
static void entry_mv03( PLAYER_WORK *ew )
{
	PLAYER_WORK *pw = ew->ef_w ;
	Uint16 n ;

	switch( ew->routine_0 ){
	case 0 :
		if( Sys->name_ent_flag & ew->pl_type ) break ;
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->draw_type = OBJ_POS | OBJ_ROT_Z | OBJ_FADE ;
		ew->rot.z = -20.0f ;
		ew->pos = over_light_pos[ew->type] ;
		ew->col.r = ew->col.g = ew->col.b = 0.0f ;
		ew->timer0 = 10 ;
		ew->spd.x = 1.0f / ew->timer0 ;
		if( ( n = over_letter_no[pw->rank.name[ew->type]] ) == 0xff ) ew->in_screen = 0 ;
		ew->obj_no = n + 0xb3 ;
		ew->obj = cont_head->obj[( Uint32 )n + 0xb3] ;	/* the sum taken unsigned */
	case 1 :
		ew->col.r += ew->spd.x ;
		ew->col.g += ew->spd.x ;
		ew->col.b += ew->spd.x ;
		if( -- ew->timer0 > 0 ) break ;
		ew->routine_0 ++ ;
		ew->timer0 = 10 ;
		ew->spd.x = -1.0f / ew->timer0 ;
	case 2 :
		if( -- ew->timer0 <= 0 ){
			Push_work( ew ) ;
		}
		break ;
	}
}

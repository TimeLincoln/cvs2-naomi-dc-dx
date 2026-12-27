/* The continue scene: the count while a side may continue, its models (the count's digits, the
   board that carries them, the continuing side's mark), and where the game goes after it. */
#include "system.h"
#include "work.h"
#include "scr.h"

#ifdef CVS2_REV2
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
#endif
#ifdef TARGET_DC
extern void next_stage_set( PLAYER_WORK *w ) ;
extern Sint8 Pl_color_set( int side, int no ) ;	/* a member's colour */
#endif

static void continue_init( void ) ;
static void continue_move( void ) ;
static void continue_exit( void ) ;
static void continue_cont( void ) ;
static void continue_load( void ) ;
static void cont_set_0000( PLAYER_WORK *ew ) ;
static void cont_set_0001( PLAYER_WORK *ew ) ;
static void cont_set_0002( PLAYER_WORK *ew ) ;
static void cont_set_0003( PLAYER_WORK *ew ) ;
static void cont_num_move( PLAYER_WORK *ew ) ;
static int cont_fade_move( PLAYER_WORK *ew ) ;
static void cont_set_0002_sub( PLAYER_WORK *ew ) ;
static void continue_set00( void ) ;
static void continue_set01( PLAYER_WORK *ew ) ;
static void continue_set02( PLAYER_WORK *ew ) ;

static Sint16 cont_cnt ;	/* the frames left before the scene moves on */

/* the models' places and turns: the board's, where it moves to, where it turns to as it goes,
   and the parts' on it */
static VEC3 cont_pos[4] = {
	{ 13.0f, 6.0f, -10.0f }, { 9.5f, 3.0f, -10.0f }, { 9.5f, 3.0f, -10.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static VEC3 cont_rot[4] = {
	{ 0.0f, 34.5f, 20.0f }, { 0.0f, 0.0f, 20.0f }, { 0.0f, -3.0f, 20.0f }, { 0.0f, 0.0f, 0.0f },
} ;

/****************************************************************/
/*			The continue scene, run each frame					*/
/****************************************************************/
void ContinueMainMove( void )
{
	static void ( *continue_main_jmp[5] )( void ) = {
		continue_init, continue_move, continue_exit, continue_cont, continue_load,
	} ;

	continue_main_jmp[Sys->r_no_3]() ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/*==============================================================*/
/*			The start, once the files are in, if a continue is	*/
/*			allowed												*/
/*==============================================================*/
static void continue_init( void )
{
	if( LoadBusyCheck() ) return ;
#ifdef TARGET_DC
	if( !Sys->vs_flag ) Sys->r_no_3 ++ ;
	else Sys->r_no_3 = 2 ;
	Sys->no_attend_flag = 0 ;
#else
	if( conf_cont_enable ){
		if( !Sys->vs_flag ) Sys->r_no_3 ++ ;
		else Sys->r_no_3 = 2 ;
		Sys->no_attend_flag = 0 ;
	} else {
		Sys->r_no_3 = 2 ;
	}
#endif
	if( Sys->r_no_3 != 2 ) continue_set00() ;
}

/*==============================================================*/
/*			The start with the scene's files and set-up, if a	*/
/*			continue is allowed									*/
/*==============================================================*/
static void continue_load( void )
{
	if( LoadBusyCheck() ) return ;
#ifdef TARGET_DC
	if( !Sys->vs_flag ) Sys->r_no_3 = 1 ;
	else Sys->r_no_3 = 2 ;
	Sys->no_attend_flag = 0 ;
#else
	if( conf_cont_enable ){
		if( !Sys->vs_flag ) Sys->r_no_3 = 1 ;
		else Sys->r_no_3 = 2 ;
		Sys->no_attend_flag = 0 ;
	} else {
		Sys->r_no_3 = 2 ;
	}
#endif
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
#ifdef CVS2_REV2
	if( Sys->back_load_flag ){
		memcpy( ( void * )RAM_ADRS( 0x0c860000 ), ( void * )RAM_ADRS( 0x0c560000 ), 0x130000 ) ;
		scene_load( SCENE_RESULT_1 ) ;
		scene_load( SCENE_COMMON ) ;
		scene_load( SCENE_RESULT_2 ) ;
#ifdef TARGET_DC
		if( Sys->easy_continue ) scene_file_req( SCENE_VS ) ;
#endif
	} else {
		scene_file_set( SCENE_RESULT_1 ) ;
		scene_file_set( SCENE_COMMON ) ;
		scene_file_set( SCENE_RESULT_2 ) ;
	}
#else
	scene_file_set( SCENE_RESULT_1 ) ;
	scene_file_set( SCENE_COMMON ) ;
	scene_file_set( SCENE_RESULT_2 ) ;
#endif
	ex_sound_load2() ;
	if( Sys->r_no_3 != 2 ) continue_set00() ;
}

/*==============================================================*/
/*			The count, from the side still in its continue		*/
/*==============================================================*/
static void continue_move( void )
{
	int pno ;

	if( !Sys->cont_condition ){
		Sys->r_no_3 ++ ;
		cont_cnt = 80 ;
		Sys->name_entry_off = 1 ;
		Sys->no_attend_flag = 1 ;
	} else if( Sys->cont_condition == 3 ){
		if( player_work[0].pl_cnt0 > player_work[1].pl_cnt0 ) pno = 0 ;
		else pno = 1 ;
	} else {
		pno = Sys->cont_condition - 1 ;
	}
	if( Sys->sanka_flag ){
		Sys->r_no_3 = 3 ;
		cont_cnt = 80 ;
		CpSnd_sl_vo_Req( 7, 8, 0 ) ;
		sdStreamStopN() ;
	}
	if( Sys->cont_condition ){
		if( ( Sys->continue_timer = player_work[pno].pl_cnt0 - 1 ) <= 0 ) Sys->continue_timer = 0 ;
	}
}

/*==============================================================*/
/*			No one continued: on to the game over				*/
/*==============================================================*/
static void continue_exit( void )
{
	cont_cnt -- ;
	if( cont_cnt <= 0 ){
		Sys->r_no_2 = 5 ;
		Sys->r_no_3 = 1 ;
		Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
		Sys->no_attend_flag = 1 ;
		Sys->name_entry_off = 1 ;
	}
}

/*==============================================================*/
/*			A side continued: start again						*/
/*==============================================================*/
#ifdef TARGET_DC
static void continue_cont( void )
{
	int side, i ;

	cont_cnt -- ;
	if( cont_cnt > 0 ) return ;
	if( !Sys->easy_continue ){
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->name_entry_off = 0 ;
	} else if( !( Sys->entry_buff & Sys->sanka_flag ) ){
		/* nobody joins in: the same */
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->name_entry_off = 0 ;
	} else {
		/* the other side joins in: back to the select */
		Sys->r_no_2 = 2 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->name_entry_off = 0 ;
		Sys->slow_busy_flag = 0 ;
		Sys->akebono_timer = 0 ;
		Sys->here_busy_flag = 0 ;
		Sys->here_r_no = 0 ;
		Sys->game_play_time = 0 ;
		Sys->cpu_here_flag = 0 ;
		Sys->boss_mode_flag = 0 ;
		player_work[0].team_order[0] = 0 ;
		player_work[0].team_order[1] = 1 ;
		player_work[0].team_order[2] = 2 ;
		player_work[1].team_order[0] = 0 ;
		player_work[1].team_order[1] = 1 ;
		player_work[1].team_order[2] = 2 ;
		player_work[0].team_no = 0 ;
		player_work[1].team_no = 0 ;
		Sys->entry_flag |= Sys->sanka_flag ;
		Sys->sanka_flag = 0 ;
		Sys->here_busy_flag = 0 ;
		if( Sys->cs_mode_flag == HOME_ARCADE ) Sys->nando1 = Sys->nando0 ;
		if( Sys->entry_flag == 3 ) return ;
		side = Sys->entry_flag & 1 ? 1 : 0 ;
		next_stage_set( &player_work[1 - side] ) ;
		for( i = 0 ; i < 3 ; i ++ ) player_work[side].team_color[i] = -1 ;
		for( i = 0 ; i < 3 ; i ++ ) player_work[side].team_color[i] = Pl_color_set( side, i ) ;
		if( Sys->cpu_here_flag || player_work[1 - side].my_stage_num >= 5 ) load_req_player_face( 3 - Sys->entry_flag ) ;
	}
}
#else
static void continue_cont( void )
{
	cont_cnt -- ;
	if( cont_cnt <= 0 ){
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->name_entry_off = 0 ;
	}
}
#endif

/****************************************************************/
/*			A continue model's frame, by its kind				*/
/****************************************************************/
static void cont_set_move( PLAYER_WORK *ew )
{
	static void ( *cont_move_jp[4] )( PLAYER_WORK *ew ) = {
		cont_set_0000, cont_set_0001, cont_set_0002, cont_set_0003,
	} ;

	/* an effect's bytes: id its routine (cont_move_jp), type its number */
	cont_move_jp[ew->id]( ew ) ;
}

/* the digits' models, and the frames of the count each stands for (a count is 120 frames) */
static Sint32 cont_digit_no[3] = { 31, 21, 11, } ;
static Float cont_digit_spd[3] = { 0.12f, 1.2f, 12.0f, } ;

/*==============================================================*/
/*			The side whose count is shown						*/
/*==============================================================*/
static Sint8 cont_player_id_return( PLAYER_WORK *ew )
{
	Uint8 side ;

	if( !Sys->cont_condition ) return ew->pl_type ;
	if( Sys->cont_condition == 3 ){
		if( player_work[0].pl_cnt0 > player_work[1].pl_cnt0 ) side = 0 ;
		else side = 1 ;
	} else {
		side = Sys->cont_condition - 1 ;
	}
	return side ;
}

/*==============================================================*/
/*			Kind 0: the count's number, with the narrator's		*/
/*			lines												*/
/*==============================================================*/
static void cont_set_0000( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		ew->pl_type = cont_player_id_return( ew ) ;
		if( player_work[ew->pl_type].pl_cnt1 == 120 ){
			switch( player_work[ew->pl_type].pl_cnt0 ){
			case 0 :
				CpSnd_sl_vo_Req( 4, 8, 0 ) ;
				break ;
			case 2 :
				CpSnd_sl_vo_Req( 3, 8, 0 ) ;
				break ;
			case 3 :
				CpSnd_sl_vo_Req( 2, 8, 0 ) ;
				break ;
			case 6 :
				CpSnd_sl_vo_Req( 1, 8, 0 ) ;
				break ;
			}
		}
		if( Sys->r_no_3 >= 2 ){
			if( Sys->r_no_3 == 2 ){
				ew->routine_0 ++ ;
			} else if( Sys->sanka_flag - 1 == ew->pl_type ){
				ew->routine_0 = 4 ;
				ew->timer0 = 10 ;
				continue_set01( ew ) ;
			} else {
				ew->routine_0 = 2 ;
			}
		}
		if( player_work[ew->pl_type].pl_cnt0 <= 0 ) ew->rate_y = ew->rate_x ;
		else ew->rate_y = ew->rate_x + player_work[ew->pl_type].pl_cnt0 - 1 ;
		ew->obj_no = ew->rate_y ;
		ew->obj = cont_head->obj[( Sint16 )ew->rate_y] ;
		break ;
	case 2 :
		if( cont_fade_move( ew ) ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	case 4 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 1: the board, moving in						*/
/*==============================================================*/
static void cont_set_0001( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
	case 1 :
		ew->pl_type = cont_player_id_return( ew ) ;
		if( Sys->r_no_3 >= 2 ){
			if( Sys->r_no_3 != 2 && Sys->sanka_flag - 1 == ew->pl_type ){
				ew->routine_0 = 4 ;
				ew->timer0 = 80 ;
				continue_set02( ew ) ;
			} else {
				ew->routine_0 = 2 ;
			}
		} else {
			cont_num_move( ew ) ;
		}
		break ;
	case 2 :
		if( cont_fade_move( ew ) ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	case 4 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 2: a digit of the count's frames				*/
/*==============================================================*/
static void cont_set_0002( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
	case 1 :
		ew->pl_type = cont_player_id_return( ew ) ;
		if( Sys->r_no_3 >= 2 ){
			if( Sys->r_no_3 == 2 ) goto fade ;	/* at 2, faded out as the side not chosen */
			if( Sys->sanka_flag - 1 == ew->pl_type ){
				ew->routine_0 = 4 ;
				ew->timer0 = 80 ;
				continue_set01( ew ) ;
			} else {
			fade :
				ew->routine_0 = 2 ;
				ew->obj_no = ew->rate_x ;
				ew->obj = cont_head->obj[( Sint16 )ew->rate_x] ;
			}
		} else {
			cont_set_0002_sub( ew ) ;
		}
		break ;
	case 2 :
		if( cont_fade_move( ew ) ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	case 4 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: the continuing side's mark, fading out		*/
/*==============================================================*/
static void cont_set_0003( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 10 ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 > 0 ) break ;
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = 1.0f ;
		ew->timer0 = 20 ;
		ew->spd.x = 1.0f / ew->timer0 ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->col.a = ew->col.a - ew->spd.x ;
		}
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The board's move in, over 400 frames				*/
/*==============================================================*/
static void cont_num_move( PLAYER_WORK *ew )
{
	switch( ew->routine_3 ){
	case 0 :
		ew->routine_3 ++ ;
		ew->timer0 = 400 ;
		ew->spd.x = ( cont_pos[1].x - ew->pos.x ) / ew->timer0 ;
		ew->spd.y = ( cont_pos[1].y - ew->pos.y ) / ew->timer0 ;
		ew->spd.z = ( cont_pos[1].z - ew->pos.z ) / ew->timer0 ;
		ew->acc.y = ( cont_rot[1].y - ew->rot.y ) / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_3 ++ ;
			break ;
		}
		ew->pos.x = ew->pos.x + ew->spd.x ;
		ew->pos.y = ew->pos.y + ew->spd.y ;
		ew->pos.z = ew->pos.z + ew->spd.z ;
		ew->rot.y = ew->rot.y + ew->acc.y ;
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			A model turning away as it fades out, over 80		*/
/*			frames: 1 once it has gone							*/
/*==============================================================*/
static int cont_fade_move( PLAYER_WORK *ew )
{
	int ret = 0 ;

	switch( ew->routine_2 ){
	case 0 :
		ew->routine_2 ++ ;
		ew->timer0 = 80 ;
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = 1.0f ;
		ew->spd.y = ( cont_rot[2].y - ew->rot.y ) / ew->timer0 ;
		ew->acc.x = 1.0f / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_2 ++ ;
			ret = 1 ;
			ew->col.a = 0.0f ;
		} else {
			ew->rot.y = ew->rot.y + ew->spd.y ;
			ew->col.a = ew->col.a - ew->acc.x ;
		}
		break ;
	case 2 :
		ret = 1 ;
		break ;
	}
	return ret ;
}

/*==============================================================*/
/*			A digit's model, from the side's count				*/
/*==============================================================*/
static void cont_set_0002_sub( PLAYER_WORK *ew )
{
	Float t ;
	Sint16 n ;

	ew->pl_type = cont_player_id_return( ew ) ;
	t = player_work[ew->pl_type].pl_cnt1 / ew->acc.x ;
	n = ( Sint16 )t % 10 ;
	ew->rate_y = ew->rate_x + n ;
	ew->obj_no = ew->rate_y ;
	ew->obj = cont_head->obj[( Sint16 )ew->rate_y] ;
}

/*==============================================================*/
/*			The background's frame: nothing						*/
/*==============================================================*/
static void fade_screen( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			The continue's models: the board, the count's		*/
/*			number and its three digits on it, and the			*/
/*			background											*/
/*==============================================================*/
static void continue_set00( void )
{
	PLAYER_WORK *bw, *w ;
	Sint8 i ;

	CpSnd_sl_vo_Req( 0, 8, 0 ) ;
	if( ( bw = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	bw->jmp_addr = cont_set_move ;
	bw->in_screen = 0 ;
	bw->id = 1 ;
	bw->type = 0 ;
	bw->routine_3 = bw->routine_2 = 0 ;
	bw->pos = cont_pos[0] ;
	bw->rot = cont_rot[0] ;
	bw->rate_y = bw->rate_x = 0 ;
	bw->obj_no = bw->rate_x ;
	bw->obj = cont_head->obj[( Sint16 )bw->rate_x] ;
	bw->timer1 = bw->timer0 = 0 ;
	bw->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = cont_set_move ;
	w->in_screen = 0 ;
	w->id = 0 ;
	w->type = 0 ;
	w->routine_3 = w->routine_2 = 0 ;
	w->pos = cont_pos[3] ;
	w->rot = cont_rot[3] ;
	w->rate_y = w->rate_x = 1 ;
	w->obj_no = w->rate_x ;
	w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
	w->timer1 = w->timer0 = 0 ;
	w->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_BASE_MTX ;
	w->base_mtx = &bw->obj_mtx ;
	w->master_add = bw ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = cont_set_move ;
		w->in_screen = 0 ;
		w->id = 2 ;
		w->type = i ;
		w->acc.x = cont_digit_spd[i] ;
		w->routine_3 = w->routine_2 = 0 ;
		w->pos = cont_pos[3] ;
		w->rot = cont_rot[3] ;
		w->rate_y = w->rate_x = cont_digit_no[i] ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
		if( 0 ) w->obj = cont_head->obj[( Sint16 )w->rate_x] ;	/* left out of the build */
		w->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_BASE_MTX ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->base_mtx = &bw->obj_mtx ;
		w->master_add = bw ;
	}
	continue_fade() ;
#ifdef TARGET_DC
	bgm_load( BGM_CONT ) ;
#else
	bgm_req( BGM_CONT ) ;
#endif
}

/*==============================================================*/
/*			Kind 3 over a model: its number's mark				*/
/*==============================================================*/
static void continue_set01( PLAYER_WORK *ew )
{
	PLAYER_WORK *bw, *w ;

	bw = ew->master_add ;
	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = cont_set_move ;
	w->in_screen = 0 ;
	w->id = 3 ;
	w->pos = cont_pos[3] ;
	w->rot = cont_rot[3] ;
	w->rate_y = w->rate_x = ew->rate_y + 40 ;
	w->obj_no = w->rate_x ;
	w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
	w->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_BASE_MTX ;
	w->timer1 = w->timer0 = 0 ;
	w->base_mtx = &bw->obj_mtx ;
	w->master_add = bw ;
}

/*==============================================================*/
/*			Kind 3 on the board: the continue's mark			*/
/*==============================================================*/
static void continue_set02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = cont_set_move ;
	w->in_screen = 0 ;
	w->id = 3 ;
	w->pos = cont_pos[3] ;
	w->rot = cont_rot[3] ;
	w->rate_y = w->rate_x = 254 ;
	w->obj_no = w->rate_x ;
	w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
	w->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_BASE_MTX ;
	w->timer1 = w->timer0 = 0 ;
	w->base_mtx = &ew->obj_mtx ;
	w->master_add = ew ;
}

/*==============================================================*/
/*			The background, a dark plane behind					*/
/*==============================================================*/
void continue_fade( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = fade_screen ;
	w->in_screen = 1 ;
	w->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE | OBJ_BOX_R ;
	w->pos.z = -12.0f ;
	w->col.a = 0.5f ;
	w->col.r = 0.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
}

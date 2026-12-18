/* The options' page of each side's settings: ten choices, a pair for each of five settings, then
   the defaults and leave; its works, run by ex_mode_move. */
#include "dc.h"
#include "scr.h"
#include "key.h"

void extra_option_move( void ) ;
static void restore_extra_option( void ) ;
static void restore_extra_option2( void ) ;
static Sint8 exop_gurad_sub( Sint8 val ) ;
static Sint8 exop_gc_sub( Sint8 val ) ;
static Sint8 exop_gauge_sub( Sint8 val ) ;
static void ex_mode_move( PLAYER_WORK *w ) ;
static void ex_model_000( PLAYER_WORK *w ) ;
static void ex_model_001( PLAYER_WORK *w ) ;
static void ex_model_002( PLAYER_WORK *w ) ;
static void ex_model_003( PLAYER_WORK *w ) ;
static void ex_model_004_sub( PLAYER_WORK *w ) ;
static void ex_model_004( PLAYER_WORK *w ) ;
static void ex_model_005_sub( PLAYER_WORK *w ) ;
static void ex_model_005( PLAYER_WORK *w ) ;
static void extra_op_set00( void ) ;

/* each choice's count */
static Sint8 opt_side_max[12] = { 3, 3, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1 } ;

static Sint8 opt_side_w[10] ;	/* the settings as edited: each one's choice */

void extra_option_move( void )
{
	Uint16 sw ;

	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_SIDE ) ;
		scene_file_set( SCENE_COMMON ) ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_6 ++ ;
		Sys->cnt_4 = 20 ;
		Sys->cnt_3 = 0 ;
		Sys->cnt_1 = 0 ;
		option_set_common() ;
		extra_op_set00() ;
		opt_side_w[0] = exop_gauge_sub( CS_Option_Work.vital_mode_1p ) ;
		opt_side_w[1] = exop_gauge_sub( CS_Option_Work.vital_mode_2p ) ;
		opt_side_w[2] = exop_gurad_sub( CS_Option_Work.dummy_guard_1p ) ;
		opt_side_w[3] = exop_gurad_sub( CS_Option_Work.dummy_guard_2p ) ;
		opt_side_w[4] = CS_Option_Work.gauge_mode_1p ;
		opt_side_w[5] = CS_Option_Work.gauge_mode_2p ;
		opt_side_w[6] = exop_gc_sub( CS_Option_Work.guard_gauge_mode_1p ) ;
		opt_side_w[7] = exop_gc_sub( CS_Option_Work.guard_gauge_mode_2p ) ;
		opt_side_w[8] = CS_Option_Work.same_char ;
		opt_side_w[9] = CS_Option_Work.exop_pit_on ;
		screen_fade_set( -1, Sys->cnt_4, SCREEN_FADE_IN ) ;
		break ;
	case 2:
		Sys->cnt_4 -- ;
		if( Sys->cnt_4 > 0 ) break ;
		Sys->r_no_6 ++ ;
		break ;
	case 3:
		if( shot_ok_ck_no_snd() ){
			if( Sys->cnt_2 == 11 ){
				cs_snd_ok( 0 ) ;
				restore_extra_option() ;
				Sys->r_no_6 = 4 ;
				break ;
			}
			if( Sys->cnt_2 == 10 ){
				cs_snd_ok( 0 ) ;
				opt_side_w[0] = option_def.vital_mode_1p ;
				opt_side_w[1] = option_def.vital_mode_2p ;
				opt_side_w[2] = option_def.dummy_guard_1p ;
				opt_side_w[3] = option_def.dummy_guard_2p ;
				opt_side_w[4] = option_def.gauge_mode_1p ;
				opt_side_w[5] = option_def.gauge_mode_2p ;
				opt_side_w[6] = option_def.guard_gauge_mode_1p ;
				opt_side_w[7] = option_def.guard_gauge_mode_2p ;
				opt_side_w[8] = option_def.same_char ;
				opt_side_w[9] = option_def.exop_pit_on ;
				restore_extra_option() ;
				break ;
			}
		}
		if( !Sys->cnt_0 ){
			if( shot_ng_ck_no_snd() ){
				if( Sys->cnt_2 != 11 ){
					Sys->cnt_0 = 8 ;
					cs_snd_can( 0 ) ;
					Sys->cnt_2 = 11 ;
					break ;
				}
			}
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_0 = 8 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ) Sys->cnt_2 -- ;
				if( sw & KEY_DOWN ) Sys->cnt_2 ++ ;
				Sys->cnt_2 = ( Sys->cnt_2 + 12 ) % 12 ;
			} else if( Sys->cnt_2 < 10 ){
				if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
					cs_snd_cur2( 0 ) ;
					if( sw & KEY_LEFT ){
						Sys->cnt_1 = 1 ;
						opt_side_w[Sys->cnt_2] -- ;
					} else if( sw & KEY_RIGHT ){
						Sys->cnt_1 = 2 ;
						opt_side_w[Sys->cnt_2] ++ ;
					}
					opt_side_w[Sys->cnt_2] = ( opt_side_w[Sys->cnt_2] + opt_side_max[Sys->cnt_2] ) % opt_side_max[Sys->cnt_2] ;
					restore_extra_option() ;
				} else Sys->cnt_1 = 0 ;
			}
		} else Sys->cnt_0 -- ;
		break ;
	case 4:
		Sys->r_no_6 ++ ;
		Sys->cnt_4 = 21 ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		restore_extra_option() ;
		break ;
	case 5:
		Sys->cnt_4 -- ;
		if( Sys->cnt_4 > 0 ) break ;
		option_menu_return() ;
		break ;
	}
}

/* the choices kept in CS_Option_Work, as the settings' own values */
static void restore_extra_option( void )
{
	CS_Option_Work.vital_mode_1p = opt_side_w[0] ;
	CS_Option_Work.vital_mode_2p = opt_side_w[1] ;
	CS_Option_Work.dummy_guard_1p = opt_side_w[2] ;
	CS_Option_Work.dummy_guard_2p = opt_side_w[3] ;
	CS_Option_Work.gauge_mode_1p = opt_side_w[4] ;
	CS_Option_Work.gauge_mode_2p = opt_side_w[5] ;
	CS_Option_Work.guard_gauge_mode_1p = opt_side_w[6] ;
	CS_Option_Work.guard_gauge_mode_2p = opt_side_w[7] ;
	CS_Option_Work.same_char = opt_side_w[8] ;
	CS_Option_Work.exop_pit_on = opt_side_w[9] ;
	restore_extra_option2() ;
}

/* a choice in CS_Option_Work as the setting's value */
static void restore_extra_option2( void )
{
	static Sint8 val_46[5] = { 0, 1, 4, 6, 13 } ;
	static Sint8 val_44[3] = { 0, 2, 3 } ;
	static Sint8 val_4a[3] = { 0, 2, 3 } ;

	CS_Option_Work.dummy_guard_1p = val_46[CS_Option_Work.dummy_guard_1p] ;
	CS_Option_Work.dummy_guard_2p = val_46[CS_Option_Work.dummy_guard_2p] ;
	CS_Option_Work.vital_mode_1p = val_44[CS_Option_Work.vital_mode_1p] ;
	CS_Option_Work.vital_mode_2p = val_44[CS_Option_Work.vital_mode_2p] ;
	CS_Option_Work.guard_gauge_mode_1p = val_4a[CS_Option_Work.guard_gauge_mode_1p] ;
	CS_Option_Work.guard_gauge_mode_2p = val_4a[CS_Option_Work.guard_gauge_mode_2p] ;
}

/* a setting's value as its choice */
static Sint8 exop_gurad_sub( Sint8 val )
{
	switch( val ){
	case 0:
		val = 0 ;
		break ;
	case 1:
		val = 1 ;
		break ;
	case 4:
		val = 2 ;
		break ;
	case 6:
		val = 3 ;
		break ;
	case 13:
		val = 4 ;
		break ;
	}
	return val ;
}

static Sint8 exop_gc_sub( Sint8 val )
{
	switch( val ){
	case 0:
		val = 0 ;
		break ;
	case 2:
		val = 1 ;
		break ;
	case 3:
		val = 2 ;
		break ;
	}
	return val ;
}

static Sint8 exop_gauge_sub( Sint8 val )
{
	switch( val ){
	case 0:
		val = 0 ;
		break ;
	case 2:
		val = 1 ;
		break ;
	case 3:
		val = 2 ;
		break ;
	}
	return val ;
}

static void ex_mode_move( PLAYER_WORK *w )
{
	static void ( *opt_side_obj_jmp[] )( PLAYER_WORK *w ) = {
		ex_model_000, ex_model_001, ex_model_002, ex_model_003, ex_model_004, ex_model_005,
	} ;

	opt_side_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* the panel */
static void ex_model_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		op_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor: it moves to its row after six frames */
static void ex_model_001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		w->pos.y = -( Sys->cnt_2 * 80.2f ) ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = -( Sys->cnt_2 * 80.2f ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor's mark: it turns in to its row, then spins there */
static void ex_model_002( PLAYER_WORK *w )
{
	static Float pos_y[12] = {
		411.0f, 338.0f, 263.0f, 184.0f, 110.0f, 32.0f, -42.0f, -116.0f, -197.0f, -272.0f, -346.0f, -423.0f,
	} ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = -750.0f ;
		w->spd.y = pos_y[Sys->cnt_2] ;
		w->spd.z = -880.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.x = -750.0f ;
			w->pos.z = -880.0f ;
		} else {
			w->rot.x = w->rot.x - w->acc.x ;
			w->rot.y = w->rot.y - w->acc.y ;
			w->pos.x = w->pos.x + w->spd.x ;
			w->pos.y = w->pos.y + w->spd.y ;
			w->pos.z = w->pos.z + w->spd.z ;
		}
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = pos_y[Sys->cnt_2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a setting's name, lit while the cursor is on it */
static void ex_model_003( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a setting's choice: its model and colour */
static void ex_model_004_sub( PLAYER_WORK *w )
{
	static Sint8 opt_side_model[10][5] = {
		{ 17, 18, 19, 0, 0 }, { 17, 18, 19, 0, 0 }, { 17, 20, 28, 29, 30 }, { 17, 20, 28, 29, 30 },
		{ 17, 21, 18, 22, 0 }, { 17, 21, 18, 22, 0 }, { 17, 19, 31, 0, 0 }, { 17, 19, 31, 0, 0 },
		{ 23, 24, 0, 0, 0 }, { 24, 23, 0, 0, 0 },
	} ;

	if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[6] ;
	else w->col = op_argb_tbl[8] ;
	w->rate_x = opt_side_model[MENU_WK( w )->item][opt_side_w[MENU_WK( w )->no]] ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
}

/* a setting's choice, on its row */
static void ex_model_004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->sub = Sys->cnt_2 ;
		w->routine_1 = 0 ;
		w->pos.y = -( MENU_WK( w )->no * 80 ) ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->sub != ( Uint8 )Sys->cnt_2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = Sys->cnt_2 ;
			break ;
		}
		ex_model_004_sub( w ) ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		ex_model_004_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* an arrow: beside the cursor, while it is on the settings */
static void ex_model_005_sub( PLAYER_WORK *w )
{
	PLAYER_WORK *cur_w ;
	Float row ;	/* the cursor's row, 0 to 10 */

	cur_w = w->master_add ;
	if( cur_w->pos.y <= -802.0f ) w->in_screen = 0 ;
	else {
		w->in_screen = 1 ;
		row = cur_w->pos.y / -80.2f ;
		w->pos.y = -( row * 80.0f ) ;
		w->pos.x = 0.0f ;
	}
}

/* the arrows: one lit for six frames as its way is pressed */
static void ex_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = 0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		switch( Sys->cnt_1 ){
		case 1:
			if( !MENU_WK( w )->item ) w->timer0 = 6 ;
			break ;
		case 2:
			if( MENU_WK( w )->item ) w->timer0 = 6 ;
			break ;
		}
		if( w->timer0 ){
			w->timer0 -- ;
			w->col = op_argb_tbl[6] ;
		} else w->col = op_argb_tbl[10] ;
		ex_model_005_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void extra_op_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} side_tbl[2] = { { 1, 2, 2 }, { 0, 1, 1 } } ;
	/* the names: the model and the row */
	static struct {
		Sint32	model;
		Sint8	no;
	} side_name_tbl[12] = {
		{ 5, 0 }, { 6, 1 }, { 7, 2 }, { 8, 3 }, { 9, 4 }, { 10, 5 }, { 11, 6 }, { 12, 7 }, { 13, 8 },
		{ 14, 9 }, { 15, 10 }, { 16, 11 },
	} ;
	/* the choices: the model and the row */
	static struct {
		Sint32	model;
		Sint8	no;
	} side_val_tbl[10] = {
		{ 17, 0 }, { 17, 1 }, { 17, 2 }, { 17, 3 }, { 17, 4 }, { 17, 5 }, { 17, 6 }, { 17, 7 }, { 23, 8 },
		{ 24, 9 },
	} ;
	PLAYER_WORK *w, *cur_w ;
	int i ;
	int j ;

	for( i = 0 ; i < sizeof( side_tbl ) / sizeof( side_tbl[0] ) ; i ++ ){
		if( ( cur_w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		cur_w->jmp_addr = ex_mode_move ;
		cur_w->draw_type = OBJ_POS ;
		cur_w->in_screen = 0 ;
		cur_w->rate_x = side_tbl[i].model ;
		cur_w->obj_no = cur_w->rate_x ;
		cur_w->obj = scene_head->obj[( Sint16 )cur_w->rate_x] ;
		MENU_WK( cur_w )->type = side_tbl[i].kind ;
		cur_w->pos = op_p3_tbl[0] ;
		cur_w->rot = op_p3_tbl[1] ;
		cur_w->col = op_argb_tbl[side_tbl[i].col] ;
		if( cur_w->col.r != 1.0f || cur_w->col.g != 1.0f || cur_w->col.b != 1.0f ) cur_w->draw_type |= OBJ_FADE ;
		if( cur_w->col.a != 1.0f ) cur_w->draw_type |= OBJ_TRNSL ;
		cur_w->timer0 = 0 ;
		cur_w->timer1 = 0 ;
		MENU_WK( cur_w )->item = 0 ;
	}
	for( i = 0 ; i < sizeof( side_name_tbl ) / sizeof( side_name_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = ex_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = side_name_tbl[i].model ;
		MENU_WK( w )->item = side_name_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 3 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < sizeof( side_val_tbl ) / sizeof( side_val_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = ex_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = side_val_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->item = side_val_tbl[i].no ;
		MENU_WK( w )->type = 4 ;
		MENU_WK( w )->no = i ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( j = 0 ; j < 2 ; j ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = ex_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = j + 25 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 5 ;
		MENU_WK( w )->item = j ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[7] ;
		w->master_add = cur_w ;
	}
	option_bg_set( 27 ) ;
}

/* The options' screen position page: the picture moved by up to ten steps each way, with the
   defaults and leave; its works, run by adj_mode_move. */
#include "dc.h"
#include "scr.h"
#include "key.h"

extern void AdjustScreen( void ) ;

void display_adjust_move( void ) ;
static void restore_display_adjust( void ) ;
static void adj_mode_move( PLAYER_WORK *w ) ;
static void adj_model_000( PLAYER_WORK *w ) ;
static void adj_model_001( PLAYER_WORK *w ) ;
static void adj_model_002( PLAYER_WORK *w ) ;
static void adj_model_003( PLAYER_WORK *w ) ;
static void adj_model_004( PLAYER_WORK *w ) ;
static void adj_model_005( PLAYER_WORK *w ) ;
static void adj_model_006( PLAYER_WORK *w ) ;
static void adj_model_007( PLAYER_WORK *w ) ;
static void display_set00( void ) ;
static void display_set01( PLAYER_WORK *w ) ;

static Sint8 display_adjust_buff[2] ;	/* the position being set, x and y, -10 to 10 */
static Sint8 opt_adj_old[2] ;	/* and as the page opened */

void display_adjust_move( void )
{
	Uint16 sw ;

	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_ADJ ) ;
		scene_file_set( SCENE_COMMON ) ;
		display_adjust_buff[0] = CS_Option_Work.adjust_x ;
		display_adjust_buff[1] = CS_Option_Work.adjust_y ;
		opt_adj_old[0] = display_adjust_buff[0] ;
		opt_adj_old[1] = display_adjust_buff[1] ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_6 ++ ;
		Sys->cnt_3 = 0 ;
		option_set_common() ;
		display_set00() ;
		Sys->cnt_0 = 20 ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		break ;
	case 2:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_6 ++ ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_0 = 0 ;
		break ;
	case 3:
		if( shot_ok_ck_no_snd() ){
			switch( Sys->cnt_2 ){
			case 1:
				cs_snd_ok( 0 ) ;
				Sys->cnt_2 = 0 ;
				break ;
			case 0:
				cs_snd_ok( 0 ) ;
				Sys->cnt_2 = 1 ;
				break ;
			case 3:
				cs_snd_ok( 0 ) ;
				Sys->r_no_6 = 4 ;
				restore_display_adjust() ;
				break ;
			case 2:
				cs_snd_ok( 0 ) ;
				display_adjust_buff[0] = option_def.adjust_x ;
				display_adjust_buff[1] = option_def.adjust_y ;
				restore_display_adjust() ;
				break ;
			}
			break ;
		}
		sw = op_swdata() ;
		if( Sys->cnt_2 == 1 ){
			if( shot_ng_ck_no_snd() ){
				cs_snd_can( 0 ) ;
				display_adjust_buff[0] = opt_adj_old[0] ;
				display_adjust_buff[1] = opt_adj_old[1] ;
				restore_display_adjust() ;
				break ;
			}
			if( !( sw & ( KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT ) ) ) break ;
			if( sw & KEY_RIGHT && display_adjust_buff[0] < 10 ) display_adjust_buff[0] ++ ;
			if( sw & KEY_LEFT && display_adjust_buff[0] > -10 ) display_adjust_buff[0] -- ;
			if( sw & KEY_UP && display_adjust_buff[1] > -10 ) display_adjust_buff[1] -- ;
			if( sw & KEY_DOWN && display_adjust_buff[1] < 10 ) display_adjust_buff[1] ++ ;
			restore_display_adjust() ;
		} else if( !Sys->cnt_0 ){
			if( shot_ng_ck_no_snd() ){
				switch( Sys->cnt_2 ){
				case 0:
				case 2:
					Sys->cnt_0 = 8 ;
					cs_snd_can( 0 ) ;
					Sys->cnt_2 = 3 ;
					break ;
				}
			} else if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_0 = 8 ;
				cs_snd_cur( 0 ) ;
				switch( Sys->cnt_2 ){
				case 0:
					if( sw & KEY_UP ) Sys->cnt_2 = 3 ;
					else Sys->cnt_2 = 2 ;
					break ;
				case 2:
					if( sw & KEY_UP ) Sys->cnt_2 = 0 ;
					else Sys->cnt_2 = 3 ;
					break ;
				case 3:
					if( sw & KEY_UP ) Sys->cnt_2 = 2 ;
					else Sys->cnt_2 = 0 ;
					break ;
				}
			}
		} else Sys->cnt_0 -- ;
		break ;
	case 4:
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 21 ;
		restore_display_adjust() ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 5:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		option_menu_return() ;
		AdjustScreen() ;
		break ;
	}
}

/* the position into the options */
static void restore_display_adjust( void )
{
	CS_Option_Work.adjust_x = display_adjust_buff[0] ;
	CS_Option_Work.adjust_y = display_adjust_buff[1] ;
}

static void adj_mode_move( PLAYER_WORK *w )
{
	static void ( *opt_adj_obj_jmp[] )( PLAYER_WORK *w ) = {
		adj_model_000, adj_model_001, adj_model_002, adj_model_003, adj_model_004, adj_model_005,
		adj_model_006, adj_model_007,
	} ;

	opt_adj_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* the cursor: it moves to its row after six frames */
static void adj_model_000( PLAYER_WORK *w )
{
	static Float pos_y[4] = { 0.0f, 0.0f, -742.0f, -864.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
		w->col = op_argb_tbl[1] ;
		w->pos.y = pos_y[Sys->cnt_2] ;
		w->pos.z = -938.0f ;
		MENU_WK( w )->no = Sys->cnt_2 ;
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
		w->pos.y = pos_y[Sys->cnt_2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor's mark: it turns in to its row, then spins there */
static void adj_model_001( PLAYER_WORK *w )
{
	static Float pos[4][2] = {
		{ -420.0f, 400.0f }, { -420.0f, 400.0f }, { -420.0f, -296.0f }, { -220.0f, -412.0f },
	} ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y | OBJ_FADE ;
		w->col = op_argb_tbl[2] ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = pos[Sys->cnt_2][0] ;
		w->spd.y = pos[Sys->cnt_2][1] ;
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
		w->pos.x = pos[Sys->cnt_2][0] ;
		w->pos.y = pos[Sys->cnt_2][1] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* an arrow beside the picture (unk_00: up, down, left, right): lit while the position is set, it
   jumps out and back as its key moves the picture */
static void adj_model_002( PLAYER_WORK *w )
{
	static Float move[4][2] = { { 0.0f, 120.0f }, { 0.0f, -120.0f }, { -120.0f, 0.0f }, { 120.0f, 0.0f } } ;
	Uint16 sw ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_TRNSL | OBJ_FADE ;
		w->col = op_argb_tbl[0] ;
		w->pos = op_p3_tbl[3] ;
		w->timer0 = 0 ;
		w->acc.x = move[MENU_WK( w )->no][0] / 30.0f ;
		w->acc.y = move[MENU_WK( w )->no][1] / 30.0f ;
		w->acc.z = 1.0f / 30.0f ;
		w->spd.x = move[MENU_WK( w )->no][0] / 30.0f ;
		w->spd.y = move[MENU_WK( w )->no][1] / 30.0f ;
		w->spd.z = 1.0f / 30.0f ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( Sys->cnt_2 == 1 ){
			w->col = op_argb_tbl[1] ;
			sw = op_swdata() ;
			if( sw & KEY_UP && MENU_WK( w )->no == 0 ) w->routine_0 = 2 ;
			if( sw & KEY_DOWN && MENU_WK( w )->no == 1 ) w->routine_0 = 2 ;
			if( sw & KEY_LEFT && MENU_WK( w )->no == 2 ) w->routine_0 = 2 ;
			if( sw & KEY_RIGHT && MENU_WK( w )->no == 3 ) w->routine_0 = 2 ;
		} else {
			w->routine_1 = 0 ;
			w->col = op_argb_tbl[0] ;
		}
		break ;
	case 2:
		w->routine_0 = 1 ;
		switch( MENU_WK( w )->no ){
		case 0:
			if( display_adjust_buff[1] <= -10 ) return ;
			break ;
		case 1:
			if( display_adjust_buff[1] >= 10 ) return ;
			break ;
		case 2:
			if( display_adjust_buff[0] <= -10 ) return ;
			break ;
		case 3:
			if( display_adjust_buff[0] >= 10 ) return ;
			break ;
		}
		w->routine_0 = 3 ;
		display_set01( w ) ;
	case 3:
		w->timer0 ++ ;
		if( w->timer0 > 30 ){
			w->routine_0 = 1 ;
			w->timer0 = 0 ;
			w->pos = op_p3_tbl[3] ;
		} else {
			w->pos.x = w->pos.x + w->spd.x ;
			w->pos.y = w->pos.y + w->spd.y ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a value's sign (unk_00: x or y) */
static void adj_model_003( PLAYER_WORK *w )
{
	static Float pos_y[2] = { 0.0f, -140.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
		w->pos.y = pos_y[MENU_WK( w )->no] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( Sys->cnt_2 == 1 ) w->col = op_argb_tbl[0] ;
		else w->col = op_argb_tbl[5] ;
		if( display_adjust_buff[MENU_WK( w )->no] < 0 ){
			if( w->rate_x != 11 ){
				w->rate_x = 11 ;
				w->obj_no = w->rate_x ;
				w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			}
		} else if( w->rate_x != 10 ){
			w->rate_x = 10 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a value's digit (unk_00: x or y; unk_01: the ones or the tens, shown only when not 0) */
static void adj_model_004( PLAYER_WORK *w )
{
	static Float pos[2][2][2] = {
		{ { 80.0f, 0.0f }, { 0.0f, 0.0f } }, { { 80.0f, -140.0f }, { 0.0f, -140.0f } },
	} ;
	Sint8 n, no ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
		w->pos.x = pos[MENU_WK( w )->no][MENU_WK( w )->sub][0] ;
		w->pos.y = pos[MENU_WK( w )->no][MENU_WK( w )->sub][1] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( Sys->cnt_2 == 1 ) w->col = op_argb_tbl[0] ;
		else w->col = op_argb_tbl[5] ;
		if( display_adjust_buff[MENU_WK( w )->no] < 0 ) n = -display_adjust_buff[MENU_WK( w )->no] ;
		else n = display_adjust_buff[MENU_WK( w )->no] ;
		switch( MENU_WK( w )->sub ){
		case 0:
			no = n % 10 + 12 ;
			break ;
		case 1:
			no = n / 10 ;
			if( no == 0 ) goto blank ;
			no += 12 ;
			w->in_screen = 1 ;
			break ;
		default:
			return ;
			break ;
		}
		if( w->rate_x == no ) break ;
		cs_snd_cur2( 0 ) ;
		w->rate_x = no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		break ;
	blank :	/* no tens digit: it is hidden */
		w->in_screen = 0 ;
		return ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row's name, lit while the cursor is on it */
static void adj_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
		MENU_WK( w )->item = Sys->cnt_2 ;
		w->col = op_argb_tbl[5] ;
		return ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->item == ( Sint8 )Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->item = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->sub ){
			if( ( Sint8 )Sys->cnt_2 == MENU_WK( w )->no ){
				w->col = op_argb_tbl[0] ;
				return ;
			}
		} else if( ( Sint8 )Sys->cnt_2 == MENU_WK( w )->no ){
			w->col = op_argb_tbl[7] ;
			break ;
		}
		w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the frame of the picture, moved with the position */
static void adj_model_006( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
		w->col = op_argb_tbl[0] ;
		w->pos.z = -935.0f ;
		w->spd = w->pos ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->pos.x = w->spd.x + ( display_adjust_buff[0] - opt_adj_old[0] ) * 2.0f ;
		w->pos.y = w->spd.y - ( display_adjust_buff[1] - opt_adj_old[1] ) * 2.0f ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* an arrow's trail: it waits, then flies out and fades, and comes back */
static void adj_model_007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->col = op_argb_tbl[1] ;
		w->timer0 = 0 ;
		w->timer1 = MENU_WK( w )->sub * 15 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->timer1 -- ;
		if( w->timer1 >= 0 ) break ;
		w->routine_0 ++ ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 ++ ;
		if( w->timer0 > 30 ){
			w->routine_0 ++ ;
			w->timer0 = 10 ;
			w->spd.z = 1.0f / w->timer0 ;
		} else {
			w->pos.x = w->pos.x + w->spd.x ;
			w->pos.y = w->pos.y + w->spd.y ;
			w->col.a = w->col.a - w->spd.z ;
		}
		break ;
	case 3:
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 = 99 ;
			w->in_screen = 1 ;
		} else {
			w->pos.x = w->pos.x - w->spd.x ;
			w->pos.y = w->pos.y - w->spd.y ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void display_set00( void )
{
	/* the model, the kind and the two numbers kept in unk_00 and unk_01 */
	static struct {
		Uint8	model;
		Sint8	kind;
		Sint8	no;
		Sint8	sub;
	} adj_tbl[20] = {
		{ 0, 0, 0, 0 }, { 1, 1, 0, 0 }, { 9, 6, 0, 0 }, { 10, 3, 0, 0 }, { 11, 3, 0, 1 },
		{ 10, 3, 1, 0 }, { 11, 3, 1, 1 }, { 12, 4, 0, 0 }, { 12, 4, 0, 1 }, { 12, 4, 1, 0 },
		{ 12, 4, 1, 1 }, { 22, 5, 1, 0 }, { 23, 5, 2, 0 }, { 24, 5, 3, 0 }, { 25, 5, 1, 1 },
		{ 26, 5, 1, 1 }, { 5, 2, 0, 0 }, { 6, 2, 1, 0 }, { 7, 2, 2, 0 }, { 8, 2, 3, 0 },
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( adj_tbl ) / sizeof( adj_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = adj_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = adj_tbl[i].model ;
		MENU_WK( w )->type = adj_tbl[i].kind ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->no = adj_tbl[i].no ;
		MENU_WK( w )->sub = adj_tbl[i].sub ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( w->rate_x == 22 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 27 ) ;
}

/* an arrow's two trails */
static void display_set01( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = adj_mode_move ;
		ew->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		ew->in_screen = 0 ;
		ew->rate_x = MENU_WK( w )->no + 5 ;
		MENU_WK( ew )->type = 7 ;
		ew->obj_no = ew->rate_x ;
		ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
		ew->spd = w->acc ;
		MENU_WK( ew )->no = MENU_WK( w )->no ;
		MENU_WK( ew )->sub = i + 1 ;
		ew->pos = op_p3_tbl[3] ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
	}
}

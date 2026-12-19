/* The home menus' helpers: whether the options were changed, the yes and no choice, a line of
   text in a colour, and the works that blink or slide away and come back. */
#include "dc.h"
#include "scr.h"
#include "font.h"

static char *yes_no_str[2] = { "YES", " NO" } ;

/* 1 if the options are not as they were when the menu opened */
int op_change_ck( void )
{
	if( opt_old_w.nando != CS_Option_Work.nando ) return 1 ;
	if( opt_old_w.timer_level != CS_Option_Work.timer_level ) return 1 ;
	if( opt_old_w.damage_level != CS_Option_Work.damage_level ) return 1 ;
	if( opt_old_w.turbo_mode != CS_Option_Work.turbo_mode ) return 1 ;
	if( opt_old_w.unk_04 != CS_Option_Work.unk_04 ) return 1 ;
	if( opt_old_w.sound_type != CS_Option_Work.sound_type ) return 1 ;
	if( opt_old_w.auto_save_flag != CS_Option_Work.auto_save_flag ) return 1 ;
	if( opt_old_w.purupuru != CS_Option_Work.purupuru ) return 1 ;
	if( opt_old_w.quick_select != CS_Option_Work.quick_select ) return 1 ;
	if( opt_old_w.quick_continue != CS_Option_Work.quick_continue ) return 1 ;
	if( opt_old_w.edit_groove_flag != CS_Option_Work.edit_groove_flag ) return 1 ;
	if( opt_old_w.bgm_on != CS_Option_Work.bgm_on ) return 1 ;
	if( opt_old_w.se_on != CS_Option_Work.se_on ) return 1 ;
	if( opt_old_w.adjust_x != CS_Option_Work.adjust_x ) return 1 ;
	if( opt_old_w.adjust_y != CS_Option_Work.adjust_y ) return 1 ;
	if( opt_old_w.round_1p != CS_Option_Work.round_1p ) return 1 ;
	if( opt_old_w.round_2p != CS_Option_Work.round_2p ) return 1 ;
	if( opt_old_w.vs_1p != CS_Option_Work.vs_1p ) return 1 ;
	if( opt_old_w.vs_2p != CS_Option_Work.vs_2p ) return 1 ;
	if( opt_old_w.vital_mode_1p != CS_Option_Work.vital_mode_1p ) return 1 ;
	if( opt_old_w.vital_mode_2p != CS_Option_Work.vital_mode_2p ) return 1 ;
	if( opt_old_w.dummy_guard_1p != CS_Option_Work.dummy_guard_1p ) return 1 ;
	if( opt_old_w.dummy_guard_2p != CS_Option_Work.dummy_guard_2p ) return 1 ;
	if( opt_old_w.gauge_mode_1p != CS_Option_Work.gauge_mode_1p ) return 1 ;
	if( opt_old_w.gauge_mode_2p != CS_Option_Work.gauge_mode_2p ) return 1 ;
	if( opt_old_w.guard_gauge_mode_1p != CS_Option_Work.guard_gauge_mode_1p ) return 1 ;
	if( opt_old_w.guard_gauge_mode_2p != CS_Option_Work.guard_gauge_mode_2p ) return 1 ;
	if( opt_old_w.same_char != CS_Option_Work.same_char ) return 1 ;
	if( opt_old_w.exop_pit_on != CS_Option_Work.exop_pit_on ) return 1 ;
	if( op_his_clear ) return 1 ;
	if( opt_old_w.key_conf[0].key[0] != CS_Option_Work.key_conf[0].key[0] ) return 1 ;
	if( opt_old_w.key_conf[0].key[1] != CS_Option_Work.key_conf[0].key[1] ) return 1 ;
	if( opt_old_w.key_conf[0].key[2] != CS_Option_Work.key_conf[0].key[2] ) return 1 ;
	if( opt_old_w.key_conf[0].key[3] != CS_Option_Work.key_conf[0].key[3] ) return 1 ;
	if( opt_old_w.key_conf[0].key[4] != CS_Option_Work.key_conf[0].key[4] ) return 1 ;
	if( opt_old_w.key_conf[0].key[5] != CS_Option_Work.key_conf[0].key[5] ) return 1 ;
	if( opt_old_w.key_conf[0].key[6] != CS_Option_Work.key_conf[0].key[6] ) return 1 ;
	if( opt_old_w.key_conf[0].key[7] != CS_Option_Work.key_conf[0].key[7] ) return 1 ;
	if( opt_old_w.key_conf[1].key[0] != CS_Option_Work.key_conf[1].key[0] ) return 1 ;
	if( opt_old_w.key_conf[1].key[1] != CS_Option_Work.key_conf[1].key[1] ) return 1 ;
	if( opt_old_w.key_conf[1].key[2] != CS_Option_Work.key_conf[1].key[2] ) return 1 ;
	if( opt_old_w.key_conf[1].key[3] != CS_Option_Work.key_conf[1].key[3] ) return 1 ;
	if( opt_old_w.key_conf[1].key[4] != CS_Option_Work.key_conf[1].key[4] ) return 1 ;
	if( opt_old_w.key_conf[1].key[5] != CS_Option_Work.key_conf[1].key[5] ) return 1 ;
	if( opt_old_w.key_conf[1].key[6] != CS_Option_Work.key_conf[1].key[6] ) return 1 ;
	if( opt_old_w.key_conf[1].key[7] != CS_Option_Work.key_conf[1].key[7] ) return 1 ;
	return 0 ;
}

/* the yes and no choice drawn at y, no the one chosen (0 yes) */
void yes_no_disp_yu( Sint8 no, int y )
{
	int col[2] = { 17, 17 } ;

	if( no ) col[0] = 20 ;
	else col[1] = 20 ;
	GTrPrint( 0x13b, y, 16, "/" ) ;
	GTrPrint( 0x10e, y, col[0], yes_no_str[0] ) ;
	GTrPrint( 0x14a, y, col[1], yes_no_str[1] ) ;
}

/* and at x and y */
void yes_no_disp_yu2( Sint8 no, int x, int y )
{
	int col[2] = { 17, 17 } ;

	if( no ) col[0] = 20 ;
	else col[1] = 20 ;
	GTrPrint( x, y, col[0], yes_no_str[0] ) ;
	GTrPrint( x + 40, y, 16, "/" ) ;
	GTrPrint( x + 60, y, col[1], yes_no_str[1] ) ;
}

/* the options kept as the menu opens */
void op_buff_set( void )
{
	opt_old_w = CS_Option_Work ;
	op_his_clear = 0 ;
}

/* a line of text in a colour */
void gfDisp_yu( Float x, Float y, Uint32 col, char *str )
{
	font_col_set( col ) ;
	font_print( x, y, 11.91f, str ) ;
}

/* the choice under the cursor: its colour pulses */
void op_item_flash_sub( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0:
		w->routine_1 ++ ;
		w->col = op_argb_tbl[6] ;
		w->timer1 = 0 ;
	case 1:
		w->timer1 ++ ;
		if( w->timer1 >= 30 ) w->timer1 = 0 ;
		w->col.r = op_argb_tbl[6].r * nlSin( DEG_ANG( w->timer1 * 6.0f ) ) ;
		w->col.g = op_argb_tbl[6].g * nlSin( DEG_ANG( w->timer1 * 6.0f ) ) ;
		w->col.b = op_argb_tbl[6].b * nlSin( DEG_ANG( w->timer1 * 6.0f ) ) ;
		break ;
	}
}

/* a work that slides up or down from spd as it fades, again and again until routine_3 is set */
void arrow_flash_move( PLAYER_WORK *w, Sint8 dir )
{
	switch( w->routine_1 ){
	case 0:
		if( w->routine_3 ){
			w->in_screen = 0 ;
			break ;
		}
		w->routine_1 ++ ;
	case 1:
		w->routine_1 ++ ;
		w->timer0 = 40 ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_TRNSL ;
		w->col.a = 1.0f ;
		w->acc.y = 3.0f / w->timer0 ;
		w->acc.z = 1.0f / w->timer0 ;
	case 2:
		w->timer0 -- ;
		if( w->timer0 == 0 ){
			if( w->routine_3 ) w->routine_1 ++ ;
			else {
				w->timer0 = 40 ;
				w->pos.y = w->spd.y ;
				w->col.a = 1.0f ;
			}
		}
		if( dir ) w->pos.y = w->pos.y - w->acc.y ;
		else w->pos.y = w->pos.y + w->acc.y ;
		w->col.a = w->col.a - w->acc.z ;
		break ;
	case 3:
		if( !w->routine_3 ) w->routine_1 = 1 ;
		else w->in_screen = 0 ;
		w->pos.y = w->spd.y ;
		break ;
	}
}

/* and left or right */
void arrow_flash_move2( PLAYER_WORK *w, Sint8 dir )
{
	switch( w->routine_1 ){
	case 0:
		if( w->routine_3 ){
			w->in_screen = 0 ;
			break ;
		}
		w->routine_1 ++ ;
	case 1:
		w->routine_1 ++ ;
		w->timer0 = 40 ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_TRNSL ;
		w->col.a = 1.0f ;
		w->acc.x = 3.0f / w->timer0 ;
		w->acc.z = 1.0f / w->timer0 ;
	case 2:
		w->timer0 -- ;
		if( w->timer0 == 0 ){
			if( w->routine_3 ) w->routine_1 ++ ;
			else {
				w->timer0 = 40 ;
				w->pos.x = w->spd.x ;
				w->col.a = 1.0f ;
			}
		}
		if( !dir ) w->pos.x = w->pos.x - w->acc.x ;
		else w->pos.x = w->pos.x + w->acc.x ;
		w->col.a = w->col.a - w->acc.z ;
		break ;
	case 3:
		if( !w->routine_3 ) w->routine_1 = 1 ;
		else w->in_screen = 0 ;
		w->pos.x = w->spd.x ;
		break ;
	}
}

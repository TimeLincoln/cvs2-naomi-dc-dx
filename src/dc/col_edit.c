/* The home game's colour edit: a character chosen, its colours changed line by line and its edit named
   and saved, with the menu's pieces. */
#include "dc.h"
#include "scr.h"

/* the edit's work */
typedef struct CE_WORK {
	Sint8	x;		/* 000: the menu's cursor, across */
	Sint8	y;		/* 001: and down */
	Sint8	item;		/* 002: the choice under it */
	Sint8	cursor;		/* 003: the name's letter edited */
	Sint8	pal_no;		/* 004: the palette's colour edited, 1 to 15 */
	Sint8	pl_color;	/* 005: the set of colours edited, 0 to 7, the fighter's pl_color */
	Sint8	rgb;		/* 006: the part of the colour changed: 0 red, 1 green, 2 blue */
	Sint8	rgb_mode;	/* 007: what is being changed: 0 nothing, 1 that part, 2 all three (both buttons held) */
	Sint8	copy_no;	/* 008: the palette's colour marked to be copied, 0 none */
	Sint8	flag;		/* 009: 2 the name was changed */
	Sint8	saved;		/* 00a: 1 once a save has gone through: its message shown as the edit closes */
	Sint8	opened;		/* 00b: 1 this save opened the character's extra colours */
	Sint8	side;		/* 00c: the side editing */
	Sint8	pl_type;	/* 00d: its character */
	Sint8	card_on;	/* 00e: 1 while the memory card's screen is up, drawn in place of the edit */
	Sint8	yes;		/* 00f: the save's choice, 1 yes; the copy tools' character */
	Sint8	name[8];	/* 010: the edit's name */
	Sint8	tool;		/* 018: the tool chosen, 8 leave */
	Sint8	add_r;		/* 019: the brightness tool's step in red, -31 to 31 (omake_set04_sub) */
	Sint8	add_g;		/* 01a: in green */
	Sint8	add_b;		/* 01b: in blue */
	Sint16	tool_mask;	/* 01c: the colours the tools change, a bit each; 0 all */
	Sint8	flag_keep;	/* 01e: flag as the tools started, for taking their change back */
} CE_WORK;

/* a piece of the edit's screen */
typedef struct CE_OBJ {
	Sint16	model;		/* 000: its model, -1 the end */
	Sint8	no;		/* 002: which of its kind (id) */
	Sint8	kind;		/* 003: its routine (type) */
} CE_OBJ;

extern int joy_ok_ck_each( Sint8 id ) ;	/* the side pressed its decide button */
extern int joy_cancel_ck_each( Sint8 id ) ;	/* or its cancel button */
extern int EasySelectMainMove( void ) ;	/* the home modes' select: 1 once a character is chosen */
extern void demo_exit_sub( void ) ;
extern void sel_item00_set( void ) ;	/* the select's background */
extern Sint8 SelCharcode( int down, Sint8 c ) ;
extern void EditNameSlangCheck( Sint8 *code, Sint8 chr ) ;

extern const Sint8 pl_name_code[PL_MAX][8] ;	/* and the names they start with */
extern void no2codeOne( Uint8 c, char *str ) ;
extern unsigned long strlen( const char *s ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern void win_box_disp( NLVERTEX01 *vt ) ;	/* a box from corner vt[0] to vt[1], in vt[0]'s colour */
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;

void ColorEditModeMain( void ) ;
static void color_edit_mode_main( void ) ;
static void cs_c_edit_00_sub( void ) ;
static void cs_c_edit_00( void ) ;
static void cs_c_edit_01( void ) ;
static void cs_c_edit_02( void ) ;
static void cs_c_edit_03( void ) ;
static void cs_c_edit_04( void ) ;
static void cs_c_edit_05( void ) ;
static void cs_c_edit_06( void ) ;
static void cs_c_edit_07( void ) ;
static void cs_c_edit_xx( void ) ;
static void ce_menu( void ) ;
static void ce_name( void ) ;
static void ce_name_00( void ) ;
static void ce_name_01( void ) ;
static void ce_name_02( void ) ;
static void ce_pcng( void ) ;
static void ce_pcng_00( void ) ;
static void ce_pcng_01( void ) ;
static void ce_dcol( void ) ;
static void ce_reset_work( void ) ;
static void ce_save( void ) ;
static void ce_load( void ) ;
static void ce_ccng( void ) ;
static void ce_exit( void ) ;
static void cs_c_edit_plt_init( void ) ;
static void cs_c_edit_plt_save( void ) ;
static void cs_c_edit_plt_editinit( void ) ;
static void cs_c_edit_plt_kage( void ) ;
static void cs_c_edit_plt_defcol( void ) ;
static void cs_c_edit_plt_makage( void ) ;
static void cs_c_edit_plt_backup( void ) ;
static void cs_c_edit_plt_undo( void ) ;
static void ce_work_set( void ) ;
static void ce_work_move( PLAYER_WORK *w ) ;
static void ce_work_mov00( PLAYER_WORK *w ) ;
static void ce_work_mov01( PLAYER_WORK *w ) ;
static void ce_work_mov02( PLAYER_WORK *w ) ;
static void ce_work_mov02_00( PLAYER_WORK *w ) ;
static void ce_work_mov02_01( PLAYER_WORK *w ) ;
static void ce_work_mov03( PLAYER_WORK *w ) ;
static void ce_work_mov03_00( PLAYER_WORK *w ) ;
static void ce_work_mov03_01( PLAYER_WORK *w ) ;
static void ce_work_mov04( PLAYER_WORK *w ) ;
static void ce_work_mov04_00( PLAYER_WORK *w ) ;
static void ce_work_mov04_01( PLAYER_WORK *w ) ;
static void ce_work_mov05( PLAYER_WORK *w ) ;
static void ce_work_mov05_00( PLAYER_WORK *w ) ;
static void ce_work_mov05_01( PLAYER_WORK *w ) ;
static void ce_work_mov06( PLAYER_WORK *w ) ;
static void ce_work_mov06_00( PLAYER_WORK *w ) ;
static void ce_work_mov06_01( PLAYER_WORK *w ) ;
static void ce_work_mov07( PLAYER_WORK *w ) ;
static void ce_work_mov08( PLAYER_WORK *w ) ;
static void ce_work_mov08_00( PLAYER_WORK *w ) ;
static void ce_work_mov08_01( PLAYER_WORK *w ) ;
static void ce_work_mov08_01_00( PLAYER_WORK *w ) ;
static void ce_work_mov08_01_01( PLAYER_WORK *w ) ;
static void ce_work_mov08_01_02( PLAYER_WORK *w ) ;
static void ce_work_mov09( PLAYER_WORK *w ) ;
static void ce_work_mov09_00( PLAYER_WORK *w ) ;
static void ce_work_mov09_01( PLAYER_WORK *w ) ;
static void ce_work_mov0a( PLAYER_WORK *w ) ;
static void ce_work_mov0b( PLAYER_WORK *w ) ;
static void ce_work_mov0c( PLAYER_WORK *w ) ;
static void ce_work_mov0d( PLAYER_WORK *w ) ;
static void edit_player( PLAYER_WORK *w ) ;
static Uint16 edit_sp_set_00( Uint16 c ) ;
static Uint16 edit_sp_set_01( Uint16 c ) ;
static void cs_c_edit_init_name( void ) ;
static void cs_c_edit_loadinit_name( void ) ;
static void cs_c_edit_save_name( void ) ;
static void cs_c_edit_def_name( void ) ;
static void cs_c_edit_draw_name( void ) ;
static void set_col_flag( void ) ;
static void ck_col_flag( void ) ;
static void mes_window( Sint8 no, int yesno ) ;
static void mes_yesno_put( Float y ) ;
static void mes_window_sub( Float x, Float y, Float z, Float w, Float h, Uint32 col ) ;
static void mes_window_ini( void ) ;
static void omake_init( void ) ;
static void omake_select( void ) ;
static void omake_exit_set( void ) ;
static void omake_menu_ini( void ) ;
static void omake_set00ini( void ) ;
static void omake_set05ini( void ) ;
static void omake_setxxini( void ) ;
static void omake_set( void ) ;
static void omake_set00( void ) ;
static void omake_set01( void ) ;
static void omake_set02( void ) ;
static void omake_set03( void ) ;
static void omake_set04( void ) ;
static void omake_set05( void ) ;
static void omake_setxx( void ) ;
static void omake_set07( void ) ;
static Uint16 omake_set04_sub( Uint16 c ) ;
static void omakeram_set( void ) ;
static void omake_window( void ) ;
static void omake_sub_mess( Sint8 no, Float y ) ;
static void omake_sub_mess00( Float y ) ;
static void omake_sub_mess02( Float y ) ;
static void omake_sub_mess04( Float y ) ;
static void omake_sub_mess05( Float y ) ;
static void omake_sub_messxx( Float y ) ;


static CE_WORK color_edit_work ;
Sint8 nt_f ;	/* ReplayModeMain clears it as a replay is loaded */

static Uint8 shift_tbl[] = { 10, 5, 0 } ;	/* where red, green and blue sit in a colour */
static VEC3 ce_pal_pos[16] = {	/* the line's 16 colours */
	{ -32.0f, -20.1f, -112.0f }, { -22.6f, -20.1f, -112.0f }, { -15.5f, -20.1f, -112.0f },
	{ -8.3f, -20.1f, -112.0f }, { -1.1f, -20.1f, -112.0f }, { 6.0f, -20.1f, -112.0f },
	{ 13.0f, -20.1f, -112.0f }, { 20.2f, -20.1f, -112.0f }, { 27.5f, -20.1f, -112.0f },
	{ 34.5f, -20.1f, -112.0f }, { 41.6f, -20.1f, -112.0f }, { 48.6f, -20.1f, -112.0f },
	{ 56.0f, -20.1f, -112.0f }, { 63.0f, -20.1f, -112.0f }, { 70.0f, -20.1f, -112.0f },
	{ 77.3f, -20.1f, -112.0f },
} ;
static VEC3 ce_num_pos[6] = {	/* the parts' numbers, two digits each */
	{ -90.7f, 55.0f, -111.8f }, { -86.7f, 55.0f, -111.8f }, { -79.45f, 55.0f, -111.8f },
	{ -75.45f, 55.0f, -111.8f }, { -68.5f, 55.0f, -111.8f }, { -64.5f, 55.0f, -111.8f },
} ;
static VEC3 ce_rgb_pos[3] = {	/* the red, green and blue bars */
	{ -89.5f, -20.0f, -112.6f }, { -78.0f, -20.0f, -112.6f }, { -67.0f, -20.0f, -112.6f },
} ;
static VEC3 ce_letter_pos[8] = {	/* the name's letters */
	{ -1.5f, -5.5f, -13.4f }, { -0.83f, -5.5f, -13.4f }, { -0.16f, -5.5f, -13.4f },
	{ 0.49f, -5.5f, -13.4f }, { 1.19f, -5.5f, -13.4f }, { 1.86f, -5.5f, -13.4f },
	{ 2.53f, -5.5f, -13.4f }, { 3.2f, -5.5f, -13.4f },
} ;
static VEC3 ce_sub_pos[8] = {	/* the screen's single pieces */
	{ 0.0f, -0.05f, -13.55f }, { 0.0f, 0.0f, -13.3f }, { 0.0f, 0.0f, -13.4f }, { 0.0f, 0.0f, -14.0f },
	{ 0.0f, 0.0f, -112.0f }, { 0.0f, 0.0f, -113.1f }, { 0.0f, 0.0f, -13.9f }, { 0.0f, 0.0f, -114.0f },
} ;
static VEC3 ce_bar_tbl[2] = {	/* a colour bar's scale, and its height for each step */
	{ 8.0f, 0.0f, 1.0f }, { 0.0f, 0.22f, 0.0f }
} ;
static CE_OBJ ce_obj_tbl[] = {	/* the pieces: their model, number and kind */
	{ 0, 0, 0 }, { 27, 0, 0 }, { 28, 0, 0 }, { 2, 15, 1 }, { 3, 14, 1 }, { 4, 13, 1 }, { 5, 12, 1 },
	{ 6, 11, 1 }, { 7, 10, 1 }, { 8, 9, 1 }, { 9, 8, 1 }, { 10, 7, 1 }, { 11, 6, 1 }, { 12, 5, 1 },
	{ 13, 4, 1 }, { 14, 3, 1 }, { 15, 2, 1 }, { 16, 1, 1 }, { 17, 0, 6 }, { 17, 1, 6 }, { 18, 0, 7 },
	{ 1, 1, 7 }, { 54, 2, 7 }, { 19, 0, 5 }, { 20, 1, 5 }, { 21, 2, 5 }, { 22, 0, 4 }, { 23, 1, 4 },
	{ 24, 2, 4 }, { 25, 0, 9 }, { 26, 1, 9 }, { 47, 0, 8 }, { 29, 1, 8 }, { 30, 2, 8 }, { 37, 0, 2 },
	{ 37, 1, 2 }, { 37, 2, 2 }, { 37, 3, 2 }, { 37, 4, 2 }, { 37, 5, 2 }, { 31, 2, 3 }, { 32, 3, 3 },
	{ 33, 6, 3 }, { 34, 4, 3 }, { 35, 5, 3 }, { 36, 7, 3 }, { 48, 18, 3 }, { 49, 19, 3 },
	{ 50, 22, 3 }, { 51, 20, 3 }, { 52, 21, 3 }, { 53, 23, 3 }, { 54, 0, 11 }, { 1, 1, 11 },
	{ 55, 0, 10 }, { 56, 1, 10 }, { 55, 2, 10 }, { 56, 3, 10 }, { 57, 0, 12 }, { 58, 1, 12 },
	{ 59, 1, 12 }, { 60, 1, 12 }, { 61, 2, 12 }, { 62, 3, 12 }, { 63, 4, 12 }, { 17, 1, 13 },
	{ 17, 2, 13 }, { 17, 3, 13 }, { 17, 4, 13 }, { 17, 5, 13 }, { 17, 6, 13 }, { 17, 7, 13 },
	{ 17, 8, 13 }, { 17, 9, 13 }, { 17, 10, 13 }, { 17, 11, 13 }, { 17, 12, 13 }, { 17, 13, 13 },
	{ 17, 14, 13 }, { 17, 15, 13 }, { -1, 0, 0 },
} ;

/****************************************************************/
/*			The colour edit, each frame							*/
/****************************************************************/
void ColorEditModeMain( void )
{
	if( !Sys->cnt_2 ){
		Sys->cnt_2 ++ ;
		color_edit_work.saved = 0 ;
	} else color_edit_mode_main() ;
}

/* its steps, and the drawing */
static void color_edit_mode_main( void )
{
	static void ( *col_edit_jmp[] )( void ) = {
		cs_c_edit_xx, cs_c_edit_00, cs_c_edit_01, cs_c_edit_02, cs_c_edit_03, cs_c_edit_04, cs_c_edit_05, cs_c_edit_06, cs_c_edit_07,
	} ;

	int disp ;

	col_edit_jmp[Sys->r_no_4]() ;
	if( Sys->r_no_4 != 0 ){
		Work_move( 5 ) ;
		disp = color_edit_work.card_on ;
		if( disp == 1 ){
			Work_move( 3 ) ;
			GameTransSet( scene_disp_c ) ;
		} else if( !disp ){
			cs_c_edit_draw_name() ;
			GameTransSet( scene_disp_e ) ;
		}
	}
}

/* the work set up for the character chosen */
static void cs_c_edit_00_sub( void )
{
	color_edit_work.x = 0 ;
	color_edit_work.y = 1 ;
	color_edit_work.item = 2 ;
	color_edit_work.cursor = 0 ;
	color_edit_work.pal_no = 1 ;
	color_edit_work.pl_color = 0 ;
	color_edit_work.rgb = 0 ;
	color_edit_work.rgb_mode = 0 ;
	color_edit_work.copy_no = 0 ;
	color_edit_work.flag = 0 ;
	color_edit_work.opened = 0 ;
	color_edit_work.card_on = 0 ;
	color_edit_work.yes = 0 ;
	cs_c_edit_plt_init() ;
	cs_c_edit_init_name() ;
	color_edit_work.tool = 0 ;
	color_edit_work.tool_mask = 0 ;
	if( player_work[color_edit_work.side].pl_color <= 7 ) color_edit_work.pl_color = player_work[color_edit_work.side].pl_color ;
}

/* once loaded, the scene set up */
static void cs_c_edit_00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_4 ++ ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_COL_EDIT ) ;
	scene_file_set( SCENE_COMMON ) ;
}

/* once loaded, the edit set up and faded in */
static void cs_c_edit_01( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_4 ++ ;
	Sys->cnt_0 = 32 ;
	mes_window_ini() ;
	cs_c_edit_00_sub() ;
	sel_item00_set() ;
	ce_work_set() ;
	cs_c_edit_plt_kage() ;
	cs_c_edit_plt_makage() ;
	screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
}

/* the fade in */
static void cs_c_edit_02( void )
{
	if( -- Sys->cnt_0 <= 0 ){
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 0 ;
	}
}

/* the edit, by its page */
static void cs_c_edit_03( void )
{
	static void ( *ce_edit_jmp[] )( void ) = {
		ce_menu, ce_name, ce_pcng, ce_dcol, ce_save, ce_load, ce_ccng, ce_exit,
	} ;

	ce_edit_jmp[Sys->r_no_5]() ;
}

/* the save's message shown, then the fade out */
static void cs_c_edit_04( void )
{
	if( color_edit_work.saved ){
		mes_window( 3, 0 ) ;
		switch( Sys->r_no_6 ){
		case 0:
			Sys->r_no_6 ++ ;
			Sys->cnt_0 = 120 ;
			return ;
		case 1:
			if( joy_ok_ck_each( color_edit_work.side ) || joy_cancel_ck_each( color_edit_work.side ) ) Sys->cnt_0 = 1 ;
			if( -- Sys->cnt_0 > 0 ) return ;
			Sys->r_no_6 = 0 ;
			break ;
		}
	}
	Sys->r_no_4 ++ ;
	Sys->cnt_0 = 32 ;
	screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_OUT ) ;
}

/* once faded out, back to the mode menu */
static void cs_c_edit_05( void )
{
	if( color_edit_work.saved ) mes_window( 3, 0 ) ;
	if( screen_fade_ck() ) return ;
	Work_chain_init( 5 ) ;
	Sys->r_no_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	demo_exit_sub() ;
}

/* the fade out, to choose again */
static void cs_c_edit_06( void )
{
	Sys->r_no_4 ++ ;
	Sys->cnt_0 = 32 ;
	screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_OUT ) ;
}

/* once faded out, back to the select */
static void cs_c_edit_07( void )
{
	if( screen_fade_ck() ) return ;
	Work_chain_init( 5 ) ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
}

/* the select, then the side that chose and its character */
static void cs_c_edit_xx( void )
{
	if( !EasySelectMainMove() ) return ;
	Sys->r_no_4 ++ ;
	if( Sys->cs_player_flag & 1 ) color_edit_work.side = 0 ;
	else if( Sys->cs_player_flag & 2 ) color_edit_work.side = 1 ;
	Sys->pic_no = player_work[color_edit_work.side].pl_type ;
	mc_id = color_edit_work.pl_type = player_work[color_edit_work.side].pl_type ;
}

/* the menu: the cursor moved over its grid, a choice made, or leave */
static void ce_menu( void )
{
	static Sint8 ce_menu_tbl[4][3] = { { 1, 1, 1 }, { 2, 3, 3 }, { 6, 4, 5 }, { 7, 7, 7 } } ;
	static Sint8 ce_menu_w[4] = { 3, 2, 3, 3 } ;
	Uint16 sw ;
	Sint8 old ;

	sw = op_swdata() ;
	if( !sw ) return ;
	old = ce_menu_tbl[color_edit_work.y][color_edit_work.x] ;
	if( sw & KEY_LEFT ) color_edit_work.x = ( color_edit_work.x + ce_menu_w[color_edit_work.y] - 1 ) % ce_menu_w[color_edit_work.y] ;
	else if( sw & KEY_RIGHT ) color_edit_work.x = ( color_edit_work.x + 1 ) % ce_menu_w[color_edit_work.y] ;
	if( sw & KEY_UP ) color_edit_work.y = ( color_edit_work.y + 3 ) % 4 ;
	else if( sw & KEY_DOWN ) color_edit_work.y = ( color_edit_work.y + 1 ) % 4 ;
	color_edit_work.item = ce_menu_tbl[color_edit_work.y][color_edit_work.x] ;
	if( color_edit_work.item != old ) cs_snd_cur( 0 ) ;
	if( joy_cancel_ck_each( color_edit_work.side ) ){
		color_edit_work.x = 0 ;
		color_edit_work.y = 3 ;
		color_edit_work.item = ce_menu_tbl[color_edit_work.y][color_edit_work.x] ;
		if( old != color_edit_work.item ) cs_snd_can( 0 ) ;
	} else if( joy_ok_ck_each( color_edit_work.side ) ){
		cs_snd_ok( 0 ) ;
		color_edit_work.yes = 0 ;
		Sys->r_no_5 = color_edit_work.item ;
	}
}

/* the name: its letters changed, then saved or left */
static void ce_name( void )
{
	Uint16 sw ;

	sw = op_swdata() ;
	switch( Sys->r_no_6 ){
	case 0:
		cs_c_edit_save_name() ;
		Sys->r_no_6 ++ ;
	case 1:
		if( joy_cancel_ck_each( color_edit_work.side ) ){
			cs_snd_can( 0 ) ;
			cs_c_edit_loadinit_name() ;
			Sys->r_no_5 = 0 ;
			Sys->r_no_6 = 0 ;
		} else if( joy_ok_ck_each( color_edit_work.side ) ){
			cs_snd_ok( 0 ) ;
			color_edit_work.flag |= 2 ;
			EditNameSlangCheck( color_edit_work.name, color_edit_work.pl_type ) ;
			Sys->r_no_5 = 0 ;
			Sys->r_no_6 = 0 ;
			return ;
		} else if( sw & KEY_LP ){
			cs_snd_ok( 0 ) ;
			Sys->r_no_6 ++ ;
			color_edit_work.yes = 0 ;
		} else {
			ce_name_00() ;
			ce_name_02() ;
		}
		break ;
	case 2:
		ce_name_01() ;
		break ;
	}
}

/* the letter edited chosen, and changed */
static void ce_name_00( void )
{
	Uint16 sw ;
	Sint8 c ;

	sw = op_swdata() ;
	if( sw & KEY_LEFT ){
		cs_snd_cur( 0 ) ;
		color_edit_work.cursor = ( color_edit_work.cursor + 7 ) % 8 ;
	} else if( sw & KEY_RIGHT ){
		cs_snd_cur( 0 ) ;
		color_edit_work.cursor = ( color_edit_work.cursor + 1 ) % 8 ;
	}
	c = color_edit_work.name[color_edit_work.cursor] ;
	if( sw == KEY_UP ){
		cs_snd_cur2( 0 ) ;
		c = SelCharcode( 1, c ) ;
	} else if( sw == KEY_DOWN ){
		cs_snd_cur2( 0 ) ;
		c = SelCharcode( 0, c ) ;
	}
	color_edit_work.name[color_edit_work.cursor] = c ;
}

/* the question on leaving: the name saved or not */
static void ce_name_01( void )
{
	Uint16 sw ;
	Sint8 old ;

	mes_window( 2, 1 ) ;
	sw = op_swdata() & ( KEY_LEFT | KEY_RIGHT ) ;
	old = color_edit_work.yes ;
	if( ( sw & KEY_LEFT ) == KEY_LEFT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
	else if( ( sw & KEY_RIGHT ) == KEY_RIGHT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
	if( old != color_edit_work.yes ) cs_snd_cur2( 0 ) ;
	if( joy_cancel_ck_each( color_edit_work.side ) ){
		Sys->r_no_6 -- ;
		cs_snd_can( 0 ) ;
		return ;
	}
	if( joy_ok_ck_each( color_edit_work.side ) ){
		Sys->r_no_6 -- ;
		cs_snd_ok( 0 ) ;
		if( color_edit_work.yes ){
			color_edit_work.flag |= 2 ;
			cs_c_edit_def_name() ;
			cs_c_edit_save_name() ;
		}
	}
}

/* the letter's kind changed: capitals, small letters, figures, signs */
static void ce_name_02( void )
{
	Uint16 sw ;
	Sint8 c ;

	sw = op_swdata() & KEY_MP ;
	if( sw ){
		cs_snd_cur2( 0 ) ;
		c = color_edit_work.name[color_edit_work.cursor] ;
		if( c >= 65 ) c = 0 ;
		else if( c >= 33 ) c = 65 ;
		else if( c >= 16 ) c = 33 ;
		else c = 16 ;
		color_edit_work.name[color_edit_work.cursor] = c ;
	}
}

/* the colours, by step */
static void ce_pcng( void )
{
	static void ( *ce_col_jmp[] )( void ) = { ce_pcng_00, ce_pcng_01, omake_select } ;

	ce_col_jmp[Sys->r_no_6]() ;
}

/* a colour of the line chosen, copied onto another, or its parts edited */
static void ce_pcng_00( void )
{
	Uint16 sw ;
	int old ;
	int no ;

	sw = op_swdata() ;
	if( !sw ) return ;
	if( joy_cancel_ck_each( color_edit_work.side ) ){
		cs_snd_can( 0 ) ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		color_edit_work.rgb_mode = 0 ;
		color_edit_work.copy_no = 0 ;
		return ;
	}
	if( joy_ok_ck_each( color_edit_work.side ) ){
		cs_c_edit_plt_backup() ;
		cs_snd_ok( 0 ) ;
		Sys->r_no_6 ++ ;
		color_edit_work.copy_no = 0 ;
	}
	if( sw & KEY_START ){
		cs_snd_ok( 0 ) ;
		Sys->r_no_6 = 2 ;
		cs_c_edit_plt_backup() ;
		omake_init() ;
		return ;
	}
	old = color_edit_work.pal_no ;
	no = color_edit_work.pal_no - 1 ;
	if( sw & KEY_LEFT ) no = ( no + 14 ) % 15 ;
	else if( sw & KEY_RIGHT ) no = ( no + 1 ) % 15 ;
	color_edit_work.pal_no = no + 1 ;
	if( color_edit_work.pal_no != old ){
		cs_snd_cur2( 0 ) ;
		cs_c_edit_plt_kage() ;
	}
	if( sw & KEY_MP ){
		no = color_edit_work.copy_no ;
		if( no == color_edit_work.pal_no ){
			cs_snd_can( 0 ) ;
			color_edit_work.copy_no = 0 ;
		} else if( no ){
			cs_snd_ok( 0 ) ;
			ColorRam[0].trans_flag = 1 ;
			ColorRam[0].col[color_edit_work.pal_no] = ColorRam[0].col[color_edit_work.copy_no] ;
			color_edit_work.flag |= 1 ;
		}
	} else if( sw & KEY_LP ){
		cs_snd_ok( 0 ) ;
		color_edit_work.copy_no = color_edit_work.pal_no ;
	}
}

/* the colour's red, green or blue chosen and changed, or all three */
static void ce_pcng_01( void )
{
	Uint16 sw ;
	Uint16 *pal ;
	Uint16 *col ;
	Uint16 c ;
	Uint16 v ;
	int i ;

	if( Psw[Sys->cs_player_flag - 1].new & ( KEY_LP | KEY_MP ) ) color_edit_work.rgb_mode = 2 ;
	else color_edit_work.rgb_mode = 1 ;
	sw = op_swdata() ;
	if( !sw ) return ;
	if( joy_cancel_ck_each( color_edit_work.side ) ){
		cs_c_edit_plt_undo() ;
		cs_snd_can( 0 ) ;
		Sys->r_no_6 = 0 ;
		color_edit_work.rgb_mode = 0 ;
		return ;
	}
	if( joy_ok_ck_each( color_edit_work.side ) ){
		cs_c_edit_plt_backup() ;
		cs_snd_ok( 0 ) ;
		Sys->r_no_6 = 0 ;
		color_edit_work.flag |= 1 ;
		color_edit_work.rgb_mode = 0 ;
		return ;
	}
	if( sw & KEY_LEFT ){
		cs_snd_cur( 0 ) ;
		color_edit_work.rgb = ( color_edit_work.rgb + 2 ) % 3 ;
		return ;
	} else if( sw & KEY_RIGHT ){
		cs_snd_cur( 0 ) ;
		color_edit_work.rgb = ( color_edit_work.rgb + 1 ) % 3 ;
	} else {
		pal = ColorRam[0].col ;
		col = &pal[color_edit_work.pal_no] ;
		c = *col ;
		if( sw & KEY_UP ){
			v = *col >> shift_tbl[color_edit_work.rgb] & 31 ;
			if( v < 31 ){
				c = v << shift_tbl[color_edit_work.rgb] ^ *col ;
				v ++ ;
				c |= v << shift_tbl[color_edit_work.rgb] ;
			}
		} else if( sw & KEY_DOWN ){
			v = *col >> shift_tbl[color_edit_work.rgb] & 31 ;
			if( v > 0 ){
				c = v << shift_tbl[color_edit_work.rgb] ^ *col ;
				v -- ;
				c |= v << shift_tbl[color_edit_work.rgb] ;
			}
		} else if( sw & KEY_MP ){
			c = 0x8000 ;
			for( i = 0 ; i < 3 ; i ++ ){
				v = *col >> shift_tbl[i] & 31 ;
				if( v < 31 ) v ++ ;
				c |= v << shift_tbl[i] ;
			}
		} else if( sw & KEY_LP ){
			c = 0x8000 ;
			for( i = 0 ; i < 3 ; i ++ ){
				v = *col >> shift_tbl[i] & 31 ;
				if( v > 0 ) v -- ;
				c |= v << shift_tbl[i] ;
			}
		}
		if( *col != c ){
			cs_snd_cur2( 0 ) ;
			ColorRam[0].trans_flag = 1 ;
			pal[color_edit_work.pal_no] = c ;
		}
	}
}

/* which of the eight colours the edit is saved as, asking first when the line was changed */
static void ce_dcol( void )
{
	Uint16 sw ;
	Sint16 old ;

	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		cs_c_edit_plt_backup() ;
		cs_c_edit_plt_defcol() ;
	case 1:
		sw = op_swdata() ;
		if( !sw ) break ;
		old = color_edit_work.pl_color ;
		if( sw & KEY_LEFT ) color_edit_work.pl_color = ( color_edit_work.pl_color + 7 ) % 8 ;
		else if( sw & KEY_RIGHT ) color_edit_work.pl_color = ( color_edit_work.pl_color + 1 ) % 8 ;
		if( old != color_edit_work.pl_color ){
			cs_snd_cur2( 0 ) ;
			cs_c_edit_plt_defcol() ;
		}
		if( joy_cancel_ck_each( color_edit_work.side ) ){
			cs_snd_can( 0 ) ;
			cs_c_edit_plt_undo() ;
			Sys->r_no_6 = 0 ;
			Sys->r_no_5 = 0 ;
			return ;
		} else if( joy_ok_ck_each( color_edit_work.side ) ){
			cs_snd_ok( 0 ) ;
			if( color_edit_work.flag & 1 ){
				Sys->r_no_6 ++ ;
				color_edit_work.yes = 0 ;
			} else {
				Sys->r_no_6 = 0 ;
				Sys->r_no_5 = 0 ;
				player_work[color_edit_work.side].pl_color = color_edit_work.pl_color ;
				cs_c_edit_plt_init() ;
			}
		}
		break ;
	case 2:
		mes_window( 4, 1 ) ;
		sw = op_swdata() ;
		old = color_edit_work.yes ;
		if( !sw ) return ;
		if( sw & KEY_LEFT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
		else if( sw & KEY_RIGHT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
		if( old != color_edit_work.yes ) cs_snd_cur2( 0 ) ;
		if( joy_cancel_ck_each( color_edit_work.side ) ){
			cs_snd_can( 0 ) ;
			Sys->r_no_6 -- ;
		} else if( joy_ok_ck_each( color_edit_work.side ) ){
			cs_snd_ok( 0 ) ;
			if( color_edit_work.yes == 0 ){
				Sys->r_no_6 -- ;
				return ;
			}
			else {
				color_edit_work.flag |= 1 ;
				Sys->r_no_6 = 0 ;
				Sys->r_no_5 = 0 ;
				player_work[color_edit_work.side].pl_color = color_edit_work.pl_color ;
				cs_c_edit_plt_init() ;
			}
		}
		break ;
	}
}

/* the edit's screen set up again */
static void ce_reset_work( void )
{
	Work_init_all() ;
	Texture_Init() ;
	scene_file_set( SCENE_COL_EDIT ) ;
	scene_file_set( SCENE_COMMON ) ;
	cs_c_edit_plt_editinit() ;
	cs_c_edit_loadinit_name() ;
	sel_item00_set() ;
	ce_work_set() ;
	cs_c_edit_plt_kage() ;
	cs_c_edit_plt_makage() ;
}

/* the edits saved to the memory card */
static void ce_save( void )
{
	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		cs_c_edit_save_name() ;
		cs_c_edit_plt_save() ;
		memory_card_move_init() ;
		Sys->cnt_0 = 32 ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_OUT ) ;
		break ;
	case 1:
		if( !screen_fade_ck() ){
			Sys->r_no_6 ++ ;
			color_edit_work.card_on = 1 ;
			set_col_flag() ;
		}
		break ;
	case 2:
		if( memory_card_move( CARD_COL | CARD_SAVE ) ){
			Sys->r_no_6 ++ ;
			Sys->cnt_0 = 32 ;
			ce_reset_work() ;
			color_edit_work.card_on = 0 ;
			if( mc_w.result > 0 ){
				color_edit_work.opened = 0 ;
				color_edit_work.flag = 0 ;
				color_edit_work.saved = 1 ;
			} else ck_col_flag() ;
			screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		}
		break ;
	default:
		if( !screen_fade_ck() ){
			Sys->r_no_6 = 0 ;
			Sys->r_no_5 = 0 ;
			mes_window_ini() ;
		}
		break ;
	}
}

/* the edits loaded from the memory card */
static void ce_load( void )
{
	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		memory_card_move_init() ;
		cs_c_edit_save_name() ;
		cs_c_edit_plt_save() ;
		Sys->cnt_0 = 32 ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_OUT ) ;
		break ;
	case 1:
		if( !screen_fade_ck() ){
			Sys->r_no_6 ++ ;
			color_edit_work.card_on = 1 ;
		}
		break ;
	case 2:
		if( memory_card_move( CARD_COL | CARD_LOAD ) ){
			Sys->r_no_6 ++ ;
			color_edit_work.card_on = 0 ;
			if( mc_w.result > 0 ) color_edit_work.flag = 0 ;
			Sys->cnt_0 = 32 ;
			ce_reset_work() ;
			screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		}
		break ;
	default:
		if( !screen_fade_ck() ){
			Sys->r_no_6 = 0 ;
			Sys->r_no_5 = 0 ;
			mes_window_ini() ;
		}
		break ;
	}
}

/* another character chosen, asked first when the edit was not saved */
static void ce_ccng( void )
{
	Uint16 sw ;

	if( color_edit_work.flag == 0 ) Sys->r_no_4 = 7 ;
	else {
		mes_window( 0, 1 ) ;
		sw = op_swdata() ;
		if( !sw ) return ;
		if( ( sw & KEY_LEFT ) == KEY_LEFT || ( sw & KEY_RIGHT ) == KEY_RIGHT ){
			color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
			cs_snd_cur2( 0 ) ;
		} else if( joy_ok_ck_each( color_edit_work.side ) ){
			cs_snd_ok( 0 ) ;
			if( color_edit_work.yes == 1 ){
				Sys->r_no_4 = 7 ;
				return ;
			}
			Sys->r_no_5 = 0 ;
		} else if( joy_cancel_ck_each( color_edit_work.side ) ){
			cs_snd_can( 0 ) ;
			Sys->r_no_5 = 0 ;
		}
	}
}

/* back to the mode menu, asked first when the edit was not saved */
static void ce_exit( void )
{
	Uint16 sw ;
	Sint8 old ;

	if( color_edit_work.flag == 0 ){
		Sys->r_no_4 ++ ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
	} else {
		sw = op_swdata() ;
		mes_window( 1, 1 ) ;
		if( !sw ) return ;
		old = color_edit_work.yes ;
		if( ( sw & KEY_LEFT ) == KEY_LEFT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
		else if( ( sw & KEY_RIGHT ) == KEY_RIGHT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
		if( old != color_edit_work.yes ){
			cs_snd_cur2( 0 ) ;
			return ;
		}
		if( joy_cancel_ck_each( color_edit_work.side ) ){
			cs_snd_can( 0 ) ;
			Sys->r_no_5 = 0 ;
		} else if( joy_ok_ck_each( color_edit_work.side ) ){
			cs_snd_ok( 0 ) ;
			if( color_edit_work.yes == 1 ){
				Sys->r_no_4 ++ ;
				Sys->r_no_5 = 0 ;
				Sys->r_no_6 = 0 ;
			} else Sys->r_no_5 = 0 ;
		}
	}
}

/* the line edited set up from the side's colour: the file's, or the edit saved when it is past 7 */
static void cs_c_edit_plt_init( void )
{
	Sint32 *top ;
	Sint8 type ;
	Sint8 col ;
	Uint16 *c ;
	Sint8 i ;

	c = ColorRam[0].col ;
	ColorRam[0].trans_flag = 1 ;
	type = player_work[color_edit_work.side].pl_type ;
	col = player_work[color_edit_work.side].pl_color ;
	if( col <= 7 ){
		top = ( Sint32 * )RAM_ADRS( 0x0cbac000 ) ;
		cpsprpltset( ( Uint8 * )top + top[0], 0, 2 ) ;
		cpsprpltset( ( Uint8 * )top + top[0] + col * 64, 0, 1 ) ;
	} else memcpy( c, EditColor[type], 32 ) ;
	for( i = 1 ; i < sizeof( ColorRam[0].col ) / sizeof( Uint16 ) ; i ++ ) c[i] |= 0x8000 ;
	cs_c_edit_plt_kage() ;
	cs_c_edit_plt_backup() ;
}

/* the line edited stored for the save, the one it replaces kept in line 5 */
static void cs_c_edit_plt_save( void )
{
	Uint16 *c ;
	Sint8 type ;

	type = player_work[color_edit_work.side].pl_type ;
	c = ColorRam[0].col ;
	memcpy( ColorRam[5].col, EditColor[type], sizeof( ColorRam[5].col ) ) ;
	memcpy( EditColor[type], c, sizeof( EditColor[type] ) ) ;
	cs_c_edit_plt_backup() ;
}

/* the line edited set up from the edit saved */
static void cs_c_edit_plt_editinit( void )
{
	Sint32 *top ;
	Sint8 type ;
	Sint8 col ;
	Uint16 *c ;
	Sint8 i ;

	type = player_work[color_edit_work.side].pl_type ;
	c = ColorRam[0].col ;
	ColorRam[0].trans_flag = 1 ;
	col = player_work[color_edit_work.side].pl_color ;
	top = ( Sint32 * )RAM_ADRS( 0x0cbac000 ) ;
	cpsprpltset( ( Uint8 * )top + top[0], 0, 2 ) ;
	cpsprpltset( ( Uint8 * )top + top[0] + col * 64, 0, 1 ) ;
	memcpy( c, EditColor[type], 32 ) ;
	for( i = 1 ; i < sizeof( ColorRam[0].col ) / sizeof( Uint16 ) ; i ++ ) c[i] |= 0x8000 ;
	cs_c_edit_plt_backup() ;
}

/* the mark on the colour chosen, in line 2 */
static void cs_c_edit_plt_kage( void )
{
	Uint16 *col ;
	int i ;

	col = ColorRam[2].col ;
	ColorRam[2].trans_flag = 1 ;
	for( i = 1 ; i < 16 ; i ++ ){
		if( color_edit_work.pal_no == i ) col[i] = 0xffff ;
		else col[i] = 0x8000 ;
	}
}

/* the file's line for the colour chosen to save as (c and type are read and not used) */
static void cs_c_edit_plt_defcol( void )
{
	Sint32 *top ;
	Sint8 type ;
	Sint8 col ;
	Uint16 c ;

	c = ColorRam[0].col[0] ;
	ColorRam[0].trans_flag = 1 ;
	type = player_work[color_edit_work.side].pl_type ;
	col = color_edit_work.pl_color ;
	top = ( Sint32 * )RAM_ADRS( 0x0cbac000 ) ;
	cpsprpltset( ( Uint8 * )top + top[0] + col * 64, 0, 1 ) ;
}

/* line 3 cleared */
static void cs_c_edit_plt_makage( void )
{
	Uint16 *col ;
	int i ;

	col = ColorRam[3].col ;
	ColorRam[3].trans_flag = 1 ;
	for( i = 1 ; i < 16 ; i ++ ) col[i] = 0x8000 ;
}

/* the line edited kept in line 4 */
static void cs_c_edit_plt_backup( void )
{
	Uint16 *dst, *src ;

	src = ColorRam[0].col ;
	dst = ColorRam[4].col ;
	memcpy( dst, src, 32 ) ;
}

/* and given back */
static void cs_c_edit_plt_undo( void )
{
	Uint16 *dst, *src ;

	dst = ColorRam[0].col ;
	src = ColorRam[4].col ;
	ColorRam[0].trans_flag = 1 ;
	memcpy( dst, src, 32 ) ;
}

/* the screen's pieces, and the character shown */
static void ce_work_set( void )
{
	PLAYER_WORK *w ;
	CE_OBJ *p ;
	int i ;

	for( i = 0 ; ; i ++ ){
		p = &ce_obj_tbl[i] ;
		if( p->model < 0 ) break ;
		if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
		w->jmp_addr = ce_work_move ;
		w->id = p->no ;
		w->type = p->kind ;
		w->rate_x = p->model ;
		w->obj_no = p->model ;
		w->obj = scene_head->obj[p->model] ;
		w->in_screen = 1 ;
	}
	if( !( w = Pull_work( NULL, 5, 1 ) ) ) return ;
	w->jmp_addr = edit_player ;
	w->type = player_work[color_edit_work.side].pl_type ;
}

/* a piece run by its kind */
static void ce_work_move( PLAYER_WORK *w )
{
	static void ( *ce_obj_jmp[] )( PLAYER_WORK *w ) = {
		ce_work_mov00, ce_work_mov01, ce_work_mov02, ce_work_mov03, ce_work_mov04, ce_work_mov05, ce_work_mov06,
		ce_work_mov07, ce_work_mov08, ce_work_mov09, ce_work_mov0a, ce_work_mov0b, ce_work_mov0c,
		ce_work_mov0d,
	} ;

	/* a model's bytes: type its routine (ce_obj_jmp); id and type0 the colour or slider it shows */
	ce_obj_jmp[w->type]( w ) ;
}

/* nothing to do */
static void ce_work_mov00( PLAYER_WORK *w )
{
}

/* a colour of the line, drawn in it */
static void ce_work_mov01( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 r ;
	Uint16 g ;
	Uint16 b ;

	w->draw_type = OBJ_FADE ;
	col = ColorRam[0].col ;
	r = col[w->id] >> shift_tbl[0] & 31 ;
	g = col[w->id] >> shift_tbl[1] & 31 ;
	b = col[w->id] >> shift_tbl[2] & 31 ;
	w->col.r = r * ( 1.0f / 31.0f ) ;
	w->col.g = g * ( 1.0f / 31.0f ) ;
	w->col.b = b * ( 1.0f / 31.0f ) ;
}

/* a digit of a part of the colour chosen, run by its step */
static void ce_work_mov02( PLAYER_WORK *w )
{
	static void ( *ce_obj_2_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov02_00, ce_work_mov02_01 } ;

	ce_obj_2_jmp[w->routine_0]( w ) ;
}

/* set up, then as below */
static void ce_work_mov02_00( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 v ;
	Sint16 n ;

	w->routine_0 ++ ;
	w->draw_type = OBJ_POS | OBJ_FADE ;
	w->pos = ce_num_pos[w->id] ;
	w->type0 = w->id / 2 ;
	w->col.r = w->col.g = w->col.b = 0.5f ;
	col = ColorRam[0].col ;
	v = col[color_edit_work.pal_no] >> shift_tbl[w->type0] & 31 ;
	if( !( w->id % 2 ) ) n = v / 10 ;
	else n = v % 10 ;
	w->obj_no = w->rate_x + n ;
	w->obj = scene_head->obj[( Sint16 )( w->rate_x + n )] ;	/* the model's number, as obj_no holds it */
}

/* the digit, lit while the parts are edited */
static void ce_work_mov02_01( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 v ;
	Sint16 n ;

	if( Sys->r_no_5 != 2 ){
		w->col.r = w->col.g = w->col.b = 0.5f ;
		return ;
	}
	w->col.r = w->col.g = w->col.b = 1.0f ;
	col = ColorRam[0].col ;
	v = col[color_edit_work.pal_no] >> shift_tbl[w->type0] & 31 ;
	if( !( w->id % 2 ) ) n = v / 10 ;
	else n = v % 10 ;
	w->obj_no = w->rate_x + n ;
	w->obj = scene_head->obj[( Sint16 )( w->rate_x + n )] ;	/* the model's number, as obj_no holds it */
}

/* a choice of the menu: its name, or the frame round it */
static void ce_work_mov03( PLAYER_WORK *w )
{
	static void ( *ce_obj_3_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov03_00, ce_work_mov03_01 } ;
	int i ;

	i = w->id / 16 ;
	ce_obj_3_jmp[i]( w ) ;
}

/* the name, lit under the cursor */
static void ce_work_mov03_00( PLAYER_WORK *w )
{
	int no ;

	no = w->id % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		w->pos = ce_sub_pos[1] ;
	case 1:
		w->col.r = w->col.g = w->col.b = color_edit_work.item == no ? 1.0f : 0.5f ;
		break ;
	}
}

/* the frame: it pulses under the cursor, and blinks while its choice runs */
static void ce_work_mov03_01( PLAYER_WORK *w )
{
	NLCOLOR col = { 1.0f, 1.0f, 0.19f, 0.0f } ;
	int no ;

	no = w->id % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		w->col = col ;
		w->pos = ce_sub_pos[2] ;
		w->timer0 = 16 ;
		w->acc.x = 1.0f / -w->timer0 ;
	case 1:
		if( Sys->r_no_5 == no ){
			w->routine_0 ++ ;
			w->col.a = 1.0f ;
			w->timer0 = 16 ;
			w->timer1 = 16 ;
			w->acc.x = 1.0f / -w->timer0 ;
			break ;
		}
		if( -- w->timer0 <= 0 ){
			w->timer0 = 16 ;
			w->acc.x = -w->acc.x * 1.0f ;
		}
		w->col.a = w->col.a + w->acc.x ;
		if( color_edit_work.item != no ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	case 2:
		if( -- w->timer1 <= 0 ){
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		} else if( Sys->r_no_5 != no ){
			w->routine_0 -- ;
			w->in_screen = 1 ;
		} else w->in_screen = w->timer1 / 2 % 2 ;
		break ;
	case 3:
		if( Sys->r_no_5 != no ) w->routine_0 = 1 ;
		break ;
	}
}

/* a bar of a part of the colour chosen, run by its step */
static void ce_work_mov04( PLAYER_WORK *w )
{
	static void ( *ce_obj_4_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov04_00, ce_work_mov04_01 } ;

	ce_obj_4_jmp[w->routine_0]( w ) ;
}

/* set up, then as below */
static void ce_work_mov04_00( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
	w->pos = ce_rgb_pos[w->id] ;
	w->scale = ce_bar_tbl[0] ;
	ce_work_mov04_01( w ) ;
}

/* the bar as long as its part, lit while it is edited */
static void ce_work_mov04_01( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 v ;

	if( color_edit_work.rgb_mode == 1 && w->id == color_edit_work.rgb || color_edit_work.rgb_mode == 2 ) w->col.r = w->col.g = w->col.b = 1.0f ;
	else w->col.r = w->col.g = w->col.b = 0.5f ;
	col = ColorRam[0].col ;
	v = col[color_edit_work.pal_no] >> shift_tbl[w->id] & 31 ;
	w->scale.y = ce_bar_tbl[1].y * v ;
}

/* a part's name, run by its step */
static void ce_work_mov05( PLAYER_WORK *w )
{
	static void ( *ce_obj_5_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov05_00, ce_work_mov05_01 } ;

	ce_obj_5_jmp[w->routine_0]( w ) ;
}

/* set up */
static void ce_work_mov05_00( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->draw_type = OBJ_FADE ;
	w->col.r = w->col.g = w->col.b = 0.5f ;
}

/* lit while the part is edited */
static void ce_work_mov05_01( PLAYER_WORK *w )
{
	if( !color_edit_work.rgb_mode ){
		w->col.r = w->col.g = w->col.b = 0.5f ;
		return ;
	}
	if( color_edit_work.rgb_mode == 1 && w->id == color_edit_work.rgb || color_edit_work.rgb_mode == 2 ) w->col.r = w->col.g = w->col.b = 1.0f ;
	else w->col.r = w->col.g = w->col.b = 0.5f ;
}

/* the cursor on the line's colours, and the mark on the one copied, run by its step */
static void ce_work_mov06( PLAYER_WORK *w )
{
	static void ( *ce_obj_6_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov06_00, ce_work_mov06_01 } ;

	ce_obj_6_jmp[w->routine_0]( w ) ;
}

/* set up */
static void ce_work_mov06_00( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->draw_type = OBJ_POS ;
	w->pos = ce_pal_pos[color_edit_work.pal_no] ;
	w->in_screen = 0 ;
	if( w->id ){
		w->draw_type |= OBJ_FADE ;
		w->col.r = 0.0f ;
		w->col.g = 0.0f ;
		w->col.b = 1.0f ;
	}
}

/* shown while the colours are chosen: the cursor on the one chosen, the mark blinking on the one copied */
static void ce_work_mov06_01( PLAYER_WORK *w )
{
	Float c ;

	if( Sys->r_no_5 != 2 ){
		w->in_screen = 0 ;
		return ;
	}
	if( !w->id ){
		w->in_screen = 1 ;
		w->pos = ce_pal_pos[color_edit_work.pal_no] ;
	} else if( color_edit_work.copy_no ){
		w->pos = ce_pal_pos[color_edit_work.copy_no] ;
		w->pos.z -= 0.2f ;
		w->timer0 ++ ;
		w->in_screen = 1 ;
		c = w->timer0 / 30 % 2 ? 0.8f : 0.5f ;
		w->col.r = c ;
		w->col.g = c ;
	} else {
		w->timer0 = 0 ;
		w->in_screen = 0 ;
	}
}

/* the colours' title, lit while they are chosen */
static void ce_work_mov07( PLAYER_WORK *w )
{
	w->draw_type = OBJ_FADE ;
	w->col.r = w->col.g = w->col.b = Sys->r_no_5 == 2 ? 1.0f : 0.5f ;
}

/* the name's letters and marks, run by its step */
static void ce_work_mov08( PLAYER_WORK *w )
{
	static void ( *ce_obj_8_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov08_00, ce_work_mov08_01 } ;

	ce_obj_8_jmp[w->routine_0]( w ) ;
}

/* set up: the cursor on the letter edited, or a mark */
static void ce_work_mov08_00( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	if( !w->id ){
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->pos = ce_letter_pos[color_edit_work.cursor] ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		w->type0 = color_edit_work.cursor ;
	} else {
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->pos = ce_sub_pos[w->id - 1] ;
		w->col.r = w->col.g = w->col.b = 0.5f ;
	}
}

/* then by which it is */
static void ce_work_mov08_01( PLAYER_WORK *w )
{
	static void ( *ce_obj_8_1_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov08_01_00, ce_work_mov08_01_01, ce_work_mov08_01_02 } ;

	ce_obj_8_1_jmp[w->id]( w ) ;
}

/* the cursor, blinking on the letter edited while the name is */
static void ce_work_mov08_01_00( PLAYER_WORK *w )
{
	if( Sys->r_no_5 != 1 ){
		w->in_screen = 0 ;
		w->timer0 = 0 ;
		return ;
	}
	if( w->type0 != color_edit_work.cursor ){
		w->timer0 = 0 ;
		w->type0 = color_edit_work.cursor ;
	}
	w->timer0 ++ ;
	w->pos = ce_letter_pos[color_edit_work.cursor] ;
	if( !( w->timer0 / 30 % 2 ) ) w->in_screen = 1 ;
	else w->in_screen = 0 ;
}

/* a mark lit while the name is edited */
static void ce_work_mov08_01_01( PLAYER_WORK *w )
{
	w->col.r = w->col.g = w->col.b = Sys->r_no_5 != 1 ? 0.5f : 1.0f ;
}

/* and one lit under the cursor */
static void ce_work_mov08_01_02( PLAYER_WORK *w )
{
	w->col.r = w->col.g = w->col.b = color_edit_work.item != 1 ? 0.5f : 1.0f ;
}

/* the colour's swatch and its title, by which it is; drawn in its own colour */
static void ce_work_mov09( PLAYER_WORK *w )
{
	static void ( *ce_obj_9_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov09_00, ce_work_mov09_01 } ;

	ce_obj_9_jmp[w->id]( w ) ;
	w->draw_type = OBJ_FADE ;
}

/* the title, lit while the colours are chosen */
static void ce_work_mov09_00( PLAYER_WORK *w )
{
	w->col.r = w->col.g = w->col.b = Sys->r_no_5 == 2 ? 1.0f : 0.5f ;
}

/* the swatch, in the colour chosen; dim while the colours are not chosen */
static void ce_work_mov09_01( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 r, g, b ;

	col = ColorRam[0].col ;
	r = col[color_edit_work.pal_no] >> shift_tbl[0] & 31 ;
	g = col[color_edit_work.pal_no] >> shift_tbl[1] & 31 ;
	b = col[color_edit_work.pal_no] >> shift_tbl[2] & 31 ;
	w->col.r = r * ( 1.0f / 31.0f ) ;
	w->col.g = g * ( 1.0f / 31.0f ) ;
	w->col.b = b * ( 1.0f / 31.0f ) ;
	if( Sys->r_no_5 != 2 ){
		w->col.r *= 0.5f ;
		w->col.g *= 0.5f ;
		w->col.b *= 0.5f ;
	}
}

/* an arrow by the menu's choices (id: its place by two and its way), pushed as the side's stick is */
static void ce_work_mov0a( PLAYER_WORK *w )
{
	Sint8 h, m ;
	Uint16 key ;

	h = w->id / 2 ;
	m = w->id % 2 ;
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->draw_type |= OBJ_POS | OBJ_TRNSL ;
		w->routine_1 = 0 ;
		w->pos.x = w->pos.y = w->pos.z = 0.0f ;
		w->spd = w->pos ;
		w->col.a = 1.0f ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		w->in_screen = 0 ;
	}
	if( Sys->r_no_5 != 3 ){
		w->in_screen = 0 ;
		w->routine_3 = 1 ;
		arrow_flash_move2( w, m ) ;
	} else {
		w->in_screen = 1 ;
		if( h == 0 ) return ;
		w->pos.z = -0.01f ;
		key = player_work[color_edit_work.side].sys_sw_buff->new ;
		if( ( key & KEY_LEFT ) && m == 0 || ( key & KEY_RIGHT ) && m == 1 ) w->routine_3 = 0 ;
		else w->routine_3 = 1 ;
		arrow_flash_move2( w, m ) ;
	}
}

/* the line's arrows, lit while the stick is pushed their way as the colours are chosen */
static void ce_work_mov0b( PLAYER_WORK *w )
{
	Uint16 key ;

	key = player_work[color_edit_work.side].sys_sw_buff->new & ( KEY_LEFT | KEY_RIGHT ) ;
	w->in_screen = 0 ;
	if( Sys->r_no_5 == 2 ){
		if( key == KEY_LEFT && w->id == 0 ) w->in_screen = 1 ;
		else if( key == KEY_RIGHT && w->id == 1 ) w->in_screen = 1 ;
	}
}

/* the screen's other pieces; the edit's mark lit while a colour is edited */
static void ce_work_mov0c( PLAYER_WORK *w )
{
	static Sint8 ce_obj_12_pos[] = { 3, 4, 5, 6, 7 } ;

	if( !w->routine_0 ){
		w->draw_type |= OBJ_POS ;
		w->pos = ce_sub_pos[ce_obj_12_pos[w->id]] ;
		w->in_screen = 1 ;
	}
	if( w->id == 1 ){
		w->draw_type |= OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 0.5f ;
		if( color_edit_work.rgb_mode ) w->col.r = w->col.g = w->col.b = 1.0f ;
	}
}

/* a mark on each of the line's colours, blinking on those tool_mask has */
static void ce_work_mov0d( PLAYER_WORK *w )
{
	Float c ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		w->pos = ce_pal_pos[w->id] ;
		w->pos.z -= w->id * 0.01f + 0.2f ;
		w->col.r = 8.0f ;
		c = 1.0f ;
		w->col.g = c ;
		w->col.b = 8.0f ;
		w->scale.x = 0.7f ;
		w->scale.y = 0.65f ;
		w->scale.z = c ;
		w->timer0 = 0 ;
		w->in_screen = 0 ;
	}
	w->timer0 ++ ;
	w->in_screen = 0 ;
	if( !color_edit_work.tool_mask ) return ;
	if( color_edit_work.tool_mask & 1 << w->id ){
		c = w->timer0 / 30 % 2 ? 0.8f : 0.5f ;
		w->col.b = w->col.r = c ;
		w->in_screen = 1 ;
	}
}

/* the character shown (type); some have a second model */
static void edit_player( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->in_screen = 1 ;
		w->draw_type = OBJ_SPR_TBL ;
		if( w->type == 8 || w->type == 42 || w->type == 43 || w->type == 39 ) w->obj_no = 1 ;
		else w->obj_no = 0 ;
		w->routine_0 ++ ;
		w->pos.z = 12.0f ;
	}
}

/* a colour made grey: each part the parts' mean */
static Uint16 edit_sp_set_00( Uint16 c )
{
	Uint8 v[3] ;
	Uint8 shift[4] = { 10, 5, 0 } ;
	Uint16 g ;
	Uint16 n ;
	Sint16 i ;

	for( i = 0 ; i < 3 ; i ++ ) v[i] = c >> shift[i] & 31 ;
	if( 0 ) g = ( v[0] + v[1] + v[2] ) / 3 ;	/* left out of the build */
	g = ( v[0] + v[1] + v[2] ) / 3 ;
	n = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ) n |= g << shift[i] ;
	return n ;
}

/* a colour's negative */
static Uint16 edit_sp_set_01( Uint16 c )
{
	Uint8 v[3] ;
	Uint8 shift[4] = { 10, 5, 0 } ;
	Uint16 n ;
	Uint8 neg ;
	Sint16 i ;

	n = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		v[i] = c >> shift[i] & 31 ;
		neg = 31 - v[i] ;
		n |= neg << shift[i] ;
	}
	return n ;
}

/* the name: the one saved for an extra colour, else the character's own */
static void cs_c_edit_init_name( void )
{
	Sint8 type = player_work[color_edit_work.side].pl_type ;
	Sint8 col = player_work[color_edit_work.side].pl_color ;

	if( col <= 7 ) memcpy( color_edit_work.name, pl_name_code[type], 8 ) ;
	else memcpy( color_edit_work.name, PlayerName[type], 8 ) ;
}

/* the name put back as it was kept */
static void cs_c_edit_loadinit_name( void )
{
	Sint8 type = player_work[color_edit_work.side].pl_type ;

	memcpy( color_edit_work.name, PlayerName[type], 8 ) ;
}

/* the name kept */
static void cs_c_edit_save_name( void )
{
	Sint8 type = player_work[color_edit_work.side].pl_type ;

	memcpy( &PlayerName[type][0], color_edit_work.name, 8 ) ;
}

/* the name the character starts with */
static void cs_c_edit_def_name( void )
{
	Sint8 type = player_work[color_edit_work.side].pl_type ;

	memcpy( color_edit_work.name, pl_name_code[type], 8 ) ;
}

/* the name written out, lit while it is edited */
static void cs_c_edit_draw_name( void )
{
	char s[4] ;
	Sint32 col ;
	Sint16 i ;

	if( Sys->r_no_5 == 1 ) col = 16 ;
	else col = 19 ;
	for( i = 0 ; i < 8 ; i ++ ){
		no2codeOne( color_edit_work.name[i], s ) ;
		GTrPrint( i * 16 + 276, 345, col, "%s", s ) ;
	}
}

/* the character's extra colours opened by the save */
static void set_col_flag( void )
{
	Sint8 q = player_work[color_edit_work.side].pl_type / 32 ;
	Sint8 b = player_work[color_edit_work.side].pl_type % 32 ;

	if( !( col_open_bit[q] & 1 << b ) ) color_edit_work.opened = 1 ;
	col_open_bit[q] |= 1 << b ;
	Sys->col_player[q] |= 1 << b ;
}

/* the save failed: the extra colours shut again if it opened them, and the line put back */
static void ck_col_flag( void )
{
	Sint8 q = player_work[color_edit_work.side].pl_type / 32 ;
	Sint8 b = player_work[color_edit_work.side].pl_type % 32 ;

	if( color_edit_work.opened ){
		col_open_bit[q] &= ~( 1 << b ) ;
		Sys->col_player[q] &= ~( 1 << b ) ;
	}
	color_edit_work.opened = 0 ;
	memcpy( EditColor[color_edit_work.pl_type], ColorRam[5].col, sizeof( EditColor[color_edit_work.pl_type] ) ) ;
}

/* a message in a box (no: which), with the yes and no under it if yesno */
static void mes_window( Sint8 no, int yesno )
{
	static char *ce_msg_0[] = {	/* the colour and name made are lost: back to the select? */
		"作成中のカラーや名前は破棄されますが",
		"キャラクター選択画面に戻りますか？",
	} ;
	static char *ce_msg_1[] = {	/* the colour and name made are lost: leave the colour edit? */
		"作成中のカラーや名前は破棄されますが",
		"COLOR EDIT MODEを終了しますか？",
	} ;
	static char *ce_msg_2[] = {	/* the name made is lost: back to the first name? */
		"作成中の名前は破棄されますが",
		"初期の名前に戻しますか？",
	} ;
	static char *ce_msg_3[] = {	/* the colour and name made are used when the character is chosen with START */
		"作成されたカラーや名前は",
		"              でキャラクターを",
		"選択すると使用することができます",
		"スタートボタン                ",	/* drawn over the second line in its own colour */
	} ;
	static char *ce_msg_4[] = {	/* the colour made is lost: change to this colour? */
		"作成中のカラーは破棄されますが",
		"このカラーに変更しますか？",
	} ;
	static char **ce_msg_tbl[] = { ce_msg_0, ce_msg_1, ce_msg_2, ce_msg_3, ce_msg_4 } ;
	static Uint8 ce_msg_lines[] = { 2, 2, 2, 3, 2 } ;
	Sint8 lines ;
	Float x0, y0, x, y, h ;
	Sint8 i ;
	int len ;

	lines = ce_msg_lines[no] ;
	x0 = 120.0f ;
	y = 200.0f ;
	y0 = y ;
	font_col_set( FONT_WHITE ) ;
	if( 0 ) font_col_set( FONT_WHITE ) ;	/* left out of the build */
	for( i = 0 ; i < lines ; i ++, y += 20.0f ){
		len = strlen( ce_msg_tbl[no][i] ) ;
		x = ( 40 - len ) * 5 + x0 ;
		font_print( x, y, 2.0f, ce_msg_tbl[no][i] ) ;
		if( no == 3 && i == 1 ){
			font_col_set( 5 ) ;
			font_print( x, y, 2.0f, ce_msg_tbl[no][lines] ) ;
			font_col_set( FONT_WHITE ) ;
		}
	}
	h = lines * 20.0f ;
	if( yesno ){
		mes_yesno_put( y + 20.0f ) ;
		h += 40.0f ;
	}
	mes_window_sub( 114.0f, y0 - 6.0f, 11.0f, 412.0f, h + 12.0f, 0xff000000 ) ;
	mes_window_sub( 112.0f, y0 - 8.0f, 11.1f, 416.0f, h + 16.0f, 0xffffffff ) ;
}

/* the yes and no, the one chosen lit */
static void mes_yesno_put( Float y )
{
	static char *ce_yes_str[] = { "YES", " NO" } ;
	Sint32 col[2] = { 17, 17 } ;
	int i ;
	Float x ;

	if( !color_edit_work.yes ) col[0] = 20 ;
	else col[1] = 20 ;
	GTrPrint( 315, y, 16, "/" ) ;
	x = 260.0f ;
	for( i = 0 ; i < 2 ; i ++ ) GTrPrint( i * 60 + x + 10.0f, y, col[i], ce_yes_str[i] ) ;
}

/* a box from x, y, w across and h down */
static void mes_window_sub( Float x, Float y, Float z, Float w, Float h, Uint32 col )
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

/* the font as the edit draws it */
static void mes_window_ini( void )
{
	nfInit( 0 ) ;
}

static char *ce_tool_name[] = {	/* the tools, in their order */
	" NAME COPY", " COLOR COPY", " MONOCHROME", " NEGATIVE", " BRIGHTNESS",
	" RGB", " INITIALIZE", " SELECT", " EXIT",
} ;

/* the tools started, the first chosen */
static void omake_init( void )
{
	omakeram_set() ;
	Sys->cnt_1 = 0 ;
	color_edit_work.copy_no = 0 ;
	color_edit_work.rgb = 0 ;
	color_edit_work.tool = 0 ;
	color_edit_work.add_r = 0 ;
	color_edit_work.add_g = 0 ;
	color_edit_work.add_b = 0 ;
	color_edit_work.tool_mask = 0 ;
	color_edit_work.flag_keep = color_edit_work.flag ;
	omake_menu_ini() ;
}

/* the tools: one chosen with the stick and run, or leave */
static void omake_select( void )
{
	Uint16 sw ;

	omake_window() ;
	sw = op_swdata() ;
	if( !sw ) return ;
	if( !Sys->cnt_1 ){
		if( ( sw & KEY_UP ) == KEY_UP ){
			cs_snd_cur( 0 ) ;
			color_edit_work.tool = ( color_edit_work.tool + 8 ) % 9 ;
			omake_menu_ini() ;
		} else if( ( sw & KEY_DOWN ) == KEY_DOWN ){
			cs_snd_cur( 0 ) ;
			color_edit_work.tool = ( color_edit_work.tool + 1 ) % 9 ;
			omake_menu_ini() ;
		}
		if( joy_cancel_ck_each( color_edit_work.side ) ){
			if( color_edit_work.tool == 8 ) return ;
			cs_snd_can( 0 ) ;
			color_edit_work.tool = 8 ;
			omake_menu_ini() ;
		} else if( joy_ok_ck_each( color_edit_work.side ) && color_edit_work.tool == 8 ){
			cs_snd_ok( 0 ) ;
			cs_c_edit_plt_backup() ;
			omake_exit_set() ;
			Sys->r_no_6 = 0 ;
			return ;
		} else if( ( sw & KEY_START ) == KEY_START ){
			cs_snd_ok( 0 ) ;
			cs_c_edit_plt_backup() ;
			omake_exit_set() ;
			Sys->r_no_6 = 0 ;
			return ;
		}
	}
	if( color_edit_work.tool != 8 ) omake_set() ;
}

/* the tools left */
static void omake_exit_set( void )
{
	color_edit_work.copy_no = 0 ;
	color_edit_work.rgb = 0 ;
	color_edit_work.tool_mask = 0 ;
	color_edit_work.yes = 0 ;
	Sys->cnt_1 = 0 ;
}

/* a tool chosen: set up for it */
static void omake_menu_ini( void )
{
	static void ( *ce_tool_set_jmp[] )( void ) = {
		omake_set00ini, omake_set00ini, omake_setxxini, omake_setxxini,
		omake_setxxini, omake_set05ini, omake_setxxini, omake_setxxini,
	} ;

	ce_tool_set_jmp[color_edit_work.tool]() ;
	omakeram_set() ;
}

/* the copies start on the character's own */
static void omake_set00ini( void )
{
	color_edit_work.yes = color_edit_work.pl_type ;
}

/* the parts' levels from 0 */
static void omake_set05ini( void )
{
	color_edit_work.yes = 0 ;
	color_edit_work.rgb = 0 ;
	color_edit_work.add_r = color_edit_work.add_g = color_edit_work.add_b = 0 ;
}

/* the others start on their first choice */
static void omake_setxxini( void )
{
	color_edit_work.yes = 0 ;
}

/* the tool chosen run */
static void omake_set( void )
{
	static void ( *omake_jmp_tbl[] )( void ) = {
		omake_set00, omake_set01, omake_set02, omake_set03,
		omake_set04, omake_set05, omake_setxx, omake_set07,
	} ;

	omake_jmp_tbl[color_edit_work.tool]() ;
}

/* the name copy: the name of a character chosen with the stick */
static void omake_set00( void )
{
	Uint16 sw ;
	Sint8 old ;

	sw = op_swdata() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	old = color_edit_work.yes ;
	if( sw & KEY_LEFT ){
		color_edit_work.yes = ( color_edit_work.yes + 47 ) % 48 ;
		if( !SEL_BIT( Sys->use_player, color_edit_work.yes ) ){
			color_edit_work.yes = ( color_edit_work.yes + 47 ) % 48 ;
			if( !SEL_BIT( Sys->use_player, color_edit_work.yes ) ) color_edit_work.yes = ( color_edit_work.yes + 47 ) % 48 ;
		}
		cs_snd_cur2( 0 ) ;
	} else {
		color_edit_work.yes = ( color_edit_work.yes + 1 ) % 48 ;
		if( !SEL_BIT( Sys->use_player, color_edit_work.yes ) ){
			color_edit_work.yes = ( color_edit_work.yes + 1 ) % 48 ;
			if( !SEL_BIT( Sys->use_player, color_edit_work.yes ) ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 48 ;
		}
		cs_snd_cur2( 0 ) ;
	}
	if( old != color_edit_work.yes ){
		memcpy( color_edit_work.name, PlayerName[color_edit_work.yes], 8 ) ;
		color_edit_work.flag |= 2 ;
	}
}

/* the colour copy: the line of a character chosen with the stick, its own as it was */
static void omake_set01( void )
{
	Uint16 sw ;
	Sint8 old ;

	sw = op_swdata() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	old = color_edit_work.yes ;
	if( sw & KEY_LEFT ){
		color_edit_work.yes = ( color_edit_work.yes + 47 ) % 48 ;
		if( !SEL_BIT( Sys->use_player, color_edit_work.yes ) ){
			color_edit_work.yes = ( color_edit_work.yes + 47 ) % 48 ;
			if( !SEL_BIT( Sys->use_player, color_edit_work.yes ) ) color_edit_work.yes = ( color_edit_work.yes + 47 ) % 48 ;
		}
		cs_snd_cur2( 0 ) ;
	} else {
		color_edit_work.yes = ( color_edit_work.yes + 1 ) % 48 ;
		if( !SEL_BIT( Sys->use_player, color_edit_work.yes ) ){
			color_edit_work.yes = ( color_edit_work.yes + 1 ) % 48 ;
			if( !SEL_BIT( Sys->use_player, color_edit_work.yes ) ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 48 ;
		}
		cs_snd_cur2( 0 ) ;
	}
	if( old != color_edit_work.yes ){
		ColorRam[0].trans_flag = 1 ;
		if( color_edit_work.pl_type == color_edit_work.yes ) memcpy( ColorRam[0].col, ColorRam[5].col, sizeof( ColorRam[0].col ) ) ;
		else {
			memcpy( ColorRam[0].col, EditColor[color_edit_work.yes], sizeof( ColorRam[0].col ) ) ;
			color_edit_work.flag |= 1 ;
		}
	}
}

/* the monochrome: on or off */
static void omake_set02( void )
{
	Uint16 sw ;
	int i ;

	sw = op_swdata() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	if( sw & KEY_LEFT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
	else color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
	cs_snd_cur2( 0 ) ;
	ColorRam[0].trans_flag = 1 ;
	if( color_edit_work.yes ){
		color_edit_work.flag |= 1 ;
		for( i = 1 ; i < 16 ; i ++ ){
			if( !color_edit_work.tool_mask || color_edit_work.tool_mask & 1 << i ) ColorRam[0].col[i] = edit_sp_set_00( ColorRam[0].col[i] ) ;
		}
	} else memcpy( ColorRam[0].col, ColorRam[5].col, sizeof( ColorRam[0].col ) ) ;
}

/* the negative: on or off */
static void omake_set03( void )
{
	Uint16 sw ;
	int i ;

	sw = op_swdata() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	if( sw & KEY_LEFT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
	else color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
	cs_snd_cur2( 0 ) ;
	ColorRam[0].trans_flag = 1 ;
	if( color_edit_work.yes ){
		color_edit_work.flag |= 1 ;
		for( i = 1 ; i < 16 ; i ++ ){
			if( !color_edit_work.tool_mask || color_edit_work.tool_mask & 1 << i ) ColorRam[0].col[i] = edit_sp_set_01( ColorRam[0].col[i] ) ;
		}
	} else memcpy( ColorRam[0].col, ColorRam[5].col, sizeof( ColorRam[0].col ) ) ;
}

/* the brightness: -31 to 31, the same for each part */
static void omake_set04( void )
{
	Uint16 sw ;
	int i ;
	Uint16 *col ;

	sw = op_swdata() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	if( ( sw & KEY_LEFT ) && color_edit_work.yes > -31 ){
		color_edit_work.yes -- ;
		cs_snd_cur2( 0 ) ;
		color_edit_work.flag |= 1 ;
	} else if( ( sw & KEY_RIGHT ) && color_edit_work.yes < 31 ){
		color_edit_work.yes ++ ;
		cs_snd_cur2( 0 ) ;
		color_edit_work.flag |= 1 ;
	}
	col = ColorRam[0].col ;
	ColorRam[0].trans_flag = 1 ;
	color_edit_work.add_r = color_edit_work.add_g = color_edit_work.add_b = color_edit_work.yes ;
	for( i = 1 ; i < 16 ; i ++ ){
		if( !color_edit_work.tool_mask || color_edit_work.tool_mask & 1 << i ) col[i] = omake_set04_sub( ColorRam[5].col[i] ) ;
	}
}

/* the RGB: a part chosen, then its level, -31 to 31 */
static void omake_set05( void )
{
	Uint16 sw ;
	Sint8 chg ;
	int i ;
	Uint16 *col ;

	if( joy_ok_ck_each( color_edit_work.side ) || joy_cancel_ck_each( color_edit_work.side ) ){
		if( !Sys->cnt_1 ) Sys->cnt_1 = 1 ;
		else Sys->cnt_1 = 0 ;
		if( joy_ok_ck_each( color_edit_work.side ) ) cs_snd_ok( 0 ) ;
		else if( joy_cancel_ck_each( color_edit_work.side ) ) cs_snd_can( 0 ) ;
		return ;
	}
	sw = op_swdata() ;
	if( Sys->cnt_1 ){
		if( ( sw & KEY_UP ) == KEY_UP ){
			color_edit_work.rgb = ( color_edit_work.rgb + 2 ) % 3 ;
			cs_snd_cur( 0 ) ;
			color_edit_work.flag |= 1 ;
		} else if( ( sw & KEY_DOWN ) == KEY_DOWN ){
			color_edit_work.rgb = ( color_edit_work.rgb + 1 ) % 3 ;
			cs_snd_cur( 0 ) ;
			color_edit_work.flag |= 1 ;
		}
	}
	sw &= 12 ;
	if( !sw ) return ;
	if( sw & ( KEY_LEFT | KEY_RIGHT ) ) Sys->cnt_1 = 1 ;
	chg = 0 ;
	if( sw & KEY_LEFT ){
		if( color_edit_work.rgb == 0 && color_edit_work.add_r > -31 ){
			color_edit_work.add_r -- ;
			chg = 1 ;
		} else if( color_edit_work.rgb == 1 && color_edit_work.add_g > -31 ){
			color_edit_work.add_g -- ;
			chg = 1 ;
		} else if( color_edit_work.rgb == 2 && color_edit_work.add_b > -31 ){
			color_edit_work.add_b -- ;
			chg = 1 ;
		}
	} else {
		if( color_edit_work.rgb == 0 && color_edit_work.add_r < 31 ){
			color_edit_work.add_r ++ ;
			chg = 1 ;
		} else if( color_edit_work.rgb == 1 && color_edit_work.add_g < 31 ){
			color_edit_work.add_g ++ ;
			chg = 1 ;
		} else if( color_edit_work.rgb == 2 && color_edit_work.add_b < 31 ){
			color_edit_work.add_b ++ ;
			chg = 1 ;
		}
	}
	if( chg ){
		cs_snd_cur2( 0 ) ;
		col = ColorRam[0].col ;
		ColorRam[0].trans_flag = 1 ;
		for( i = 1 ; i < 16 ; i ++ ){
			if( !color_edit_work.tool_mask || color_edit_work.tool_mask & 1 << i ) col[i] = omake_set04_sub( ColorRam[5].col[i] ) ;
		}
	}
}

/* the initialize: the character's first line and name, or as it was */
static void omake_setxx( void )
{
	Uint16 sw ;

	sw = op_swdata() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	if( sw & KEY_LEFT ) color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
	else color_edit_work.yes = ( color_edit_work.yes + 1 ) % 2 ;
	cs_snd_cur2( 0 ) ;
	ColorRam[0].trans_flag = 1 ;
	if( color_edit_work.yes ){
		memcpy( ColorRam[0].col, ColorRam[4].col, sizeof( ColorRam[0].col ) ) ;
		if( !color_edit_work.flag_keep ) color_edit_work.flag = 0 ;
	} else memcpy( ColorRam[0].col, ColorRam[5].col, sizeof( ColorRam[0].col ) ) ;
	memcpy( color_edit_work.name, PlayerName[color_edit_work.pl_type], 8 ) ;
	color_edit_work.rgb = 0 ;
	color_edit_work.add_r = color_edit_work.add_g = color_edit_work.add_b = 0 ;
}

/* the select: the colours the tools change, each marked or not */
static void omake_set07( void )
{
	Uint16 sw ;
	Sint8 old ;
	Sint8 no ;

	if( joy_cancel_ck_each( color_edit_work.side ) ){
		color_edit_work.tool_mask = 0 ;
		cs_snd_can( 0 ) ;
	}
	sw = op_swdata() & ( KEY_LEFT | KEY_RIGHT | KEY_LP | KEY_MP ) ;
	old = color_edit_work.pal_no ;
	no = color_edit_work.pal_no - 1 ;
	if( sw & KEY_LEFT ) no = ( no + 14 ) % 15 ;
	else if( sw & KEY_RIGHT ) no = ( no + 1 ) % 15 ;
	color_edit_work.pal_no = no + 1 ;
	if( old != color_edit_work.pal_no ){
		cs_snd_cur2( 0 ) ;
		cs_c_edit_plt_kage() ;
	}
	if( joy_ok_ck_each( color_edit_work.side ) ){
		cs_snd_ok( 0 ) ;
		color_edit_work.tool_mask ^= 1 << color_edit_work.pal_no ;
	} else if( ( sw & ( KEY_LP | KEY_MP ) ) && color_edit_work.tool_mask ){
		cs_snd_ok( 0 ) ;
		color_edit_work.tool_mask = 0 ;
	}
}

/* a colour with color_edit_work.add_r, add_g and add_b added to its parts, each kept to 0 to 31 */
static Uint16 omake_set04_sub( Uint16 c )
{
	Uint8 v[3] ;
	Uint8 out[3] ;
	Uint8 shift[4] = { 10, 5, 0 } ;
	Sint8 add[3] ;
	Uint16 n ;
	Sint16 i ;
	int x ;

	for( i = 0 ; i < 3 ; i ++ ) v[i] = c >> shift[i] & 31 ;
	add[0] = color_edit_work.add_r ;
	add[1] = color_edit_work.add_g ;
	add[2] = color_edit_work.add_b ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( add[i] > 0 ) out[i] = ( x = v[i] + add[i] ) < 31 ? x : 31 ;
		else out[i] = ( x = v[i] + add[i] ) > 0 ? x : 0 ;
	}
	n = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ) n |= out[i] << shift[i] ;
	return n ;
}

/* the line as it is now kept, for the tools to start from */
static void omakeram_set( void )
{
	memcpy( ColorRam[5].col, ColorRam[0].col, sizeof( ColorRam[5].col ) ) ;
}

/* the tools' names, the one chosen lit (marked while it is not in use), and its setting by it */
static void omake_window( void )
{
	Float x, y, x0, y0 ;
	Sint8 i ;

	x0 = x = 32.0f ;
	y = 80.0f ;
	y0 = y ;
	for( i = 0 ; i < 9 ; i ++, y += 20.0f ){
		if( color_edit_work.tool == i ){
			if( !Sys->cnt_1 ){
				font_col_set( FONT_RED ) ;
				font_print( x, y, 6.0f, "*" ) ;
			}
			font_col_set( FONT_YELLOW ) ;
		} else font_col_set( FONT_WHITE ) ;
		strlen( ce_tool_name[i] ) ;	/* (read and not used) */
		font_print( x, y, 6.0f, ce_tool_name[i] ) ;
		omake_sub_mess( i, y ) ;
	}
	mes_window_sub( x0 - 6.0f, y0 - 6.0f, 8.0f, 132.0f, 192.0f, 0xff000000 ) ;
	mes_window_sub( x0 - 8.0f, y0 - 8.0f, 8.1f, 136.0f, 196.0f, 0xffffffff ) ;
}

/* the tool chosen's setting, on its line */
static void omake_sub_mess( Sint8 no, Float y )
{
	static void ( *omake_sub_mess_jmp_tbl[] )( Float y ) = {
		omake_sub_mess00, omake_sub_mess00, omake_sub_mess02, omake_sub_mess02, omake_sub_mess04,
		omake_sub_mess05, omake_sub_mess02, omake_sub_messxx, omake_sub_messxx,
	} ;

	if( color_edit_work.tool != no ) return ;
	omake_sub_mess_jmp_tbl[color_edit_work.tool]( y ) ;
}

/* the copies: the character's name */
static void omake_sub_mess00( Float y )
{
	char s[16] ;
	Float py ;
	Float x ;

	s[no2code2( pl_name_code[color_edit_work.yes], s )] = 0 ;
	x = 152.0f ;
	py = y ;
	font_print( x, py, 3.0f, s ) ;
	mes_window_sub( 146.0f, py - 2.0f, 5.0f, 92.0f, 24.0f, 0xff000000 ) ;
	mes_window_sub( 144.0f, py - 4.0f, 5.1f, 96.0f, 28.0f, 0xffffffff ) ;
}

/* on or off */
static void omake_sub_mess02( Float y )
{
	if( color_edit_work.yes ) font_print( 152.0f, y, 3.0f, "ON" ) ;
	else font_print( 152.0f, y, 3.0f, "OFF" ) ;
	mes_window_sub( 146.0f, y - 2.0f, 5.0f, 42.0f, 24.0f, 0xff000000 ) ;
	mes_window_sub( 144.0f, y - 4.0f, 5.1f, 46.0f, 28.0f, 0xffffffff ) ;
}

/* the brightness */
static void omake_sub_mess04( Float y )
{
	char s[8] ;
	int n ;

	n = color_edit_work.yes ;
	if( !n ) sprintf( s, "% 3d", n ) ;
	else sprintf( s, "%+3d", n ) ;
	font_print( 152.0f, y, 3.0f, s ) ;
	mes_window_sub( 146.0f, y - 2.0f, 5.0f, 42.0f, 24.0f, 0xff000000 ) ;
	mes_window_sub( 144.0f, y - 4.0f, 5.1f, 46.0f, 28.0f, 0xffffffff ) ;
}

/* the RGB: each part's level, the one chosen lit (marked while it is changed) */
static void omake_sub_mess05( Float y )
{
	char s[8] ;
	char *str[3] = { "R", "G", "B" } ;
	Sint8 lv[3] ;
	register Float py ;
	Sint8 i ;

	lv[0] = color_edit_work.add_r ;
	lv[1] = color_edit_work.add_g ;
	lv[2] = color_edit_work.add_b ;
	py = y ;
	font_col_set( FONT_WHITE ) ;
	for( i = 0 ; i < 3 ; i ++, py += 20.0f ){
		if( lv[i] == 0 ) sprintf( s, " %s% 3d", str[i], lv[i] ) ;
		else sprintf( s, " %s%+3d", str[i], lv[i] ) ;
		if( i == color_edit_work.rgb ){
			if( Sys->cnt_1 ){
				font_col_set( FONT_RED ) ;
				font_print( 152.0f, py, 3.0f, "*" ) ;
			}
			font_col_set( FONT_YELLOW ) ;
		}
		font_print( 152.0f, py, 3.0f, s ) ;
		font_col_set( FONT_WHITE ) ;
	}
	mes_window_sub( 146.0f, y - 2.0f, 5.0f, 62.0f, 64.0f, 0xff000000 ) ;
	mes_window_sub( 144.0f, y - 4.0f, 5.1f, 66.0f, 68.0f, 0xffffffff ) ;
}

/* nothing */
static void omake_sub_messxx( Float y )
{
}

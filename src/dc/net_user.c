/* The player's details for the network, edited: the menu of their entries, each entry typed on the
   keyboard, the words the names may not hold covered up, and the menu's works. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"
#include "shinobi.h"
#include "key.h"

extern Sint32 tk_lever_ck3( Uint8 *p, Uint8 max, Uint8 mode ) ;	/* a choice moved by the keys */
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 tk_sw_CANCEL_ck( void ) ;
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Dcon_Work_Init( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kb_input_init( int x, int y, Uint8 *str, int max, int kind ) ;	/* a text typed on the keyboard */
extern Sint32 kb_input_sub( void ) ;	/* and typed a frame: 1 done, -1 left */
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;

extern Uint8 dialog_signal ;
extern NET_USER user_prof ;	/* the player's details */
extern void *memset( void *s, int c, unsigned long n ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern char *strchr( const char *s, int c ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strncpy( char *s1, const char *s2, unsigned long n ) ;
extern char *strstr( const char *s1, const char *s2 ) ;

static char dummy_d_mail_yes[] = "\212\363\226]\202\267\202\351" ;	/* "wanted" */
char dummy_d_mail_no[] = "\212\363\226]\202\265\202\310\202\242" ;	/* "not wanted" */
/* the letters a word may follow or come before, for it to be covered up */
static Uint8 kigou_zen_dat[] = "\201@\201[\201J\201K\201_\201\217\201|\201O\201\227\201m\201n\201G\201F\201C\201D\201^\201b\201u\201v\201A\201B\201E\201\312\201w\201\222\201X\201\221\203\226\201x\201Q\201I\201h\201\224\201\220\201\223\201\225\201f\201i\201j\201`\201\201\201`\201e\201o\201p\201{\201\226\201\203\201\204\201H" ;
/* the words covered up, to the empty one */
static char *kinsoku_tbl[] = {
	"\202\250\202\337\202\261",
	"\202\250\202\337\203R",
	"\202\250\203\201\203R",
	"\202\250\203\201\202\261",
	"\203I\203\201\203R",
	"\203I\202\337\202\261",
	"\203I\202\337\203R",
	"\203I\203\201\202\261",
	"\202r\202d\202w",
	"\202\250\202\334\202\361\202\261",
	"\202\250\202\334\202\361\203R",
	"\202\250\202\334\203\223\203R",
	"\202\250\202\334\203\223\202\261",
	"\202\250\203}\202\361\202\261",
	"\202\250\203}\202\361\203R",
	"\202\250\203}\203\223\203R",
	"\202\250\203}\203\223\202\261",
	"\203I\202\334\202\361\202\261",
	"\203I\202\334\202\361\203R",
	"\203I\202\334\203\223\203R",
	"\203I\202\334\203\223\202\261",
	"\203I\203}\202\361\202\261",
	"\203I\203}\202\361\203R",
	"\203I\203}\203\223\203R",
	"\203I\203}\203\223\202\261",
	"\203A\203C\203k",
	"\202\240\202\253\202\337\202\255\202\347",
	"\203A\203L\203\201\203N\203\211",
	"\203A\203\201\214\366",
	"\202\242\202\264\202\350",
	"\203C\203U\203\212",
	"\202\244\202\361\202\261",
	"\203E\203\223\203R",
	"\202\246\202\275",
	"\203G\203^",
	"\202\251\202\275\202\355",
	"\203J\203^\203\217",
	"\213C\210\341\202\242",
	"\202\253\202\277\202\252\202\242",
	"\203L\203`\203K\203C",
	"\213\266\213C",
	"\214\356\220H",
	"\202\261\202\266\202\253",
	"\203R\203W\203L",
	"\216O\215\221\220l",
	"\216x\223\337",
	"\202\271\202\336\202\265",
	"\203Z\203\200\203V",
	"\202\277\202\361\202\316",
	"\203`\203\223\203o",
	"\202\302\202\361\202\332",
	"\203c\203\223\203{",
	"\202\304\202\361\202\332\202\244",
	"\203e\203\223\203{\203E",
	"\223\301\216\352\225\224\227\216",
	"\223j\216E",
	"\202\307\202\340\202\350",
	"\203h\203\202\203\212",
	"\203j\203K\201[",
	"\203j\203O\203\215",
	"\220l\221\253",
	"\224\204\217\227",
	"\203o\203J\203`\203\207\203\223",
	"\202\316\202\251\202\277\202\345\202\361",
	"\224\222\222s",
	"\224\255\213\266",
	"\202\321\202\301\202\261",
	"\203r\203b\203R",
	"\224\361\220l",
	"\225S\212\321\203f\203u",
	"\225S\212\321\202\305\202\324",
	"\225\224\227\216",
	"\225s\211\302\220G\226\257",
	"\202\337\202\255\202\347",
	"\203\201\203N\203\211",
	"\226\332\210\303",
	"\226\323\220l",
	"\226\323\226\332\223I",
	"\225\266\226\323",
	"\203\211\203C\225a",
	"\203\213\203\223\203y\203\223",
	"\203W\203\203\203b\203v",
	"\203W\203v\203V\201[",
	"\210\372\224\204",
	"\203C\203\223\203o\203C",
	"\203`\203\223\203R",
	"\202\277\202\361\202\261",
	"\203`\203\223\203`\203\223",
	"\203\215\203\223\203p\203\212",
	"\203`\203\223\203`\203N\203\212\203\223",
	"\213\255\212\255",
	"\203S\203E\203J\203\223",
	"\222m\214b\202\250\202\255\202\352",
	""
} ;

/* each entry's cursor: x, y and width */
Float cursor_x_tbl[12] = { -178.0f, -246.0f, 136.0f, -218.0f, -245.0f, 138.0f, -246.0f, -200.0f, -164.0f, -120.0f, -140.0f, 138.0f } ;
static Float cursor_y_tbl[12] = { 137.0f, 57.0f, 57.0f, -23.0f, -103.0f, -190.0f, 137.0f, 57.0f, -23.0f, -103.0f, -190.0f, -190.0f } ;
Float cursor_sx_tbl[12] = { 1.5f, 0.6f, 0.6f, 1.0f, 0.6f, 1.8f, 0.5f, 1.2f, 1.7f, 2.3f, 1.8f, 1.8f } ;
/* where each entry's text is drawn */
Float string_x_tbl[12] = { 56.0f, 56.0f, 520.0f, 105.0f, 56.0f, 0.0f, 56.0f, 56.0f, 56.0f, 56.0f, 0.0f, 0.0f } ;
static Float string_y_tbl[12] = { 124.0f, 204.0f, 204.0f, 283.0f, 364.0f, 0.0f, 124.0f, 204.0f, 284.0f, 364.0f, 0.0f, 0.0f } ;
/* the letters from ' ' an address may hold: -1 not */
static Sint8 mail_check_tbl[96] = {
	-1, 0, -1, -1, 0, 0, 0, -1, -1, -1, 0, -1, -1, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, -1, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, 0, 0,
	-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, 0, -1,
} ;

/* the menu's entry each way from each: still, up, down, left, right, tab and shift tab */
const Uint8 net_user_move_tbl[12 * 7] = {
	0, 5, 1, 0, 0, 1, 5,
	1, 0, 3, 2, 2, 2, 0,
	2, 0, 3, 1, 1, 3, 1,
	3, 1, 4, 3, 3, 4, 1,
	4, 3, 5, 4, 4, 5, 3,
	5, 4, 0, 5, 5, 0, 4,
	6, 10, 7, 6, 6, 7, 11,
	7, 6, 8, 7, 7, 8, 6,
	8, 7, 9, 8, 8, 9, 7,
	9, 8, 10, 9, 9, 10, 8,
	10, 9, 6, 11, 11, 11, 9,
	11, 9, 6, 10, 10, 6, 10,
} ;

static char tmp_age[4] ;	/* the age as it is entered */

static void entry_init( NET_FILE *file ) ;
static void entry_move( NET_FILE *file ) ;
static void entry_exit( NET_FILE *file ) ;
Sint32 str2money( char *str ) ;
void check_kinsi( char *str ) ;
static void tk_eff0_mv( PLAYER_WORK *w ) ;
static void tk_eff_cursor1_mv( PLAYER_WORK *w ) ;
void tk_effd_mv( PLAYER_WORK *w ) ;
void tk_eff_cursor5_mv( PLAYER_WORK *w ) ;
void entry_disp_dataN( Sint8 no ) ;
static Sint32 Check_InputLever( Uint8 no ) ;
Sint32 Check_NecessaryInput( void ) ;
void Check_AttoMark( void ) ;

/* the menu's works put up */
static void entry_init( NET_FILE *file )
{
	PLAYER_WORK *w ;

	file->routine_0 ++ ;
	Dcon_Work_Init() ;
	tk_bg_set() ;
	if( !file->mode ){
		w = tk_eff_set( 0, 14, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->pl_no = 0 ;	/* char_side: here the work's own number */
		w = tk_eff_set( 0, 31, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->pl_no = 0 ;
		w->pos.x = 68.77f ;
		w->pos.y = -0.5f ;
		w->pos.z = 0.1f ;
	}
	else {
		w = tk_eff_set( 0, 17, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->pl_no = 0 ;
		w = tk_eff_set( 0, 33, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->pl_no = 0 ;
		w->pos.x = 68.77f ;
		w->pos.y = -0.5f ;
		w->pos.z = 0.1f ;
	}
	if( !file->mode ){
		w = tk_eff_set( 0, 15, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->pl_no = 1 ;
		w = tk_eff_set( 0, 32, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->pl_no = 1 ;
		w->pos.x = -87.0f ;
		w->pos.y = 1.25f ;
		w->pos.z = 0.1f ;
	}
	else {
		w = tk_eff_set( 0, 18, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->pl_no = 1 ;
		w = tk_eff_set( 0, 34, tk_eff0_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->pl_no = 1 ;
		w->pos.x = -109.5f ;
		w->pos.y = 1.25f ;
		w->pos.z = 0.1f ;
	}
	w = tk_eff_set( 0, 27, tk_eff_cursor1_mv ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	screen_fade_set( -1, 60, SCREEN_FADE_IN ) ;
}

/* the menu run: an entry chosen and typed, its page turned, the answer asked and given */
static void entry_move( NET_FILE *file )
{
	PLAYER_WORK *w ;
	Sint32 n ;
	Uint32 i ;
	Uint8 len ;

	switch( file->routine_1 ){
	case 0 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			file->mes_no = 0 ;
			break ;
		case 1 :
			if( tk_sw_OK_ck() ){
				file->routine_2 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				return ;
			}
			if( tk_sw_CANCEL_ck() ){
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				if( !file->list_no ){
					file->routine_3 = 1 ;
					file->routine_0 = 2 ;
					file->routine_1 = 0 ;
					file->routine_2 = 0 ;
				}
				else {
					file->sel_no = 0 ;
					file->list_no = 0 ;
				}
			}
			else file->sel_no = Check_InputLever( file->sel_no ) ;
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 ++ ;
				file->routine_2 = 0 ;
				file->mes_no = 2 ;
			}
			break ;
		}
		break ;
	case 1 :
		switch( file->sel_no ){
		case 0 :
			file->routine_1 = 3 ;
			kb_input_init( 0, 0, ( Uint8 * )user_prof.tel, 11, 4 ) ;
			kb_input_sub() ;
			break ;
		case 1 :
			file->routine_1 = 3 ;
			kb_input_init( 0, 0, ( Uint8 * )user_prof.name, 62, 0 ) ;
			kb_input_sub() ;
			break ;
		case 2 :
			file->routine_1 = 3 ;
			n = str2money( tmp_age ) ;
			memset( tmp_age, 0, 4 ) ;
			if( n >= 10 ) sprintf( tmp_age, "%2d", n ) ;
			else sprintf( tmp_age, "%1d", n ) ;
			kb_input_init( 0, 0, ( Uint8 * )tmp_age, 2, 4 ) ;
			kb_input_sub() ;
			break ;
		case 3 :
			file->routine_1 = 3 ;
			kb_input_init( 0, 0, ( Uint8 * )user_prof.zip_code, 7, 4 ) ;
			kb_input_sub() ;
			break ;
		case 4 :
			file->routine_1 = 3 ;
			kb_input_init( 0, 0, ( Uint8 * )user_prof.address, 110, 0 ) ;
			kb_input_sub() ;
			break ;
		case 5 :
			if( Check_NecessaryInput() == 1 ){
				file->routine_1 ++ ;
				file->routine_2 = 0 ;
			}
			else {
				file->routine_1 = 5 ;
				file->routine_2 = 0 ;
			}
			break ;
		case 6 :
			file->routine_1 = 3 ;
			kb_input_init( 0, 0, ( Uint8 * )user_prof.note, 32, 0 ) ;
			kb_input_sub() ;
			break ;
		case 7 :
			file->routine_1 = 3 ;
			kb_input_init( 0, 0, ( Uint8 * )user_prof.mail, 127, 1 ) ;
			kb_input_sub() ;
			break ;
		case 8 :
			file->routine_1 = 3 ;
			kb_input_init( 0, 0, ( Uint8 * )user_prof.tel2, 11, 4 ) ;
			kb_input_sub() ;
			break ;
		case 9 :
			file->routine_1 = 4 ;
			file->routine_2 = 0 ;
			break ;
		case 10 :
			file->routine_1 ++ ;
			file->routine_2 = 0 ;
			break ;
		case 11 :
			file->routine_1 = 6 ;
			file->routine_2 = 0 ;
			break ;
		}
		break ;
	case 2 :
		file->routine_1 = 0 ;
		if( !file->list_no ) file->sel_no = 6 ;
		else file->sel_no = 0 ;
		file->list_no ++ ;
		file->list_no &= 1 ;
		break ;
	case 3 :
		n = kb_input_sub() ;
		if( n == 1 ){
			switch( file->sel_no ){
			case 2 :
				user_prof.age = str2money( tmp_age ) ;
				memset( tmp_age, 0, 4 ) ;
				if( user_prof.age >= 10 ) sprintf( tmp_age, "%2d", user_prof.age ) ;
				else sprintf( tmp_age, "%1d", user_prof.age ) ;
				break ;
			case 7 :
				Check_AttoMark() ;
				break ;
			case 0 :
			case 1 :
			case 4 :
			case 5 :
			case 6 :
			case 8 :
			case 9 :
			case 10 :
			case 11 :
				break ;
			case 3 :
				len = strlen( user_prof.zip_code ) ;
				for( i = len ; i < 10 ; i ++ ) user_prof.zip_code[i] = 0 ;
				break ;
			}
			file->routine_1 = 0 ;
			file->routine_2 = 0 ;
		}
		else if( n == -1 ){
			file->routine_1 = 0 ;
			file->routine_2 = 0 ;
		}
		break ;
	case 4 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			file->ans_no = user_prof.no_want ;
			file->disp_page = 0 ;
			w = tk_eff_set( 0, 22, tk_effd_mv ) ;
			w->ef_w = ( PLAYER_WORK * )file ;
			w->pos.z = 0.5f ;
			w = tk_eff_set( 0, 35, tk_effd_mv ) ;
			w->ef_w = ( PLAYER_WORK * )file ;
			w->pos.x = 150.0f ;
			w->pos.y = -94.75f ;
			w->pos.z = 0.8f ;
			w = tk_eff_set( 0, 27, tk_eff_cursor5_mv ) ;
			w->ef_w = ( PLAYER_WORK * )file ;
			w->pos.z = 0.75f ;
			break ;
		case 1 :
			tk_lever_ck3( &file->ans_no, 1, SEL_UD_STOP ) ;
			if( tk_sw_OK_ck() ){
				file->routine_2 ++ ;
				file->disp_page = 1 ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
				file->disp_page = 2 ;
				user_prof.no_want = file->ans_no ;
			}
			break ;
		}
		break ;
	case 5 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			file->timer = 332 ;
			tk_disp_dialog( 1 ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer < 0 || ( file->timer < 240 && tk_sw_on_ck( 0x1010 ) ) ){
				file->routine_2 ++ ;
				file->timer = 12 ;
				tk_erase_dialog( 1 ) ;
			}
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
			}
			break ;
		}
		break ;
	case 6 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			file->yes_no = 1 ;
			file->timer = 32 ;
			tk_disp_dialog2( 2, &file->yes_no ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer < 0 ) file->routine_2 ++ ;
			break ;
		case 2 :
			tk_lever_ck3( &file->yes_no, 1, SEL_UD_STOP ) ;
			if( tk_sw_OK_ck() ){
				dialog_signal = 1 ;
				file->routine_2 ++ ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_CANCEL_ck() ){
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
				tk_erase_dialog( 2 ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_2 ++ ;
				file->timer = 12 ;
				tk_erase_dialog( 2 ) ;
			}
			break ;
		case 4 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			if( !file->yes_no ){
				file->routine_3 = 0 ;
				file->routine_0 = 2 ;
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
			}
			else {
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
			}
			break ;
		}
		break ;
	}
}

/* the menu faded out */
static void entry_exit( NET_FILE *file )
{
	switch( file->routine_1 ){
	case 0 :
		file->routine_1 ++ ;
		file->timer = 40 ;
		screen_fade_set( -1, 40, SCREEN_FADE_OUT ) ;
	case 1 :
		if( -- file->timer ) break ;
		file->routine_0 ++ ;
		break ;
	}
}

/* the player's details edited: 1 changed, 0 left as they were, -1 until then */
Sint16 netEnter_UserInfomarion( NET_FILE *file )
{
	switch( file->routine_0 ){
	case 0 :
		entry_init( file ) ;
		break ;
	case 1 :
		entry_move( file ) ;
		break ;
	case 2 :
		entry_exit( file ) ;
		break ;
	case 3 :
		return file->routine_3 ;
	}
	return -1 ;
}

/* x to the power n */
Sint32 CpPow( Sint32 x, Sint32 n )
{
	Sint32 v ;
	Sint32 i ;

	if( n == 0 ) return 1 ;
	if( n < 0 ) return 0 ;
	v = x ;
	for( i = 0 ; i < n - 1 ; i ++ ) v = v * x ;
	return v ;
}

/* the number a text holds, its spaces read as 0 and its commas skipped: -1 for anything else */
Sint32 str2money( char *str )
{
	register Sint32 len ;
	register Sint32 place ;
	register Sint32 n ;
	register Sint32 i ;
	register Sint32 c ;
	char *p ;
	char *s ;

	len = strlen( s = str ) ;
	p = s + len - 1 ;	/* from the last letter back */
	for( i = 0, n = 0, place = 0 ; i < len ; i ++ ){
		c = *p -- ;
		if( c & 0x80 ) goto err ;
		if( c == ',' ) continue ;
		if( c == ' ' ) c = '0' ;
		else {
			if( c < '0' ) goto err ;
			if( c > '9' ) goto err ;
		}
		c -= '0' ;
		if( place ) c *= CpPow( 10, place ) ;
		n = n + c ;
		place ++ ;
	}
	return n ;
err :
	return -1 ;
}

/* a text copied, at most max - 1 bytes, not splitting a letter of two bytes */
void disp_buff_copy( char *dst, char *src, Sint32 max )
{
	Sint32 i = 0 ;

loop :
	do {	/* a once-through block, left early by the goto */
		if( !font_han_ck( *src ) ){
			if( i + 1 >= max ) goto end ;
			dst[i++] = *src++ ;
		}
		dst[i++] = *src++ ;
		continue ;
	} while( 0 ) ;
	if( i < max ) goto loop ;
end :
	dst[i] = 0 ;
}

/* a text cleared if it starts with a full-width space, or else its words covered up */
void check_kinsoku( char *str, int size )
{
	if( *( Uint16 * )str == 0x4081 ) memset( str, 0, size ) ;	/* its first letter, both bytes */
	else check_kinsi( str ) ;
}

/* 1 if a text holds more than full-width spaces, its words covered up; 0 if it is blank */
Sint32 check_chat_kinsoku( char *str )
{
	Sint32 len ;
	Sint32 i ;
	Sint32 flag ;

	len = strlen( str ) ;
	flag = 0 ;
	for( i = 0 ; i < len / 2 ; i ++ ){
		if( ( ( Uint16 * )str )[i] != 0x4081 ) flag |= 1 ;	/* a letter, both bytes */
	}
	if( !flag ) return 0 ;
	check_kinsi( str ) ;
	return 1 ;
}

/* each word of the list found in a text alone, or between the letters that may part words,
   covered with stars */
void check_kinsi( char *str )
{
	char *word ;
	char *p ;
	Uint8 *q ;
	Sint32 len ;
	Sint32 n ;
	Sint32 k ;
	Sint32 i ;
	Sint32 flag ;

	k = 0 ;
	word = kinsoku_tbl[0] ;
	while( *word ){
		p = str ;
		while( q = ( Uint8 * )strstr( p, word ), q ){	/* q tested after it is set */
			flag = 0 ;
			if( q == ( Uint8 * )str ) flag = 2 ;
			else {
				for( i = 0 ; kigou_zen_dat[i] != 0 ; i = i + 2 ){
					if( q[-2] == *( kigou_zen_dat + i ) && q[-1] == *( kigou_zen_dat + i + 1 ) ){
						flag = 1 ;
						break ;
					}
				}
			}
			if( !flag ) break ;
			len = strlen( word ) ;
			n = strlen( p ) ;
			if( flag != 2 ){
				flag = 0 ;
				if( q + len == ( Uint8 * )p + n ) flag = 1 ;
				else {
					for( i = 0 ; kigou_zen_dat[i] != 0 ; i += 2 ){
						if( *( q + len ) == *( kigou_zen_dat + i ) && *( q + len + 1 ) == *( kigou_zen_dat + i + 1 ) ){
							flag = 1 ;
							break ;
						}
					}
				}
			}
			if( !flag ) break ;
			for( i = 0 ; i < len / 2 ; i ++ ){
				*q ++ = 0x81 ;
				*q ++ = 0x96 ;
			}
		}
		word = kinsoku_tbl[++ k] ;
	}
}

/* the menu's two choices: the one chosen lit, and the entries it shows */
static void tk_eff0_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	}
	if( w->pl_no == file->list_no ){
		w->in_screen = 1 ;
		entry_disp_dataN( file->list_no ) ;
	}
	else w->in_screen = 0 ;
}

/* the cursor on the menu's entry */
static void tk_eff_cursor1_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->pos.z = 0.05f ;
		netInit_Cursor( w ) ;
	case 1 :
		w->pos.x = cursor_x_tbl[file->sel_no] ;
		w->pos.y = cursor_y_tbl[file->sel_no] ;
		w->scale.x = cursor_sx_tbl[file->sel_no] ;
		if( file->sel_no == 5 || file->sel_no == 10 || file->sel_no == 11 ) w->scale.y = 1.3f ;
		else w->scale.y = 1.0f ;
		if( file->mes_no == 1 ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		if( file->mes_no == 2 ){
			w->routine_0 = 0 ;
			file->mes_no = 0 ;
		}
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* the question's window, shut with it */
void tk_effd_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	case 1 :
		if( file->disp_page == 2 ) tk_eff_release( w ) ;
		break ;
	}
}

/* the question's cursor */
void tk_eff_cursor5_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.x = 150.0f ;
		w->pos.z = 0.75f ;
		w->scale.x = 0.7f ;
		if( 0 ) w->scale.x = 0.7f ;	/* left out of the build */
		w->scale.y = 1.0f ;
		netInit_Cursor( w ) ;
	case 1 :
		if( !file->ans_no ) w->pos.y = -60.0f ;
		else w->pos.y = -130.0f ;
		if( !file->disp_page ) tk_bright_sub( w ) ;
		else {
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 2 :
		tk_kettei_sub( w ) ;
		if( file->disp_page == 2 ) tk_eff_release( w ) ;
		break ;
	}
}

/* a page of the entries' texts drawn */
void entry_disp_dataN( Sint8 no )
{
	char str[256] ;

	font_col_set( FONT_GREY ) ;
	if( !no ){
		font_print( string_x_tbl[0], string_y_tbl[0], 858.0f, user_prof.tel ) ;
		if( ( Sint32 )strlen( user_prof.name ) >= 24 ){
			disp_buff_copy( str, user_prof.name, 24 ) ;
			font_print( string_x_tbl[1], string_y_tbl[1], 858.0f, str ) ;
		}
		else font_print( string_x_tbl[1], string_y_tbl[1], 858.0f, user_prof.name ) ;
		if( ( Sint32 )strlen( tmp_age ) > 1 ) font_print( string_x_tbl[2], string_y_tbl[2], 858.0f, tmp_age ) ;
		else font_print( string_x_tbl[2] + 12.0f, string_y_tbl[2], 858.0f, tmp_age ) ;
		strncpy( str, user_prof.zip_code, 3 ) ;
		str[3] = 0 ;
		font_print( string_x_tbl[3], string_y_tbl[3], 858.0f, str ) ;
		strncpy( str, &user_prof.zip_code[3], 4 ) ;
		str[4] = 0 ;
		font_print( 200.0f, string_y_tbl[3], 858.0f, str ) ;
		if( ( Sint32 )strlen( user_prof.address ) >= 44 ){
			disp_buff_copy( str, user_prof.address, 44 ) ;
			font_print( string_x_tbl[4], string_y_tbl[4], 858.0f, str ) ;
		}
		else font_print( string_x_tbl[4], string_y_tbl[4], 858.0f, user_prof.address ) ;
	}
	else {
		if( ( Sint32 )strlen( user_prof.note ) >= 16 ){
			disp_buff_copy( str, user_prof.note, 16 ) ;
			font_print( string_x_tbl[6], string_y_tbl[6], 858.0f, str ) ;
		}
		else font_print( string_x_tbl[6], string_y_tbl[6], 858.0f, user_prof.note ) ;
		if( ( Sint32 )strlen( user_prof.mail ) >= 26 ){
			disp_buff_copy( str, user_prof.mail, 26 ) ;
			font_print( string_x_tbl[7], string_y_tbl[7], 858.0f, str ) ;
		}
		else font_print( string_x_tbl[7], string_y_tbl[7], 858.0f, user_prof.mail ) ;
		font_print( string_x_tbl[8], string_y_tbl[8], 858.0f, user_prof.tel2 ) ;
		if( !user_prof.no_want ) font_print( string_x_tbl[9], string_y_tbl[9], 858.0f, dummy_d_mail_yes ) ;
		else font_print( string_x_tbl[9], string_y_tbl[9], 858.0f, dummy_d_mail_no ) ;
	}
}

/* the menu's cursor moved by the pad or the keyboard: the entry it is on */
static Sint32 Check_InputLever( Uint8 no )
{

	Uint8 dir = 0 ;

	if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
		dir = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
		dir = 2 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		dir = 3 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		dir = 4 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_kbd.key == PDD_KEYUS_TAB && ( net_kbd.shift & KB_SHIFT ) ){
		dir = 6 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_kbd.key == PDD_KEYUS_TAB ){
		dir = 5 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	return net_user_move_tbl[no * 7 + dir] ;
}

/* 1 once the entries that must be are filled in */
Sint32 Check_NecessaryInput( void )
{
	if( user_prof.tel[0] != '\0' && user_prof.name[0] != '\0' && user_prof.zip_code[0] != '\0'
	 && user_prof.address[0] != '\0' && user_prof.age != 0 ) return 1 ;
	return 0 ;
}

/* 1 if a mail address is not one: a letter it may not hold, or no '@' with a '.' after it */
Sint32 mail_check( char *src )
{
	char str[128] ;
	char *p ;
	Sint8 len ;
	Sint8 i ;

	strcpy( str, src ) ;
	p = str ;
	len = strlen( str ) ;
	for( i = 0 ; i < len ; i ++ ){
		if( p[i] < ' ' ) return 1 ;
		if( p[i] > 127 ) return 1 ;
		if( mail_check_tbl[p[i] - ' '] < 0 ) return 1 ;
	}
	p = strchr( str, '@' ) ;
	if( !p || p == str ) return 1 ;
	p = strchr( p, '.' ) ;
	if( !p ) return 1 ;
	return 0 ;
}

/* the mail address cleared if it is not one */
void Check_AttoMark( void )
{
	if( mail_check( user_prof.mail ) ){
		memset( user_prof.mail, 0, sizeof( user_prof.mail ) ) ;
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
	}
}

/* the player's details cleared */
void nwInit_UserProfile( void )
{
	memset( user_prof.tel, 0, sizeof( user_prof.tel ) ) ;
	memset( user_prof.tel2, 0, sizeof( user_prof.tel2 ) ) ;
	memset( user_prof.mail, 0, sizeof( user_prof.mail ) ) ;
	memset( user_prof.name, 0, sizeof( user_prof.name ) ) ;
	memset( user_prof.note, 0, sizeof( user_prof.note ) ) ;
	memset( user_prof.zip_code, 0, sizeof( user_prof.zip_code ) ) ;
	memset( user_prof.address, 0, sizeof( user_prof.address ) ) ;
	memset( tmp_age, 0, 4 ) ;
	user_prof.age = 0 ;
	user_prof.no_want = 0 ;
	sprintf( tmp_age, "%1d", user_prof.age ) ;
}

/* The fighters' colour effects: each frame the kind a fighter's state asks for, held for a time, and
   its palette lines mixed with that kind's colour, or put back as they were. */
#include "system.h"
#include "scr.h"
#include "work.h"

/* each side's colour effect */
typedef struct {
	Sint8	no ;		/* the kind shown, 0 none */
	Sint8	old ;		/* the kind shown the frame before */
	Sint8	timer ;		/* the frames the kind is held for */
	Sint8	req ;		/* the kind asked for this frame */
} PL_COL_WORK ;

/* a kind of colour effect */
typedef struct {
	Uint16	col ;		/* its colour */
	Sint8	mix ;		/* how the colour is mixed with each of the line's */
	Sint8	get ;		/* how the colour changes with time */
} PL_COL_DATA ;

static Sint32 palette_timer ;
static PL_COL_WORK plt_ctr_work[2] ;

static int plt_chg_check( PLAYER_WORK *w ) ;
static void plt_chg( PLAYER_WORK *w, int no ) ;
static void plt_reset( PLAYER_WORK *w ) ;
static void plt_sub_reset( PLAYER_WORK *w ) ;
static Uint16 calc_col_00( PLAYER_WORK *w, int no ) ;
static Uint16 calc_col_01( PLAYER_WORK *w, int no ) ;
static Uint16 calc_col_02( PLAYER_WORK *w, int no ) ;
static Uint16 calc_col_03( PLAYER_WORK *w, int no ) ;
static void nml_col_set( void *col, int no ) ;
static void fade_col_set( void *col, int no, int mix, Uint16 c ) ;
static Uint16 set_col_00( Uint16 src, Uint16 col ) ;
static Uint16 set_col_01( Uint16 src, Uint16 col ) ;
static Uint16 set_col_02( Uint16 src, Uint16 col ) ;
static Uint16 set_col_03( Uint16 src, Uint16 col ) ;
static Uint16 set_col_04( Uint16 src, Uint16 col ) ;
static Uint16 set_col_05( Uint16 src, Uint16 col ) ;
static Uint16 set_col_06( Uint16 src, Uint16 col ) ;

/* the kinds: 1-4, 11 and 12 by elem_disp, 5 by counter_hit, 6 and 7 by block_flag, 9 a K-groove's full
   gauge, 10 an N-groove's, 13 by gc_bonus */
static PL_COL_DATA pl_col_data[14] = {
	{ 0x8000, 0, 0 }, { 0xc080, 3, 0 }, { 0xa010, 2, 0 }, { 0xc21f, 2, 0 },
	{ 0x81a0, 3, 0 }, { 0xc210, 4, 0 }, { 0xa21c, 4, 0 }, { 0x801f, 2, 0 },
	{ 0xffff, 0, 0 }, { 0xfc00, 3, 1 }, { 0xffff, 4, 2 }, { 0x8000, 3, 0 },
	{ 0xffff, 0, 0 }, { 0x8000, 3, 0 },
} ;

/* the ways a kind's colour is mixed with a line's */
static Uint16 ( *set_col_tbl[] )( Uint16 src, Uint16 col ) = {
	set_col_00, set_col_01, set_col_02, set_col_03, set_col_04, set_col_05, set_col_06,
} ;

/* the ways a kind's colour changes with time */
static Uint16 ( *pl_col_get_tbl[] )( PLAYER_WORK *w, int no ) = {
	calc_col_00, calc_col_01, calc_col_02, calc_col_03,
} ;

/****************************************************************/
/*			Each frame, each fighter's colour effect			*/
/****************************************************************/
void plt_move( void )
{
	PLAYER_WORK *w ;
	int i, no ;

	palette_timer ++ ;
	for( i = 0 ; i < 2 ; i ++ ){
		w = &player_work[i] ;
		plt_ctr_work[w->pl_id].old = plt_ctr_work[w->pl_id].no ;
		if( w->in_screen != 0 && w->vs_player->pl_special_req == 0 ){
			no = plt_chg_check( w ) ;
			if( no == 0 ) plt_reset( w ) ;
			else plt_chg( w, no ) ;
		}
	}
}

/****************************************************************/
/*			The colour effects cleared, each fighter's lines	*/
/*			put back											*/
/****************************************************************/
void plt_init( void )
{
	PL_COL_WORK *cw ;

	palette_timer = 0 ;
	cw = plt_ctr_work ;
	cw->no = 0 ;
	cw->old = 0 ;
	cw->timer = 0 ;
	cw->req = 0 ;
	cw = &plt_ctr_work[1] ;
	cw->no = 0 ;
	cw->old = 0 ;
	cw->timer = 0 ;
	cw->req = 0 ;
	plt_sub_reset( &player_work[0] ) ;
	plt_sub_reset( &player_work[1] ) ;
}

/****************************************************************/
/*			The kind a fighter's state asks for; a kind is		*/
/*			held for its time before another is shown			*/
/****************************************************************/
static int plt_chg_check( PLAYER_WORK *w )
{
	int time = 0 ;
	int no = 0 ;

	if( w->elem_disp == 5 ){
		no = 11 ;
		time = 0 ;
		plt_ctr_work[w->pl_id].no = 11 ;
		plt_ctr_work[w->pl_id].req = 11 ;
	} else if( w->counter_flag == 1 ){
		no = 5 ;
		time = 4 ;
	} else if( w->elem_disp > 0 && w->elem_disp <= 4 ) no = w->elem_disp ;
	else if( w->pl_blk_flag == 1 ){
		no = 6 ;
		time = 6 ;
		if( Sys->game_status == PLAY_DEMO ) w->pl_blk_flag = 0 ;
	} else if( w->pl_blk_flag == -1 ){
		no = 7 ;
		time = 8 ;
		if( Sys->game_status == PLAY_DEMO ) w->pl_blk_flag = 0 ;
	} else if( w->grd_cancel_flag == 1 ){
		no = 13 ;
		time = 8 ;
	} else if( w->elem_disp == 6 ) no = 12 ;
	else if( w->power_up_flag && w->gauge_type == 5 ) no = 9 ;
	else if( w->power_up_flag && w->gauge_type == 4 ) no = 10 ;
	plt_ctr_work[w->pl_id].req = no ;
	if( plt_ctr_work[w->pl_id].timer ){
		plt_ctr_work[w->pl_id].timer -- ;
		no = plt_ctr_work[w->pl_id].no ;
	} else {
		plt_ctr_work[w->pl_id].no = no ;
		plt_ctr_work[w->pl_id].timer = time ;
	}
	return no ;
}

/****************************************************************/
/*			A fighter's lines mixed with kind no's colour; some	*/
/*			characters have a second line						*/
/****************************************************************/
static void plt_chg( PLAYER_WORK *w, int no )
{
	Uint8 *adrs ;
	int mix ;
	int col ;
	int ch ;
	int get ;

	mix = pl_col_data[no].mix ;
	get = pl_col_data[no].get ;
	col = pl_col_get_tbl[get]( w, no ) ;
	if( w->pl_color > 7 ) adrs = ( Uint8 * )Sys->edit_pal[w->pl_id] ;
	else adrs = w->table_bin->bin_plt + w->pl_color * 192 ;
	fade_col_set( adrs, w->obj_color, mix, col ) ;
	ch = w->pl_type ;
	if( ch == PL_HIBIKI || ch == PL_CHANG || ch == PL_VEGA || ch == PL_HAOHMARU || ch == PL_IORI || ch == PL_OROCHI_IORI ){
		if( w->pl_color > 7 ) adrs = w->table_bin->bin_plt ;
		else adrs = w->table_bin->bin_plt + w->pl_color * 192 ;
		adrs += 32 ;
		fade_col_set( adrs, w->obj_color + 1, mix, col ) ;
	}
}

/****************************************************************/
/*			A fighter's lines put back, once its effect ends	*/
/****************************************************************/
static void plt_reset( PLAYER_WORK *w )
{
	if( plt_ctr_work[w->pl_id].old != plt_ctr_work[w->pl_id].no ) plt_sub_reset( w ) ;
}

/****************************************************************/
/*			A fighter's lines put back							*/
/****************************************************************/
static void plt_sub_reset( PLAYER_WORK *w )
{
	Uint8 *adrs ;
	int ch ;

	if( w->pl_color > 7 ) adrs = ( Uint8 * )Sys->edit_pal[w->pl_id] ;
	else adrs = w->table_bin->bin_plt + w->pl_color * 192 ;
	nml_col_set( adrs, w->obj_color ) ;
	ch = w->pl_type ;
	if( ch == PL_HIBIKI || ch == PL_CHANG || ch == PL_VEGA || ch == PL_HAOHMARU || ch == PL_IORI || ch == PL_OROCHI_IORI ){
		if( w->pl_color > 7 ) adrs = w->table_bin->bin_plt ;
		else adrs = w->table_bin->bin_plt + w->pl_color * 192 ;
		adrs += 32 ;
		nml_col_set( adrs, w->obj_color + 1 ) ;
	}
}

/****************************************************************/
/*			The kind's colour as it is							*/
/****************************************************************/
static Uint16 calc_col_00( PLAYER_WORK *w, int no )
{
	return pl_col_data[no].col ;
}

/****************************************************************/
/*			A colour that swings between two reds every 40		*/
/*			frames												*/
/****************************************************************/
static Uint16 calc_col_01( PLAYER_WORK *w, int no )
{
	const Uint8 sh[4] = { 10, 5, 0 } ;
	int dir, t, i ;
	Uint8 a, b, c, d ;
	Uint16 col ;

	dir = palette_timer / 40 % 2 ;
	t = palette_timer % 40 ;
	col = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		a = 0xf2b3 >> sh[i] & 31 ;
		b = 0xf127 >> sh[i] & 31 ;
		d = ( a - b ) / 40.0f * t ;
		if( dir == 0 ) c = b + d & 31 ;
		else c = a - d & 31 ;
		col |= c << sh[i] ;
	}
	return col ;
}

/****************************************************************/
/*			A colour that blinks every 8 frames					*/
/****************************************************************/
static Uint16 calc_col_02( PLAYER_WORK *w, int no )
{
	const Uint16 col[2] = { 0xb184, 0x8000 } ;
	int i ;

	i = palette_timer / 8 % 2 ;
	return col[i] ;
}

/****************************************************************/
/*			A grey that brightens as the kind's time runs out;	*/
/*			black while a kind is asked for						*/
/****************************************************************/
static Uint16 calc_col_03( PLAYER_WORK *w, int no )
{
	Sint16 t ;
	Uint16 c ;

	if( plt_ctr_work[w->pl_id].req ) return 0x8000 ;
	else {
		t = 16 - plt_ctr_work[w->pl_id].timer ;
		c = t * 1.9375f ;
		c &= 31 ;
		return c << 10 | c << 5 | c | 0x8000U ;
	}
}

/****************************************************************/
/*			A line of 16 colours into ColorRam's line no, its	*/
/*			first clear											*/
/****************************************************************/
static void nml_col_set( void *col, int no )
{
	COL_WORK *cw = &ColorRam[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	Uint32 j ;

	cw->trans_flag = 1 ;
	dst = cw->col ;
	*dst ++ = 0 ;
	adrs ++ ;
	for( j = 1 ; j < 16 ; j ++, dst ++ ){
		*dst = *adrs ++ ;
		*dst |= 0x8000 ;
	}
}

/****************************************************************/
/*			The same, each colour mixed with c					*/
/****************************************************************/
static void fade_col_set( void *col, int no, int mix, Uint16 c )
{
	COL_WORK *cw = &ColorRam[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	Uint32 j ;

	cw->trans_flag = 1 ;
	dst = cw->col ;
	*dst ++ = 0 ;
	adrs ++ ;
	j = 1 ;
	do {
		*dst = set_col_tbl[mix]( *adrs, c ) ;
		adrs ++ ;
		*dst++ |= 0x8000 ;
	} while( ++ j < 16 ) ;
}

/****************************************************************/
/*			col lit by src's brightness							*/
/****************************************************************/
static Uint16 set_col_00( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	Float f ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	f = ( a[0] + a[1] + a[2] ) / 3.0f ;
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = ( 31 - b[i] ) / max * f ;
		c[i] += b[i] ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			col darkened by src's brightness					*/
/****************************************************************/
static Uint16 set_col_01( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	Float f ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	f = ( a[0] + a[1] + a[2] ) / 3.0f ;
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = ( int )( b[i] * ( f / max ) ) & 31 ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			Halfway between set_col_00's and set_col_01's			*/
/****************************************************************/
static Uint16 set_col_02( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	Float f ;
	Uint8 p, q ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	f = ( a[0] + a[1] + a[2] ) / 3.0f ;
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		p = ( 31 - b[i] ) / max * f ;
		p += b[i] ;
		q = ( int )( b[i] * ( f / max ) ) & 31 ;
		c[i] = ( p + q ) / 2 ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			src times col										*/
/****************************************************************/
static Uint16 set_col_03( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = ( int )( a[i] / max * b[i] ) & 31 ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			src screened with col								*/
/****************************************************************/
static Uint16 set_col_04( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = ( 31 - b[i] ) / max * a[i] ;
		c[i] += b[i] ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			src's negative										*/
/****************************************************************/
static Uint16 set_col_05( Uint16 src, Uint16 col )
{
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Uint16 res ;
	Uint8 a, c ;
	int i ;

	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		a = src >> sh[i] & 31 ;
		c = 31 - a ;
		res |= c << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			src's brightness, its colour scaled by col			*/
/****************************************************************/
static Uint16 set_col_06( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	Float f ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	f = ( a[0] + a[1] + a[2] ) / 3.0f ;
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = f + ( a[i] - f ) / max * b[i] ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

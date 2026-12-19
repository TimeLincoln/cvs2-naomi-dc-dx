/* The win screen after a fight: the winners' models, each a work of list 5 set from a table and run by
   its kind, moved along key frames by the frames the screen has run (Sys->cnt_3), with the winning
   side's score or wins. */
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "o_sub1.h"
#include "select.h"
#include "vs.h"
#include "rank.h"

/* a model of the win screen */
typedef struct {
	Uint16	obj ;		/* its model */
	Sint8	pos ;		/* its places' keys (win_pos_tbl) */
	Uint8	rot ;		/* its turns' or sizes' keys (win_rot_tbl), 0xff none */
	Sint8	key ;		/* its key frames (win_key_tbl) */
	Sint8	kind ;
	Sint16	time ;		/* the frame it starts at */
} WIN_OBJ ;

/* the value a part t of the way from a to b */
#define WIN_LERP( a, b, t )	( ( a ) + ( ( b ) - ( a ) ) * ( t ) )

extern Sint16 mes_kind ;	/* the winner's words: 0 to its partner, 1 about a boss, 2 its own */

static void get_tbl_num( PLAYER_WORK *w, Sint16 *key ) ;
static void get_seq_idx( PLAYER_WORK *w, Sint16 *key ) ;
static void dm06_tbl_set( PLAYER_WORK *w, Sint16 no ) ;
static void dm06_pos_set( PLAYER_WORK *w ) ;
static void dm06_ang_set( PLAYER_WORK *w ) ;
static void dm06_scl_set( PLAYER_WORK *w ) ;
static void dm06_mv( PLAYER_WORK *w ) ;
static void dm06_id00( PLAYER_WORK *w ) ;
static void dm06_id00_init( PLAYER_WORK *w ) ;
static void dm06_id00_move( PLAYER_WORK *w ) ;
static void dm06_id01( PLAYER_WORK *w ) ;
static void dm06_id01_init( PLAYER_WORK *w ) ;
static void dm06_id01_move( PLAYER_WORK *w ) ;
static void dm06_id02( PLAYER_WORK *w ) ;
static void dm06_id02_init( PLAYER_WORK *w ) ;
static void dm06_id02_move( PLAYER_WORK *w ) ;
static void dm06_id03( PLAYER_WORK *w ) ;
static void dm06_id03_init( PLAYER_WORK *w ) ;
static void dm06_id03_move( PLAYER_WORK *w ) ;
static void dm06_id04( PLAYER_WORK *w ) ;
static void dm06_id04_init( PLAYER_WORK *w ) ;
static void dm06_id04_move( PLAYER_WORK *w ) ;
static void dm06_id05( PLAYER_WORK *w ) ;
static void dm06_id05_init( PLAYER_WORK *w ) ;
static void dm06_id05_move( PLAYER_WORK *w ) ;
static void dm06_id09( PLAYER_WORK *w ) ;
static void dm06_id09_init( PLAYER_WORK *w ) ;
static void dm06_id09_move( PLAYER_WORK *w ) ;
static void dm06_id0a( PLAYER_WORK *w ) ;
static void dm06_id0a_init( PLAYER_WORK *w ) ;
static void dm06_id0a_move( PLAYER_WORK *w ) ;
static void dm06_id0b( PLAYER_WORK *w ) ;
static void dm06_id0b_init( PLAYER_WORK *w ) ;
static void dm06_id0c( PLAYER_WORK *w ) ;
static void dm06_id0c_init( PLAYER_WORK *w ) ;
static void dm06_id0d( PLAYER_WORK *w ) ;
static void dm06_id0d_init( PLAYER_WORK *w ) ;
static void dm06_id0d_move( PLAYER_WORK *w ) ;
static void dm06_id0e( PLAYER_WORK *w ) ;
static void dm06_id0e_init( PLAYER_WORK *w ) ;
static void dm06_id0e_move( PLAYER_WORK *w ) ;
static void dm06_id0f( PLAYER_WORK *w ) ;
static void dm06_id0f_init( PLAYER_WORK *w ) ;
static void dm06_id0f_move( PLAYER_WORK *w ) ;
static void dm06_id10( PLAYER_WORK *w ) ;
static void dm06_id10_init( PLAYER_WORK *w ) ;
static void dm06_id10_move( PLAYER_WORK *w ) ;
static void dm06_id11( PLAYER_WORK *w ) ;
static void dm06_id11_init( PLAYER_WORK *w ) ;
static void dm06_id11_move( PLAYER_WORK *w ) ;
/* the screen's models */
WIN_OBJ win_obj_tbl[] = {
	{ 34, 0, 0, 0, 0, 1 },
	{ 35, 1, 0, 0, 0, 1 },
	{ 36, 2, 0, 0, 0, 1 },
	{ 38, 3, 0xff, 1, 0, 1 },
	{ 39, 4, 0xff, 1, 0, 1 },
	{ 43, 5, 1, 2, 0, 1 },
	{ 44, 6, 2, 2, 0, 1 },
	{ 45, 7, 1, 2, 0, 1 },
	{ 46, 8, 1, 2, 0, 1 },
	{ 47, 8, 1, 2, 0, 1 },
	{ 48, 9, 1, 2, 0, 1 },
	{ 49, 9, 1, 2, 0, 1 },
	{ 40, 10, 0xff, 3, 0, 86 },
	{ 50, 11, 1, 2, 0, 1 },
	{ 51, 11, 1, 2, 0, 1 },
	{ 37, 12, 0xff, 4, 0, 95 },
	{ 42, 13, 3, 5, 16, 1 },
#ifdef TARGET_DC
	{ 41, 26, 0xff, 0, 1, 90 },
	{ 11, 24, 0xff, 0, 1, 100 },
	{ 2, 23, 0xff, 0, 1, 115 },
	{ 0, 21, 0xff, 0, 1, 110 },
	{ 1, 22, 0xff, 6, 0, 100 },
#else
	{ 41, 13, 0xff, 0, 1, 90 },
	{ 11, 13, 0xff, 0, 1, 100 },
	{ 2, 13, 0xff, 0, 1, 115 },
	{ 0, 13, 0xff, 0, 1, 110 },
	{ 1, 14, 0xff, 6, 0, 100 },
#endif
	{ 23, 0, 4, 7, 5, 95 },
	{ 52, 1, 4, 7, 5, 95 },
	{ 3, 2, 4, 7, 5, 100 },
	{ 24, 3, 4, 7, 6, 95 },
	{ 25, 5, 4, 7, 6, 95 },
	{ 53, 7, 4, 7, 6, 95 },
	{ 54, 9, 4, 7, 6, 95 },
	{ 28, 11, 4, 7, 7, 95 },
	{ 29, 13, 4, 7, 7, 95 },
	{ 30, 15, 4, 7, 7, 95 },
	{ 57, 17, 4, 7, 7, 95 },
	{ 58, 19, 4, 7, 7, 95 },
	{ 59, 21, 4, 7, 7, 95 },
	{ 4, 23, 4, 7, 8, 100 },
	{ 5, 24, 4, 6, 8, 105 },
	{ 12, 15, 0, 6, 10, 100 },
	{ 13, 15, 0, 6, 11, 100 },
	{ 15, 15, 0, 6, 12, 100 },
	{ 16, 15, 1, 6, 12, 100 },
	{ 17, 15, 2, 6, 12, 100 },
	{ 18, 15, 3, 6, 12, 100 },
	{ 19, 15, 4, 6, 12, 100 },
	{ 20, 15, 5, 6, 12, 100 },
	{ 21, 15, 6, 6, 12, 100 },
	{ 22, 15, 7, 6, 12, 100 },
	{ 65, 0, 0, 0, 13, 300 },
	{ 66, 1, 0, 0, 13, 300 },
	{ 67, 2, 0, 0, 13, 300 },
	{ 68, 0, 0, 0, 14, 304 },
	{ 70, 17, 0, 8, 15, 89 },
	{ 71, 18, 0, 8, 15, 89 },
	{ 72, 19, 0, 8, 15, 89 },
	{ 73, 20, 0, 8, 15, 89 },
} ;
/* the places of each model's keys */
VEC3 win_pos0[] = {
	{ -10.0f, 0.0f, -20.0f },
	{ -10.0f, 0.0f, -20.0f },
	{ -11.616f, 1.425f, -21.096f },
	{ -39.5f, 26.0f, -40.0f },
	{ -39.5f, 26.0f, -40.0f },
} ;
VEC3 win_pos1[] = {
	{ -10.0f, 5.0f, -20.0f },
	{ -10.0f, 5.0f, -20.0f },
	{ -11.616f, 6.15f, -21.096f },
	{ -39.5f, 26.0f, -40.0f },
	{ -39.5f, 26.0f, -40.0f },
} ;
VEC3 win_pos2[] = {
	{ -10.0f, -5.0f, -20.0f },
	{ -10.0f, -5.0f, -20.0f },
	{ -11.616f, -3.302f, -21.096f },
	{ -39.5f, 26.0f, -40.0f },
	{ -39.5f, 26.0f, -40.0f },
} ;
VEC3 win_pos3[] = {
#ifdef TARGET_DC
	{ 3.0f, -10.0f, -5.0f },
	{ 3.0f, -10.0f, -5.0f },
	{ 25.0f, -10.0f, -5.0f },
	{ -15.0f, 0.0f, -20.0f },
	{ 0.0f, 0.0f, -20.0f },
	{ 0.0f, 0.0f, -20.0f },
#else
	{ 3.0f, -10.0f, 15.0f },
	{ 3.0f, -10.0f, 15.0f },
	{ 25.0f, -10.0f, 15.0f },
	{ -15.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
#endif
} ;
VEC3 win_pos4[] = {
#ifdef TARGET_DC
	{ 23.0f, -10.0f, -5.0f },
	{ 23.0f, -10.0f, -5.0f },
	{ 0.0f, -10.0f, -5.0f },
	{ 15.0f, 0.0f, -20.0f },
	{ 0.0f, 0.0f, -20.0f },
	{ 0.0f, 0.0f, -20.0f },
#else
	{ 23.0f, -10.0f, 15.0f },
	{ 23.0f, -10.0f, 15.0f },
	{ 0.0f, -10.0f, 15.0f },
	{ 15.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
#endif
} ;
VEC3 win_pos5[] = {
	{ -10.0f, 0.0f, -10.0f },
	{ -10.0f, 0.0f, -10.0f },
	{ -11.25f, -5.0f, 6.0f },
	{ -11.25f, -5.0f, 6.0f },
} ;
VEC3 win_pos6[] = {
	{ -10.0f, -5.0f, -10.0f },
	{ -10.0f, 0.0f, -10.0f },
	{ -11.25f, -6.0f, 2.0f },
	{ -11.25f, -6.0f, 2.0f },
} ;
VEC3 win_pos7[] = {
	{ -10.0f, -5.0f, -10.0f },
	{ -10.0f, 0.0f, -10.0f },
	{ -11.25f, -4.0f, 5.0f },
	{ -11.25f, -4.0f, 5.0f },
} ;
VEC3 win_pos8[] = {
	{ -10.0f, 0.0f, -10.0f },
	{ -10.0f, 0.0f, -10.0f },
	{ -11.25f, -5.0f, 2.0f },
	{ -11.25f, -5.0f, 2.0f },
} ;
VEC3 win_pos9[] = {
	{ -10.0f, -1.0f, -10.0f },
	{ -10.0f, -1.0f, -10.0f },
	{ -11.25f, -4.0f, 5.0f },
	{ -11.25f, -4.0f, 5.0f },
} ;
VEC3 win_pos10[] = {
#ifdef TARGET_DC
	{ 0.0f, 0.0f, -5.5f },
	{ 0.0f, 0.0f, -20.5f },
	{ 0.0f, 0.0f, -20.5f },
#else
	{ 0.0f, 0.0f, -15.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
#endif
} ;
VEC3 win_pos11[] = {
	{ -10.0f, 0.0f, -10.0f },
	{ -10.0f, 1.0f, -10.0f },
	{ -11.25f, -4.0f, 0.0f },
	{ -11.25f, -4.0f, 0.0f },
} ;
VEC3 win_pos12[] = {
#ifdef TARGET_DC
	{ -0.5f, 3.0f, -40.5f },
	{ 0.0f, 0.0f, -40.5f },
	{ 0.0f, 0.0f, -40.5f },
#else
	{ -0.5f, 3.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
#endif
} ;
VEC3 win_pos13[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 win_pos14[] = {
	{ 12.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 win_pos15[] = {
	{ 10.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 win_pos16[] = {
	{ 10.0f, -0.75f, 0.0f },
	{ 0.75f, -0.75f, 0.0f },
	{ 0.75f, -0.75f, 0.0f },
} ;
VEC3 win_pos17[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -25.0f, 0.0f, 0.0f },
} ;
VEC3 win_pos18[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 30.0f, 0.0f, 0.0f },
} ;
VEC3 win_pos19[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -45.0f, 0.0f, 0.0f },
} ;
VEC3 win_pos20[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 55.0f, 0.0f, 0.0f },
} ;
#ifdef TARGET_DC
VEC3 win_pos21[] = {
	{ 0.0f, 0.0f, -16.8f },
	{ 0.0f, 0.0f, -16.8f },
	{ 0.0f, 0.0f, -16.8f },
} ;
VEC3 win_pos22[] = {
	{ 12.0f, 0.0f, -15.3f },
	{ 0.0f, 0.0f, -15.3f },
	{ 0.0f, 0.0f, -15.3f },
} ;
VEC3 win_pos23[] = {
	{ 0.0f, 0.0f, -17.4f },
	{ 0.0f, 0.0f, -17.4f },
	{ 0.0f, 0.0f, -17.4f },
} ;
VEC3 win_pos24[] = {
	{ 0.0f, 0.0f, -13.0f },
	{ 0.0f, 0.0f, -13.0f },
	{ 0.0f, 0.0f, -13.0f },
} ;
VEC3 win_pos25[] = {
	{ 0.0f, 0.0f, -13.0f },
	{ 0.0f, 0.0f, -13.0f },
	{ 0.0f, 0.0f, -13.0f },
} ;
VEC3 win_pos26[] = {
	{ 0.0f, 0.0f, -21.0f },
	{ 0.0f, 0.0f, -21.0f },
	{ 0.0f, 0.0f, -21.0f },
} ;
#endif
VEC3 *win_pos_tbl[] = {
	win_pos0, win_pos1, win_pos2, win_pos3, win_pos4, win_pos5, win_pos6, win_pos7, win_pos8, win_pos9,
	win_pos10, win_pos11, win_pos12, win_pos13, win_pos14, win_pos15, win_pos16, win_pos17, win_pos18, win_pos19,
	win_pos20,
#ifdef TARGET_DC
	win_pos21, win_pos22, win_pos23, win_pos24, win_pos25, win_pos26,
#endif
} ;
/* the members' places, by the members and the side shown */
VEC3 win_member_pos[] = {
	{ 0.0f, 0.0f, -15.0f },
	{ 0.0f, 0.0f, -15.001f },
	{ 0.0f, -4.0f, -14.0f },
	{ -5.25f, 2.232f, -15.0f },
	{ -4.145f, 1.187f, -15.0f },
	{ 6.356f, -1.124f, -15.0f },
	{ 7.453f, -0.985f, -15.0f },
	{ -5.25f, 2.232f, -15.001f },
	{ -4.145f, 1.187f, -15.001f },
	{ 6.356f, -1.124f, -15.001f },
	{ 7.453f, -0.985f, -15.001f },
	{ -7.25f, 3.75f, -15.0f },
	{ -4.745f, -0.563f, -15.0f },
	{ 2.015f, -0.27f, -15.0f },
	{ 3.594f, 4.474f, -15.0f },
	{ 8.64f, 5.185f, -15.0f },
	{ 8.63f, -0.563f, -15.0f },
	{ -7.25f, 3.75f, -15.001f },
	{ -4.745f, -0.563f, -15.001f },
	{ 2.015f, -0.27f, -15.001f },
	{ 3.594f, 4.474f, -15.001f },
	{ 8.64f, 5.185f, -15.001f },
	{ 8.63f, -0.563f, -15.001f },
	{ -0.95f, -1.208f, -14.0f },
	{ 1.3f, -4.558f, -14.0f },
} ;
/* the turns or sizes of each model's keys */
VEC3 win_rot0[] = {
	{ 90.0f, -30.0f, 0.0f },
	{ 64.67f, 17.687f, 0.0f },
	{ 60.0f, 20.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 win_rot1[] = {
	{ 90.0f, -30.0f, 0.0f },
	{ 60.0f, 20.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 win_rot2[] = {
	{ 90.0f, -30.0f, 0.0f },
	{ 50.0f, 20.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 win_rot3[] = {
	{ 0.0f, 13.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 win_rot4[] = {
	{ 1.0f, 0.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
} ;
VEC3 *win_rot_tbl[] = {
	win_rot0, win_rot1, win_rot2, win_rot3, win_rot4,
} ;
/* the frames of each model's keys */
Sint16 win_key0[] = { 66, 70, 95, 300, -1 } ;
Sint16 win_key1[] = { 60, 85, 86, 90, 300, -1 } ;
Sint16 win_key2[] = { 70, 95, 300, -1 } ;
Sint16 win_key3[] = { 90, 300, -1 } ;
Sint16 win_key4[] = { 105, 300, -1 } ;
Sint16 win_key5[] = { 45, 89, -1 } ;
Sint16 win_key6[] = { 115, 300, -1 } ;
Sint16 win_key7[] = { 110, 300, -1 } ;
Sint16 win_key8[] = { 300, -1 } ;
Sint16 *win_key_tbl[] = {
	win_key0, win_key1, win_key2, win_key3, win_key4, win_key5, win_key6, win_key7, win_key8,
} ;

/*==============================================================*/
/*			The screen's models									*/
/*==============================================================*/
void Dm06_set( void )
{
	PLAYER_WORK *w ;
	PLAYER_WORK *pl ;
	WIN_OBJ *ot ;
	Uint32 i ;
	Sint32 j ;

	ot = win_obj_tbl ;
	for( i = 0 ; i < 55 ; i ++ , ot ++ ){
		w = Pull_work( NULL, 5, 1 ) ;
		w->jmp_addr = dm06_mv ;
		w->in_screen = 0 ;
		w->routine_3 = ot->obj ;
		w->obj_no = ot->obj ;
		w->obj = scene_head->obj[ot->obj] ;
		/* a model's bytes: type its row of places, type0 of turns, id its kind, dir the key reached */
		w->type = ot->pos ;
		w->type0 = ot->rot ;
		VS_WK( w )->start = w->timer0 = ot->time ;
		w->id = ot->kind ;
		w->dir = 0 ;
		w->draw_type |= OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
		VS_WK( w )->key = win_key_tbl[ot->key] ;
	}
	for( j = 0 ; j < 16 ; j ++ ){
		w = Pull_work( NULL, 5, 1 ) ;
		w->jmp_addr = dm06_mv ;
		w->in_screen = 0 ;
		w->id = 4 ;
		w->type = j / 8 ;
		w->type0 = j % 8 ;
		w->timer0 = j / 8 ? 40 : 42 ;
		w->timer0 += w->type0 * 3 ;
		w->draw_type |= OBJ_POS | OBJ_SCALE ;
	}
	w = Pull_work( NULL, 5, 1 ) ;
	w->jmp_addr = dm06_mv ;
	w->in_screen = 0 ;
	w->id = 2 ;
	w->timer0 = 88 ;
	pl = &player_work[Sys->win_player] ;
	rank_set_sub( pl->gp_point < 0 ? -pl->gp_point : pl->gp_point, 7 ) ;
}

/*--------------------------------------------------------------*/
/*			A model's keys, counted								*/
/*--------------------------------------------------------------*/
static void get_tbl_num( PLAYER_WORK *w, Sint16 *key )
{
	Sint32 i ;
	Sint32 n ;

	for( i = 0 ; ; i ++ ) if( key[i] == 0 || key[i] == -1 ) break ;
	n = i ;
	if( !i ) while( 1 ) ;		/* a model with no keys */
	VS_WK( w )->keys = n - 1 ;
}

/*--------------------------------------------------------------*/
/*			The key the screen's frame is in, the frames into	*/
/*			it (timer0) and its length (timer1)					*/
/*--------------------------------------------------------------*/
static void get_seq_idx( PLAYER_WORK *w, Sint16 *key )
{
	Sint32 i ;

	if( Sys->cnt_3 < key[0] ){
		w->timer1 = key[0] - VS_WK( w )->start ;
		w->timer0 = Sys->cnt_3 - VS_WK( w )->start ;
		w->dir = 0 ;
	} else {
		for( i = 0 ; i < VS_WK( w )->keys ; i ++ ){
			if( Sys->cnt_3 >= key[i] && Sys->cnt_3 < *( key + i + 1 ) ){
				w->timer0 = Sys->cnt_3 - key[i] ;
				w->timer1 = *( key + i + 1 ) - key[i] ;
				w->dir = i + 1 ;
				return ;
			}
		}
		w->dir = VS_WK( w )->keys ;
		w->timer1 = Sys->cnt_3 ;
		w->timer0 = Sys->cnt_3 ;
	}
}

/*--------------------------------------------------------------*/
/*			A model put at its key no							*/
/*--------------------------------------------------------------*/
static void dm06_tbl_set( PLAYER_WORK *w, Sint16 no )
{
	w->pos = win_pos_tbl[w->type][no] ;
	if( w->type0 != 0xff ) w->rot = win_rot_tbl[w->type0][no] ;
	else {
		w->rot.x = 0.0f ;
		w->rot.y = 0.0f ;
		w->rot.z = 0.0f ;
	}
}

/*--------------------------------------------------------------*/
/*			A model's place between its keys					*/
/*--------------------------------------------------------------*/
static void dm06_pos_set( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	now = &win_pos_tbl[w->type][w->dir] ;
	next = &win_pos_tbl[w->type][w->dir + 1] ;
	t = ( Float )w->timer0 / w->timer1 ;
	w->pos.x = WIN_LERP( now->x, next->x, t ) ;
	w->pos.y = WIN_LERP( now->y, next->y, t ) ;
	w->pos.z = WIN_LERP( now->z, next->z, t ) ;
}

/*--------------------------------------------------------------*/
/*			Its turn											*/
/*--------------------------------------------------------------*/
static void dm06_ang_set( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	if( w->type0 != 0xff ){
		now = &win_rot_tbl[w->type0][w->dir] ;
		next = &win_rot_tbl[w->type0][w->dir + 1] ;
		t = ( Float )w->timer0 / w->timer1 ;
		w->rot.x = WIN_LERP( now->x, next->x, t ) ;
		w->rot.y = WIN_LERP( now->y, next->y, t ) ;
		w->rot.z = WIN_LERP( now->z, next->z, t ) ;
	} else {
		w->rot.x = 0.0f ;
		w->rot.y = 0.0f ;
		w->rot.z = 0.0f ;
	}
}

/*--------------------------------------------------------------*/
/*			Its size											*/
/*--------------------------------------------------------------*/
static void dm06_scl_set( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	now = &win_rot_tbl[w->type0][w->dir] ;
	next = &win_rot_tbl[w->type0][w->dir + 1] ;
	t = ( Float )w->timer0 / w->timer1 ;
	w->scale.x = WIN_LERP( now->x, next->x, t ) ;
	w->scale.y = WIN_LERP( now->y, next->y, t ) ;
	w->scale.z = WIN_LERP( now->z, next->z, t ) ;
}

/*==============================================================*/
/*			A model of the screen, run by its kind; all go		*/
/*			after frame 300 but kinds 13 on						*/
/*==============================================================*/
static void dm06_mv( PLAYER_WORK *w )
{
	static void ( *dm06_id_jmp[] )( PLAYER_WORK *w ) = {
		dm06_id00, dm06_id01, dm06_id02, dm06_id03, dm06_id04, dm06_id05, dm06_id05, dm06_id05, dm06_id05, dm06_id09,
		dm06_id0a, dm06_id0b, dm06_id0c, dm06_id0d, dm06_id0e, dm06_id0f, dm06_id10, dm06_id11,
	} ;

	if( Sys->cnt_3 < 0 ){
		Push_work( w ) ;
		return ;
	}
	if( w->id < 13 && Sys->cnt_3 > 300 ){
		Push_work( w ) ;
		return ;
	}
	dm06_id_jmp[w->id]( w ) ;
}

/*==============================================================*/
/*			Kind 0: moved and turned along its keys				*/
/*==============================================================*/
static void dm06_id00( PLAYER_WORK *w )
{
	static void ( *dm06_id00_jmp[] )( PLAYER_WORK *w ) = { dm06_id00_init, dm06_id00_move, } ;

	dm06_id00_jmp[w->routine_0]( w ) ;
}
static void dm06_id00_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm06_pos_set( w ) ;
	dm06_ang_set( w ) ;
}

static void dm06_id00_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	if( w->routine_1 == 0 ){
		get_seq_idx( w, VS_WK( w )->key ) ;
		dm06_pos_set( w ) ;
		dm06_ang_set( w ) ;
		w->in_screen = 1 ;
		if( w->timer0 == w->timer1 ){
			key = VS_WK( w )->key ;
			if( key[w->dir + 1] < 0 ) w->in_screen = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kind 1: put at its first key						*/
/*==============================================================*/
static void dm06_id01( PLAYER_WORK *w )
{
	static void ( *dm06_id01_jmp[] )( PLAYER_WORK *w ) = { dm06_id01_init, dm06_id01_move, } ;

	dm06_id01_jmp[w->routine_0]( w ) ;
}
static void dm06_id01_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	dm06_tbl_set( w, 0 ) ;
}

static void dm06_id01_move( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*			Kind 2: the select's back set at its frame			*/
/*==============================================================*/
static void dm06_id02( PLAYER_WORK *w )
{
	static void ( *dm06_id02_jmp[] )( PLAYER_WORK *w ) = { dm06_id02_init, dm06_id02_move, } ;

	dm06_id02_jmp[w->routine_0]( w ) ;
}
static void dm06_id02_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	sel_item00_set() ;
	w->routine_0 ++ ;
}

static void dm06_id02_move( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 3: nothing										*/
/*==============================================================*/
static void dm06_id03( PLAYER_WORK *w )
{
	static void ( *dm06_id03_jmp[] )( PLAYER_WORK *w ) = { dm06_id03_init, dm06_id03_move, } ;

	dm06_id03_jmp[w->routine_0]( w ) ;
}
static void dm06_id03_init( PLAYER_WORK *w )
{
}

static void dm06_id03_move( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*			Kind 4: a bar across the screen that thins out		*/
/*==============================================================*/
static void dm06_id04( PLAYER_WORK *w )
{
	static void ( *dm06_id04_jmp[] )( PLAYER_WORK *w ) = { dm06_id04_init, dm06_id04_move, } ;

	dm06_id04_jmp[w->routine_0]( w ) ;
}
static void dm06_id04_init( PLAYER_WORK *w )
{
	static Float win_bar_y[] = { 3.25f, 2.45f, 1.65f, 0.85f, 0.05f, -0.75f, -1.55f, -2.35f, } ;
	static Float win_bar_x[] = { -4.5f, -3.7f, -2.9f, -2.1f, -1.3f, -0.5f, 0.3f, 1.1f, } ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	if( !w->type ){
		w->pos.x = 3.0f ;
		w->pos.y = win_bar_y[w->type0] ;
		w->pos.z = -5.0f ;
		w->timer1 = 67 - w->timer0 ;
		w->timer0 = 67 ;
	} else {
		w->pos.x = win_bar_x[w->type0] ;
		w->pos.y = -2.0f ;
		w->pos.z = -5.0f ;
		w->timer1 = 65 - w->timer0 ;
		w->timer0 = 65 ;
	}
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->spd.x = -1.0f / w->timer1 ;
	w->obj_no = w->type + 63 ;
	w->obj = scene_head->obj[w->type + 63] ;
}

static void dm06_id04_move( PLAYER_WORK *w )
{
	if( !w->type ) w->scale.y += w->spd.x ;
	else w->scale.x += w->spd.x ;
	if( -- w->timer1 < 0 || w->timer0 <= Sys->cnt_3 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kinds 5 to 8: a member of the winning team, kept	*/
/*			or not by the team's members and the scene's choice	*/
/*==============================================================*/
static void dm06_id05( PLAYER_WORK *w )
{
	static void ( *dm06_id05_jmp[] )( PLAYER_WORK *w ) = { dm06_id05_init, dm06_id05_move, } ;

	dm06_id05_jmp[w->routine_0]( w ) ;
}
static void dm06_id05_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Sint16 *key ;
	Sint16 add ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	add = 0 ;
	if( !Sys->win_player ) pl = player_work ;
	else pl = &player_work[1] ;
	if( pl->team_cnt == 1 || Sys->battle_type == BATTLE_SINGLE ){
		if( w->id != 5 ){
			Push_work( w ) ;
			return ;
		}
	} else if( mes_kind ){
		if( w->id == 8 ){
			Push_work( w ) ;
			return ;
		}
		if( w->id != 5 ){
			if( pl->team_cnt == 2 ){
				if( w->id == 7 ){
					Push_work( w ) ;
					return ;
				}
				w->type ++ ;
				add = 2 ;
			} else if( pl->team_cnt == 3 ){
				if( w->id == 6 ){
					Push_work( w ) ;
					return ;
				}
				w->type ++ ;
				add = 3 ;
			}
		} else if( w->type != 2 ){
			Push_work( w ) ;
			return ;
		}
	} else {
		if( w->id == 5 ){
			Push_work( w ) ;
			return ;
		}
		if( w->id != 8 ){
			if( pl->team_cnt == 2 ){
				if( w->id == 7 ){
					Push_work( w ) ;
					return ;
				}
			} else if( pl->team_cnt == 3 && w->id == 6 ){
				Push_work( w ) ;
				return ;
			}
		}
	}
	get_tbl_num( w, VS_WK( w )->key ) ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	key = VS_WK( w )->key ;
	w->timer1 = key[w->dir] - w->timer0 ;
	w->timer0 = 0 ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_SCALE ;
	w->obj_no = w->routine_3 + add ;
	w->obj = scene_head->obj[( Sint16 )( w->routine_3 + add )] ;
	w->pos = win_member_pos[w->type] ;
	dm06_scl_set( w ) ;
}

static void dm06_id05_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	if( w->routine_1 ) return ;
	w->timer0 ++ ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm06_scl_set( w ) ;
	if( w->timer0 >= w->timer1 ){
		w->dir ++ ;
		w->timer0 = 0 ;
		key = VS_WK( w )->key ;
		w->timer1 = key[w->dir] ;
		if( !w->timer1 ) w->routine_1 ++ ;
		else if( w->timer1 < 0 ) Push_work( w ) ;
		else w->timer1 -= *( key + w->dir - 1 ) ;
	}
}

/*==============================================================*/
/*			Kind 9: a plate's texture set, or a flash			*/
/*==============================================================*/
static void dm06_id09( PLAYER_WORK *w )
{
	static void ( *win_obj9_jmp[] )( PLAYER_WORK *w ) = { dm06_id09_init, dm06_id09_move, } ;

	win_obj9_jmp[w->routine_0]( w ) ;
}
static void dm06_id09_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->in_screen = 1 ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_UV_SCROLL ;
	dm06_id09_move( w ) ;
}

static void dm06_id09_move( PLAYER_WORK *w )
{
	static Uint8 win_obj9_tbl[] = { 0, 7, } ;

	if( w->type != 4 ) w->scroll_v = win_obj9_tbl[w->type] * 0.0625f ;
	else {
		switch( w->routine_1 ){
		case 0:
			w->timer0 = 20 ;
			w->routine_1 ++ ;
			break ;
		case 1:
			if( -- w->timer0 < 0 ){
				w->in_screen ^= 1 ;
				w->timer0 = 20 ;
			}
			break ;
		}
	}
}

/*==============================================================*/
/*			Kind 10: a plate along its keys, while a side		*/
/*			plays												*/
/*==============================================================*/
static void dm06_id0a( PLAYER_WORK *w )
{
	static void ( *dm06_id0a_jmp[] )( PLAYER_WORK *w ) = { dm06_id0a_init, dm06_id0a_move, } ;

	dm06_id0a_jmp[w->routine_0]( w ) ;
}
static void dm06_id0a_init( PLAYER_WORK *w )
{
	if( !Sys->entry_flag ){
		Push_work( w ) ;
		return ;
	}
	if( Sys->cnt_3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->in_screen = 1 ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	if( !mes_kind ) w->type ++ ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm06_pos_set( w ) ;
}

static void dm06_id0a_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm06_pos_set( w ) ;
	if( w->id != 12 ) w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) w->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 11: the plate of the wins, one or more			*/
/*==============================================================*/
static void dm06_id0b( PLAYER_WORK *w )
{
	static void ( *dm06_id0b_jmp[] )( PLAYER_WORK *w ) = { dm06_id0b_init, dm06_id0a_move, } ;

	dm06_id0b_jmp[w->routine_0]( w ) ;
}
static void dm06_id0b_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	if( !Sys->entry_flag ){
		Push_work( w ) ;
		return ;
	}
	dm06_id0a_init( w ) ;
	if( Sys->cnt_3 >= w->timer0 ){
		if( Sys->vs_flag ){
			if( !Sys->win_player ) pl = player_work ;
			else pl = &player_work[1] ;
			if( pl->win_cnt > 1 ) w->routine_3 = 69 ;
			else w->routine_3 += 1 ;
			w->obj_no = ( Uint8 )w->routine_3 ;
			w->obj = scene_head->obj[( Uint8 )w->routine_3] ;
		}
	}
}

/*==============================================================*/
/*			Kind 12: a digit of the score, or of the wins		*/
/*==============================================================*/
static void dm06_id0c( PLAYER_WORK *w )
{
	static void ( *dm06_id0c_jmp[] )( PLAYER_WORK *w ) = { dm06_id0c_init, dm06_id0a_move, } ;

	dm06_id0c_jmp[w->routine_0]( w ) ;
}
static void dm06_id0c_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Sint8 n ;

	if( !Sys->entry_flag ){
		Push_work( w ) ;
		return ;
	}
	if( Sys->cnt_3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->in_screen = 1 ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_UV_SCROLL ;
	if( !mes_kind ) w->type ++ ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm06_pos_set( w ) ;
	if( !Sys->vs_flag ){
		pl = &player_work[Sys->win_player] ;
		switch( w->type0 ){
		case 0:
			if( pl->gp_point < 0 ) w->scroll_v = 0.546875f ;
			else Push_work( w ) ;
			break ;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
			n = get_gp_pts( w->type0 - 1 ) ;
			if( n < 0 ){
				w->in_screen = 0 ;
				break ;
			}
			w->scroll_v = n * 0.0546875f ;
			break ;
		}
	} else {
		if( !Sys->win_player ) pl = player_work ;
		else pl = &player_work[1] ;
		switch( w->type0 ){
		case 0:
			if( pl->win_cnt < 100 ) w->in_screen = 0 ;
			n = pl->win_cnt / 100 ;
			w->scroll_v = n * 0.0546875f ;
			break ;
		case 1:
			if( pl->win_cnt < 10 ) w->in_screen = 0 ;
			n = pl->win_cnt % 100 / 10 ;
			w->scroll_v = n * 0.0546875f ;
			break ;
		case 2:
			n = pl->win_cnt % 10 ;
			w->scroll_v = n * 0.0546875f ;
			break ;
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
			Push_work( w ) ;
			break ;
		}
	}
}

/*==============================================================*/
/*			Kind 13: a texture that circles, then flickers		*/
/*==============================================================*/
static void dm06_id0d( PLAYER_WORK *w )
{
	static void ( *dm06_id0d_jmp[] )( PLAYER_WORK *w ) = { dm06_id0d_init, dm06_id0d_move, } ;

	dm06_id0d_jmp[w->routine_0]( w ) ;
}
static void dm06_id0d_init( PLAYER_WORK *w )
{
	static Float id0d_pos_tbl[] = { -10.0f, -9.98f, -9.98f, } ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->timer0 = 4 ;
	w->timer1 = 0 ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_POS | OBJ_UV_SCROLL ;
	w->in_screen = 1 ;
	w->spd.x = 0.00390625f ;
	w->spd.y = 0.00390625f ;
	w->pos.z = id0d_pos_tbl[w->type] ;
}

static void dm06_id0d_move( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0:
		w->scroll_u = w->spd.x * nlSin( DEG_ANG( w->timer1 ) ) * 16.0f ;
		w->scroll_v = w->spd.y * nlCos( DEG_ANG( w->timer1 ) ) * 16.0f ;
		w->timer1 += 0x200 ;
		if( -- w->timer0 < 0 ){
			w->in_screen = 0 ;
			w->routine_1 ++ ;
			w->timer0 = 16 ;
		}
		break ;
	case 1:
		if( Sys->cnt_3 < 308 ) break ;
		w->routine_1 ++ ;
	case 2:
		w->scroll_u = w->spd.x * nlSin( DEG_ANG( w->timer1 ) ) * 16.0f ;
		w->scroll_v = w->spd.y * nlCos( DEG_ANG( w->timer1 ) ) * 16.0f ;
		w->timer1 += 0x200 ;
		if( !( Rnd() & 3 ) ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		if( -- w->timer0 < 0 ){
			w->routine_1 ++ ;
			w->timer0 = 0 ;
			w->in_screen = 1 ;
		}
		break ;
	case 3:
		w->scroll_u = w->spd.x * nlSin( DEG_ANG( w->timer1 ) ) * 16.0f ;
		w->scroll_v = w->spd.y * nlCos( DEG_ANG( w->timer1 ) ) * 16.0f ;
		w->timer1 += 0x200 ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 14: a model that rises, swaying				*/
/*==============================================================*/
static void dm06_id0e( PLAYER_WORK *w )
{
	static void ( *dm06_id0e_jmp[] )( PLAYER_WORK *w ) = { dm06_id0e_init, dm06_id0e_move, } ;

	dm06_id0e_jmp[w->routine_0]( w ) ;
}
static void dm06_id0e_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
#ifdef TARGET_DC
	w->draw_type |= OBJ_POS ;
	w->pos.z = -10.0f ;
#endif
	w->in_screen = 1 ;
	w->spd.y = 0.03125f ;
	w->spd.x = 0.1171875f ;
}

static void dm06_id0e_move( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0:
		w->pos.y += w->spd.x ;
		w->pos.y += w->spd.y * nlSin( DEG_ANG( w->timer1 ) ) * 16.0f ;
		w->timer1 += 0x200 ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 15: a model that drifts across					*/
/*==============================================================*/
static void dm06_id0f( PLAYER_WORK *w )
{
	static void ( *dm06_id0f_jmp[] )( PLAYER_WORK *w ) = { dm06_id0f_init, dm06_id0f_move, } ;

	dm06_id0f_jmp[w->routine_0]( w ) ;
}
static void dm06_id0f_init( PLAYER_WORK *w )
{
	static Float win_obj15_x[] = { -25.0f, 30.0f, -45.0f, 55.0f, } ;
	static Float win_obj15_z[] = { -30.0f, -34.0f, -33.0f, -31.0f, } ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->timer1 = 480 ;
	w->spd.x = win_obj15_x[w->type - 17] / w->timer1 ;
	w->pos.z = win_obj15_z[w->type - 17] ;
}

static void dm06_id0f_move( PLAYER_WORK *w )
{
	w->pos.x += w->spd.x ;
}

/*==============================================================*/
/*			Kind 16: moved and turned along its keys, then		*/
/*			its colour fades									*/
/*==============================================================*/
static void dm06_id10( PLAYER_WORK *w )
{
	static void ( *dm06_id10_jmp[] )( PLAYER_WORK *w ) = { dm06_id10_init, dm06_id10_move, } ;

	dm06_id10_jmp[w->routine_0]( w ) ;
}
static void dm06_id10_init( PLAYER_WORK *w )
{
	dm06_id00_init( w ) ;
}

static void dm06_id10_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm06_pos_set( w ) ;
	dm06_ang_set( w ) ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) w->in_screen = 0 ;
	}
	if( !w->routine_1 ){
		if( Sys->cnt_3 >= 59 ){
			w->routine_1 ++ ;
			w->spd.x = ( 1.0f - 0.9f ) / 30 ;		/* to 0.9, 0.3 and 0 in 30 frames */
			w->spd.y = ( 1.0f - 0.3f ) / 30 ;
			w->spd.z = ( 1.0f - 0.0f ) / 30 ;
			w->rate_x = 30 ;
			w->draw_type |= OBJ_FADE ;
			w->col.r = w->col.g = w->col.b = 1.0f ;
		}
	} else if( w->routine_1 == 1 ){
		if( -- w->rate_x < 0 ) w->routine_1 ++ ;
		else {
			w->col.r -= w->spd.x ;
			w->col.g -= w->spd.y ;
			w->col.b -= w->spd.z ;
		}
	}
}

/*==============================================================*/
/*			Kind 17: nothing									*/
/*==============================================================*/
static void dm06_id11( PLAYER_WORK *w )
{
	static void ( *dm06_id11_jmp[] )( PLAYER_WORK *w ) = { dm06_id11_init, dm06_id11_move, } ;

	dm06_id11_jmp[w->routine_0]( w ) ;
}
static void dm06_id11_init( PLAYER_WORK *w )
{
}

static void dm06_id11_move( PLAYER_WORK *w )
{
}

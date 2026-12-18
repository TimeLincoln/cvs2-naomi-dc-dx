/* The fifth talk: its models, each moved by its keys and its own way of moving (one growing and
   flickering, one through eight models, one swinging), its steps and its lines; Start skips it. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "font.h"

/* a step of the talk: its frames, the screen faded as it starts, and the narrator's line (-1
   none) */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the talk */
	Sint8	fade ;		/* 002 */
	Sint8	na ;		/* 003 */
} TALK5_STEP ;

/* a key of a model: its frames, its place and colour, set at once or moved to from the key
   before, and whether it is shown */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the model */
	Sint8	pos ;		/* 002 */
	Sint8	unk_03 ;	/* 003 */
	Sint8	unk_04 ;	/* 004 */
	Sint8	col ;		/* 005 */
	Sint8	jump ;		/* 006 */
	Sint8	disp ;		/* 007 */
} TALK5_KEY ;

/* a model of the talk: its model, its keys, how it moves, and its list (5, or 6 if set) */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	kind ;		/* 002 */
	Sint8	list ;		/* 003 */
} TALK5_OBJ ;

/* a line: its frames, its line (from the 26th), and whether it is shown (-1 not) */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Uint8	no ;		/* 002 */
	Sint8	pos ;		/* 003 */
} TALK5_MSG ;

extern Sint32 CheckDemoCut( Sint32 mode ) ;
extern void ending_sl_vo_work_init( void ) ;
extern void ending_sl_vo_init( Sint8 in, Uint8 no, Sint16 time ) ;
extern void ending_sl_vo_move( void ) ;
extern void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;

static void dm25_init( void ) ;
static void dm25_wait( void ) ;
static void dm25_move( void ) ;
static void dm25_exit( void ) ;
static void dm25_mes_init( void ) ;
static void dm25_mes_move( void ) ;
static void dm25_work_set( void ) ;
static void dm25_work_ini( PLAYER_WORK *ew ) ;
static void dm25_work_move( PLAYER_WORK *ew ) ;
static void dm25_work_mov00( PLAYER_WORK *ew ) ;
static void dm25_work_mov01( PLAYER_WORK *ew ) ;
static void dm25_work_mov02( PLAYER_WORK *ew ) ;
static void dm25_work_mov03( PLAYER_WORK *ew ) ;
static void dm25_work_mov( PLAYER_WORK *ew ) ;
static void dm25_work_die( PLAYER_WORK *ew ) ;
static void dm25_work_calc( PLAYER_WORK *ew ) ;
static VEC3 dm25_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;
static float dm25_calc_point( float from, float to, Sint32 n, Sint32 t ) ;

static VEC3 talk5_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, -7.5f },
	{ -2.0f, 23.7f, 0.0f },
	{ 0.0f, -2.56f, 0.0f },
	{ 0.0f, -3.9f, -6.4117f },
	{ -2.0f, 19.7f, 0.0f },
	{ 1.6f, 1.9f, -6.41f },
	{ 0.0f, 0.0f, -6.4117f },
	{ 0.0f, 0.0f, -6.4116f },
	{ 0.0f, 0.0f, -13.5f },
	{ 0.0f, 0.0f, -6.4f },
	{ 0.0f, 0.0f, -0.01f },
} ;
static NLCOLOR talk5_col[] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.0f, 0.0f, 0.0f },
	{ 1.0f, 0.8545f, 0.8545f, 0.8545f },
} ;
static TALK5_STEP talk5_step[] = {
	{     1,   0,   5 },
	{   591,   0,  -1 },
	{   168,   0,   7 },
	{    20,   1,  -1 },
	{    -1,   0,  -1 },
} ;
static TALK5_KEY talk5_key0[] = {
	{   240,   9,   0,   0,   0,   1,   1 },
	{   540,   1,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key1[] = {
	{   240,  10,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key2[] = {
	{   240,   7,   0,   0,   0,   1,   0 },
	{   240,   4,   0,   0,   0,   0,   1 },
	{   110,   4,   0,   0,   0,   1,   1 },
	{   190,   4,   0,   0,   0,   1,   0 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key3[] = {
	{   240,   8,   0,   0,   0,   1,   0 },
	{   350,   8,   0,   0,   0,   1,   0 },
	{   190,   8,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key5[] = {
	{   240,   6,   0,   0,   1,   1,   0 },
	{   350,   6,   0,   0,   1,   1,   0 },
	{     2,   6,   0,   0,   1,   1,   0 },
	{     8,   6,   0,   0,   0,   0,   1 },
	{   180,   6,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key4[] = {
	{   240,   2,   0,   0,   0,   1,   0 },
	{   240,   5,   0,   0,   0,   0,   1 },
	{   110,   5,   0,   0,   0,   1,   1 },
	{   190,   5,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key6[] = {
	{   780,   0,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key7[] = {
	{   240,  11,   0,   0,   0,   1,   1 },
	{   240,  11,   0,   0,   0,   1,   1 },
	{   240,  11,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key8[] = {
	{   240,   3,   0,   0,   0,   1,   1 },
	{   240,   3,   0,   0,   0,   1,   1 },
	{   240,   3,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key9[] = {
	{   240,   0,   0,   0,   2,   1,   0 },
	{   540,   0,   0,   0,   2,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key10[] = {
	{   240,   0,   0,   0,   2,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY *talk5_key_tbl[] = {
	talk5_key0, talk5_key1, talk5_key2, talk5_key3, talk5_key4,
	talk5_key5, talk5_key6, talk5_key7, talk5_key8, talk5_key9,
	talk5_key10,
} ;
static TALK5_OBJ talk5_obj[] = {
	{   0,   0,   2,   0 },
	{   8,   1,   0,   0 },
	{   9,   2,   0,   0 },
	{  10,   3,   0,   0 },
	{  11,   4,   3,   0 },
	{  16,   5,   1,   0 },
	{  14,   7,   0,   1 },
	{  13,   8,   0,   1 },
	{  -1,   0,   0,   0 },
} ;
static TALK5_MSG talk5_msg[] = {
	{   240,   2,  2 },
	{   240,   3,  2 },
	{   240,   4,  2 },
	{    -1,   0,  0 },
} ;

/****************************************************************/
/*			The talk: 1 once it has ended						*/
/****************************************************************/
Sint32 Dm25_set( void )
{
	static void ( *talk5_jmp[] )( void ) = {
		dm25_init, dm25_wait, dm25_move, dm25_exit,
	} ;

	talk5_jmp[Sys->r_no_7]() ;
	if( Sys->r_no_7 == 0 ) return 1 ;
	if( CheckDemoCut( 1 ) ) Sys->r_no_7 = 3 ;
	if( !Sys->demo_cut_flag ){
		Work_move( 5 ) ;
		Work_move( 6 ) ;
	}
	GameTransSet( scene_disp_c ) ;
	return 0 ;
}

/* the lines and the files; none once skipped */
static void dm25_init( void )
{
	if( Sys->demo_cut_flag ){
		Sys->r_no_7 = 0 ;
		Sys->demo_cut_flag = 0 ;
		return ;
	}
	Sys->r_no_7 ++ ;
	Sys->cnt_2 = Sys->cnt_6 = Sys->cnt_5 = Sys->cnt_4 = Sys->cnt_3 = 0 ;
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
	dm25_mes_init() ;
	ending_sl_vo_work_init() ;
	scene_file_set( SCENE_TALK_5 ) ;
	country_file2_load() ;
	scene_sound_load( 1 ) ;
	Sys->cnt_6 = talk5_step[Sys->cnt_3].time ;
}

/* once the files are in: the models, the fade in, the song and the narrator */
static void dm25_wait( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_7 ++ ;
	dm25_work_set() ;
	screen_fade_set( 0xffff0000, 20, SCREEN_FADE_IN ) ;
	sdStreamStopN() ;
#ifdef TARGET_DC
	bgm_load( BGM_DM02 ) ;
#else
	bgm_req( BGM_DM02 ) ;
#endif
	Sys->cnt_2 = 1 ;
	if( talk5_step[Sys->cnt_3].na >= 0 ){
		CpSnd_sl_vo_Req( talk5_step[Sys->cnt_3].na, 8, 0 ) ;
	}
}

/* the steps, to the last */
static void dm25_move( void )
{
	if( -- Sys->cnt_6 <= 0 ){
		Sys->cnt_3 ++ ;
		Sys->cnt_6 = talk5_step[Sys->cnt_3].time ;
		if( talk5_step[Sys->cnt_3].fade != 0 ){
			screen_fade_set( 0xff101010, 20, SCREEN_FADE_OUT ) ;
			ending_sl_vo_init( 0, 5, 20 ) ;
		}
		if( talk5_step[Sys->cnt_3].na >= 0 ){
			CpSnd_sl_vo_Req( talk5_step[Sys->cnt_3].na, 8, 0 ) ;
		}
		if( Sys->cnt_6 == -1 ){
			Sys->r_no_7 ++ ;
			return ;
		}
	}
	ending_sl_vo_move() ;
	dm25_mes_move() ;
}

/* the fade out: the talk marked seen once its files were in, the narrator stopped, the music
   too otherwise, and the models freed */
static void dm25_exit( void )
{
	if( screen_fade_ck() ) return ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_6 = Sys->cnt_5 = Sys->cnt_4 = Sys->cnt_3 = 0 ;
	Sys->bgm_noreq_flag = 0 ;
	if( Sys->cnt_2 ) Sys->bgm_noreq_flag = 1 ;
	CpSnd_sl_vo_Req( 6, 8, 0 ) ;
	if( !Sys->bgm_noreq_flag ) sdStreamStopN() ;
	Sys->demo_cut_flag = 0 ;
	Work_chain_init( 5 ) ;
}

/****************************************************************/
/*			The lines											*/
/****************************************************************/
static void dm25_mes_init( void )
{
	Sys->cnt_5 = 0 ;
	Sys->cnt_4 = talk5_msg[Sys->cnt_5].time ;
	nfInit( 0 ) ;
}

static void dm25_mes_move( void )
{
	Sint16 line ;

	if( Sys->cnt_4 < 0 ) return ;
	if( -- Sys->cnt_4 == 0 ){
		Sys->cnt_5 ++ ;
		Sys->cnt_4 = talk5_msg[Sys->cnt_5].time ;
		if( Sys->cnt_4 < 0 ) return ;
	}
	if( talk5_msg[Sys->cnt_5].pos >= 0 ){
		line = talk5_msg[Sys->cnt_5].no + 26 ;
		dm_mes_put00( line, 5, 3 ) ;
	}
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
static void dm25_work_set( void )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; ; i ++ ){
		if( talk5_obj[i].obj < 0 ) return ;
		if( talk5_obj[i].list ){
			if( ( ew = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		} else {
			if( ( ew = Pull_work( NULL, 5, 0 ) ) == NULL ) break ;
		}
		ew->jmp_addr = dm25_work_move ;
		/* id: its row of talk5_obj; type its routine (dm25_work_move_jp) */
		ew->id = i ;
		dm25_work_ini( ew ) ;
	}
}

/* at its first key */
static void dm25_work_ini( PLAYER_WORK *ew )
{
	TALK5_OBJ *obj ;
	TALK5_KEY *key ;

	ew->rate_x = 0 ;
	obj = &talk5_obj[ew->id] ;
	key = &talk5_key_tbl[obj->key][ew->rate_x] ;
	ew->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
	ew->pos = talk5_pos[key->pos] ;
	ew->col = talk5_col[key->col] ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->type = obj->kind ;
	ew->timer0 = key->time ;
	ew->in_screen = key->disp ;
}

/* by how it moves */
static void dm25_work_move( PLAYER_WORK *ew )
{
	static void ( *dm25_work_move_jp[] )( PLAYER_WORK *ew ) = {
		dm25_work_mov00, dm25_work_mov01, dm25_work_mov02, dm25_work_mov03,
	} ;

	dm25_work_move_jp[ew->type]( ew ) ;
}

/* by its keys alone */
static void dm25_work_mov00( PLAYER_WORK *ew )
{
	dm25_work_mov( ew ) ;
}

/* growing from nothing at its fourth key, then flickering */
static void dm25_work_mov01( PLAYER_WORK *ew )
{
	TALK5_OBJ *obj ;

	obj = &talk5_obj[ew->id] ;
	if( 0 ) obj->obj = 0 ;	/* left out of the build */
	dm25_work_mov( ew ) ;
	if( ew->routine_1 == 0 ){
		ew->routine_1 ++ ;
		ew->draw_type |= OBJ_SCALE ;
		ew->scale.x = 0.0f ;
		ew->scale.y = 0.0f ;
		ew->scale.z = 1.0f ;
		ew->acc.x = ew->acc.y = 0.125f ;
	}
	switch( ew->rate_x ){
	case 0:
	case 1:
	case 2:
		break ;
	case 3:
		ew->scale.x = ew->scale.x + ew->acc.x ;
		ew->scale.y = ew->scale.y + ew->acc.y ;
		if( ew->timer0 <= 1 ) ew->col.b = 0.0f ;
		break ;
	default:
		ew->col.b = 0.0f ;
		if( ew->timer0 % 2 ) ew->col.r = ew->col.g = 1.0f ;
		else ew->col.r = ew->col.g = 0.9f ;
		ew->col.g = ew->col.g * 0.18f ;
		break ;
	}
}

/* through eight models from its own, one every other two frames */
static void dm25_work_mov02( PLAYER_WORK *ew )
{
	dm25_work_mov( ew ) ;
	if( ( ew->timer0 / 2 ) % 2 == 0 ){
		ew->rate_gx = ( ew->rate_gx + 1 ) % 8 ;
		ew->obj_no = ew->rate_y + ew->rate_gx ;
		ew->obj = scene_head->obj[( Sint16 )( ew->rate_y + ew->rate_gx )] ;
	}
}

/* swinging about x and z, the way turned every 180 frames */
static void dm25_work_mov03( PLAYER_WORK *ew )
{
	float f, z ;

	dm25_work_mov( ew ) ;
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_ROT_X | OBJ_ROT_Z ;
		ew->timer1 = 0 ;
		ew->acc.x = 1.0f ;
		ew->acc.z = 1.0f ;
	case 1:
		if( ++ ew->timer1 == 180 ){
			ew->timer1 = 0 ;
			ew->acc.x *= -1.0f ;
			ew->acc.z *= -1.0f ;
		}
		f = nlSin( DEG_ANG( ew->timer1 ) ) ;
		z = f * ew->acc.z ;	/* the z swing kept in a local of its own */
		ew->rot.z = z ;
		ew->rot.x = f * ew->acc.x ;
		break ;
	}
}

/* its keys while the talk runs, then freed */
static void dm25_work_mov( PLAYER_WORK *ew )
{
	TALK5_OBJ *obj ;
	TALK5_KEY *key ;

	if( Sys->r_no_7 == 1 ) return ;
	if( Sys->r_no_7 == 0 || Sys->r_no_7 == 3 ){
		ew->in_screen = 0 ;
		dm25_work_die( ew ) ;
		return ;
	}
	obj = &talk5_obj[ew->id] ;
	if( -- ew->timer0 <= 0 ){
		ew->rate_x ++ ;
		key = &talk5_key_tbl[obj->key][ew->rate_x] ;
		ew->timer0 = key->time ;
		ew->in_screen = key->disp ;
		if( ew->timer0 < 0 ){
			ew->in_screen = 0 ;
			dm25_work_die( ew ) ;
			return ;
		}
	}
	dm25_work_calc( ew ) ;
}

static void dm25_work_die( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* at its key, or moved to its place and colour from the key before */
static void dm25_work_calc( PLAYER_WORK *ew )
{
	TALK5_OBJ *obj ;
	TALK5_KEY *key, *old ;
	Sint32 n, t ;
	VEC3 *tbl ;

	obj = &talk5_obj[ew->id] ;
	key = &talk5_key_tbl[obj->key][ew->rate_x] ;
	if( key->jump ){
		ew->pos = talk5_pos[key->pos] ;
		ew->col = talk5_col[key->col] ;
		return ;
	}
	key = &talk5_key_tbl[obj->key][ew->rate_x] ;
	old = &talk5_key_tbl[obj->key][ew->rate_x - 1] ;
	n = key->time ;
	t = key->time - ew->timer0 ;
	if( old->pos != key->pos ){
		tbl = talk5_pos ;
		ew->pos = dm25_calc_point3( &tbl[old->pos], &tbl[key->pos], n, t ) ;
	}
	if( old->col != key->col ){
		ew->col.a = dm25_calc_point( talk5_col[old->col].a, talk5_col[key->col].a, n, t ) ;
		ew->col.r = dm25_calc_point( talk5_col[old->col].r, talk5_col[key->col].r, n, t ) ;
		ew->col.g = dm25_calc_point( talk5_col[old->col].g, talk5_col[key->col].g, n, t ) ;
		ew->col.b = dm25_calc_point( talk5_col[old->col].b, talk5_col[key->col].b, n, t ) ;
	}
}

/* the place t frames of n from one place to another */
static VEC3 dm25_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
{
	VEC3 v ;

	v.x = dm25_calc_point( from->x, to->x, n, t ) ;
	v.y = dm25_calc_point( from->y, to->y, n, t ) ;
	v.z = dm25_calc_point( from->z, to->z, n, t ) ;
	return v ;
}

/* and a value */
static float dm25_calc_point( float from, float to, Sint32 n, Sint32 t )
{
	return ( to - from ) / n * t + from ;
}

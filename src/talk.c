/* The talk before a fight: the two sides' pictures, which slide and swell in by their keys, and
   each one's line by its character, while the camera moves by its own keys. Start skips it. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "font.h"
#include "o_sub1.h"

/* a key of the camera: its frames, its place, the point it looks at, its field of view; set at
   once or moved to from the key before; the screen fades as it starts */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the talk */
	Sint8	pos ;		/* 002 */
	Sint8	tgt ;		/* 003 */
	Sint8	fov ;		/* 004 */
	Sint8	jump ;		/* 005 */
	Sint8	fade ;		/* 006 */
} TALK_CAM_KEY ;

/* a key of a model: its frames, its place, size and turn, set at once or moved to from the key
   before, and whether it is shown */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the model */
	Sint8	pos ;		/* 002 */
	Sint8	scale ;		/* 003 */
	Sint8	rot ;		/* 004 */
	Sint8	unk_05 ;	/* 005 */
	Sint8	jump ;		/* 006 */
	Sint8	disp ;		/* 007 */
} TALK_KEY ;

/* a model of the talk: its model in the scene, its keys, and its list */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	unk_02 ;	/* 002 */
	Sint8	list ;		/* 003 */
} TALK_OBJ ;

/* a line of the talk: its frames, its line and the side that says it */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Sint8	no ;		/* 002 */
	Sint8	side ;		/* 003: -1 none */
} TALK_MSG ;

extern const Uint8 pl_sex_tbl[] ;	/* by character: 1 a woman; picks the line's size */
#ifdef TARGET_DC
extern void dm_mes_ini( void ) ;	/* no line to draw */
extern void dm_mes_put01( Sint32 no, Sint32 pos, Sint32 col ) ;	/* a character's line, drawn later */
extern void draw_dm_mes( void ) ;	/* draws it */
#else
extern void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;	/* a character's line */
#endif
extern void sdStreamFadeOutN( Uint16 timer ) ;

static void dm20_init( void ) ;
static void dm20_wait( void ) ;
static void dm20_move( void ) ;
static void dm20_fwait( void ) ;
static void dm20_exit( void ) ;
static void dm20_cam_init( void ) ;
static void dm20_cam_move( void ) ;
static void dm20_mes_init( void ) ;
static void dm20_mes_move( void ) ;
static void dm20_work_set( void ) ;
static void dm20_work_ini( PLAYER_WORK *ew ) ;
static void dm20_work_move( PLAYER_WORK *ew ) ;
static void dm20_work_mov00( PLAYER_WORK *ew ) ;
static void dm20_work_mov01( PLAYER_WORK *ew ) ;
static void dm20_work_mov( PLAYER_WORK *ew ) ;
static VEC3 dm20_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;
Sint32 CheckDemoCut( Sint32 mode ) ;

static VEC3 talk_cam_pos[] = {
	{ 0.0f, 180.0f, -1200.0f }, { 0.0f, 14.6f, 81.2f },
} ;

static VEC3 talk_cam_tgt[] = {
	{ 0.0f, 370.0f, -2000.0f }, { 0.0f, 18.6f, 0.0f },
} ;

static float talk_cam_fov[] = { 43.0f } ;

static VEC3 talk_pos[] = {
	{ 0.0f, 0.0f, 0.0f }, { -0.1f, 1.4f, -3.48f }, { 0.1f, 1.4f, -3.48f },
	{ 0.0f, 1.4f, -3.49f }, { 0.0f, -1.4f, -3.49f }, { -2.1f, 1.2924f, -2.95f },
	{ 2.1f, -1.25f, -2.95f }, { 0.0f, 1.8f, -3.0f }, { 0.0f, -0.8f, -3.0f },
	{ 0.0f, 0.0f, -3.5f }, { 0.0f, 0.0f, -3.5f }, { -4.5f, 1.4f, -3.48f },
	{ -4.5f, 1.4f, -3.48f }, { 6.0f, -1.4f, -3.49f },
} ;

static VEC3 talk_scale[] = {
	{ 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.01f, 1.0f, 1.0f },
	{ 0.3f, 1.0f, 1.0f }, { 0.7f, 1.0f, 1.0f }, { 1.05f, 1.05f, 1.05f },
	{ 1.1f, 1.1f, 1.1f }, { 1.0f, 0.01f, 1.0f }, { 1.0f, 0.3f, 1.0f },
	{ 1.0f, 0.7f, 1.0f }, { 0.0f, 1.0f, 1.0f }, { 0.25f, 1.0f, 1.0f },
	{ 0.65f, 1.0f, 1.0f }, { 1.0f, 0.0f, 1.0f }, { 1.0f, 0.25f, 1.0f },
	{ 1.0f, 0.65f, 1.0f }, { 2.7f, 2.7f, 1.0f },
} ;

static VEC3 talk_rot[] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;

static TALK_CAM_KEY talk_cam_key[] = {
	{ 180, 0, 0, 0, 1, 0 },
	{ 400, 1, 1, 0, 0, 0 },
	{ 40, 1, 1, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0 },
} ;

static TALK_KEY talk_key1[] = {
	{ 1, 1, 2, 0, 0, 1, 1 },
	{ 9, 1, 3, 0, 0, 0, 1 },
	{ 10, 1, 4, 0, 0, 0, 1 },
	{ 10, 1, 1, 0, 0, 0, 1 },
	{ 10, 1, 5, 0, 0, 0, 1 },
	{ 10, 1, 6, 0, 0, 0, 1 },
	{ 10, 1, 5, 0, 0, 0, 1 },
	{ 10, 1, 1, 0, 0, 0, 1 },
	{ 60, 1, 1, 0, 0, 1, 1 },
	{ 30, 1, 1, 0, 0, 1, 1 },
	{ 20, 11, 1, 0, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key2[] = {
	{ 1, 2, 2, 0, 0, 1, 1 },
	{ 9, 2, 3, 0, 0, 0, 1 },
	{ 10, 2, 4, 0, 0, 0, 1 },
	{ 10, 2, 1, 0, 0, 0, 1 },
	{ 10, 2, 5, 0, 0, 0, 1 },
	{ 10, 2, 6, 0, 0, 0, 1 },
	{ 10, 2, 5, 0, 0, 0, 1 },
	{ 10, 2, 1, 0, 0, 0, 1 },
	{ 60, 2, 1, 0, 0, 1, 1 },
	{ 30, 2, 1, 0, 0, 1, 1 },
	{ 20, 12, 1, 0, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key3[] = {
	{ 30, 3, 1, 0, 0, 1, 0 },
	{ 10, 3, 5, 0, 0, 0, 1 },
	{ 10, 3, 6, 0, 0, 0, 1 },
	{ 10, 3, 5, 0, 0, 0, 1 },
	{ 10, 3, 1, 0, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key4[] = {
	{ 70, 4, 7, 0, 0, 1, 0 },
	{ 20, 4, 8, 0, 0, 0, 1 },
	{ 20, 4, 9, 0, 0, 0, 1 },
	{ 20, 4, 1, 0, 0, 0, 1 },
	{ 30, 4, 1, 0, 0, 1, 1 },
	{ 20, 13, 1, 0, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key5[] = {
	{ 180, 5, 10, 0, 0, 1, 0 },
	{ 10, 5, 10, 0, 0, 1, 0 },
	{ 5, 5, 11, 0, 0, 0, 1 },
	{ 10, 5, 12, 0, 0, 0, 1 },
	{ 15, 5, 1, 0, 0, 0, 1 },
	{ 120, 5, 1, 0, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key6[] = {
	{ 180, 7, 13, 0, 0, 1, 0 },
	{ 10, 7, 13, 0, 0, 1, 0 },
	{ 15, 7, 13, 0, 0, 1, 0 },
	{ 5, 7, 14, 0, 0, 0, 1 },
	{ 10, 7, 15, 0, 0, 0, 1 },
	{ 15, 7, 1, 0, 0, 0, 1 },
	{ 105, 7, 1, 0, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key7[] = {
	{ 360, 6, 10, 0, 0, 1, 0 },
	{ 5, 6, 10, 0, 0, 1, 1 },
	{ 10, 6, 11, 0, 0, 0, 1 },
	{ 15, 6, 1, 0, 0, 0, 1 },
	{ 120, 6, 1, 0, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key8[] = {
	{ 360, 8, 13, 0, 0, 1, 0 },
	{ 15, 8, 13, 0, 0, 1, 0 },
	{ 5, 8, 14, 0, 0, 0, 1 },
	{ 10, 8, 15, 0, 0, 0, 1 },
	{ 15, 8, 1, 0, 0, 0, 1 },
	{ 105, 8, 1, 0, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key0[] = {
	{ 520, 9, 1, 1, 0, 1, 1 },
	{ 80, 10, 16, 1, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY *talk_key_tbl[] = {
	talk_key0, talk_key1, talk_key2, talk_key3, talk_key4, talk_key5, talk_key6, talk_key7, talk_key8,
} ;

static TALK_OBJ talk_obj[] = {
	{ 0, 0, 5, 1 },
	{ 1, 1, 5, 1 },
	{ 2, 2, 5, 1 },
	{ 3, 3, 1, 1 },
	{ 4, 4, 5, 1 },
	{ 5, 5, 5, 2 },
	{ 6, 6, 5, 2 },
	{ 7, 7, 5, 2 },
	{ 8, 8, 5, 2 },
	{ -1, 0, 0, 0 },
} ;

static TALK_MSG talk_msg0[] = {
	{ 235, 0, -1 },
	{ 105, 2, 0 },
	{ 20, 0, -1 },
	{ 35, 0, -1 },
	{ 105, 5, 1 },
	{ -1, 0, -1 },
} ;
static TALK_MSG talk_msg1[] = {
	{ 235, 0, -1 },
	{ 105, 2, 1 },
	{ 20, 0, -1 },
	{ 35, 0, -1 },
	{ 105, 5, 0 },
	{ -1, 0, -1 },
} ;
static TALK_MSG *talk_msg_tbl[] = { talk_msg0, talk_msg1, } ;

/****************************************************************/
/*			The talk: 1 once it has ended						*/
/****************************************************************/
Sint32 Dm20_set( void )
{
	static void ( *dm20_main_jmp[] )( void ) = {
		dm20_init, dm20_wait, dm20_move, dm20_fwait, dm20_exit,
	} ;

	if( !Sys->here_busy_flag || !Sys->r_no_7 ){
		dm20_main_jmp[Sys->r_no_7]() ;
#ifdef TARGET_DC
		if( Sys->r_no_7 == -1 ){	/* on the Dreamcast, the end comes back as -1 */
			Sys->r_no_7 = 0 ;
			return 1 ;
		}
#else
		if( Sys->r_no_7 == 0 ) return 1 ;
#endif
		if( CheckDemoCut( 0 ) ){
			screen_fade_set( -1, 40, SCREEN_WIPE_OUT_A ) ;
			Sys->r_no_7 = 3 ;
		}
		if( !Sys->demo_cut_flag ){
			Work_move( 5 ) ;
			Work_move( 7 ) ;
			Work_move( 6 ) ;
		}
	}
	GameTransSet( scene_disp_d ) ;
	return 0 ;
}

/* its files, once the last load is done, then the rest of its set-up */
static void dm20_init( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_7 ++ ;
	Sys->demo_cut_flag = 0 ;
	Sys->cnt_4 = Sys->cnt_5 = Sys->cnt_6 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	stage_type = 7 ;
	camera_init( 1 ) ;
	bg_set( 0 ) ;
	fog_set_stage() ;
	light_set_stage() ;
	dm20_cam_init() ;
	scene_file_set( SCENE_TALK ) ;
	scene_file_set( SCENE_STAGE ) ;
	country_file2_load() ;
	dm20_wait() ;
}

/* its models and lines, the fade in and its song */
static void dm20_wait( void )
{
	Sys->r_no_7 ++ ;
	screen_init() ;
	stage_set_init() ;
	dm20_mes_init() ;
	dm20_work_set() ;
	screen_fade_set( -1, 40, SCREEN_WIPE_IN_A ) ;
	sdStreamStopN() ;
#ifdef TARGET_DC
	bgm_load( BGM_FNAL ) ;
#else
	bgm_req( BGM_FNAL ) ;
#endif
}

/* the camera's keys, to the last */
static void dm20_move( void )
{
	if( -- Sys->cnt_4 <= 0 ){
		Sys->cnt_5 ++ ;
		Sys->cnt_4 = talk_cam_key[Sys->cnt_5].time ;
		if( talk_cam_key[Sys->cnt_5].fade == 1 ) screen_fade_set( -1, 40, SCREEN_WIPE_OUT_A ) ;
		if( Sys->cnt_4 == -1 ){
			Sys->r_no_7 ++ ;
			return ;
		}
	}
	dm20_cam_move() ;
	dm20_mes_move() ;
}

/* the fade out */
static void dm20_fwait( void )
{
	if( !screen_fade_ck() ) Sys->r_no_7 ++ ;
}

static void dm20_exit( void )
{
#ifdef TARGET_DC
	Sys->r_no_7 = -1 ;
#else
	Sys->r_no_7 = 0 ;
#endif
	Sys->cnt_3 = Sys->cnt_2 = Sys->cnt_4 = Sys->cnt_5 = Sys->cnt_6 = 0 ;
	Sys->demo_cut_flag = 0 ;
	sdStreamStopN() ;
}

/****************************************************************/
/*			The camera											*/
/****************************************************************/
static void dm20_cam_init( void )
{
	int pos, tgt, fov, time ;

	Sys->cnt_5 = 0 ;
	pos = talk_cam_key[Sys->cnt_5].pos ;
	tgt = talk_cam_key[Sys->cnt_5].tgt ;
	time = talk_cam_key[Sys->cnt_5].time ;
	fov = talk_cam_key[Sys->cnt_5].fov ;
	cam_w[0].pos = talk_cam_pos[pos] ;
	cam_w[0].tar = talk_cam_tgt[tgt] ;
	cam_w[0].ang = talk_cam_fov[fov] ;
	cam_w[0].shift_y = 0.0f ;
	Sys->cnt_4 = time ;
}

static void dm20_cam_move( void )
{
	TALK_CAM_KEY *key, *old ;
	Sint32 n, t ;
	int j, i ;
	VEC3 *tbl ;

	key = &talk_cam_key[Sys->cnt_5] ;
	if( key->jump ){
		cam_w[0].pos = talk_cam_pos[key->pos] ;
		cam_w[0].tar = talk_cam_tgt[key->tgt] ;
		return ;
	}
	old = &talk_cam_key[Sys->cnt_5 - 1] ;
	key = &talk_cam_key[Sys->cnt_5] ;
	n = key->time ;
	t = key->time - Sys->cnt_4 ;
	if( old->pos != key->pos ){
		i = old->pos ;
		j = key->pos ;
		tbl = talk_cam_pos ;
		cam_w[0].pos = dm20_calc_point3( &tbl[i], &tbl[j], n, t ) ;
	}
	if( old->tgt != key->tgt ){
		i = old->tgt ;
		j = key->tgt ;
		tbl = talk_cam_tgt ;
		cam_w[0].tar = dm20_calc_point3( &tbl[i], &tbl[j], n, t ) ;
	}
}

/****************************************************************/
/*			The lines: the sides' turns swapped by entry_flag	*/
/****************************************************************/
static void dm20_mes_init( void )
{
	int no ;

	if( Sys->entry_flag == 1 ) no = 0 ;
	else no = 1 ;
	Sys->cnt_3 = 0 ;
	Sys->cnt_2 = talk_msg_tbl[no][Sys->cnt_3].time ;
	nfInit( 0 ) ;
#ifdef TARGET_DC
	dm_mes_ini() ;
#endif
}

static void dm20_mes_move( void )
{
	Sint16 size[2] = { 6, 8 } ;
	Sint8 no ;
	Sint8 chr, line, side ;
	Sint16 name ;

	if( Sys->cnt_2 < 0 ) return ;
	if( Sys->entry_flag == 1 ) no = 0 ;
	else no = 1 ;
	if( -- Sys->cnt_2 == 0 ){
		Sys->cnt_3 ++ ;
		Sys->cnt_2 = talk_msg_tbl[no][Sys->cnt_3].time ;
	}
	if( talk_msg_tbl[no][Sys->cnt_3].side < 0 ) return ;
	side = talk_msg_tbl[no][Sys->cnt_3].side ;
	line = talk_msg_tbl[no][Sys->cnt_3].no ;
	chr = player_work[side].team_pl_type[0] ;
	name = chr + 192 ;
#ifdef TARGET_DC
	dm_mes_put01( name, line, size[pl_sex_tbl[chr]] ) ;
	GameTransSet( draw_dm_mes ) ;
#else
	dm_mes_put00( name, line, size[pl_sex_tbl[chr]] ) ;
#endif
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
static void dm20_work_set( void )
{
	Sint8 list[4] = { 3, 5, 6, 6 } ;
	PLAYER_WORK *ew ;
	TALK_OBJ *obj ;
	int i ;

	for( i = 0 ; ; i ++ ){
		obj = &talk_obj[i] ;
		if( obj->obj < 0 ) return ;
		if( ( ew = Pull_work( NULL, list[obj->list], 0 ) ) == NULL ) return ;
		ew->jmp_addr = dm20_work_move ;
		/* id: its row of talk_obj */
		ew->id = i ;
		ew->in_screen = 0 ;
		dm20_work_ini( ew ) ;
	}
}

/* a model at its first key */
static void dm20_work_ini( PLAYER_WORK *ew )
{
	TALK_OBJ *obj ;
	TALK_KEY *key ;

	ew->rate_x = 0 ;
	obj = &talk_obj[ew->id] ;
	key = &talk_key_tbl[obj->key][ew->rate_x] ;
	ew->pos = talk_pos[key->pos] ;
	ew->scale = talk_scale[key->scale] ;
	ew->rot = talk_rot[key->rot] ;
	ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->timer0 = key->time ;
	ew->in_screen = key->disp ;
}

static void dm20_work_move( PLAYER_WORK *ew )
{
	static void ( *talk_obj_jmp[] )( PLAYER_WORK *ew ) = { dm20_work_mov00, dm20_work_mov01, } ;

	talk_obj_jmp[ew->routine_0]( ew ) ;
}

/* its keys, while the talk runs */
static void dm20_work_mov00( PLAYER_WORK *ew )
{
	TALK_OBJ *obj ;
	TALK_KEY *key ;

	if( Sys->r_no_7 != 2 ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	obj = &talk_obj[ew->id] ;
	if( -- ew->timer0 <= 0 ){
		ew->rate_x ++ ;
		key = &talk_key_tbl[obj->key][ew->rate_x] ;
		ew->timer0 = key->time ;
		if( ew->timer0 < 0 ){
			ew->in_screen = 0 ;
			ew->routine_0 ++ ;
			return ;
		}
	}
	dm20_work_mov( ew ) ;
	key = &talk_key_tbl[obj->key][ew->rate_x] ;
	ew->in_screen = key->disp ;
}

static void dm20_work_mov01( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* its place, size and turn: at the key, or moved to it from the key before */
static void dm20_work_mov( PLAYER_WORK *ew )
{
	TALK_OBJ *obj ;
	TALK_KEY *key, *old ;
	Sint32 n, t ;
	VEC3 *tbl ;

	obj = &talk_obj[ew->id] ;
	key = &talk_key_tbl[obj->key][ew->rate_x] ;
	if( key->jump ){
		ew->pos = talk_pos[key->pos] ;
		ew->scale = talk_scale[key->scale] ;
		ew->rot = talk_rot[key->rot] ;
		return ;
	}
	key = &talk_key_tbl[obj->key][ew->rate_x] ;
	old = &talk_key_tbl[obj->key][ew->rate_x - 1] ;
	n = key->time ;
	t = key->time - ew->timer0 ;
	if( old->pos != key->pos ){
		tbl = talk_pos ;
		ew->pos = dm20_calc_point3( &tbl[old->pos], &tbl[key->pos], n, t ) ;
	}
	if( old->scale != key->scale ){
		tbl = talk_scale ;
		ew->scale = dm20_calc_point3( &tbl[old->scale], &tbl[key->scale], n, t ) ;
	}
	if( old->rot != key->rot ){
		tbl = talk_rot ;
		ew->rot = dm20_calc_point3( &tbl[old->rot], &tbl[key->rot], n, t ) ;
	}
}

/* the place t frames of n from one place to another */
static VEC3 dm20_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
{
	VEC3 v ;
	float fn, ft ;

	fn = n ;
	ft = t ;
	v.x = ( to->x - from->x ) / fn * ft + from->x ;
	v.y = ( to->y - from->y ) / fn * ft + from->y ;
	v.z = ( to->z - from->z ) / fn * ft + from->z ;
	return v ;
}

/****************************************************************/
/*			Start pressed: the scene skipped, with its fade		*/
/*			(mode set) and its music faded (mode's 2)			*/
/****************************************************************/
Sint32 CheckDemoCut( Sint32 mode )
{
	if( Sys->demo_cut_flag ) return 0 ;
	if( screen_fade_ck() ) return 0 ;
	if( Start_demo_cut() ){
		Sys->demo_cut_flag = 1 ;
		if( mode ){
			if( Sys->next_ending ) screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			else if( Sys->boss_talk_no < 2 ) screen_fade_set( 0xffff0000, 20, SCREEN_FADE_OUT ) ;
			else screen_fade_set( 0xff101010, 20, SCREEN_FADE_OUT ) ;
			if( mode & 2 ){
				sdStreamFadeOutN( 40 ) ;
				Sys->bgm_noreq_flag = 0 ;
			}
			sound_all_off() ;
		}
		return 1 ;
	}
	return 0 ;
}

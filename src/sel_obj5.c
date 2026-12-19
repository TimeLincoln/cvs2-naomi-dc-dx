/* The select's second set of models: the members' frames and panels, each side's cursor, faces and
   groove, the random mark and the cursor lights, each a work of list 5 set from a table and run by its kind. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "player.h"
#include "select.h"

extern Sint32 cursor_point[2][2] ;	/* select.c: each side's cursor's place, x then y */

static Uint8 sel_random_flag[2] ;

static void sel_item10( PLAYER_WORK *w ) ;
static void sel_item10_00( PLAYER_WORK *w ) ;
static void sel_item10_01( PLAYER_WORK *w ) ;
static void sel_item10_02( PLAYER_WORK *w ) ;
static void sel_item10_03( PLAYER_WORK *w ) ;
static void sel_item10_04( PLAYER_WORK *w ) ;
static void sel_item10_05( PLAYER_WORK *w ) ;
static void sel_item10_06( PLAYER_WORK *w ) ;
static void sel_item10_07( PLAYER_WORK *w ) ;
static void sel_item10_08( PLAYER_WORK *w ) ;
static void sel_item10_09( PLAYER_WORK *w ) ;
static void sel_item10_10( PLAYER_WORK *w ) ;
static void sel_item10_11( PLAYER_WORK *w ) ;
static void sel_item10_12( PLAYER_WORK *w ) ;

/* each side's cursor light's colours, in turn */
static const VEC3 sel_obj5_col[2][4] = {
	{
		{ 1.0f, 0.2175f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 1.0f, 1.0f, 1.0f },
		{ 1.0f, 0.2175f, 0.0f },
	},
	{
		{ 0.0f, 0.4f, 1.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 1.0f, 1.0f, 1.0f },
		{ 0.0f, 0.4f, 1.0f },
	},
} ;
/* the works: model, kind, its number in the kind, its place's row, side, and three values of its own */
static const Uint8 sel_obj5_tbl[] = {
	36, 0, 0, 0, 0, 0, 0, 0,
	37, 0, 1, 1, 0, 0, 0, 0,
	38, 0, 2, 2, 0, 0, 0, 0,
	39, 0, 3, 3, 0, 0, 0, 0,
	40, 0, 4, 4, 0, 0, 0, 0,
	35, 1, 0, 5, 0, 0, 0, 0,
	35, 1, 1, 6, 1, 0, 0, 0,
	32, 1, 2, 29, 0, 0, 0, 0,
	32, 1, 3, 30, 1, 0, 0, 0,
	33, 2, 4, 7, 0, 0, 0, 0,
	34, 2, 5, 8, 1, 0, 0, 0,
	27, 3, 0, 9, 0, 0, 0, 0,
	27, 3, 1, 10, 0, 0, 0, 0,
	27, 3, 2, 11, 0, 0, 0, 0,
	28, 3, 0, 12, 1, 0, 0, 0,
	28, 3, 1, 13, 1, 0, 0, 0,
	28, 3, 2, 14, 1, 0, 0, 0,
	4, 4, 0, 15, 0, 0, 0, 0,
	48, 4, 1, 16, 1, 0, 0, 0,
	8, 5, 0, 0, 0, 0, 0, 0,
	9, 5, 0, 0, 1, 0, 0, 0,
	61, 5, 1, 0, 0, 0, 0, 0,
	61, 5, 1, 0, 1, 0, 0, 0,
	11, 6, 0, 17, 0, 0, 0, 0,
	12, 6, 0, 18, 1, 0, 0, 0,
	10, 7, 0, 17, 0, 0, 0, 0,
	49, 7, 0, 18, 1, 0, 0, 0,
	6, 8, 0, 0, 0, 0, 0, 0,
	6, 8, 1, 0, 0, 0, 0, 0,
	6, 8, 2, 0, 0, 0, 0, 0,
	7, 8, 0, 0, 1, 0, 0, 0,
	7, 8, 1, 0, 1, 0, 0, 0,
	7, 8, 2, 0, 1, 0, 0, 0,
	26, 9, 1, 25, 0, 0, 0, 0,
	26, 9, 2, 26, 0, 0, 0, 0,
	26, 9, 1, 27, 1, 0, 0, 0,
	26, 9, 2, 28, 1, 0, 0, 0,
	15, 10, 0, 19, 0, 0, 0, 0,
	15, 10, 0, 20, 1, 0, 0, 0,
	14, 11, 0, 21, 0, 0, 0, 0,
	63, 11, 1, 22, 0, 0, 0, 0,
	64, 11, 0, 23, 1, 0, 0, 0,
	65, 11, 1, 24, 1, 0, 0, 0,
	85, 0, 1, 1, 0, 0, 0, 1,
	86, 0, 3, 3, 0, 0, 0, 1,
	83, 12, 0, 0, 0, 0, 0, 0,
	84, 12, 0, 0, 1, 0, 0, 0,
} ;
/* each side's grooves' marks */
static const Uint8 sel_obj5_groove0[8] = { 26, 54, 55, 56, 57, 58, 59, 60 } ;
static const Uint8 sel_obj5_groove1[8] = { 67, 68, 69, 70, 71, 72, 73, 74 } ;
/* each side's members' marks, the last for none */
static const Uint8 sel_obj5_mark[4 * 4] = {
	31, 50, 51, 29,
	47, 52, 53, 30,
	83, 84, 85, 29,
	86, 87, 88, 30,
} ;
/* each work's place as it comes in, and where it stops */
static const VEC3 sel_obj5_pos0[31] = {
	{ -2.371f, 1.963f, -5.0f },
	{ -1.142f, 0.734f, -5.0f },
	{ 0.041f, -0.449f, -5.0f },
	{ 1.224f, -1.632f, -5.0f },
	{ 2.453f, -2.861f, -5.0f },
	{ -4.36f, 0.0f, -10.05f },
	{ 4.36f, 0.72f, -10.05f },
	{ -4.36f, 0.0f, -10.03f },
	{ 4.36f, 0.0f, -10.03f },
	{ -4.0f, 0.0f, -9.99f },
	{ -4.363f, -3.226f, -9.99f },
	{ -4.363f, -6.452f, -9.99f },
	{ 4.0f, 0.0f, -9.99f },
	{ 4.363f, -3.226f, -9.99f },
	{ 4.363f, -6.452f, -9.99f },
	{ -15.0f, 0.0f, -16.0f },
	{ 15.0f, 0.0f, -16.0f },
	{ -8.5f, 0.0f, 0.0f },
	{ 8.75f, 0.0f, 0.0f },
	{ -5.75f, 5.63f, -9.98f },
	{ 5.75f, -2.15f, -9.98f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -0.95f, 0.0f },
	{ 11.2f, -7.8f, 0.0f },
	{ 11.2f, -8.75f, 0.0f },
	{ 0.0f, 0.0f, -9.98f },
	{ 0.0f, -3.226f, -9.98f },
	{ 16.274f, 3.35f, -9.98f },
	{ 16.274f, 0.124f, -9.98f },
	{ -4.36f, 0.0f, -10.0f },
	{ 4.36f, 0.72f, -10.0f },
} ;
static const VEC3 sel_obj5_pos1[31] = {
	{ -2.371f, 1.963f, -13.25f },
	{ -1.142f, 0.734f, -13.25f },
	{ 0.041f, -0.449f, -13.25f },
	{ 1.224f, -1.632f, -13.25f },
	{ 2.453f, -2.861f, -13.25f },
	{ 0.0f, 0.0f, -10.05f },
	{ 0.0f, 0.72f, -10.05f },
	{ 0.0f, 0.0f, -10.03f },
	{ 0.0f, 0.0f, -10.03f },
	{ 0.0f, 0.0f, -9.99f },
	{ 0.0f, -3.226f, -9.99f },
	{ 0.0f, -6.452f, -9.99f },
	{ 0.0f, 0.0f, -9.99f },
	{ 0.0f, -3.226f, -9.99f },
	{ 0.0f, -6.452f, -9.99f },
	{ 0.0f, 0.0f, -16.0f },
	{ 0.0f, 0.0f, -16.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ -5.75f, 5.63f, -9.98f },
	{ 5.75f, -2.15f, -9.98f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -0.95f, 0.0f },
	{ 11.2f, -7.8f, 0.0f },
	{ 11.2f, -8.75f, 0.0f },
	{ 0.0f, 0.0f, -9.98f },
	{ 0.0f, -3.226f, -9.98f },
	{ 16.274f, 3.35f, -9.98f },
	{ 16.274f, 0.124f, -9.98f },
	{ 0.0f, 0.0f, -10.0f },
	{ 0.0f, 0.72f, -10.0f },
} ;
/* and its turns */
static const VEC3 sel_obj5_rot0[7] = {
	{ 0.0f, 125.0f, 45.0f },
	{ 0.0f, -125.0f, 45.0f },
	{ 0.0f, 130.0f, 45.0f },
	{ 0.0f, -120.0f, 45.0f },
	{ 0.0f, 120.0f, 45.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 180.0f, 180.0f, 0.0f },
} ;
static const VEC3 sel_obj5_rot1[7] = {
	{ 0.0f, 0.0f, 45.0f },
	{ 0.0f, 0.0f, 45.0f },
	{ 0.0f, 0.0f, 45.0f },
	{ 0.0f, 0.0f, 45.0f },
	{ 0.0f, 0.0f, 45.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 180.0f, 180.0f, 0.0f },
} ;
/* each character's place on the panel */
static const VEC3 sel_obj5_cell[52] = {
	{ -7.648f, -3.406f, -13.194f },
	{ -6.465f, -4.589f, -13.194f },
	{ -2.916f, -1.04f, -13.194f },
	{ -5.282f, -1.04f, -13.194f },
	{ 4.182f, -1.04f, -13.194f },
	{ 2.999f, -2.223f, -13.194f },
	{ -1.733f, -4.589f, -13.194f },
	{ 1.816f, -3.406f, -13.194f },
	{ -0.55f, -3.406f, -13.194f },
	{ -6.465f, -2.223f, -13.194f },
	{ -1.733f, -6.955f, -13.194f },
	{ 1.816f, -1.04f, -13.194f },
	{ 0.633f, -2.223f, -13.194f },
	{ -0.55f, -5.772f, -13.194f },
	{ -0.55f, -1.04f, -13.194f },
	{ -7.647f, -5.772f, -13.194f },
	{ 7.73f, 2.509f, -13.194f },
	{ 6.547f, 1.326f, -13.194f },
	{ 6.547f, 3.692f, -13.194f },
	{ 5.364f, 0.143f, -13.194f },
	{ 2.999f, 0.143f, -13.194f },
	{ -2.916f, 1.326f, -13.194f },
	{ 1.816f, 6.057f, -13.194f },
	{ -0.55f, 3.692f, -13.194f },
	{ -4.099f, 0.143f, -13.194f },
	{ 0.633f, 4.874f, -13.194f },
	{ -0.55f, 1.326f, -13.194f },
	{ -1.733f, 2.509f, -13.194f },
	{ -1.733f, 0.143f, -13.194f },
	{ 0.633f, 2.509f, -13.194f },
	{ 0.633f, 0.143f, -13.194f },
	{ 7.73f, 4.874f, -13.194f },
	{ 0.633f, -4.589f, -13.194f },
	{ -2.916f, -5.772f, -13.194f },
	{ 2.999f, 4.875f, -13.194f },
	{ -4.099f, -2.223f, -13.194f },
	{ -1.733f, -2.223f, -13.194f },
	{ -2.916f, -3.406f, -13.194f },
	{ 2.999f, 2.509f, -13.194f },
	{ 1.816f, 3.692f, -13.194f },
	{ 4.182f, 3.692f, -13.194f },
	{ 5.364f, 2.509f, -13.194f },
	{ 1.816f, 1.326f, -13.194f },
	{ 4.182f, 1.326f, -13.194f },
	{ -5.282f, -3.406f, -13.194f },
	{ -6.465f, -6.955f, -13.194f },
	{ 6.547f, 6.057f, -13.194f },
	{ -4.099f, -4.589f, -13.194f },
	{ -5.275f, -5.75f, -13.194f },
	{ -4.085f, -6.95f, -13.194f },
	{ 5.335f, 4.85f, -13.194f },
	{ 4.17f, 6.05f, -13.194f },
} ;
/* the random mark's members, by the members chosen */
static const Uint8 sel_obj5_random[2 * 2] = {
	66, 64,
	66, 65,
} ;
/* the characters on the panel's cells, 0xff none */
static const Uint8 sel_obj5_grid[8][16] = {
	255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255, 25, 22, 34, 51, 50, 46, 31, 255,
	255, 255, 255, 255, 255, 255, 27, 23, 29, 39, 38, 40, 41, 18, 16, 255,
	255, 255, 255, 255, 24, 21, 28, 26, 30, 42, 20, 43, 19, 17, 255, 255,
	255, 255, 9, 3, 35, 2, 36, 14, 12, 11, 5, 4, 255, 255, 255, 255,
	255, 0, 1, 44, 47, 37, 6, 8, 32, 7, 255, 255, 255, 255, 255, 255,
	255, 15, 45, 48, 49, 33, 10, 13, 255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
} ;
/* each character's face in the texture */
static const SEL_UV sel_obj5_uv[100] = {
	{ 0.0f, 0.0f },
	{ 0.0f, 0.0625f },
	{ 0.0f, 0.125f },
	{ 0.0f, 0.1875f },
	{ 0.0f, 0.25f },
	{ 0.0f, 0.3125f },
	{ 0.0f, 0.375f },
	{ 0.0f, 0.4375f },
	{ 0.0f, 0.5f },
	{ 0.0f, 0.5625f },
	{ 0.0f, 0.625f },
	{ 0.0f, 0.6875f },
	{ 0.0f, 0.75f },
	{ 0.0f, 0.8125f },
	{ 0.0f, 0.875f },
	{ 0.0f, 0.0f },
	{ 0.0f, 0.9375f },
	{ 0.33203125f, 0.0f },
	{ 0.33203125f, 0.0625f },
	{ 0.33203125f, 0.125f },
	{ 0.33203125f, 0.1875f },
	{ 0.33203125f, 0.25f },
	{ 0.33203125f, 0.3125f },
	{ 0.33203125f, 0.375f },
	{ 0.33203125f, 0.4375f },
	{ 0.33203125f, 0.5f },
	{ 0.33203125f, 0.5625f },
	{ 0.33203125f, 0.625f },
	{ 0.33203125f, 0.6875f },
	{ 0.33203125f, 0.75f },
	{ 0.33203125f, 0.8125f },
	{ 0.33203125f, 0.0f },
	{ 0.33203125f, 0.875f },
	{ 0.33203125f, 0.9375f },
	{ 0.6640625f, 0.0f },
	{ 0.6640625f, 0.0625f },
	{ 0.6640625f, 0.125f },
	{ 0.6640625f, 0.1875f },
	{ 0.6640625f, 0.25f },
	{ 0.6640625f, 0.3125f },
	{ 0.6640625f, 0.375f },
	{ 0.6640625f, 0.4375f },
	{ 0.6640625f, 0.5f },
	{ 0.6640625f, 0.5625f },
	{ 0.6640625f, 0.625f },
	{ 0.6640625f, 0.6875f },
	{ 0.6640625f, 0.75f },
	{ 0.6640625f, 0.8125f },
	{ 0.6640625f, 0.875f },
	{ 0.6640625f, 0.9375f },
	{ 0.0f, 0.0f },
	{ 0.0f, 0.0625f },
	{ 0.0f, 0.125f },
	{ 0.0f, 0.1875f },
	{ 0.0f, 0.25f },
	{ 0.0f, 0.3125f },
	{ 0.0f, 0.375f },
	{ 0.0f, 0.4375f },
	{ 0.0f, 0.625f },
	{ 0.0f, 0.5625f },
	{ 0.33203125f, 0.875f },
	{ 0.0f, 0.6875f },
	{ 0.0f, 0.75f },
	{ 0.6640625f, 0.875f },
	{ 0.0f, 0.875f },
	{ 0.0f, 0.0f },
	{ 0.0f, 0.9375f },
	{ 0.33203125f, 0.0f },
	{ 0.33203125f, 0.0625f },
	{ 0.33203125f, 0.125f },
	{ 0.33203125f, 0.1875f },
	{ 0.33203125f, 0.25f },
	{ 0.33203125f, 0.3125f },
	{ 0.33203125f, 0.375f },
	{ 0.33203125f, 0.4375f },
	{ 0.33203125f, 0.5f },
	{ 0.33203125f, 0.5625f },
	{ 0.33203125f, 0.625f },
	{ 0.33203125f, 0.6875f },
	{ 0.33203125f, 0.75f },
	{ 0.33203125f, 0.8125f },
	{ 0.33203125f, 0.0f },
	{ 0.0f, 0.5f },
	{ 0.33203125f, 0.9375f },
	{ 0.6640625f, 0.0f },
	{ 0.6640625f, 0.0625f },
	{ 0.6640625f, 0.125f },
	{ 0.6640625f, 0.1875f },
	{ 0.6640625f, 0.25f },
	{ 0.6640625f, 0.3125f },
	{ 0.6640625f, 0.375f },
	{ 0.6640625f, 0.4375f },
	{ 0.6640625f, 0.5f },
	{ 0.6640625f, 0.5625f },
	{ 0.6640625f, 0.625f },
	{ 0.6640625f, 0.6875f },
	{ 0.6640625f, 0.75f },
	{ 0.6640625f, 0.8125f },
	{ 0.6640625f, 0.875f },
	{ 0.6640625f, 0.9375f },
} ;
/* each side's faces for its members */
static const Uint8 sel_obj5_face[2 * 3] = {
	4, 75, 76,
	48, 77, 78,
} ;

/****************************************************************/
/*			The select's second set of models					*/
/****************************************************************/
void sel_item10_set( void )
{
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = sel_obj5_tbl ;
	for( i = 0 ; i < 47 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = sel_item10 ;
		/* a model's bytes: dir its model, type its routine, type0 its keys, id its place */
		w->dir = *p ++ ;
		w->obj_no = w->dir ;
		w->obj = scene_head->obj[w->dir] ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->id = *p ++ ;
		w->pl_type = *p ++ ;
		w->rate_x = *p ++ ;
		w->rate_y = *p ++ ;
		w->rate_gx = *p ++ ;
	}
}

/*==============================================================*/
/*			A model of the second set, run by its kind			*/
/*==============================================================*/
static void sel_item10( PLAYER_WORK *w )
{
	static void ( *sel_item10_jmp[] )( PLAYER_WORK *w ) = {
		sel_item10_00, sel_item10_01, sel_item10_02, sel_item10_03, sel_item10_04, sel_item10_05, sel_item10_06,
		sel_item10_07, sel_item10_08, sel_item10_09, sel_item10_10, sel_item10_11, sel_item10_12,
	} ;

	sel_item10_jmp[w->type]( w ) ;
}

/*==============================================================*/
/*			Kind 0: a frame that turns and swells into place	*/
/*==============================================================*/
static void sel_item10_00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 70 ) return ;
		if( w->rate_gx ){
			if( !Sys->fix_mode ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->pos.x = sel_obj5_pos0[w->id].x ;
		w->pos.y = sel_obj5_pos0[w->id].y ;
		w->pos.z = sel_obj5_pos0[w->id].z ;
		w->rot.x = sel_obj5_rot0[w->id].x ;
		w->rot.y = sel_obj5_rot0[w->id].y ;
		w->rot.z = sel_obj5_rot0[w->id].z ;
		w->scale.x = 0.0f ;
		w->scale.y = 0.0f ;
		w->scale.z = 0.0f ;
		w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 30.0f ;
		w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 30.0f ;
		w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 30.0f ;
		w->acc.x = ( sel_obj5_rot1[w->id].x - w->rot.x ) / 30.0f ;
		w->acc.y = ( sel_obj5_rot1[w->id].y - w->rot.y ) / 30.0f ;
		w->acc.z = ( sel_obj5_rot1[w->id].z - w->rot.z ) / 30.0f ;
		w->draw_type |= OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
		w->timer0 = 30 ;
		switch( w->type0 ){
		case 1:
			if( SEL_BIT( Sys->use_player, PL_EVIL_RYU ) && w->rate_gx == 0 ){
				w->obj_no = 42 ;
				w->obj = scene_head->obj[42] ;
			}
			break ;
		case 2:
			if( SEL_BIT( Sys->use_player, PL_SHIN_GOUKI ) && SEL_BIT( Sys->use_player, PL_GOD_RUGAL ) ){
				w->obj_no = 46 ;
				w->obj = scene_head->obj[46] ;
			} else if( SEL_BIT( Sys->use_player, PL_SHIN_GOUKI ) ){
				w->obj_no = 44 ;
				w->obj = scene_head->obj[44] ;
			} else if( SEL_BIT( Sys->use_player, PL_GOD_RUGAL ) ){
				w->obj_no = 45 ;
				w->obj = scene_head->obj[45] ;
			}
			break ;
		case 3:
			if( SEL_BIT( Sys->use_player, PL_OROCHI_IORI ) && w->rate_gx == 0 ){
				w->obj_no = 43 ;
				w->obj = scene_head->obj[43] ;
			}
			break ;
		}
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->pos.x = sel_obj5_pos1[w->id].x ;
				w->pos.y = sel_obj5_pos1[w->id].y ;
				w->pos.z = sel_obj5_pos1[w->id].z ;
				w->rot.x = sel_obj5_rot1[w->id].x ;
				w->rot.y = sel_obj5_rot1[w->id].y ;
				w->rot.z = sel_obj5_rot1[w->id].z ;
				w->scale.x = 1.0f ;
				w->scale.y = 1.0f ;
				w->scale.z = 1.0f ;
				w->draw_type &= ~OBJ_SCALE ;
				w->routine_1 ++ ;
			} else {
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->pos.z += w->spd.z ;
				w->rot.x += w->acc.x ;
				w->rot.y += w->acc.y ;
				w->rot.z += w->acc.z ;
				w->scale.x += 1.0f / 30.0f ;
				w->scale.y += 1.0f / 30.0f ;
				w->scale.z += 1.0f / 30.0f ;
			}
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 1: a member's light, slid into place in		*/
/*			its side's colour									*/
/*==============================================================*/
static void sel_item10_01( PLAYER_WORK *w )
{
	int no ;

	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 75 ) return ;
		w->pos.x = sel_obj5_pos0[w->id].x ;
		w->pos.y = sel_obj5_pos0[w->id].y ;
		w->pos.z = sel_obj5_pos0[w->id].z ;
		no = w->id ;
		if( no >= 29 ) no -= 24 ;
		w->rot.x = sel_obj5_rot0[no].x ;
		w->rot.y = sel_obj5_rot0[no].y ;
		w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 25.0f ;
		w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 25.0f ;
		w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 25.0f ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		w->timer0 = 25 ;
		switch( w->type0 ){
		case 0:
			w->col.r = 1.0f ;
			w->col.g = 0.168f ;
			w->col.b = 0.0f ;
			break ;
		case 1:
			w->col.r = 0.078f ;
			w->col.g = 0.294f ;
			w->col.b = 1.0f ;
			w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
			break ;
		case 2:
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			break ;
		case 3:
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
			break ;
		}
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->pos.x = sel_obj5_pos1[w->id].x ;
				w->pos.y = sel_obj5_pos1[w->id].y ;
				w->pos.z = sel_obj5_pos1[w->id].z ;
				w->routine_1 ++ ;
			} else {
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->pos.z += w->spd.z ;
			}
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 2: a side's mark, slid into place while		*/
/*			that side plays										*/
/*==============================================================*/
static void sel_item10_02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 75 ) return ;
		w->pos.x = sel_obj5_pos0[w->id].x ;
		w->pos.y = sel_obj5_pos0[w->id].y ;
		w->pos.z = sel_obj5_pos0[w->id].z ;
		w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 25.0f ;
		w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 25.0f ;
		w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 25.0f ;
		w->draw_type |= OBJ_POS ;
		w->timer0 = 25 ;
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->pos.x = sel_obj5_pos1[w->id].x ;
				w->pos.y = sel_obj5_pos1[w->id].y ;
				w->pos.z = sel_obj5_pos1[w->id].z ;
				w->routine_1 ++ ;
			} else {
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->pos.z += w->spd.z ;
			}
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: a member's panel, which shows the			*/
/*			character chosen for it								*/
/*==============================================================*/
static void sel_item10_03( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 75 ) return ;
		if( ( SystemWork.entry_flag & ( 1 << w->pl_type ) ) && player_work[w->pl_type].team_cnt > w->type0 ){
			if( w->pl_type == 0 ){
				w->pos = sel_obj5_pos0[9] ;
				w->spd.x = ( sel_obj5_pos1[9].x - w->pos.x ) / 25.0f ;
				w->spd.y = ( sel_obj5_pos1[9].y - w->pos.y ) / 25.0f ;
				w->spd.z = ( sel_obj5_pos1[9].z - w->pos.z ) / 25.0f ;
			} else {
				w->pos = sel_obj5_pos0[12] ;
				w->spd.x = ( sel_obj5_pos1[12].x - w->pos.x ) / 25.0f ;
				w->spd.y = ( sel_obj5_pos1[12].y - w->pos.y ) / 25.0f ;
				w->spd.z = ( sel_obj5_pos1[12].z - w->pos.z ) / 25.0f ;
			}
		} else {
			w->pos = sel_obj5_pos0[w->id] ;
			w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 25.0f ;
			w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 25.0f ;
			w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 25.0f ;
		}
		w->draw_type |= OBJ_POS ;
		w->timer0 = 25 ;
		if( w->type0 == 0 ){
			if( SystemWork.entry_flag & ( 1 << w->pl_type ) ){
				w->obj_no = sel_obj5_mark[w->pl_type * 4 + w->type0] ;
				w->obj = scene_head->obj[sel_obj5_mark[w->pl_type * 4 + w->type0]] ;
			} else if( SystemWork.sanka_flag & ( 1 << w->pl_type ) ){
				w->obj_no = sel_obj5_mark[w->pl_type * 4 + w->type0] ;
				w->obj = scene_head->obj[sel_obj5_mark[w->pl_type * 4 + w->type0]] ;
			} else {
				w->obj_no = sel_obj5_mark[( Sint32 )w->pl_type * 4 + 3] ;
				w->obj = scene_head->obj[sel_obj5_mark[( Sint32 )w->pl_type * 4 + 3]] ;
			}
		} else if( SystemWork.entry_flag & ( 1 << w->pl_type ) ){
			if( player_work[w->pl_type].team_cnt > w->type0 ){
				w->obj_no = sel_obj5_mark[w->pl_type * 4 + w->type0] ;
				w->obj = scene_head->obj[sel_obj5_mark[w->pl_type * 4 + w->type0]] ;
			} else {
				w->obj_no = sel_obj5_mark[( Sint32 )w->pl_type * 4 + 3] ;
				w->obj = scene_head->obj[sel_obj5_mark[( Sint32 )w->pl_type * 4 + 3]] ;
			}
		} else if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->obj_no = sel_obj5_mark[( Sint32 )w->pl_type * 4 + 3] ;
			w->obj = scene_head->obj[sel_obj5_mark[( Sint32 )w->pl_type * 4 + 3]] ;
		}
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				if( ( SystemWork.entry_flag & ( 1 << w->pl_type ) ) && player_work[w->pl_type].team_cnt > w->type0 ){
					if( w->pl_type == 0 ) w->pos = sel_obj5_pos1[9] ;
					else w->pos = sel_obj5_pos1[12] ;
				} else w->pos = sel_obj5_pos1[w->id] ;
				w->routine_1 ++ ;
				if( w->type0 != 0 && !( SystemWork.entry_flag & ( 1 << w->pl_type ) )
				 && ( ( SystemWork.entry_flag | SystemWork.sanka_flag ) & ( 1 << w->pl_type ) ) ) break ;
				w->routine_1 += 2 ;
			} else {
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->pos.z += w->spd.z ;
			}
			break ;
		case 1:
			if( w->type0 != SelectWork.now_sel_no[w->pl_type] || SelectWork.sel_wait_flag[w->pl_type] != 2 || ( SelectWork.sel_status & ( 1 << w->pl_type ) ) ) break ;
			if( player_work[w->pl_type].pl_type == SEL_END_C || player_work[w->pl_type].pl_type == SEL_END_S ){
				w->obj_no = w->pl_type + 27 ;
				w->obj = scene_head->obj[w->pl_type + 27] ;
				w->pos.x = sel_obj5_pos1[w->id].x ;
				w->pos.y = sel_obj5_pos1[w->id].y ;
			} else {
				w->obj_no = sel_obj5_mark[w->pl_type * 4 + w->type0] ;
				w->obj = scene_head->obj[sel_obj5_mark[w->pl_type * 4 + w->type0]] ;
				w->pos.x = 0.0f ;
				w->pos.y = 0.0f ;
			}
			w->routine_1 ++ ;
			break ;
		case 2:
			if( w->dir != player_work[w->pl_type].team_pl_type[w->type0] ){
				w->dir = player_work[w->pl_type].team_pl_type[w->type0] ;
				if( w->type0 == SelectWork.now_sel_no[w->pl_type] ){
					if( player_work[w->pl_type].pl_type == SEL_END_C || player_work[w->pl_type].pl_type == SEL_END_S ){
						w->obj_no = w->pl_type + 27 ;
						w->obj = scene_head->obj[w->pl_type + 27] ;
						w->pos.x = sel_obj5_pos1[w->id].x ;
						w->pos.y = sel_obj5_pos1[w->id].y ;
					} else {
						w->obj_no = sel_obj5_mark[w->pl_type * 4 + w->type0] ;
						w->obj = scene_head->obj[sel_obj5_mark[w->pl_type * 4 + w->type0]] ;
						w->pos.x = 0.0f ;
						w->pos.y = 0.0f ;
					}
				}
			}
			if( w->type0 != SelectWork.now_sel_no[w->pl_type] ) w->routine_1 ++ ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 4: a side's face for the member it is			*/
/*			choosing, which blinks as the choice is made		*/
/*==============================================================*/
static void sel_item10_04( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 80 ) return ;
		w->pos.x = sel_obj5_pos0[w->id].x ;
		w->pos.y = sel_obj5_pos0[w->id].y ;
		w->pos.z = sel_obj5_pos0[w->id].z ;
		w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 20.0f ;
		w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 20.0f ;
		w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 20.0f ;
		w->draw_type |= OBJ_POS ;
		w->timer0 = 20 ;
		w->utimer = 0 ;
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		w->xyz.x.l = SelectWork.now_sel_no[w->pl_type] ;
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->pos.x = sel_obj5_pos1[w->id].x ;
				w->pos.y = sel_obj5_pos1[w->id].y ;
				w->pos.z = sel_obj5_pos1[w->id].z ;
				w->routine_1 ++ ;
			} else {
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->pos.z += w->spd.z ;
			}
			break ;
		default:
			if( w->xyz.x.l != SelectWork.now_sel_no[w->pl_type] ){
				if( SelectWork.sel_wait_flag[w->pl_type] == 2 && !( SelectWork.sel_status & ( 1 << w->pl_type ) ) ){
					w->xyz.x.l = SelectWork.now_sel_no[w->pl_type] ;
					if( SelectWork.now_sel_no[w->pl_type] < 3 ){
						w->obj_no = sel_obj5_face[w->pl_type * 3 + w->xyz.x.l] ;
						w->obj = scene_head->obj[sel_obj5_face[w->pl_type * 3 + w->xyz.x.l]] ;
					}
				}
			}
			if( player_work[w->pl_type].pl_type == SEL_END_C || player_work[w->pl_type].pl_type == SEL_END_S ) w->in_screen = 0 ;
			else w->in_screen = 1 ;
			if( w->utimer == 0 ){
				if( SelectWork.sel_wait_flag[w->pl_type] == 1 ) w->utimer = 32 ;
			} else if( !( -- w->utimer & 4 ) ) w->in_screen = 0 ;
			else w->in_screen = 1 ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 5: a side's cursor on the panel, which			*/
/*			follows the select's cursor and pulses				*/
/*==============================================================*/
static void sel_item10_05( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 110 ) return ;
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		w->rate_gx = SelectWork.cursor_pos[w->pl_type][0] ;
		w->rate_gy = SelectWork.cursor_pos[w->pl_type][1] ;
		w->id = sel_obj5_grid[w->rate_gy][w->rate_gx] ;
		w->pos.x = sel_obj5_cell[w->id].x ;
		w->pos.y = sel_obj5_cell[w->id].y ;
		w->pos.z = sel_obj5_cell[w->id].z ;
		w->acc.x = sel_obj5_cell[w->id].x ;
		w->acc.y = sel_obj5_cell[w->id].y ;
		if( w->pl_type == 1 ) w->pos.z = -13.185f ;
		if( w->type0 == 0 ){
			w->draw_type |= OBJ_POS | OBJ_TRNSL ;
			w->acc.z = 0.0f ;
			if( w->pl_type == 0 ) w->col.a = nlSin( DEG_ANG( w->acc.z ) ) ;
			else w->col.a = nlCos( DEG_ANG( w->acc.z ) ) ;
		} else {
			w->draw_type |= OBJ_POS | OBJ_FADE ;
			if( w->pl_type == 0 ){
				w->acc.z = 0.0f ;
				w->col.r = nlSin( DEG_ANG( w->acc.z ) ) * 1.0f ;
				w->col.g = nlSin( DEG_ANG( w->acc.z ) ) * 0.168f ;
				w->col.b = nlSin( DEG_ANG( w->acc.z ) ) * 0.0f ;
				w->routine_2 = 0 ;
			} else {
				w->acc.z = 90.0f ;
				w->col.r = nlCos( DEG_ANG( w->acc.z ) ) * 0.0f ;
				w->col.g = nlCos( DEG_ANG( w->acc.z ) ) * 0.0f ;
				w->col.b = nlCos( DEG_ANG( w->acc.z ) ) * 0.862f ;
				w->routine_2 = 1 ;
				w->timer0 = 5 ;
			}
			w->pos.z -= 0.001f ;
		}
		w->routine_0 ++ ;
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( w->rate_gx != SelectWork.cursor_pos[w->pl_type][0] || w->rate_gy != SelectWork.cursor_pos[w->pl_type][1] ){
				w->rate_gx = SelectWork.cursor_pos[w->pl_type][0] ;
				w->rate_gy = SelectWork.cursor_pos[w->pl_type][1] ;
				w->id = sel_obj5_grid[w->rate_gy][w->rate_gx] ;
				w->acc.x = sel_obj5_cell[w->id].x ;
				w->acc.y = sel_obj5_cell[w->id].y ;
				w->spd.x = w->pos.x ;
				w->spd.y = w->pos.y ;
				w->timer1 = 1 ;
				w->routine_1 ++ ;
			}
			if( SelectWork.sel_wait_flag[w->pl_type] == 1 ){
				w->utimer = 0 ;
				w->routine_1 = 2 ;
				w->pos.x = w->acc.x ;
				w->pos.y = w->acc.y ;
				w->timer1 = 0 ;
			}
			break ;
		case 1:
			if( w->rate_gx != SelectWork.cursor_pos[w->pl_type][0] || w->rate_gy != SelectWork.cursor_pos[w->pl_type][1] ){
				w->pos.x = sel_obj5_cell[w->id].x ;
				w->pos.y = sel_obj5_cell[w->id].y ;
				w->rate_gx = SelectWork.cursor_pos[w->pl_type][0] ;
				w->rate_gy = SelectWork.cursor_pos[w->pl_type][1] ;
				w->id = sel_obj5_grid[w->rate_gy][w->rate_gx] ;
				w->acc.x = sel_obj5_cell[w->id].x ;
				w->acc.y = sel_obj5_cell[w->id].y ;
				w->spd.x = w->pos.x ;
				w->spd.y = w->pos.y ;
				w->timer1 = 1 ;
			} else if( w->timer1 ){
				if( -- w->timer1 <= 0 ){
					w->routine_1 = 0 ;
					w->pos.x = w->acc.x ;
					w->pos.y = w->acc.y ;
					w->timer1 = 0 ;
				} else {
					w->pos.x += ( w->acc.x - w->spd.x ) * ( ( 2 << ( 1 - w->timer1 ) ) / 4.0f ) ;
					w->pos.y += ( w->acc.y - w->spd.y ) * ( ( 2 << ( 1 - w->timer1 ) ) / 4.0f ) ;
				}
			}
			if( SelectWork.sel_wait_flag[w->pl_type] == 1 ){
				w->utimer = 0 ;
				w->routine_1 = 2 ;
				w->pos.x = w->acc.x ;
				w->pos.y = w->acc.y ;
				w->timer1 = 0 ;
			}
			break ;
		case 2:
			if( ++ w->utimer > 32 ){
				w->routine_1 = 0 ;
				w->in_screen = 1 ;
			} else if( !( w->utimer & 4 ) ) w->in_screen = 0 ;
			else w->in_screen = 1 ;
			break ;
		}
		switch( w->routine_2 ){
		case 0:
			if( w->acc.z >= 90.0f ){
				w->timer0 = 10 ;
				w->routine_2 ++ ;
				w->acc.z = 90.0f ;
			} else w->acc.z += 18.0f ;
			break ;
		case 1:
			if( -- w->timer0 <= 0 ) w->routine_2 ++ ;
			break ;
		default:
			if( w->acc.z >= 180.0f ){
				w->routine_2 = 0 ;
				w->acc.z = 0.0f ;
			} else w->acc.z += 18.0f ;
			break ;
		}
		w->col.a = nlSin( DEG_ANG( w->acc.z ) ) ;
		if( w->pl_type == 0 ){
			w->col.r = nlSin( DEG_ANG( w->acc.z ) ) * 1.0f ;
			w->col.g = nlSin( DEG_ANG( w->acc.z ) ) * 0.168f ;
			w->col.b = nlSin( DEG_ANG( w->acc.z ) ) * 0.0f ;
		} else {
			w->col.r = nlSin( DEG_ANG( w->acc.z ) ) * 0.0f ;
			w->col.g = nlSin( DEG_ANG( w->acc.z ) ) * 0.0f ;
			w->col.b = nlSin( DEG_ANG( w->acc.z ) ) * 0.862f ;
		}
		if( SelectWork.sel_wait_flag[w->pl_type] == 0xff ) w->in_screen = 0 ;
		else if( SelectWork.sel_wait_flag[w->pl_type] == 0 ) w->in_screen = 1 ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 6: a side's chosen character's name, slid		*/
/*			in again each time the character changes			*/
/*==============================================================*/
static void sel_item10_06( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 110 ) return ;
		w->pos.x = sel_obj5_pos0[w->id].x ;
		w->pos.y = sel_obj5_pos0[w->id].y ;
		w->pos.z = sel_obj5_pos0[w->id].z ;
		w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 15.0f ;
		w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 15.0f ;
		w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 15.0f ;
		w->draw_type |= OBJ_POS ;
		w->timer0 = 15 ;
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		w->xyz.x.l = player_work[w->pl_type].pl_type ;
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->pos.x = sel_obj5_pos1[w->id].x ;
				w->pos.y = sel_obj5_pos1[w->id].y ;
				w->pos.z = sel_obj5_pos1[w->id].z ;
				w->routine_1 ++ ;
			} else {
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->pos.z += w->spd.z ;
			}
			break ;
		}
		if( SelectWork.sel_wait_flag[w->pl_type] == 0 && !( SelectWork.end_sel_pl & ( 1 << w->pl_type ) )
		 && w->xyz.x.l != player_work[w->pl_type].pl_type ){
			w->xyz.x.l = player_work[w->pl_type].pl_type ;
			w->pos.x = sel_obj5_pos0[w->id].x ;
			w->pos.y = sel_obj5_pos0[w->id].y ;
			w->pos.z = sel_obj5_pos0[w->id].z ;
			w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 8.0f ;
			w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 8.0f ;
			w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 8.0f ;
			w->timer0 = 8 ;
			w->routine_1 = 0 ;
		} else {
			/* the same character: its slide goes on */
		}
		if( w->xyz.x.l >= 48 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: a side's chosen character's face, slid		*/
/*			in again each time the character changes			*/
/*==============================================================*/
static void sel_item10_07( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 110 ) return ;
		w->pos.x = sel_obj5_pos0[w->id].x ;
		w->pos.y = sel_obj5_pos0[w->id].y ;
		w->pos.z = sel_obj5_pos0[w->id].z ;
		w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 15.0f ;
		w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 15.0f ;
		w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 15.0f ;
		w->draw_type |= OBJ_POS | OBJ_UV_SCROLL ;
		w->timer0 = 15 ;
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
		} else {
			w->xyz.x.l = player_work[w->pl_type].pl_type ;
			w->scroll_u = sel_obj5_uv[w->xyz.x.l].u ;
			w->scroll_v = sel_obj5_uv[w->xyz.x.l].v ;
			w->in_screen = 1 ;
			w->routine_0 ++ ;
		}
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->pos.x = sel_obj5_pos1[w->id].x ;
				w->pos.y = sel_obj5_pos1[w->id].y ;
				w->pos.z = sel_obj5_pos1[w->id].z ;
				w->routine_1 ++ ;
			} else {
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->pos.z += w->spd.z ;
			}
			break ;
		}
		if( SelectWork.sel_wait_flag[w->pl_type] == 0 && !( SelectWork.end_sel_pl & ( 1 << w->pl_type ) )
		 && w->xyz.x.l != player_work[w->pl_type].pl_type ){
			w->xyz.x.l = player_work[w->pl_type].pl_type ;
			w->scroll_u = sel_obj5_uv[w->xyz.x.l].u ;
			w->scroll_v = sel_obj5_uv[w->xyz.x.l].v ;
			w->pos.x = sel_obj5_pos0[w->id].x ;
			w->pos.y = sel_obj5_pos0[w->id].y ;
			w->pos.z = sel_obj5_pos0[w->id].z ;
			w->spd.x = ( sel_obj5_pos1[w->id].x - w->pos.x ) / 8.0f ;
			w->spd.y = ( sel_obj5_pos1[w->id].y - w->pos.y ) / 8.0f ;
			w->spd.z = ( sel_obj5_pos1[w->id].z - w->pos.z ) / 8.0f ;
			w->timer0 = 8 ;
			w->routine_1 = 0 ;
		} else {
			/* the same character: its slide goes on */
		}
		if( w->xyz.x.l >= 48 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 8: the mark on the panel's cell of a member	*/
/*			already chosen, which pulses						*/
/*==============================================================*/
static void sel_item10_08( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 110 ) return ;
		if( SelectWork.now_sel_no[w->pl_type] <= w->type0 ) return ;
		if( !( SelectWork.end_sel_pl & ( 1 << w->pl_type ) ) && SelectWork.sel_wait_flag[w->pl_type] != 0 ) return ;
		if( !( ( Sys->entry_flag | Sys->sanka_flag ) & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		w->id = player_work[w->pl_type].team_pl_type[w->type0] ;
		w->pos.x = sel_obj5_cell[w->id].x ;
		w->pos.y = sel_obj5_cell[w->id].y ;
		if( w->pl_type == 0 ) w->pos.z = -13.199f ;
		else w->pos.z = -13.2f ;
		w->draw_type |= OBJ_POS | OBJ_TRNSL ;
		w->acc.x = 0.0f ;
		if( w->pl_type == 0 ) w->col.a = nlSin( DEG_ANG( w->acc.x ) ) ;
		else w->col.a = nlCos( DEG_ANG( w->acc.x ) ) ;
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			w->acc.x += 4.0f ;
			if( w->acc.x >= 360.0f ) w->acc.x -= 360.0f ;
			if( w->pl_type == 0 ) w->col.a = nlSin( DEG_ANG( w->acc.x ) ) ;
			else w->col.a = nlCos( DEG_ANG( w->acc.x ) ) ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 9: a side's groove, shown while its members	*/
/*			are chosen											*/
/*==============================================================*/
static void sel_item10_09( PLAYER_WORK *w )
{
	static const Uint8 *sel_obj5_groove_tbl[] = { sel_obj5_groove0, sel_obj5_groove1 } ;

	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 110 ) return ;
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		w->pos.x = sel_obj5_pos0[w->id].x ;
		w->pos.y = sel_obj5_pos0[w->id].y ;
		w->pos.z = sel_obj5_pos0[w->id].z ;
		w->draw_type |= OBJ_POS ;
		w->obj_no = sel_obj5_groove_tbl[w->pl_type][player_work[w->pl_type].groove] ;
		w->obj = scene_head->obj[sel_obj5_groove_tbl[w->pl_type][player_work[w->pl_type].groove]] ;
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		break ;
	case 1:
		if( w->type0 == SelectWork.now_sel_no[w->pl_type] ){
			if( SelectWork.sel_wait_flag[w->pl_type] == 0 && !( SelectWork.sel_status & ( 1 << w->pl_type ) ) ){
				if( w->type0 == SelectWork.now_sel_no[w->pl_type]
				 && ( player_work[w->pl_type].pl_type == SEL_END_C || player_work[w->pl_type].pl_type == SEL_END_S ) ) w->in_screen = 1 ;
				else w->in_screen = 0 ;
			} else if( SelectWork.sel_wait_flag[w->pl_type] == 2 && !( SelectWork.sel_status & ( 1 << w->pl_type ) ) ) w->in_screen = 0 ;
			else if( SelectWork.now_sel_no[w->pl_type] >= 3 ) w->in_screen = 0 ;
			else if( SelectWork.sel_wait_flag[w->pl_type] == 1 || SelectWork.sel_wait_flag[w->pl_type] == 4 ) w->in_screen = 0 ;	/* 4: its assist being chosen (select.c) */
			else w->in_screen = 1 ;
		} else if( w->type0 >= SelectWork.now_sel_no[w->pl_type] ) w->in_screen = 1 ;
		else if( SelectWork.sel_wait_flag[w->pl_type] == 0 && !( SelectWork.sel_status & ( 1 << w->pl_type ) ) ){
			if( w->type0 == SelectWork.now_sel_no[w->pl_type]
			 && ( player_work[w->pl_type].pl_type == SEL_END_C || player_work[w->pl_type].pl_type == SEL_END_S ) ) w->in_screen = 1 ;
			else w->in_screen = 0 ;
		} else if( SelectWork.sel_wait_flag[w->pl_type] == 2 ) w->in_screen = 0 ;
		else if( SelectWork.now_sel_no[w->pl_type] >= 3 ) w->in_screen = 0 ;
		else if( SelectWork.sel_status & ( 1 << w->pl_type ) ) w->in_screen = 0 ;
		else if( SelectWork.end_sel_pl & ( 1 << w->pl_type ) ) w->in_screen = 0 ;
		else if( SelectWork.sel_wait_flag[w->pl_type] == 3 ) w->in_screen = 0 ;
		else if( SelectWork.sel_wait_flag[w->pl_type] == 1 || SelectWork.sel_wait_flag[w->pl_type] == 4 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 10: a side's random mark, which opens while	*/
/*			its cursor is on a random cell						*/
/*==============================================================*/
static void sel_item10_10( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		sel_random_flag[w->pl_type] = 0 ;
		w->routine_0 ++ ;
		break ;
	case 1:
		if( sel_obj5_grid[SelectWork.cursor_pos[w->pl_type][1]][SelectWork.cursor_pos[w->pl_type][0]] == SEL_END_C
		 || sel_obj5_grid[SelectWork.cursor_pos[w->pl_type][1]][SelectWork.cursor_pos[w->pl_type][0]] == SEL_END_S ){
			w->pos.x = sel_obj5_pos0[w->id].x ;
			w->pos.y = sel_obj5_pos0[w->id].y ;
			w->pos.z = sel_obj5_pos0[w->id].z ;
			w->scale.x = 1.0f ;
			w->scale.y = 0.0f ;
			w->scale.z = 1.0f ;
			w->draw_type |= OBJ_POS | OBJ_SCALE ;
			w->timer0 = 10 ;
			w->in_screen = 1 ;
			w->routine_0 ++ ;
		}
		break ;
	case 2:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->scale.y = 1.0f ;
				sel_random_flag[w->pl_type] = 1 ;
			} else w->scale.y += 0.1f ;
			break ;
		case 1:
			if( sel_random_flag[w->pl_type] == 2 ){
				w->routine_1 ++ ;
				w->timer0 = 10 ;
			}
			break ;
		case 2:
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->scale.y = 0.0f ;
				sel_random_flag[w->pl_type] = 0 ;
			} else w->scale.y -= 0.1f ;
			break ;
		case 3:
			if( ( sel_obj5_grid[SelectWork.cursor_pos[w->pl_type][1]][SelectWork.cursor_pos[w->pl_type][0]] == SEL_END_C
			   || sel_obj5_grid[SelectWork.cursor_pos[w->pl_type][1]][SelectWork.cursor_pos[w->pl_type][0]] == SEL_END_S )
			 && !( SelectWork.end_sel_pl & ( 1 << w->pl_type ) ) ){
				w->timer0 = 10 ;
				w->routine_1 = 0 ;
			}
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: the random mark's member, shown once the	*/
/*			mark has opened, which blinks as it is chosen		*/
/*==============================================================*/
static void sel_item10_11( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		w->routine_0 ++ ;
		break ;
	case 1:
		if( sel_random_flag[w->pl_type] == 1 ){
			w->pos.x = sel_obj5_pos0[w->id].x ;
			w->pos.y = sel_obj5_pos0[w->id].y ;
			w->pos.z = sel_obj5_pos0[w->id].z ;
			w->draw_type |= OBJ_POS ;
			w->obj_no = sel_obj5_random[( SelectWork.now_sel_no[w->pl_type] - 1 ) * 2 + w->type0] ;
			w->obj = scene_head->obj[sel_obj5_random[( SelectWork.now_sel_no[w->pl_type] - 1 ) * 2 + w->type0]] ;
			w->in_screen = 1 ;
			w->routine_0 ++ ;
		}
		break ;
	case 2:
		switch( w->routine_1 ){
		case 0:
			if( SelectWork.end_sel_pl & ( 1 << w->pl_type ) ){
				w->routine_1 ++ ;
				w->timer0 = 8 ;
				w->timer1 = 4 ;
			}
			break ;
		case 1:
			if( -- w->timer1 <= 0 ){
				w->in_screen ^= 1 ;
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->in_screen = 0 ;
					sel_random_flag[w->pl_type] = 2 ;
				}
				w->timer1 = 4 ;
			}
			break ;
		}
		if( sel_obj5_grid[SelectWork.cursor_pos[w->pl_type][1]][SelectWork.cursor_pos[w->pl_type][0]] != SEL_END_C
		 && sel_obj5_grid[SelectWork.cursor_pos[w->pl_type][1]][SelectWork.cursor_pos[w->pl_type][0]] != SEL_END_S ){
			w->in_screen = 0 ;
			w->routine_0 = 1 ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			sel_random_flag[w->pl_type] = 2 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 12: a side's cursor light on the panel, which	*/
/*			follows its cursor and glows in its colours			*/
/*==============================================================*/
static void sel_item10_12( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 110 ) return ;
		if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		if( w->pl_type == 0 ) w->pos.z = -13.15f ;
		else w->pos.z = -13.18f ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		w->routine_0 ++ ;
		w->col.r = sel_obj5_col[w->pl_type][0].x ;
		w->col.g = sel_obj5_col[w->pl_type][0].y ;
		w->col.b = sel_obj5_col[w->pl_type][0].z ;
		w->timer0 = 0 ;
		w->routine_1 = 0 ;
		w->in_screen = 1 ;
	case 1:
		w->pos.x = ( cursor_point[w->pl_type][0] * 3696875 - 1119700000 ) / 100000000.0f ;
		w->pos.y = ( cursor_point[w->pl_type][1] * 3696875 - 1168700000 ) / 100000000.0f ;
		switch( w->routine_1 ){
		case 0:
			if( ++ w->timer0 >= 8 ){
				w->col.r = sel_obj5_col[w->pl_type][1].x ;
				w->col.g = sel_obj5_col[w->pl_type][1].y ;
				w->col.b = sel_obj5_col[w->pl_type][1].z ;
				w->routine_1 ++ ;
				w->timer0 = 0 ;
			} else {
				w->col.r = ( sel_obj5_col[w->pl_type][1].x - sel_obj5_col[w->pl_type][0].x ) / 8.0f * w->timer0 + sel_obj5_col[w->pl_type][0].x ;
				w->col.g = ( sel_obj5_col[w->pl_type][1].y - sel_obj5_col[w->pl_type][0].y ) / 8.0f * w->timer0 + sel_obj5_col[w->pl_type][0].y ;
				w->col.b = ( sel_obj5_col[w->pl_type][1].z - sel_obj5_col[w->pl_type][0].z ) / 8.0f * w->timer0 + sel_obj5_col[w->pl_type][0].z ;
			}
			break ;
		case 1:
			if( ++ w->timer0 >= 12 ){
				w->col.r = sel_obj5_col[w->pl_type][2].x ;
				w->col.g = sel_obj5_col[w->pl_type][2].y ;
				w->col.b = sel_obj5_col[w->pl_type][2].z ;
				w->routine_1 ++ ;
				w->timer0 = 0 ;
			} else {
				w->col.r = ( sel_obj5_col[w->pl_type][2].x - sel_obj5_col[w->pl_type][1].x ) / 12.0f * w->timer0 + sel_obj5_col[w->pl_type][1].x ;
				w->col.g = ( sel_obj5_col[w->pl_type][2].y - sel_obj5_col[w->pl_type][1].y ) / 12.0f * w->timer0 + sel_obj5_col[w->pl_type][1].y ;
				w->col.b = ( sel_obj5_col[w->pl_type][2].z - sel_obj5_col[w->pl_type][1].z ) / 12.0f * w->timer0 + sel_obj5_col[w->pl_type][1].z ;
			}
			break ;
		case 2:
			if( ++ w->timer0 >= 24 ){
				w->routine_1 ++ ;
				w->timer0 = 0 ;
			}
			break ;
		case 3:
			if( ++ w->timer0 >= 10 ){
				w->col.r = sel_obj5_col[w->pl_type][3].x ;
				w->col.g = sel_obj5_col[w->pl_type][3].y ;
				w->col.b = sel_obj5_col[w->pl_type][3].z ;
				w->routine_1 = 0 ;
				w->timer0 = 0 ;
			} else {
				w->col.r = ( sel_obj5_col[w->pl_type][3].x - sel_obj5_col[w->pl_type][2].x ) / 10.0f * w->timer0 + sel_obj5_col[w->pl_type][2].x ;
				w->col.g = ( sel_obj5_col[w->pl_type][3].y - sel_obj5_col[w->pl_type][2].y ) / 10.0f * w->timer0 + sel_obj5_col[w->pl_type][2].y ;
				w->col.b = ( sel_obj5_col[w->pl_type][3].z - sel_obj5_col[w->pl_type][2].z ) / 10.0f * w->timer0 + sel_obj5_col[w->pl_type][2].z ;
			}
			break ;
		}
		break ;
	}
}

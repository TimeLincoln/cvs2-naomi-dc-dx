/* Morrigan's Soul Fist and Finishing Shower from the air: shots down at an angle, each with a
   trail that follows it, that end on the floor. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "ef_char.h"

static void pshl0e_001_move( PLAYER_WORK *ew ) ;
static void pshl0e_esj_move( PLAYER_WORK *ew ) ;
static void pshl0e_001_int( PLAYER_WORK *ew ) ;
static void pshl0e_esj_int( PLAYER_WORK *ew ) ;
static void pshl0e_001_mov( PLAYER_WORK *ew ) ;
static void pshl0e_esj_mov( PLAYER_WORK *ew ) ;
static void pshl0e_001_die( PLAYER_WORK *ew ) ;
static void pshl0e_001_die0( PLAYER_WORK *ew ) ;
static void pshl0e_001_die1( PLAYER_WORK *ew ) ;
static void jshower_hit_0( PLAYER_WORK *ew ) ;
static void pshl0e_001_ers( PLAYER_WORK *ew ) ;

/* a shot's time, vitality and speed, by strength */
typedef struct {
	Sint16	time ;
	Sint16	vital ;
	Sint32	spd_x ;
	Sint32	spd_y ;
} JSOUL_DATA ;

static JSOUL_DATA pshl0e_01_data[4] = {
	{ 56, 1, 0x30000, -0x20000 },
	{ 72, 1, 0x3c000, -0x28000 },
	{ 88, 1, 0x48000, -0x30000 },
	{ 104, 3, 0x60000, -0x20000 }
} ;

static JSOUL_DATA pshl0e_esj_data[3] = {
	{ 72, 1, 0x48000, -0x30000 },
	{ 88, 2, 0x48000, -0x30000 },
	{ 104, 3, 0x48000, -0x30000 }
} ;

/****************************************************************/
/*			The Soul Fist's shot set, in the air				*/
/****************************************************************/
PLAYER_WORK *pshl0e_01_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl0e_001_move ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
		efct0e_set( ew ) ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/****************************************************************/
/*			A Finishing Shower's shot set, in the air			*/
/****************************************************************/
PLAYER_WORK *pshl0e_esj_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl0e_esj_move ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
		efct0e_set( ew ) ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once her work is another fighter's	*/
/*==============================================================*/
static void pshl0e_001_move( PLAYER_WORK *ew )
{
	static void ( *pshl0e_001_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0e_001_int,
		pshl0e_001_mov,
		pshl0e_001_die,
		pshl0e_001_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0e_001_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pshl0e_esj_move( PLAYER_WORK *ew )
{
	static void ( *pshl0e_esj_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0e_esj_int,
		pshl0e_esj_mov,
		pshl0e_001_die,
		pshl0e_001_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0e_esj_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Soul Fist's first step: its time and speed by	*/
/*			strength, and its place before her hand				*/
/*==============================================================*/
static void pshl0e_001_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	JSOUL_DATA *dp ;

	ew->routine_0 ++ ;
	ew->chr_dir = w->chr_dir ;
	dp = &pshl0e_01_data[ew->atck_level] ;
	ew->timer0 = dp->time ;
	ew->damage_new = dp->vital ;
	ew->rate_x = dp->spd_x ;
	ew->rate_y = dp->spd_y ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 45.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 45.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 80.0f * w->scale.y ) ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 2 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->timer1 = 0 ;
}

/*==============================================================*/
/*			A Finishing Shower's: its vitality by strength		*/
/*==============================================================*/
static void pshl0e_esj_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	JSOUL_DATA *dp ;

	ew->routine_0 ++ ;
	ew->chr_dir = w->chr_dir ;
	dp = &pshl0e_esj_data[ew->atck_level] ;
	ew->timer0 = dp->time ;
	ew->damage_new = dp->vital ;
	ew->rate_x = dp->spd_x ;
	ew->rate_y = dp->spd_y ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 45.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 45.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 80.0f * w->scale.y ) ;
	ew->table_bin = w->table_bin ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 6 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 15 ) ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->timer1 = 0 ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen, its time is	*/
/*			up (timer1 set) or it reaches the floor; a pause	*/
/*			between its hits									*/
/*==============================================================*/
static void pshl0e_001_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, 0 ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	else if( ew->xyz.y.w.h <= w->land_pos ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		pl_setoff_sd( ew ) ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
}

static void pshl0e_esj_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 6 ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	else if( ew->xyz.y.w.h <= w->land_pos ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		pl_setoff_sd( ew ) ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
}

/*==============================================================*/
/*			The hit of either, by step							*/
/*==============================================================*/
static void pshl0e_001_die( PLAYER_WORK *ew )
{
	static void ( *pshl0e_001_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0e_001_die0,
		pshl0e_001_die1
	} ;

	pshl0e_001_die_tbl[ew->routine_1]( ew ) ;
}

/* the Finishing Shower's own hit steps, which nothing reads: its shots take the Soul Fist's */
static void ( *jshower_hit_tbl[] )( PLAYER_WORK *ew ) = {
	jshower_hit_0,
	pshl0e_001_die1
} ;

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, or its end	*/
/*			once its time is up									*/
/*--------------------------------------------------------------*/
static void pshl0e_001_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	ew->square_flag = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( ew->timer1 == 0 ) shell_char_set( ew, tbl, 10 ) ;
	else shell_char_set( ew, tbl, 21 ) ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.8f ;
	ew->scale.y *= 0.8f ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl0e_001_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void jshower_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	ew->square_flag = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( ew->timer1 == 0 ) shell_char_set( ew, tbl, 18 ) ;
	else shell_char_set( ew, tbl, 22 ) ;
	ew->scale = w->scale ;
}

/*--------------------------------------------------------------*/
static void pshl0e_001_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

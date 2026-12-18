/* Dhalsim's shots: the Yoga Fire (0), the Yoga Flame (1) and Blast (2), held at his mouth while
   his move lasts, and his supers' three (3 to 5), which take hits and pause between theirs. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl05_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void pshl05_die( PLAYER_WORK *ew ) ;
static void pshl05_die_int( PLAYER_WORK *ew ) ;
static void pshl05_die_mov( PLAYER_WORK *ew ) ;
static void type01_die( PLAYER_WORK *ew ) ;
static void type01_die_int( PLAYER_WORK *ew ) ;
static void pshl05_ers( PLAYER_WORK *ew ) ;
static void type01_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type02_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type03_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type04_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type05_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;

/****************************************************************/
/*			A shot of Dhalsim's set, by type					*/
/****************************************************************/
PLAYER_WORK *pshl05_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl05_move ;
		ew->type = type ;
		ew->type0 = no ;
		ew->atck_level = w->atck_level ;
		ew->square_flag = 0 ;
		w->pl_shl_cnt ++ ;
		w->ef_w = ew ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->pl_no = w->pl_id ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl05_move( PLAYER_WORK *ew )
{
	static void ( *pshl05_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move,
		type05_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl05_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Yoga Fire										*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *type00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pshl05_die,
		pshl05_ers
	} ;

	type00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes, its picture, its speed by strength, and	*/
/*			its place before his mouth, flattened				*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	static const Sint32 type00_spd_tbl[3] = { -0x30000, -0x40000, -0x50000 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	pshl_tbl_set( ew, 0 ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.y *= 0.6f ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 89.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 89.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->rate_x = type00_spd_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen				*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	pl_rate_add_x( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The Yoga Flame										*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		type01_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes, its picture, and its time by strength	*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[3] = { 30, 45, 60 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 4 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer1 = 0 ;
	type01_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at his mouth while his move lasts and its time	*/
/*			is not up											*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	type01_pos_set( ew, w ) ;
	/* out of his move, or pl_damage_flag set: the shot stops */
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ) goto stop ;
	if( w->pl_damage_flag ){
stop :
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->in_screen = 0 ;
	}
	else if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
	}
}

/*==============================================================*/
/*			The Yoga Blast										*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void type02_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[3] = { 16, 24, 32 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 8 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->timer1 = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type02_mov( ew ) ;
}

/*--------------------------------------------------------------*/
static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	type02_pos_set( ew, w ) ;
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->in_screen = 0 ;
		return ;
	}
	if( w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->in_screen = 0 ;
	}
	else if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->timer1 = 1 ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The supers' shots, with vitality by strength		*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its time and vitality by strength					*/
/*--------------------------------------------------------------*/
static void type03_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = vital_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 12 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->timer1 = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type03_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at him while his move lasts and its time is	*/
/*			not up; a pause between its hits					*/
/*--------------------------------------------------------------*/
static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	type03_pos_set( ew, w ) ;
	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->in_screen = 0 ;
		return ;
	}
	if( w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->in_screen = 0 ;
		return ;
	}
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		return ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 8 ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
	}
}

/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void type04_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = vital_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 16 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->timer1 = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type04_mov( ew ) ;
}

/*--------------------------------------------------------------*/
static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	type04_pos_set( ew, w ) ;
	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->in_screen = 0 ;
		return ;
	}
	if( w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->in_screen = 0 ;
		return ;
	}
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		return ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 8 ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
	}
}

/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void type05_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = vital_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 20 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->timer1 = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type05_mov( ew ) ;
}

/*--------------------------------------------------------------*/
static void type05_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	type05_pos_set( ew, w ) ;
	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( w->pl_damage_flag == 0 ){
		if( ew->routine_1 ){
			if( ew->routine_2 == 0 ){
				ew->routine_2 ++ ;
				ew->utimer = 8 ;
			}
			else if( -- ew->utimer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				pshl_tbl_set( ew, ew->atck_level + 1 ) ;
			}
			return ;
		}
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 ) goto time ;
	}
	ew->routine_0 ++ ;
	ew->be_flag = 2 ;
	ew->in_screen = 0 ;
	return ;
time :
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
	}
}

/*==============================================================*/
/*			Its hit, or its end, by step						*/
/*==============================================================*/
static void pshl05_die( PLAYER_WORK *ew )
{
	static void ( *pshl05_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl05_die_int,
		pshl05_die_mov
	} ;

	pshl05_die_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, by type and	*/
/*			whether its time ran out							*/
/*--------------------------------------------------------------*/
static void pshl05_die_int( PLAYER_WORK *ew )
{
	static Uint8 die_chr_t[6 * 2] = { 24, 3, 7, 7, 11, 11, 15, 15, 19, 19, 23, 23 } ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_3 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, die_chr_t[ew->type * 2 + ew->timer1] ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl05_die_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		if( ew == w->ef_w ) w->ef_w = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Yoga Flame's hit								*/
/*==============================================================*/
static void type01_die( PLAYER_WORK *ew )
{
	static void ( *type01_die_tbl[] )( PLAYER_WORK *ew ) = {
		type01_die_int,
		pshl05_die_mov
	} ;

	type01_die_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
static void type01_die_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_3 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 7 ) ;
}

/*--------------------------------------------------------------*/
static void pshl05_ers( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	Push_hitck( ew ) ;
}

/*==============================================================*/
/*			Each held shot's place at him						*/
/*==============================================================*/
static void type01_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 112.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 112.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
}

static void type02_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 82.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 82.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 115.0f * w->scale.y ) ;
}

static void type03_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

static void type04_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 82.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 82.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 115.0f * w->scale.y ) ;
}

static void type05_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 124.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 124.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
}

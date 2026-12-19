/* Kyosuke's shots: the Cross Cutter's pair of cutters (0), the rising cutter (1), the cutter in the
   air (2), the level 3 super combo's (3, 4), the super combo by punches (5), the super combos by
   kicks (6) and the super combo of cutters (7). */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"
#include "pl25_def.h"

static void pshl25_00_move( PLAYER_WORK *ew ) ;
static void pshl25_00_int( PLAYER_WORK *ew ) ;
static void pshl25_00_mov( PLAYER_WORK *ew ) ;
static void pshl25_00_mov0( PLAYER_WORK *ew ) ;
static void pshl25_00_mov1( PLAYER_WORK *ew ) ;
static void pshl25_00_mov2( PLAYER_WORK *ew ) ;
static void pshl25_00_die( PLAYER_WORK *ew ) ;
static void pshl25_00_die0( PLAYER_WORK *ew ) ;
static void pshl25_00_die1( PLAYER_WORK *ew ) ;
static void pshl25_00_die2( PLAYER_WORK *ew ) ;
static void pshl25_01_move( PLAYER_WORK *ew ) ;
static void pshl25_01_int( PLAYER_WORK *ew ) ;
static void pshl25_01_mov( PLAYER_WORK *ew ) ;
static void pshl25_01_die( PLAYER_WORK *ew ) ;
static void pshl25_01_die0( PLAYER_WORK *ew ) ;
static void pshl25_01_die1( PLAYER_WORK *ew ) ;
static void pshl25_02_move( PLAYER_WORK *ew ) ;
static void pshl25_02_int( PLAYER_WORK *ew ) ;
static void pshl25_02_mov( PLAYER_WORK *ew ) ;
static void pshl25_02_die( PLAYER_WORK *ew ) ;
static void pshl25_02_die0( PLAYER_WORK *ew ) ;
static void pshl25_02_die1( PLAYER_WORK *ew ) ;
static void pshl25_03_move( PLAYER_WORK *ew ) ;
static void pshl25_03_int( PLAYER_WORK *ew ) ;
static void pshl25_03_mov( PLAYER_WORK *ew ) ;
static void pshl25_03_00( PLAYER_WORK *ew ) ;
static void pshl25_03_01( PLAYER_WORK *ew ) ;
static void pshl25_03_02( PLAYER_WORK *ew ) ;
static void pshl25_03_03( PLAYER_WORK *ew ) ;
static void pshl25_03_04( PLAYER_WORK *ew ) ;
static void pshl25_03_die( PLAYER_WORK *ew ) ;
static void pshl25_03_die0( PLAYER_WORK *ew ) ;
static void pshl25_03_die1( PLAYER_WORK *ew ) ;
static void pshl25_04_move( PLAYER_WORK *ew ) ;
static void pshl25_04_int( PLAYER_WORK *ew ) ;
static void pshl25_04_mov( PLAYER_WORK *ew ) ;
static void pshl25_04_00( PLAYER_WORK *ew ) ;
static void pshl25_04_01( PLAYER_WORK *ew ) ;
static void pshl25_04_02( PLAYER_WORK *ew ) ;
static void pshl25_05_move( PLAYER_WORK *ew ) ;
static void pshl25_05_int( PLAYER_WORK *ew ) ;
static void pshl25_05_mov( PLAYER_WORK *ew ) ;
static void pshl25_05_die( PLAYER_WORK *ew ) ;
static void pshl25_05_die0( PLAYER_WORK *ew ) ;
static void pshl25_05_die1( PLAYER_WORK *ew ) ;
static void pshl25_06_move( PLAYER_WORK *ew ) ;
static void pshl25_06_int( PLAYER_WORK *ew ) ;
static void pshl25_06_mov( PLAYER_WORK *ew ) ;
static void pshl25_06_die( PLAYER_WORK *ew ) ;
static void pshl25_06_die0( PLAYER_WORK *ew ) ;
static void pshl25_06_die1( PLAYER_WORK *ew ) ;
static void pshl25_07_move( PLAYER_WORK *ew ) ;
static void pshl25_07_int( PLAYER_WORK *ew ) ;
static void pshl25_07_mov( PLAYER_WORK *ew ) ;
static void pshl25_07_mov0( PLAYER_WORK *ew ) ;
static void pshl25_07_mov1( PLAYER_WORK *ew ) ;
static void pshl25_07_mov2( PLAYER_WORK *ew ) ;
static void pshl25_ers( PLAYER_WORK *ew ) ;

/* the cutter in the air's speeds, and the super combos by kicks' shot's, by strength */
static const Sint32 air_spd_tbl[3][2] = {
	{ 0x10000, -0x10000 },
	{ 0x14000, -0x14000 },
	{ 0x18000, -0x18000 }
} ;
static const Sint32 kick_spd_tbl[3][2] = {
	{ 0x10000, -0x10000 },
	{ 0x14000, -0x14000 },
	{ 0x18000, -0x18000 }
} ;

/****************************************************************/
/*			A shot of Kyosuke's set, by the move: the Cross		*/
/*			Cutter's are a pair, each the other's (unk_14)		*/
/****************************************************************/
PLAYER_WORK *pshl25_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	static void ( *pshl25_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_00_move,
		pshl25_01_move,
		pshl25_02_move,
		pshl25_03_move,
		pshl25_04_move,
		pshl25_05_move,
		pshl25_06_move,
		pshl25_07_move
	} ;
	PLAYER_WORK *ew2, *ew ;
#ifdef CVS2_REV2
	Uint8 *flag = &PL25_LW( w )->upper_flag ;
#endif

	if( !type ){
		if( ( ew2 = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
			ew2->jmp_addr = pshl25_set_tbl[type] ;
			ew2->master_add = w ;
			ew2->pl_no = w->pl_no ;
			ew2->pl_type = w->pl_type ;
			ew2->square_flag = 0 ;
			ew2->type = type ;
			ew2->type0 = 0 ;
			ew2->atck_level = w->atck_level ;
			ew2->master_id = w->master_id ;
			ew2->oricom_flag = w->oricom_flag ;
			ew2->dm_rate = w->dm_rate ;
			ew2->be_flag = 1 ;
#ifdef CVS2_REV2
			*flag = 1 ;
#else
			ew2->sjump_flag = 1 ;
#endif
			ew2->obj_prio = 2 ;
			w->pl_shl_cnt ++ ;
		}
		if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
			ew->jmp_addr = pshl25_set_tbl[type] ;
			ew->master_add = w ;
			ew->pl_no = w->pl_no ;
			ew->pl_type = w->pl_type ;
			ew->square_flag = 0 ;
			ew->type = type ;
			ew->type0 = 1 ;
			ew->atck_level = w->atck_level ;
			ew->master_id = w->master_id ;
			ew->oricom_flag = w->oricom_flag ;
			ew->dm_rate = w->dm_rate ;
			ew->be_flag = 1 ;
#ifndef CVS2_REV2
			ew->sjump_flag = 1 ;
#endif
			ew->obj_prio = 2 ;
			w->pl_shl_cnt ++ ;
#ifndef CVS2_REV2
			ew->ef_w = ew2 ;
			ew2->ef_w = ew ;
#endif
		}
		w->pl_shl_adrs = ew ;
		return ew ;
	}
	else if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl25_set_tbl[type] ;
		ew->master_add = w ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = no ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A Cross Cutter, by step; gone once his work is		*/
/*			another fighter's									*/
/*==============================================================*/
static void pshl25_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl25_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_00_int,
		pshl25_00_mov,
		pshl25_00_die,
		pshl25_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl25_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, smaller; up (type0 0) or down		*/
/*			(1), its speed and times by strength				*/
/*--------------------------------------------------------------*/
static void pshl25_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( !ew->type0 ) shell_char_set( ew, tbl, 32 ) ;
	else shell_char_set( ew, tbl, 40 ) ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 72.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 72.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.6f ;
	ew->scale.y *= 0.6f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x18000 ;
		ew->rate_y = 0x5a000 ;
		ew->rate_gy = -0x5600 ;
		ew->timer0 = 2 ;
		ew->timer1 = 8 ;
		break ;
	case 1 :
		ew->rate_x = 0x28000 ;
		ew->rate_y = 0x54000 ;
		ew->rate_gy = -0x5700 ;
		ew->timer0 = 4 ;
		ew->timer1 = 12 ;
		break ;
	case 2 :
		ew->rate_x = 0x38000 ;
		ew->rate_y = 0x48000 ;
		ew->rate_gy = -0x5800 ;
		ew->timer0 = 6 ;
		ew->timer1 = 14 ;
		break ;
	}
	ew->dir = 32 ;
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	if( ew->type0 ){
		ew->rate_y = -ew->rate_y ;
		ew->rate_gy = -ew->rate_gy ;
	}
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			By step, till it leaves the screen					*/
/*--------------------------------------------------------------*/
static void pshl25_00_mov( PLAYER_WORK *ew )
{
	static void ( *pshl25_00_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_00_mov0,
		pshl25_00_mov1,
		pshl25_00_mov2
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pshl25_00_mov_tbl[ew->routine_3]( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its arc, turning by its time; at the floor it goes	*/
/*			along it, unless the other of the pair is gone		*/
/*--------------------------------------------------------------*/
static void pshl25_00_mov0( PLAYER_WORK *ew )
{
	static Sint8 up_tbl[48] = {
		32, 32, 32, 32, 32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 34,
		35, 35, 35, 35, 36, 36, 36, 36, 36, 36, 36, 36, 37, 37, 37, 37,
		38, 38, 38, 38, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40
	} ;
	static Sint8 down_tbl[48] = {
		40, 40, 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38,
		37, 37, 37, 37, 36, 36, 36, 36, 36, 36, 36, 36, 35, 35, 35, 35,
		34, 34, 34, 34, 33, 33, 33, 33, 32, 32, 32, 32, 32, 32, 32, 32
	} ;
	PLAYER_WORK *w = ew->master_add ;
#ifdef CVS2_REV2
	PL25_LOCAL *lw = PL25_LW( w ) ;
#endif
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->timer1 >= 47 ) ew->timer1 = 46 ;
	if( !ew->type0 ){
		if( up_tbl[ew->timer1 ++] != ew->dir ){
			ew->dir = up_tbl[ew->timer1] ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
			shell_char_set( ew, tbl, ew->dir ) ;
		}
	}
	else if( down_tbl[ew->timer1 ++] != ew->dir ){
		ew->dir = down_tbl[ew->timer1] ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, ew->dir ) ;
	}
	if( !ew->type0 ){
		if( ew->xyz.y.w.h > w->land_pos + 64 ) return ;
		ew->routine_3 ++ ;
		ew->scale = w->scale ;
		ew->xyz.y.w.h = w->land_pos + ( Sint16 )( 64.0f * w->scale.y ) ;
		ew->rate_x = 0x70000 ;
		if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, ew->atck_level ) ;
	}
	else {
		if( ew->xyz.y.w.h < w->land_pos + 64 ) return ;
#ifdef CVS2_REV2
		if( !lw->upper_flag ){
#else
		if( !ew->ef_w->sjump_flag ){
#endif
			ew->routine_3 ++ ;
			ew->scale = w->scale ;
			ew->xyz.y.w.h = w->land_pos + ( Sint16 )( 64.0f * w->scale.y ) ;
			ew->rate_x = 0x70000 ;
			if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
			shell_char_set( ew, tbl, ew->atck_level ) ;
		}
		else {
			ew->in_screen = 0 ;
			ew->routine_0 = 2 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Along the floor for its time						*/
/*--------------------------------------------------------------*/
static void pshl25_00_mov1( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 6 ;
	}
}

/*--------------------------------------------------------------*/
/*			Shrinking to its end								*/
/*--------------------------------------------------------------*/
static void pshl25_00_mov2( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->scale.x -= 0.1f ;
	ew->scale.y -= 0.1f ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl25_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl25_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_00_die0,
		pshl25_00_die1,
		pshl25_00_die2
	} ;

	pshl25_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out: its burst where it hit, or it		*/
/*			shrinks on											*/
/*--------------------------------------------------------------*/
static void pshl25_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
#ifdef CVS2_REV2
	PL25_LOCAL *lw = PL25_LW( w ) ;
#endif
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
#ifdef CVS2_REV2
	if( !ew->type0 ) lw->upper_flag = 0 ;
#else
	ew->sjump_flag = 0 ;
#endif
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = NULL ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = NULL ;
	}
	if( ew->hit_flag ){
		ew->routine_1 = 2 ;
		ew->in_screen = 1 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, 22 ) ;
	}
	else {
		ew->timer0 = 4 ;
		ew->in_screen = 1 ;
		ew->xyz.x.l += ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			Shrinking for its time								*/
/*--------------------------------------------------------------*/
static void pshl25_00_die1( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	ew->scale.x -= 0.1f ;
	ew->scale.y -= 0.1f ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl25_00_die2( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The rising cutter, by step							*/
/*==============================================================*/
static void pshl25_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl25_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_01_int,
		pshl25_01_mov,
		pshl25_01_die,
		pshl25_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl25_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him by strength, at his feet					*/
/*--------------------------------------------------------------*/
static void pshl25_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	switch( ew->atck_level ){
	case 0 :
		ew->xyz.x.l = 0x400000 ;
		break ;
	case 1 :
		ew->xyz.x.l = 0x500000 ;
		break ;
	case 2 :
		ew->xyz.x.l = 0x600000 ;
		break ;
	}
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( ew->xyz.x.w.h * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( ew->xyz.x.w.h * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void pshl25_01_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl25_01_die( PLAYER_WORK *ew )
{
	static void ( *pshl25_01_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_01_die0,
		pshl25_01_die1
	} ;

	pshl25_01_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl25_01_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void pshl25_01_die1( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The cutter in the air, by step						*/
/*==============================================================*/
static void pshl25_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl25_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_02_int,
		pshl25_02_mov,
		pshl25_02_die,
		pshl25_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl25_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, down and on by strength						*/
/*--------------------------------------------------------------*/
static void pshl25_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rate_x = air_spd_tbl[ew->atck_level][0] ;
	ew->rate_y = air_spd_tbl[ew->atck_level][1] ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight till the floor, the screen's edge or		*/
/*			its animation's end									*/
/*--------------------------------------------------------------*/
static void pshl25_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( ew->xyz.y.w.h < w->land_pos ) ew->in_screen = 0 ;
	else if( !screen_lr_ck( ew ) ) ew->in_screen = 0 ;
	else {
		shell_char_move( ew ) ;
		if( ew->cg_end_flag >= 0 ) return ;
	}
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->routine_2 = 0 ;
	ew->routine_3 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl25_02_die( PLAYER_WORK *ew )
{
	static void ( *pshl25_02_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_02_die0,
		pshl25_02_die1
	} ;

	pshl25_02_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl25_02_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void pshl25_02_die1( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The level 3 super combo's first blow, by step		*/
/*==============================================================*/
static void pshl25_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl25_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_03_int,
		pshl25_03_mov,
		pshl25_03_die,
		pshl25_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl25_03_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Far behind the opponent, facing him					*/
/*--------------------------------------------------------------*/
static void pshl25_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	ew->shell_no_death = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = em->xyz.x.w.h - ( Sint16 )( 400.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = em->xyz.x.w.h + ( Sint16 )( 400.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 14 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ^ 1 ;
	ew->in_screen = 1 ;
	ew->timer0 = 26 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			By step												*/
/*--------------------------------------------------------------*/
static void pshl25_03_mov( PLAYER_WORK *ew )
{
	static void ( *pshl25_03_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_03_00,
		pshl25_03_01,
		pshl25_03_02,
		pshl25_03_03,
		pshl25_03_04
	} ;

	pshl25_03_mov_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			In from the screen's edge for its time				*/
/*--------------------------------------------------------------*/
static void pshl25_03_00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 0 ;
		ew->hit_flag = 0 ;
		shell_char_move( ew ) ;
	}
	else {
		ew->xyz.x.l = scroll_work.center_x.l ;
		if( w->chr_dir == 0 ) ew->xyz.x.l -= ( ew->timer0 << 20 ) + 0x900000 ;
		else ew->xyz.x.l += ( ew->timer0 << 20 ) + 0x900000 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its blow: the opponent it catches held before it	*/
/*--------------------------------------------------------------*/
static void pshl25_03_01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	shell_char_move( ew ) ;
	if( ew->hit_flag ){
		em->chr_dir = w->chr_dir ;
		w->dm_chr_dir_fix = 1 ;
	}
	if( !ew->code_ptr->atck_no ){
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
	}
	if( !ew->timer0 && ew->hit_flag ){
		em->xyz.x.l = ew->xyz.x.l ;
		ew->timer0 ++ ;
		if( ew->chr_dir ) em->xyz.x.w.h += ( Sint16 )( 64.0f * w->scale.x ) ;
		else em->xyz.x.w.h -= ( Sint16 )( 64.0f * w->scale.x ) ;
	}
	if( ew->cg_type ){
		ew->routine_3 ++ ;
		ew->rate_x = 0x10000 ;
		ew->timer0 = 3 ;
		ew->cg_type = 0 ;
		if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			On a little, three times							*/
/*--------------------------------------------------------------*/
static void pshl25_03_02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	if( !ew->code_ptr->atck_no ){
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
	}
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		if( -- ew->timer0 == 0 ){
			ew->routine_3 ++ ;
			ew->rate_x = 0x40000 ;
			if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
			shell_char_set( ew, tbl, 15 ) ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Back, till its animation ends						*/
/*--------------------------------------------------------------*/
static void pshl25_03_03( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
	if( !ew->code_ptr->atck_no ){
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 30 ;
		ew->rate_x = 0x80000 ;
		if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			Away for its time									*/
/*--------------------------------------------------------------*/
static void pshl25_03_04( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_3 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl25_03_die( PLAYER_WORK *ew )
{
	static void ( *pshl25_03_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_03_die0,
		pshl25_03_die1
	} ;

	pshl25_03_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl25_03_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void pshl25_03_die1( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The level 3 super combo's second blow, by step		*/
/*==============================================================*/
static void pshl25_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl25_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_04_int,
		pshl25_04_mov,
		pshl25_03_die,
		pshl25_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl25_04_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Far before the opponent, facing him					*/
/*--------------------------------------------------------------*/
static void pshl25_04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	ew->shell_no_death = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = em->xyz.x.w.h + ( Sint16 )( 384.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = em->xyz.x.w.h - ( Sint16 )( 384.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 13 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ^ 1 ;
	ew->in_screen = 1 ;
	ew->timer0 = 40 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			By step												*/
/*--------------------------------------------------------------*/
static void pshl25_04_mov( PLAYER_WORK *ew )
{
	static void ( *pshl25_04_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_04_00,
		pshl25_04_01,
		pshl25_04_02
	} ;

	pshl25_04_mov_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			In to the opponent for its time					*/
/*--------------------------------------------------------------*/
static void pshl25_04_00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 0 ;
		ew->hit_flag = 0 ;
		shell_char_move( ew ) ;
	}
	else {
		ew->xyz.x.w.h = em->xyz.x.w.h ;
		if( w->chr_dir == 0 ) ew->xyz.x.w.h += ( Sint16 )( ( ew->timer0 * 10 + 64 ) * w->scale.x ) ;
		else ew->xyz.x.w.h -= ( Sint16 )( ( ew->timer0 * 10 + 64 ) * w->scale.x ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its blows: the opponent it catches held before it,	*/
/*			itself moved at its frames							*/
/*--------------------------------------------------------------*/
static void pshl25_04_01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 pos_tbl[13] = { 0, 3, 4, 15, -15, -22, -19, -2, -11, -5, 26, 8, 16 } ;

	shell_char_move( ew ) ;
	if( ew->hit_flag ){
		em->chr_dir = w->chr_dir ^ 1 ;
		w->dm_chr_dir_fix = 1 ;
	}
	if( !ew->code_ptr->atck_no ){
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
	}
	if( !ew->timer0 && ew->hit_flag ){
		em->xyz.x.l = ew->xyz.x.l ;
		ew->timer0 ++ ;
		if( ew->chr_dir == 0 ) em->xyz.x.w.h += ( Sint16 )( 80.0f * w->scale.x ) ;
		else em->xyz.x.w.h -= ( Sint16 )( 80.0f * w->scale.x ) ;
	}
	if( ew->cg_prm ){
		if( ew->chr_dir == 0 ) ew->xyz.x.w.h += pos_tbl[ew->cg_prm] ;
		else ew->xyz.x.w.h -= pos_tbl[ew->cg_prm] ;
		ew->cg_prm = 0 ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 30 ;
		ew->rate_x = 0x80000 ;
		if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			Away for its time									*/
/*--------------------------------------------------------------*/
static void pshl25_04_02( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_3 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The super combo by punches' shot, by step			*/
/*==============================================================*/
static void pshl25_05_move( PLAYER_WORK *ew )
{
	static void ( *pshl25_05_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_05_int,
		pshl25_05_mov,
		pshl25_05_die,
		pshl25_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl25_05_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its vitality and time by strength		*/
/*--------------------------------------------------------------*/
static void pshl25_05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->atck_level * 2 + 3 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 9 ) ;
	switch( ew->atck_level ){
	case 0 :
		ew->xyz.x.l = 0x500000 ;
		ew->timer0 = 40 ;
		break ;
	case 1 :
		ew->xyz.x.l = 0x500000 ;
		ew->timer0 = 60 ;
		break ;
	case 2 :
		ew->xyz.x.l = 0x500000 ;
		ew->timer0 = 80 ;
		break ;
	}
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( ew->xyz.x.w.h * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( ew->xyz.x.w.h * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Held till its time ends or he lands, a pause		*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void pshl25_05_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 8 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, 1 ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ) goto end ;
	shell_char_move( ew ) ;
	if( -- ew->timer0 != 0 && w->jump_flag == 0 ) return ;
end :
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->routine_2 = 0 ;
	ew->routine_3 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl25_05_die( PLAYER_WORK *ew )
{
	static void ( *pshl25_05_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_05_die0,
		pshl25_05_die1
	} ;

	pshl25_05_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, and its end							*/
/*--------------------------------------------------------------*/
static void pshl25_05_die0( PLAYER_WORK *ew )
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
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 12 ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void pshl25_05_die1( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The super combos by kicks' shot, by step			*/
/*==============================================================*/
static void pshl25_06_move( PLAYER_WORK *ew )
{
	static void ( *pshl25_06_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_06_int,
		pshl25_06_mov,
		pshl25_06_die,
		pshl25_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl25_06_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, down and on by strength, with a vitality	*/
/*--------------------------------------------------------------*/
static void pshl25_06_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->atck_level + 3 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 16 ) ;
	ew->rate_x = kick_spd_tbl[ew->atck_level][0] ;
	ew->rate_y = kick_spd_tbl[ew->atck_level][1] ;
	ew->xyz = w->xyz ;
	if( !w->chr_dir ) ew->rate_x = -ew->rate_x ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight till the floor, the screen's edge or		*/
/*			its animation's end, a pause between its hits		*/
/*--------------------------------------------------------------*/
static void pshl25_06_mov( PLAYER_WORK *ew )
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
			pshl_tbl_set( ew, 1 ) ;
		}
		return ;
	}
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( ew->xyz.y.w.h < w->land_pos ) ew->in_screen = 0 ;
	else if( !screen_lr_ck( ew ) ) ew->in_screen = 0 ;
	else {
		shell_char_move( ew ) ;
		if( ew->cg_end_flag >= 0 ) return ;
	}
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->routine_2 = 0 ;
	ew->routine_3 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl25_06_die( PLAYER_WORK *ew )
{
	static void ( *pshl25_06_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_06_die0,
		pshl25_06_die1
	} ;

	pshl25_06_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl25_06_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void pshl25_06_die1( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			A cutter of the super combo of cutters, by step		*/
/*==============================================================*/
static void pshl25_07_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_07_int,
		pshl25_07_mov,
		pshl25_00_die,
		pshl25_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, smaller, fanned out by its number		*/
/*			(type0) among the four to six of its strength	*/
/*--------------------------------------------------------------*/
static void pshl25_07_int( PLAYER_WORK *ew )
{
	static Sint32 spd0_tbl[4][2] = {
		{ 0x60000, -0x6000 }, { 0x20000, -0x2000 }, { -0x20000, 0x2000 }, { -0x60000, 0x6000 }
	} ;
	static Sint32 spd1_tbl[5][2] = {
		{ 0x60000, -0x6000 }, { 0x30000, -0x3000 }, { 0, 0 }, { -0x30000, 0x3000 }, { -0x60000, 0x6000 }
	} ;
	static Sint32 spd2_tbl[6][2] = {
		{ 0x60000, -0x6000 }, { 0x40000, -0x4000 }, { 0x20000, -0x2000 },
		{ -0x20000, 0x2000 }, { -0x40000, 0x4000 }, { -0x60000, 0x6000 }
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 2 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.6f ;
	ew->scale.y *= 0.6f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_y = spd0_tbl[ew->type0][0] ;
		ew->rate_gy = spd0_tbl[ew->type0][1] ;
		ew->rate_x = 0x20000 ;
		break ;
	case 1 :
		ew->rate_y = spd1_tbl[ew->type0][0] ;
		ew->rate_gy = spd1_tbl[ew->type0][1] ;
		ew->rate_x = 0x30000 ;
		break ;
	case 2 :
		ew->rate_y = spd2_tbl[ew->type0][0] ;
		ew->rate_gy = spd2_tbl[ew->type0][1] ;
		ew->rate_x = 0x40000 ;
		break ;
	}
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 72.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 72.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->in_screen = 1 ;
	ew->timer0 = 31 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl25_07_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			By step, till it leaves the screen					*/
/*--------------------------------------------------------------*/
static void pshl25_07_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl25_07_mov0,
		pshl25_07_mov1,
		pshl25_07_mov2
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	tbl[ew->routine_3]( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its arc, turning by its time and its place in the	*/
/*			fan; along the floor after its time					*/
/*--------------------------------------------------------------*/
static void pshl25_07_mov0( PLAYER_WORK *ew )
{
	static Sint8 ang0_tbl[32] = {
		32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 35, 35, 36, 36, 36,
		36, 36, 36, 36, 37, 37, 38, 38, 39, 39, 39, 39, 38, 38, 37, 36
	} ;
	static Sint8 ang1_tbl[32] = {
		32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 35, 35, 36, 36, 36,
		36, 36, 36, 36, 37, 37, 38, 38, 39, 39, 39, 39, 38, 38, 37, 36
	} ;
	static Sint8 ang2_tbl[32] = {
		32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 35, 35, 36, 36, 36,
		36, 36, 36, 36, 37, 37, 38, 38, 39, 39, 39, 39, 38, 38, 37, 36
	} ;
	static Sint8 ang3_tbl[32] = {
		32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 35, 35, 36, 36, 36,
		36, 36, 36, 36, 37, 37, 38, 38, 39, 39, 39, 39, 38, 38, 37, 36
	} ;
	static Sint8 ang4_tbl[32] = {
		36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36,
		36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36
	} ;
	static Sint8 ang5_tbl[32] = {
		40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 37, 37, 36, 36, 36,
		36, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 33, 34, 34, 35, 36
	} ;
	static Sint8 ang6_tbl[32] = {
		40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 37, 37, 36, 36, 36,
		36, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 33, 34, 34, 35, 36
	} ;
	static Sint8 ang7_tbl[32] = {
		40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 37, 37, 36, 36, 36,
		36, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 33, 34, 34, 35, 36
	} ;
	static Sint8 ang8_tbl[32] = {
		40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 37, 37, 36, 36, 36,
		36, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 33, 34, 34, 35, 36
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( ew->timer1 >= 32 ) ew->timer1 = 31 ;
	switch( ew->atck_level ){
	case 0 :
		switch( ew->type0 ){
		case 0 :
			if( ang0_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang0_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 1 :
			if( ang3_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang3_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 2 :
			if( ang5_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang5_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 3 :
			if( ang8_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang8_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		}
		break ;
	case 1 :
		switch( ew->type0 ){
		case 0 :
			if( ang0_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang0_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 1 :
			if( ang2_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang2_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 2 :
			if( ang4_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang4_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 3 :
			if( ang6_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang6_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 4 :
			if( ang8_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang8_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		}
		break ;
	case 2 :
		switch( ew->type0 ){
		case 0 :
			if( ang0_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang0_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 1 :
			if( ang1_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang1_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 2 :
			if( ang3_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang3_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 3 :
			if( ang5_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang5_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 4 :
			if( ang7_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang7_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 5 :
			if( ang8_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang8_tbl[ew->timer1] ;
				shell_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		}
		break ;
	}
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->scale = w->scale ;
		ew->timer0 = 10 ;
		ew->xyz.y.w.h = w->land_pos + ( Sint16 )( 64.0f * w->scale.y ) ;
		ew->rate_x = 0x70000 ;
		if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, ew->atck_level + 19 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Along the floor for its time						*/
/*--------------------------------------------------------------*/
static void pshl25_07_mov1( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 6 ;
	}
}

/*--------------------------------------------------------------*/
/*			Shrinking to its end								*/
/*--------------------------------------------------------------*/
static void pshl25_07_mov2( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->scale.x -= 0.1f ;
	ew->scale.y -= 0.1f ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
static void pshl25_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

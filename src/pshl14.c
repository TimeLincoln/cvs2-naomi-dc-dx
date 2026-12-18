/* Mai's shots: the Ka Chou Sen's fan (0), the Ryuu En Bu's flame (1) and the EX move's (5),
   which go with her, the Kagerou no Mai's flames (2, 3 and 6), and a flame no move throws (4).
   A fan or a Kagerou flame beaten by a stronger shot (hit_flag) bounces back. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"
#include "pl14_def.h"

static void pshl14_move( PLAYER_WORK *ew ) ;
static void pshl14_00_move( PLAYER_WORK *ew ) ;
static void pshl14_00_int( PLAYER_WORK *ew ) ;
static void pshl14_00_mov( PLAYER_WORK *ew ) ;
static void pshl14_00_die( PLAYER_WORK *ew ) ;
static void pshl14_ers( PLAYER_WORK *ew ) ;
static void pshl14_04_move( PLAYER_WORK *ew ) ;
static void pshl14_04_int( PLAYER_WORK *ew ) ;
static void pshl14_04_mov( PLAYER_WORK *ew ) ;
static void pshl14_04_die( PLAYER_WORK *ew ) ;
static void pshl14_06_move( PLAYER_WORK *ew ) ;
static void pshl14_06_int( PLAYER_WORK *ew ) ;
static void pshl14_06_mov( PLAYER_WORK *ew ) ;
static void pshl14_06_die( PLAYER_WORK *ew ) ;
static void pshl14_08_move( PLAYER_WORK *ew ) ;
static void pshl14_08_int( PLAYER_WORK *ew ) ;
static void pshl14_08_mov( PLAYER_WORK *ew ) ;
static void pshl14_08_die( PLAYER_WORK *ew ) ;
static void pshl14_0a_move( PLAYER_WORK *ew ) ;
static void pshl14_0a_int( PLAYER_WORK *ew ) ;
static void pshl14_0a_mov( PLAYER_WORK *ew ) ;
static void pshl14_02_move( PLAYER_WORK *ew ) ;
static void pshl14_02_int( PLAYER_WORK *ew ) ;
static void pshl14_02_mov( PLAYER_WORK *ew ) ;
static void pshl14_02_die( PLAYER_WORK *ew ) ;
static void pshl14_0a_die( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Mai's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl14_00_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl14_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once her work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl14_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_00_move,
		pshl14_04_move,
		pshl14_06_move,
		pshl14_06_move,
		pshl14_0a_move,
		pshl14_02_move,
		pshl14_08_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl14_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Ka Chou Sen's fan, by step						*/
/*==============================================================*/
static void pshl14_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_00_int,
		pshl14_00_mov,
		pshl14_00_die,
		pshl14_ers
	} ;

	pshl14_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her hand, its speed by strength				*/
/*--------------------------------------------------------------*/
static void pshl14_00_int( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, ew->atck_level ) ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x30000 ;
		ew->rate_gx = 0 ;
		break ;
	case 1 :
		ew->rate_x = 0x40000 ;
		ew->rate_gx = 0 ;
		break ;
	case 2 :
		ew->rate_x = 0x50000 ;
		ew->rate_gx = 0 ;
		break ;
	}
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( w->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
	else {
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
	}
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 62.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->hit_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it falls to the floor or leaves	*/
/*			the screen											*/
/*--------------------------------------------------------------*/
static void pshl14_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_y += ew->rate_gy ;
	ew->xyz.y.l += ew->rate_y ;
	if( ew->xyz.y.w.h < w->land_pos || !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: bounced back up when beaten, else no		*/
/*			longer out											*/
/*--------------------------------------------------------------*/
static void pshl14_00_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->hit_flag ){
		ew->routine_0 = 1 ;
		ew->hit_flag = 0 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, 3 ) ;
		ew->rate_x = -0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x8000 ;
		if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	}
	else {
		if( ew->reflect_flag ){
			em->pl_shl_cnt -- ;
			if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
		}
		else {
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
		ew->routine_0 ++ ;
	}
}

/*--------------------------------------------------------------*/
static void pshl14_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/*==============================================================*/
/*			The Ryuu En Bu's flame, by step						*/
/*==============================================================*/
static void pshl14_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_04_int,
		pshl14_04_mov,
		pshl14_04_die,
		pshl14_ers
	} ;

	pshl14_04_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her place, twice her size						*/
/*--------------------------------------------------------------*/
static void pshl14_04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 4 ) ;
	ew->xyz = w->xyz ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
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
/*			With her, while her move goes on and its animation	*/
/*			lasts; still while she is stopped by a hit			*/
/*--------------------------------------------------------------*/
static void pshl14_04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->hs_timer2 ) return ;
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->routine_2 != 7 || w->pl_sp_kind != 2 || w->pl_damage_flag != 0 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl14_04_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}

/*==============================================================*/
/*			A Kagerou no Mai flame, by step						*/
/*==============================================================*/
static void pshl14_06_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_06_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_06_int,
		pshl14_06_mov,
		pshl14_06_die,
		pshl14_ers
	} ;

	pshl14_06_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its place and speed by which of her flames it is	*/
/*			(her unk_3c4); a trail that follows it				*/
/*--------------------------------------------------------------*/
static void pshl14_06_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL14_LOCAL *lw = PL14_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	if( ew->atck_level == 2 ){
		ew->damage_new = 1 ;
		ew->damage_old = ew->damage_new ;
	}
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( ew->type == 2 ) shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 10 ) ;
	if( lw->shot_no == 1 ){
		if( w->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
		ew->rate_x = 0x60000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 62.0f * w->scale.y ) ;
	}
	else if( lw->shot_no == 2 ){
		if( w->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
		ew->rate_x = 0x80000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 52.0f * w->scale.y ) ;
	}
	else {
		if( w->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
		ew->rate_x = 0xa0000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 24.0f * w->scale.y ) ;
	}
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !w->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->hit_flag = 0 ;
	ew->timer0 = 180 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	free14_ps_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it falls to the floor or leaves	*/
/*			the screen; a pause between its hits				*/
/*--------------------------------------------------------------*/
static void pshl14_06_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
		}
		else {
			if( -- ew->utimer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, 0 ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		ew->rate_y += ew->rate_gy ;
		ew->xyz.y.l += ew->rate_y ;
		if( ew->xyz.y.w.h < w->land_pos || !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: bounced back up when beaten, else no		*/
/*			longer out											*/
/*--------------------------------------------------------------*/
static void pshl14_06_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->hit_flag ){
		ew->routine_0 = 1 ;
		ew->hit_flag = 0 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, 3 ) ;
		ew->rate_x = -0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x8000 ;
		if( !ew->chr_dir ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
	else {
		if( ew->reflect_flag ){
			em->pl_shl_cnt -- ;
			if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
		}
		else {
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
		ew->routine_0 ++ ;
	}
}

/*==============================================================*/
/*			The last Kagerou flame at full strength, by step	*/
/*==============================================================*/
static void pshl14_08_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_08_int,
		pshl14_08_mov,
		pshl14_08_die,
		pshl14_ers
	} ;

	pshl14_08_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Low and fast, with a trail							*/
/*--------------------------------------------------------------*/
static void pshl14_08_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = 1 ;
	ew->damage_old = ew->damage_new ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 12 ) ;
	if( w->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
	ew->rate_x = 0xa0000 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 24.0f * w->scale.y ) ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !w->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->hit_flag = 0 ;
	ew->timer0 = 180 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	free14_ps_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			As the other Kagerou flames							*/
/*--------------------------------------------------------------*/
static void pshl14_08_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
		}
		else {
			if( -- ew->utimer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, 1 ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		ew->rate_y += ew->rate_gy ;
		ew->xyz.y.l += ew->rate_y ;
		if( ew->xyz.y.w.h < w->land_pos || !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl14_08_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->hit_flag ){
		ew->routine_0 = 1 ;
		ew->hit_flag = 0 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, 3 ) ;
		ew->rate_x = -0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x8000 ;
		if( !ew->chr_dir ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
	else {
		if( ew->reflect_flag ){
			em->pl_shl_cnt -- ;
			if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
		}
		else {
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
		ew->routine_0 ++ ;
	}
}

/*==============================================================*/
/*			A flame with her that no move throws, by step		*/
/*==============================================================*/
static void pshl14_0a_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_0a_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_0a_int,
		pshl14_0a_mov,
		pshl14_0a_die,
		pshl14_ers
	} ;

	pshl14_0a_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl14_0a_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 13 ) ;
	ew->xyz = w->xyz ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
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
/*			With her till her move ends or its animation does	*/
/*--------------------------------------------------------------*/
static void pshl14_0a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->xyz = w->xyz ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->pl_damage_flag != 0 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The EX Ryuu En Bu's flame, by step					*/
/*==============================================================*/
static void pshl14_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_02_int,
		pshl14_02_mov,
		pshl14_02_die,
		pshl14_ers
	} ;

	pshl14_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl14_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 5 ) ;
	ew->xyz = w->xyz ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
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
/*			With her, while her move (special 10) goes on		*/
/*--------------------------------------------------------------*/
static void pshl14_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->routine_2 != 7 || w->pl_sp_kind != 10 || w->pl_damage_flag != 0 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
static void pshl14_02_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}

/*--------------------------------------------------------------*/
static void pshl14_0a_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}

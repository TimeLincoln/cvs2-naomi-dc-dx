/* King's kicked shots: special move 0's (sp0), special move 5's two (sp5, sp5b) and super combo 9's
   two great ones (sc9, sc9b), these with a vitality and a pause between their hits. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl1d_00_move( PLAYER_WORK *ew ) ;
static void pshl1d_00_int( PLAYER_WORK *ew ) ;
static void pshl1d_00_mov( PLAYER_WORK *ew ) ;
static void pshl1d_01_move( PLAYER_WORK *ew ) ;
static void pshl1d_01_int( PLAYER_WORK *ew ) ;
static void pshl1d_02_move( PLAYER_WORK *ew ) ;
static void pshl1d_02_int( PLAYER_WORK *ew ) ;
static void pshl1d_02_mov( PLAYER_WORK *ew ) ;
static void pshl1d_03_move( PLAYER_WORK *ew ) ;
static void pshl1d_03_int( PLAYER_WORK *ew ) ;
static void pshl1d_04_move( PLAYER_WORK *ew ) ;
static void pshl1d_04_int( PLAYER_WORK *ew ) ;
static void pshl1d_04_mov( PLAYER_WORK *ew ) ;
static void pshl1d_00_die( PLAYER_WORK *ew ) ;
static void pshl1d_00_die0( PLAYER_WORK *ew ) ;
static void pshl1d_00_die1( PLAYER_WORK *ew ) ;
static void pshl1d_00_ers( PLAYER_WORK *ew ) ;

/* the speeds by strength, of special move 0's shot, of special move 5's two, and of super combo 9's
   two; super combo 9's shots' vitality */
static const Sint32 pshl1d_00_spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
static const Sint32 pshl1d_01_spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
static const Sint32 pshl1d_02_spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
static const Sint32 pshl1d_damage_tbl[3] = { 1, 2, 3 } ;

/****************************************************************/
/*			A shot of King's set, by the move					*/
/****************************************************************/
PLAYER_WORK *pshl1d_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl1d_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_00_move,
		pshl1d_01_move,
		pshl1d_03_move,
		pshl1d_02_move,
		pshl1d_04_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl1d_set_tbl[type] ;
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
/*			Special move 0's shot, by step; gone once her work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void pshl1d_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_00_int,
		pshl1d_00_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1d_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her foot, its picture by the shot and strength;	*/
/*			also the start of the others						*/
/*--------------------------------------------------------------*/
static void pshl1d_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pshl_tbl_set( ew, 3 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->type * 3 + ew->atck_level ) ;
	ew->rate_x = pshl1d_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 72.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 72.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 64.0f * w->scale.y ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time ends	*/
/*--------------------------------------------------------------*/
static void pshl1d_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			Special move 5's first shot, by step				*/
/*==============================================================*/
static void pshl1d_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_01_int,
		pshl1d_00_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1d_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl1d_01_int( PLAYER_WORK *ew )
{
	pshl1d_00_int( ew ) ;
	ew->rate_x = pshl1d_01_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
}

/*==============================================================*/
/*			Super combo 9's first shot, by step					*/
/*==============================================================*/
static void pshl1d_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_02_int,
		pshl1d_02_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1d_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Higher and further out, its vitality and box by		*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl1d_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pshl1d_00_int( ew ) ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 73.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 73.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 52.0f * w->scale.y ;
	ew->rate_x = pshl1d_02_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	ew->damage_new = pshl1d_damage_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Across, a pause between its hits					*/
/*--------------------------------------------------------------*/
static void pshl1d_02_mov( PLAYER_WORK *ew )
{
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
				pshl_tbl_set( ew, ew->atck_level ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
			return ;
		}
		shell_char_move( ew ) ;
		return ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 5's second shot, by step				*/
/*==============================================================*/
static void pshl1d_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_03_int,
		pshl1d_00_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1d_03_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its picture										*/
/*--------------------------------------------------------------*/
static void pshl1d_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	pshl1d_00_int( ew ) ;
	ew->rate_x = pshl1d_01_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
}

/*==============================================================*/
/*			Super combo 9's second shot, by step				*/
/*==============================================================*/
static void pshl1d_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_04_int,
		pshl1d_04_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1d_04_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Special move 5's second shot's picture; its			*/
/*			vitality and box by strength						*/
/*--------------------------------------------------------------*/
static void pshl1d_04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->type = 2 ;
	pshl1d_00_int( ew ) ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 73.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 73.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 52.0f * w->scale.y ;
	ew->rate_x = pshl1d_02_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	ew->damage_new = pshl1d_damage_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 9 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Across, a pause between its hits					*/
/*--------------------------------------------------------------*/
static void pshl1d_04_mov( PLAYER_WORK *ew )
{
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
				pshl_tbl_set( ew, ew->atck_level + 9 ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( !screen_lr_ck( ew ) ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
			return ;
		}
		if( ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
			return ;
		}
		shell_char_move( ew ) ;
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl1d_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl1d_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_00_die0,
		pshl1d_00_die1
	} ;

	pshl1d_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl1d_00_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 9 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl1d_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl1d_00_ers( PLAYER_WORK *ew )
{
	ew->no_hit_flag = 0 ;
	Push_hitck( ew ) ;
}

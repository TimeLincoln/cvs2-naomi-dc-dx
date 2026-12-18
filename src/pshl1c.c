/* Yuri's shots: super combo 7's great shot (sc7), growing as it goes; special move 0's, thrown
   down from her hop, with its burst on the floor (sp0, burst); special move 1's (sp1); and
   special move 2's blast at arm's length (sp2), held while her move goes on. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "ef_char.h"
#include "pl1c_def.h"

static void pshl1c_00_move( PLAYER_WORK *ew ) ;
static void pshl1c_00_int( PLAYER_WORK *ew ) ;
static void pshl1c_00_mov( PLAYER_WORK *ew ) ;
static void pshl1c_00_die( PLAYER_WORK *ew ) ;
static void pshl1c_00_die0( PLAYER_WORK *ew ) ;
static void pshl1c_00_die1( PLAYER_WORK *ew ) ;
static void pshl1c_01_int( PLAYER_WORK *ew ) ;
static void pshl1c_02_move( PLAYER_WORK *ew ) ;
static void pshl1c_02_mov( PLAYER_WORK *ew ) ;
static void pshl1c_02_die( PLAYER_WORK *ew ) ;
static void pshl1c_02_die0( PLAYER_WORK *ew ) ;
static void pshl1c_02_die1( PLAYER_WORK *ew ) ;
static void pshl1c_03_move( PLAYER_WORK *ew ) ;
static void pshl1c_03_int( PLAYER_WORK *ew ) ;
static void pshl1c_03_mov( PLAYER_WORK *ew ) ;
static void pshl1c_03_die( PLAYER_WORK *ew ) ;
static void pshl1c_04_move( PLAYER_WORK *ew ) ;
static void pshl1c_04_int( PLAYER_WORK *ew ) ;
static void pshl1c_04_mov( PLAYER_WORK *ew ) ;
static void pshl1c_05_move( PLAYER_WORK *ew ) ;
static void pshl1c_05_int( PLAYER_WORK *ew ) ;
static void pshl1c_05_mov( PLAYER_WORK *ew ) ;
static void pshl1c_die( PLAYER_WORK *ew ) ;
static void pshl1c_ers( PLAYER_WORK *ew ) ;

/* the speed across and up, the picture and the place from her, by the shot and strength */
static const Sint32 spd_tbl[15][2] = {
	{ 0x48000, 0 }, { 0x58000, 0 }, { 0x68000, 0 },
	{ 0x22800, -0x24800 }, { 0x2d400, -0x2ac00 }, { 0x38000, -0x31000 },
	{ 0x29000, 0 }, { 0x39000, 0 }, { 0x49000, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }
} ;
static const Sint32 ef_tbl[15] = {
	0, 1, 2,
	3, 4, 5,
	9, 10, 11,
	12, 13, 14,
	6, 7, 8
} ;
static const Sint16 pos_tbl[15][2] = {
	{ 80, 56 }, { 80, 56 }, { 80, 56 },
	{ 48, 72 }, { 48, 72 }, { 48, 72 },
	{ 72, 64 }, { 72, 64 }, { 72, 64 },
	{ 48, 80 }, { 48, 80 }, { 48, 80 },
	{ 48, 72 }, { 48, 72 }, { 48, 72 }
} ;

/****************************************************************/
/*			A shot of Yuri's set, by the move and strength		*/
/****************************************************************/
PLAYER_WORK *pshl1c_00_set( PLAYER_WORK *w, Uint8 no )
{
	static void ( *adrs1c_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_00_move,
		pshl1c_00_move,
		pshl1c_00_move,
		pshl1c_02_move,
		pshl1c_02_move,
		pshl1c_02_move,
		pshl1c_03_move,
		pshl1c_03_move,
		pshl1c_03_move,
		pshl1c_04_move,
		pshl1c_04_move,
		pshl1c_04_move,
		pshl1c_05_move,
		pshl1c_05_move,
		pshl1c_05_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = adrs1c_tbl[no] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = no ;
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
/*			Super combo 7's shot, by step; gone once her work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void pshl1c_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_00_int,
		pshl1c_00_mov,
		pshl1c_00_die,
		pshl1c_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1c_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her hands, small, its vitality by strength		*/
/*--------------------------------------------------------------*/
static void pshl1c_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->atck_level = w->atck_level ;
	ew->damage_new = ew->atck_level * 2 ;
	if( !ew->damage_new ) ew->damage_new = 1 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, w->atck_level ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - pos_tbl[ew->type][0] * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + pos_tbl[ew->type][0] * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + pos_tbl[ew->type][1] * w->scale.y ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.3f ;
	ew->scale.y *= 0.3f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 300 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Growing to her size as it goes; a pause between its	*/
/*			hits												*/
/*--------------------------------------------------------------*/
static void pshl1c_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->scale.x += 0.2f ;
	ew->scale.y += 0.2f ;
	if( ew->scale.x >= w->scale.x ) ew->scale = w->scale ;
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
				pshl_tbl_set( ew, ew->type ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( !screen_lr_ck( ew ) ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		else if( ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
		}
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl1c_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl1c_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_00_die0,
		pshl1c_00_die1
	} ;

	pshl1c_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst; a sound for	*/
/*			one beaten by another shot							*/
/*--------------------------------------------------------------*/
static void pshl1c_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->hit_flag == 1 && ew->damage_new < 0 ){
		ew->hit_flag = 0 ;
		CpSnd_cm_vo_Req( em, 2 ) ;
	}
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
	shell_char_set( ew, tbl, 15 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl1c_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her hands, its picture, speed and place by the	*/
/*			shot and strength; also the start of special moves	*/
/*			1's and 2's											*/
/*--------------------------------------------------------------*/
static void pshl1c_01_int( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, ef_tbl[ew->type] ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - pos_tbl[ew->type][0] * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + pos_tbl[ew->type][0] * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + pos_tbl[ew->type][1] * w->scale.y ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 300 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Special move 0's shot, by step						*/
/*==============================================================*/
static void pshl1c_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_01_int,
		pshl1c_02_mov,
		pshl1c_02_die,
		pshl1c_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1c_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Down till the floor, where its burst is set			*/
/*--------------------------------------------------------------*/
static void pshl1c_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( ew->xyz.y.w.h <= w->land_pos ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		sw = pshl1c_00_set( w, ew->atck_level + 12 ) ;
		if( sw ){
			sw->xyz = ew->xyz ;
			sw->atck_level = ew->atck_level ;
		}
		pl_setoff_sd( ew ) ;
		return ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl1c_02_die( PLAYER_WORK *ew )
{
	static void ( *pshl1c_02_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_02_die0,
		pshl1c_02_die1
	} ;

	pshl1c_02_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl1c_02_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 16 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl1c_02_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 1's shot, by step						*/
/*==============================================================*/
static void pshl1c_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_03_int,
		pshl1c_03_mov,
		pshl1c_03_die,
		pshl1c_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1c_03_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl1c_03_int( PLAYER_WORK *ew )
{
	pshl1c_01_int( ew ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
}

/*--------------------------------------------------------------*/
/*			Across till its animation or time ends, or she is	*/
/*			hit													*/
/*--------------------------------------------------------------*/
static void pshl1c_03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ew->xyz.x.l += ew->rate_x ;
	if( ew->cg_end_flag < 0 || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: on till its animation ends, then no longer	*/
/*			out													*/
/*--------------------------------------------------------------*/
static void pshl1c_03_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 || !ew->in_screen ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
		if( ew->reflect_flag ){
			em->pl_shl_cnt -- ;
			if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
		}
		else {
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
	}
}

/*==============================================================*/
/*			Special move 2's blast, by step						*/
/*==============================================================*/
static void pshl1c_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_04_int,
		pshl1c_04_mov,
		pshl1c_03_die,
		pshl1c_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1c_04_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held after its animation for a time by strength		*/
/*--------------------------------------------------------------*/
static void pshl1c_04_int( PLAYER_WORK *ew )
{
	pshl1c_01_int( ew ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->timer0 = ew->atck_level + 1 ;
}

/*--------------------------------------------------------------*/
/*			While her move (special 7, move 2) goes on, then	*/
/*			for its time										*/
/*--------------------------------------------------------------*/
static void pshl1c_04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->cg_end_flag < 0 ){
		if( -- ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
	}
	else if( w->routine_2 != 7 || w->pl_sp_kind != 2 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 0's burst on the floor, by step		*/
/*==============================================================*/
static void pshl1c_05_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_05_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_05_int,
		pshl1c_05_mov,
		pshl1c_die,
		pshl1c_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1c_05_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Where its shot came down							*/
/*--------------------------------------------------------------*/
static void pshl1c_05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = 0 ;
	ew->damage_old = 0 ;
	pshl_tbl_set( ew, 3 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, w->atck_level + 6 ) ;
	ew->rate_x = 0 ;
	ew->rate_y = 0 ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 300 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void pshl1c_05_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl1c_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
}

/*--------------------------------------------------------------*/
static void pshl1c_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

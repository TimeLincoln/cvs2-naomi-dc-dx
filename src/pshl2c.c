/* Yun's shots: the kick super combo's, thrown ahead to fall and kick off the floor, the level 3
   dive's throw, kept beyond the one he holds, and the stamping palm's, kept on him in the move. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "ef_char.h"

static void pshl2c_move( PLAYER_WORK *ew ) ;
static void pshl2c_00_move( PLAYER_WORK *ew ) ;
static void pshl2c_00_int( PLAYER_WORK *ew ) ;
static void pshl2c_00_mov( PLAYER_WORK *ew ) ;
static void pshl2c_000( PLAYER_WORK *ew ) ;
static void pshl2c_001( PLAYER_WORK *ew ) ;
static void pshl2c_002( PLAYER_WORK *ew ) ;
static void pshl2c_003( PLAYER_WORK *ew ) ;
static void pshl2c_004( PLAYER_WORK *ew ) ;
static void pshl2c_005( PLAYER_WORK *ew ) ;
static void pshl2c_00_die( PLAYER_WORK *ew ) ;
static void pshl2c_00_die0( PLAYER_WORK *ew ) ;
static void pshl2c_00_die1( PLAYER_WORK *ew ) ;
static void pshl2c_01_move( PLAYER_WORK *ew ) ;
static void pshl2c_01_int( PLAYER_WORK *ew ) ;
static void pshl2c_01_mov( PLAYER_WORK *ew ) ;
static void pshl2c_100( PLAYER_WORK *ew ) ;
static void pshl2c_101( PLAYER_WORK *ew ) ;
static void pshl2c_102( PLAYER_WORK *ew ) ;
static void pshl2c_01_die( PLAYER_WORK *ew ) ;
static void pshl2c_01_die0( PLAYER_WORK *ew ) ;
static void pshl2c_01_die1( PLAYER_WORK *ew ) ;
static void pshl2c_02_move( PLAYER_WORK *ew ) ;
static void pshl2c_02_int( PLAYER_WORK *ew ) ;
static void pshl2c_02_mov( PLAYER_WORK *ew ) ;
static void pshl2c_200( PLAYER_WORK *ew ) ;
static void pshl2c_201( PLAYER_WORK *ew ) ;
static void pshl2c_02_die( PLAYER_WORK *ew ) ;
static void pshl2c_ers( PLAYER_WORK *ew ) ;
static void pshl2c_char_set( PLAYER_WORK *ew, Uint32 no ) ;
static void pshl2c_char_set2( PLAYER_WORK *ew ) ;
static void pshl2c_se_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Yun's set, by its type, one more of his	*/
/*			out (shot_out_cnt); the last set is his shot_w			*/
/****************************************************************/
PLAYER_WORK *pshl2c_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl2c_move ;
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
		ew->obj_prio = w->obj_prio ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type									*/
/*==============================================================*/
static void pshl2c_move( PLAYER_WORK *ew )
{
	static void ( *pshl2c_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_00_move,
		pshl2c_01_move,
		pshl2c_02_move
	} ;

	pshl2c_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The kick super combo's, by step; gone once his work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void pshl2c_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl2c_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_00_int,
		pshl2c_00_mov,
		pshl2c_00_die,
		pshl2c_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl2c_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Ahead of him by his strength and 208 up, thrown		*/
/*			back and down										*/
/*--------------------------------------------------------------*/
static void pshl2c_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	int calc_pos ;

	ew->routine_0 ++ ;
	ew->routine_3 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->shell_no_death = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	ew->hit_flag = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	switch( w->atck_level ){
	case 0:
		calc_pos = 160 ;
		break ;
	case 1:
		calc_pos = 128 ;
		break ;
	case 2:
		calc_pos = 96 ;
		break ;
	}
	if( !w->chr_dir ){
		ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( calc_pos * w->scale.x ) ;
		ew->rate_x = -0x80000 ;
	}
	else {
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( calc_pos * w->scale.x ) ;
		ew->rate_x = 0x80000 ;
	}
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( w->scale.y + 208.0f ) ;
	ew->rate_y = -0x90000 ;
	ew->rate_gy = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 0 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->hit_flag = 0 ;
	ew->timer1 = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			On, by step, out while he is						*/
/*==============================================================*/
static void pshl2c_00_mov( PLAYER_WORK *ew )
{
	static void ( *pshl2c_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_000,
		pshl2c_001,
		pshl2c_002,
		pshl2c_003,
		pshl2c_004,
		pshl2c_005
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->in_screen = w->in_screen ;
	pshl2c_00_jmp_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Falling till his floor; there kicking off on, or on	*/
/*			him in his move (2) when it has hit; thrown up and	*/
/*			back once he is hit (pl_damage_flag)					*/
/*--------------------------------------------------------------*/
static void pshl2c_000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	if( !ew->hit_flag ) ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( w->pl_damage_flag ){
		ew->routine_3 = 4 ;
		ew->rate_x = 0x60000 ;
		ew->rate_y = 0x80000 ;
		ew->rate_gy = -0x6000 ;
		if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
		pshl2c_char_set( ew, 3 ) ;
		return ;
	}
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		if( ew->hit_flag == 1 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 ){
			ew->routine_3 = 3 ;
			ew->no_hit_flag = 0 ;
			ew->hit_flag = 0 ;
			ew->be_flag = 1 ;
			pshl2c_char_set( ew, ew->atck_level + 8 ) ;
		}
		else {
			ew->routine_3 ++ ;
			pshl2c_char_set( ew, 2 ) ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Kicking off the floor: back the way it came			*/
/*--------------------------------------------------------------*/
static void pshl2c_001( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_type ){
		ew->routine_3 ++ ;
		ew->rate_x = -ew->rate_x ;
		ew->rate_y = -ew->rate_y ;
		ew->timer0 = 30 ;
	}
}

/*--------------------------------------------------------------*/
/*			Off for 30 frames									*/
/*--------------------------------------------------------------*/
static void pshl2c_002( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_3 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Kicking on him, at half its speed, a sound every	*/
/*			second hit; then off up								*/
/*--------------------------------------------------------------*/
static void pshl2c_003( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_prm ){
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
		ew->xyz.x.l += ew->rate_x / 2 ;
		if( ew->hit_flag ){
			ew->hit_flag = 0 ;
			if( ew->timer1 == 0 ) CpSnd_wk_vo_Req( ew, 41 ) ;
			ew->timer1 ^= 1 ;
		}
	}
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		if( ew->hit_flag != 1 ){
			ew->routine_3 = 1 ;
			pshl2c_char_set( ew, 2 ) ;
		}
	}
	if( ew->cg_type ){
		ew->routine_3 = 2 ;
		ew->rate_y = -ew->rate_y ;
		ew->timer0 = 30 ;
		if( screen_lr_ck( ew ) ) CpSnd_wk_vo_Req( ew, 22 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Thrown up, falling till his floor					*/
/*--------------------------------------------------------------*/
static void pshl2c_004( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->no_hit_flag = 0 ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl2c_char_set( ew, 4 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl2c_005( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_3 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl2c_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl2c_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_00_die0,
		pshl2c_00_die1
	} ;

	pshl2c_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl2c_00_die0( PLAYER_WORK *ew )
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
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl2c_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The dive's throw, by step; gone once his work is	*/
/*			another fighter's									*/
/*==============================================================*/
static void pshl2c_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl2c_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_01_int,
		pshl2c_01_mov,
		pshl2c_01_die,
		pshl2c_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl2c_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			256 behind him and 208 up, falling forward			*/
/*--------------------------------------------------------------*/
static void pshl2c_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_3 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->shell_no_death = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	ew->hit_flag = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->dir = 0 ;
	ew->timer1 = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 5 ) ;
	pshl2c_se_set( ew ) ;
	if( !w->chr_dir ){
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 256.0f ) ;
		ew->rate_x = 0x40000 ;
	}
	else {
		ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 256.0f ) ;
		ew->rate_x = -0x40000 ;
	}
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( w->scale.y + 208.0f ) ;
	ew->rate_y = -0x80000 ;
	ew->rate_gy = 0 ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			On, by step, out while he is						*/
/*==============================================================*/
static void pshl2c_01_mov( PLAYER_WORK *ew )
{
	static void ( *pshl2c_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_100,
		pshl2c_101,
		pshl2c_102
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->in_screen = w->in_screen ;
	pshl2c_01_jmp_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Falling till his floor								*/
/*--------------------------------------------------------------*/
static void pshl2c_100( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->no_hit_flag = 0 ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl2c_char_set2( ew ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Beyond the one he holds, in the pictures his frames	*/
/*			name; off up when they stop							*/
/*--------------------------------------------------------------*/
static void pshl2c_101( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !w->cg_prm ){
		ew->routine_3 ++ ;
		ew->timer0 = 30 ;
		ew->rate_x = 0x40000 ;
		ew->rate_y = 0x80000 ;
		ew->rate_gy = 0 ;
		if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
		pshl2c_char_set( ew, 80 ) ;
		if( screen_lr_ck( ew ) ) CpSnd_wk_vo_Req( ew, 21 ) ;
		return ;
	}
	pshl2c_char_set2( ew ) ;
	if( ew->code_ptr->atck_no == 0 ){
		ew->no_hit_flag = 0 ;
		ew->be_flag = 1 ;
	}
	pshl2c_se_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Off for 30 frames									*/
/*--------------------------------------------------------------*/
static void pshl2c_102( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	pshl2c_se_set( ew ) ;
	if( !ew->cg_type ){
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
	}
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_3 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl2c_01_die( PLAYER_WORK *ew )
{
	static void ( *pshl2c_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_01_die0,
		pshl2c_01_die1
	} ;

	pshl2c_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl2c_01_die0( PLAYER_WORK *ew )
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
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl2c_01_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The stamping palm's, by step; gone once his work is	*/
/*			another fighter's									*/
/*==============================================================*/
static void pshl2c_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl2c_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_02_int,
		pshl2c_02_mov,
		pshl2c_02_die,
		pshl2c_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl2c_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his place, and on at once						*/
/*--------------------------------------------------------------*/
static void pshl2c_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->hit_flag = 0 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	ew->be_flag = 2 ;
	ew->dir = 0 ;
	ew->timer1 = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 11 ) ;
	ew->xyz = w->xyz ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = 1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl2c_02_mov( ew ) ;
}

/*==============================================================*/
/*			On, by step											*/
/*==============================================================*/
static void pshl2c_02_mov( register PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2c_200,
		pshl2c_201,
		pshl2c_201,
		pshl2c_201
	} ;

	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			On him while he is in the palm (his move 7) and its	*/
/*			frames say (cg_type, its be_flag)					*/
/*--------------------------------------------------------------*/
static void pshl2c_200( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( !w->cg_type ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	ew->be_flag = w->cg_type ;
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
static void pshl2c_201( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	ew->routine_0 = 2 ;
	ew->be_flag = 2 ;
}

/*==============================================================*/
/*			Its hit: no longer out								*/
/*==============================================================*/
static void pshl2c_02_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
	w->pl_shl_cnt -- ;
	w->pl_shl_adrs = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl2c_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/*--------------------------------------------------------------*/
/*			A picture of his shots' set							*/
/*--------------------------------------------------------------*/
static void pshl2c_char_set( PLAYER_WORK *ew, Uint32 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, no ) ;
}

/*--------------------------------------------------------------*/
/*			The throw's: as far beyond the one he holds as he	*/
/*			is before, in the picture his frame names (cg_prm)	*/
/*--------------------------------------------------------------*/
static void pshl2c_char_set2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( w->cg_prm != 0 ){
		if( ew->dir != w->cg_prm ){
			shell_char_set( ew, tbl, w->cg_prm ) ;
			ew->dir = w->cg_prm ;
		}
	}
	else ew->dir = 0 ;
	x = w->xyz.x.w.h - em->xyz.x.w.h ;
	ew->xyz.x.w.h = em->xyz.x.w.h - x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

/*--------------------------------------------------------------*/
/*			The throw's sounds, one of the shared ones by the	*/
/*			one he holds, as its frames name them (1 to 8)		*/
/*--------------------------------------------------------------*/
static void pshl2c_se_set( PLAYER_WORK *ew )
{
	static Sint8 pshl2c_se_tbl[8] = { 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3f, 0x54 } ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 no = ew->code_ptr->catch_se ;

	if( no > 8 ) return ;
	if( no != 0 ){
		if( ew->timer1 != no ){
			ew->timer1 = no ;
			no -- ;
			CpSnd_cm_vo_Req( em, pshl2c_se_tbl[no] ) ;
		}
	}
	else ew->timer1 = 0 ;
}

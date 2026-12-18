/* Athena's shots: the Psycho Ball (0), the Psycho Reflector (1), the two balls circling her in her
   super combo of balls (2, 3) and the balls shot off during it (4). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"
#include "pl26_def.h"

static void pshl26_move( PLAYER_WORK *ew ) ;
static void pshl26_00_move( PLAYER_WORK *ew ) ;
static void pshl26_00_int( PLAYER_WORK *ew ) ;
static void pshl26_00_mov( PLAYER_WORK *ew ) ;
static void pshl26_00_die( PLAYER_WORK *ew ) ;
static void pshl26_00_die0( PLAYER_WORK *ew ) ;
static void pshl26_00_die1( PLAYER_WORK *ew ) ;
static void pshl26_01_move( PLAYER_WORK *ew ) ;
static void pshl26_01_int( PLAYER_WORK *ew ) ;
static void pshl26_01_mov( PLAYER_WORK *ew ) ;
static void pshl26_01_die( PLAYER_WORK *ew ) ;
static void pshl26_01_die0( PLAYER_WORK *ew ) ;
static void pshl26_01_die1( PLAYER_WORK *ew ) ;
static void pshl26_02_move( PLAYER_WORK *ew ) ;
static void pshl26_02_int( PLAYER_WORK *ew ) ;
static void pshl26_02_mov( PLAYER_WORK *ew ) ;
static void pshl26_02_mov0( PLAYER_WORK *ew ) ;
static void pshl26_02_mov1( PLAYER_WORK *ew ) ;
static void pshl26_02_mov2( PLAYER_WORK *ew ) ;
static void pshl26_02_die( PLAYER_WORK *ew ) ;
static void pshl26_02_die0( PLAYER_WORK *ew ) ;
static void pshl26_02_die1( PLAYER_WORK *ew ) ;
static void pshl26_04_move( PLAYER_WORK *ew ) ;
static void pshl26_04_int( PLAYER_WORK *ew ) ;
static void pshl26_04_pos( PLAYER_WORK *ew ) ;
static void pshl26_04_mov( PLAYER_WORK *ew ) ;
static void pshl26_04_mov0( PLAYER_WORK *ew ) ;
static void pshl26_04_mov1( PLAYER_WORK *ew ) ;
static void pshl26_04_mov2( PLAYER_WORK *ew ) ;
static void pshl26_04_die( PLAYER_WORK *ew ) ;
static void pshl26_04_die0( PLAYER_WORK *ew ) ;
static void pshl26_04_die1( PLAYER_WORK *ew ) ;
static void pshl26_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Athena's set, by its type; her unk_14		*/
/*			while it is out										*/
/****************************************************************/
PLAYER_WORK *pshl26_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl26_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->be_flag = 1 ;
		w->ef_w = ew ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type									*/
/*==============================================================*/
static void pshl26_move( PLAYER_WORK *ew )
{
	static void ( *pshl26_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_00_move,
		pshl26_01_move,
		pshl26_02_move,
		pshl26_02_move,
		pshl26_04_move
	} ;

	pshl26_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Psycho Ball, by step; gone once her work is		*/
/*			another fighter's									*/
/*==============================================================*/
static void pshl26_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl26_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_00_int,
		pshl26_00_mov,
		pshl26_00_die,
		pshl26_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl26_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her, its speed by strength					*/
/*--------------------------------------------------------------*/
static void pshl26_00_int( PLAYER_WORK *ew )
{
	static const Sint32 pshl26_00_spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_x = pshl26_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 36.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 36.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 52.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up; a pause between its hits						*/
/*--------------------------------------------------------------*/
static void pshl26_00_mov( PLAYER_WORK *ew )
{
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
			pshl_tbl_set( ew, ew->type ) ;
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
	}
	shell_char_move( ew ) ;
	if( !ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl26_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl26_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_00_die0,
		pshl26_00_die1
	} ;

	pshl26_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, its burst							*/
/*--------------------------------------------------------------*/
static void pshl26_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->draw_type |= OBJ_TRNSL ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = NULL ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = NULL ;
	}
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 12 ) ;
	if( ew == w->ef_w ) w->ef_w = NULL ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl26_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Psycho Reflector, by step; gone once her work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void pshl26_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl26_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_01_int,
		pshl26_01_mov,
		pshl26_01_die,
		pshl26_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl26_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her, sending shots back, its hits by her		*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl26_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = -1 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->atck_level + 1 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, w->atck_level + 3 ) ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 54.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 54.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 60.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 30 ;
	ew->timer1 = w->atck_level + 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Before her for its time, drawn over her; a pause	*/
/*			between its hits, gone after its last				*/
/*--------------------------------------------------------------*/
static void pshl26_01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 4 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->utimer == 0 ){
			if( -- ew->timer1 ) ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			if( !ew->damage_new ) ew->damage_new = 1 ;
			pshl_tbl_set( ew, 1 ) ;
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
		ew->be_flag = 2 ;
	}
	if( w->pl_damage_flag ){
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl26_01_die( PLAYER_WORK *ew )
{
	static void ( *pshl26_01_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_01_die0,
		pshl26_01_die1
	} ;

	pshl26_01_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, half see-through						*/
/*--------------------------------------------------------------*/
static void pshl26_01_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	ew->draw_type |= OBJ_TRNSL ;
	ew->timer0 = 10 ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = NULL ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = NULL ;
	}
	ew->col.a = 0.5f ;
	if( ew == w->ef_w ) w->ef_w = NULL ;
}

/*--------------------------------------------------------------*/
/*			Shrinking for its time								*/
/*--------------------------------------------------------------*/
static void pshl26_01_die1( PLAYER_WORK *ew )
{
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ew->scale.x -= 0.1f ;
	ew->scale.y -= 0.1f ;
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			A ball of the super combo, by step; gone once her	*/
/*			work is another fighter's							*/
/*==============================================================*/
static void pshl26_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl26_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_02_int,
		pshl26_02_mov,
		pshl26_02_die,
		pshl26_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl26_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her, kept in her work: the first (type 2) on her	*/
/*			side, the second facing back						*/
/*--------------------------------------------------------------*/
static void pshl26_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL26_LOCAL *lw = PL26_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	switch( ew->type ){
	case 2 :
		lw->ball1_w = ew ;
		break ;
	default :
		lw->ball2_w = ew ;
	}
	ew->be_flag = 1 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = 3 ;
	ew->damage_old = ew->damage_new ;
	if( !ew->oricom_flag ) pshl_tbl_set( ew, 2 ) ;
	else pshl_tbl_set( ew, 4 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( ew->type == 2 ) shell_char_set( ew, tbl, w->atck_level + 6 ) ;
	else shell_char_set( ew, tbl, w->atck_level + 13 ) ;
	/* at her x on either side */
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h ;
	else ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	if( ew->type == 3 ) ew->chr_dir ^= 1 ;
	ew->timer0 = 36 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = ( w->atck_level + 3 ) * 32 ;	/* its time, by her strength */
	ew->timer1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			By step, while her super combo goes on				*/
/*--------------------------------------------------------------*/
static void pshl26_02_mov( PLAYER_WORK *ew )
{
	static void ( *pshl26_02_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_02_mov0,
		pshl26_02_mov1,
		pshl26_02_mov2
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		ew->routine_0 = 1 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->damage_new = 3 ;
		ew->damage_old = 3 ;
		if( !ew->oricom_flag ) pshl_tbl_set( ew, 2 ) ;
		else pshl_tbl_set( ew, 4 ) ;
		return ;
	}
	pshl26_02_mov_tbl[ew->routine_3]( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		return ;
	}
	if( w->pl_damage_flag || w->pl_sp_kind != 6 || w->routine_3 < 2 ){
		ew->be_flag = 2 ;
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		pshl26_02_die( ew ) ;
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Circling her by her timer1, till her time is up or	*/
/*			she shoots it (dir)									*/
/*--------------------------------------------------------------*/
static void pshl26_02_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Uint8 time ;

	/* both balls start at her x */
	if( ew->type == 2 ) ew->xyz.x.l = w->xyz.x.l ;
	else ew->xyz.x.l = w->xyz.x.l ;
	ew->xyz.y.l = w->xyz.y.l + ( Sint32 )( w->scale.y * 0x400000 ) ;
	if( ew->type == 2 ) ew->xyz.x.l -= get_sin( w->timer1 ) * 64 ;
	else ew->xyz.x.l += get_sin( w->timer1 ) * 64 ;
	ew->xyz.y.l += get_sin( w->timer1 ) * 64 ;
	if( w->timer1 == 0 ){
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
	}
	if( w->dir ){
		time = 8 ;
		ew->routine_3 = 2 ;
		ew->rate_x = ( w->xyz.x.l - ew->xyz.x.l ) / time ;
		ew->rate_y = ( Sint32 )( ( w->xyz.y.l + w->scale.y * 0x800000 - ew->xyz.y.l ) / time ) ;
		ew->rate_gx = 0 ;
		ew->rate_gy = 0 ;
		ew->timer0 = time ;
	}
	else if( -- ew->timer0 == 0 || w->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 36 ;
		ew->timer1 = 0 ;
		ew->utimer = 0 ;
		ew->be_flag = 2 ;
		ew->no_hit_flag = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its time over: spiralling out, till its time ends	*/
/*			or she shoots it									*/
/*--------------------------------------------------------------*/
static void pshl26_02_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Uint8 time ;

	if( ew->type == 2 ){
		ew->xyz.x.w.h -= get_cos( ew->timer1 ) * ew->utimer ;
		ew->xyz.y.w.h -= get_sin( ew->timer1 ) * ew->utimer ;
	}
	else {
		ew->xyz.x.w.h += get_cos( ew->timer1 ) * ew->utimer ;
		ew->xyz.y.w.h += get_sin( ew->timer1 ) * ew->utimer ;
	}
	if( w->dir ){
		time = 8 ;
		ew->routine_3 = 2 ;
		ew->rate_x = ( w->xyz.x.l - ew->xyz.x.l ) / time ;
		ew->rate_y = ( Sint32 )( ( w->xyz.y.l + w->scale.y * 0x800000 - ew->xyz.y.l ) / time ) ;
		ew->rate_gx = 0 ;
		ew->rate_gy = 0 ;
		ew->timer0 = time ;
	}
	else {
		ew->timer1 += 0x1000 ;
		ew->utimer ++ ;
		if( -- ew->timer0 == 0 ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
			ew->in_screen = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Shot: to her, for its time							*/
/*--------------------------------------------------------------*/
static void pshl26_02_mov2( PLAYER_WORK *ew )
{
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl26_02_die( PLAYER_WORK *ew )
{
	static void ( *pshl26_02_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_02_die0,
		pshl26_02_die1
	} ;

	pshl26_02_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, nor kept in her work					*/
/*--------------------------------------------------------------*/
static void pshl26_02_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL26_LOCAL *lw = PL26_LW( w ) ;

	ew->in_screen = 0 ;
	ew->routine_1 ++ ;
	ew->timer0 = 1 ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = NULL ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = NULL ;
	}
	if( ew == w->ef_w ) w->ef_w = NULL ;
	if( ew->type == 2 ) lw->ball1_w = NULL ;
	else lw->ball2_w = NULL ;
}

/*--------------------------------------------------------------*/
/*			A frame on, then gone								*/
/*--------------------------------------------------------------*/
static void pshl26_02_die1( PLAYER_WORK *ew )
{
	if( -- ew->timer0 == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			A ball shot off in the super combo, by step; gone	*/
/*			once her work is another fighter's					*/
/*==============================================================*/
static void pshl26_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl26_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_04_int,
		pshl26_04_mov,
		pshl26_04_die,
		pshl26_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl26_04_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her hand, its hits by strength; on the ground or	*/
/*			in the air as she is								*/
/*--------------------------------------------------------------*/
static void pshl26_04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->atck_level + 1 ;
	ew->damage_old = ew->damage_new ;
	ew->shell_no_death = 1 ;
	if( !ew->oricom_flag ) pshl_tbl_set( ew, 3 ) ;
	else pshl_tbl_set( ew, 5 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, w->atck_level + 9 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->timer0 = w->timer1 ;
	ew->type0 = w->jump_flag ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl26_04_pos( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her hand: the place her frame's cg_prm picks		*/
/*--------------------------------------------------------------*/
static void pshl26_04_pos( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[6][2] = {
		{ 0, 128 },
		{ -8, 104 },
		{ -48, 52 },
		{ 0, 136 },
		{ -4, 114 },
		{ -40, 82 }
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( pos_tbl[w->cg_prm][0] * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( pos_tbl[w->cg_prm][0] * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( pos_tbl[w->cg_prm][1] * w->scale.y ) ;
}

/*--------------------------------------------------------------*/
/*			By step, till it leaves the screen; gone if she is	*/
/*			hit before it is shot; a pause between its hits		*/
/*--------------------------------------------------------------*/
static void pshl26_04_mov( PLAYER_WORK *ew )
{
	static void ( *pshl26_04_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_04_mov0,
		pshl26_04_mov1,
		pshl26_04_mov2
	} ;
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
			if( !ew->oricom_flag ) pshl_tbl_set( ew, 3 ) ;
			else pshl_tbl_set( ew, 5 ) ;
		}
		return ;
	}
	pshl26_04_mov_tbl[ew->dir]( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		return ;
	}
	if( w->pl_damage_flag && !ew->dir ){
		ew->be_flag = 2 ;
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		pshl26_04_die( ew ) ;
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at her hand till her frame shoots it			*/
/*			(cg_type not 119): ahead, or down from the air		*/
/*--------------------------------------------------------------*/
static void pshl26_04_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pshl26_04_pos( ew ) ;
	if( ew->no_hit_flag && ew->damage_old ){
		ew->damage_old -- ;
		ew->no_hit_flag = 0 ;
	}
	if( w->cg_type != 119 ){
		ew->dir ++ ;
		ew->timer1 = 32 ;
		ew->shell_no_death = 0 ;
		ew->no_hit_flag = 0 ;
		ew->be_flag = 1 ;
		if( w->jump_flag ){
			w->chr_dir == 0 ? ( ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( -40.0f * w->scale.x ) ) : ( ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( +40.0f * w->scale.x ) ) ;
			ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 82.0f * w->scale.y ) ;
		}
		else {
			w->chr_dir == 0 ? ( ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( -56.0f * w->scale.x ) ) : ( ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( +56.0f * w->scale.x ) ) ;
			ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 52.0f * w->scale.y ) ;
		}
		if( !ew->type0 ){
			ew->rate_x = 0x50000 ;
			ew->rate_y = 0 ;
			ew->rate_gx = 0 ;
			ew->rate_gy = 0 ;
		}
		else {
			ew->rate_x = 0x40000 ;
			ew->rate_y = -0x40000 ;
			ew->rate_gx = 0 ;
			ew->rate_gy = 0 ;
		}
		if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			Its first flight: on the ground for its time, from	*/
/*			the air till the floor; then on by her strength		*/
/*--------------------------------------------------------------*/
static void pshl26_04_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( !ew->type0 ){
		if( -- ew->timer1 ) return ;
		ew->dir ++ ;
		switch( ew->timer0 ){
		case 0 :
			ew->rate_x = 0x50000 ;
			ew->rate_y = 0 ;
			break ;
		case 1 :
			ew->rate_x = 0x40000 ;
			ew->rate_y = 0x40000 ;
			break ;
		case 2 :
			ew->rate_x = 0x30000 ;
			ew->rate_y = 0x50000 ;
			break ;
		}
	}
	else {
		if( w->land_pos <= ew->xyz.y.w.h - 64 ) return ;
		ew->dir ++ ;
		switch( ew->timer0 ){
		case 0 :
			ew->rate_x = 0x50000 ;
			ew->rate_y = 0x8000 ;
			break ;
		case 1 :
			ew->rate_x = 0x50000 ;
			ew->rate_y = 0x10000 ;
			break ;
		case 2 :
			ew->rate_x = 0x50000 ;
			ew->rate_y = 0x18000 ;
			break ;
		}
	}
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			Its flight on										*/
/*--------------------------------------------------------------*/
static void pshl26_04_mov2( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl26_04_die( PLAYER_WORK *ew )
{
	static void ( *pshl26_04_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl26_04_die0,
		pshl26_04_die1
	} ;

	pshl26_04_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, its burst							*/
/*--------------------------------------------------------------*/
static void pshl26_04_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->timer0 = 1 ;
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
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl26_04_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl26_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

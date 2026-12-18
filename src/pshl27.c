/* Chang's shots: his iron ball (0), out from the start, which follows him and goes out by the
   ball's step his frames pick (their efct_no), and the shot of his move with the punches pressed
   fast (1), circling him. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "ef_char.h"

static void pshl27_move( PLAYER_WORK *ew ) ;
static void pshl27_00_move( PLAYER_WORK *ew ) ;
static void pshl27_00_int( PLAYER_WORK *ew ) ;
static void pshl27_00_mov( PLAYER_WORK *ew ) ;
static void pshl27_00_00( PLAYER_WORK *ew ) ;
static void pshl27_00_000( PLAYER_WORK *ew ) ;
static void pshl27_00_001( PLAYER_WORK *ew ) ;
static void pshl27_00_01( PLAYER_WORK *ew ) ;
static void pshl27_00_02( PLAYER_WORK *ew ) ;
static void pshl27_00_03( PLAYER_WORK *ew ) ;
static void pshl27_00_030( PLAYER_WORK *ew ) ;
static void pshl27_00_031( PLAYER_WORK *ew ) ;
static void pshl27_00_032( PLAYER_WORK *ew ) ;
static void pshl27_00_033( PLAYER_WORK *ew ) ;
static void pshl27_00_034( PLAYER_WORK *ew ) ;
static void pshl27_00_04( PLAYER_WORK *ew ) ;
static void pshl27_00_040( PLAYER_WORK *ew ) ;
static void pshl27_00_041( PLAYER_WORK *ew ) ;
static void pshl27_00_042( PLAYER_WORK *ew ) ;
static void pshl27_00_043( PLAYER_WORK *ew ) ;
static void pshl27_00_044( PLAYER_WORK *ew ) ;
static void pshl27_00_045( PLAYER_WORK *ew ) ;
static void pshl27_00_046( PLAYER_WORK *ew ) ;
static void pshl27_00_05( PLAYER_WORK *ew ) ;
static void pshl27_00_050( PLAYER_WORK *ew ) ;
static void pshl27_00_051( PLAYER_WORK *ew ) ;
static void pshl27_00_052( PLAYER_WORK *ew ) ;
static void pshl27_00_053( PLAYER_WORK *ew ) ;
static void pshl27_00_054( PLAYER_WORK *ew ) ;
static void pshl27_00_06( PLAYER_WORK *ew ) ;
static void pshl27_00_060( PLAYER_WORK *ew ) ;
static void pshl27_00_061( PLAYER_WORK *ew ) ;
static void pshl27_00_062( PLAYER_WORK *ew ) ;
static void pshl27_00_063( PLAYER_WORK *ew ) ;
static void pshl27_00_064( PLAYER_WORK *ew ) ;
static void pshl27_00_07( PLAYER_WORK *ew ) ;
static void pshl27_00_070( PLAYER_WORK *ew ) ;
static void pshl27_00_071( PLAYER_WORK *ew ) ;
static void pshl27_00_08( PLAYER_WORK *ew ) ;
static void pshl27_00_080( PLAYER_WORK *ew ) ;
static void pshl27_00_081( PLAYER_WORK *ew ) ;
static void pshl27_00_082( PLAYER_WORK *ew ) ;
static void pshl27_00_09( PLAYER_WORK *ew ) ;
static void pshl27_00_090( PLAYER_WORK *ew ) ;
static void pshl27_00_091( PLAYER_WORK *ew ) ;
static void pshl27_00_092( PLAYER_WORK *ew ) ;
static void pshl27_00_093( PLAYER_WORK *ew ) ;
static void pshl27_00_094( PLAYER_WORK *ew ) ;
static void pshl27_00_0a( PLAYER_WORK *ew ) ;
static void pshl27_00_0b( PLAYER_WORK *ew ) ;
static void pshl27_00_0c( PLAYER_WORK *ew ) ;
static void pshl27_00_0d( PLAYER_WORK *ew ) ;
static void pshl27_00_0e( PLAYER_WORK *ew ) ;
static void pshl27_00_0f( PLAYER_WORK *ew ) ;
static void pshl27_00_0f0( PLAYER_WORK *ew ) ;
static void pshl27_00_0f1( PLAYER_WORK *ew ) ;
static void pshl27_00_0f2( PLAYER_WORK *ew ) ;
static void pshl27_00_10( PLAYER_WORK *ew ) ;
static void pshl27_00_11( PLAYER_WORK *ew ) ;
static Uint8 pet_walk_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_run_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_turn_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_damage_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_iroiro_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_hisyo_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_kuretu_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_sippu_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_sp_sinku_ck( PLAYER_WORK *ew ) ;
static Uint8 pet_sp_hisyo_ck( PLAYER_WORK *ew ) ;
static void pshl27_hosei( PLAYER_WORK *ew ) ;
static void pshl27_00_die( PLAYER_WORK *ew ) ;
static void pshl27_00_die0( PLAYER_WORK *ew ) ;
static void pshl27_00_die1( PLAYER_WORK *ew ) ;
static void pshl27_01_move( PLAYER_WORK *ew ) ;
static void pshl27_01_int( PLAYER_WORK *ew ) ;
static void pshl27_01_mov( PLAYER_WORK *ew ) ;
static void pshl27_01_die( PLAYER_WORK *ew ) ;
static void pshl27_ers( PLAYER_WORK *ew ) ;
static void pshl27_char_set( PLAYER_WORK *ew, Uint32 no ) ;
static Sint8 pshl27_hit_ck( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Chang's set, by its type; his ball is		*/
/*			his shot_w											*/
/****************************************************************/
PLAYER_WORK *pshl27_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl27_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
	}
	if( !type ) w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type									*/
/*==============================================================*/
static void pshl27_move( PLAYER_WORK *ew )
{
	static void ( *pshl27_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_move,
		pshl27_01_move
	} ;

	pshl27_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			His ball, by step, shown as he is; gone once his	*/
/*			work is another fighter's, still while the other	*/
/*			fighter's pl_special_req is set						*/
/*==============================================================*/
static void pshl27_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_int,
		pshl27_00_mov,
		pshl27_00_die,
		pshl27_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	ew->in_screen = w->in_screen ;
	ew->oricom_flag = w->oricom_flag ;
	if( w->elem_disp == 5 ) ew->in_screen = 0 ;
	if( !em->pl_special_req ) pshl27_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, or behind him when his efct_no		*/
/*			is 16; at rest (dir 0)								*/
/*--------------------------------------------------------------*/
static void pshl27_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->be_flag = 1 ;
	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	ew->shell_no_death = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	if( w->code_ptr->efct_no == 16 ){
		if( w->chr_dir ) ew->xyz.x.w.h -= 112 ;
		else {
			ew->rate_x = -ew->rate_x ;
			ew->xyz.x.w.h += 112 ;
		}
	}
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = 3 ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->be_flag = 2 ;
	ew->in_screen = 0 ;
	ew->dir = 0 ;
	ew->routine_3 = 0 ;
	ew->range_u = ew->range_d = 64 ;
	ew->range_l = ew->range_r = 0x80 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			By its step (dir), drawn at his priority; a			*/
/*			fighter it holds (step 17) kept on it				*/
/*--------------------------------------------------------------*/
static void pshl27_00_mov( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_00,
		pshl27_00_01,
		pshl27_00_02,
		pshl27_00_03,
		pshl27_00_04,
		pshl27_00_05,
		pshl27_00_06,
		pshl27_00_07,
		pshl27_00_08,
		pshl27_00_09,
		pshl27_00_0a,
		pshl27_00_0b,
		pshl27_00_0c,
		pshl27_00_0d,
		pshl27_00_0e,
		pshl27_00_0f,
		pshl27_00_10,
		pshl27_00_11
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	if( ew->dir == 17 && ew->hit_flag ){
		ew->hit_flag = 0 ;
		pshl27_hosei( ew ) ;
	}
	if( !pshl_hit_stop_ck( ew ) ) pshl27_00_mov_tbl[ew->dir]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Step 0: at rest by him, till his frames move it		*/
/*--------------------------------------------------------------*/
static void pshl27_00_00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_000,
		pshl27_00_001
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void pshl27_00_000( PLAYER_WORK *ew )
{
	ew->routine_3 ++ ;
	ew->in_screen = 1 ;
	ew->be_flag = 2 ;
	pshl27_char_set( ew, 0 ) ;
	pshl27_00_001( ew ) ;
}

static void pshl27_00_001( PLAYER_WORK *ew )
{
	if( pet_sp_sinku_ck( ew ) ) return ;
	if( pet_sp_hisyo_ck( ew ) ) return ;
	if( pet_hisyo_ck( ew ) ) return ;
	if( pet_sippu_ck( ew ) ) return ;
	if( pet_kuretu_ck( ew ) ) return ;
	if( pet_iroiro_ck( ew ) ) return ;
	if( pet_turn_ck( ew ) ) return ;
	if( pet_run_ck( ew ) ) return ;
	if( pet_walk_ck( ew ) ) return ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Step 1: following him								*/
/*--------------------------------------------------------------*/
static void pshl27_00_01( PLAYER_WORK *ew )
{
	if( pet_sp_sinku_ck( ew ) ) return ;
	if( pet_sp_hisyo_ck( ew ) ) return ;
	if( pet_hisyo_ck( ew ) ) return ;
	if( pet_sippu_ck( ew ) ) return ;
	if( pet_kuretu_ck( ew ) ) return ;
	if( pet_iroiro_ck( ew ) ) return ;
	if( pet_turn_ck( ew ) ) return ;
	if( pet_run_ck( ew ) ) return ;
	if( !pet_walk_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Step 2: an animation of his, then at rest			*/
/*--------------------------------------------------------------*/
static void pshl27_00_02( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 3: rolled at the other fighter, then thrown up	*/
/*--------------------------------------------------------------*/
static void pshl27_00_03( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_03_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_030,
		pshl27_00_031,
		pshl27_00_032,
		pshl27_00_033,
		pshl27_00_034
	} ;

	pshl27_00_03_tbl[ew->routine_3]( ew ) ;
}

static void pshl27_00_030( PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->no_hit_flag = 0 ;
	ew->hit_flag = 0 ;
#else
	if( pet_damage_ck( ew ) ) return ;
	ew->routine_3 ++ ;
#endif
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 16 ;
		break ;
	case 1 :
		ew->timer0 = 32 ;
		break ;
	case 2 :
		ew->timer0 = 48 ;
		break ;
	}
	ew->rate_x = 0x60000 ;
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
#ifndef CVS2_REV2
	ew->be_flag = 1 ;
	ew->no_hit_flag = 0 ;
#endif
	pshl27_char_set( ew, 10 ) ;
}

static void pshl27_00_031( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 dx ;

	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( !ew->cg_type ){
		ew->xyz.x.l += ew->rate_x ;
		if( !( ew->timer0 & 7 ) ) pls27_set( w, 5, 0 ) ;
	}
	dx = em->xyz.x.w.h - ew->xyz.x.w.h ;
	if( -- ew->timer0 == 0 || ( dx < 32 && dx > -32 ) ){
		ew->routine_3 ++ ;
		pshl27_char_set( ew, ew->atck_level + 11 ) ;
		pls27_set( w, 3, 0 ) ;
		pls27_set( w, 3, 1 ) ;
		pls27_set( w, 3, 2 ) ;
	}
}

static void pshl27_00_032( PLAYER_WORK *ew )
{
	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( ew->cg_type ) return ;
	ew->routine_3 ++ ;
	ew->rate_gx = -0x2000 ;
	ew->rate_gy = -0x6000 ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x40000 ;
		ew->rate_y = 0x80000 ;
		break ;
	case 1 :
		ew->rate_x = 0x48000 ;
		ew->rate_y = 0x90000 ;
		break ;
	case 2 :
		ew->rate_x = 0x50000 ;
		ew->rate_y = 0xa0000 ;
		break ;
	}
}

static void pshl27_00_033( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->chr_dir != 0 ) ew->xyz.x.l += ew->rate_x ;
	else ew->xyz.x.l -= ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	if( ew->rate_x < 0 || ew->rate_y < 0 ){
		ew->rate_gx = 0 ;
		ew->rate_x = 0 ;
	}
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl27_char_set( ew, 14 ) ;
	}
}

static void pshl27_00_034( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 4: thrown off the screen's side, then rolled	*/
/*			back												*/
/*--------------------------------------------------------------*/
static void pshl27_00_04( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_04_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_040,
		pshl27_00_041,
		pshl27_00_042,
		pshl27_00_043,
		pshl27_00_044,
		pshl27_00_045,
		pshl27_00_046
	} ;

	pshl27_00_04_tbl[ew->routine_3]( ew ) ;
}

static void pshl27_00_040( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->no_hit_flag = 0 ;
	ew->hit_flag = 0 ;
#else
	if( pet_damage_ck( ew ) ) return ;
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->no_hit_flag = 0 ;
#endif
	ew->chr_dir = w->chr_dir ;
	pshl27_char_set( ew, 15 ) ;
}

static void pshl27_00_041( PLAYER_WORK *ew )
{
	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( ew->cg_type ) return ;
	ew->routine_3 ++ ;
	ew->rate_y = 0x80000 ;
	ew->rate_gy = -0x6000 ;
	ew->timer0 = 16 ;
	if( ew->chr_dir ) ew->rate_x = ( scroll_work.center_x.l - ew->xyz.x.l - 0xe00000 ) / 20 ;
	else ew->rate_x = ( scroll_work.center_x.l - ew->xyz.x.l + 0xe00000 ) / 20 ;
}

static void pshl27_00_042( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	ew->xyz.x.l += ew->rate_x ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_3 = 6 ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl27_char_set( ew, 20 ) ;
	}
	else if( !ew->timer0 ){
		if( ew->chr_dir ){
			if( ew->xyz.x.l < scroll_work.center_x.l - 0xc00000 ){
				ew->routine_3 ++ ;
				pshl27_char_set( ew, ew->atck_level + 16 ) ;
			}
		}
		else if( ew->xyz.x.l > scroll_work.center_x.l + 0xc00000 ){
			ew->routine_3 ++ ;
			pshl27_char_set( ew, ew->atck_level + 16 ) ;
		}
	}
	else ew->timer0 -- ;
}

static void pshl27_00_043( PLAYER_WORK *ew )
{
	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( ew->cg_type ) return ;
	ew->routine_3 ++ ;
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 10 ;
		break ;
	case 1 :
		ew->timer0 = 20 ;
		break ;
	case 2 :
		ew->timer0 = 30 ;
		break ;
	}
	ew->timer1 = 4 ;
	ew->rate_x = 0x80000 ;
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
}

static void pshl27_00_044( PLAYER_WORK *ew )
{
	if( pet_damage_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	shell_char_move( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->rate_y = 0 ;
		ew->rate_gy = -0x6000 ;
	}
}

static void pshl27_00_045( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl27_char_set( ew, 20 ) ;
	}
}

static void pshl27_00_046( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 5: rolled ahead, a hit at a time, then up and	*/
/*			down; still for hs_timer's frames					*/
/*--------------------------------------------------------------*/
static void pshl27_00_05( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_05_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_050,
		pshl27_00_051,
		pshl27_00_052,
		pshl27_00_053,
		pshl27_00_054
	} ;

	if( ew->hs_timer ){
		ew->hs_timer -- ;
		return ;
	}
	pshl27_00_05_tbl[ew->routine_3]( ew ) ;
	if( ew->cg_type && ew->hit_flag && ew->timer1 ){
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
		ew->hit_flag = 0 ;
		ew->cg_prm = 0 ;
		ew->timer1 -- ;
	}
}

static void pshl27_00_050( PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->no_hit_flag = 0 ;
	ew->hit_flag = 0 ;
#else
	if( pet_damage_ck( ew ) ) return ;
	ew->routine_3 ++ ;
#endif
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 30 ;
		ew->timer1 = 1 ;
		break ;
	case 1 :
		ew->timer0 = 40 ;
		ew->timer1 = 2 ;
		break ;
	case 2 :
		ew->timer0 = 50 ;
		ew->timer1 = 3 ;
		break ;
	}
	ew->rate_x = 0x40000 ;
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
#ifndef CVS2_REV2
	ew->be_flag = 1 ;
	ew->no_hit_flag = 0 ;
#endif
	pshl27_char_set( ew, ew->atck_level + 21 ) ;
}

static void pshl27_00_051( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( !ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 || ew->hit_flag ){
		ew->routine_3 ++ ;
		ew->rate_x = 0x30000 ;
		ew->rate_gx = -0x1000 ;
		ew->rate_y = 0x60000 ;
		ew->rate_gy = -0x2000 ;
		if( !w->chr_dir ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
		pls27_set( w, 1, 0 ) ;
		CpSnd_cw_vo_Req( ew, 84 ) ;
	}
}

static void pshl27_00_052( PLAYER_WORK *ew )
{
	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->rate_y < 0 ){
		ew->routine_3 ++ ;
		ew->rate_gy = -0x4000 ;
		pshl27_char_set( ew, 24 ) ;
	}
}

static void pshl27_00_053( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl27_char_set( ew, 25 ) ;
	}
}

static void pshl27_00_054( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 6: rolled ahead, then spun for its time, a		*/
/*			hit at a time										*/
/*--------------------------------------------------------------*/
static void pshl27_00_06( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_06_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_060,
		pshl27_00_061,
		pshl27_00_062,
		pshl27_00_063,
		pshl27_00_064
	} ;

	pshl27_00_06_tbl[ew->routine_3]( ew ) ;
}

static void pshl27_00_060( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 2 ;
	ew->no_hit_flag = 0 ;
	ew->hit_flag = 0 ;
#else
	if( pet_damage_ck( ew ) ) return ;
	ew->routine_3 ++ ;
#endif
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 32 ;
		ew->timer1 = 3 ;
		break ;
	case 1 :
		ew->timer0 = 32 ;
		ew->timer1 = 5 ;
		break ;
	case 2 :
		ew->timer0 = 32 ;
		ew->timer1 = 7 ;
		break ;
	}
#ifndef CVS2_REV2
	ew->be_flag = 2 ;
	ew->no_hit_flag = 0 ;
	ew->hit_flag = 0 ;
#endif
	ew->rate_x = 0x40000 ;
	if( !w->chr_dir ) ew->rate_x = -ew->rate_x ;
	pshl27_char_set( ew, ew->atck_level + 26 ) ;
}

static void pshl27_00_061( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pet_damage_ck( ew ) ) return ;
	if( !ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
	shell_char_move( ew ) ;
	if( ew->cg_type ) return ;
	if( -- ew->timer0 ) return ;
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->timer0 = 120 ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0 ;
		ew->rate_gx = 0 ;
		break ;
	case 1 :
		ew->rate_x = 0x8000 ;
		ew->rate_gx = 0 ;
		break ;
	case 2 :
		ew->rate_x = 0x10000 ;
		ew->rate_gx = 0 ;
		break ;
	}
	if( !w->chr_dir ) ew->rate_x = -ew->rate_x ;
	CpSnd_pl_vo_Req( w, 42 ) ;
	pls27_set( w, 2, 0 ) ;
}

static void pshl27_00_062( PLAYER_WORK *ew )
{
	if( pet_damage_ck( ew ) ) return ;
	if( ew->hit_flag && !ew->code_ptr->atck_no && -- ew->timer1 ){
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
		ew->hit_flag = 0 ;
	}
	shell_char_move( ew ) ;
	if( ew->chr_dir ){
		if( ew->xyz.x.l > scroll_work.center_x.l - 0xa00000 ) ew->xyz.x.l += ew->rate_x ;
	}
	else if( ew->xyz.x.l < scroll_work.center_x.l + 0xa00000 ) ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		pshl27_char_set( ew, 29 ) ;
	}
}

static void pshl27_00_063( PLAYER_WORK *ew )
{
	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_3 ++ ;
		pshl27_char_set( ew, 30 ) ;
	}
}

static void pshl27_00_064( PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	if( pet_damage_ck( ew ) ) return ;
#endif
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 7: rolled back to him, then at rest			*/
/*--------------------------------------------------------------*/
static void pshl27_00_07( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_07_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_070,
		pshl27_00_071
	} ;

	pshl27_00_07_tbl[ew->routine_3]( ew ) ;
}

static void pshl27_00_070( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 dx ;

	ew->rate_x = 0x40000 ;
	if( w->chr_dir ) dx = w->xyz.x.w.h - ew->xyz.x.w.h - 64 ;
	else dx = w->xyz.x.w.h - ew->xyz.x.w.h + 64 ;
	ew->chr_dir = 1 ;
	if( dx < 0 ){
		ew->chr_dir = 0 ;
		ew->rate_x = -ew->rate_x ;
	}
	ew->routine_3 ++ ;
	ew->be_flag = 2 ;
	ew->timer0 = 0 ;
	pshl27_char_set( ew, 7 ) ;
}

static void pshl27_00_071( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 dx ;

	if( w->chr_dir ) dx = w->xyz.x.w.h - ew->xyz.x.w.h - 64 ;
	else dx = w->xyz.x.w.h - ew->xyz.x.w.h + 64 ;
	if( dx < 16 && dx > -16 ){
		if( ew->dir ){
			ew->dir = 0 ;
			ew->routine_3 = 0 ;
			ew->rate_x = 0 ;
			ew->chr_dir = w->chr_dir ;
		}
	}
	else if( ( dx < 0 && ew->rate_x > 0 ) || ( dx > 0 && ew->rate_x < 0 ) ) ew->routine_3 = 0 ;
	ew->xyz.x.l += ew->rate_x ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Step 8: knocked away, back up and down to the floor	*/
/*--------------------------------------------------------------*/
static void pshl27_00_08( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_08_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_080,
		pshl27_00_081,
		pshl27_00_082
	} ;

	pshl27_00_08_tbl[ew->routine_3]( ew ) ;
}

static void pshl27_00_080( PLAYER_WORK *ew )
{
	ew->routine_3 ++ ;
	CpSnd_wk_vo_Req( ew, ( Rnd() & 1 ) + 35 ) ;
	CpSnd_wk_vo_Req( ew, 37 ) ;
	ew->rate_x = 0x40000 ;
	ew->rate_y = 0x60000 ;
	ew->rate_gy = -0x6000 ;
	if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	ew->be_flag = 2 ;
	pshl27_char_set( ew, 8 ) ;
}

static void pshl27_00_081( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	ew->xyz.x.l += ew->rate_x ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl27_char_set( ew, 9 ) ;
	}
}

static void pshl27_00_082( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 9: rolled at the other fighter for its time,	*/
/*			then thrown up										*/
/*--------------------------------------------------------------*/
static void pshl27_00_09( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_09_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_090,
		pshl27_00_091,
		pshl27_00_092,
		pshl27_00_093,
		pshl27_00_094
	} ;

	pshl27_00_09_tbl[ew->routine_3]( ew ) ;
}

static void pshl27_00_090( PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->no_hit_flag = 0 ;
	ew->hit_flag = 0 ;
#else
	if( pet_damage_ck( ew ) ) return ;
	ew->routine_3 ++ ;
#endif
	ew->rate_x = 0x60000 ;
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	ew->timer0 = 60 ;
#ifndef CVS2_REV2
	ew->be_flag = 1 ;
	ew->no_hit_flag = 0 ;
#endif
	pshl27_char_set( ew, 31 ) ;
}

static void pshl27_00_091( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 dx ;

	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( !ew->cg_type ){
		ew->xyz.x.l += ew->rate_x ;
		if( !( ew->timer0 & 7 ) ) pls27_set( w, 5, 0 ) ;
	}
	dx = em->xyz.x.w.h - ew->xyz.x.w.h ;
	if( -- ew->timer0 == 0 || ( dx < 64 && dx > -64 ) ){
		ew->routine_3 ++ ;
		pshl27_char_set( ew, 32 ) ;
		pls27_set( w, 3, 0 ) ;
		pls27_set( w, 3, 1 ) ;
		pls27_set( w, 3, 2 ) ;
	}
}

static void pshl27_00_092( PLAYER_WORK *ew )
{
	if( pet_damage_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( ew->cg_type ) return ;
	ew->routine_3 ++ ;
	ew->rate_gx = -0x2000 ;
	ew->rate_gy = -0x6000 ;
	ew->rate_x = 0x30000 ;
	ew->rate_y = 0x90000 ;
}

static void pshl27_00_093( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->chr_dir != 0 ) ew->xyz.x.l += ew->rate_x ;
	else ew->xyz.x.l -= ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	if( ew->rate_x < 0 || ew->rate_y < 0 ){
		ew->rate_gx = 0 ;
		ew->rate_x = 0 ;
	}
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl27_char_set( ew, 33 ) ;
	}
}

static void pshl27_00_094( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Steps 10 to 14 and 16: an animation of his, back	*/
/*			to him once his frame's efct_no is other			*/
/*--------------------------------------------------------------*/
static void pshl27_00_0a( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	if( w->code_ptr->efct_no != 11 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

static void pshl27_00_0b( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	if( w->code_ptr->efct_no != 12 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

static void pshl27_00_0c( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	if( w->code_ptr->efct_no != 13 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

static void pshl27_00_0d( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	if( w->code_ptr->efct_no != 14 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

static void pshl27_00_0e( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	if( w->code_ptr->efct_no != 15 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 15: from behind him, rolled on for its time	*/
/*--------------------------------------------------------------*/
static void pshl27_00_0f( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_0f_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_0f0,
		pshl27_00_0f1,
		pshl27_00_0f2
	} ;

	pshl27_00_0f_tbl[ew->routine_3]( ew ) ;
}

static void pshl27_00_0f0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_3 ++ ;
	ew->xyz = w->xyz ;
	ew->rate_x = 0x10000 ;
	if( w->chr_dir ) ew->xyz.x.w.h -= 112 ;
	else {
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h += 112 ;
	}
	ew->timer0 = 48 ;
	pshl27_char_set( ew, 38 ) ;
}

static void pshl27_00_0f1( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		pshl27_char_set( ew, 46 ) ;
	}
}

static void pshl27_00_0f2( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 0 ;
		ew->routine_3 = 0 ;
	}
}

static void pshl27_00_10( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	if( w->code_ptr->efct_no != 17 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 17: holding the other fighter, then at rest	*/
/*--------------------------------------------------------------*/
static void pshl27_00_11( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			1 while it follows him: rolled to his side (step	*/
/*			1) once it is out of reach, at rest once in it		*/
/*--------------------------------------------------------------*/
static Uint8 pet_walk_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 dist, dx ;

	if( !ew->dir ) dist = 48 ;
	else dist = 32 ;
	if( w->chr_dir ) dx = w->xyz.x.w.h - ew->xyz.x.w.h - 64 ;
	else dx = w->xyz.x.w.h - ew->xyz.x.w.h + 64 ;
	if( dx < dist && dx > -dist ){
		if( ew->dir ){
			ew->dir = 0 ;
			ew->routine_3 = 0 ;
			ew->rate_x = 0 ;
		}
		return 0 ;
	}
	if( ew->dir == 1 ){
		if( ( ew->rate_x < 0 && dx > 0 ) || ( ew->rate_x > 0 && dx < 0 ) ){
			ew->rate_x = 0x18000 ;
			if( dx < 0 ) ew->rate_x = -ew->rate_x ;
			if( ( ew->chr_dir && ew->rate_x > 0 ) || ( !ew->chr_dir && ew->rate_x < 0 ) ) pshl27_char_set( ew, 1 ) ;
			else pshl27_char_set( ew, 2 ) ;
			return 1 ;
		}
	}
	else {
		ew->dir = 1 ;
		ew->routine_3 = 0 ;
		ew->rate_x = 0x18000 ;
		if( dx < 0 ) ew->rate_x = -ew->rate_x ;
		if( ( ew->chr_dir && ew->rate_x > 0 ) || ( !ew->chr_dir && ew->rate_x < 0 ) ) pshl27_char_set( ew, 1 ) ;
		else pshl27_char_set( ew, 2 ) ;
		return 1 ;
	}
	return 1 ;
}

/*--------------------------------------------------------------*/
/*			1 once it is far from him: rolled back (step 7)		*/
/*--------------------------------------------------------------*/
static Uint8 pet_run_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint16 dx ;

	if( w->chr_dir ) dx = w->xyz.x.w.h - ew->xyz.x.w.h - 64 ;
	else dx = w->xyz.x.w.h - ew->xyz.x.w.h + 64 ;
	if( dx < 64 && dx > -64 ) return 0 ;
	else {
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
		return 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			1 once he has turned: turned with him (step 2)		*/
/*--------------------------------------------------------------*/
static Uint8 pet_turn_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->chr_dir != w->chr_dir ){
		ew->chr_dir = w->chr_dir ;
		ew->dir = 2 ;
		ew->routine_3 = 0 ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
		shell_char_set( ew, tbl, 3 ) ;
		return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			1 once it is hit, or he is: knocked away (step 8)	*/
/*--------------------------------------------------------------*/
static Uint8 pet_damage_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl27_hit_ck( ew ) ){
		ew->dir = 8 ;
		ew->routine_3 = 0 ;
#ifdef CVS2_REV2
		ew->hit_flag = 0 ;
#endif
		ef_phit_set( ew, 0, 16 ) ;
		return 1 ;
	}
	if( ew->hit_flag == -3 ){
		ew->dir = 8 ;
		ew->routine_1 = 0 ;
		ew->routine_3 = 0 ;
		ew->hit_flag = 0 ;
		ef_phit_set( ew, 0, 16 ) ;
		CpSnd_cm_vo_Req( ew, 22 ) ;
		return 1 ;
	}
	if( w->pl_damage_flag ){
		ew->dir = 8 ;
		ew->routine_3 = 0 ;
		return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			1 when his efct_no starts a step of his			*/
/*			moves' (the animations 2, the throws 10 to 16)		*/
/*--------------------------------------------------------------*/
static Uint8 pet_iroiro_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	switch( w->code_ptr->efct_no ){
	case 1 :
		ew->dir = 2 ;
		ew->routine_3 = 0 ;
		pshl27_char_set( ew, 4 ) ;
		return 1 ;
	case 2 :
		ew->dir = 2 ;
		ew->routine_3 = 0 ;
		if( em->pl_type == PL_KIM ) pshl27_char_set( ew, 40 ) ;
		else pshl27_char_set( ew, 5 ) ;
		return 1 ;
	case 7 :
		ew->dir = 2 ;
		ew->routine_3 = 0 ;
		pshl27_char_set( ew, 6 ) ;
		return 1 ;
	case 10 :
		ew->dir = 17 ;
		ew->routine_3 = 0 ;
		ew->be_flag = 1 ;
		ew->no_hit_flag = 0 ;
		ew->hit_flag = 0 ;
		pshl27_char_set( ew, 41 ) ;
		return 1 ;
	case 11 :
		ew->dir = 10 ;
		ew->routine_3 = 0 ;
		pshl27_char_set( ew, 42 ) ;
		return 1 ;
	case 12 :
		if( w->damage_new >= 0 ) return 0 ;
		else {
			ew->dir = 11 ;
			ew->routine_3 = 0 ;
			pshl27_char_set( ew, 43 ) ;
			return 1 ;
		}
	case 13 :
		ew->dir = 12 ;
		ew->routine_3 = 0 ;
		pshl27_char_set( ew, 39 ) ;
		return 1 ;
	case 14 :
		ew->dir = 13 ;
		ew->routine_3 = 0 ;
		pshl27_char_set( ew, 44 ) ;
		return 1 ;
	case 15 :
		ew->dir = 14 ;
		ew->routine_3 = 0 ;
		pshl27_char_set( ew, 45 ) ;
		return 1 ;
	case 16 :
		ew->dir = 15 ;
		ew->routine_3 = 0 ;
		return 1 ;
	case 17 :
		ew->dir = 16 ;
		ew->routine_3 = 0 ;
		pshl27_char_set( ew, 47 ) ;
		return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			1 when his frame's efct_no is 3, 4, 5, 6 or 9: the	*/
/*			step of that number, at his strength				*/
/*--------------------------------------------------------------*/
static Uint8 pet_hisyo_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->code_ptr->efct_no == 3 ){
		ew->dir = 3 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static Uint8 pet_kuretu_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->code_ptr->efct_no == 4 ){
		ew->dir = 4 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static Uint8 pet_sippu_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->code_ptr->efct_no == 5 ){
		ew->dir = 5 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		ew->hit_flag = 0 ;
		ew->hs_timer = 0 ;
		return 1 ;
	}
	return 0 ;
}

static Uint8 pet_sp_sinku_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->code_ptr->efct_no == 6 ){
		ew->dir = 6 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static Uint8 pet_sp_hisyo_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->code_ptr->efct_no == 9 ){
		ew->dir = 9 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			The other fighter held on it, by his character		*/
/*--------------------------------------------------------------*/
static void pshl27_hosei( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[PL_MAX][2] = {
		{ -66, 7 }, { -66, 7 }, { -62, 11 }, { -84, 11 }, { -88, 5 }, { -64, 1 }, { -89, 1 }, { -80, 15 },
		{ -86, 7 }, { -62, 0 }, { -63, 3 }, { -62, 16 }, { -61, 11 }, { -66, 7 }, { -57, 10 }, { -66, 7 },
		{ -60, 0 }, { -50, 0 }, { -61, 9 }, { -73, 11 }, { -56, 11 }, { -73, 5 }, { -59, 4 }, { -65, 0 },
		{ -52, 9 }, { -64, 0 }, { -70, 8 }, { -52, 0 }, { -66, 6 }, { -48, 0 }, { -44, 21 }, { -50, 0 },
		{ -80, 10 }, { -61, 15 }, { -61, 0 }, { -64, 0 }, { -51, 3 }, { -51, 0 }, { -59, 20 }, { -68, 0 },
		{ -57, 0 }, { -56, 0 }, { -73, 10 }, { -49, 12 }, { -53, 23 }, { -66, 7 }, { -64, 0 }, { -48, 5 }
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( !ew->chr_dir ) em->xyz.x.w.h = ew->xyz.x.w.h + pos_tbl[em->pl_type][0] ;
	else em->xyz.x.w.h = ew->xyz.x.w.h - pos_tbl[em->pl_type][0] ;
	em->xyz.y.w.h = ew->xyz.y.w.h - pos_tbl[em->pl_type][1] ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl27_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl27_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_00_die0,
		pshl27_00_die1
	} ;

	pshl27_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, see-through							*/
/*--------------------------------------------------------------*/
static void pshl27_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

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
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl27_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The shot of his punches pressed fast, by step; gone	*/
/*			once his work is another fighter's, still while the	*/
/*			other fighter's pl_special_req is set					*/
/*==============================================================*/
static void pshl27_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl27_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl27_01_int,
		pshl27_01_mov,
		pshl27_01_die,
		pshl27_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	if( !em->pl_special_req ) pshl27_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Over him, its hits by strength						*/
/*--------------------------------------------------------------*/
static void pshl27_01_int( PLAYER_WORK *ew )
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
	ew->damage_old = ew->damage_new ;
	ew->shell_no_death = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 34 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 144.0f ) ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 64 ;
	ew->range_l = ew->range_r = 0x80 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			Its angle in timer0, a turn in 32 frames, while		*/
/*			his move goes on									*/
/*--------------------------------------------------------------*/
static void pshl27_01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->cg_prm < 0 && !w->pl_damage_flag ){
		if( !ew->timer0 ){
			ew->be_flag = 1 ;
			ew->no_hit_flag = 0 ;
		}
		ew->timer0 += 0x800 ;
		ew->xyz = w->xyz ;
		if( w->chr_dir ) ew->xyz.x.l += get_sin( ew->timer0 ) * 112 ;
		else ew->xyz.x.l -= get_sin( ew->timer0 ) * 112 ;
		ew->xyz.y.l += ( Sint32 )( get_sin( 0x2000 - ew->timer0 ) * 48 + ew->scale.y * 0x800000 ) ;
	}
	else {
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: on, gone									*/
/*--------------------------------------------------------------*/
static void pshl27_01_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl27_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its picture set from his table						*/
/*--------------------------------------------------------------*/
static void pshl27_char_set( PLAYER_WORK *ew, Uint32 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, no ) ;
}

/*--------------------------------------------------------------*/
/*			1 when the other fighter's attack meets it, its		*/
/*			sound played										*/
/*--------------------------------------------------------------*/
static Sint8 pshl27_hit_ck( PLAYER_WORK *ew )
{
	static Uint8 pshl27_hit_sd_tbl[20] = {
		0, 1, 2, 4, 5, 6, 8, 9, 10, 12, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *hd ;

	if( em->code_ptr->atck_no ){
		HIT_BOX *at = &ew->head_tbl_ptr[ew->pat_tbl_ptr->head] ;

		hd = &em->atck_tbl_ptr[em->code_ptr->atck_no] ;
		if( hit_range_ck( ew, em, at, &hd->box ) == 1 ){
			if( hd->sound_No != -1 ) CpSnd_cm_vo_Req( ew, pshl27_hit_sd_tbl[hd->sound_No] ) ;
			return 1 ;
		}
	}
	return 0 ;
}

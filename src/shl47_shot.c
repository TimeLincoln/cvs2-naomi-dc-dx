/* Rolento's shots: his grenades (0), by their kind, thrown and bursting on his floor or under
   the other fighter's attack; the mines of the Mine Sweeper (1), rolled out and blown up; and a
   blast's hit (2), kept on the effect that set it. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "ef_char.h"

static void pshl2f_move( PLAYER_WORK *ew ) ;
static void pshl2f0_move( PLAYER_WORK *ew ) ;
static void pshl2f0_int( PLAYER_WORK *ew ) ;
static void pshl2f0_mov( PLAYER_WORK *ew ) ;
static void pshl2f0_die( PLAYER_WORK *ew ) ;
static void pshl2f0_die0( PLAYER_WORK *ew ) ;
static void pshl2f0_die1( PLAYER_WORK *ew ) ;
static void pshl2f0_die2( PLAYER_WORK *ew ) ;
static void pshl2f0_ers( PLAYER_WORK *ew ) ;
static void pshl2f1_move( PLAYER_WORK *ew ) ;
static void pshl2f1_int( PLAYER_WORK *ew ) ;
static void pshl2f1_mov( PLAYER_WORK *ew ) ;
static void pshl2f1_free00( PLAYER_WORK *ew ) ;
static void pshl2f1_free01( PLAYER_WORK *ew ) ;
static void pshl2f1_free02( PLAYER_WORK *ew ) ;
static void pshl2f1_die( PLAYER_WORK *ew ) ;
static void pshl2f1_ers( PLAYER_WORK *ew ) ;
static void pshl2f2_move( PLAYER_WORK *ew ) ;
static void pshl2f2_int( PLAYER_WORK *ew ) ;
static void pshl2f2_mov( PLAYER_WORK *ew ) ;
static void pshl2f2_die( PLAYER_WORK *ew ) ;
static void pshl2f2_ers( PLAYER_WORK *ew ) ;
static void pshl2f_init_comn( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 flag ) ;
static void pshl2f_char_set( PLAYER_WORK *ew, Uint32 no ) ;
static void pshl2f_rate_sub( PLAYER_WORK *ew ) ;
static int pshl2f_pl_atck_ck( PLAYER_WORK *ew ) ;
static void pshl2f_routine( PLAYER_WORK *ew, Sint8 r0, Sint8 r1, Sint8 r2, Sint8 r3 ) ;

/****************************************************************/
/*			A shot of Rolento's set, by its type and kind, one	*/
/*			more of his out (shot_out_cnt); the last set is his		*/
/*			shot_w												*/
/****************************************************************/
PLAYER_WORK *pshl2f_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pshl2f_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->type = type ;
		ew->type0 = no ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		w->pl_shl_cnt ++ ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl2f_move( PLAYER_WORK *ew )
{
	static void ( *pshl2f_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2f0_move,
		pshl2f1_move,
		pshl2f2_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl2f_move_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			A grenade, by step									*/
/*==============================================================*/
static void pshl2f0_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2f0_int,
		pshl2f0_mov,
		pshl2f0_die,
		pshl2f0_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hand by its kind (type0), its speeds		*/
/*			by its kind; the offsets its setter left in			*/
/*			rate_x and rate_y kept in timer0 and timer1			*/
/*--------------------------------------------------------------*/
static void pshl2f0_int( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[7 * 2] = {	/* x and y, by kind */
		30, 45,
		42, 49,
		52, 56,
		111, 167,
		107, 164,
		104, 161,
		42, 49
	} ;
	static Sint8 char_tbl[7 * 4] = {	/* the second its picture, by kind */
		9, 0, 9, 0,
		10, 1, 10, 1,
		11, 2, 11, 2,
		23, 17, 23, 26,
		24, 18, 24, 27,
		25, 19, 25, 28,
		10, 29, 10, 29
	} ;
	static Sint32 spd_tbl[7 * 4] = {	/* its speeds in x and y and their changes, by kind */
		0x2e000, -0x50000, -0x2e000, 0,
		0x40000, -0x40000, -0x40000, 0,
		0x50000, -0x2e000, -0x50000, 0,
		0, 0x87000, -0x2e000, -0x7000,
		0, 0x8f700, -0x40000, -0x7700,
		0, 0x97e00, -0x50000, -0x7e00,
		0x30000, -0x30000, -0x30000, 0
	} ;
	PLAYER_WORK *w = ew->master_add ;
	Sint8 i ;

	pshl2f_init_comn( ew, w, 0 ) ;
	ew->timer0 = ew->rate_x >> 16 ;
	ew->timer1 = ew->rate_y >> 16 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	i = ew->type0 * 4 ;
	pshl2f_char_set( ew, char_tbl[i + 1] ) ;
	ew->rate_x = spd_tbl[i ++] ;
	ew->rate_y = spd_tbl[i ++] ;
	ew->rate_gx = spd_tbl[i ++] ;
	ew->rate_gy = spd_tbl[i] ;
	if( ew->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->xyz = w->xyz ;
	i = ew->type0 * 2 ;
	if( !ew->chr_dir ) ew->xyz.x.w.h -= pos_tbl[i ++] ;
	else ew->xyz.x.w.h += pos_tbl[i ++] ;
	ew->xyz.y.w.h += pos_tbl[i] ;
	pshl2f0_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its flight, held while the screen stops; burst by	*/
/*			the other fighter's attack or on his floor, and		*/
/*			put at the offsets from the other fighter once its	*/
/*			frame says (the kinds from 3 on); gone once off		*/
/*			the screen											*/
/*--------------------------------------------------------------*/
static void pshl2f0_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !special_req_ck() && !Sys->slow_busy_flag ){
		if( pshl2f_pl_atck_ck( ew ) ){
			pshl2f_routine( ew, 2, 0, 0, 0 ) ;
			if( ew->type0 == 6 && em->pl_type == PL_HIBIKI ) CpSnd_wk_vo_Req( ew, 36 ) ;
		}
		if( ew->type0 >= 3 && ew->cg_type ){
			ew->cg_type = 0 ;
			if( !ew->chr_dir ) ew->xyz.x.w.h = em->xyz.x.w.h + ew->timer0 ;
			else ew->xyz.x.w.h = em->xyz.x.w.h - ew->timer0 ;
			ew->xyz.y.w.h += ew->timer1 ;
		}
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
		ew->rate_y += ew->rate_gy ;
		if( ew->xyz.y.w.h < w->land_pos ){
			ew->xyz.y.w.h = w->land_pos ;
			ew->xyz.y.w.l = 0 ;
			pshl2f_routine( ew, 2, 0, 0, 0 ) ;
			CpSnd_wk_vo_Req( ew, 45 ) ;
		}
		shell_char_move( ew ) ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		pshl2f0_ers( ew ) ;
	}
}

/*==============================================================*/
/*			Its burst, by step, shown every other frame			*/
/*==============================================================*/
static void pshl2f0_die( PLAYER_WORK *ew )
{
	static void ( *pshl2f0_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2f0_die0,
		pshl2f0_die1,
		pshl2f0_die2
	} ;

	pshl2f0_die_tbl[ew->routine_1]( ew ) ;
	ew->in_screen ^= 1 ;
}

/*--------------------------------------------------------------*/
/*			No longer his shot_w; on a fighter it ends, else	*/
/*			it bounces up									*/
/*--------------------------------------------------------------*/
static void pshl2f0_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_1 ++ ;
	w->pl_shl_adrs = 0 ;
	if( ew->hit_flag != 0 && ew->hit_flag != -2 ) pshl2f_routine( ew, 3, 0, 0, 0 ) ;
	else {
		ew->rate_y = 0xa0000 ;
		ew->rate_gy = -0x10000 ;
		pshl2f_char_set( ew, 3 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Falling to his floor, there bounced again			*/
/*--------------------------------------------------------------*/
static void pshl2f0_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x4000 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Falling to his floor, where it ends					*/
/*--------------------------------------------------------------*/
static void pshl2f0_die2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->xyz.y.w.h < w->land_pos ){
		pshl2f_routine( ew, 3, 0, 0, 0 ) ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			One fewer of his out; his shot_w cleared with the	*/
/*			last												*/
/*--------------------------------------------------------------*/
static void pshl2f0_ers( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( -- w->pl_shl_cnt == 0 ) w->pl_shl_adrs = 0 ;
	Push_hitck( ew ) ;
}

/*==============================================================*/
/*			A mine, by step; gone at once while Sys's			*/
/*			akebono_timer is -1									*/
/*==============================================================*/
static void pshl2f1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2f1_int,
		pshl2f1_mov,
		pshl2f1_die,
		pshl2f1_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( Sys->akebono_timer == -1 ){
		w->pl_shl_adrs = 0 ;
		w->pl_shl_cnt -- ;
		Push_hitck( ew ) ;
		return ;
	}
	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, thrown up and ahead							*/
/*--------------------------------------------------------------*/
static void pshl2f1_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pshl2f_init_comn( ew, w, 0 ) ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 1 ) ;
	ew->xyz = w->xyz ;
	ew->jump_flag = 0 ;
	ew->rate_y = 0x100000 ;
	ew->rate_gy = -0x18000 ;
	ew->rate_gx = 0 ;
	ew->rate_x = ew->chr_dir == 0 ? -0x12000 : 0x12000 ;
	ew->xyz.y.w.h ++ ;
	pshl2f_char_set( ew, 4 ) ;
	pshl2f1_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			By step, held while the screen stops; gone once		*/
/*			off the screen										*/
/*--------------------------------------------------------------*/
static void pshl2f1_mov( PLAYER_WORK *ew )
{
	static void ( *pshl2f1_mov_jmp[] )( PLAYER_WORK *ew ) = {
		pshl2f1_free00,
		pshl2f1_free01,
		pshl2f1_free02
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !special_req_ck() && !Sys->slow_busy_flag ) pshl2f1_mov_jmp[ew->routine_2]( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*--------------------------------------------------------------*/
/*			Falling to his floor								*/
/*--------------------------------------------------------------*/
static void pshl2f1_free00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pshl2f_rate_sub( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_2 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->rate_y = 0 ;
		ew->rate_gy = 0 ;
		pshl2f_char_set( ew, 5 ) ;
	}
	else shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Rolling till its animation ends, then blown up		*/
/*			with three sparks									*/
/*--------------------------------------------------------------*/
static void pshl2f1_free01( PLAYER_WORK *ew )
{
	pshl2f_rate_sub( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pshl2f1_exp0_pull( ew ) ;
		pshl2f1_exp1_pull( ew ) ;
		pshl2f1_exp1_pull( ew ) ;
		pshl2f_char_set( ew, ew->atck_level + 12 ) ;
	}
	else shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			The blast, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl2f1_free02( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->be_flag = 2 ;
		pshl2f_routine( ew, 2, 0, 0, 0 ) ;
	}
	else shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Its hit: no longer out								*/
/*==============================================================*/
static void pshl2f1_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pshl2f_routine( ew, 3, 0, 0, 0 ) ;
	ew->be_flag = 2 ;
	w->pl_shl_adrs = 0 ;
	w->pl_shl_cnt -- ;
}

/*--------------------------------------------------------------*/
static void pshl2f1_ers( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_shl_adrs == ew ) w->pl_shl_adrs = 0 ;
	Push_hitck( ew ) ;
}

/****************************************************************/
/*			A blow's spark 16 up from a work of his, with its	*/
/*			sound												*/
/****************************************************************/
void pshl2f1_exp0_pull( register PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

#endif
	ef_bomb_set( ew, 0, 16 ) ;
	CpSnd_cw_vo_Req( ew, 81 ) ;
#ifdef CVS2_REV2
	Vib_req( em->pl_no, 4 ) ;	/* the other fighter's pad shakes */
#endif
}

/****************************************************************/
/*			The same about it, at one of 16 places at random	*/
/****************************************************************/
void pshl2f1_exp1_pull( register PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[16 * 2] = {	/* x and y */
		16, 32,
		32, 48,
		-16, 64,
		-32, 80,
		-36, 40,
		-52, 56,
		36, 72,
		52, 88,
		72, 36,
		88, 52,
		-72, 68,
		-88, 84,
		-56, 24,
		-72, 40,
		24, 56,
		24, 72
	} ;
	Uint8 i ;

	i = ( Rnd() & 15 ) * 2 ;
	ef_bomb_set( ew, pos_tbl[i], pos_tbl[i + 1] ) ;
	CpSnd_cw_vo_Req( ew, 81 ) ;
}

/*==============================================================*/
/*			A blast's hit, by step; gone at once while Sys's	*/
/*			akebono_timer is -1									*/
/*==============================================================*/
static void pshl2f2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2f2_int,
		pshl2f2_mov,
		pshl2f2_die,
		pshl2f2_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( Sys->akebono_timer == -1 ){
		w->pl_shl_adrs = 0 ;
		w->pl_shl_cnt -- ;
		Push_hitck( ew ) ;
		return ;
	}
	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him												*/
/*--------------------------------------------------------------*/
static void pshl2f2_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pshl2f_init_comn( ew, w, 0 ) ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 2 ) ;
	ew->xyz = w->xyz ;
	ew->jump_flag = 0 ;
	pshl2f_char_set( ew, 16 ) ;
	pshl2f2_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At the effect that set it (its unk_14) while that	*/
/*			is in its step 3, till its animation ends			*/
/*--------------------------------------------------------------*/
static void pshl2f2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *ef = ew->ef_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ef->routine_1 != 3 ) return ;
	ew->xyz = ef->xyz ;
	if( special_req_ck() ) return ;
	if( Sys->slow_busy_flag ) return ;
	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->be_flag = 2 ;
		ew->routine_0 ++ ;
	}
}

/*==============================================================*/
/*			Its hit: no longer his shot_w						*/
/*==============================================================*/
static void pshl2f2_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->be_flag = 2 ;
	w->pl_shl_adrs = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl2f2_ers( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( -- w->pl_shl_cnt == 0 ) w->pl_shl_adrs = 0 ;
	Push_hitck( ew ) ;
}

/*--------------------------------------------------------------*/
/*			A shot's first step: his data, the boxes flag says	*/
/*			(1, 2 and 4), his colours and facing, at full size	*/
/*--------------------------------------------------------------*/
static void pshl2f_init_comn( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 flag )
{
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = ( flag & 1 ) >> 0 ;
	ew->baigaeshi_ok = ( flag & 2 ) >> 1 ;
	ew->repel_ok = ( flag & 4 ) >> 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			A picture of his shots' set							*/
/*--------------------------------------------------------------*/
static void pshl2f_char_set( PLAYER_WORK *ew, Uint32 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, no ) ;
}

/*--------------------------------------------------------------*/
/*			On by its speeds, and its speeds by their changes	*/
/*--------------------------------------------------------------*/
static void pshl2f_rate_sub( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
}

/*--------------------------------------------------------------*/
/*			Whether the other side's fighter's attack meets		*/
/*			the grenade's body									*/
/*--------------------------------------------------------------*/
static int pshl2f_pl_atck_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *em ;
	HIT_BOX *at ;
	HIT_DATA *hd ;

	em = ew->master_id == 0 ? &player_work[1] : &player_work[0] ;
	if( em->code_ptr->atck_no ){
		at = &ew->head_tbl_ptr[ew->pat_tbl_ptr->head] ;
		hd = &em->atck_tbl_ptr[em->code_ptr->atck_no] ;
		if( hit_range_ck( ew, em, at, &hd->box ) == 1 ) return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
static void pshl2f_routine( PLAYER_WORK *ew, Sint8 r0, Sint8 r1, Sint8 r2, Sint8 r3 )
{
	ew->routine_0 = r0 ;
	ew->routine_1 = r1 ;
	ew->routine_2 = r2 ;
	ew->routine_3 = r3 ;
}

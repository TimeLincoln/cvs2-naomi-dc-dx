/* The Darkness Illusion's double: Morrigan's mirror image on the opponent's other side, drawn
   with her frames, which fades in and out while her move holds the opponent. */
#include "pl_act.h"
#include "effect.h"
#include "pl0e_def.h"

static void dark_move( PLAYER_WORK *ew ) ;
static void dark_int( PLAYER_WORK *ew ) ;
static void dark_mov( PLAYER_WORK *ew ) ;
static void dark_set_pos( PLAYER_WORK *ew ) ;
static void dark_die( PLAYER_WORK *ew ) ;
static void dark_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Darkness Illusion's double set					*/
/****************************************************************/
void darkness_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = dark_move ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->shell_no_death = 1 ;
		ew->obj_prio = 2 ;
	}
}

/*==============================================================*/
/*			Each frame, while her move goes on; her frame's		*/
/*			boxes as its own									*/
/*==============================================================*/
static void dark_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		dark_int,
		dark_mov,
		dark_die,
		dark_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type || w->routine_2 != 8 || w->pl_sp_kind != 6 ) Push_hitck( ew ) ;
	else {
		tbl[ew->routine_0]( ew ) ;
		ew->pat_tbl_ptr = ew->pat_tbl_top ;
	}
}

/*--------------------------------------------------------------*/
/*			Her data and frame, unseen at first					*/
/*--------------------------------------------------------------*/
static void dark_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->table_bin = w->table_bin ;
	ew->code_ptr = w->code_ptr ;
	ew->spr_no = w->spr_no ;
	pshl_tbl_set( ew, 1 ) ;
	ew->dir = ew->code_ptr->atck_no ;
	dark_set_pos( ew ) ;
	ew->draw_type = 0 ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->col.a = 0.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Faded in, her bats sent off once her frame says, and	*/
/*			faded out once the hold ends; its attack again at	*/
/*			each new one of her frame's							*/
/*--------------------------------------------------------------*/
static void dark_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL0E_LOCAL *lw = PL0E_LW( w ) ;

	ew->no_hit_flag = 0 ;
	switch( ew->routine_2 ){
	case 0 :
		ew->routine_2 ++ ;
		ew->timer1 = 0 ;
		ew->in_screen = 1 ;
		/* fall through */
	case 1 :
		ew->draw_type = OBJ_TRNSL ;
		ew->col.a = ew->timer1 / 40.0f * 1.0f ;
		ew->timer1 ++ ;
		if( ew->timer1 >= 40 ) ew->routine_2 ++ ;
		break ;
	case 2 :
		if( w->cg_prm ){
			ew->routine_2 ++ ;
			if( lw->illusion_char == 29 ) darkness_eff_set( ew, w, 0 ) ;
			else darkness_eff_set( ew, w, 1 ) ;
		}
		break ;
	case 3 :
		if( lw->hold_flag == 0 ){
			ew->routine_2 ++ ;
			ew->timer1 = 20 ;
		}
		break ;
	case 4 :
		ew->draw_type = OBJ_TRNSL ;
		ew->col.a = ew->timer1 / 20.0f * 1.0f ;
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ){
			ew->in_screen = 0 ;
			ew->routine_0 ++ ;
		}
		break ;
	}
	ew->code_ptr = w->code_ptr ;
	ew->spr_no = w->spr_no ;
	dark_set_pos( ew ) ;
	if( ew->dir != ew->code_ptr->atck_no ){
		ew->be_flag = 1 ;
		ew->dir = ew->code_ptr->atck_no ;
	}
}

/*--------------------------------------------------------------*/
/*			Facing her, as far past the opponent as she is		*/
/*			before it											*/
/*--------------------------------------------------------------*/
static void dark_set_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 dx ;

	ew->chr_dir = w->chr_dir ^ 1 ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	dx = w->xyz.x.w.h - em->xyz.x.w.h ;
	ew->xyz.x.w.h = em->xyz.x.w.h - dx ;
}

/*--------------------------------------------------------------*/
static void dark_die( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	ew->routine_0 ++ ;
}

/*--------------------------------------------------------------*/
static void dark_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

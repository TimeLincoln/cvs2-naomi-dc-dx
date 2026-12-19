/* Morrigan's bats as she leaves the Darkness Illusion: a work drawn from her pictures at her place,
   turned over and raised for its second type, gone once its animation ends. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void darkness_eff_main( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Set for work w, drawn as fighter pw, of type type;	*/
/*			its work returned									*/
/****************************************************************/
PLAYER_WORK *darkness_eff_set( PLAYER_WORK *w, PLAYER_WORK *pw, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = darkness_eff_main ;
		ew->master_add = pw ;
		ew->pl_type = pw->pl_type ;
		ew->pl_no = pw->pl_id ;
		ew->square_flag = 1 ;
		ew->obj_prio = pw->obj_prio ;
		ew->prio_level = pw->prio_level - 1 ;
		ew->ef_w = w ;
		ew->type = type ;
		ew->id = pw->pl_id ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
		ew->chr_dir = w->chr_dir ;
		ew->table_bin = w->table_bin ;
		ew->disp_ang = 0 ;
		if( ew->type ){
			ew->disp_ang = 0x8000 ;
			ew->xyz.y.w.h += ( int )( ew->scale.y * 128.0f ) ;
		}
		ew->color_flag = 1 ;
		ew->obj_color = w->obj_color ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: gone once its fighter's work is			*/
/*			another's; else drawn as the fighter, at w's place,	*/
/*			with its animation run to its end					*/
/*==============================================================*/
static void darkness_eff_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *mw = ew->ef_w ;
	PLAYER_WORK *w = ew->master_add ;
	Sint32 *tbl ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() ) return ;
	ew->xyz = mw->xyz ;
	if( ew->type ) ew->xyz.y.w.h += ( int )( ew->scale.y * 128.0f ) ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		tbl = ( Sint32 * )ew->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( tbl[3] + ew->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 6 ) ;
		break ;
	case 1 :
		ef_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		break ;
	case 2 :
		Push_work( ew ) ;
		break ;
	}
}

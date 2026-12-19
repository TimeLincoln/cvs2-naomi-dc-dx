/* Ryu's effects: the whirl on the floor under his air Shinkuu Tatsumaki, following him across
   until his move ends. */
#include "pl_char.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls00_move( PLAYER_WORK *ew ) ;
static void pls00_int( PLAYER_WORK *ew ) ;
static void pls00_mov( PLAYER_WORK *ew ) ;
static void pls00_die( PLAYER_WORK *ew ) ;
static void pls00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls00_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 0 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The whirl's work									*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls00_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->obj_prio = 2 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, with	*/
/*			OBJ_TRNSL_MODE, and its step run unless his		*/
/*			opponent's pl_special_req is set; gone once his work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void pls00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls00_int,
		pls00_mov,
		pls00_die,
		pls00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type | OBJ_TRNSL_MODE ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 0, below him on the floor	*/
/*==============================================================*/
static void pls00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h = w->land_pos ;
	ew->xyz.y.w.l = 0 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following him across; hidden once his pl_damage_flag	*/
/*			is set, picture 1 once his Shinkuu Tatsumaki's spin	*/
/*			is over												*/
/*==============================================================*/
static void pls00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	if( w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->routine_3 < 5 && w->pl_sp_kind == 5 ) return ;
	ew->routine_0 ++ ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 1 ) ;
}

/*==============================================================*/
/*			The end: once its picture has run out				*/
/*==============================================================*/
static void pls00_die( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		pls00_ers( ew ) ;
	}
	else ef_char_move( ew ) ;
}

static void pls00_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

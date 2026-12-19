/* Blanka's effects: the sparks of his Ground Shave Rolling, the glow over him as it starts and
   the bursts its roll gives off, each at twice its size while its cg_type is set. */
#include "pl_char.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls07_move( PLAYER_WORK *ew ) ;
static void pls07_int( PLAYER_WORK *ew ) ;
static void pls07_mov( PLAYER_WORK *ew ) ;
static void pls07_die( PLAYER_WORK *ew ) ;
static void pls07_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type: the Ground Shave's	*/
/*			glow (picture 78), then its bursts (72 to 74)		*/
/****************************************************************/
void pls07_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 78 ) ;
		break ;
	case 1 :
		free_set( w, 72 ) ;
		break ;
	case 2 :
		free_set( w, 73 ) ;
		break ;
	case 3 :
		free_set( w, 74 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A spark's work, with its picture					*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls07_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless his opponent's pl_special_req is	*/
/*			set; twice his size while its cg_type is set; gone	*/
/*			once his work is another fighter's					*/
/*==============================================================*/
static void pls07_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls07_int,
		pls07_mov,
		pls07_die,
		pls07_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
	if( ew->cg_type ){
		ew->scale.x *= 2.0f ;
		ew->scale.y *= 2.0f ;
	}
}

/*==============================================================*/
/*			The first step: its picture, at his place and way	*/
/*==============================================================*/
static void pls07_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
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
/*			The glow over him while his roll starts; a burst	*/
/*			above his height, 32 or 56 by its picture, while it	*/
/*			lasts; hidden after									*/
/*==============================================================*/
static void pls07_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->type != 78 ){
		if( ew->type != 72 ) ew->xyz.y.w.h = ( int )( ew->scale.y * 32.0f ) + w->xyz.y.w.h ;
		if( ew->type != 73 ) ew->xyz.y.w.h = ( int )( ew->scale.y * 56.0f ) + w->xyz.y.w.h ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		else ef_char_move( ew ) ;
	}
	else {
		ew->xyz = w->xyz ;
		ew->xyz.y.w.h += ( int )( ew->scale.y * 16.0f ) ;
		if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_3 > 4 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		else ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls07_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls07_ers( ew ) ;
}

static void pls07_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

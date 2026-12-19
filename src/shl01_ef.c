/* Ken's effects: the flame of his Shoryuken, set at his place and run on while he rises. */
#include "pl_char.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls01_move( PLAYER_WORK *ew ) ;
static void pls01_int( PLAYER_WORK *ew ) ;
static void pls01_mov( PLAYER_WORK *ew ) ;
static void pls01_die( PLAYER_WORK *ew ) ;
static void pls01_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type: the flame, picture	*/
/*			0 for type 0 and 2 for type 1						*/
/****************************************************************/
void pls01_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 0 ) ;
		break ;
	case 1 :
		free_set( w, 2 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The flame's work, with its picture					*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls01_move ;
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
/*			set; gone once his work is another fighter's		*/
/*==============================================================*/
static void pls01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls01_int,
		pls01_mov,
		pls01_die,
		pls01_ers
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
}

/*==============================================================*/
/*			The first step: its picture, at his place and way	*/
/*==============================================================*/
static void pls01_int( PLAYER_WORK *ew )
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
/*			Run on while its picture lasts and he is still in	*/
/*			his Shoryuken's rise; hidden after					*/
/*==============================================================*/
static void pls01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls01_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls01_ers( ew ) ;
}

static void pls01_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

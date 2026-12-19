/* Raiden's effects: a flash on him, picture 1 or 2, shown until his frame's cg_type is 2. Nothing
   in either program sets it; it sits between Yamazaki's effects and Rugal's. */
#include "pl_char.h"
#include "effect.h"

static void ef24_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef24_main( PLAYER_WORK *ew ) ;
static void ef24_init( PLAYER_WORK *ew ) ;
static void ef24_move( PLAYER_WORK *ew ) ;
static void ef24_die( PLAYER_WORK *ew ) ;
static void ef24_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A flash: type 0 picture 1, 1 picture 2				*/
/****************************************************************/
void shl24_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		ef24_set( w, 1 ) ;
		break ;
	case 1 :
		ef24_set( w, 2 ) ;
		break ;
	}
}

static void ef24_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = ef24_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
	}
}

/* each frame: drawn as he is, just behind him, unless his opponent is stopped; gone once his
   work is another fighter's */
static void ef24_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef24_init,
		ef24_move,
		ef24_die,
		ef24_free
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->draw_type = w->draw_type ;
	ew->draw_type = w->draw_type ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* picture type at his place, hidden for its first frame */
static void ef24_init( PLAYER_WORK *ew )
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
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* on him until his frame's cg_type is 2 */
static void ef24_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->in_screen = 1 ;
	if( w->cg_type == 2 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		ew->xyz = w->xyz ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef24_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ef24_free( ew ) ;
}

static void ef24_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

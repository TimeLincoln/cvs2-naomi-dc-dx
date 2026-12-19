/* Evil Ryu's effect: the mark at the middle of the screen after one of his moves. */
#include "work.h"
#include "pl_char.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls0f_fr4_move( PLAYER_WORK *ew ) ;
static void pls0f_fr4_int( PLAYER_WORK *ew ) ;
static void pls0f_fr4_mov( PLAYER_WORK *ew ) ;
static void pls0f_die( PLAYER_WORK *ew ) ;
static void pls0f_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls0f_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 0 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The mark's work										*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls0f_fr4_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, on its own layer, at	*/
/*			the screen's middle, 81 over his floor and with the	*/
/*			screen's shake; its step run every frame			*/
/*==============================================================*/
static void pls0f_fr4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0f_fr4_int,
		pls0f_fr4_mov,
		pls0f_die,
		pls0f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = 7 ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->xyz.x.w.h = scroll_work.center_x.w.h ;
	ew->xyz.y.w.h = scroll_work.shake_y / 2 + w->land_pos + 81 ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 0, unturned, for at least 10 frames */
static void pls0f_fr4_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->chr_dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->timer0 = 10 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/* hidden once its frames are up and Sys->akebono_timer is clear */
static void pls0f_fr4_mov( PLAYER_WORK *ew )
{
	if( ew->timer0 == 0 ){
		if( Sys->akebono_timer == 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
	}
	else ew->timer0 -- ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls0f_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls0f_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

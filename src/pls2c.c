/* Yun's effects: works drawn from his pictures at his size and colour, each kind by its own steps,
   among them one falling to his floor, one sliding off along it, and pictures at marks his frames
   and his shot's frames name. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"

static void pls2c_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void pls2c_die( PLAYER_WORK *ew ) ;
static void pls2c_ers( PLAYER_WORK *ew ) ;
static void pls2c_char_set( PLAYER_WORK *ew, int no ) ;

/****************************************************************/
/*			An effect of his, of kind type, piece no			*/
/****************************************************************/
void pls2c_set( PLAYER_WORK *w, Sint8 type, Sint8 type0 )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pls2c_move ;
		ew->type = type ;
		ew->type0 = type0 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->obj_color = w->obj_color ;
		ew->color_flag = 1 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = w->prio_level - 1 ;
		ew->xyz = w->xyz ;
	}
}

/* gone with his work; its steps wait while the opponent's pl_special_req is set */
static void pls2c_move( PLAYER_WORK *ew )
{
	static void ( *pls2c_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move,
		type05_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ) Push_work( ew ) ;
	else if( em->pl_special_req == 0 ) pls2c_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 5 at his place, with his voice 4 at	*/
/*			its frame's mark									*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *pls2c_ty00_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls2c_die,
		pls2c_ers
	} ;

	pls2c_ty00_tbl[ew->routine_0]( ew ) ;
}

static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	pls2c_char_set( ew, 5 ) ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void type00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else {
		ef_char_move( ew ) ;
		if( ew->cg_type == 1 ){
			ew->cg_type = 0 ;
			pl_speech( w, 4 ) ;
		}
	}
}

/*==============================================================*/
/*			Kind 1: picture 6 high beside him, falling to his	*/
/*			floor, then picture 7								*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *pls2c_ty01_tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pls2c_die,
		pls2c_ers
	} ;

	pls2c_ty01_tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	pls2c_char_set( ew, 6 ) ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ){
		ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 104.0f ) ;
		ew->rate_x = -0x40000 ;
	}
	else {
		ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 104.0f ) ;
		ew->rate_x = 0x40000 ;
	}
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y + 208.0f ) ;
	ew->rate_gx = 0 ;
	ew->rate_y = -0x80000 ;
	ew->rate_gy = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->routine_1 == 0 ){
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
		if( w->land_pos > ew->xyz.y.w.h ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = w->land_pos ;
			ew->xyz.y.w.l = 0 ;
			pls2c_char_set( ew, 7 ) ;
		}
		else ef_char_move( ew ) ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 2: picture 0 at his place, unseen till his		*/
/*			hit_flag is set, or gone once his cg_prm is not	*/
/*			17													*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *pls2c_ty02_tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pls2c_die,
		pls2c_ers
	} ;

	pls2c_ty02_tbl[ew->routine_0]( ew ) ;
}

static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 0 ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	pls2c_char_set( ew, 0 ) ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !ew->routine_3 ){
		if( w->hit_flag ){
			ew->routine_3 ++ ;
			ew->in_screen = 1 ;
		}
		else if( w->cg_prm != 17 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
	}
	else {
		ef_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kind 3: picture 4 beside him, at his speeds, till	*/
/*			it lands, then sliding on till it leaves the screen	*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *pls2c_ty03_tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pls2c_die,
		pls2c_ers
	} ;

	pls2c_ty03_tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	pls2c_char_set( ew, 4 ) ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = -1 ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = w->rate_x ;
	ew->rate_gx = w->rate_gx ;
	ew->rate_y = w->rate_y ;
	ew->rate_gy = w->rate_gy ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += ew->chr_dir == 0 ? -40 : 40 ;
	ew->xyz.y.w.h -= 39 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->routine_1 == 0 ){
		pl_rate_add( ew ) ;
		if( ew->xyz.y.w.h <= w->land_pos ){
			ew->xyz.y.w.h = w->land_pos ;
			ew->xyz.y.w.l = 0 ;
			ew->routine_1 ++ ;
			ew->cg_ctr = 1 ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( screen_lr_ck( ew ) == 0 ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
		}
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 4: at the mark his frame's pl_free names, its	*/
/*			picture, till its animation ends; again at the next	*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pls2c_die,
		pls2c_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 0 ;
	ew->table_bin = w->table_bin ;
	pls2c_char_set( ew, 8 ) ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = 1 ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type04_mov( PLAYER_WORK *ew )
{
	static Sint16 type04_pos_tbl[18][2] = {
		{ 0, 0 }, { -48, 0 }, { -76, 0 }, { -64, -2 }, { -42, -1 }, { -16, 0 }, { -64, 0 }, { -48, -3 }, { -44, -2 },
		{ -58, -2 }, { -36, -1 }, { -32, -1 }, { -68, -3 }, { -64, -2 }, { -86, -1 }, { -50, -1 }, { -24, -1 }, { -36, -1 },
	} ;
	static Uint8 char_tbl[18] = { 8, 8, 8, 9, 9, 9, 9, 10, 8, 8, 8, 8, 10, 9, 9, 8, 8, 8 } ;
	PLAYER_WORK *w = ew->master_add ;
	Sint8 no ;

	if( !ew->routine_1 ){
		if( w->pl_damage_flag ) ew->routine_1 = 0 ;
		else if( ( no = w->code_ptr->pl_free ) ){
			ew->routine_1 ++ ;
			ew->in_screen = 1 ;
			ew->xyz = w->xyz ;
			ew->chr_dir = w->chr_dir ;
			if( ew->chr_dir == 0 ) ew->xyz.x.w.h += type04_pos_tbl[no][0] ;
			else ew->xyz.x.w.h -= type04_pos_tbl[no][0] ;
			ew->xyz.y.w.h += type04_pos_tbl[no][1] ;
			pls2c_char_set( ew, char_tbl[no] ) ;
		}
	}
	else {
		ef_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_1 = 0 ;
			ew->in_screen = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kind 5: picture 8 at the mark his shot's frame's	*/
/*			unk_0c names, again at the next; gone with it		*/
/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		pls2c_die,
		pls2c_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->in_screen = 0 ;
	ew->table_bin = w->table_bin ;
	pls2c_char_set( ew, 8 ) ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = 1 ;
	ew->obj_color = w->obj_color ;
	ew->color_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type05_mov( PLAYER_WORK *ew )
{
	static Sint16 type05_pos_tbl[6][2] = { { 0, 0 }, { -44, -2 }, { -54, -1 }, { -36, -1 }, { -32, 1 }, { -43, -3 } } ;
	PLAYER_WORK *shl = ew->master_add->pl_shl_adrs ;
	Sint8 chr_no ;

	if( !ew->routine_1 ){
		if( shl->routine_0 >= 2 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
			return ;
		}
		if( ( chr_no = shl->code_ptr->pl_free ) ){
			ew->routine_1 ++ ;
			ew->in_screen = 1 ;
			ew->xyz = shl->xyz ;
			ew->chr_dir = shl->chr_dir ;
			if( ew->chr_dir ) ew->xyz.x.w.h += type05_pos_tbl[chr_no][0] ;
			else ew->xyz.x.w.h -= type05_pos_tbl[chr_no][0] ;
			ew->xyz.y.w.h += type05_pos_tbl[chr_no][1] ;
			pls2c_char_set( ew, 8 ) ;
		}
	}
	else {
		ef_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_1 = 0 ;
			ew->in_screen = 0 ;
		}
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls2c_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls2c_ers( ew ) ;
}

static void pls2c_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* his picture no */
static void pls2c_char_set( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, no ) ;
}

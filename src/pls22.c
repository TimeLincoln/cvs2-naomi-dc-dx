/* Joe's effects: works drawn from his pictures at his size and colour, each kind by its own steps:
   those on one of his tornados, at its place till it ends (0 to 2, 5 and 6), one thrown off from
   him (3), one by him in his moves 7 and 8 (4), and his level 3 super combo's (ef2). */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

static void pls22_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type01_die( PLAYER_WORK *ew ) ;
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
static void type05_die( PLAYER_WORK *ew ) ;
static void pls22_die( PLAYER_WORK *ew ) ;
static void pls22_ers( PLAYER_WORK *ew ) ;
static void pls22_move2( PLAYER_WORK *ew ) ;
static void pls22_int2( PLAYER_WORK *ew ) ;
static void pls22_mov2( PLAYER_WORK *ew ) ;
static void pls22_init_comn( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pls22_char_set( PLAYER_WORK *ew, int no ) ;

/****************************************************************/
/*			An effect of his, of kind type						*/
/****************************************************************/
PLAYER_WORK *pls22_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pls22_move ;
		ew->type = type ;
		ew->type0 = no ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = w->prio_level - 1 ;
	}
	return ew ;
}

/* one on his shot sw, which it follows (unk_14) */
PLAYER_WORK *pls22_set2( PLAYER_WORK *sw, Uint8 type )
{
	PLAYER_WORK *ew ;
	PLAYER_WORK *w ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pls22_move ;
		ew->type = type ;
		w = sw->master_add ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->ef_w = sw ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = w->prio_level - 1 ;
	}
	return ew ;
}

/* his level 3 super combo's, number no */
PLAYER_WORK *pls22_cyc_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pls22_move2 ;
		ew->type = no ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = w->prio_level - 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each kind's steps, still while a super combo stops	*/
/*			the screen											*/
/*==============================================================*/
static void pls22_move( PLAYER_WORK *ew )
{
	static void ( *pls22_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move,
		type05_move,
		type05_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
	}
	else {
		if( special_req_ck() == 0 ) pls22_jmp_tbl[ew->type]( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 0: picture 6 on the shot, behind him			*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *type00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls22_die,
		pls22_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = -1 ;
	type00_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = ew->ef_w ;

	ew->routine_0 ++ ;
	pls22_init_comn( ew, w ) ;
	pls22_char_set( ew, 6 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = sw->xyz ;
	ew->timer1 = ew->timer0 = 10 ;
}

/* at the shot's place till it ends */
static void type00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	ew->xyz = sw->xyz ;
	ef_char_move( ew ) ;
	if( sw->routine_0 >= 2 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1: picture 7 on the shot, drawn as it is		*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		type01_die,
		pls22_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = ew->ef_w ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = sw->obj_prio ;
	ew->prio_level = sw->prio_level ;
	tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = ew->ef_w ;

	ew->routine_0 ++ ;
	pls22_init_comn( ew, w ) ;
	pls22_char_set( ew, 7 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = sw->xyz ;
	ew->timer0 = 60 ;
	ew->timer1 = -1 ;
	type01_mov( ew ) ;
}

/* at the shot's place, while it is not stopped by a hit, till it ends: then 20 frames at most
   unless its hit_flag is 1 */
static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	ew->xyz = sw->xyz ;
	if( sw->hs_timer2 == 0 ){
		ef_char_move( ew ) ;
		if( ew->timer0 > 0 ) ew->timer0 -- ;
		if( sw->routine_0 >= 2 ){
			if( sw->hit_flag != 1 && ew->timer0 > 20 ) ew->timer0 = 20 ;
			ew->routine_0 ++ ;
		}
	}
}

/* its frames left, then faded out over 16 */
static void type01_die( PLAYER_WORK *ew )
{
	if( ew->timer1 == -1 ){
		if( -- ew->timer0 <= 0 ){
			ew->timer0 = 16 ;
			ew->timer1 = 16 ;
		}
		else ef_char_move( ew ) ;
	}
	else if( -- ew->timer0 <= 0 ) Push_work( ew ) ;
	else {
		ef_char_move( ew ) ;
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = ( Float )ew->timer0 * ( 1.0f / ( Float )ew->timer1 ) ;
	}
}

/*==============================================================*/
/*			Kind 2: picture 8 on the shot, 8 before it			*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pls22_die,
		pls22_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = -1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = ew->ef_w ;

	ew->routine_0 ++ ;
	pls22_init_comn( ew, w ) ;
	pls22_char_set( ew, 8 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = sw->xyz ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 8.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 8.0f ) ;
	ew->timer1 = ew->timer0 = 10 ;
	type02_mov( ew ) ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	ew->xyz = sw->xyz ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 8.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 8.0f ) ;
	ef_char_move( ew ) ;
	if( sw->routine_0 >= 2 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 3: thrown off from him, picture 6 or 8 by its	*/
/*			number's bit 0, for 16 or 28 frames by bit 7		*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pls22_die,
		pls22_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = -1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int x ;

	ew->routine_0 ++ ;
	pls22_init_comn( ew, w ) ;
	pls22_char_set( ew, ( ew->type0 & 1 ) == 0 ? 6 : 8 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ( ew->type0 & 1 ) == 0 ) x = w->scale.x * 64.0f ;
	else x = ew->scale.x * 56.0f ;
	if( ew->chr_dir == 0 ) x = -x ;
	ew->xyz.x.w.h += x ;
	if( ( ew->type0 & 0x80 ) == 0 ){
		ew->rate_x = ew->chr_dir == 0 ? -0x30000 : 0x30000 ;
		ew->timer0 = 16 ;
	}
	else {
		ew->rate_x = ew->chr_dir == 0 ? -0x30000 : 0x30000 ;
		ew->timer0 = 28 ;
	}
	ew->timer1 = 10 ;
	type03_mov( ew ) ;
}

/* moving in x for its frames, then faded out over 10 */
static void type03_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->timer0 = ew->timer1 ;
	}
}

/*==============================================================*/
/*			Kind 4: picture 9 at his place through his moves 7	*/
/*			and 8												*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pls22_ers,
		pls22_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	pls22_init_comn( ew, w ) ;
	pls22_char_set( ew, 9 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	type04_mov( ew ) ;
}

/* freed when its animation or his move ends; still while he stops at a hit */
static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 && w->routine_2 != 8 ) Push_work( ew ) ;
	else if( w->hs_timer2 == 0 ) ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kinds 5 and 6: picture 7 on the shot, 72 before him	*/
/*			in front (5) or 48 behind him facing back (6)		*/
/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		type05_die,
		pls22_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

static void type05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int x ;

	ew->routine_0 ++ ;
	pls22_init_comn( ew, w ) ;
	pls22_char_set( ew, 7 ) ;
	ew->chr_dir = w->chr_dir ;
	if( ew->type == 5 ){
		ew->chr_dir = w->chr_dir ;
		x = w->scale.x * 72.0f ;
		ew->obj_prio = 4 ;
		ew->prio_level = w->prio_level + 1 ;
	}
	else {
		ew->chr_dir = w->chr_dir ^ 1 ;
		x = -( int )( w->scale.x * 48.0f ) ;
		ew->obj_prio = 2 ;
		ew->prio_level = w->prio_level - 1 ;
	}
	if( w->chr_dir == 0 ) x = -x ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += x ;
	ew->timer0 = 60 ;
	ew->timer1 = -1 ;
	type05_mov( ew ) ;
}

/* till the shot ends, while it is not stopped by a hit; at once when his pl_damage_flag is set */
static void type05_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw = ew->ef_w ;

	if( w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer0 = 0 ;
		return ;
	}
	if( sw->hs_timer2 ) return ;
	ef_char_move( ew ) ;
	if( ew->timer0 > 0 ) ew->timer0 -- ;
	if( sw->routine_0 >= 2 ) ew->routine_0 ++ ;
}

static void type05_die( PLAYER_WORK *ew )
{
	if( ew->timer1 == -1 ){
		if( -- ew->timer0 <= 0 ){
			ew->timer0 = 16 ;
			ew->timer1 = 16 ;
		}
		else ef_char_move( ew ) ;
	}
	else if( -- ew->timer0 <= 0 ) Push_work( ew ) ;
	else {
		ef_char_move( ew ) ;
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = ( Float )ew->timer0 * ( 1.0f / ( Float )ew->timer1 ) ;
	}
}

/* faded out over timer1's frames */
static void pls22_die( PLAYER_WORK *ew )
{
	if( -- ew->timer0 <= 0 ) Push_work( ew ) ;
	else {
		ef_char_move( ew ) ;
		ew->draw_type |= OBJ_TRNSL ;
		ew->col.a = ( Float )ew->timer0 * ( 1.0f / ( Float )ew->timer1 ) ;
	}
}

static void pls22_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			His level 3 super combo's: picture 2, 6 before him	*/
/*			facing back, till its animation ends				*/
/*==============================================================*/
static void pls22_move2( PLAYER_WORK *ew )
{
	static void ( *pls222_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls22_int2,
		pls22_mov2,
		pls22_die,
		pls22_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
	}
	else {
		if( special_req_ck() == 0 ) pls222_jmp_tbl[ew->routine_0]( ew ) ;
	}
}

static void pls22_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	pls22_init_comn( ew, w ) ;
	pls22_char_set( ew, 2 ) ;
	ew->chr_dir = w->chr_dir ^ 1 ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 6.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 6.0f ) ;
}

static void pls22_mov2( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The first step's share: his data, colour and size	*/
/*==============================================================*/
static void pls22_init_comn( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_1 = 0 ;
	ew->in_screen = 1 ;
	ew->dir = 0 ;
	ew->table_bin = w->table_bin ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* his picture no */
static void pls22_char_set( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, no ) ;
}

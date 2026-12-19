/* Rolento's effects: works drawn from his pictures, each kind by its own steps (0 to 7), the part
   of him his frames name, and four puffs round a fighter at its frame's places. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "pl2f_def.h"

/* where each of the four puffs stands, by the fighter's frame */
typedef struct PUFF_POS {
	Sint16	x, y ;
} PUFF_POS ;

/* a frame's four puff places */
typedef struct PUFF_SET {
	PUFF_POS	pos[4] ;
} PUFF_SET ;

/* a puff's first frames while it lasts and as it ends */
typedef struct PUFF_NO {
	Uint8	*loop ;
	Uint8	*end ;
} PUFF_NO ;

/* the puffs' pictures and their tint */
typedef struct PUFF_DATA {
	PUFF_NO	*no ;
	Uint32	col ;
	Uint32	unk_08 ;
	Uint32	unk_0c ;
} PUFF_DATA ;

/* a puff's own work, over the fighter's fields from 094 */
typedef struct PUFF_WORK {
	Sint32	loop ;	/* 000: the first frame while it lasts */
	Sint32	end ;	/* 004: the first frame as it ends */
} PUFF_WORK ;
#define PUFF_WK( w )	( ( PUFF_WORK * )&( w )->rate_y )

static void pls2f_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type00_mv00( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type02_mv00( PLAYER_WORK *ew ) ;
static void type02_mv01( PLAYER_WORK *ew ) ;
static void type02_mv02( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type03_mv00( PLAYER_WORK *ew ) ;
static void type03_mv01( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void type05_mv00( PLAYER_WORK *ew ) ;
static void type05_mv01( PLAYER_WORK *ew ) ;
static void type05_mv02( PLAYER_WORK *ew ) ;
static void type05_pos_set( PLAYER_WORK *ew ) ;
static void type05_rate_set( PLAYER_WORK *ew ) ;
static void type06_move( PLAYER_WORK *ew ) ;
static void type06_int( PLAYER_WORK *ew ) ;
static void type06_mov( PLAYER_WORK *ew ) ;
static void type06_mv00( PLAYER_WORK *ew ) ;
static void type06_mv01( PLAYER_WORK *ew ) ;
static void type06_mv02( PLAYER_WORK *ew ) ;
static void type06_mv03( PLAYER_WORK *ew ) ;
static void type07_move( PLAYER_WORK *ew ) ;
static void type07_int( PLAYER_WORK *ew ) ;
static void type07_mov( PLAYER_WORK *ew ) ;
static void pls2f_die( PLAYER_WORK *ew ) ;
static void pls2f_ers( PLAYER_WORK *ew ) ;
static void pls2f_char_set( PLAYER_WORK *ew, int no ) ;
static void pls2f_init_comn( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pls2f_mv_com00( PLAYER_WORK *ew ) ;
static void pls2f_rate_sub( PLAYER_WORK *ew ) ;
static void free_move( PLAYER_WORK *ew ) ;
static void free_int( PLAYER_WORK *ew ) ;
static void free_mov( PLAYER_WORK *ew ) ;
static void efct_die( PLAYER_WORK *ew ) ;
static void free_char_set( PLAYER_WORK *ew ) ;
static void ef2f_fire_move( PLAYER_WORK *ew ) ;
static void ef2f_fire_int( PLAYER_WORK *ew ) ;
static void ef2f_fire_mov( PLAYER_WORK *ew ) ;
static void ef2f_fire_die( PLAYER_WORK *ew ) ;
static void ef2f_fire_sub_ini( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The dust of his dash, every eighth frame or at its	*/
/*			end													*/
/****************************************************************/
PLAYER_WORK *pl2f_wire_efct( PLAYER_WORK *w, Uint8 end )
{
	PLAYER_WORK *ew ;

	PL2F_LW( w )->ef_cnt ++ ;
	if( end == 0 && ( PL2F_LW( w )->ef_cnt & 7 ) ) return NULL ;
	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pls2f_move ;
		ew->type = 1 ;
		ew->dir = end == 0 ? 78 : 75 ;
		ew->xyz.x.l = w->xyz.x.l + PL2F_LW( w )->dash_x ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->obj_prio = 5 ;
		ew->prio_level = w->prio_level + 1 ;
	}
	return ew ;
}

/****************************************************************/
/*			An effect of his, of kind type						*/
/****************************************************************/
PLAYER_WORK *pls2f_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pls2f_move ;
		ew->type = type ;
		ew->type0 = no ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->obj_prio = 2 ;
		ew->prio_level = w->prio_level - 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Gone with his work; the steps wait while the		*/
/*			opponent's pl_special_req is set						*/
/*==============================================================*/
static void pls2f_move( PLAYER_WORK *ew )
{
	static void ( *pls2f_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move,
		type05_move,
		type06_move,
		type07_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ) Push_work( ew ) ;
	else if( em->pl_special_req == 0 ) pls2f_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 86 ahead of him, no further than	*/
/*			160 past the screen's edge; picture 87 once his		*/
/*			dash's grab has slammed the opponent				*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *type00_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls2f_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = w->prio_level + 1 ;
	type00_move_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	SCR_WORK *sw = &scroll_work ;
	Sint16 x, lim ;

	pls2f_init_comn( ew, w ) ;
	ew->dir = 0 ;
	pls2f_char_set( ew, 86 ) ;
	if( w->chr_dir == 0 ){
		x = w->xyz.x.w.h - 64 ;
		lim = sw->limit_l - 160 ;
		if( x <= lim ) x = lim ;
	}
	else {
		x = w->xyz.x.w.h + 64 ;
		lim = sw->limit_r + 160 ;
		if( x >= lim ) x = lim ;
	}
	ew->xyz.x.w.h = x ;
	ew->xyz.y.w.h = w->land_pos + 240 ;
}

static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *type00_mv_jmp[] )( PLAYER_WORK *ew ) = {
		type00_mv00,
		pls2f_mv_com00
	} ;

	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	type00_mv_jmp[ew->routine_1]( ew ) ;
}

static void type00_mv00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( PL2F_LW( w )->slam_flag == 1 ){
		ew->routine_1 ++ ;
		pls2f_char_set( ew, 87 ) ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 1: his dash's dust, picture dir, run once		*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *type01_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pls2f_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 5 ;
	ew->prio_level = w->prio_level + 1 ;
	type01_move_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	pls2f_init_comn( ew, ew->master_add ) ;
	pls2f_char_set( ew, ew->dir ) ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	pls2f_mv_com00( ew ) ;
}

/*==============================================================*/
/*			Kind 2: picture 79 thrown from his hand toward the	*/
/*			opponent, bouncing twice and sparking as it lands	*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *type02_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pls2f_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = w->prio_level - 1 ;
	type02_move_jmp_tbl[ew->routine_0]( ew ) ;
	ew->obj_color = w->obj_color ;
	if( PL2F_LW( w )->ef_col_flag == 1 ) ew->obj_color += 2 ;
}

static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls2f_init_comn( ew, w ) ;
	ew->dir = 0 ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - 51 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 51 ;
	ew->xyz.y.w.h = w->land_pos + 59 ;
	ew->rate_x = ( em->xyz.x.l - w->xyz.x.l ) >> 6 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x30000 ;
	ew->rate_gy = -0xa000 ;
	pls2f_char_set( ew, 79 ) ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	static void ( *type02_mv_jmp[] )( PLAYER_WORK *ew ) = {
		type02_mv00,
		type02_mv01,
		type02_mv02
	} ;

	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	type02_mv_jmp[ew->routine_1]( ew ) ;
}

static void type02_mv00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls2f_rate_sub( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->rate_x = ( em->xyz.x.l - w->xyz.x.l ) >> 6 ;
		ew->rate_y = 0x40000 ;
		ew->rate_gy = -0x8000 ;
	}
	ef_char_move( ew ) ;
}

static void type02_mv01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls2f_rate_sub( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->rate_x = ( em->xyz.x.l - w->xyz.x.l ) >> 7 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x4000 ;
	}
	ef_char_move( ew ) ;
}

static void type02_mv02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls2f_rate_sub( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_0 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl2f1_exp0_pull( ew ) ;
		pshl2f1_exp1_pull( ew ) ;
		pshl2f1_exp1_pull( ew ) ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 3: picture dir, then the picture two on		*/
/*			once his animation has ended						*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *type03_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pls2f_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = w->prio_level - 1 ;
	type03_move_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	pls2f_init_comn( ew, ew->master_add ) ;
	pls2f_char_set( ew, ew->dir ) ;
}

static void type03_mov( PLAYER_WORK *ew )
{
	if( ew->routine_1 == 0 ) type03_mv00( ew ) ;
	else type03_mv01( ew ) ;
}

static void type03_mv00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		ew->dir += 2 ;
		pls2f_char_set( ew, ew->dir ) ;
	}
	else ef_char_move( ew ) ;
}

static void type03_mv01( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 4: picture dir, run on							*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *type04_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pls2f_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = w->prio_level - 1 ;
	type04_move_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type04_int( PLAYER_WORK *ew )
{
	pls2f_init_comn( ew, ew->master_add ) ;
	pls2f_char_set( ew, ew->dir ) ;
}

static void type04_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 5: picture 83 to 85 (by type0) at the		*/
/*			opponent's place his frame holds, sparking as it	*/
/*			goes; flung off at a speed picked at random			*/
/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *type05_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		pls2f_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = w->prio_level - 1 ;
	type05_move_jmp_tbl[ew->routine_0]( ew ) ;
	ew->obj_color = w->obj_color ;
	if( PL2F_LW( w )->ef_col_flag == 1 ) ew->obj_color += 2 ;
}

static void type05_int( PLAYER_WORK *ew )
{
	static Sint32 spd[][2] = {
		{ 0, 0 }, { -0x70000, -0x20000 }, { -0x110000, -0x30000 }
	} ;
	static Uint8 no[] = { 83, 84, 85 } ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls2f_init_comn( ew, w ) ;
	ew->in_screen = 0 ;
	ew->xyz.x.w.h = em->xyz.x.w.h + ( em->chr_dir ? -8 : 8 ) ;
	ew->xyz.y.w.h = em->xyz.y.w.h + 79 ;
	ew->dir = no[ew->type0] ;
	pls2f_char_set( ew, ew->dir ) ;
	ew->rate_x = spd[ew->type0][0] ;
	ew->rate_y = spd[ew->type0][1] ;
	ew->rate_gx = 0 ;
	ew->rate_gy = 0 ;
	ew->timer0 = 40 ;
}

static void type05_mov( PLAYER_WORK *ew )
{
	static void ( *type05_mv_jmp[] )( PLAYER_WORK *ew ) = {
		type05_mv00,
		type05_mv01,
		type05_mv02,
		pls2f_mv_com00
	} ;

	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else {
		ew->in_screen = 1 ;
		type05_mv_jmp[ew->routine_1]( ew ) ;
	}
}

static void type05_mv00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;

	if( -- ew->timer0 < 0 ){
		ew->routine_1 ++ ;
		if( em->down_flag == 0 ){
			ew->routine_1 ++ ;
			ew->timer0 = 24 ;
			type05_rate_set( ew ) ;
			return ;
		}
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		x = ( Rnd() & 63 ) - 32 ;
		ef_bomb_set( ew, x, ( Rnd() & 63 ) - 32 ) ;
		if( ew->type0 == 0 ) pl_explose_sd( em ) ;
		return ;
	}
	if( w->routine_1 == 3 ){
		ew->routine_1 = 2 ;
		ew->timer0 = 24 ;
		type05_rate_set( ew ) ;
		return ;
	}
	type05_pos_set( ew ) ;
	ef_char_move( ew ) ;
}

static void type05_mv01( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag >= 0 ) ef_char_move( ew ) ;
	else ew->routine_0 ++ ;
}

static void type05_mv02( PLAYER_WORK *ew )
{
	if( -- ew->timer0 >= 0 ){
		pls2f_rate_sub( ew ) ;
		ef_char_move( ew ) ;
	}
	else ew->routine_0 ++ ;
}

/* at the opponent, by the place his frame holds him at */
static void type05_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em ;
	PL_DATA_HEAD *hd ;
	Sint32 *tbl ;
	CATCH_POS *cp ;
	Sint16 x ;

	em = w->vs_player ;
	hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	tbl = ( Sint32 * )( hd->catch_pos_tbl + w->table_bin->bin_hit ) ;
	cp = ( CATCH_POS * )( tbl[em->pl_type] + w->table_bin->bin_hit ) ;
	cp += w->code_ptr->catch_no ;
	ew->chr_dir = em->chr_dir ;
	x = ( Sint16 )( ew->rate_x >> 16 ) + cp->x ;
	if( ew->chr_dir != 0 ) x = -x ;
	ew->xyz.x.w.h = em->xyz.x.w.h + x ;
	ew->xyz.y.w.h = em->xyz.y.w.h + cp->y + ( Sint16 )( ew->rate_y >> 16 ) ;
}

/* one of four speeds, at random */
static void type05_rate_set( PLAYER_WORK *ew )
{
	static Sint32 spd[][4] = {
		{ 0x30000, -0x1000, 0xa0000, -0x8000 },
		{ 0x60000, 0x2000, 0xb0000, -0x8000 },
		{ -0x30000, -0x3000, 0xc0000, -0x8000 },
		{ -0x60000, 0x1000, 0x80000, -0x8000 }
	} ;
	Sint8 i = Rnd() & 3 ;

	ew->rate_x = spd[i][0] ;
	ew->rate_gx = spd[i][1] ;
	ew->rate_y = spd[i][2] ;
	ew->rate_gy = spd[i][3] ;
}

/*==============================================================*/
/*			Kind 6: picture 79 thrown toward the opponent,		*/
/*			bouncing twice, then a blow's spark and a sound;	*/
/*			gone at once once Sys->akebono_timer is -1				*/
/*==============================================================*/
static void type06_move( PLAYER_WORK *ew )
{
	static void ( *type06_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type06_int,
		type06_mov,
		pls2f_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = w->prio_level - 1 ;
	if( Sys->akebono_timer == -1 ){
		Push_work( ew ) ;
		return ;
	}
	type06_move_jmp_tbl[ew->routine_0]( ew ) ;
}

static void type06_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls2f_init_comn( ew, w ) ;
	ew->dir = 0 ;
	pls2f_char_set( ew, 79 ) ;
	ew->rate_x = ( em->xyz.x.l - w->xyz.x.l ) >> 7 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x30000 ;
	ew->rate_gy = -0xa000 ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - 51 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 51 ;
	ew->xyz.y.w.h = w->land_pos + 59 ;
}

static void type06_mov( PLAYER_WORK *ew )
{
	static void ( *type06_mv_jmp[] )( PLAYER_WORK *ew ) = {
		type06_mv00,
		type06_mv01,
		type06_mv02,
		type06_mv03
	} ;

	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( special_req_ck() == 0 ) type06_mv_jmp[ew->routine_1]( ew ) ;
}

static void type06_mv00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls2f_rate_sub( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->rate_x = ( em->xyz.x.l - w->xyz.x.l ) >> 7 ;
		ew->rate_y = 0x40000 ;
		ew->rate_gy = -0x8000 ;
	}
	ef_char_move( ew ) ;
}

static void type06_mv01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls2f_rate_sub( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->rate_x = ( em->xyz.x.l - w->xyz.x.l ) >> 8 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x4000 ;
	}
	ef_char_move( ew ) ;
}

static void type06_mv02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls2f_rate_sub( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		CpSnd_cw_vo_Req( ew, 81 ) ;
		ew->timer0 = 8 ;
		ef_bomb_set( ew, 0, 0 ) ;
	}
	else ef_char_move( ew ) ;
}

static void type06_mv03( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	if( -- ew->timer0 <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
}

/*==============================================================*/
/*			Kind 7: picture 79 thrown straight up from his		*/
/*			hand, sparking as it lands							*/
/*==============================================================*/
static void type07_move( PLAYER_WORK *ew )
{
	static void ( *type07_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type07_int,
		type07_mov,
		pls2f_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->obj_prio = 2 ;
	ew->prio_level = w->prio_level - 1 ;
	type07_move_jmp_tbl[ew->routine_0]( ew ) ;
	ew->obj_color = w->obj_color ;
	if( PL2F_LW( w )->ef_col_flag == 1 ) ew->obj_color += 2 ;
}

static void type07_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls2f_init_comn( ew, w ) ;
	ew->dir = 0 ;
	pls2f_char_set( ew, 79 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x60000 ;
	ew->rate_gy = -0xa000 ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - 51 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 51 ;
	ew->xyz.y.w.h = w->land_pos + 59 ;
}

static void type07_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	pls2f_rate_sub( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_0 ++ ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		pshl2f1_exp0_pull( ew ) ;
		pshl2f1_exp1_pull( ew ) ;
		pshl2f1_exp1_pull( ew ) ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls2f_die( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

static void pls2f_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			What the kinds share								*/
/*==============================================================*/
/* picture no of his effects' pictures */
static void pls2f_char_set( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, no ) ;
}

/* shown, in his data, way and colours, at his size */
static void pls2f_init_comn( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->table_bin = w->table_bin ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
}

/* run on, and ended with its animation */
static void pls2f_mv_com00( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/* moved by its speed, and its speed by its pull */
static void pls2f_rate_sub( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
}

/****************************************************************/
/*			His part his frames name, set up when he comes in	*/
/****************************************************************/
PLAYER_WORK *efct2f_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->jmp_addr = free_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Drawn as he is, just behind him; its step waits		*/
/*			while the opponent's pl_special_req is set			*/
/*==============================================================*/
static void free_move( PLAYER_WORK *ew )
{
	static void ( *free_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		free_int,
		free_mov,
		efct_die,
		pls2f_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) free_jmp_tbl[ew->routine_0]( ew ) ;
}

static void free_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls2f_init_comn( ew, w ) ;
	free_char_set( ew ) ;
	ew->xyz = w->xyz ;
}

/* following him; gone once his work is another fighter's */
static void free_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ) Push_work( ew ) ;
	else {
		free_char_set( ew ) ;
		ew->chr_dir = w->chr_dir ;
		ew->xyz = w->xyz ;
	}
}

static void efct_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls2f_ers( ew ) ;
}

/* the picture his frame names: shown and started when it changes, run on while it doesn't,
   hidden for none */
static void free_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	if( w->code_ptr->free_no ){
		ew->in_screen = 1 ;
		if( ew->dir == w->code_ptr->free_no ) ef_char_move( ew ) ;
		else {
			ew->dir = w->code_ptr->free_no ;
			ef_char_set( ew, tbl, w->code_ptr->free_no ) ;
		}
	}
	else {
		ew->in_screen = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			Four puffs round a fighter, at its frame's places,	*/
/*			till it lands or they are put out					*/
/****************************************************************/
static Uint8 puff_no[] = { 64, 72, 48, 56 } ;
static PUFF_NO puff_no0[4] = {
	{ &puff_no[0], &puff_no[1] }, { &puff_no[0], &puff_no[1] }, { &puff_no[2], &puff_no[3] }, { &puff_no[2], &puff_no[3] }
} ;
static PUFF_DATA puff_data = { puff_no0, 0xffff9f15, 0xff500000, 0xff500000 } ;

void Rolent_fire_pull( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		ew->jmp_addr = ef2f_fire_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->draw_type = OBJ_POS ;
		ew->id = i ;
		ew->unk_8d = 0 ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = -1 ;
	}
	w->elem_disp = 1 ;
}

static void ef2f_fire_move( PLAYER_WORK *ew )
{
	static void ( *ef2f_fire_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		ef2f_fire_int,
		ef2f_fire_mov,
		ef2f_fire_die,
		pls2f_ers
	} ;

	ef2f_fire_jmp_tbl[ew->routine_0]( ew ) ;
}

/* its pictures and its tint */
static void ef2f_fire_int( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	PUFF_WK( ew )->loop = *puff_data.no[ew->id].loop ;
	PUFF_WK( ew )->end = *puff_data.no[ew->id].end ;
	ew->chr_dir = 0 ;
	ef2f_fire_sub_ini( ew ) ;
	ew->draw_type |= OBJ_FADE ;
	ew->col.r = ( puff_data.col >> 16 & 0xff ) / 255.0f ;
	ew->col.g = ( puff_data.col >> 8 & 0xff ) / 255.0f ;
	ew->col.b = ( puff_data.col & 0xff ) / 255.0f ;
	ew->draw_type |= OBJ_SCALE ;
	ew->scale.x = 4.0f ;
	ew->scale.y = 4.0f ;
	ew->scale.z = 4.0f ;
	ew->type0 = PUFF_WK( ew )->loop ;
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	ew->in_screen = 1 ;
}

/* round the fighter while it is in the air and they are lit; then their last frames */
static void ef2f_fire_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 no ;

	if( w->jump_flag == 0 || w->elem_disp == 0 ){
		w->elem_disp = 0 ;
		ef2f_fire_sub_ini( ew ) ;
		no = PUFF_WK( ew )->end ;
		ew->obj_no = ( Uint8 )no + ew->timer1 ;
		ew->obj = effect_head->obj[( Uint8 )no + ew->timer1] ;
		ew->timer1 ++ ;
		if( ew->timer1 >= 8 ){
			ew->in_screen = 0 ;
			ew->routine_0 ++ ;
		}
	}
	else {
		ew->timer0 ++ ;
		if( ew->timer0 >= 8 ) ew->timer0 = 0 ;
		ef2f_fire_sub_ini( ew ) ;
		no = PUFF_WK( ew )->loop ;
		ew->obj_no = ( Uint8 )no + ew->timer0 ;
		ew->obj = effect_head->obj[( Uint8 )no + ew->timer0] ;
	}
}

static void ef2f_fire_die( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	pls2f_ers( ew ) ;
}

/* at the fighter, by its frame's place for this puff */
static void ef2f_fire_sub_ini( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Uint8 no = w->code_ptr->ef_pos_no ;
	PL_DATA_HEAD *hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	PUFF_SET *set = ( PUFF_SET * )( hd->ef_pos_tbl + w->table_bin->bin_hit ) ;
	Sint8 rl ;

	set += no ;
	ew->chr_dir = 0 ;
	rl = ew->chr_dir == 0 ? 1 : -1 ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += set->pos[ew->id].x * rl ;
	ew->xyz.y.w.h += set->pos[ew->id].y ;
}

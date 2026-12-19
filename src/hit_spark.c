/* The sparks of a hit: a flash, a burst and rings that swell and fade by tables of points, by the
   kind of the attack, and the pieces that fly off it; and the same sparks set by a fighter's moves. */
#include "work.h"
#include "o_sub1.h"
#include "effect.h"
#include "scr.h"

/* a spark's picture and size */
typedef struct SPARK_DATA {
	Sint16	no ;		/* 000: its picture */
	Sint8	prio ;		/* 002: the priority it is drawn at */
	Sint8	sub_prio ;	/* 003 */
	Float	sx, sy ;	/* 004: its scale */
} SPARK_DATA ;

/* how a piece flies */
typedef struct PIECE_DATA {
	Float	spd ;		/* 000: its speed at first, with up to 2 more */
	Float	dec ;		/* 004: what it slows by each frame, with up to half more */
	Float	wait ;		/* 008: the frames before it slows */
} PIECE_DATA ;

static void ef_hit_comn( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no ) ;
static void set02_mv( PLAYER_WORK *ew ) ;
static void ef_hit_move00( PLAYER_WORK *ew ) ;
static void ef_hit_move01( PLAYER_WORK *ew ) ;
static void ef_hit_move02( PLAYER_WORK *ew ) ;
static void ef_hit_move03( PLAYER_WORK *ew ) ;
static void hit_efct_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static int hit_combo_check( PLAYER_WORK *w, Uint8 level, Uint8 size ) ;
static void set02_ef_move( PLAYER_WORK *ew ) ;

/* the flashes (0 to 2), the bursts (3 to 5), the rings (6 and 7) and the bursts' parts (8 to 16) */
static SPARK_DATA set02_set_tbl[17] = {
	{   0, 0, -1, 1.8f, 1.8f },
	{   0, 0, -1, 2.1f, 2.1f },
	{   0, 0, -1, 2.4f, 2.4f },
	{ 112, 0, -2, 1.0f, 1.0f },
	{ 113, 0, -2, 1.3f, 1.2f },
	{ 114, 0, -2, 1.6f, 1.4f },
	{ 150, 0, -2, 0.8f, 0.8f },
	{ 149, 0, -2, 1.0f, 1.0f },
	{ 196, 0, -1, 1.0f, 1.0f },
	{ 199, 0, -1, 1.0f, 1.0f },
	{ 112, 0, -1, 1.0f, 1.0f },
	{ 197, 0, -1, 1.0f, 1.0f },
	{ 200, 0, -1, 1.0f, 1.0f },
	{ 113, 0, -1, 1.0f, 1.0f },
	{ 198, 0, -1, 1.0f, 1.0f },
	{ 201, 0, -1, 1.0f, 1.0f },
	{ 114, 0, -1, 1.0f, 1.0f },
} ;

/* the rings (sparks 6 and 7): their size and brightness by frame, in sixteenths, and their last frame */
static TBL_POINT spark2_sx0[2] = { { 17, 0 }, { 44, 8 } } ;
static TBL_POINT spark2_col0[2] = { { 16, 4 }, { 0, 8 } } ;
static TBL_POINT spark2_sx1[2] = { { 22, 0 }, { 31, 6 } } ;
static TBL_POINT spark2_col1[3] = { { 16, 4 }, { 8, 5 }, { 0, 6 } } ;
static TBL_POINT *spark2_sx_tbl[2] = { spark2_sx0, spark2_sx1 } ;
static TBL_POINT *spark2_col_tbl[2] = { spark2_col0, spark2_col1 } ;
static Sint8 spark2_sx_cnt[2] = { 2, 2 } ;
static Sint8 spark2_col_cnt[2] = { 2, 3 } ;
static Sint8 spark2_end[2] = { 8, 6 } ;

/* the bursts (sparks 8 to 16): their width, height and fade by frame, in sixteenths; each size's
   start at its dir */
static TBL_POINT spark3_sx0[3] = { { 16, 0 }, { 19, 1 }, { 80, 7 } } ;
static TBL_POINT spark3_sy0[3] = { { 16, 0 }, { 19, 1 }, { 0, 7 } } ;
static TBL_POINT spark3_sx1[4] = { { 8, 0 }, { 16, 3 }, { 32, 9 }, { 35, 18 } } ;
static TBL_POINT spark3_sy1[3] = { { 16, 0 }, { 16, 6 }, { 0, 15 } } ;
static TBL_POINT spark3_s2[3] = { { 16, 0 }, { 24, 2 }, { 12, 0 } } ;
static TBL_POINT spark3_col2[3] = { { 0, 0 }, { 16, 7 }, { 0, 10 } } ;
static TBL_POINT *spark3_tbl[7] = { spark3_sx0, spark3_sy0, spark3_sx1, spark3_sy1, spark3_s2, spark3_s2, spark3_col2 } ;
static Sint8 spark3_cnt[7] = { 3, 3, 4, 3, 3, 3, 3 } ;
static Sint8 spark3_size[25] = { 0, 1, 2, 0, 1, 2, 0, 1, 2 } ;	/* unused: each burst's size */

/* the pieces of each size, by the attack's kind */
static Uint16 particle_num[3][3] = { { 2, 1, 1 }, { 3, 2, 1 }, { 4, 4, 2 } } ;
static PIECE_DATA piece_tbl[3] = {
	{ 5.0f, 0.15f, 6.0f },
	{ 6.0f, 0.3f, 8.0f },
	{ 4.0f, 0.25f, 6.0f },
} ;


/****************************************************************/
/*			The sparks where the attack hit the fighter, by its	*/
/*			kind, and the pieces									*/
/****************************************************************/
void ef_hit_set( PLAYER_WORK *w )
{
	HIT_DATA *hd ;
	int x, y ;
	PLAYER_WORK *at_w ;
	Sint8 flag ;
	int kind ;
	int i ;

	hd = w->hit_adrs_buff ;
	x = w->hit_mark_x ;
	y = w->hit_mark_y ;
	at_w = w->vs_player ;
	flag = 1 ;
	if( !at_w->blade_use && at_w->pl_type == PL_VEGA ) flag = 0 ;
	if( flag ){
		kind = hd->sound_No ;
		if( kind == 6 || kind == 7 || kind == 8 || kind == 21 || kind == 8 ){
			if( w->counter_flag ){
				ef_hit_comn( w, x, y, 2, 6 ) ;
				for( i = 14 ; i < 17 ; i ++ ) ef_hit_comn( w, x, y, 3, i ) ;
			} else if( hd->waz_kind >= WAZA_SPECIAL ){
				ef_hit_comn( w, x, y, 2, 7 ) ;
				if( hd->waz_kind == WAZA_SUPER ){
					for( i = 14 ; i < 17 ; i ++ ) ef_hit_comn( w, x, y, 3, i ) ;
				} else {
					for( i = 11 ; i < 14 ; i ++ ) ef_hit_comn( w, x, y, 3, i ) ;
				}
			} else {
				for( i = 8 ; i < 11 ; i ++ ) ef_hit_comn( w, x, y, 3, i ) ;
			}
			goto end ;
		}
	}
	ef_hit_comn( w, x, y, 0, hd->waz_kind ) ;
	ef_hit_comn( w, x, y, 1, hd->waz_kind + 3 ) ;
	if( hd->waz_kind >= WAZA_SPECIAL ) ef_hit_comn( w, x, y, 2, 7 ) ;
	if( w->counter_flag ) ef_hit_comn( w, x, y, 2, 6 ) ;
end :
	hit_efct_set( w, x, y ) ;
}

/****************************************************************/
/*			A small hit's sparks, x and y from the fighter		*/
/****************************************************************/
void ef_phit_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	if( w->chr_dir ) x = w->xyz.x.w.h - x ;
	else x = w->xyz.x.w.h + x ;
	y = w->xyz.y.w.h + y ;
	ef_hit_comn( w, x, y, 0, 0 ) ;
	ef_hit_comn( w, x, y, 1, 3 ) ;
	if( w->counter_flag ) ef_hit_comn( w, x, y, 2, 6 ) ;
}

/****************************************************************/
/*			A burst and its pieces, x and y from the opponent	*/
/****************************************************************/
void ef_phit_blade_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *op = w->vs_player ;
	int i ;

	if( op->chr_dir ) x = op->xyz.x.w.h - x ;
	else x = op->xyz.x.w.h + x ;
	y += op->xyz.y.w.h ;
	for( i = 8 ; i < 11 ; i ++ ) ef_hit_comn( w, x, y, 3, i ) ;
	hit_efct_set( w, x, y ) ;
}

/****************************************************************/
/*			A middle hit's sparks								*/
/****************************************************************/
void ef_phit_spe_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	if( w->chr_dir ) x = w->xyz.x.w.h - x ;
	else x = w->xyz.x.w.h + x ;
	y = w->xyz.y.w.h + y ;
	ef_hit_comn( w, x, y, 0, 1 ) ;
	ef_hit_comn( w, x, y, 1, 4 ) ;
	ef_hit_comn( w, x, y, 2, 7 ) ;
}

/****************************************************************/
/*			The same, with a ring								*/
/****************************************************************/
void ef_phit_spe_ctr_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	if( w->chr_dir ) x = w->xyz.x.w.h - x ;
	else x = w->xyz.x.w.h + x ;
	y = w->xyz.y.w.h + y ;
	ef_hit_comn( w, x, y, 0, 1 ) ;
	ef_hit_comn( w, x, y, 1, 4 ) ;
	ef_hit_comn( w, x, y, 2, 7 ) ;
	ef_hit_comn( w, x, y, 2, 6 ) ;
}

/****************************************************************/
/*			A big hit's sparks									*/
/****************************************************************/
void ef_phit_sup_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	if( w->chr_dir ) x = w->xyz.x.w.h - x ;
	else x = w->xyz.x.w.h + x ;
	y = w->xyz.y.w.h + y ;
	ef_hit_comn( w, x, y, 0, 2 ) ;
	ef_hit_comn( w, x, y, 1, 5 ) ;
	ef_hit_comn( w, x, y, 2, 7 ) ;
}

/*==============================================================*/
/*			Spark no of a kind at x and y						*/
/*==============================================================*/
static void ef_hit_comn( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no )
{
	PLAYER_WORK *ew ;
	SPARK_DATA *sd ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->jmp_addr = set02_mv ;
	sd = &set02_set_tbl[no] ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;	ew->pl_no = w->pl_id ;
	ew->draw_type = 0 ;
	ew->id = kind ;
	ew->type = no ;
	if( ew->type == 3 ) ew->type = 1 ;
	ew->routine_3 = sd->no ;
	ew->obj_no = sd->no ;
	ew->obj = effect_head->obj[sd->no] ;
	ew->obj_prio = sd->prio ;
	ew->prio_level = sd->sub_prio ;
	ew->xyz.x.w.h = x ;
	ew->xyz.y.w.h = y ;
	ew->scale.x = sd->sx ;
	ew->scale.y = sd->sy ;
	ew->scale.z = 1.0f ;
	ew->disp_ang = 0 ;
	ew->draw_type |= OBJ_FADE ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->draw_type |= OBJ_TRNSL_MODE ;
}

/*==============================================================*/
/*			A spark's routine, by its kind						*/
/*==============================================================*/
static void set02_mv( PLAYER_WORK *ew )
{
	static void ( *spark_jmp[4] )( PLAYER_WORK *ew ) = { ef_hit_move00, ef_hit_move01, ef_hit_move02, ef_hit_move03 } ;

	/* a spark's bytes: id its routine (spark_jmp), type its kind, dir its row of spark3's tables */
	spark_jmp[ew->id]( ew ) ;
}

/*==============================================================*/
/*			The flash: its pictures in turn, at a turn of its	*/
/*			own													*/
/*==============================================================*/
static void ef_hit_move00( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->timer0 = 15 ;
		ew->timer1 = 0 ;
		ew->in_screen = 1 ;
		ew->disp_ang = ( Rnd() & 15 ) * 0x1000 + 0x800 ;
	}
	if( -- ew->timer0 < 0 ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_no = ew->timer1 ;
	ew->obj = effect_head->obj[ew->timer1] ;
	ew->timer1 ++ ;
}

/*==============================================================*/
/*			The burst: it widens and flattens, then widens		*/
/*			faster and shrinks									*/
/*==============================================================*/
static void ef_hit_move01( PLAYER_WORK *ew )
{
	Float spd = 2.0f ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 6 ;
		ew->spd.x = spd / ew->timer0 ;
		ew->spd.y = ( 0.8f - 1.0f ) / ew->timer0 ;
		ew->disp_ang = ( Rnd() & 15 ) * 0x1000 + 0x800 ;
	case 1 :
		ew->scale.x += ew->spd.x ;
		ew->scale.y += ew->spd.y ;
		if( -- ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 3 ;
			ew->spd.x = spd / ew->timer0 ;
			ew->spd.y = -0.75f / ew->timer0 ;
		}
		break ;
	case 2 :
		ew->scale.x += ew->spd.x ;
		ew->scale.y += ew->spd.y ;
		if( -- ew->timer0 < 0 ){
			Push_work( ew ) ;
			return ;
		}
		break ;
	case 3 :
		break ;
	}
}

/*==============================================================*/
/*			The ring: its size and brightness by frame			*/
/*==============================================================*/
static void ef_hit_move02( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->in_screen = 1 ;
		ew->timer0 = 0 ;
		ew->routine_0 ++ ;
	case 1 :
		ew->scale.x = motion_float_liner( spark2_sx_tbl[ew->type - 6], ew->timer0, spark2_sx_cnt[ew->type - 6] ) / 16.0f ;
		ew->scale.y = motion_float_liner( spark2_sx_tbl[ew->type - 6], ew->timer0, spark2_sx_cnt[ew->type - 6] ) / 16.0f ;
		ew->col.r = motion_float_liner( spark2_col_tbl[ew->type - 6], ew->timer0, spark2_col_cnt[ew->type - 6] ) / 16.0f ;
		ew->col.g = ew->col.b = ew->col.r ;		ew->timer0 ++ ;
		if( ew->timer0 > spark2_end[ew->type - 6] ) ew->routine_0 = 2 ;
		break ;
	case 2 :
		Push_work( ew ) ;
		return ;
	}
}

/*==============================================================*/
/*			The burst of its size: its width, height and fade	*/
/*			by frame											*/
/*==============================================================*/
static void ef_hit_move03( PLAYER_WORK *ew )
{
	TBL_POINT **tbl ;
	Sint8 *cnt ;

	switch( ew->routine_0 ){
	case 0 :
		ew->disp_ang = ( Rnd() & 15 ) * 0x1000 + 0x800 ;
		switch( ew->type ){
		case 8 :
		case 11 :
		case 14 :
			ew->routine_0 ++ ;
			ew->in_screen = 1 ;
			ew->timer1 = 8 ;
			ew->dir = 0 ;
			break ;
		case 9 :
		case 12 :
		case 15 :
			ew->routine_0 ++ ;
			ew->in_screen = 1 ;
			ew->timer1 = 19 ;
			ew->dir = 2 ;
			break ;
		case 10 :
		case 13 :
		case 16 :
			ew->routine_0 ++ ;
			ew->in_screen = 1 ;
			ew->timer1 = 11 ;
			ew->dir = 4 ;
			ew->draw_type |= OBJ_TRNSL ;
			break ;
		}
	case 1 :
		if( ew->timer0 >= ew->timer1 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
			break ;
		}
		tbl = &spark3_tbl[ew->dir] ;
		cnt = &spark3_cnt[ew->dir] ;
		ew->scale.x = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
		ew->scale.y = motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f ;
		if( ew->dir == 4 ) ew->col.a = motion_float_liner( tbl[2], ew->timer0, cnt[2] ) / 16.0f ;
		ew->timer0 ++ ;
		break ;
	case 2 :
		Push_work( ew ) ;
		return ;
	}
}

/*==============================================================*/
/*			The pieces that fly off a hit at x and y, more for	*/
/*			a stronger attack									*/
/*==============================================================*/
static void hit_efct_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	static Uint8 piece_no[3] = { 203, 146, 204 } ;
	static Float piece_scale[3] = { 1.5f, 2.0f, 2.5f } ;
	PLAYER_WORK *ew ;
	HIT_DATA *hd ;
	int level ;
	int i, j, n ;

	hd = w->hit_adrs_buff ;
	level = hd->waz_kind ;
	if( level == WAZA_NODEATH ) level = WAZA_SPECIAL ;
	for( i = 0 ; i < 3 ; i ++ ){
		n = hit_combo_check( w, level, i ) ;
		for( j = 0 ; j < n ; j ++ ){
			if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
			ew->jmp_addr = set02_ef_move ;
			ew->master_add = w ;
			ew->pl_type = w->pl_type ;
			ew->pl_no = w->pl_id ;
			ew->draw_type = 0 ;
			ew->type = i ;
			ew->type0 = j ;
			ew->obj_no = piece_no[level] ;
			ew->obj = effect_head->obj[piece_no[level]] ;
			ew->obj_prio = 5 ;
			ew->rate_x = ew->xyz.x.w.h = x ;
			ew->rate_y = ew->xyz.y.w.h = y ;
			ew->scale.x = piece_scale[i] ;
			ew->scale.y = piece_scale[i] ;
			ew->scale.z = 1.0f ;
			ew->disp_ang = 0 ;
			ew->draw_type |= OBJ_FADE ;
			ew->col.r = ew->col.g = ew->col.b = 1.0f ;
			ew->src_mode = 4 ;
			ew->dst_mode = 1 ;
			ew->draw_type |= OBJ_TRNSL_MODE ;
			ew->range_u = ew->range_d = ew->range_l = ew->range_r = 16 ;
		}
	}
}

/*==============================================================*/
/*			The pieces of a size, fewer as the combo goes on	*/
/*==============================================================*/
static int hit_combo_check( PLAYER_WORK *w, Uint8 level, Uint8 size )
{
	int n ;

	if( w->dm_dm_cnt > 2 ){
		n = particle_num[level][size] - w->dm_dm_cnt ;
		if( n < 1 ) n = 1 ;
	} else {
		n = particle_num[level][size] ;
	}
	return n ;}

/*==============================================================*/
/*			A piece flies off along its turn and slows, fading,	*/
/*			till it stops or leaves the screen					*/
/*==============================================================*/
static void set02_ef_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Float t ;
	int ang, vec ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->spd.x = piece_tbl[ew->type].spd + ( Float )( Rnd() % 3 ) ;
		t = ( Float )( Rnd() % 6 ) * ( piece_tbl[ew->type].dec / 10.0f ) ;
		ew->acc.x = piece_tbl[ew->type].dec + t ;
		ang = Rnd() % 0x1800 ;
		vec = ( w->damage_vec << 8 ) & 0xff00 ;
		ang -= ( Uint16 )( 0x1000 - vec ) ;
		ew->disp_ang = ang ;
		ew->chr_dir = w->pl_chr_dir ;
		break ;
	case 1 :
		ew->timer0 ++ ;
		if( ew->timer0 > piece_tbl[ew->type].wait ){
			ew->spd.x -= ew->acc.x ;
			if( ew->spd.x < 1.0f ){
				ew->timer0 = 0 ;
				goto end ;
			}
			ew->col.r = 1.0f - 1.0f / ew->spd.x ;
			ew->col.g = ew->col.b = ew->col.r ;
		}
		if( !ew->chr_dir ) ew->xyz.x.w.h += ( int )ew->spd.x ;
		else ew->xyz.x.w.h -= ( int )ew->spd.x ;
		ew->xyz.y.w.h = ew->rate_y + ( int )( nlTan( DEG_ANG( ew->disp_ang ) ) * ( ew->rate_x - ew->xyz.x.w.h < 0 ? -ew->rate_x + ew->xyz.x.w.h : ew->rate_x - ew->xyz.x.w.h ) ) ;
		if( !screen_in_ck( ew ) ){
		end :
			ew->in_screen = 0 ;
			ew->routine_0 ++ ;
		}
		break ;
	case 2 :
		Push_work( ew ) ;
		return ;
	}
}

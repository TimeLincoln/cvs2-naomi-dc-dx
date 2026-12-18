/* The calls at a round's start and end, made of models: the round's number or its final, the
   fight's start, the finishes and the round's other ends. A call's head work sets its words and
   pieces, each a work of list 6 run by its kind, which come in by the head's count, and fade. */
#include "work.h"
#include "call.h"

/* a word or piece of a call: its model, its kind, the head's counts it comes in from and by, where
   it comes from and where it goes */
typedef struct CALL_OBJ {
	Sint32	obj ;		/* 000 */
	Sint8	kind ;		/* 004 */
	Sint16	start ;		/* 006 */
	Sint16	end ;		/* 008 */
	VEC3	pos ;		/* 00c */
	VEC3	to ;		/* 018 */
} CALL_OBJ ;

/* the same, laid out for the finishes' words */
typedef struct CALL_OBJ2 {
	Sint32	obj ;		/* 000 */
	Sint8	kind ;		/* 004 */
	Sint16	start ;		/* 006 */
	VEC3	pos ;		/* 008 */
	Sint16	end ;		/* 014 */
	VEC3	to ;		/* 018 */
} CALL_OBJ2 ;

/* a piece of a finish's line: the head's counts it comes in from and by, where from and where to */
typedef struct CALL_PIECE {
	Sint16	start ;		/* 000 */
	VEC3	pos ;		/* 004 */
	Sint16	end ;		/* 010 */
	VEC3	to ;		/* 014 */
} CALL_PIECE ;

/* a piece of a round's end's line, which grows from its first size */
typedef struct CALL_PIECE2 {
	Sint16	start ;		/* 000 */
	VEC3	scale ;		/* 004 */
	VEC3	pos ;		/* 010 */
	Sint16	end ;		/* 01c */
	VEC3	to ;		/* 020 */
} CALL_PIECE2 ;

static void dm09_00_0000( PLAYER_WORK *w ) ;
static void dm09_00_0001( PLAYER_WORK *w ) ;
static void dm09_00_100( PLAYER_WORK *w ) ;
static void dm09_00_0002( PLAYER_WORK *w ) ;
static void dm09_00_0003( PLAYER_WORK *w ) ;
static void dm09_00_0004( PLAYER_WORK *w ) ;
static void dm09_00_0005( PLAYER_WORK *w ) ;
static void dm09_00_0008( PLAYER_WORK *w ) ;
static void dm09_00_0011( PLAYER_WORK *w ) ;
static void dm09_00_0012( PLAYER_WORK *w ) ;
static void dm09_00_0013( PLAYER_WORK *w ) ;
static void round_common_set( PLAYER_WORK *pw ) ;
static void round_etc_set( PLAYER_WORK *pw, Uint8 no ) ;
static void round_etc_set_sub( PLAYER_WORK *pw, Sint32 no ) ;
static void fight_common_set( PLAYER_WORK *pw ) ;
static void judgement_etc_set_sub( PLAYER_WORK *pw, Sint32 no ) ;
static void dm09_ko_cube_set( PLAYER_WORK *pw ) ;
static void dm09_ko_etc_set( PLAYER_WORK *pw ) ;
static void dm09_dko_etc_set( PLAYER_WORK *pw ) ;
static void dm09_dt_cube_set( PLAYER_WORK *pw ) ;
static void dt_etc_set( PLAYER_WORK *pw, Uint8 no ) ;
static void dt_etc_set_sub( PLAYER_WORK *pw, Sint32 no ) ;

VEC3 call_base_pos = { 0.0f, 0.0f, -5.0f } ;
/* how long a kind 1 work is shown, by its id */
Sint16 dm09_timer_tbl[] = { 85, 0 } ;

/****************************************************************/
/*			A call's work, by its kind							*/
/****************************************************************/
void dm09_00_move( PLAYER_WORK *w )
{
	static void ( *dm09_00_move_jp[] )( PLAYER_WORK *w ) = {
		dm09_00_0000, dm09_00_0001, dm09_00_0002, dm09_00_0003, dm09_00_0004, dm09_00_0005, dm09_00_0005, dm09_00_0005,
		dm09_00_0008, dm09_00_0008, dm09_00_0008, dm09_00_0011, dm09_00_0012, dm09_00_0013,
	} ;

	/* a call's bytes: type its routine (dm09_00_move_jp), type0 its part's, id its part's time, dir set when it fades by its colour, not its alpha */
	dm09_00_move_jp[w->type]( w ) ;
}

/* the round's call: its pieces and its number, or its final */
static void dm09_00_0000( PLAYER_WORK *w )
{
	Uint8 n ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		round_common_set( w ) ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag == HOME_SURVIVAL || Sys->cs_mode_flag == HOME_TRAINING ){
			CpSnd_na_vo_Req( 137, 8 ) ;
			round_etc_set( w, 2 ) ;
			return ;
		}
#endif
		if( Sys->final_round_flag ){
			CpSnd_na_vo_Req( 131, 8 ) ;
			round_etc_set( w, 1 ) ;
		} else {
			n = ( player_work[0].pl_type + player_work[1].pl_type + stage_type + Sys->round ) % 3 ;
			CpSnd_na_vo_Req( 128 + n, 8 ) ;
			if( Sys->round >= 10 ) round_etc_set( w, 2 ) ;
			else round_etc_set( w, 0 ) ;
		}
		break ;
	case 1:
		w->timer0 ++ ;
		if( w->timer0 >= 900 ) w->routine_0 ++ ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

static void dm09_00_0001( PLAYER_WORK *w )
{
	static void ( *dm09_00_0001_jp[] )( PLAYER_WORK *w ) = { dm09_00_100, } ;

	dm09_00_0001_jp[( Uint8 )w->type0]( w ) ;
}

/* a model shown at its place for a time */
static void dm09_00_100( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = dm09_timer_tbl[w->id] ;
		w->draw_type |= OBJ_POS ;
		break ;
	case 1:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		}
		w->pos.x = w->acc.x ;
		w->pos.y = w->acc.y ;
		w->pos.z = w->acc.z ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/* the fight's start */
static void dm09_00_0002( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		fight_common_set( w ) ;
		CpSnd_na_vo_Req( 132, 8 ) ;
	case 1:
		w->timer0 ++ ;
		if( w->timer0 >= 300 ) w->routine_0 ++ ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/* a round's other ends, by type0 */
static void dm09_00_0003( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		w->timer1 = 900 ;
		switch( ( Uint8 )w->type0 ){
		case 0:
			dt_etc_set_sub( w, 22 ) ;
			dm09_dt_cube_set( w ) ;
			break ;
		case 1:
			dt_etc_set_sub( w, 23 ) ;
			dm09_dt_cube_set( w ) ;
			break ;
		case 2:
			dt_etc_set_sub( w, 24 ) ;
			dm09_dt_cube_set( w ) ;
			break ;
		case 3:
			dm09_dt_cube_set( w ) ;
			dt_etc_set_sub( w, 25 ) ;
			break ;
		case 4:
			judgement_etc_set_sub( w, 21 ) ;
			break ;
		}
		break ;
	case 1:
		w->timer0 ++ ;
		if( w->timer0 >= w->timer1 ) w->routine_0 ++ ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/* a finish, by type0 */
static void dm09_00_0004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		switch( ( Uint8 )w->type0 ){
		case 0:
			w->timer1 = 900 ;
			switch( Sys->akebono_type ){
			case 0:
				CpSnd_cm_sd_Req( 133, 8 ) ;
				CpSnd_cm_sd_Req( 104, 8 ) ;
				w->utimer = 0 ;
				break ;
			case 2:
				w->utimer = 15 ;
				break ;
			case 4:
			case 5:
				w->utimer = 0 ;
				break ;
			default:
				w->utimer = 0 ;
				CpSnd_cm_sd_Req( 133, 8 ) ;
				break ;
			}
			dm09_ko_cube_set( w ) ;
			dm09_ko_etc_set( w ) ;
			break ;
		case 1:
			w->timer1 = 900 ;
			CpSnd_na_vo_Req( 135, 8 ) ;
			CpSnd_cm_sd_Req( 104, 8 ) ;
			dm09_ko_cube_set( w ) ;
			dm09_dko_etc_set( w ) ;
			break ;
		case 2:
			w->timer1 = 900 ;
			dm09_dt_cube_set( w ) ;
			dt_etc_set( w, 1 ) ;
			break ;
		case 3:
			w->timer1 = 900 ;
			CpSnd_na_vo_Req( 136, 8 ) ;
			dm09_dt_cube_set( w ) ;
			dt_etc_set( w, 0 ) ;
			break ;
		}
		break ;
	case 1:
		if( Sys->akebono_type == 2 && w->utimer ){
			w->utimer -- ;
			if( w->utimer == 0 ) CpSnd_cm_sd_Req( 133, 8 ) ;
		}
		w->timer0 ++ ;
		if( w->timer0 >= w->timer1 ) w->routine_0 ++ ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/* a model that moves to its place, at a steady speed (kind 5), speeding up (6) or slowing down (7),
   then fades: its colour to black if dir is set, else to nothing */
static void dm09_00_0005( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_add ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = pw->timer0 ;
		switch( w->type ){
		case 5:
			dm09_sp_calc_us( &w->spd, &w->acc, dm09_dist_calc( w->pos, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		case 6:
			dm09_sp_calc_as( &w->spd, &w->acc, dm09_dist_calc( w->pos, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		case 7:
			dm09_sp_calc_ss( &w->spd, &w->acc, dm09_dist_calc( w->pos, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		}
	case 1:
		if( pw->timer0 >= w->timer1 ) w->routine_0 ++ ;
		else dm09_pos_add( &w->pos, &w->spd, &w->acc ) ;
		break ;
	case 2:
		if( pw->timer0 < w->utimer ) break ;
		w->timer0 = 5 ;
		w->routine_0 ++ ;
		if( w->dir ){
			w->spd.x = w->col.r / w->timer0 ;
			w->spd.y = w->col.g / w->timer0 ;
			w->spd.z = w->col.b / w->timer0 ;
		} else {
			w->draw_type |= OBJ_TRNSL ;
			w->col.a = 1.0f ;
			w->spd.x = w->col.a / w->timer0 ;
		}
	case 3:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		} else if( w->dir ){
			w->col.r = w->col.r - w->spd.x ;
			w->col.g = w->col.g - w->spd.y ;
			w->col.b = w->col.b - w->spd.z ;
		} else {
			w->col.a = w->col.a - w->spd.x ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/* the same, a model that grows or shrinks to its size (kinds 8 to 10) */
static void dm09_00_0008( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_add ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = pw->timer0 ;
		w->draw_type |= OBJ_SCALE ;
		switch( w->type ){
		case 8:
			dm09_sp_calc_us( &w->spd, &w->acc, dm09_dist_calc( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		case 9:
			dm09_sp_calc_as( &w->spd, &w->acc, dm09_dist_calc( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		case 10:
			dm09_sp_calc_ss( &w->spd, &w->acc, dm09_dist_calc( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		}
	case 1:
		if( pw->timer0 >= w->timer1 ) w->routine_0 ++ ;
		else dm09_pos_add( &w->scale, &w->spd, &w->acc ) ;
		break ;
	case 2:
		if( pw->timer0 < w->utimer ) break ;
		w->routine_0 ++ ;
		if( w->rate_x == 14 ) w->timer0 = 20 ;
		else w->timer0 = 5 ;
		if( w->dir ){
			w->spd.x = w->col.r / w->timer0 ;
			w->spd.y = w->col.g / w->timer0 ;
			w->spd.z = w->col.b / w->timer0 ;
		} else {
			w->draw_type |= OBJ_TRNSL ;
			w->col.a = 1.0f ;
			w->spd.x = w->col.a / w->timer0 ;
		}
	case 3:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		} else if( w->dir ){
			w->col.r = w->col.r - w->spd.x ;
			w->col.g = w->col.g - w->spd.y ;
			w->col.b = w->col.b - w->spd.z ;
		} else {
			w->col.a = w->col.a - w->spd.x ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/* a see-through copy of a word that grows to its size, then on, wider, and fades */
static void dm09_00_0011( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_add ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = pw->timer0 ;
		w->draw_type |= OBJ_SCALE ;
		dm09_sp_calc_us( &w->spd, &w->acc, dm09_dist_calc( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
		w->col.a = 0.8f ;
	case 1:
		if( pw->timer0 >= w->timer1 ){
			w->routine_0 ++ ;
			w->spd.x = ( 2.5f - w->scale.x ) / 10.0f ;
			if( Sys->final_round_flag ) w->timer0 = 4 ;
			else w->timer0 = 8 ;
			w->spd.z = w->col.a / w->timer0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->scale.y = w->scale.y + w->spd.y ;
		}
		break ;
	case 2:
		if( pw->timer0 > 65 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->timer0 -- ;
			if( w->timer0 > 0 ) w->col.a = w->col.a - w->spd.z ;
			else w->col.a = 0.0f ;
		}
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

static void dm09_00_0012( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_add ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = pw->timer0 ;
		w->draw_type |= OBJ_SCALE ;
		dm09_sp_calc_us( &w->spd, &w->acc, dm09_dist_calc( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
		w->col.a = 0.8f ;
	case 1:
		if( pw->timer0 >= w->timer1 ){
			w->routine_0 ++ ;
			w->spd.x = ( 2.5f - w->scale.x ) / 10.0f ;
			w->timer0 = 4 ;
			w->spd.z = w->col.a / w->timer0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->scale.y = w->scale.y + w->spd.y ;
		}
		break ;
	case 2:
		if( pw->timer0 > 45 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ) w->col.a = 0.0f ;
			else w->col.a = w->col.a - w->spd.z ;
		}
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/* the same, taller */
static void dm09_00_0013( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_add ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer0 = pw->timer0 ;
		w->draw_type |= OBJ_SCALE ;
		dm09_sp_calc_us( &w->spd, &w->acc, dm09_dist_calc( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
		w->col.a = 0.8f ;
	case 1:
		if( pw->timer0 >= w->timer1 ){
			w->routine_0 ++ ;
			w->spd.y = ( 3.0f - w->scale.y ) / 20.0f ;
			w->timer0 = 20 ;
			w->spd.z = w->col.a / w->timer0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->scale.y = w->scale.y + w->spd.y ;
		}
		break ;
	case 2:
		if( pw->timer0 > 40 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		} else {
			w->scale.y = w->scale.y + w->spd.y ;
			w->timer0 -- ;
			if( w->timer0 > 0 ) w->col.a = w->col.a - w->spd.z ;
			else w->col.a = 0.0f ;
		}
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/* the way from one place to another */
VEC3 dm09_dist_calc( VEC3 from, VEC3 to )
{
	VEC3 d ;

	d.x = to.x - from.x ;
	d.y = to.y - from.y ;
	d.z = to.z - from.z ;
	return d ;
}

/* a move of d in n frames: at a steady speed */
void dm09_sp_calc_us( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n )
{
	step->x = d.x / n ;
	step->y = d.y / n ;
	step->z = d.z / n ;
	acc->x = acc->y = acc->z = 0.0f ;
}

/* slowing down to a stop */
void dm09_sp_calc_ss( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n )
{
	Sint16 sum ;

	sum = n * ( n - 1 ) / 2 + n ;
	acc->x = d.x / sum ;
	step->x = acc->x * n ;
	acc->x = -acc->x ;
	acc->y = d.y / sum ;
	step->y = acc->y * n ;
	acc->y = -acc->y ;
	acc->z = d.z / sum ;
	step->z = acc->z * n ;
	acc->z = -acc->z ;
}

/* speeding up from a stop */
void dm09_sp_calc_as( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n )
{
	Sint16 sum ;

	sum = n * ( n - 1 ) / 2 + n ;
	step->x = acc->x = d.x / sum ;
	step->y = acc->y = d.y / sum ;
	step->z = acc->z = d.z / sum ;
}

/* a frame of the move */
void dm09_pos_add( VEC3 *pos, VEC3 *step, VEC3 *acc )
{
	pos->x = pos->x + step->x ;
	step->x = step->x + acc->x ;
	pos->y = pos->y + step->y ;
	step->y = step->y + acc->y ;
	pos->z = pos->z + step->z ;
	step->z = step->z + acc->z ;
}

/****************************************************************/
/*			The round's call									*/
/****************************************************************/
void dm09_round_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 0 ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = 0 ;
}

/* its seven pieces */
static void round_common_set( PLAYER_WORK *pw )
{
	static CALL_OBJ call_round_piece[7] = {
		{ 20, 5, 1, 10, { 4.636f, 7.915f, -7.5f }, { -2.864f, 0.415f, -7.5f } },
		{ 20, 5, 10, 27, { -9.409f, -8.04f, -7.5f }, { -1.909f, -0.54f, -7.5f } },
		{ 20, 5, 5, 18, { 6.545f, 7.915f, -7.5f }, { -0.955f, 0.415f, -7.5f } },
		{ 20, 5, 5, 18, { -7.5f, -8.04f, -7.5f }, { 0.0f, -0.54f, -7.5f } },
		{ 20, 5, 10, 27, { 8.455f, 7.915f, -7.5f }, { 0.955f, 0.415f, -7.5f } },
		{ 20, 5, 1, 10, { -5.591f, -8.04f, -7.5f }, { 1.909f, -0.54f, -7.5f } },
		{ 20, 5, 15, 32, { 10.364f, 7.915f, -7.5f }, { 2.864f, 0.415f, -7.5f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_round_piece ) / sizeof( call_round_piece[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = dm09_00_move ;
		w->in_screen = 0 ;
		w->type = call_round_piece[i].kind ;
		w->rate_x = call_round_piece[i].obj ;
		w->timer0 = call_round_piece[i].start ;
		w->timer1 = call_round_piece[i].end ;
		w->pos = call_round_piece[i].pos ;
		w->acc = call_round_piece[i].to ;
		w->id = i ;
		w->dir = 0 ;
		w->draw_type = OBJ_POS ;
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_add = pw ;
		w->utimer = 120 ;
	}
}

/* its name, model 10 + no: with the round's number (no 0), or the final round's (1) or a round's
   from the eleventh on (2) */
static void round_etc_set( PLAYER_WORK *pw, Uint8 no )
{
	round_etc_set_sub( pw, no + 10 ) ;
	if( !no ) round_etc_set_sub( pw, Sys->round + 1 ) ;
}

/* a word: the word, which grows into its size, its black shadow, and a see-through copy */
static void round_etc_set_sub( PLAYER_WORK *pw, Sint32 no )
{
	static VEC3 call_word_pos[7] = {
		{ 0.0f, 0.0f, -5.0f }, { 0.0f, 5.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 0.075f, -0.1f, -5.04f },
		{ 0.0f, 0.0f, -5.01f }, { 0.0f, 5.75f, 1.0f }, { 1.0f, 1.0f, 1.0f },
	} ;
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 10 ;
	w->rate_x = no ;
	w->timer0 = 35 ;
	w->timer1 = 60 ;
	w->pos = call_word_pos[0] ;
	w->scale = call_word_pos[1] ;
	w->acc = call_word_pos[2] ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = OBJ_POS ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_add = pw ;
	w->utimer = 95 ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 5 ;
	w->rate_x = no ;
	w->timer0 = 60 ;
	w->timer1 = 61 ;
	w->pos = call_word_pos[3] ;
	w->acc = w->pos ;
	w->id = 0 ;
	w->dir = 0 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->draw_type = OBJ_POS | OBJ_FADE ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_add = pw ;
	w->utimer = 95 ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 11 ;
	w->rate_x = no ;
	w->timer0 = 35 ;
	w->timer1 = 55 ;
	w->pos = call_word_pos[4] ;
	w->scale = call_word_pos[5] ;
	w->acc = call_word_pos[6] ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->col.a = 1.0f ;
	w->master_add = pw ;
	w->utimer = 90 ;
}

/****************************************************************/
/*			The fight's start									*/
/****************************************************************/
void dm09_fight_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 2 ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = 0 ;
}

/* its word, its black shadow and its see-through copy */
static void fight_common_set( PLAYER_WORK *pw )
{
	static CALL_OBJ call_fight_piece[3] = {
		{ 13, 6, 0, 10, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -5.0f } },
		{ 13, 5, 10, 10, { 0.075f, -0.1f, -5.04f }, { 0.075f, -0.1f, -5.04f } },
		{ 14, 9, 13, 25, { 0.0f, 0.0f, -5.0f }, { 1.0f, 1.0f, 1.0f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_fight_piece ) / sizeof( call_fight_piece[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = dm09_00_move ;
		w->in_screen = 0 ;
		w->type = call_fight_piece[i].kind ;
		w->rate_x = call_fight_piece[i].obj ;
		w->timer0 = call_fight_piece[i].start ;
		w->timer1 = call_fight_piece[i].end ;
		w->pos = call_fight_piece[i].pos ;
		w->acc = call_fight_piece[i].to ;
		w->id = 0 ;
		w->dir = 0 ;
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_add = pw ;
		switch( i ){
		case 0:
			w->utimer = 20 ;
			w->draw_type = OBJ_POS ;
			break ;
		case 1:
			w->draw_type = OBJ_POS | OBJ_FADE ;
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->utimer = 15 ;
			break ;
		case 2:
			w->utimer = 25 ;
			w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
			w->scale.z = 0.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->dir = 1 ;
			break ;
		}
	}
}

/****************************************************************/
/*			A finish's call, by its kind (Sys->akebono_type)			*/
/****************************************************************/
void call_finish_set( Sint8 no )
{
	PLAYER_WORK *w ;

	if( Sys->akebono_type == 1 ) return ;
	if( Sys->akebono_type == 4 ) return ;
	if( Sys->akebono_type == 5 ) return ;
	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 4 ;
	w->type0 = no ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = 0 ;
}

/****************************************************************/
/*			A round's other ends								*/
/****************************************************************/
void call_end0_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->type0 = 0 ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = 0 ;
}

void call_end1_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->type0 = 1 ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = 0 ;
}

void call_end2_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->type0 = 2 ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = 0 ;
}

void call_end3_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->type0 = 3 ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = 0 ;
}

void dm09_result_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->type0 = 4 ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = 0 ;
}

/* a word: the word, its black shadow and a see-through copy that grows taller */
static void judgement_etc_set_sub( PLAYER_WORK *pw, Sint32 no )
{
	static VEC3 call_word2_pos[7] = {
		{ 0.0f, 1.65f, -5.0f }, { 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 0.075f, 1.55f, -5.01f },
		{ 0.0f, 1.65f, -5.0f }, { 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
	} ;
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 10 ;
	w->rate_x = no ;
	w->timer0 = 1 ;
	w->timer1 = 25 ;
	w->pos = call_word2_pos[0] ;
	w->scale = call_word2_pos[1] ;
	w->acc = call_word2_pos[2] ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = OBJ_POS ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_add = pw ;
	w->utimer = 40 ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 5 ;
	w->rate_x = no ;
	w->timer0 = 1 ;
	w->timer1 = 25 ;
	w->pos = call_word2_pos[3] ;
	w->acc = w->pos ;
	w->id = 0 ;
	w->dir = 0 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->draw_type = OBJ_POS | OBJ_FADE ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_add = pw ;
	w->utimer = 40 ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 13 ;
	w->rate_x = no ;
	w->timer0 = 1 ;
	w->timer1 = 20 ;
	w->pos = call_word2_pos[4] ;
	w->scale = call_word2_pos[5] ;
	w->acc = call_word2_pos[6] ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->col.a = 1.0f ;
	w->master_add = pw ;
	w->utimer = 20 ;
}

/****************************************************************/
/*			The finishes' words									*/
/****************************************************************/
/* the line of seven pieces under a finish's word, which fade sooner for the other finish */
static void dm09_ko_cube_set( PLAYER_WORK *pw )
{
	static CALL_PIECE call_finish_piece[7] = {
		{ 1, { -2.864f, 0.415f, 0.0f }, 10, { -2.864f, 0.415f, -7.5f } },
		{ 5, { -1.909f, -0.54f, 0.0f }, 15, { -1.909f, -0.54f, -7.5f } },
		{ 10, { -0.955f, 0.415f, 0.0f }, 20, { -0.955f, 0.415f, -7.5f } },
		{ 15, { 0.0f, -0.54f, 0.0f }, 25, { 0.0f, -0.54f, -7.5f } },
		{ 10, { 0.955f, 0.415f, 0.0f }, 20, { 0.955f, 0.415f, -7.5f } },
		{ 5, { 1.909f, -0.54f, 0.0f }, 15, { 1.909f, -0.54f, -7.5f } },
		{ 1, { 2.864f, 0.415f, 0.0f }, 10, { 2.864f, 0.415f, -7.5f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_finish_piece ) / sizeof( call_finish_piece[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = dm09_00_move ;
		w->in_screen = 0 ;
		w->id = 0 ;
		w->dir = 0 ;
		w->type = 7 ;
		w->rate_x = 20 ;
		w->type0 = pw->type0 ;
		w->timer0 = call_finish_piece[i].start ;
		w->timer1 = call_finish_piece[i].end ;
		w->pos = call_finish_piece[i].pos ;
		w->acc = call_finish_piece[i].to ;
		w->draw_type = OBJ_POS ;
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_add = pw ;
		if( w->type0 ) w->utimer = 70 ;
		else w->utimer = 110 ;
	}
}

/* a finish's word, its black shadow and its see-through copy */
CALL_OBJ2 call_finish_obj[3] = {
	{ 15, 7, 20, { 0.0f, 0.0f, -10.0f }, 30, { 0.0f, 0.0f, -15.0f } },
	{ 15, 7, 30, { 0.0f, 0.0f, -15.04f }, 35, { 0.075f, -0.1f, -15.04f } },
	{ 16, 8, 30, { 0.0f, 0.0f, -5.0f }, 55, { 1.0f, 1.0f, 0.0f } },
} ;

static void dm09_ko_etc_set( PLAYER_WORK *pw )
{
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_finish_obj ) / sizeof( call_finish_obj[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = dm09_00_move ;
		w->in_screen = 0 ;
		w->id = 0 ;
		w->dir = 0 ;
		w->type = call_finish_obj[i].kind ;
		w->rate_x = call_finish_obj[i].obj ;
		w->type0 = pw->type0 ;
		w->timer0 = call_finish_obj[i].start ;
		w->timer1 = call_finish_obj[i].end ;
		w->pos = call_finish_obj[i].pos ;
		w->acc = call_finish_obj[i].to ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		switch( i ){
		case 0:
			w->draw_type = OBJ_POS ;
			break ;
		case 1:
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->draw_type = OBJ_POS | OBJ_FADE ;
			break ;
		case 2:
			w->draw_type = OBJ_POS | OBJ_SCALE ;
			break ;
		}
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_add = pw ;
		w->utimer = 110 ;
	}
}

/* the other finish's: its word that grows wide and its shadow, then the first two of the
   finish's, wider */
static void dm09_dko_etc_set( PLAYER_WORK *pw )
{
	static CALL_OBJ2 call_finish2_obj[2] = {
		{ 17, 9, 20, { 0.0f, 1.35f, -5.0f }, 30, { 1.0f, 1.0f, 1.0f } },
		{ 17, 9, 20, { 0.075f, 1.25f, -5.04f }, 30, { 1.0f, 1.0f, 1.0f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = dm09_00_move ;
		w->in_screen = 0 ;
		w->id = 0 ;
		w->dir = 0 ;
		w->type = call_finish2_obj[i].kind ;
		w->rate_x = call_finish2_obj[i].obj ;
		w->type0 = pw->type0 ;
		w->timer0 = call_finish2_obj[i].start ;
		w->timer1 = call_finish2_obj[i].end ;
		w->pos = call_finish2_obj[i].pos ;
		w->acc = call_finish2_obj[i].to ;
		w->scale.x = 0.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		switch( i ){
		case 0:
			w->draw_type = OBJ_POS | OBJ_SCALE ;
			break ;
		case 1:
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
			break ;
		}
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_add = pw ;
		w->utimer = 70 ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = dm09_00_move ;
		w->in_screen = 0 ;
		w->id = 0 ;
		w->dir = 0 ;
		w->type = call_finish_obj[i].kind ;
		w->rate_x = call_finish_obj[i].obj ;
		w->type0 = pw->type0 ;
		w->timer0 = call_finish_obj[i].start ;
		w->timer1 = call_finish_obj[i].end ;
		w->pos = call_finish_obj[i].pos ;
		w->acc = call_finish_obj[i].to ;
		w->scale.x = 0.75f ;
		w->scale.y = 0.75f ;
		w->scale.z = 1.0f ;
		switch( i ){
		case 0:
			w->draw_type = OBJ_POS | OBJ_SCALE ;
			break ;
		case 1:
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
			break ;
		}
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_add = pw ;
		w->utimer = 70 ;
	}
}

/****************************************************************/
/*			The round's other ends' words						*/
/****************************************************************/
/* the line of seven pieces under the word, which grow in */
static void dm09_dt_cube_set( PLAYER_WORK *pw )
{
	static CALL_PIECE2 call_end_piece[7] = {
		{ 1, { 0.0f, 1.0f, 1.0f }, { -2.864f, 0.415f, -7.5f }, 6, { 1.0f, 1.0f, 1.0f } },
		{ 3, { 0.0f, 1.0f, 1.0f }, { -1.909f, -0.54f, -7.5f }, 9, { 1.0f, 1.0f, 1.0f } },
		{ 6, { 0.0f, 1.0f, 1.0f }, { -0.955f, 0.415f, -7.5f }, 12, { 1.0f, 1.0f, 1.0f } },
		{ 9, { 0.0f, 1.0f, 1.0f }, { 0.0f, -0.54f, -7.5f }, 15, { 1.0f, 1.0f, 1.0f } },
		{ 6, { 0.0f, 1.0f, 1.0f }, { 0.955f, 0.415f, -7.5f }, 12, { 1.0f, 1.0f, 1.0f } },
		{ 3, { 0.0f, 1.0f, 1.0f }, { 1.909f, -0.54f, -7.5f }, 9, { 1.0f, 1.0f, 1.0f } },
		{ 1, { 0.0f, 1.0f, 1.0f }, { 2.864f, 0.415f, -7.5f }, 6, { 1.0f, 1.0f, 1.0f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_end_piece ) / sizeof( call_end_piece[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = dm09_00_move ;
		w->in_screen = 0 ;
		w->id = 0 ;
		w->dir = 0 ;
		w->type = 10 ;
		w->rate_x = 20 ;
		w->type0 = pw->type0 ;
		w->timer0 = call_end_piece[i].start ;
		w->timer1 = call_end_piece[i].end ;
		w->pos = call_end_piece[i].pos ;
		w->scale = call_end_piece[i].scale ;
		w->acc = call_end_piece[i].to ;
		w->draw_type = OBJ_POS | OBJ_SCALE ;
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_add = pw ;
		w->utimer = 90 ;
	}
}

/* the word of model 18 + no */
static void dt_etc_set( PLAYER_WORK *pw, Uint8 no )
{
	Sint32 obj ;

	obj = no + 18 ;
	dt_etc_set_sub( pw, obj ) ;
}

/* a word: the word, its black shadow and a see-through copy */
static void dt_etc_set_sub( PLAYER_WORK *pw, Sint32 no )
{
	static VEC3 call_word3_pos[8] = {
		{ 0.0f, 0.0f, -5.0f }, { 0.0f, 5.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 0.0f, 0.0f, -5.04f }, { 0.075f, -0.1f, -5.04f },
		{ 0.0f, 0.0f, -5.01f }, { 0.0f, 5.75f, 1.0f }, { 1.0f, 1.0f, 1.0f },
	} ;
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 10 ;
	w->rate_x = no ;
	w->timer0 = 20 ;
	w->timer1 = 35 ;
	w->pos = call_word3_pos[0] ;
	w->scale = call_word3_pos[1] ;
	w->acc = call_word3_pos[2] ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = OBJ_POS ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_add = pw ;
	w->utimer = 90 ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 7 ;
	w->rate_x = no ;
	w->timer0 = 30 ;
	w->timer1 = 35 ;
	w->pos = call_word3_pos[3] ;
	w->acc = call_word3_pos[4] ;
	w->id = 0 ;
	w->dir = 0 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->draw_type = OBJ_POS | OBJ_FADE ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_add = pw ;
	w->utimer = 90 ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = dm09_00_move ;
	w->in_screen = 0 ;
	w->type = 12 ;
	w->rate_x = no ;
	w->timer0 = 15 ;
	w->timer1 = 35 ;
	w->pos = call_word3_pos[5] ;
	w->scale = call_word3_pos[6] ;
	w->acc = call_word3_pos[7] ;
	w->id = 0 ;
	w->dir = 0 ;
	w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->col.a = 1.0f ;
	w->master_add = pw ;
	w->utimer = 90 ;
}

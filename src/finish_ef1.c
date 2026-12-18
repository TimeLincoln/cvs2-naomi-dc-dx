/* The finish of a round won by a hit worth over 50000 points (Sys->akebono_type 1; akebono_pull makes
   it): a red glow that swells, a burst of nineteen shards, and the models that fly in turning. */
#include "work.h"
#include "finish.h"

/* a shard's own data, kept over a work's fields from 0a0 */
typedef struct {
	float	fade ;		/* 000: col.a's step down */
} FINISH_EF1_LOCAL ;

#define FINISH_EF1_WK( ew )	( ( FINISH_EF1_LOCAL * )&( ew )->table_bin )

static void dm09_01_0000( PLAYER_WORK *ew ) ;
static void dm09_01_0001( PLAYER_WORK *ew ) ;
static void dm09_01_0002( PLAYER_WORK *ew ) ;
static void dm09_01_0003( PLAYER_WORK *ew ) ;

/* the way each shard flies out, and where it ends in z */
static VEC3 finish_ef1_dir[] = {
	{ 0.0f, 0.0f, 2.0f }, { 0.5f, 1.0f, 5.0f }, { 1.0f, -0.5f, 5.0f }, { -0.5f, -1.0f, 5.0f },
	{ -1.0f, 0.5f, 5.0f }, { 0.0f, 1.0f, 4.5f }, { 1.0f, -1.0f, 4.5f }, { -1.0f, -0.5f, 4.5f },
	{ -1.0f, 0.5f, 4.5f }, { 1.0f, 1.0f, 4.0f }, { 1.0f, -1.0f, 4.0f }, { -1.0f, -1.0f, 4.0f },
	{ -1.0f, 1.0f, 4.0f }, { 1.0f, 1.0f, 3.0f }, { 1.0f, -1.0f, 3.0f }, { -1.0f, -1.0f, 3.0f },
	{ -1.0f, 1.0f, 3.0f }, { 0.0f, 0.0f, 2.3f }, { 0.0f, 0.0f, 2.2f },
} ;

/****************************************************************/
/*			A work of the finish, by its kind					*/
/****************************************************************/
static void dm09_01_move( PLAYER_WORK *ew )
{
	static void ( *dm09_01_move_jp[] )( PLAYER_WORK *ew ) = {
		dm09_01_0000, dm09_01_0001, dm09_01_0002, dm09_01_0003,
	} ;

	/* an effect's bytes: type its routine (dm09_01_move_jp), id its number in the set */
	dm09_01_move_jp[ew->type]( ew ) ;
}

/* the glow: it swells and reddens, then holds */
static void dm09_01_0000( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 0.0f ;
		ew->timer0 = 100 ;
		ew->timer1 = 160 ;
		ew->spd.z = ( ew->acc.z - ew->scale.z ) / ew->timer0 ;
		ew->acc.x = 0.15f / ew->timer0 ;
		break ;
	case 1:
		ew->timer0 -- ;
		ew->timer1 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
			CpSnd_cm_sd_Req( 107, 8 ) ;
		} else {
			ew->scale.z = ew->scale.z + ew->spd.z ;
			ew->col.r = ew->col.r + ew->acc.x ;
		}
		break ;
	case 2:
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
		break ;
	case 3:
		Push_work( ew ) ;
		break ;
	}
}

/* the flash: after a wait it swells, then whitens and fades */
static void dm09_01_0001( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0:
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 1 ;
			ew->timer0 = 60 ;
			ew->spd.z = ( ew->acc.z - ew->scale.z ) / ew->timer0 ;
		}
		break ;
	case 1:
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->draw_type |= OBJ_FADE ;
			ew->col.r = 1.0f ;
			ew->col.g = 1.0f ;
			ew->col.b = 1.0f ;
			ew->timer1 = 30 ;
			ew->spd.z = 1.0f / ew->timer1 ;
		} else {
			ew->scale.z = ew->scale.z + ew->spd.z ;
		}
		break ;
	case 2:
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->col.r = ew->col.r - ew->spd.z ;
			ew->col.g = ew->col.b = ew->col.r ;
		}
		break ;
	case 3:
		Push_work( ew ) ;
		break ;
	}
}

/* a model that flies in, turning and shrinking */
static void dm09_01_0002( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 160 ;
		ew->spd.x = ( ew->acc.x - ew->rot.x ) / ew->timer0 ;
		ew->spd.z = ( ew->acc.z - ew->pos.z ) / ew->timer0 ;
		ew->spd.y = ( ew->acc.y - ew->scale.x ) / ew->timer0 ;
		break ;
	case 1:
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->rot.x = ew->rot.x + ew->spd.x ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
			ew->scale.x = ew->scale.x + ew->spd.y ;
		}
		break ;
	case 2:
		Push_work( ew ) ;
		break ;
	}
}

/* a shard: it reddens with the glow, then flies out speeding up and fades */
static void dm09_01_0003( PLAYER_WORK *ew )
{
	FINISH_EF1_LOCAL *lw = FINISH_EF1_WK( ew ) ;
	Sint16 sum ;

	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->timer0 = 100 ;
		ew->timer1 = 160 ;
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 0.0f ;
		ew->acc.x = 0.15f / ew->timer0 ;
		break ;
	case 1:
		ew->timer0 -- ;
		ew->timer1 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 1 ;
			ew->draw_type |= OBJ_TRNSL ;
			ew->col.r = 0.15f ;
			ew->col.a = 1.0f ;
			ew->timer0 = 90 - ew->timer1 ;
			sum = ew->timer0 + ew->timer0 * ( ew->timer0 - 1 ) / 2 ;
			ew->spd.x = ew->acc.x = ( ew->acc.x - ew->pos.x ) / sum ;
			ew->spd.y = ew->acc.y = ( ew->acc.y - ew->pos.y ) / sum ;
			ew->spd.z = ew->acc.z = ( ew->acc.z - ew->scale.z ) / sum ;
			lw->fade = 1.0f / ew->timer0 ;
		} else {
			ew->col.r = ew->col.r + ew->acc.x ;
		}
		break ;
	case 2:
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->spd.x = ew->spd.x + ew->acc.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->spd.y = ew->spd.y + ew->acc.y ;
			ew->scale.z = ew->scale.z + ew->spd.z ;
			ew->spd.z = ew->spd.z + ew->acc.z ;
			ew->col.a = ew->col.a - lw->fade ;
		}
		break ;
	case 3:
		Push_work( ew ) ;
		break ;
	}
}

/****************************************************************/
/*			The finish's works									*/
/****************************************************************/
void dm09_spko_set( void )
{
	PLAYER_WORK *ew ;
	Sint8 i ;

	if( !Sys->country_flag ) CpSnd_na_vo_Req( 134, 8 ) ;
	else CpSnd_na_vo_Req( 133, 8 ) ;

	/* the glow */
	if( ( ew = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	ew->jmp_addr = dm09_01_move ;
	ew->in_screen = 0 ;
	ew->timer0 = 0 ;
	ew->timer1 = 0 ;
	ew->type = 0 ;
	ew->id = 0 ;
	ew->dir = 0 ;
	ew->draw_type = OBJ_POS | OBJ_SCALE ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->pos.x = 0.0f ;
	ew->pos.y = 0.0f ;
	ew->pos.z = -170.0f ;
	ew->scale.z = 0.0f ;
	ew->acc.z = 0.8f ;
	ew->rate_x = 26 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = common_head->obj[( Sint16 )ew->rate_x] ;

	/* the shards */
	for( i = 0 ; i < 19 ; i ++ ){
		if( ( ew = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		ew->jmp_addr = dm09_01_move ;
		ew->in_screen = 0 ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->dir = 0 ;
		ew->draw_type = OBJ_POS | OBJ_SCALE ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->pos.x = 0.0f ;
		ew->pos.y = 0.0f ;
		ew->pos.z = -170.0f ;
		ew->id = i ;
		ew->type = 3 ;
		ew->acc = finish_ef1_dir[i] ;
		ew->rate_x = i + 30 ;
		ew->obj_no = ew->rate_x ;
		ew->obj = common_head->obj[( Sint16 )ew->rate_x] ;
	}

	/* the flash and the two models that fly in */
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( ew = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		ew->jmp_addr = dm09_01_move ;
		ew->in_screen = 0 ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->id = i ;
		ew->dir = 0 ;
		ew->draw_type = OBJ_POS | OBJ_SCALE ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->pos.x = 0.0f ;
		ew->pos.y = 0.0f ;
		switch( i ){
		case 0:
			ew->pos.z = -170.0f ;
			ew->scale.z = 0.0f ;
			ew->acc.z = 0.8f ;
			ew->timer0 = 40 ;
			ew->rate_x = 27 ;
			ew->type = 1 ;
			break ;
		case 1:
			ew->pos.z = -1000.0f ;
			ew->draw_type |= OBJ_ROT_X ;
			ew->rot.x = 0.0f ;
			ew->scale.z = 1.0f ;
			ew->type = 2 ;
			ew->acc.x = -60.0f ;
			ew->acc.y = 0.7f ;
			ew->acc.z = -770.0f ;
			ew->rate_x = 29 ;
			ew->type = 2 ;
			break ;
		case 2:
			ew->pos.z = -1000.0f ;
			ew->draw_type |= OBJ_ROT_X ;
			ew->scale.z = 1.0f ;
			ew->rot.x = 60.0f ;
			ew->acc.x = -30.0f ;
			ew->acc.y = 0.7f ;
			ew->acc.z = -770.0f ;
			ew->rate_x = 28 ;
			ew->type = 2 ;
			break ;
		}
		ew->obj_no = ew->rate_x ;
		ew->obj = common_head->obj[( Sint16 )ew->rate_x] ;
	}
}

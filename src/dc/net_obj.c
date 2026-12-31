/* The works of the network game's screens: the window of the name's choice, a word faded in
   and out, a mark shrunk into place, and the logo spun up with its pieces flying out; and the
   logo put up. */
#include "dc.h"
#include "net_wk.h"
#include "scr.h"
#include "system.h"

extern void tk_eff_release( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern void net_time_disp( void ) ;

extern Sint16 rank_set_tbl[] ;	/* the works' pictures, by the network's mode */
extern Uint8 Rank_Old ;
extern Uint8 USER_RANK ;

const Float net_obj_dummy_0[2] = { -80.0f, -160.0f } ;	/* not read */

/* the window of the name's choice, and its cursor */
void tk_eff_mv6( PLAYER_WORK *w )
{
	static const Float pos_tbl[4] = { -140.0f, -190.0f, 140.0f, -190.0f } ;
	NET_FILE *file ;

	file = (NET_FILE *)w->ef_w ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		netInit_Cursor( w ) ;
	case 1 :
		w->in_screen = 0 ;
		if( w->type == 0 ){
			if( file->ans_no == 0 ) w->in_screen = 1 ;
		}
		else {
			if( file->ans_no ) w->in_screen = 1 ;
			w->pos.x = pos_tbl[file->sel_no * 2] ;
			w->pos.y = pos_tbl[file->sel_no * 2 + 1] ;
		}
		if( file->mes_no == 1 ){
			w->routine_1 = 2 ;
			netInit_Cursor( w ) ;
		}
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		if( file->mes_no == 1 ) tk_kettei_sub( w ) ;
		else w->routine_1 = 0 ;
		break ;
	case 3 :
		if( file->mes_no ) tk_bright_sub( w ) ;
		else w->routine_1 = 0 ;
		break ;
	}
}

/* a word faded in, held and faded out */
void tk_rank_mark( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->col.a = 0.0f ;
		w->pos.z = 5.0f ;
		break ;
	case 1 :
		w->timer0 ++ ;
		w->col.a = nlSin( DEG_ANG( ANG_DEG( w->timer0 * 0x4000 / 10 ) ) ) ;
		if( w->timer0 >= 10 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 2 :
		if( w->timer0 ++ >= 30 ){
			w->routine_0 ++ ;
			w->timer0 = 20 ;
		}
		break ;
	case 3 :
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->in_screen = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4 :
		tk_eff_release( w ) ;
		break ;
	}
}

Float net_mark_shrink_add = 4.0f ;	/* the mark's shrink each frame */
Float net_obj_dummy_1 = -9.0f ;	/* not read */
Float net_mark_z = -8.0f ;	/* its depth */

/* a mark shrunk into place after its wait */
void tk_rank_mark2( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		if( -- w->obj_color ) break ;
		w->in_screen = 1 ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE | OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->pos.z = net_mark_z ;
		w->col.a = 1.0f ;
		w->scale.x = 50.0f ;
		w->scale.y = 50.0f ;
		break ;
	case 1 :
		w->scale.x -= net_mark_shrink_add ;
		w->scale.y -= net_mark_shrink_add ;
		if( w->scale.x <= 1.0f ){
			w->routine_0 ++ ;
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the logo's spin, for its first two seconds */
static void scale_z_move00( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->draw_type |= OBJ_ROT_Z ;
		w->acc.z = 3.0f ;
	case 1 :
		if( w->timer1 > 120 ) w->routine_1 ++ ;
		else w->rot.z = w->rot.z + w->acc.z ;
		break ;
	case 2 :
		break ;
	}
}

/* the logo: spun and scaled through its sizes, then faded out */
void tk_rankup_eff( PLAYER_WORK *w )
{
	static Float scale_tbl[5][2] = { { 0.2f, 0.2f }, { 3.0f, 3.0f }, { 1.0f, 1.0f }, { 5.0f, 5.0f }, { 9.0f, 9.0f } } ;
	static Sint16 time_tbl[5] = { 0, 4, 10, 45, 60 } ;

	w->timer1 ++ ;
	switch( w->routine_0 ){
	case 0 :
		if( -- w->obj_color ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->routine_3 = 0 ;
		w->routine_2 = 0 ;
		w->routine_1 = 0 ;
		w->dir = 0 ;
		w->draw_type = OBJ_POS | OBJ_SCALE ;
		w->scale.x = 2.5f ;
		w->scale.y = 2.5f ;
		w->pos.z = -9.0f ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		CpSnd_cm_sd_Req( 105, 8 ) ;
	case 1 :
		scale_z_move00( w ) ;
		if( w->timer1 >= time_tbl[w->dir] ){
			w->dir ++ ;
			if( w->dir >= 5 ){
				w->routine_0 ++ ;
				w->timer0 = 120 ;
				break ;
			}
			w->acc.x = ( scale_tbl[w->dir][0] - w->scale.x ) / ( time_tbl[w->dir] - w->timer1 ) ;
			w->acc.y = ( scale_tbl[w->dir][1] - w->scale.y ) / ( time_tbl[w->dir] - w->timer1 ) ;
		}
		w->scale.x = w->scale.x + w->acc.x ;
		w->scale.y = w->scale.y + w->acc.y ;
		break ;
	case 2 :
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->timer0 = 20 ;
			w->draw_type |= OBJ_TRNSL ;
			w->col.a = 1.0f ;
		}
		w->rot.z = w->rot.z + w->acc.z ;
		w->scale.x = w->scale.x + w->acc.x ;
		w->scale.y = w->scale.y + w->acc.y ;
		break ;
	case 3 :
		w->rot.z = w->rot.z + w->acc.z ;
		w->scale.x = w->scale.x + w->acc.x ;
		w->scale.y = w->scale.y + w->acc.y ;
		w->timer0 -- ;
		w->col.a = nlSin( DEG_ANG( ANG_DEG( w->timer0 * 0x4000 / 20 ) ) ) ;
		if( w->timer0 < 0 ) tk_eff_release( w ) ;
		break ;
	}
}

/* a piece of the logo, flown out from it and faded with it */
static void dm09_00_move( PLAYER_WORK *w )
{
	static Float move_tbl[8][6] = {
		{ -15.0f, 2.0f, 15.0f, 0.05f, 0.05f, 0.0f },
		{ -23.0f, -10.0f, 20.0f, 0.2f, 0.2f, 0.0f },
		{ -15.0f, 5.0f, 15.0f, 0.3f, 0.3f, 0.0f },
		{ 0.0f, -10.0f, 20.0f, 0.3f, 0.3f, 0.0f },
		{ 15.0f, 5.0f, 15.0f, 0.3f, 0.3f, 0.0f },
		{ 23.0f, -10.0f, 20.0f, 0.2f, 0.2f, 0.0f },
		{ 15.0f, 2.0f, 15.0f, 0.05f, 0.05f, 0.0f },
		{ 0.0f, -10.0f, 20.0f, 0.3f, 0.3f, 0.0f },
	} ;
	PLAYER_WORK *logo ;

	logo = w->master_add ;
	switch( w->routine_0 ){
	case 0 :
		w->obj_color -- ;
		if( w->obj_color >= 0 ) break ;
		w->timer0 -- ;
		if( w->timer0 >= 0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->col.a = 1.0f ;
		break ;
	case 1 :
		w->timer1 -- ;
		if( w->timer1 < 0 ){
			w->routine_0 ++ ;
			break ;
		}
		w->pos.x -= move_tbl[w->type][0] ;
		w->pos.y -= move_tbl[w->type][1] ;
		w->pos.z -= move_tbl[w->type][2] ;
		w->scale.x -= move_tbl[w->type][3] ;
		w->scale.y -= move_tbl[w->type][4] ;
		w->scale.z -= move_tbl[w->type][5] ;
		break ;
	case 2 :
		if( logo->routine_0 >= 3 ){
			w->timer0 = 20 ;
			w->routine_0 ++ ;
		}
		break ;
	case 3 :
		w->timer0 -- ;
		w->col.a = nlSin( DEG_ANG( ANG_DEG( w->timer0 * 0x4000 / 20 ) ) ) ;
		if( w->timer0 < 0 ) tk_eff_release( w ) ;
		break ;
	}
}

Float net_obj_dummy_2[7] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f } ;	/* not read */

/* the pieces: their waits, their places and sizes to start from */
NET_PIECE rank_cube_tbl[8] = {
	{ 1, 10, { -270.0f, 60.0f, 150.0f }, { 1.3f, 1.3f, 1.0f } },
	{ 5, 10, { -310.0f, -100.0f, 200.0f }, { 2.8f, 2.8f, 1.0f } },
	{ 10, 10, { -190.0f, 90.0f, 150.0f }, { 3.8f, 3.8f, 1.0f } },
	{ 15, 10, { 0.0f, -100.0f, 200.0f }, { 3.8f, 3.8f, 1.0f } },
	{ 10, 10, { 190.0f, 90.0f, 150.0f }, { 3.8f, 3.8f, 1.0f } },
	{ 5, 10, { 310.0f, -100.0f, 200.0f }, { 2.8f, 2.8f, 1.0f } },
	{ 1, 10, { 270.0f, 60.0f, 150.0f }, { 1.3f, 1.3f, 1.0f } },
	{ 20, 10, { 0.0f, -75.0f, 200.0f }, { 4.5f, 4.5f, 1.0f } },
} ;
Sint16 net_logo_waits[14] = { 32, 62, 75, 80, 144, 9, 9, 9, 9, 9, 9, 9, 36, 42 } ;	/* the works' waits */

/* the logo put up: a word, a mark, the logo and the eight pieces that fly out of it */
void nwSetEff_RankUpDown( Uint8 flag )
{
	PLAYER_WORK *w ;
	PLAYER_WORK *logo ;
	int i ;

	w = tk_eff_set( 1, rank_set_tbl[Rank_Old], tk_rank_mark ) ;
	w->obj_color = net_logo_waits[0] ;
	w->in_screen = 0 ;
	w->type0 = 0 ;
	w = tk_eff_set( 1, rank_set_tbl[USER_RANK], tk_rank_mark2 ) ;
	w->obj_color = net_logo_waits[1] ;
	w->in_screen = 0 ;
	w->type0 = 0 ;
	logo = tk_eff_set( 1, flag + 106, tk_rankup_eff ) ;
	logo->obj_color = net_logo_waits[2] ;
	logo->in_screen = 0 ;
	for( i = 0 ; i < 7 ; i ++ ){
		w = tk_eff_set( 1, 9, dm09_00_move ) ;
		w->in_screen = 0 ;
		/* a model's bytes: type its row of moves, dir the step it is in */
		w->id = 0 ;
		w->dir = 0 ;
		w->type = i ;
		w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
		w->master_add = logo ;
		w->timer0 = rank_cube_tbl[i].timer0 ;
		w->timer1 = rank_cube_tbl[i].timer1 ;
		w->obj_color = net_logo_waits[3] ;
		w->pos = rank_cube_tbl[i].pos ;
		w->scale = rank_cube_tbl[i].scale ;
	}
	if( flag == 0 ) w = tk_eff_set( 1, 0xba, dm09_00_move ) ;
	else w = tk_eff_set( 1, 42, dm09_00_move ) ;
	w->in_screen = 0 ;
	w->id = 0 ;
	w->dir = 0 ;
	w->type = i ;
	w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
	w->master_add = logo ;
	w->timer0 = rank_cube_tbl[7].timer0 ;
	w->timer1 = rank_cube_tbl[7].timer1 ;
	w->obj_color = net_logo_waits[3] ;
	w->pos = rank_cube_tbl[7].pos ;
	w->scale = rank_cube_tbl[7].scale ;
	net_time_disp() ;
}

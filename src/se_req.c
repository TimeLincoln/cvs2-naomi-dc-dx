/* The requests for sounds: the music, the fighters' shared sounds and their own voices panned to
   where they stand, the stage's, the menus' and the narrator's, and the sounds of a hit, a jump, a
   landing, a fall and an animation's frame. */
#include "work.h"
#include "o_sub1.h"
#include "se_req.h"
#include "scr.h"

#define PAN_W	384	/* the width the pan is reckoned over, in 16 steps */

static int water_sd_ck( PLAYER_WORK *w ) ;
static Uint16 get_2d_pan( PLAYER_WORK *w ) ;

extern HIT_DATA *hit_keeper[2] ;	/* the attack that hit each fighter (hit.c) */

/* a character that lands and falls heavily */
static const Uint8 Cos_Player_tbl[PL_MAX] = {
	1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1,
	1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 1, 0, 1, 1,
	0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
} ;

/* a hit's sound kind's strength, 0 to 2, from kind -1 */
static Sint8 dm_voice_lv_tbl[36] = {
	1,
	0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0
} ;


/****************************************************************/
/*			The music stopped									*/
/****************************************************************/
void bgm_stop( void )
{
#ifdef CVS2_REV2
	sound_all_off() ;
	sdStreamStopN() ;
#endif
}

/****************************************************************/
/*			The sounds stopped, and the music's stream paused	*/
/*			while a scene loads									*/
/****************************************************************/
void bgm_prepare( void )
{
#ifdef TARGET_DC
	port_sound_off( 1 ) ;
	port_sound_off( 3 ) ;
	port_sound_off( 4 ) ;
	stg_se_off() ;
	stream_pause( 1 ) ;
	sound_all_off() ;
#endif
}

#ifdef TARGET_DC
/****************************************************************/
/*			The music's stream started							*/
/****************************************************************/
void bgm_start( void )
{
	stream_pause( 0 ) ;
}

void bgm_start_dummy( void )
{
}

/****************************************************************/
/*			Song no, when the music is on						*/
/****************************************************************/
void bgm_load( Uint8 no )
{
	if( CS_Option_Work.bgm_on ) song_req( no ) ;
}
#else
/****************************************************************/
/*			Song no												*/
/****************************************************************/
void bgm_req( Uint8 no )
{
	song_req( no ) ;
}
#endif

void bgm_dummy( void )
{
}

/****************************************************************/
/*			Shared sound no, from where the fighter stands		*/
/****************************************************************/
void CpSnd_cm_vo_Req( PLAYER_WORK *w, Uint8 code )
{
	int pan ;

#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	sound_req( 0x11, code, pan, w->pl_id ) ;
}

/****************************************************************/
/*			The same, for an effect								*/
/****************************************************************/
void CpSnd_cw_vo_Req( PLAYER_WORK *w, Uint8 no )
{
	int pan ;

#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	sound_req( 0x11, no, pan, w->pl_no ) ;
}

/****************************************************************/
/*			The character's own sound no; the second side's		*/
/*			from the first's port when both play the same one	*/
/****************************************************************/
void CpSnd_pl_vo_Req( PLAYER_WORK *w, Uint8 no )
{
	int port, pan ;

#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
#if defined( HOST_PORT ) && defined( TARGET_DC )
	if( assist_is( w ) || tag_posing( w ) ) return ;	/* its character's sounds are not in the side's pack: a tag assist is silent */
#endif
	port = w->pl_id && player_work[0].pl_type == w->pl_type ? 3 : w->pl_id + 3 ;
	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	sound_req( ( port << 4 ) + w->pl_id + 3, no, pan, w->pl_id ) ;
}

/****************************************************************/
/*			The same, for an effect								*/
/****************************************************************/
void CpSnd_wk_vo_Req( PLAYER_WORK *w, Uint8 code )
{
	int pan, side ;

#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	side = w->pl_no ;
	sound_req( ( ( side + 3 ) << 4 ) + side + 3, code, pan, side ) ;
}

/****************************************************************/
/*			The stage's sound no, from the middle				*/
/****************************************************************/
void CpSnd_st_vo_Req( Uint8 no )
{
#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	sound_req( 0x22, no, 0, 0 ) ;
}

/****************************************************************/
/*			The stage's sound no, from where its model is		*/
/****************************************************************/
void CpSnd_sw_vo_Req( PLAYER_WORK *w, Uint8 no )
{
	int pan ;

#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	pan = get_2d_pan2( w ) / 24 ;
	pan &= 15 ;
	sound_req( 0x22, no, pan, 0 ) ;
}

/****************************************************************/
/*			The stage's sound no moved to pan					*/
/****************************************************************/
void CpSnd_st_pan_Req( PLAYER_WORK *w, Uint8 no, int pan )
{
#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	se_pan_req( 0x22, no, pan, 0 ) ;
}

/****************************************************************/
/*			The stage's sound no's volume						*/
/****************************************************************/
void CpSnd_st_vol_Req( PLAYER_WORK *w, Uint8 no, Uint8 vol )
{
#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	se_vol_req( 0x22, no, vol ) ;
}

/****************************************************************/
/*			A sound of the common pack, for the menus			*/
/****************************************************************/
void CpSnd_cm_sd_Req( Uint8 code, Sint32 pos )
{
#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	sound_req( 0x11, code, pos, 0 ) ;
}

#ifdef CVS2_REV2
/****************************************************************/
/*			The same, with the sounds off						*/
/****************************************************************/
void CpSnd_cm_sd_Req2( Uint8 no, Sint32 pan )
{
	sound_req( 0x11, no, pan, 0 ) ;
}
#endif

/****************************************************************/
/*			A sound of the common pack							*/
/****************************************************************/
void CpSnd_na_vo_Req( Uint8 code, Sint32 pos )
{
#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	sound_req( 0x11, code, pos, 0 ) ;
}

/****************************************************************/
/*			A narrator's line									*/
/****************************************************************/
void CpSnd_sl_vo_Req( Uint8 no, Sint32 pan, Sint32 unused )
{
#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	sound_req( 0x33, no, pan, 0 ) ;
}

/****************************************************************/
/*			A narrator's line's volume							*/
/****************************************************************/
void CpSnd_sl_vol_Req( Uint8 no, Uint8 vol )
{
#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	se_vol_req( 0x33, no, vol ) ;
}

/****************************************************************/
/*			The coin's sound: with no credit yet, one of the	*/
/*			narrator's three lines after it						*/
/****************************************************************/
void CreditSd( int type )
{
	int r ;

#ifdef TARGET_DC
	if( !CS_Option_Work.se_on ) return ;
#endif
	if( !type ) CpSnd_cm_sd_Req( 0x9f, 8 ) ;
	else {
		r = Rnd() % 3 ;
		CpSnd_cm_sd_Req( 0x92, 8 ) ;
		CpSnd_na_vo_Req( r + 125, 8 ) ;
	}
}

/****************************************************************/
/*			Its cry, once										*/
/****************************************************************/
void pl_die1_sd( PLAYER_WORK *w )
{
	if( !w->pl_dead_vc ){
		pl_all_stop( w ) ;
		w->pl_dead_vc = 1 ;
	}
}

void pl_die2_sd( PLAYER_WORK *w )
{
	if( !w->pl_dead_vc ){
		pl_all_stop( w ) ;
		w->pl_dead_vc = 1 ;
	}
}

/****************************************************************/
/*			Its cry, and now and then a voice of pain while it	*/
/*			still lives											*/
/****************************************************************/
void pl_dm0_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	if( w->damage_new >= 0 && !( Rnd() & 3 ) ) CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 1 ) ;
}

/****************************************************************/
/*			The same, by the strength of the hit				*/
/****************************************************************/
void pl_dm1_sd( PLAYER_WORK *w )
{
	HIT_DATA *hd = hit_keeper[w->pl_id] ;

	pl_all_stop( w ) ;
	if( hd->sound_No >= 0 && w->damage_new >= 0 ){
		switch( dm_voice_lv_tbl[hd->sound_No + 1] ){
		case 0 :
			if( !( Rnd() & 3 ) ) CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 1 ) ;
			break ;
		case 1 :
			if( !( Rnd() & 3 ) ) CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 2 ) ;
			break ;
		case 2 :
			if( !( Rnd() & 1 ) ) CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 2 ) ;
			break ;
		}
	}
}

/****************************************************************/
/*			The same, in the air or not							*/
/****************************************************************/
void dm_air_voice_req( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	if( w->damage_new >= 0 ){
		if( w->jump_flag ) CpSnd_pl_vo_Req( w, 3 ) ;
		else if( !( Rnd() & 1 ) ) CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 2 ) ;
	}
}

/****************************************************************/
/*			One of the three									*/
/****************************************************************/
void dm_voice_sel_req( PLAYER_WORK *w, int kind )
{
	if( kind == 0 ) pl_dm0_sd( w ) ;
	else if( kind == 1 ) pl_dm1_sd( w ) ;
	else dm_air_voice_req( w ) ;
}

/****************************************************************/
/*			Its cry, and a shared sound							*/
/****************************************************************/
void pl_punch0_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 0 ) ;
}

void pl_punch1_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 1 ) ;
}

void pl_punch2_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 2 ) ;
}

void pl_kick0_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 4 ) ;
}

void pl_kick1_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 5 ) ;
}

void pl_kick2_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 6 ) ;
}

/****************************************************************/
/*			Its cry, and a shared sound, 8 more by its			*/
/*			opponent's blade_flag								*/
/****************************************************************/
void pl_blade0_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	if( w->vs_player->blade_use ) CpSnd_cm_vo_Req( w, 8 ) ;
	else CpSnd_cm_vo_Req( w, 0 ) ;
}

void pl_blade1_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	if( w->vs_player->blade_use ) CpSnd_cm_vo_Req( w, 9 ) ;
	else CpSnd_cm_vo_Req( w, 1 ) ;
}

void pl_blade2_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	if( w->vs_player->blade_use ) CpSnd_cm_vo_Req( w, 10 ) ;
	else CpSnd_cm_vo_Req( w, 2 ) ;
}

/****************************************************************/
/*			Its cry, and a shared sound							*/
/****************************************************************/
void pl_explose_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 16 ) ;
}

void pl_fire_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 17 ) ;
}

void pl_elec_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 18 ) ;
}

void pl_tight_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 19 ) ;
}

void pl_bite_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 20 ) ;
}

void pl_bone_sd( PLAYER_WORK *w )
{
	pl_all_stop( w ) ;
	CpSnd_cm_vo_Req( w, 21 ) ;
}

void pl_se_dummy_0( PLAYER_WORK *w ) {}
void pl_se_dummy_1( PLAYER_WORK *w ) {}
void pl_se_dummy_2( PLAYER_WORK *w ) {}
void pl_se_dummy_3( PLAYER_WORK *w ) {}
void pl_se_dummy_4( PLAYER_WORK *w ) {}
void pl_se_dummy_5( PLAYER_WORK *w ) {}
void pl_se_dummy_6( PLAYER_WORK *w ) {}
void pl_se_dummy_7( PLAYER_WORK *w ) {}
void pl_se_dummy_8( PLAYER_WORK *w ) {}

/****************************************************************/
/*			A shared sound, and sound 0xff after it when		*/
/*			water_sd_ck asks										*/
/****************************************************************/
void pl_down1_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 50 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_down2_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 51 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_down3_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 52 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_down4_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 53 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_fstep_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 62 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_fstepe_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 54 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_rune_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 75 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_bstep_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 63 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_bstepe_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 55 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

/****************************************************************/
/*			The jump's sound, by its weight and sjump_flag			*/
/****************************************************************/
void pl_jump_sd( PLAYER_WORK *w )
{
	Uint8 code ;

	if( Cos_Player_tbl[w->pl_type] ) code = w->sjump_flag == +1 ? 60 : 58 ;	/* -1 a short hop, 0 a jump, +1 a super jump */
	else code = w->sjump_flag == +1 ? 61 : 59 ;
	CpSnd_cm_vo_Req( w, code ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

/****************************************************************/
/*			The landing's sound									*/
/****************************************************************/
void pl_land_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, w->sjump_flag == 1 ? 65 : 64 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

/****************************************************************/
/*			A shared sound										*/
/****************************************************************/
void pl_trijump_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 49 ) ;
}

/****************************************************************/
/*			The fall's sound, by its weight						*/
/****************************************************************/
void pl_spin_sd( PLAYER_WORK *w )
{
	Uint8 code ;

	code = Cos_Player_tbl[w->pl_type] ? 56 : 57 ;
	CpSnd_cm_vo_Req( w, code ) ;
}

/****************************************************************/
/*			Shared sound 33, and its sound 69					*/
/****************************************************************/
void pl_sake_vc( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 33 ) ;
	CpSnd_pl_vo_Req( w, 69 ) ;
}

/****************************************************************/
/*			Shared sound 76, and its opponent's cry				*/
/****************************************************************/
void pl_atemi_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 76 ) ;
	CpSnd_pl_vo_Req( w->vs_player, 54 ) ;
}

/****************************************************************/
/*			The sound of a blow, by its strength and the two	*/
/*			fighters, with a voice for some						*/
/****************************************************************/
void pl_guard_sd( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *hd = hit_keeper[w->pl_id] ;

	pl_all_stop( w ) ;
	if( w->pl_type == PL_NAKORURU || w->pl_type == PL_EAGLE || w->pl_type == PL_MAKI || w->pl_type == PL_HIBIKI
	 || w->pl_type == PL_HAOHMARU || w->pl_type == PL_ROLENTO ){
		if( em->pl_type == PL_VEGA && em->blade_use && hd->sound_No >= 6 && hd->sound_No <= 8 ){
			CpSnd_cm_vo_Req( w, w->guard_point - 16 < 0 ? 45 : 44 ) ;
			if( Rnd() & 1 ) CpSnd_pl_vo_Req( w, 50 ) ;
			else CpSnd_pl_vo_Req( w, 51 ) ;
		} else if( ( ( hd->sound_No >= 6 && hd->sound_No <= 8 ) || hd->sound_No == 21 ) && em->pl_type != PL_VEGA ){
			if( Rnd() & 1 ) CpSnd_pl_vo_Req( w, 50 ) ;
			else CpSnd_pl_vo_Req( w, 51 ) ;
		}
	}
	if( w->pl_type == PL_VEGA && w->blade_use ) CpSnd_cm_vo_Req( w, w->guard_point - 16 < 0 ? 47 : 46 ) ;
	else if( ( w->pl_type == PL_HAOHMARU || w->pl_type == PL_NAKORURU ) && hd->sound_No == 21 ) CpSnd_cm_vo_Req( w, w->guard_point - 16 < 0 ? 47 : 46 ) ;
	else CpSnd_cm_vo_Req( w, w->guard_point - 16 < 0 ? 45 : 44 ) ;
}

/****************************************************************/
/*			Shared sound 68, and its sound 5					*/
/****************************************************************/
void pl_crash_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 68 ) ;
	CpSnd_pl_vo_Req( w, 5 ) ;
}

/****************************************************************/
/*			The grabbed opponent's cry							*/
/****************************************************************/
void pl_catch_sd( PLAYER_WORK *w )
{
	pl_piyo_stop( w->vs_player ) ;
	pl_all_stop( w->vs_player ) ;
	CpSnd_cm_vo_Req( w, 43 ) ;
}

/****************************************************************/
/*			A shared sound										*/
/****************************************************************/
void pl_sliding_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 48 ) ;
}

/****************************************************************/
/*			The menus' sound of its groove						*/
/****************************************************************/
void pl_spcom_sd( PLAYER_WORK *w )
{
	int pan ;
	int no ;

	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	switch( w->gauge_type ){
	case 0 :
	case 1 :
	case 2 :
		no = 96 ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		no = 97 ;
		break ;
	default :
		return ;
	}
	CpSnd_cm_sd_Req( no, pan ) ;
}

/****************************************************************/
/*			The menus' sound 98, from where it stands			*/
/****************************************************************/
void pl_oricom_sd( PLAYER_WORK *w )
{
	int pan ;

	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	CpSnd_cm_sd_Req( 98, pan ) ;
}

/****************************************************************/
/*			A shared sound of its groove						*/
/****************************************************************/
void pl_piyo_sd( PLAYER_WORK *w )
{
	switch( w->gauge_type ){
	case 0 :
	case 1 :
	case 2 :
	case -1 :
		CpSnd_cm_vo_Req( w, 69 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		CpSnd_cm_vo_Req( w, 70 ) ;
		break ;
	}
}

/****************************************************************/
/*			Shared sound 79, for some grooves					*/
/****************************************************************/
void pl_piyo_stop( PLAYER_WORK *w )
{
	switch( w->gauge_type ){
	case 0 :
	case 1 :
	case 2 :
	case -1 :
		CpSnd_cm_vo_Req( w, 79 ) ;
		break ;
	}
}

/****************************************************************/
/*			Shared sounds and the character's own				*/
/****************************************************************/
void pl_kiai_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 66 ) ;
}

void pl_kiai_off_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 67 ) ;
}

void pl_kiai_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 15 ) ;
}

void pl_escape_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 6 ) ;
	CpSnd_cm_vo_Req( w, 63 ) ;
	if( water_sd_ck( w ) ) CpSnd_cm_vo_Req( w, 0xff ) ;
}

void pl_se55b_set( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 55 ) ;
}

void pl_suka_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 14 ) ;
}

void pl_chou1_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 16 ) ;
}

void pl_chou2_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 17 ) ;
}

void pl_sound18_set( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 18 ) ;
}

/****************************************************************/
/*			The gauge's level's sound, by its groove			*/
/****************************************************************/
void pl_gauge_max_sd( PLAYER_WORK *w )
{
	int pan ;

	if( Sys->game_status == PLAY_DEMO ) return ;
	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	switch( w->gauge_type ){
	case 0 :
	case 1 :
	case 2 :
	case -1 :
		CpSnd_cm_sd_Req( w->pl_id + 112, 0 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		CpSnd_cm_sd_Req( w->pl_id + 114, pan ) ;
		break ;
	}
}

/****************************************************************/
/*			The character's own sounds							*/
/****************************************************************/
void pl_oricom_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 64 ) ;
}

void pl_block_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 65 ) ;
}

void pl_adv_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 66 ) ;
}

void pl_sound67_set( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 67 ) ;
}

void pl_down_vc( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 68 ) ;
}

/****************************************************************/
/*			One of the character's voices: its sound, and the	*/
/*			frames it lasts; 0 for none							*/
/****************************************************************/
int pl_speech( PLAYER_WORK *w, int no )
{
	Sint16 *tbl ;
	Sint8 se ;
	Sint32 n ;

	tbl = voice_tbl[w->pl_type] ;
	if( tbl[n = no * 2] == -1 ) return 0 ;	/* n, the voice's pair in the row */
	se = tbl[n] ;
	if( se == -1 ) return 0 ;
	CpSnd_pl_vo_Req( w, se ) ;
	return ( Uint16 )tbl[n + 1] ;
}

/****************************************************************/
/*			Shared sounds										*/
/****************************************************************/
void pl_setoff_sd( PLAYER_WORK *w )
{
	CpSnd_cw_vo_Req( w, 42 ) ;
}

void pl_nuke_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 41 ) ;
	CpSnd_pl_vo_Req( w, 5 ) ;
	CpSnd_pl_vo_Req( w->vs_player, 5 ) ;
}

void pl_sting_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 12 ) ;
}

void pl_shell_hit_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 22 ) ;
}

void pl_sp0_hit_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 23 ) ;
}

void pl_sp1_hit_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 24 ) ;
}

void pl_no_hit_sd( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 54 ) ;
	CpSnd_cm_vo_Req( w, 25 ) ;
}

void pl_gd_cancel_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 71 ) ;
}

void pl_counter_sd( PLAYER_WORK *w )
{
}

void pl_block_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 73 ) ;
}

void pl_jdef_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 77 ) ;
}

void pl_n_max_sd( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 74 ) ;
}

/****************************************************************/
/*			The menus' sounds for the gauge, by side			*/
/****************************************************************/
void pl_n_stock_sd( PLAYER_WORK *w )
{
	int pan ;

	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	CpSnd_cm_sd_Req( w->pl_id + 116, pan ) ;
}

void pl_k_stock_sd( PLAYER_WORK *w )
{
	int pan ;

	pan = get_2d_pan( w ) / 24 ;
	pan &= 15 ;
	CpSnd_cm_sd_Req( w->pl_id + 118, pan ) ;
}

/****************************************************************/
/*			The character's own sounds							*/
/****************************************************************/
void pl_vc_stop( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 52 ) ;
}

void pl_sd_stop( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 53 ) ;
}

void pl_dm_stop( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 71 ) ;
}

void pl_all_stop( PLAYER_WORK *w )
{
	CpSnd_pl_vo_Req( w, 54 ) ;
}

/****************************************************************/
/*			The sound of the hit that struck the fighter, by	*/
/*			its kind; -1 none									*/
/****************************************************************/
void pl_hit_tbl_sd( PLAYER_WORK *w, Sint8 code )
{
	static void ( *hit_sd_tbl[] )( PLAYER_WORK *w ) = {
		pl_punch0_sd, pl_punch1_sd, pl_punch2_sd, pl_kick0_sd, pl_kick1_sd,
		pl_kick2_sd, pl_blade0_sd, pl_blade1_sd, pl_blade2_sd, pl_catch_sd,
		pl_guard_sd, pl_punch0_sd, pl_bone_sd, pl_tight_sd, pl_elec_sd,
		pl_down3_sd, pl_crash_sd, pl_explose_sd, pl_fire_sd, pl_bite_sd,
		pl_down4_sd, pl_sting_sd, pl_shell_hit_sd, pl_sp0_hit_sd, pl_sp1_hit_sd,
		pl_no_hit_sd
	} ;

	if( code != -1 ) hit_sd_tbl[code]( w ) ;
}

/****************************************************************/
/*			An animation frame's sound: shared, the				*/
/*			character's own, or one of its voices				*/
/****************************************************************/
void pl_chr_tbl_sd( PLAYER_WORK *w, Uint16 code )
{
	int kind ;

	kind = code & 0xf000 ;
	if( kind == 0x1000 ){
		if( w->pl_type == PL_VEGA && ( ( Uint8 )code == 38 || ( Uint8 )code == 39 || ( Uint8 )code == 40 ) && !w->blade_use ) CpSnd_cm_vo_Req( w, code + 0xfa ) ;
		else CpSnd_cm_vo_Req( w, code ) ;
		if( ( kind = code & 0x0f00U ) == 0x100 ){
			if( !( Rnd() & 3 ) ) CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 8 ) ;
		} else if( kind == 0x200 ){
			if( !( Rnd() & 3 ) ) CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 9 ) ;
		} else if( kind == 0x300 ){
			if( !( Rnd() & 1 ) ) CpSnd_pl_vo_Req( w, ( Rnd() & 1 ) + 9 ) ;
		}
	} else if( kind == 0x3000 ) CpSnd_pl_vo_Req( w, code ) ;
	else if( kind == 0xf000 ) pl_speech( w, ( Uint8 )code ) ;
}

/****************************************************************/
/*			An effect's animation frame's sound					*/
/****************************************************************/
void wk_chr_tbl_sd( PLAYER_WORK *w, Uint16 code )
{
	if( ( code & 0xf000 ) == 0x1000 ) CpSnd_cw_vo_Req( w, code ) ;
	else if( ( code & 0xf000 ) == 0x3000 ) CpSnd_wk_vo_Req( w, code ) ;
}

/*==============================================================*/
/*			A second sound after some: never					*/
/*==============================================================*/
static int water_sd_ck( PLAYER_WORK *w )
{
	return 0 ;
}

/*==============================================================*/
/*			The fighter's place on the screen, 0 to 383			*/
/*==============================================================*/
static Uint16 get_2d_pan( PLAYER_WORK *w )
{
	Sint16 pan ;

	pan = w->xyz.x.w.h - cam_w[0].pos.x * 384.0f / 640.0f + 192.0f ;
	if( pan < 0 ) pan = 0 ;
	if( pan > PAN_W - 1 ) pan = PAN_W - 1 ;
	return pan ;
}

/****************************************************************/
/*			A model's pan, 0 to 15								*/
/****************************************************************/
Uint16 get_2d_pan2( PLAYER_WORK *w )
{
	Sint16 pan ;

	pan = w->pos.x - cam_w[0].pos.x * 384.0f / 640.0f + 192.0f ;
	if( pan < 0 ) pan = 0 ;
	if( pan > PAN_W - 1 ) pan = PAN_W - 1 ;
	return pan / 24 & 15 ;
}

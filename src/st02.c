/* Stage 2's models: kind 4's, which passes along its lines once a lap with its parts, its puffs
   and its sound, and the ones that stir as it goes by. */
#include "system.h"
#include "work.h"
#include "se_req.h"
#include "stg_ef.h"
#include "scr.h"

static void st02_00_move( PLAYER_WORK *ew ) ;
static void st02_01_move( PLAYER_WORK *ew ) ;
static void st02_02_move( PLAYER_WORK *ew ) ;
static void st02_03_move( PLAYER_WORK *ew ) ;
static void st02_04_move( PLAYER_WORK *ew ) ;
static void st02_05_move( PLAYER_WORK *ew ) ;
static void st02_06_move( PLAYER_WORK *ew ) ;
static void st02_07_move( PLAYER_WORK *ew ) ;
static void st02_08_move( PLAYER_WORK *ew ) ;
static void st02_09_move( PLAYER_WORK *ew ) ;
static void st02_10_move( PLAYER_WORK *ew ) ;
static void st02_11_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 2 model's frame, by its kind				*/
/****************************************************************/
void st02_wk_move( PLAYER_WORK *ew )
{
	static void ( *st02_wk_jmp_tbl[12] )( PLAYER_WORK *ew ) = {
		st02_00_move, st02_01_move, st02_02_move, st02_03_move, st02_04_move, st02_05_move,
		st02_06_move, st02_07_move, st02_08_move, st02_09_move, st02_10_move, st02_11_move,
	} ;

	ew->in_screen = 1 ;
	/* a stage effect's bytes: type its routine (st02_wk_jmp_tbl), id its first model; dir and type0 its routine's own */
	st02_wk_jmp_tbl[ew->type]( ew ) ;
}

/* kind 4's lines on the near side (dir 0): its turns on x, y and z, in 1440/65536ths of a
   degree, and its height and depth, in 16ths */
static TBL_POINT stg2_rx0[30] = {
	{ -781, 4 }, { -977, 124 }, { 1460, 196 }, { -1251, 268 }, { -1442, 292 }, { 792, 332 },
	{ 1719, 368 }, { -990, 416 }, { -616, 532 }, { 1719, 596 }, { -196, 662 }, { -1218, 736 },
	{ 238, 762 }, { 1469, 810 }, { 1748, 888 }, { -547, 928 }, { -584, 970 }, { 675, 1006 },
	{ 1193, 1034 }, { -246, 1052 }, { 411, 1074 }, { -757, 1106 }, { -378, 1116 }, { 148, 1124 },
	{ -712, 1134 }, { -935, 1150 }, { -803, 1160 }, { -579, 1164 }, { 609, 1176 }, { 3006, 1198 },
} ;
static TBL_POINT stg2_ry0[17] = {
	{ 0, 4 }, { -314, 120 }, { 174, 208 }, { -764, 268 }, { 0, 292 }, { 0, 336 },
	{ -26, 352 }, { 736, 396 }, { -768, 544 }, { 111, 678 }, { -445, 756 }, { -338, 840 },
	{ 0, 888 }, { 55, 932 }, { -161, 1018 }, { 16, 1078 }, { 0, 1104 },
} ;
static TBL_POINT stg2_rz0[18] = {
	{ 0, 4 }, { -621, 132 }, { 0, 196 }, { 0, 292 }, { 469, 338 }, { 171, 344 },
	{ 0, 416 }, { 785, 528 }, { -338, 676 }, { -465, 748 }, { 0, 840 }, { 0, 888 },
	{ 380, 936 }, { 0, 1040 }, { 0, 1124 }, { -272, 1166 }, { 236, 1174 }, { -46, 1192 },
} ;
static TBL_POINT stg2_y0[19] = {
	{ 1648, 4 }, { 1914, 116 }, { 1866, 180 }, { 1409, 256 }, { 1753, 324 }, { 1223, 400 },
	{ 1511, 528 }, { 1009, 686 }, { 987, 762 }, { 606, 896 }, { 891, 976 }, { 438, 1030 },
	{ 423, 1058 }, { 407, 1080 }, { 353, 1094 }, { 376, 1136 }, { 691, 1162 }, { 532, 1192 },
	{ 580, 1234 },
} ;
static TBL_POINT stg2_z0[12] = {
	{ -14879, 4 }, { -13163, 168 }, { -12121, 284 }, { -11179, 396 }, { -10846, 474 }, { -8936, 624 },
	{ -8427, 676 }, { -6105, 904 }, { -3293, 1092 }, { -1065, 1152 }, { 549, 1196 }, { 2687, 1268 },
} ;
static TBL_POINT *stg2_line0[5] = { stg2_rx0, stg2_ry0, stg2_rz0, stg2_y0, stg2_z0, } ;
static Sint8 stg2_line0_n[5] = { 30, 17, 18, 19, 12, } ;

/* and on the far side */
static TBL_POINT stg2_rx1[49] = {
	{ -802, 4 }, { 318, 72 }, { -620, 92 }, { 214, 160 }, { -646, 192 }, { 631, 196 },
	{ -1350, 248 }, { 422, 280 }, { -124, 312 }, { -489, 344 }, { -1167, 384 }, { 1035, 408 },
	{ -724, 456 }, { -1106, 512 }, { 1380, 540 }, { 120, 560 }, { -479, 572 }, { 1215, 604 },
	{ 407, 656 }, { -427, 680 }, { -1157, 744 }, { 381, 784 }, { 1111, 820 }, { -1022, 888 },
	{ 904, 922 }, { 1063, 956 }, { 150, 962 }, { -494, 978 }, { 501, 988 }, { 1146, 1004 },
	{ 1011, 1024 }, { 176, 1048 }, { -260, 1058 }, { 501, 1064 }, { 325, 1074 }, { -397, 1080 },
	{ -602, 1088 }, { -230, 1098 }, { 359, 1102 }, { 854, 1118 }, { 1098, 1132 }, { 567, 1144 },
	{ -442, 1152 }, { -1240, 1164 }, { -661, 1174 }, { 2699, 1196 }, { 3012, 1248 }, { 2374, 1296 },
	{ 4448, 1596 },
} ;
static TBL_POINT stg2_ry1[29] = {
	{ 0, 4 }, { 0, 72 }, { -379, 96 }, { 367, 148 }, { 0, 192 }, { 0, 196 },
	{ 320, 248 }, { -313, 308 }, { 0, 344 }, { 0, 412 }, { -417, 456 }, { 396, 520 },
	{ 0, 572 }, { -398, 604 }, { 0, 656 }, { -161, 684 }, { 0, 744 }, { 500, 792 },
	{ 528, 832 }, { 0, 888 }, { 0, 932 }, { -112, 996 }, { -577, 1032 }, { 0, 1048 },
	{ 0, 1080 }, { -105, 1100 }, { 0, 1128 }, { 0, 1160 }, { 0, 1600 },
} ;
static TBL_POINT stg2_rz1[38] = {
	{ 0, 4 }, { 0, 72 }, { 0, 92 }, { 0, 160 }, { 0, 192 }, { 0, 196 },
	{ 0, 248 }, { -190, 280 }, { 0, 312 }, { 0, 344 }, { -559, 376 }, { 0, 412 },
	{ 405, 460 }, { 0, 520 }, { 0, 560 }, { 0, 572 }, { 0, 604 }, { 0, 656 },
	{ 0, 680 }, { 538, 760 }, { 0, 784 }, { -313, 824 }, { 0, 888 }, { 0, 932 },
	{ 0, 956 }, { 0, 964 }, { 462, 1000 }, { 0, 1024 }, { -303, 1048 }, { 0, 1056 },
	{ -284, 1072 }, { 0, 1080 }, { -454, 1100 }, { 0, 1112 }, { 538, 1132 }, { 0, 1160 },
	{ -921, 1178 }, { -1325, 1600 },
} ;
static TBL_POINT stg2_y1[35] = {
	{ 1600, 4 }, { 1918, 40 }, { 1921, 76 }, { 1973, 100 }, { 1816, 120 }, { 1681, 160 },
	{ 1782, 188 }, { 1605, 232 }, { 1734, 272 }, { 1698, 280 }, { 1374, 320 }, { 1576, 372 },
	{ 1527, 404 }, { 1098, 448 }, { 1410, 512 }, { 1231, 556 }, { 1236, 584 }, { 983, 624 },
	{ 881, 668 }, { 921, 680 }, { 971, 720 }, { 1076, 748 }, { 1076, 788 }, { 402, 854 },
	{ 819, 908 }, { 349, 952 }, { 650, 988 }, { 110, 1040 }, { 282, 1080 }, { 482, 1104 },
	{ 301, 1128 }, { 77, 1156 }, { 456, 1180 }, { 837, 1218 }, { 414, 1600 },
} ;
static TBL_POINT stg2_z1[18] = {
	{ -14815, 4 }, { -13861, 40 }, { -12878, 160 }, { -12350, 200 }, { -11620, 312 }, { -10920, 368 },
	{ -8508, 564 }, { -8251, 620 }, { -7644, 720 }, { -6750, 800 }, { -5611, 920 }, { -4375, 984 },
	{ -3965, 1042 }, { -2733, 1084 }, { -2110, 1116 }, { -1384, 1152 }, { 2040, 1240 }, { 2417, 1600 },
} ;
static TBL_POINT *stg2_line1[5] = { stg2_rx1, stg2_ry1, stg2_rz1, stg2_y1, stg2_z1, } ;
static Sint8 stg2_line1_n[5] = { 49, 29, 38, 35, 18, } ;

/* where kind 4's two parts sit on it */
static VEC3 stg2_part_pos[2] = {
	{ 0.0f, 4.5f, 18.0f },
	{ 0.0f, 4.5f, -14.0f },
} ;

/* the frames kind 4 sets its puffs at, on each side */
static Sint16 stg2_puff0[13] = {
	78, 232, 592, 614, 716, 748, 778, 1106, 1138, 1218, 1280, 1292, 1298,
} ;
static Sint16 stg2_puff1[14] = {
	48, 144, 202, 292, 582, 624, 806, 1098, 1164, 1254, 1292, 1312, 1326, 1536,
} ;
static Sint16 *stg2_puff_tbl[2] = { stg2_puff0, stg2_puff1, } ;
static Sint16 stg2_puff_n[2] = { 13, 14, } ;

/* where kind 4's texture is placed on it */
static VEC3 stg2_org[1] = { { 0.0f, 0.0f, 0.0f } } ;

/* kind 4's sound's pan, by side and where the camera is; one with its top bit set (-113, 0x80
   and 15) is played three quarters as loud */
static Sint8 stg2_pan[2][17] = {
	{ 15, 14, 13, 12, 11, 10, 9, 8, 8, 8, 7, 6, 5, 4, 3, 2, 0, },
	{ -113, -113, 15, 14, 13, 13, 12, 12, 11, 11, 10, 10, 9, 9, 8, 8, 0, },
} ;

/* kind 6's rocking as kind 4 passes, and after */
static Float stg2_rock0[3] = {
	0.5f, 0.0f, 1.0f,
} ;
static Float stg2_rock1[6] = {
	0.4f, -0.2f, 0.1f, 0.0f, -0.1f, 0.0f,
} ;

/* how long each of kind 4's puffs lasts, by its number */
static Sint16 st02_08_timer[15] = {
	6, 6, 12, 12, 12, 25, 25, 50, 52, 54, 58, 50, 50, 50, 50,
} ;

/* kind 10's swell */
static Float st02_10_scl[16] = {
	0.0f, 0.1f, 0.5f, 2.0f, 0.5f, 0.0f, -0.5f, 0.0f,
	0.1f, 0.0f, -0.2f, -1.0f, -0.5f, 0.0f, 0.1f, 0.4f,
} ;

/* kind 11's models */
static Sint16 stg2_no11[8] = {
	0, 0, 0, 11, 12, 12, 11, 0,
} ;

/* a bit for each side's kind 4, set on the frame it sets its eighth or ninth puff */
static Uint8 st02_car ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st02_00_move( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: slides slowly down and away					*/
/*==============================================================*/
static void st02_01_move( PLAYER_WORK *ew )
{
	if( ++ ew->timer0 >= 15000 ) ew->timer0 = 0 ;
	ew->pos.z = ew->spd.z - ew->timer0 * 1738.9f / 15000.0f ;
	ew->pos.y = ew->spd.y - ew->timer0 * 60.73f / 15000.0f ;
}

/*==============================================================*/
/*			Kind 2: shown once a lap, as kind 4 passes, with	*/
/*			its texture scrolled								*/
/*==============================================================*/
static void st02_02_move( PLAYER_WORK *ew )
{
	Sint32 at, end, len ;

	if( ew->dir == 0 ){
		end = 2000 ;
		at = 1132 ;
		len = 80 ;
	} else {
		end = 1800 ;
		len = 100 ;
		at = 1110 ;
	}
	ew->in_screen = 0 ;
	ew->draw_type = 0 ;
	if( ++ ew->timer0 >= end ) ew->timer0 = 0 ;
	if( ew->timer0 == at ) ew->timer1 = len ;
	if( ew->timer1 ){
		ew->in_screen = 1 ;
		ew->draw_type = OBJ_UV_SCROLL ;
		ew->scroll_u = 0.0f ;
		ew->scroll_v = -0.75f / len * ( len - ew->timer1 ) ;
		ew->timer1 -- ;
	}
}

/*==============================================================*/
/*			Kind 3: through its models six times as kind 4		*/
/*			passes												*/
/*==============================================================*/
static void st02_03_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_ROT_X | OBJ_ROT_Z ;
	case 1 :
		if( st02_car ){
			ew->routine_0 ++ ;
			ew->type0 = 0 ;
		}
		break ;
	case 2 :
		if( ++ ew->timer0 >= ew->dir * 3 ){
			ew->timer0 = 0 ;
			ew->type0 ++ ;
			if( ew->type0 >= 6 ) ew->routine_0 = 1 ;
		}
		ew->obj_no = ew->id + ew->timer0 / ew->dir ;
		ew->obj = stage_head->obj[ew->id + ew->timer0 / ew->dir] ;
		break ;
	}
}

/*==============================================================*/
/*			A part of kind 4's model, on it						*/
/*==============================================================*/
static void st02_04_pull_sub( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	nw->id = 7 ;
	nw->obj_no = nw->id ;
	nw->obj = stage_head->obj[nw->id] ;
	nw->type = 5 ;
	nw->timer0 = 0 ;
	nw->pos = nw->spd = stg2_part_pos[no] ;
	nw->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_SCALE | OBJ_BASE_MTX ;
	nw->base_mtx = &ew->obj_mtx ;
	nw->master_add = ew ;
}

/*==============================================================*/
/*			Kind 4's scrolled texture, on it					*/
/*==============================================================*/
static void st02_04_pull_sub2( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	nw->id = ew->dir + 22 ;
	nw->obj_no = nw->id ;
	nw->obj = stage_head->obj[nw->id] ;
	nw->type = 7 ;
	nw->timer0 = 0 ;
	nw->timer1 = 0 ;
	nw->scroll_u = 0.0f ;
	nw->scroll_v = 0.0f ;
	nw->pos = nw->spd = stg2_org[0] ;
	nw->scale = ew->scale ;
	nw->rot = ew->rot ;
	nw->dir = 0 ;
	nw->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE | OBJ_BASE_MTX | OBJ_UV_SCROLL ;
	nw->base_mtx = &ew->obj_mtx ;
	nw->master_add = ew ;
}

/*==============================================================*/
/*			Kind 4's puff no, where it is						*/
/*==============================================================*/
static void st02_04_pull_sub3( PLAYER_WORK *ew, Sint16 no )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == NULL ) return ;
	nw->jmp_addr = stg_ef_main ;
	nw->id = 21 ;
	nw->obj_no = nw->id ;
	nw->obj = stage_head->obj[nw->id] ;
	nw->type = 8 ;
	nw->id = no ;
	nw->timer0 = 0 ;
	nw->scroll_u = 0.0f ;
	nw->scroll_v = 0.0f ;
	nw->pos = nw->spd = ew->pos ;
	nw->scale = ew->scale ;
	nw->rot = ew->rot ;
	nw->dir = 0 ;
	nw->col.a = 1.0f ;
	nw->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE | OBJ_TRNSL | OBJ_UV_SCROLL ;
	nw->master_add = ew ;
}

/*==============================================================*/
/*			Kind 4: passes along its lines once a lap, with		*/
/*			its parts, its puffs and its sound					*/
/*==============================================================*/
static void st02_04_move( PLAYER_WORK *ew )
{
	TBL_POINT **line ;
	Sint8 *n ;
	Sint16 *p ;
	Sint32 len, end ;
	Sint8 i, hit ;
	Uint8 se ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		st02_car = 0 ;
		ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE ;
		st02_04_pull_sub2( ew ) ;
		st02_04_pull_sub( ew, 0 ) ;
		st02_04_pull_sub( ew, 1 ) ;
		ew->utimer = 0 ;
		ew->routine_3 = 0 ;
	}
	if( ew->dir == 0 ){
		line = stg2_line0 ;
		n = stg2_line0_n ;
		end = 1600 ;
		len = 2000 ;
	} else {
		line = stg2_line1 ;
		n = stg2_line1_n ;
		end = 1600 ;
		len = 1800 ;
	}
	if( ++ ew->timer0 >= len ) ew->timer0 = 0 ;
	if( ew->timer0 >= end ){
		ew->in_screen = 0 ;
		return ;
	}
	hit = 0 ;
	p = stg2_puff_tbl[ew->dir] ;
	for( i = 0 ; i < stg2_puff_n[ew->dir] ; i ++ ){
		if( ew->timer0 == *p ){
			st02_04_pull_sub3( ew, i ) ;
			if( i == 8 || i == 7 ){
				hit = 1 ;
				st02_car |= 1 << ew->dir ;
			}
		}
		p ++ ;
	}
	if( !hit ) st02_car &= ~( 1 << ew->dir ) ;

	ew->scale.x = ew->scale.y = ew->scale.z = ew->timer0 * 1.0f / len + 0.28f ;
	ew->rot.x = stg_mtnmove_calc_l( line[0], ew->timer0, n[0] ) * 1440.0f / 65536.0f ;
	ew->rot.y = stg_mtnmove_calc_l( line[1], ew->timer0, n[1] ) * 1440.0f / 65536.0f ;
	ew->rot.z = stg_mtnmove_calc_l( line[2], ew->timer0, n[2] ) * 1440.0f / 65536.0f ;
	ew->pos.y = stg_mtnmove_calc_l( line[3], ew->timer0, n[3] ) / 16.0f ;
	ew->pos.z = stg_mtnmove_calc_l( line[4], ew->timer0, n[4] ) / 16.0f ;

	se = !ew->dir ? 8 : 9 ;
	if( ew->timer0 == end / 2 ){
		CpSnd_sw_vo_Req( ew, se ) ;
		CpSnd_st_vol_Req( ew, se, 0 ) ;
		ew->utimer = 0 ;
		ew->routine_3 = ( cam_w[0].pos.x + 320.0f ) / 40.0f ;
		if( ew->routine_3 > 15 ) ew->routine_3 = 15 ;
		CpSnd_st_pan_Req( ew, se, stg2_pan[ew->dir][ew->routine_3] & 15 ) ;
	}
	if( ew->timer0 == 1100 ){
		CpSnd_sw_vo_Req( ew, se + 2 ) ;
		ew->routine_3 = ( cam_w[0].pos.x + 320.0f ) / 40.0f ;
		if( ew->routine_3 > 15 ) ew->routine_3 = 15 ;
		CpSnd_st_pan_Req( ew, se + 2, stg2_pan[ew->dir][ew->routine_3] & 15 ) ;
	}
	if( ew->timer0 > end / 2 ){
		if( ( ew->timer0 & 15 ) == 0 ){
			ew->routine_3 = ( cam_w[0].pos.x + 320.0f ) / 40.0f ;
			if( ew->routine_3 > 15 ) ew->routine_3 = 15 ;
			CpSnd_st_pan_Req( ew, se, stg2_pan[ew->dir][ew->routine_3] & 15 ) ;
		}
		if( ( ew->timer0 & 7 ) == 0 ){
			ew->utimer += 4 ;
			if( ew->utimer >= 127 ) ew->utimer = 127 ;
			if( stg2_pan[ew->dir][ew->routine_3] < 0 ) CpSnd_st_vol_Req( ew, se, ew->utimer / 4 * 3 ) ;
			else CpSnd_st_vol_Req( ew, se, ew->utimer ) ;
		}
	}
}

/*==============================================================*/
/*			Kind 5: a part of kind 4, scaled with it, its		*/
/*			wheel turning										*/
/*==============================================================*/
static void st02_05_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->scale = w->scale ;
	ew->pos.x = ew->spd.x * w->scale.x ;
	ew->pos.y = ew->spd.y * w->scale.y ;
	ew->pos.z = ew->spd.z * w->scale.z ;
	if( ++ ew->timer0 >= 360 ) ew->timer0 = 0 ;
	ew->rot.x = ew->timer0 * 20.0f ;
}

/*==============================================================*/
/*			Kind 6: rocks six times as kind 4 passes, then		*/
/*			four times less										*/
/*==============================================================*/
static void st02_06_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_ROT_X | OBJ_ROT_Z ;
	case 1 :
		if( st02_car ){
			ew->routine_0 ++ ;
			ew->type0 = 0 ;
		}
		break ;
	case 2 :
		if( ++ ew->timer0 >= ew->dir * 3 ){
			ew->timer0 = 0 ;
			ew->type0 ++ ;
			if( ew->type0 >= 6 ) ew->routine_0 ++ ;
		} else {

			ew->rot.x = stg_tblmove_calc( &stg2_rock0[0], ew->dir * 3, ew->timer0, 3 ) ;
			ew->rot.z = stg_tblrevs_calc( &stg2_rock0[0], ew->dir * 3, ew->timer0, 3 ) ;
		}
		break ;
	case 3 :
		if( st02_car == 0 ){
			if( ++ ew->timer0 >= 48 ){
				ew->timer0 = 0 ;
				ew->type0 ++ ;
				if( ew->type0 >= 4 ) ew->routine_0 = 1 ;
			} else {

				ew->rot.x = stg_tblmove_calc( &stg2_rock1[0], 48, ew->timer0, 5 ) ;
				ew->rot.z = stg_tblrevs_calc( &stg2_rock1[0], 48, ew->timer0, 5 ) ;
			}
		} else {
			ew->routine_0 = 2 ;
			ew->type0 = 0 ;
			ew->timer0 = 0 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: kind 4's texture, scaled with it and		*/
/*			scrolled											*/
/*==============================================================*/
static void st02_07_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->scale = w->scale ;
	ew->scroll_v = ew->timer1 * 0.02f ;
	if( ++ ew->timer1 >= 50 ) ew->timer1 = 0 ;
}

/*==============================================================*/
/*			Kind 8: a puff that swells and fades				*/
/*==============================================================*/
static void st02_08_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->scroll_v = ew->timer0 * 0.01f ;
	if( ++ ew->timer0 >= 100 ) ew->timer0 = 0 ;
	ew->scale = w->scale ;
	ew->rot = w->rot ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->timer1 = st02_08_timer[ew->id] ;
		ew->acc.x = 0.024f ;
		ew->acc.y = 1.0f / ew->timer1 ;
		ew->col.a = 1.0f ;
		ew->acc.z = 0.0f ;
	case 1 :
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
			break ;
		}
		ew->acc.z = ew->acc.z + ew->acc.x ;
		ew->scale.x = ew->scale.x + ew->acc.z ;
		ew->scale.y = ew->scale.y + ew->acc.z ;
		ew->col.a = ew->col.a - ew->acc.y ;
		break ;
	case 2 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 9: through its models, and through six others	*/
/*			as kind 4 passes									*/
/*==============================================================*/
static void st02_09_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_ROT_X | OBJ_ROT_Z ;
		ew->timer0 = 0 ;
	case 1 :
		if( st02_car ){
			ew->routine_0 ++ ;
			ew->type0 = 0 ;
		} else {
			if( ++ ew->timer0 >= ew->dir * 3 ) ew->timer0 = 0 ;
			ew->obj_no = ew->timer0 / ew->dir + 24 ;
			ew->obj = stage_head->obj[ew->timer0 / ew->dir + 24] ;
		}
		break ;
	case 2 :
		if( ++ ew->timer0 >= ew->dir * 3 ){
			ew->timer0 = 0 ;
			ew->type0 ++ ;
			if( ew->type0 >= 6 ) ew->routine_0 = 1 ;
		} else {
			ew->obj_no = ew->timer0 / ew->dir + 10 ;
			ew->obj = stage_head->obj[ew->timer0 / ew->dir + 10] ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 10: swells and shrinks on z, its way by dir	*/
/*==============================================================*/
static void st02_10_move( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_SCALE ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
	case 1 :
		if( ++ ew->timer0 >= 256 ) ew->timer0 = 0 ;
		if( ew->dir ) ew->scale.z = stg_tblmove_calc( &st02_10_scl[0], 256, ew->timer0, 16 ) ;
		else ew->scale.z = stg_tblrevs_calc( &st02_10_scl[0], 256, ew->timer0, 16 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: through its models once as kind 4 passes	*/
/*==============================================================*/
static void st02_11_move( PLAYER_WORK *ew )
{
	Sint16 no ;

	switch( ew->routine_0 ){
	case 0 :
		if( st02_car ) ew->routine_0 ++ ;
		break ;
	case 1 :
		if( ++ ew->timer0 >= 80 ){
			ew->timer0 = 0 ;
			ew->routine_0 = 0 ;
		} else {
			no = stg_mdlmove_calc( &stg2_no11[0], 80, ew->timer0, 8 ) ;
			no += ew->id ;
			ew->obj_no = no ;
			ew->obj = stage_head->obj[no] ;
		}
		break ;
	}
}

/* The characters' tables the player routines share: vitality, stun, throws, the guard gauge's
   recovery, the gauge's charge, and where each one's speeds are. A file of data alone, linked after
   pl_com. */
#include "chrmove.h"

/* by character; nothing reads it */
const Uint8 pl_unused_tbl0[PL_MAX] = {
	1, 1, 0, 1, 2, 0, 2, 2, 1, 2, 1, 0, 0, 1, 0, 1,
	1, 1, 1, 1, 0, 1, 1, 2, 2, 2, 0, 1, 0, 0, 0, 1,
	1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 1,
} ;

/* by character, 1 for one drawn at its own width (square_flag) */
const Uint8 pl_spr_x1_tbl[PL_MAX] = {
	0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
} ;

/* by character, 1 for one that jumps off the walls */
const Uint8 pl_delta_tbl[PL_MAX] = {
	0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
} ;

/* by character, 1 for a woman */
const Uint8 pl_sex_tbl[PL_MAX] = {
	0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0,
	0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 0,
	0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0,
} ;

/* by character, its vitality before the handicaps */
const Sint16 pl_vital_tbl[PL_MAX] = {
	14400, 14400, 14000, 14400, 15600, 14000, 14800, 14800, 13600, 14800, 14400, 13600, 13600, 12800, 13200, 13200,
	14400, 14000, 14400, 14400, 13600, 14400, 15200, 14800, 15600, 15200, 13600, 13600, 13600, 13600, 13600, 13200,
	14800, 14800, 14400, 14400, 14000, 13600, 13600, 15600, 14800, 14400, 14000, 14000, 13200, 12800, 15200, 14000,
} ;

/* by character, its stun_max */
const Uint8 pl_stun_tbl[PL_MAX] = {
	70, 70, 70, 70, 80, 60, 80, 70, 60, 70, 70, 60, 60, 60, 60, 60,
	70, 70, 70, 70, 60, 70, 70, 70, 80, 70, 70, 60, 60, 70, 60, 60,
	70, 70, 70, 70, 70, 60, 60, 80, 70, 70, 60, 70, 60, 60, 60, 60,
} ;

/* by character, its frames down more than down_timer_tbl's (pl_nml.c) */
const Sint16 down_timer_add[PL_MAX] = {
	0, 0, 0, 0, -30, -60, 0, 0, 60, 0, 60, 0, 0, 0, 60, 60,
	0, 60, 0, 60, 30, 60, -60, 0, 0, 0, 0, 60, 0, 30, 60, 60,
	30, -60, -30, 0, 0, 30, 0, -30, 0, 0, 0, 0, 30, 60, 60, 0,
} ;

/* by character, the frames to its stun_point's clearing (hit.c) */
const Sint16 pl_stun_reset_tbl[PL_MAX] = {
	180, 180, 180, 180, 150, 180, 180, 180, 180, 180, 180, 240, 240, 240, 180, 240,
	180, 180, 180, 180, 180, 180, 180, 180, 150, 180, 180, 240, 240, 180, 180, 240,
	180, 180, 180, 180, 180, 240, 240, 150, 180, 180, 240, 180, 180, 240, 180, 180,
} ;

/* by character; nothing reads it */
const Uint8 pl_unused_tbl1[PL_MAX] = {
	60, 60, 56, 56, 68, 60, 64, 64, 56, 64, 64, 60, 56, 60, 56, 48,
	60, 60, 64, 60, 56, 60, 64, 64, 68, 64, 56, 56, 56, 60, 56, 48,
	64, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 64, 60,
} ;

/* the frames to the guard gauge's next point at each point, three ways (pl_main.c's pl_guard_rec_tbl) */
const Sint8 pl_guard_rec0[32] = {
	7, 7, 7, 8, 9, 9, 11, 13, 15, 17, 18, 19, 20, 21, 22, 22,
	23, 23, 24, 24, 25, 26, 26, 27, 27, 28, 28, 29, 29, 30, 30, 31,
} ;

const Sint8 pl_guard_rec1[32] = {
	7, 8, 9, 11, 13, 15, 17, 19, 20, 21, 22, 22, 23, 23, 24, 24,
	25, 26, 27, 28, 29, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 31,
} ;

const Sint8 pl_guard_rec2[32] = {
	7, 12, 15, 17, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
	31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31,
} ;

/* the charge's frames for each level, and the same once weak */
const Sint8 sp_gauge_tbl[16] = {
	4, 4, 4, 3, 3, 3, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1,
} ;

const Sint8 sp_gauge_tbl2[16] = {
	6, 6, 6, 5, 5, 5, 4, 4, 4, 3, 3, 3, 2, 2, 2, 1,
} ;

/* by character, its throws: forward, back, and the same in the air */
const Uint8 catch_no_tbl[192] = {
	62, 63, 0, 0, 48, 49, 0, 33,
	81, 82, 83, 0, 80, 81, 83, 84,
	70, 71, 0, 0, 1, 4, 0, 0,
	76, 77, 0, 0, 39, 93, 0, 0,
	45, 139, 47, 64, 135, 131, 0, 0,
	22, 23, 0, 0, 1, 5, 0, 0,
	85, 86, 113, 114, 62, 63, 0, 0,
	21, 22, 74, 0, 62, 63, 0, 0,
	44, 45, 0, 0, 43, 44, 0, 0,
	35, 36, 0, 0, 39, 40, 0, 0,
	21, 22, 47, 0, 44, 45, 0, 0,
	21, 22, 0, 0, 24, 25, 0, 0,
	43, 33, 0, 0, 28, 29, 0, 0,
	22, 23, 0, 0, 27, 28, 29, 0,
	25, 26, 68, 0, 27, 73, 0, 0,
	41, 45, 0, 0, 43, 44, 0, 0,
	92, 98, 0, 0, 87, 88, 0, 0,
	21, 22, 0, 0, 52, 53, 0, 0,
	40, 68, 0, 0, 34, 35, 0, 0,
	32, 33, 31, 0, 32, 33, 0, 0,
	32, 33, 0, 0, 73, 74, 0, 0,
	44, 45, 0, 0, 31, 32, 0, 0,
	48, 49, 0, 0, 62, 63, 0, 0,
	28, 29, 0, 0, 38, 39, 0, 0,
} ;

/* by character, its jumps', walk's, step dashes', roll's and run's speeds */
const JUMP_SPD_TBL *const pl_jump_spd_tbl[PL_MAX] = {
	&pl00_jump_spd, &pl01_jump_spd, &pl02_jump_spd, &pl03_jump_spd, &pl04_jump_spd, &pl05_jump_spd, &pl06_jump_spd, &pl07_jump_spd,
	&pl08_jump_spd, &pl09_jump_spd, &pl10_jump_spd, &pl11_jump_spd, &pl12_jump_spd, &pl13_jump_spd, &pl14_jump_spd, &pl15_jump_spd,
	&pl16_jump_spd, &pl17_jump_spd, &pl18_jump_spd, &pl19_jump_spd, &pl20_jump_spd, &pl21_jump_spd, &pl22_jump_spd, &pl23_jump_spd,
	&pl24_jump_spd, &pl25_jump_spd, &pl26_jump_spd, &pl27_jump_spd, &pl28_jump_spd, &pl29_jump_spd, &pl30_jump_spd, &pl31_jump_spd,
	&pl32_jump_spd, &pl33_jump_spd, &pl34_jump_spd, &pl35_jump_spd, &pl36_jump_spd, &pl37_jump_spd, &pl38_jump_spd, &pl39_jump_spd,
	&pl40_jump_spd, &pl41_jump_spd, &pl42_jump_spd, &pl43_jump_spd, &pl44_jump_spd, &pl45_jump_spd, &pl46_jump_spd, &pl47_jump_spd,
} ;

const Sint32 *const pl_walk_spd_tbl[PL_MAX] = {
	pl00_walk_spd, pl01_walk_spd, pl02_walk_spd, pl03_walk_spd, pl04_walk_spd, pl05_walk_spd, pl06_walk_spd, pl07_walk_spd,
	pl08_walk_spd, pl09_walk_spd, pl10_walk_spd, pl11_walk_spd, pl12_walk_spd, pl13_walk_spd, pl14_walk_spd, pl15_walk_spd,
	pl16_walk_spd, pl17_walk_spd, pl18_walk_spd, pl19_walk_spd, pl20_walk_spd, pl21_walk_spd, pl22_walk_spd, pl23_walk_spd,
	pl24_walk_spd, pl25_walk_spd, pl26_walk_spd, pl27_walk_spd, pl28_walk_spd, pl29_walk_spd, pl30_walk_spd, pl31_walk_spd,
	pl32_walk_spd, pl33_walk_spd, pl34_walk_spd, pl35_walk_spd, pl36_walk_spd, pl37_walk_spd, pl38_walk_spd, pl39_walk_spd,
	pl40_walk_spd, pl41_walk_spd, pl42_walk_spd, pl43_walk_spd, pl44_walk_spd, pl45_walk_spd, pl46_walk_spd, pl47_walk_spd,
} ;

const Sint32 *const pl_dash_spd_tbl[PL_MAX] = {
	pl00_dash_spd, pl01_dash_spd, pl02_dash_spd, pl03_dash_spd, pl04_dash_spd, pl05_dash_spd, pl06_dash_spd, pl07_dash_spd,
	pl08_dash_spd, pl09_dash_spd, pl10_dash_spd, pl11_dash_spd, pl12_dash_spd, pl13_dash_spd, pl14_dash_spd, pl15_dash_spd,
	pl16_dash_spd, pl17_dash_spd, pl18_dash_spd, pl19_dash_spd, pl20_dash_spd, pl21_dash_spd, pl22_dash_spd, pl23_dash_spd,
	pl24_dash_spd, pl25_dash_spd, pl26_dash_spd, pl27_dash_spd, pl28_dash_spd, pl29_dash_spd, pl30_dash_spd, pl31_dash_spd,
	pl32_dash_spd, pl33_dash_spd, pl34_dash_spd, pl35_dash_spd, pl36_dash_spd, pl37_dash_spd, pl38_dash_spd, pl39_dash_spd,
	pl40_dash_spd, pl41_dash_spd, pl42_dash_spd, pl43_dash_spd, pl44_dash_spd, pl45_dash_spd, pl46_dash_spd, pl47_dash_spd,
} ;

const Sint32 *const pl_roll_spd_tbl[PL_MAX] = {
	pl00_roll_spd, pl01_roll_spd, pl02_roll_spd, pl03_roll_spd, pl04_roll_spd, pl05_roll_spd, pl06_roll_spd, pl07_roll_spd,
	pl08_roll_spd, pl09_roll_spd, pl10_roll_spd, pl11_roll_spd, pl12_roll_spd, pl13_roll_spd, pl14_roll_spd, pl15_roll_spd,
	pl16_roll_spd, pl17_roll_spd, pl18_roll_spd, pl19_roll_spd, pl20_roll_spd, pl21_roll_spd, pl22_roll_spd, pl23_roll_spd,
	pl24_roll_spd, pl25_roll_spd, pl26_roll_spd, pl27_roll_spd, pl28_roll_spd, pl29_roll_spd, pl30_roll_spd, pl31_roll_spd,
	pl32_roll_spd, pl33_roll_spd, pl34_roll_spd, pl35_roll_spd, pl36_roll_spd, pl37_roll_spd, pl38_roll_spd, pl39_roll_spd,
	pl40_roll_spd, pl41_roll_spd, pl42_roll_spd, pl43_roll_spd, pl44_roll_spd, pl45_roll_spd, pl46_roll_spd, pl47_roll_spd,
} ;

const Sint32 *const pl_run_spd_tbl[PL_MAX] = {
	&pl00_run_spd, &pl01_run_spd, &pl02_run_spd, &pl03_run_spd, &pl04_run_spd, &pl05_run_spd, &pl06_run_spd, &pl07_run_spd,
	&pl08_run_spd, &pl09_run_spd, &pl10_run_spd, &pl11_run_spd, &pl12_run_spd, &pl13_run_spd, &pl14_run_spd, &pl15_run_spd,
	&pl16_run_spd, &pl17_run_spd, &pl18_run_spd, &pl19_run_spd, &pl20_run_spd, &pl21_run_spd, &pl22_run_spd, &pl23_run_spd,
	&pl24_run_spd, &pl25_run_spd, &pl26_run_spd, &pl27_run_spd, &pl28_run_spd, &pl29_run_spd, &pl30_run_spd, &pl31_run_spd,
	&pl32_run_spd, &pl33_run_spd, &pl34_run_spd, &pl35_run_spd, &pl36_run_spd, &pl37_run_spd, &pl38_run_spd, &pl39_run_spd,
	&pl40_run_spd, &pl41_run_spd, &pl42_run_spd, &pl43_run_spd, &pl44_run_spd, &pl45_run_spd, &pl46_run_spd, &pl47_run_spd,
} ;

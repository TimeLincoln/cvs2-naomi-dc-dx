/* The characters' moves' speeds, each its own block: the jumps' (straight up, forward
   and back), the walk's and the roll's (forward and back), the step dashes' (x, y, gx and gy, forward then
   back) and the run's. pl_sub.c's tables point to them by character.
   Also each side's place at the start of a round. */
#ifndef CHRMOVE_H
#define CHRMOVE_H

#include "pl_work.h"

/* each side's place at the start of a round */
extern const XYZ pl_init_pos_tbl[2] ;

extern const JUMP_SPD_TBL pl00_jump_spd ;
extern const Sint32 pl00_walk_spd[2], pl00_dash_spd[8], pl00_roll_spd[2], pl00_run_spd ;
extern const JUMP_SPD_TBL pl01_jump_spd ;
extern const Sint32 pl01_walk_spd[2], pl01_dash_spd[8], pl01_roll_spd[2], pl01_run_spd ;
extern const JUMP_SPD_TBL pl02_jump_spd ;
extern const Sint32 pl02_walk_spd[2], pl02_dash_spd[8], pl02_roll_spd[2], pl02_run_spd ;
extern const JUMP_SPD_TBL pl03_jump_spd ;
extern const Sint32 pl03_walk_spd[2], pl03_dash_spd[8], pl03_roll_spd[2], pl03_run_spd ;
extern const JUMP_SPD_TBL pl04_jump_spd ;
extern const Sint32 pl04_walk_spd[2], pl04_dash_spd[8], pl04_roll_spd[2], pl04_run_spd ;
extern const JUMP_SPD_TBL pl05_jump_spd ;
extern const Sint32 pl05_walk_spd[2], pl05_dash_spd[8], pl05_roll_spd[2], pl05_run_spd ;
extern const JUMP_SPD_TBL pl06_jump_spd ;
extern const Sint32 pl06_walk_spd[2], pl06_dash_spd[8], pl06_roll_spd[2], pl06_run_spd ;
extern const JUMP_SPD_TBL pl07_jump_spd ;
extern const Sint32 pl07_walk_spd[2], pl07_dash_spd[8], pl07_roll_spd[2], pl07_run_spd ;
extern const JUMP_SPD_TBL pl08_jump_spd ;
extern const Sint32 pl08_walk_spd[2], pl08_dash_spd[8], pl08_roll_spd[2], pl08_run_spd ;
extern const JUMP_SPD_TBL pl09_jump_spd ;
extern const Sint32 pl09_walk_spd[2], pl09_dash_spd[8], pl09_roll_spd[2], pl09_run_spd ;
extern const JUMP_SPD_TBL pl10_jump_spd ;
extern const Sint32 pl10_walk_spd[2], pl10_dash_spd[8], pl10_roll_spd[2], pl10_run_spd ;
extern const JUMP_SPD_TBL pl11_jump_spd ;
extern const Sint32 pl11_walk_spd[2], pl11_dash_spd[8], pl11_roll_spd[2], pl11_run_spd ;
extern const JUMP_SPD_TBL pl12_jump_spd ;
extern const Sint32 pl12_walk_spd[2], pl12_dash_spd[8], pl12_roll_spd[2], pl12_run_spd ;
extern const JUMP_SPD_TBL pl13_jump_spd ;
extern const Sint32 pl13_walk_spd[2], pl13_dash_spd[8], pl13_roll_spd[2], pl13_run_spd ;
extern const JUMP_SPD_TBL pl14_jump_spd ;
extern const Sint32 pl14_walk_spd[2], pl14_dash_spd[8], pl14_roll_spd[2], pl14_run_spd ;
extern const JUMP_SPD_TBL pl15_jump_spd ;
extern const Sint32 pl15_walk_spd[2], pl15_dash_spd[8], pl15_roll_spd[2], pl15_run_spd ;
extern const JUMP_SPD_TBL pl16_jump_spd ;
extern const Sint32 pl16_walk_spd[2], pl16_dash_spd[8], pl16_roll_spd[2], pl16_run_spd ;
extern const JUMP_SPD_TBL pl17_jump_spd ;
extern const Sint32 pl17_walk_spd[2], pl17_dash_spd[8], pl17_roll_spd[2], pl17_run_spd ;
extern const JUMP_SPD_TBL pl18_jump_spd ;
extern const Sint32 pl18_walk_spd[2], pl18_dash_spd[8], pl18_roll_spd[2], pl18_run_spd ;
extern const JUMP_SPD_TBL pl19_jump_spd ;
extern const Sint32 pl19_walk_spd[2], pl19_dash_spd[8], pl19_roll_spd[2], pl19_run_spd ;
extern const JUMP_SPD_TBL pl20_jump_spd ;
extern const Sint32 pl20_walk_spd[2], pl20_dash_spd[8], pl20_roll_spd[2], pl20_run_spd ;
extern const JUMP_SPD_TBL pl21_jump_spd ;
extern const Sint32 pl21_walk_spd[2], pl21_dash_spd[8], pl21_roll_spd[2], pl21_run_spd ;
extern const JUMP_SPD_TBL pl22_jump_spd ;
extern const Sint32 pl22_walk_spd[2], pl22_dash_spd[8], pl22_roll_spd[2], pl22_run_spd ;
extern const JUMP_SPD_TBL pl23_jump_spd ;
extern const Sint32 pl23_walk_spd[2], pl23_dash_spd[8], pl23_roll_spd[2], pl23_run_spd ;
extern const JUMP_SPD_TBL pl24_jump_spd ;
extern const Sint32 pl24_walk_spd[2], pl24_dash_spd[8], pl24_roll_spd[2], pl24_run_spd ;
extern const JUMP_SPD_TBL pl25_jump_spd ;
extern const Sint32 pl25_walk_spd[2], pl25_dash_spd[8], pl25_roll_spd[2], pl25_run_spd ;
extern const JUMP_SPD_TBL pl26_jump_spd ;
extern const Sint32 pl26_walk_spd[2], pl26_dash_spd[8], pl26_roll_spd[2], pl26_run_spd ;
extern const JUMP_SPD_TBL pl27_jump_spd ;
extern const Sint32 pl27_walk_spd[2], pl27_dash_spd[8], pl27_roll_spd[2], pl27_run_spd ;
extern const JUMP_SPD_TBL pl28_jump_spd ;
extern const Sint32 pl28_walk_spd[2], pl28_dash_spd[8], pl28_roll_spd[2], pl28_run_spd ;
extern const JUMP_SPD_TBL pl29_jump_spd ;
extern const Sint32 pl29_walk_spd[2], pl29_dash_spd[8], pl29_roll_spd[2], pl29_run_spd ;
extern const JUMP_SPD_TBL pl30_jump_spd ;
extern const Sint32 pl30_walk_spd[2], pl30_dash_spd[8], pl30_roll_spd[2], pl30_run_spd ;
extern const JUMP_SPD_TBL pl31_jump_spd ;
extern const Sint32 pl31_walk_spd[2], pl31_dash_spd[8], pl31_roll_spd[2], pl31_run_spd ;
extern const JUMP_SPD_TBL pl32_jump_spd ;
extern const Sint32 pl32_walk_spd[2], pl32_dash_spd[8], pl32_roll_spd[2], pl32_run_spd ;
extern const JUMP_SPD_TBL pl33_jump_spd ;
extern const Sint32 pl33_walk_spd[2], pl33_dash_spd[8], pl33_roll_spd[2], pl33_run_spd ;
extern const JUMP_SPD_TBL pl34_jump_spd ;
extern const Sint32 pl34_walk_spd[2], pl34_dash_spd[8], pl34_roll_spd[2], pl34_run_spd ;
extern const JUMP_SPD_TBL pl35_jump_spd ;
extern const Sint32 pl35_walk_spd[2], pl35_dash_spd[8], pl35_roll_spd[2], pl35_run_spd ;
extern const JUMP_SPD_TBL pl36_jump_spd ;
extern const Sint32 pl36_walk_spd[2], pl36_dash_spd[8], pl36_roll_spd[2], pl36_run_spd ;
extern const JUMP_SPD_TBL pl37_jump_spd ;
extern const Sint32 pl37_walk_spd[2], pl37_dash_spd[8], pl37_roll_spd[2], pl37_run_spd ;
extern const JUMP_SPD_TBL pl38_jump_spd ;
extern const Sint32 pl38_walk_spd[2], pl38_dash_spd[8], pl38_roll_spd[2], pl38_run_spd ;
extern const JUMP_SPD_TBL pl39_jump_spd ;
extern const Sint32 pl39_walk_spd[2], pl39_dash_spd[8], pl39_roll_spd[2], pl39_run_spd ;
extern const JUMP_SPD_TBL pl40_jump_spd ;
extern const Sint32 pl40_walk_spd[2], pl40_dash_spd[8], pl40_roll_spd[2], pl40_run_spd ;
extern const JUMP_SPD_TBL pl41_jump_spd ;
extern const Sint32 pl41_walk_spd[2], pl41_dash_spd[8], pl41_roll_spd[2], pl41_run_spd ;
extern const JUMP_SPD_TBL pl42_jump_spd ;
extern const Sint32 pl42_walk_spd[2], pl42_dash_spd[8], pl42_roll_spd[2], pl42_run_spd ;
extern const JUMP_SPD_TBL pl43_jump_spd ;
extern const Sint32 pl43_walk_spd[2], pl43_dash_spd[8], pl43_roll_spd[2], pl43_run_spd ;
extern const JUMP_SPD_TBL pl44_jump_spd ;
extern const Sint32 pl44_walk_spd[2], pl44_dash_spd[8], pl44_roll_spd[2], pl44_run_spd ;
extern const JUMP_SPD_TBL pl45_jump_spd ;
extern const Sint32 pl45_walk_spd[2], pl45_dash_spd[8], pl45_roll_spd[2], pl45_run_spd ;
extern const JUMP_SPD_TBL pl46_jump_spd ;
extern const Sint32 pl46_walk_spd[2], pl46_dash_spd[8], pl46_roll_spd[2], pl46_run_spd ;
extern const JUMP_SPD_TBL pl47_jump_spd ;
extern const Sint32 pl47_walk_spd[2], pl47_dash_spd[8], pl47_roll_spd[2], pl47_run_spd ;

#endif

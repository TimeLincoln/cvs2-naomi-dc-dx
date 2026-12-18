/* Cammy (fighter 12): the animations, PL0C_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl0c_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl0c_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl0c.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl0c_GROUP_tbl     a group's animations
   pl0c_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl0c_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl0c_shot_NN, pl0c_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl0c_unused_NN     frames that nothing reaches

   A frame (FRAME_DATA, 0x14 bytes), as its fields are named in pl_work.h:
     timer     the game frames it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none
     hit       its body boxes, the row of frame_box_tbl (plNN_hit.c)
     atck      its attack, the row of hit_data_tbl, 0 for none
     act       its row of frame_act_tbl
     jphos     the height of its feet over its place
     own       a number for the fighter's own code
     guard     how it guards, -1 for no body
     fm        its fm_no, copied to the work's
     catch_se  the sound of the one it holds
     catch     where a throw holds the one it throws (CATCH_POS)
     ef_pos    its places for the effects round it (ef_pos_tbl)
     back, front  the fighter's parts drawn behind and in front of it */
#include "work.h"
#include "char_tbl.h"

extern const Sint32 pl0c_nml_00[], pl0c_nml_01[], pl0c_nml_02[], pl0c_nml_03[], pl0c_nml_04[], pl0c_nml_05[],
	pl0c_nml_06[], pl0c_nml_06_loop[], pl0c_nml_07[], pl0c_nml_08[], pl0c_nml_09[], pl0c_nml_09_loop[],
	pl0c_nml_10[], pl0c_nml_11[], pl0c_nml_12[], pl0c_nml_12_loop[], pl0c_nml_13[], pl0c_nml_14[],
	pl0c_nml_15[], pl0c_nml_15_loop[], pl0c_nml_16[], pl0c_nml_16_loop[], pl0c_nml_17[], pl0c_nml_17_loop[],
	pl0c_nml_18[], pl0c_nml_51[], pl0c_nml_51_loop[], pl0c_nml_19[], pl0c_nml_19_loop[], pl0c_nml_20[],
	pl0c_nml_20_loop[], pl0c_nml_21[], pl0c_nml_22[], pl0c_nml_23[], pl0c_nml_23_loop[], pl0c_nml_24[],
	pl0c_nml_25[], pl0c_nml_26[], pl0c_nml_26_loop[], pl0c_nml_27[], pl0c_nml_28[], pl0c_nml_29[],
	pl0c_nml_29_loop[], pl0c_nml_64[], pl0c_nml_65[], pl0c_nml_66[], pl0c_nml_69[], pl0c_nml_70[],
	pl0c_nml_67[], pl0c_nml_68[], pl0c_nml_61[], pl0c_nml_62[], pl0c_nml_62_loop[], pl0c_nml_52[],
	pl0c_dm_44[], pl0c_dm_35[], pl0c_dm_45[], pl0c_nml_37[], pl0c_nml_38[], pl0c_nml_32[], pl0c_nml_34[],
	pl0c_nml_33[], pl0c_nml_35[], pl0c_nml_30[], pl0c_nml_30_loop[], pl0c_nml_36[], pl0c_nml_36_loop[],
	pl0c_nml_80[], pl0c_nml_80_loop[], pl0c_nml_83[], pl0c_nml_44[], pl0c_nml_45[], pl0c_nml_46[],
	pl0c_nml_47[], pl0c_nml_48[], pl0c_nml_42[], pl0c_nml_42_loop[], pl0c_nml_39[], pl0c_nml_39_loop[],
	pl0c_nml_82[], pl0c_nml_40[], pl0c_nml_81[], pl0c_unused_00[], pl0c_dm_00[], pl0c_dm_01[],
	pl0c_dm_01_loop[], pl0c_dm_02[], pl0c_dm_02_loop[], pl0c_dm_03[], pl0c_dm_03_loop[], pl0c_dm_04[],
	pl0c_dm_04_loop[], pl0c_dm_05[], pl0c_dm_05_loop[], pl0c_dm_06[], pl0c_dm_06_loop[], pl0c_dm_07[],
	pl0c_dm_07_loop[], pl0c_dm_08[], pl0c_dm_08_loop[], pl0c_dm_09[], pl0c_dm_09_loop[], pl0c_dm_34[],
	pl0c_dm_19[], pl0c_dm_20[], pl0c_dm_21[], pl0c_dm_22[], pl0c_dm_27[], pl0c_dm_46[], pl0c_dm_32[],
	pl0c_dm_33[], pl0c_dm_33_loop[], pl0c_dm_23[], pl0c_dm_23_loop[], pl0c_dm_36[], pl0c_dm_37[], pl0c_dm_39[],
	pl0c_dm_41[], pl0c_dm_42[], pl0c_dm_24[], pl0c_dm_26[], pl0c_dm_25[], pl0c_dm_47[], pl0c_dm_47_loop[],
	pl0c_dm_48[], pl0c_dm_48_loop[], pl0c_atck_00[], pl0c_atck_00_loop[], pl0c_atck_02[], pl0c_atck_02_loop[],
	pl0c_atck_04[], pl0c_atck_04_loop[], pl0c_atck_06[], pl0c_atck_06_loop[], pl0c_atck_08[],
	pl0c_atck_08_loop[], pl0c_atck_10[], pl0c_atck_10_loop[], pl0c_atck_01[], pl0c_atck_01_loop[],
	pl0c_atck_03[], pl0c_atck_03_loop[], pl0c_atck_05[], pl0c_atck_05_loop[], pl0c_atck_07[],
	pl0c_atck_07_loop[], pl0c_atck_09[], pl0c_atck_09_loop[], pl0c_atck_11[], pl0c_atck_11_loop[],
	pl0c_atck_12[], pl0c_atck_12_loop[], pl0c_atck_13[], pl0c_atck_13_loop[], pl0c_atck_14[],
	pl0c_atck_14_loop[], pl0c_atck_15[], pl0c_atck_15_loop[], pl0c_atck_16[], pl0c_atck_16_loop[],
	pl0c_atck_17[], pl0c_atck_17_loop[], pl0c_atck_18[], pl0c_atck_18_loop[], pl0c_atck_18_loop_loop[],
	pl0c_atck_19[], pl0c_atck_20[], pl0c_atck_26[], pl0c_atck_21[], pl0c_atck_27[], pl0c_atck_22[],
	pl0c_atck_28[], pl0c_atck_23[], pl0c_atck_29[], pl0c_atck_24[], pl0c_atck_25[], pl0c_nml_71[],
	pl0c_nml_72[], pl0c_own_00[], pl0c_own_40[], pl0c_own_40_loop[], pl0c_own_102[], pl0c_own_102_loop[],
	pl0c_own_103[], pl0c_own_104[], pl0c_own_03[], pl0c_own_03_loop[], pl0c_own_04[], pl0c_own_04_loop[],
	pl0c_own_05[], pl0c_own_05_loop[], pl0c_own_06[], pl0c_own_07[], pl0c_own_08[], pl0c_own_09[],
	pl0c_own_10[], pl0c_own_11[], pl0c_own_12[], pl0c_own_13[], pl0c_own_13_loop[], pl0c_own_14[],
	pl0c_own_14_loop[], pl0c_own_15[], pl0c_own_15_loop[], pl0c_own_16[], pl0c_own_53[], pl0c_own_52[],
	pl0c_own_17[], pl0c_own_17_loop[], pl0c_own_18[], pl0c_own_18_loop[], pl0c_own_19[], pl0c_own_19_loop[],
	pl0c_own_49[], pl0c_own_49_loop[], pl0c_own_20[], pl0c_own_20_loop[], pl0c_own_21[], pl0c_own_21_loop[],
	pl0c_own_22[], pl0c_own_22_loop[], pl0c_own_23[], pl0c_own_23_loop[], pl0c_own_24[], pl0c_own_24_loop[],
	pl0c_own_25[], pl0c_own_25_loop[], pl0c_own_109[], pl0c_own_110[], pl0c_own_111[], pl0c_own_27[],
	pl0c_own_27_loop[], pl0c_own_28[], pl0c_own_28_loop[], pl0c_own_41[], pl0c_own_41_loop[], pl0c_own_42[],
	pl0c_own_42_loop[], pl0c_own_43[], pl0c_own_43_loop[], pl0c_own_106[], pl0c_own_106_loop[], pl0c_own_107[],
	pl0c_own_107_loop[], pl0c_own_108[], pl0c_own_108_loop[], pl0c_own_44[], pl0c_own_45[], pl0c_nml_54[],
	pl0c_nml_55[], pl0c_nml_56[], pl0c_own_46[], pl0c_unused_01[], pl0c_own_29[], pl0c_own_29_loop[],
	pl0c_own_30[], pl0c_own_30_loop[], pl0c_nml_58[], pl0c_nml_58_loop[], pl0c_own_32[], pl0c_own_47[],
	pl0c_own_02[], pl0c_own_02_loop[], pl0c_own_01[], pl0c_own_01_loop[], pl0c_own_33[], pl0c_own_33_loop[],
	pl0c_own_34[], pl0c_own_34_loop[], pl0c_own_35[], pl0c_own_35_loop[], pl0c_own_36[], pl0c_own_36_loop[],
	pl0c_own_37[], pl0c_own_37_loop[], pl0c_own_38[], pl0c_own_38_loop[], pl0c_own_39[], pl0c_own_39_loop[],
	pl0c_own_74[], pl0c_own_74_loop[], pl0c_own_75[], pl0c_own_75_loop[], pl0c_own_76[], pl0c_own_76_loop[],
	pl0c_own_54[], pl0c_own_54_loop[], pl0c_own_56[], pl0c_own_56_loop[], pl0c_own_58[], pl0c_own_58_loop[],
	pl0c_own_55[], pl0c_own_99[], pl0c_own_100[], pl0c_own_101[], pl0c_own_60[], pl0c_own_60_loop[],
	pl0c_own_61[], pl0c_own_61_loop[], pl0c_own_65[], pl0c_own_65_loop[], pl0c_own_69[], pl0c_own_69_loop[],
	pl0c_own_62[], pl0c_own_62_loop[], pl0c_own_66[], pl0c_own_66_loop[], pl0c_own_70[], pl0c_own_70_loop[],
	pl0c_own_63[], pl0c_own_72[], pl0c_own_72_loop[], pl0c_own_73[], pl0c_own_77[], pl0c_own_77_loop[],
	pl0c_own_78[], pl0c_own_91[], pl0c_own_81[], pl0c_own_79[], pl0c_own_80[], pl0c_own_82[], pl0c_own_83[],
	pl0c_own_84[], pl0c_own_85[], pl0c_own_86[], pl0c_own_87[], pl0c_own_88[], pl0c_own_89[], pl0c_own_90[],
	pl0c_own_48[], pl0c_own_48_loop[], pl0c_own_92[], pl0c_own_94[], pl0c_own_96[], pl0c_own_98[],
	pl0c_own_93[], pl0c_own_93_loop[], pl0c_own_95[], pl0c_own_97[], pl0c_shot_00[], pl0c_ef_00[],
	pl0c_ef_01[];
extern const Sint32 *const pl0c_unk_04[], *const pl0c_nml_tbl[], *const pl0c_atck_tbl[], *const pl0c_own_tbl[],
	*const pl0c_dm_tbl[], *const pl0c_shot_tbl[], *const pl0c_ef_tbl[];
extern const Sint32 *const *const pl0c_grp_tbl[];
extern const void *const pl0c_char_head[];

const void *const pl0c_char_head[] = {
	pl0c_grp_tbl, pl0c_unk_04, pl0c_shot_tbl, pl0c_ef_tbl,
};

const Sint32 *const pl0c_unk_04[] = {
	pl0c_own_24, pl0c_own_25, pl0c_own_29, pl0c_own_30, pl0c_nml_58, pl0c_own_32,
	pl0c_own_45, pl0c_own_46, pl0c_own_77, pl0c_own_78, pl0c_own_79, pl0c_own_80,
	pl0c_own_81, pl0c_own_82, pl0c_own_83, pl0c_own_84, pl0c_own_85, pl0c_own_86,
	pl0c_own_87, pl0c_own_88, pl0c_own_89, pl0c_own_90, 0,
};

const Sint32 *const *const pl0c_grp_tbl[] = {
	pl0c_nml_tbl, pl0c_dm_tbl, pl0c_own_tbl, pl0c_atck_tbl, pl0c_nml_tbl, pl0c_dm_tbl,
	pl0c_own_tbl, pl0c_atck_tbl, pl0c_nml_tbl, pl0c_dm_tbl, pl0c_own_tbl, pl0c_atck_tbl,
};

const Sint32 *const pl0c_nml_tbl[] = {
	pl0c_nml_00, pl0c_nml_01, pl0c_nml_02, pl0c_nml_03, pl0c_nml_04, pl0c_nml_05,
	pl0c_nml_06, pl0c_nml_07, pl0c_nml_08, pl0c_nml_09, pl0c_nml_10, pl0c_nml_11,
	pl0c_nml_12, pl0c_nml_13, pl0c_nml_14, pl0c_nml_15, pl0c_nml_16, pl0c_nml_17,
	pl0c_nml_18, pl0c_nml_19, pl0c_nml_20, pl0c_nml_21, pl0c_nml_22, pl0c_nml_23,
	pl0c_nml_24, pl0c_nml_25, pl0c_nml_26, pl0c_nml_27, pl0c_nml_28, pl0c_nml_29,
	pl0c_nml_30, pl0c_nml_30, pl0c_nml_32, pl0c_nml_33, pl0c_nml_34, pl0c_nml_35,
	pl0c_nml_36, pl0c_nml_37, pl0c_nml_38, pl0c_nml_39, pl0c_nml_40, pl0c_nml_02,
	pl0c_nml_42, pl0c_nml_42, pl0c_nml_44, pl0c_nml_45, pl0c_nml_46, pl0c_nml_47,
	pl0c_nml_48, pl0c_nml_44, pl0c_nml_00, pl0c_nml_51, pl0c_nml_52, pl0c_nml_52,
	pl0c_nml_54, pl0c_nml_55, pl0c_nml_56, pl0c_nml_56, pl0c_nml_58, pl0c_nml_58,
	pl0c_nml_00, pl0c_nml_61, pl0c_nml_62, pl0c_nml_00, pl0c_nml_64, pl0c_nml_65,
	pl0c_nml_66, pl0c_nml_67, pl0c_nml_68, pl0c_nml_69, pl0c_nml_70, pl0c_nml_71,
	pl0c_nml_72, pl0c_nml_00, pl0c_nml_00, pl0c_nml_00, pl0c_nml_00, pl0c_nml_00,
	pl0c_nml_00, pl0c_nml_00, pl0c_nml_80, pl0c_nml_81, pl0c_nml_82, pl0c_nml_83,
	0,
};

const Sint32 *const pl0c_atck_tbl[] = {
	pl0c_atck_00, pl0c_atck_01, pl0c_atck_02, pl0c_atck_03, pl0c_atck_04, pl0c_atck_05,
	pl0c_atck_06, pl0c_atck_07, pl0c_atck_08, pl0c_atck_09, pl0c_atck_10, pl0c_atck_11,
	pl0c_atck_12, pl0c_atck_13, pl0c_atck_14, pl0c_atck_15, pl0c_atck_16, pl0c_atck_17,
	pl0c_atck_18, pl0c_atck_19, pl0c_atck_20, pl0c_atck_21, pl0c_atck_22, pl0c_atck_23,
	pl0c_atck_24, pl0c_atck_25, pl0c_atck_26, pl0c_atck_27, pl0c_atck_28, pl0c_atck_29,
	0,
};

const Sint32 *const pl0c_own_tbl[] = {
	pl0c_own_00, pl0c_own_01, pl0c_own_02, pl0c_own_03, pl0c_own_04, pl0c_own_05,
	pl0c_own_06, pl0c_own_07, pl0c_own_08, pl0c_own_09, pl0c_own_10, pl0c_own_11,
	pl0c_own_12, pl0c_own_13, pl0c_own_14, pl0c_own_15, pl0c_own_16, pl0c_own_17,
	pl0c_own_18, pl0c_own_19, pl0c_own_20, pl0c_own_21, pl0c_own_22, pl0c_own_23,
	pl0c_own_24, pl0c_own_25, pl0c_nml_00, pl0c_own_27, pl0c_own_28, pl0c_own_29,
	pl0c_own_30, pl0c_nml_58, pl0c_own_32, pl0c_own_33, pl0c_own_34, pl0c_own_35,
	pl0c_own_36, pl0c_own_37, pl0c_own_38, pl0c_own_39, pl0c_own_40, pl0c_own_41,
	pl0c_own_42, pl0c_own_43, pl0c_own_44, pl0c_own_45, pl0c_own_46, pl0c_own_47,
	pl0c_own_48, pl0c_own_49, pl0c_own_49, pl0c_own_49, pl0c_own_52, pl0c_own_53,
	pl0c_own_54, pl0c_own_55, pl0c_own_56, pl0c_own_55, pl0c_own_58, pl0c_own_55,
	pl0c_own_60, pl0c_own_61, pl0c_own_62, pl0c_own_63, pl0c_own_60, pl0c_own_65,
	pl0c_own_66, pl0c_own_63, pl0c_own_60, pl0c_own_69, pl0c_own_70, pl0c_own_63,
	pl0c_own_72, pl0c_own_73, pl0c_own_74, pl0c_own_75, pl0c_own_76, pl0c_own_77,
	pl0c_own_78, pl0c_own_79, pl0c_own_80, pl0c_own_81, pl0c_own_82, pl0c_own_83,
	pl0c_own_84, pl0c_own_85, pl0c_own_86, pl0c_own_87, pl0c_own_88, pl0c_own_89,
	pl0c_own_90, pl0c_own_91, pl0c_own_92, pl0c_own_93, pl0c_own_94, pl0c_own_95,
	pl0c_own_96, pl0c_own_97, pl0c_own_98, pl0c_own_99, pl0c_own_100, pl0c_own_101,
	pl0c_own_102, pl0c_own_103, pl0c_own_104, pl0c_own_12, pl0c_own_106, pl0c_own_107,
	pl0c_own_108, pl0c_own_109, pl0c_own_110, pl0c_own_111, 0,
};

const Sint32 *const pl0c_dm_tbl[] = {
	pl0c_dm_00, pl0c_dm_01, pl0c_dm_02, pl0c_dm_03, pl0c_dm_04, pl0c_dm_05,
	pl0c_dm_06, pl0c_dm_07, pl0c_dm_08, pl0c_dm_09, pl0c_nml_21, pl0c_nml_22,
	pl0c_nml_23, pl0c_nml_24, pl0c_nml_25, pl0c_nml_26, pl0c_nml_27, pl0c_nml_28,
	pl0c_nml_29, pl0c_dm_19, pl0c_dm_20, pl0c_dm_21, pl0c_dm_22, pl0c_dm_23,
	pl0c_dm_24, pl0c_dm_25, pl0c_dm_26, pl0c_dm_27, pl0c_dm_19, pl0c_dm_21,
	pl0c_nml_30, pl0c_nml_30, pl0c_dm_32, pl0c_dm_33, pl0c_dm_34, pl0c_dm_35,
	pl0c_dm_36, pl0c_dm_37, pl0c_dm_37, pl0c_dm_39, pl0c_dm_39, pl0c_dm_41,
	pl0c_dm_42, pl0c_nml_52, pl0c_dm_44, pl0c_dm_45, pl0c_dm_46, pl0c_dm_47,
	pl0c_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl0c_win0, pl0c_appear1, pl0c_appear13, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl0c_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     2,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     3,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     4,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     5,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     6,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,     7,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl0c_nml_01[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl0c_nml_02[] = {
	CG_FRAME(     3,          0,    0,    0,    11,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    12,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    13,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    14,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    15,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    16,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    17,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    18,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    19,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    20,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    21,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    22,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl0c_nml_03[] = {
	CG_FRAME(     3,          0,    0,    0,    23,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    24,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    25,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    26,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    27,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    28,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    29,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    30,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    31,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    32,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    33,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    34,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl0c_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl0c_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl0c_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    65,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    66,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,     0,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl0c_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    68,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    69,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl0c_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl0c_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl0c_nml_18[] = {
	CG_FRAME(    14,          0,    0,    0,    35,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    36,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    37,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl0c_nml_51[] = {
	CG_FRAME(     6,          0,    0,    0,    38,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    39,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    40,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    41,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_51_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    41,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_51_loop ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl0c_nml_19[] = {
	CG_FRAME(    18,          0,    0,    0,    48,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    42,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_19_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    42,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl0c_nml_20[] = {
	CG_FRAME(    18,          0,    0,    0,    43,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    49,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    49,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_20_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0c_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl0c_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0c_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0c_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl0c_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0c_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl0c_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   207,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   208,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl0c_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   208,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   207,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   207,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_29_loop ),
};

const Sint32 pl0c_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   204,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   205,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   206,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   205,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl0c_nml_69[] = {
	CG_FRAME(     3,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl0c_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl0c_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   209,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   209,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   209,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl0c_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   210,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   210,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   210,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl0c_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   212,     -1, 149,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1, 149,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   216,     -1, 149,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl0c_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   500,     -1, 151,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1, 151,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502,     -1, 151,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1, 151,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    59,     -1, 151,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    58,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_62_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl0c_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl0c_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   145,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl0c_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   505,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   506,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl0c_nml_37[] = {
	CG_FRAME(     7,          0,    0,    1,    91,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    93, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    94,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    95,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    96, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl0c_nml_38[] = {
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl0c_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    84,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl0c_nml_34[] = {
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl0c_nml_33[] = {
	CG_FRAME(     3,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl0c_nml_35[] = {
	CG_FRAME(     2,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 30: pl_mv130, pl_escape_set; dm 31: pl_dm51 */
const Sint32 pl0c_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,     0,     -1, 150,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1, 150,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   122,     -1, 150,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   123,     -1, 150,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   124,     -1, 150,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   125,     -1, 150,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1, 150,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   127,     -1, 150,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    58,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    58,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_30_loop ),
};

/* nml 36: pl0c_appear0 */
const Sint32 pl0c_nml_36[] = {
	CG_FRAME(    22,          0,    0,    0,   156,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   159,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   160,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   161, 0x1053,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    28,          0,    2,    0,   162,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   163,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_36_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   163,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_36_loop ),
};

/* nml 80: pl0c_appear10 */
const Sint32 pl0c_nml_80[] = {
	CG_FRAME(     1,          0,    0,    0,   147,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   147,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148, 0x1020,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    0,   150,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    1,   151, 0x301c,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_80_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_80_loop ),
};

const Sint32 pl0c_nml_83[] = {
	CG_FRAME(    85,          0,    0,    0,   176,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   175,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_44[] = {
	CG_FRAME(     9,          0,    0,    0,   167, 0x3013,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   168,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   169,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   170,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   171,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_45[] = {
	CG_FRAME(     4,          0,    0,    1,   172,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   176, 0x1436,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   176, 0x3012,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   176,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_46[] = {
	CG_FRAME(     4,          0,    0,    1,   177,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   181, 0x1436,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_47[] = {
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   185,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   186,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187, 0x1020,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   188,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   189,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_48[] = {
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   191,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   193, 0x3013,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl0c_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   152,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   153,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   154,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   155,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   155,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_42_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl0c_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_39_loop ),
};

const Sint32 pl0c_nml_82[] = {
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl0c_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

const Sint32 pl0c_nml_81[] = {
	CG_FRAME(     6,  FRAME_END,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_unused_00 ),
};

const Sint32 pl0c_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   445,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   446,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   447,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   448,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   472,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   474,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   462,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   464,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   466,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   467,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   456,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_00 ),
};

const Sint32 pl0c_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0c_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   440,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_01_loop ),
};

const Sint32 pl0c_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   442,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0c_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   440,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl0c_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   442,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   443,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   442,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0c_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   440,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_03_loop ),
};

const Sint32 pl0c_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   444,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0c_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0c_dm_04_loop ),
};

const Sint32 pl0c_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   446,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0c_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0c_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl0c_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   447,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   446,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0c_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0c_dm_06_loop ),
};

const Sint32 pl0c_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0c_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0c_dm_07_loop ),
};

const Sint32 pl0c_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   451,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0c_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0c_dm_08_loop ),
};

const Sint32 pl0c_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   451,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   452,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   451,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0c_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0c_dm_09_loop ),
};

const Sint32 pl0c_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   446,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl0c_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   460,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 20: pl_dm41 */
const Sint32 pl0c_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   465,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl0c_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl0c_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl0c_dm_27[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   468,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl0c_dm_27 ),
};

const Sint32 pl0c_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   453,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   454,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_27 ),
};

const Sint32 pl0c_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   448,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl0c_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   462,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl0c_dm_33_loop ),
};

const Sint32 pl0c_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   455,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   457,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_23_loop ),
};

/* dm 36: dm_vec0 */
const Sint32 pl0c_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl0c_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   460,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl0c_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl0c_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   462,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl0c_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   463,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl0c_dm_42 ),
};

const Sint32 pl0c_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   460,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    45,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    46,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    49,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl0c_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl0c_dm_25[] = {
	CG_FRAME(     3,          0,    0,    0,    70,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    71,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    72,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    73,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    74,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    75,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    76,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    77,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    78,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 47: dm_kuzure */
const Sint32 pl0c_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   478,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   479, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   480,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   481,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   482,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   483, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   484,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    70,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    71,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    72,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    73,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    74,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    75,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    76,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    77,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    78,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl0c_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   478,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   479, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   480,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   481,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   482,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   483, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   484,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_48_loop ),
};

const Sint32 pl0c_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   218, 0x1120,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   219,     -1,  37,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   217,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   217,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_00_loop ),
};

const Sint32 pl0c_atck_02[] = {
	CG_FRAME(     4,          0,    0,    0,   287, 0x1221,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   288,     -1,  40,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   289,     -1,  41,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   289,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_02_loop ),
};

const Sint32 pl0c_atck_04[] = {
	CG_FRAME(     1,          0,    0,    0,   220,     -1,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221, 0x1322,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,  44,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   225,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_04_loop ),
};

const Sint32 pl0c_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   227, 0x1123,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   228,     -1,  45,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   227,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   227,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_06_loop ),
};

const Sint32 pl0c_atck_08[] = {
	CG_FRAME(     3,          4,    0,    0,   244,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245, 0x1224,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,  47,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   244,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_08_loop ),
};

const Sint32 pl0c_atck_10[] = {
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   229,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   230,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   231, 0x1325,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   232,     -1,  49,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   234,     -1,  50,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   232,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   231,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_10_loop ),
};

const Sint32 pl0c_atck_01[] = {
	CG_FRAME(     1,          0,    0,    0,   235,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236, 0x1120,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   237,     -1,  53,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   236,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   235,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   235,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_01_loop ),
};

const Sint32 pl0c_atck_03[] = {
	CG_FRAME(     1,          0,    0,    0,   243,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   296, 0x1221,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  58,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   243,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_03_loop ),
};

const Sint32 pl0c_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   238,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   239, 0x1322,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240,     -1,  61,   25,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  62,   26,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,  62,   26,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_05_loop ),
};

const Sint32 pl0c_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   244,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245, 0x1123,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   246,     -1,  64,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   244,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_07_loop ),
};

const Sint32 pl0c_atck_09[] = {
	CG_FRAME(     4,          0,    0,    0,   306,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   307,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308, 0x1224,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   308,     -1,  67,   28,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   308,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_09_loop ),
};

const Sint32 pl0c_atck_11[] = {
	CG_FRAME(     1,          0,    0,    0,     8,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248, 0x1325,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   249,     -1,  71,   29,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   250,     -1,  72,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   251,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_11_loop ),
};

const Sint32 pl0c_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   252, 0x1120,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   253,     -1,  74,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   254,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_12_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   254,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

const Sint32 pl0c_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   254,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,  75,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   298,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   298,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_13_loop ),
};

const Sint32 pl0c_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   255,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   257,     -1,  76,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   258, 0x1322,  77,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_14_loop ),
};

const Sint32 pl0c_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,   262, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   263,     -1,  78,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   262,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   262,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_15_loop ),
};

const Sint32 pl0c_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   300, 0x1224,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   301,     -1,  80,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   302,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    10,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_16_loop ),
};

const Sint32 pl0c_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   265, 0x1325,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   266,     -1,  82,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   267,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   264,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_17_loop ),
};

const Sint32 pl0c_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   269, 0x1120,  85,    0,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   270,     -1,  85,   15,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_18_loop[] = {
	CG_FRAME(     6,          0,    0,    0,    38,     -1,  21,    0,   3,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    39,     -1,  21,    0,   3,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    40,     -1,  21,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    41,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_18_loop_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    41,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop_loop ),
};

const Sint32 pl0c_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   303,     -1,  86,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304, 0x1221,  86,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   305,     -1,  86,   16,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   271,     -1,  21,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272, 0x1322,  87,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   273,     -1,  88,   17,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_26[] = {
	CG_FRAME(     3,          0,    0,    0,   271,     -1,  21,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272, 0x1322,  87,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   273,     -1,  88,   80,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   274, 0x1123,  89,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24, FRAME_LOOP,    0,    0,   275,     -1,  90,   18,   0,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_27[] = {
	CG_FRAME(     4,          0,    0,    0,   274, 0x1123,  89,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24, FRAME_LOOP,    0,    0,   275,     -1,  90,   81,   0,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_22[] = {
	CG_FRAME(     3,          0,    0,    0,   311,     -1,  21,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312, 0x1224,  21,    0,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   313,     -1,  91,   19,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   310,     -1,  91,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_28[] = {
	CG_FRAME(     3,          0,    0,    0,   311,     -1,  21,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312, 0x1224,  21,    0,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   313,     -1,  91,   82,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   310,     -1,  91,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  21,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276, 0x1325,  21,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   277,     -1,  92,   20,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   310,     -1,  21,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_29[] = {
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  21,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276, 0x1325,  21,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   277,     -1,  92,   83,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   310,     -1,  92,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_24[] = {
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  21,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   269, 0x1120,  85,    0,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24, FRAME_LOOP,    0,    0,   270,     -1,  85,   21,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

const Sint32 pl0c_atck_25[] = {
	CG_FRAME(     1,          0,    0,    0,   310,     -1,  21,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303,     -1,  86,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304, 0x1221,  86,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   305,     -1,  86,   22,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_18_loop ),
};

/* nml 71: sake_atck_set */
const Sint32 pl0c_nml_71[] = {
	CG_FRAME(     1,          0,    0,    0,   220,     -1,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221, 0x1322,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,  44,  206,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   225,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl0c_nml_72[] = {
	CG_FRAME(     1,          0,    0,    0,     8,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248, 0x1325,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   249,     -1,  71,  207,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   250,     -1,  72,  208,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   251,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 0: pl0c_sp40 */
const Sint32 pl0c_own_00[] = {
	CG_FRAME(    20,          0,    0,    0,   147,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148, 0x1020,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    0,   150,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    1,   151, 0x3010,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

const Sint32 pl0c_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,    79,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_40_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    79,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_40_loop ),
};

/* own 102: pl0c_spa0 */
const Sint32 pl0c_own_102[] = {
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x3018,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,  97,  200,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,  201,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,  201,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_102_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,  202,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   320,     -1,  96,  202,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_102_loop ),
};

/* own 103: pl0c_spa3 */
const Sint32 pl0c_own_103[] = {
	CG_FRAME(     4,          0,    0,    0,   322,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   324,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 104: gc_bound_set */
const Sint32 pl0c_own_104[] = {
	CG_FRAME(    10,          0,    0,    0,   322,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   323,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   324,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 3: pl0c_sp00 (3 + atck_level) */
const Sint32 pl0c_own_03[] = {
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x3018,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,  97,   31,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,   32,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,   32,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_03_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   33,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   320,     -1,  96,   33,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_03_loop ),
};

const Sint32 pl0c_own_04[] = {
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x3018,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,  94,   34,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_04_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   36,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   320,     -1,  96,   36,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_04_loop ),
};

const Sint32 pl0c_own_05[] = {
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x3018,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318,     -1,   9,   37,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,   38,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,   38,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_05_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   39,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   320,     -1,  96,   39,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_05_loop ),
};

/* own 6: pl0c_sp03 (6 + atck_level), pl0c_sp67 (6 + atck_level) */
const Sint32 pl0c_own_06[] = {
	CG_FRAME(     4,          0,    0,    0,   322,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   324,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_07[] = {
	CG_FRAME(     5,          0,    0,    0,   322,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   323,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   324,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_08[] = {
	CG_FRAME(     6,          0,    0,    0,   322,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   323,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   324,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 9: spike_bound_set */
const Sint32 pl0c_own_09[] = {
	CG_FRAME(    10,          0,    0,    0,   322,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   323,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   324,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_10[] = {
	CG_FRAME(    10,          0,    0,    0,   322,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   323,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   324,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_11[] = {
	CG_FRAME(    10,          0,    0,    0,   322,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   323,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   324,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 12: pl0c_sp04; own 105: pl0c_spa4 */
const Sint32 pl0c_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 13: pl0c_sp20 (13 + atck_level) */
const Sint32 pl0c_own_13[] = {
	CG_FRAME(     4,          0,    0,    1,     8,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   363, 0x3019,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   364,     -1,  99,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   364, 0x1025,  99,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_13_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   365,     -1, 100,   41,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1, 100,   41,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1, 100,   41,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1, 100,   41,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1, 100,   41,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   367,     -1, 100,   41,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_13_loop ),
};

const Sint32 pl0c_own_14[] = {
	CG_FRAME(     4,          0,    0,    1,     8,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   363, 0x3019,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   364,     -1,  99,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   364, 0x1025,  99,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_14_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   365,     -1, 101,   43,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1, 101,   43,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   367,     -1, 101,   43,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1, 101,   43,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1, 101,   43,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   367,     -1, 101,   43,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_14_loop ),
};

const Sint32 pl0c_own_15[] = {
	CG_FRAME(     4,          0,    0,    1,     8,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   363, 0x3019,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   364,     -1,  99,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   364, 0x1025,  99,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_15_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   365,     -1, 102,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1, 102,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1, 102,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1, 102,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1, 102,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   367,     -1, 102,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_15_loop ),
};

/* own 16: pl0c_sp22 */
const Sint32 pl0c_own_16[] = {
	CG_FRAME(     1,          0,    0,    1,   368, 0x1430, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 53: pl0c_sp26 */
const Sint32 pl0c_own_53[] = {
	CG_FRAME(     5,          0,    0,    0,    83, 0x1430,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 52: pl0c_sp22 */
const Sint32 pl0c_own_52[] = {
	CG_FRAME(     3,          0,    0,    0,   350,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   122,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   121,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   410,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,    82, 0x1430,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_17_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_17_loop ),
};

const Sint32 pl0c_own_18[] = {
	CG_FRAME(     5,          0,    0,    0,    82, 0x1430,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_18_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_18_loop ),
};

const Sint32 pl0c_own_19[] = {
	CG_FRAME(     6,          0,    0,    0,    82, 0x1430,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_19_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_19_loop ),
};

/* own 49: pl0c_sp20 (49 + atck_level) */
const Sint32 pl0c_own_49[] = {
	CG_FRAME(     4,          0,    0,    1,   363,     -1,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   364,     -1,  99,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_49_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   365,     -1, 100,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1, 100,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   367,     -1, 100,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1, 100,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1, 100,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   367,     -1, 100,   45,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_49_loop ),
};

/* own 20: pl0c_sp10 (20 + atck_level) */
const Sint32 pl0c_own_20[] = {
	CG_FRAME(     2,          0,    0,    1,   330,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   331,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   332,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   333, 0x301a, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   334,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   336,     -1, 105,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   337, 0x1022, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1, 107,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339,     -1, 108,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1, 108,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   340,     -1, 109,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   340,     -1, 109,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_20_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_20_loop ),
};

const Sint32 pl0c_own_21[] = {
	CG_FRAME(     2,          0,    0,    1,   330,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   331,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   332,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   333, 0x301a, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   334,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1, 105,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   336,     -1, 105,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   337, 0x1022, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   337,     -1, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1, 107,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339,     -1, 108,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1, 108,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   340,     -1, 109,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   340,     -1, 109,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_21_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_21_loop ),
};

const Sint32 pl0c_own_22[] = {
	CG_FRAME(     2,          0,    0,    1,   330,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   331,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   332,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   333, 0x301a, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   334,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1, 105,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   336,     -1, 105,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   337, 0x1022, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   337,     -1, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1, 107,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339,     -1, 108,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1, 108,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   340,     -1, 109,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   340,     -1, 109,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_22_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_22_loop ),
};

/* own 23: pl0c_sp30 */
const Sint32 pl0c_own_23[] = {
	CG_FRAME(     2,          0,    0,    1,     0,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,     8,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    48, 0x301b,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   344,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_23_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   344,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   345,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   346,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   347,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_23_loop ),
};

const Sint32 pl0c_own_24[] = {
	CG_FRAME(     8,          0,    0,   -1,   352,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   -1,   353,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   -1,   354,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,   -1,   406,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   407,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   408,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   408, 0x3009,   9,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   408,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   408,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   409,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   410,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,     9,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    2,    10,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_24_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    10,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_24_loop ),
};

const Sint32 pl0c_own_25[] = {
	CG_FRAME(    12,          0,    0,    1,   355, 0x3007,   9,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   356,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   357,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   358,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   359,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   360, 0x300c,   9,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    44,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    45,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    46,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_25_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    41,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_25_loop ),
};

/* own 109: pl0c_sp33 (109 + atck_level) */
const Sint32 pl0c_own_109[] = {
	CG_FRAME(     3,          0,    0,    0,   361,     -1, 121,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   362, 0x1430, 122,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   362,     -1, 122,  209,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1, 122,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   361,     -1, 121,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_110[] = {
	CG_FRAME(     3,          0,    0,    0,   361,     -1, 121,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   362, 0x1430, 122,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   362,     -1, 122,  210,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1, 122,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   361,     -1, 121,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_111[] = {
	CG_FRAME(     3,          0,    0,    0,   361,     -1, 121,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   362, 0x1430, 122,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   362,     -1, 122,  211,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1, 122,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   361,     -1, 121,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 27: sp53_miss */
const Sint32 pl0c_own_27[] = {
	CG_FRAME(     3,          0,    0,    0,   351,     -1, 123,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   350,     -1, 123,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1, 123,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   349,     -1, 123,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_27_loop ),
};

/* own 28: pl0c_mis0 */
const Sint32 pl0c_own_28[] = {
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     9,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_28_loop ),
};

/* own 41: pl0c_sp50 (41 + atck_level) */
const Sint32 pl0c_own_41[] = {
	CG_FRAME(     4,          0,    0,    1,   325,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   326,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   327, 0x301d, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   327, 0x1025, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_41_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   328,     -1, 145,   95,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   329,     -1, 145,   95,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_41_loop ),
};

const Sint32 pl0c_own_42[] = {
	CG_FRAME(     4,          0,    0,    1,   325,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   326,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   327, 0x301d, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   327, 0x1025, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_42_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   328,     -1, 145,  124,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   329,     -1, 145,  124,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_42_loop ),
};

const Sint32 pl0c_own_43[] = {
	CG_FRAME(     4,          0,    0,    1,   325,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   326,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   327, 0x301d, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   327, 0x1025, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_43_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   328,     -1, 145,  150,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   329,     -1, 145,  150,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_43_loop ),
};

/* own 106: pl0c_str00 (106 + atck_level) */
const Sint32 pl0c_own_106[] = {
	CG_FRAME(     4,          0,    0,    1,   369,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   370,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   371, 0x301d, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   371, 0x1025, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_106_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   372,     -1, 145,  203,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   373,     -1, 145,  203,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_106_loop ),
};

const Sint32 pl0c_own_107[] = {
	CG_FRAME(     4,          0,    0,    1,   369,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   370,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   371, 0x301d, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   371, 0x1025, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_107_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   372,     -1, 145,  204,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   373,     -1, 145,  204,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_107_loop ),
};

const Sint32 pl0c_own_108[] = {
	CG_FRAME(     4,          0,    0,    1,   369,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   370,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   371, 0x301d, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   371, 0x1025, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_108_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   372,     -1, 145,  205,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   373,     -1, 145,  205,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_108_loop ),
};

/* own 44: pl0c_sp25, pl0c_str02, pl0c_str03, pl0c_sp52, pl0c_sp53 */
const Sint32 pl0c_own_44[] = {
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_45[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   106,     -1, 126,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   107,     -1, 126,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl0c_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   104,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   105,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl0c_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   105,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl0c_nml_56[] = {
	CG_FRAME(     6,          0,    0,    0,   106,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   107,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   108,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   110,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   111,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   109,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   108,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 29: pl0c_nage00 */
const Sint32 pl0c_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    43,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   406,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   407,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   408,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   408,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   408, 0x300c,   9,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   408,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   409,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   409,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   410,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_29_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_29_loop ),
};

/* own 30: pl0c_nage10 */
const Sint32 pl0c_own_30[] = {
	CG_FRAME(    10,          0,    0,   -1,   416,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,   -1,   417,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   418,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   419,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   421, 0x3009,   9,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   422,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   423,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   -1,   424,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   426,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   436,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_30_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; own 31: pl0c_jnage10 */
const Sint32 pl0c_nml_58[] = {
	CG_FRAME(     4,          0,    0,    0,   411,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413, 0x3009,   9,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   414,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   414,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   415,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    10,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_58_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_58_loop ),
};

/* own 32: pl0c_jnage00 */
const Sint32 pl0c_own_32[] = {
	CG_FRAME(     6,          0,    0,    0,   437,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   439, 0x300c,   9,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,    40,     -1,   9,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,    41,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_47[] = {
	CG_FRAME(     2,          0,    0,    1,   439,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    1,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_02[] = {
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317, 0x1025,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,   1,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_02_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   55,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   320,     -1,  96,   55,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_02_loop ),
};

const Sint32 pl0c_own_01[] = {
	CG_FRAME(     2,          0,    0,    0,   238,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   239,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240,     -1,  61,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,  62,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   240,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   243,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_01_loop ),
};

/* own 33: pl0c_sp60 (33 + atck_level) */
const Sint32 pl0c_own_33[] = {
	CG_FRAME(     3,          0,    0,    0,   314,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,   -1,   314, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   315,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   316,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   317, 0x3020,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   363, 0x1023,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,  99,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   365,     -1, 100,   59,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 100,   59,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   367,     -1, 100,   59,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_33_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   365, 0x1023, 100,   60,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 100,   60,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   367,     -1, 100,   60,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_33_loop ),
};

const Sint32 pl0c_own_34[] = {
	CG_FRAME(     3,          0,    0,    0,   314,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,   -1,   314, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   315,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   316,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   317, 0x3020,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   363, 0x1023,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,  99,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   365,     -1, 101,   65,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 101,   65,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   367,     -1, 101,   65,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   365,     -1, 101,   66,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 101,   66,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   367,     -1, 101,   66,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_34_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   365, 0x1023, 101,   67,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 101,   67,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   367,     -1, 101,   67,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_34_loop ),
};

const Sint32 pl0c_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   314,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,   -1,   314, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   315,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   316,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   317, 0x3020,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   363,     -1,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,  99,   71,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   365,     -1, 102,   72,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 102,   72,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   367,     -1, 102,   72,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   365,     -1, 102,   73,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 102,   73,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   367,     -1, 102,   73,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   365,     -1, 102,   74,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 102,   74,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   367,     -1, 102,   74,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_35_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   365, 0x1023, 102,   75,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366,     -1, 102,   75,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   367,     -1, 102,   75,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_35_loop ),
};

/* own 36: pl0c_sp63 */
const Sint32 pl0c_own_36[] = {
	CG_FRAME(     6,          0,    0,    0,   368, 0x1430, 103,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,    82,     -1,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_36_loop ),
};

/* own 37: pl0c_sp64 (37 + atck_level) */
const Sint32 pl0c_own_37[] = {
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315, 0x1025,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x3021,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,   1,   61,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,   62,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,   62,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_37_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   320,     -1,  96,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   320,     -1,  96,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   320,     -1,  96,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   320,     -1,  96,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_37_loop ),
};

const Sint32 pl0c_own_38[] = {
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315, 0x1025,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x3021,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,   1,   68,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_38_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   320,     -1,  96,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   320,     -1,  96,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   320,     -1,  96,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   320,     -1,  96,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_38_loop ),
};

const Sint32 pl0c_own_39[] = {
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315, 0x1025,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x3021,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,   1,   76,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,   77,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,   77,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   321,     -1,  96,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   320,     -1,  96,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   321,     -1,  96,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   320,     -1,  96,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_39_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   79,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   320,     -1,  96,   79,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   321,     -1,  96,   79,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   320,     -1,  96,   79,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_39_loop ),
};

/* own 74: pl0c_sp68 (74 + atck_level) */
const Sint32 pl0c_own_74[] = {
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_74_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_74_loop ),
};

const Sint32 pl0c_own_75[] = {
	CG_FRAME(     7,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_75_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_75_loop ),
};

const Sint32 pl0c_own_76[] = {
	CG_FRAME(     6,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_76_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_76_loop ),
};

const Sint32 pl0c_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,   331,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   398, 0x3022,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,   -1,   405,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   399,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   428,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429, 0x3023,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430,     -1, 124,   98,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431,     -1, 124,   99,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1, 124,  100,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432, 0x143d, 124,  100,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432, 0x1025, 124,  100,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_54_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   400,     -1, 125,  101,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   401,     -1, 125,  102,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   402,     -1, 125,  103,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_54_loop ),
};

const Sint32 pl0c_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   331,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   398, 0x3022,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,   -1,   405,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   399,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   428,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429, 0x3023,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430,     -1, 124,  125,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431,     -1, 124,  126,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1, 124,  127,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432, 0x143d, 124,  127,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432, 0x1025, 124,  127,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_56_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   400,     -1, 125,  128,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   401,     -1, 125,  129,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   402,     -1, 125,  130,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_56_loop ),
};

const Sint32 pl0c_own_58[] = {
	CG_FRAME(     4,          0,    0,    0,   331,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   398, 0x3022,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,   -1,   405,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   399,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   428,     -1,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429, 0x3023,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430,     -1, 124,  193,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431,     -1, 124,  194,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1, 124,  195,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432, 0x143d, 124,  195,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432, 0x1025, 124,  195,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_58_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   400,     -1, 125,  196,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   401,     -1, 125,  197,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   402,     -1, 125,  198,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_58_loop ),
};

const Sint32 pl0c_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   403,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,  21,    0,   3,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    40,     -1,  21,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    41,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 99: pl0c_sp76 (99 + atck_level) */
const Sint32 pl0c_own_99[] = {
	CG_FRAME(     8,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_100[] = {
	CG_FRAME(     6,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_101[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_60[] = {
	CG_FRAME(     3,          0,    0,    1,     0,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    48,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    47,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   124,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_60_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   121,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   124,     -1, 120,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_60_loop ),
};

const Sint32 pl0c_own_61[] = {
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   375,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_61_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   328,     -1,  21,  104,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   329,     -1,  21,  105,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_61_loop ),
};

const Sint32 pl0c_own_65[] = {
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   375,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_65_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   328,     -1,  21,  131,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   329,     -1,  21,  132,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_65_loop ),
};

const Sint32 pl0c_own_69[] = {
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   375,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_69_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   328,     -1,  21,  136,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   329,     -1,  21,  137,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_69_loop ),
};

const Sint32 pl0c_own_62[] = {
	CG_FRAME(    12,          0,    0,    1,   379,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,     9,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   363,     -1,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   364,     -1,  99,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_62_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   365,     -1, 102,  112,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1, 102,  106,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   367,     -1, 102,  107,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_62_loop ),
};

const Sint32 pl0c_own_66[] = {
	CG_FRAME(    12,          0,    0,    1,   379,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,     9,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   363,     -1,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   364,     -1,  99,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_66_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   365,     -1, 102,  133,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1, 102,  134,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   367,     -1, 102,  135,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_66_loop ),
};

const Sint32 pl0c_own_70[] = {
	CG_FRAME(    12,          0,    0,    1,   379,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,     9,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   363,     -1,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   364,     -1,  99,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_70_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   365,     -1, 102,  138,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1, 102,  139,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   367,     -1, 102,  140,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_70_loop ),
};

const Sint32 pl0c_own_63[] = {
	CG_FRAME(     1,          0,    0,    0,   368, 0x1430, 103,  108,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   368,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_72[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    48,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    47,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    45,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,  21,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,  21,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_72_loop[] = {
	CG_FRAME(     1,          0,    0,   -1,   380,     -1,  21,  109,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  21,  110,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   382,     -1,  21,  111,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_72_loop ),
};

const Sint32 pl0c_own_73[] = {
	CG_FRAME(    18,          0,    0,    0,    43,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    49,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    41,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,     8,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_77[] = {
	CG_FRAME(    12,          0,    0,    1,   355,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   356,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
};

const Sint32 pl0c_own_77_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   356,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_NEXT( pl0c_own_77_loop ),
};

const Sint32 pl0c_own_78[] = {
	CG_FRAME(     1,          0,    0,    1,   359,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   360,     -1,   9,    0,   0,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    44,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    45,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    46,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    41,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_91[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,   375,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_81[] = {
	CG_FRAME(     2,          0,    0,    0,   383,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   384,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_79[] = {
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   386,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_80[] = {
	CG_FRAME(     2,          0,    0,    0,   387,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   388,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_82[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   389,     -1, 128,  115,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_83[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   390,     -1, 129,  116,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_84[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   391,     -1, 130,  117,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_85[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   392,     -1, 131,  118,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_86[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   393,     -1, 132,  119,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_87[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   394,     -1, 133,  120,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_88[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   395,     -1, 134,  121,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_89[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   396,     -1, 135,  122,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_90[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   397,     -1, 136,  123,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_48[] = {
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   172,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,   -1,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_48_loop ),
};

const Sint32 pl0c_own_92[] = {
	CG_FRAME(     8,          0,    0,    0,    79,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0, -113,    1,    79,     -1, 146,    0,   0,     0,   0,     9,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END, -113,    0,    79,     -1, 146,    0,   0,     0,   0,     9,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_94[] = {
	CG_FRAME(     8,          0,    0,    0,    79,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,  -73,    1,    79,     -1, 147,    0,   0,     0,   0,     9,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,  -73,    0,    79,     -1, 147,    0,   0,     0,   0,     9,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_96[] = {
	CG_FRAME(     8,          0,    0,    0,    79,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,  -72,    1,    79,     -1, 148,    0,   0,     0,   0,     9,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,  -72,    0,    79,     -1, 148,    0,   0,     0,   0,     9,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_98[] = {
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    79,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_93[] = {
	CG_FRAME(     4,          0,    0,    1,    79,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   314,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   316,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   317,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   318,     -1,  94,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  95,  179,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  95,  179,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_93_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   321,     -1,  96,  179,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   320,     -1,  96,  179,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_93_loop ),
};

const Sint32 pl0c_own_95[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   222,     -1,  44,  180,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   224,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   333,     -1, 110,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   334,     -1, 110,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   337,     -1, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1, 107,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1, 108,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1, 109,  181,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,  181,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,  181,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1, 109,  181,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1, 109,  181,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_97[] = {
	CG_FRAME(     6,          0,    0,    0,    79,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   247,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   264,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   265,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266,     -1,  82,  185,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   266,     -1,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   267,     -1,  83,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   268,     -1,  84,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   230,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   231,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   232,     -1,  49,  186,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,  50,  186,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   234,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   231,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl0c_shot_tbl[] = {
	pl0c_shot_00, pl0c_shot_00, pl0c_shot_00, 0,
};

const Sint32 pl0c_shot_00[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl0c_ef_tbl[] = {
	pl0c_ef_00, pl0c_ef_01, 0,
};

const Sint32 pl0c_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl0c_ef_01[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   166,     -1 ),
};

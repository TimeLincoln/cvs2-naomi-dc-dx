/* Blanka (fighter 07): the animations, PL07_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl07_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl07_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl07.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl07_GROUP_tbl     a group's animations
   pl07_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl07_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl07_shot_NN, pl07_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl07_unused_NN     frames that nothing reaches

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

extern const Sint32 pl07_nml_00[], pl07_nml_01[], pl07_nml_02[], pl07_nml_03[], pl07_nml_04[], pl07_nml_05[],
	pl07_nml_06[], pl07_nml_06_loop[], pl07_nml_07[], pl07_nml_08[], pl07_nml_09[], pl07_nml_09_loop[],
	pl07_nml_10[], pl07_nml_11[], pl07_nml_12[], pl07_nml_12_loop[], pl07_nml_13[], pl07_nml_14[],
	pl07_nml_15[], pl07_nml_15_loop[], pl07_nml_16[], pl07_nml_16_loop[], pl07_nml_17[], pl07_nml_17_loop[],
	pl07_nml_18[], pl07_nml_51[], pl07_nml_19[], pl07_nml_19_loop[], pl07_nml_20[], pl07_nml_20_loop[],
	pl07_nml_32[], pl07_nml_32_loop[], pl07_nml_34[], pl07_nml_33[], pl07_nml_33_loop[], pl07_nml_35[],
	pl07_nml_37[], pl07_nml_38[], pl07_nml_21[], pl07_nml_22[], pl07_nml_23[], pl07_nml_23_loop[],
	pl07_nml_52[], pl07_nml_24[], pl07_nml_25[], pl07_nml_26[], pl07_nml_26_loop[], pl07_dm_44[], pl07_dm_35[],
	pl07_dm_45[], pl07_nml_27[], pl07_nml_28[], pl07_nml_29[], pl07_nml_29_loop[], pl07_nml_64[],
	pl07_nml_65[], pl07_nml_66[], pl07_nml_69[], pl07_nml_70[], pl07_nml_67[], pl07_nml_68[], pl07_nml_61[],
	pl07_nml_62[], pl07_nml_62_loop[], pl07_nml_30[], pl07_nml_30_loop[], pl07_nml_31[], pl07_nml_31_loop[],
	pl07_unused_00[], pl07_unused_01[], pl07_nml_36[], pl07_unused_02[], pl07_unused_03[], pl07_nml_44[],
	pl07_nml_45[], pl07_nml_46[], pl07_nml_46_loop[], pl07_nml_47[], pl07_nml_47_loop[], pl07_unused_04[],
	pl07_unused_05[], pl07_unused_06[], pl07_unused_07[], pl07_unused_08[], pl07_unused_09[], pl07_unused_10[],
	pl07_nml_43[], pl07_nml_43_loop[], pl07_nml_42[], pl07_nml_42_loop[], pl07_nml_39[], pl07_nml_39_loop[],
	pl07_nml_40[], pl07_dm_00[], pl07_dm_01[], pl07_dm_01_loop[], pl07_dm_02[], pl07_dm_02_loop[],
	pl07_dm_03[], pl07_dm_03_loop[], pl07_dm_04[], pl07_dm_04_loop[], pl07_dm_05[], pl07_dm_05_loop[],
	pl07_dm_06[], pl07_dm_06_loop[], pl07_dm_07[], pl07_dm_07_loop[], pl07_dm_08[], pl07_dm_08_loop[],
	pl07_dm_09[], pl07_dm_09_loop[], pl07_dm_34[], pl07_dm_19[], pl07_dm_19_loop[], pl07_dm_20[], pl07_dm_21[],
	pl07_dm_22[], pl07_dm_27[], pl07_dm_32[], pl07_dm_33[], pl07_dm_33_loop[], pl07_dm_23[], pl07_dm_23_loop[],
	pl07_dm_46[], pl07_dm_36[], pl07_dm_37[], pl07_dm_39[], pl07_dm_41[], pl07_dm_42[], pl07_dm_24[],
	pl07_dm_24_loop[], pl07_dm_26[], pl07_dm_25[], pl07_dm_25_loop[], pl07_dm_47[], pl07_dm_47_loop[],
	pl07_dm_48[], pl07_dm_48_loop[], pl07_atck_00[], pl07_atck_02[], pl07_atck_04[], pl07_atck_06[],
	pl07_atck_07[], pl07_atck_08[], pl07_atck_09[], pl07_atck_10[], pl07_atck_12[], pl07_atck_13[],
	pl07_atck_14[], pl07_atck_15[], pl07_atck_16[], pl07_atck_17[], pl07_own_89[], pl07_atck_18[],
	pl07_atck_18_loop[], pl07_atck_24[], pl07_atck_19[], pl07_atck_25[], pl07_atck_20[], pl07_atck_21[],
	pl07_atck_27[], pl07_atck_22[], pl07_atck_28[], pl07_atck_23[], pl07_atck_29[], pl07_atck_26[],
	pl07_own_85[], pl07_nml_54[], pl07_nml_55[], pl07_nml_56[], pl07_own_86[], pl07_own_00[],
	pl07_own_00_loop[], pl07_own_01[], pl07_own_81[], pl07_own_81_loop[], pl07_nml_58[], pl07_nml_58_loop[],
	pl07_nml_59[], pl07_nml_59_loop[], pl07_own_02[], pl07_own_02_loop[], pl07_own_03[], pl07_own_03_loop[],
	pl07_own_04[], pl07_own_04_loop[], pl07_own_05[], pl07_own_05_loop[], pl07_atck_30[], pl07_atck_30_loop[],
	pl07_atck_31[], pl07_nml_71[], pl07_nml_72[], pl07_own_06[], pl07_own_06_loop[], pl07_own_08[],
	pl07_own_08_loop[], pl07_own_10[], pl07_own_10_loop[], pl07_own_27[], pl07_own_27_loop[], pl07_own_29[],
	pl07_own_29_loop[], pl07_own_31[], pl07_own_31_loop[], pl07_own_82[], pl07_unused_11[], pl07_own_88[],
	pl07_own_88_loop[], pl07_own_07[], pl07_own_09[], pl07_own_11[], pl07_own_33[], pl07_own_34[],
	pl07_own_35[], pl07_own_28[], pl07_own_28_loop[], pl07_own_21[], pl07_own_21_loop[], pl07_own_23[],
	pl07_own_23_loop[], pl07_own_25[], pl07_own_25_loop[], pl07_own_22[], pl07_own_36[], pl07_own_47[],
	pl07_own_48[], pl07_own_49[], pl07_own_49_loop[], pl07_own_50[], pl07_own_50_loop[], pl07_own_51[],
	pl07_own_51_loop[], pl07_own_53[], pl07_own_53_loop[], pl07_own_55[], pl07_own_55_loop[], pl07_own_52[],
	pl07_own_54[], pl07_own_56[], pl07_own_12[], pl07_own_15[], pl07_own_13[], pl07_own_16[], pl07_own_14[],
	pl07_own_17[], pl07_own_18[], pl07_own_18_loop[], pl07_own_57[], pl07_own_57_loop[], pl07_own_60[],
	pl07_own_63[], pl07_own_63_loop[], pl07_own_64[], pl07_own_64_loop[], pl07_own_65[], pl07_own_65_loop[],
	pl07_own_66[], pl07_own_67[], pl07_own_68[], pl07_own_69[], pl07_own_69_loop[], pl07_own_70[],
	pl07_own_70_loop[], pl07_own_71[], pl07_own_71_loop[], pl07_unused_12[], pl07_own_75[], pl07_own_78[],
	pl07_unused_13[], pl07_unused_14[], pl07_unused_15[], pl07_unused_16[], pl07_unused_17[], pl07_ef_00[],
	pl07_ef_02[], pl07_ef_03[], pl07_ef_04[], pl07_ef_05[], pl07_ef_06[], pl07_ef_07[], pl07_ef_08[],
	pl07_ef_09[], pl07_ef_10[], pl07_ef_11[], pl07_ef_12[], pl07_ef_13[], pl07_ef_14[], pl07_ef_15[],
	pl07_ef_16[], pl07_ef_96[], pl07_ef_97[], pl07_ef_98[], pl07_ef_99[], pl07_ef_22[], pl07_ef_101[],
	pl07_ef_102[], pl07_ef_103[], pl07_ef_17[], pl07_ef_105[], pl07_ef_106[], pl07_ef_107[], pl07_ef_23[],
	pl07_ef_109[], pl07_ef_110[], pl07_ef_111[], pl07_ef_18[], pl07_ef_113[], pl07_ef_114[], pl07_ef_115[],
	pl07_ef_24[], pl07_ef_117[], pl07_ef_118[], pl07_ef_119[], pl07_ef_19[], pl07_ef_121[], pl07_ef_122[],
	pl07_ef_123[], pl07_ef_25[], pl07_ef_125[], pl07_ef_126[], pl07_ef_127[], pl07_ef_20[], pl07_ef_26[],
	pl07_ef_21[], pl07_ef_129[], pl07_ef_130[], pl07_ef_131[], pl07_ef_27[], pl07_ef_133[], pl07_ef_134[],
	pl07_ef_135[], pl07_ef_28[], pl07_ef_29[], pl07_ef_30[], pl07_ef_31[], pl07_ef_32[], pl07_ef_33[],
	pl07_ef_34[], pl07_ef_35[], pl07_ef_36[], pl07_ef_37[], pl07_ef_38[], pl07_ef_39[], pl07_ef_40[],
	pl07_ef_41[], pl07_ef_42[], pl07_ef_43[], pl07_ef_44[], pl07_ef_45[], pl07_ef_46[], pl07_ef_47[],
	pl07_ef_48[], pl07_ef_49[], pl07_ef_50[], pl07_ef_51[], pl07_ef_52[], pl07_ef_53[], pl07_ef_54[],
	pl07_ef_55[], pl07_ef_56[], pl07_ef_57[], pl07_ef_58[], pl07_ef_59[], pl07_ef_60[], pl07_ef_61[],
	pl07_ef_62[], pl07_ef_63[], pl07_ef_64[], pl07_ef_65[], pl07_ef_66[], pl07_ef_67[], pl07_ef_68[],
	pl07_ef_69[], pl07_ef_70[], pl07_ef_72[], pl07_ef_73[], pl07_ef_74[], pl07_ef_75[], pl07_ef_76[],
	pl07_ef_77[], pl07_ef_78[], pl07_ef_79[], pl07_ef_82[], pl07_ef_136[], pl07_ef_137[], pl07_ef_143[],
	pl07_shot_00[], pl07_shot_01[], pl07_shot_02[], pl07_shot_03[], pl07_shot_04[], pl07_shot_05[],
	pl07_shot_06[], pl07_shot_07[], pl07_shot_08[], pl07_shot_09[], pl07_shot_10[], pl07_shot_11[],
	pl07_shot_12[], pl07_shot_13[], pl07_shot_14[], pl07_shot_15[], pl07_shot_16[], pl07_shot_17[];
extern const Sint32 *const pl07_unk_04[], *const pl07_nml_tbl[], *const pl07_own_tbl[], *const pl07_atck_tbl[],
	*const pl07_dm_tbl[], *const pl07_ef_tbl[], *const pl07_shot_tbl[];
extern const Sint32 *const *const pl07_grp_tbl[];
extern const void *const pl07_char_head[];

const void *const pl07_char_head[] = {
	pl07_grp_tbl, pl07_unk_04, pl07_shot_tbl, pl07_ef_tbl,
};

const Sint32 *const pl07_unk_04[] = {
	pl07_own_00, pl07_own_01, pl07_own_81, pl07_own_85, pl07_own_86, pl07_nml_58,
	pl07_nml_59, 0,
};

const Sint32 *const *const pl07_grp_tbl[] = {
	pl07_nml_tbl, pl07_dm_tbl, pl07_own_tbl, pl07_atck_tbl, pl07_nml_tbl, pl07_dm_tbl,
	pl07_own_tbl, pl07_atck_tbl, pl07_nml_tbl, pl07_dm_tbl, pl07_own_tbl, pl07_atck_tbl,
};

const Sint32 *const pl07_nml_tbl[] = {
	pl07_nml_00, pl07_nml_01, pl07_nml_02, pl07_nml_03, pl07_nml_04, pl07_nml_05,
	pl07_nml_06, pl07_nml_07, pl07_nml_08, pl07_nml_09, pl07_nml_10, pl07_nml_11,
	pl07_nml_12, pl07_nml_13, pl07_nml_14, pl07_nml_15, pl07_nml_16, pl07_nml_17,
	pl07_nml_18, pl07_nml_19, pl07_nml_20, pl07_nml_21, pl07_nml_22, pl07_nml_23,
	pl07_nml_24, pl07_nml_25, pl07_nml_26, pl07_nml_27, pl07_nml_28, pl07_nml_29,
	pl07_nml_30, pl07_nml_31, pl07_nml_32, pl07_nml_33, pl07_nml_34, pl07_nml_35,
	pl07_nml_36, pl07_nml_37, pl07_nml_38, pl07_nml_39, pl07_nml_40, pl07_nml_02,
	pl07_nml_42, pl07_nml_43, pl07_nml_44, pl07_nml_45, pl07_nml_46, pl07_nml_47,
	pl07_nml_44, pl07_nml_44, pl07_nml_00, pl07_nml_51, pl07_nml_52, pl07_nml_52,
	pl07_nml_54, pl07_nml_55, pl07_nml_56, pl07_nml_56, pl07_nml_58, pl07_nml_59,
	pl07_nml_00, pl07_nml_61, pl07_nml_62, pl07_nml_00, pl07_nml_64, pl07_nml_65,
	pl07_nml_66, pl07_nml_67, pl07_nml_68, pl07_nml_69, pl07_nml_70, pl07_nml_71,
	pl07_nml_72, pl07_nml_00, pl07_nml_00, pl07_nml_00, pl07_nml_00, pl07_nml_00,
	pl07_nml_00, pl07_nml_00, 0,
};

const Sint32 *const pl07_own_tbl[] = {
	pl07_own_00, pl07_own_01, pl07_own_02, pl07_own_03, pl07_own_04, pl07_own_05,
	pl07_own_06, pl07_own_07, pl07_own_08, pl07_own_09, pl07_own_10, pl07_own_11,
	pl07_own_12, pl07_own_13, pl07_own_14, pl07_own_15, pl07_own_16, pl07_own_17,
	pl07_own_18, pl07_own_18, pl07_own_18, pl07_own_21, pl07_own_22, pl07_own_23,
	pl07_own_22, pl07_own_25, pl07_own_22, pl07_own_27, pl07_own_28, pl07_own_29,
	pl07_own_28, pl07_own_31, pl07_own_28, pl07_own_33, pl07_own_34, pl07_own_35,
	pl07_own_36, pl07_own_36, pl07_own_36, pl07_own_36, pl07_own_36, pl07_own_36,
	pl07_own_36, pl07_own_36, pl07_own_36, pl07_own_36, pl07_own_36, pl07_own_47,
	pl07_own_48, pl07_own_49, pl07_own_50, pl07_own_51, pl07_own_52, pl07_own_53,
	pl07_own_54, pl07_own_55, pl07_own_56, pl07_own_57, pl07_own_57, pl07_own_57,
	pl07_own_60, pl07_own_60, pl07_own_60, pl07_own_63, pl07_own_64, pl07_own_65,
	pl07_own_66, pl07_own_67, pl07_own_68, pl07_own_69, pl07_own_70, pl07_own_71,
	pl07_own_69, pl07_own_70, pl07_own_71, pl07_own_75, pl07_own_75, pl07_own_75,
	pl07_own_78, pl07_own_78, pl07_own_78, pl07_own_81, pl07_own_82, pl07_own_28,
	pl07_own_35, pl07_own_85, pl07_own_86, pl07_nml_58, pl07_own_88, pl07_own_89,
	pl07_nml_59, 0,
};

const Sint32 *const pl07_atck_tbl[] = {
	pl07_atck_00, pl07_atck_00, pl07_atck_02, pl07_atck_02, pl07_atck_04, pl07_atck_04,
	pl07_atck_06, pl07_atck_07, pl07_atck_08, pl07_atck_09, pl07_atck_10, pl07_atck_10,
	pl07_atck_12, pl07_atck_13, pl07_atck_14, pl07_atck_15, pl07_atck_16, pl07_atck_17,
	pl07_atck_18, pl07_atck_19, pl07_atck_20, pl07_atck_21, pl07_atck_22, pl07_atck_23,
	pl07_atck_24, pl07_atck_25, pl07_atck_26, pl07_atck_27, pl07_atck_28, pl07_atck_29,
	pl07_atck_30, pl07_atck_31, 0,
};

const Sint32 *const pl07_dm_tbl[] = {
	pl07_dm_00, pl07_dm_01, pl07_dm_02, pl07_dm_03, pl07_dm_04, pl07_dm_05,
	pl07_dm_06, pl07_dm_07, pl07_dm_08, pl07_dm_09, pl07_nml_21, pl07_nml_22,
	pl07_nml_23, pl07_nml_24, pl07_nml_25, pl07_nml_26, pl07_nml_27, pl07_nml_28,
	pl07_nml_29, pl07_dm_19, pl07_dm_20, pl07_dm_21, pl07_dm_22, pl07_dm_23,
	pl07_dm_24, pl07_dm_25, pl07_dm_26, pl07_dm_27, pl07_dm_19, pl07_dm_21,
	pl07_nml_30, pl07_nml_31, pl07_dm_32, pl07_dm_33, pl07_dm_34, pl07_dm_35,
	pl07_dm_36, pl07_dm_37, pl07_dm_37, pl07_dm_39, pl07_dm_39, pl07_dm_41,
	pl07_dm_42, pl07_nml_52, pl07_dm_44, pl07_dm_45, pl07_dm_46, pl07_dm_47,
	pl07_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl07_win0, pl07_appear1, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl07_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl07_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl07_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl07_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl07_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl07_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   147,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   148,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   148,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl07_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl07_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   183,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   184,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   184,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl07_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_16_loop ),
};

/* nml 17: pl07_sp62, pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl07_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl07_nml_18[] = {
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   174,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl07_nml_51[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl07_nml_19[] = {
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   378,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   174,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl07_nml_20[] = {
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   174,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl07_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   564,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_32_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_32_loop ),
};

/* nml 34: rate_dash2 */
const Sint32 pl07_nml_34[] = {
	CG_FRAME(     2,          0,    0,    1,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl07_nml_33[] = {
	CG_FRAME(     1,          0,    0,    1,   145,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_33_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_33_loop ),
};

/* nml 35: rate_dash2 */
const Sint32 pl07_nml_35[] = {
	CG_FRAME(     1,          0,    0,    1,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl07_nml_37[] = {
	CG_FRAME(     5,          0,    0,    0,   194,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   195, 0x1436,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   196,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197, 0x1437,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   198,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   199,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl07_nml_38[] = {
	CG_FRAME(     2,          0,    0,    1,   566,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl07_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl07_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl07_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_23_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl07_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   191,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl07_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   192,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl07_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   193,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl07_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   193,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   192,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   192,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_26_loop ),
};

const Sint32 pl07_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   193,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   222,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl07_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   223,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   224,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   226,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl07_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   616,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   617,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 27: pl_guard_set */
const Sint32 pl07_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   387,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   388,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl07_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   388,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   387,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   387,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_29_loop ),
};

const Sint32 pl07_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   383,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   384,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   383,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   386,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   385,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl07_nml_69[] = {
	CG_FRAME(     2,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl07_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl07_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   376,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   377,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   376,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl07_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   378,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   378,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   378,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl07_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   389,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   391,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl07_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   209,     -1, 105,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   208,     -1, 105,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   215,     -1, 105,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   211,     -1, 105,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   212,     -1, 105,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1, 105,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_62_loop ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl07_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   207,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl07_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   215,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   211,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   212,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   213,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_31_loop ),
};

const Sint32 pl07_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   208,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   209,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   210,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_00 ),
};

const Sint32 pl07_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   210,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   209,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   208,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_01 ),
};

/* nml 36: pl07_appear0 */
const Sint32 pl07_nml_36[] = {
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_00 ),
};

const Sint32 pl07_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,   148,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   149,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   151,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   152,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_unused_03[] = {	/* nothing reaches it */
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_03 ),
};

/* nml 44: pl07_win2 (44 + win_pause_no) */
const Sint32 pl07_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_44 ),
};

const Sint32 pl07_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_45 ),
};

const Sint32 pl07_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_46_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_46_loop ),
};

const Sint32 pl07_nml_47[] = {
	CG_FRAME(     1,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351, 0x3028,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352, 0x3035,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,   -1,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_47_loop[] = {
	CG_FRAME(    10,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_47_loop ),
};

const Sint32 pl07_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     5,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     3,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_04 ),
};

const Sint32 pl07_unused_05[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     5,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   32,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     3,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_05 ),
};

const Sint32 pl07_unused_06[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   51,     0 ),
	CG_FRAME(     5,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     3,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_06 ),
};

const Sint32 pl07_unused_07[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     5,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     5,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     3,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_07 ),
};

const Sint32 pl07_unused_08[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,    48 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   38,    49 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   39,    50 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   40,    49 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   41,    48 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   42,    49 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   43,    50 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   44,    49 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,    48 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   46,    49 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     5,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_08 ),
};

const Sint32 pl07_unused_09[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   54,    48 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   55,    49 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   56,    50 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   57,    49 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   58,    48 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   59,    49 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   60,    50 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   61,    49 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,    48 ),
	CG_FRAME(    10,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   46,    49 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     5,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_unused_09 ),
};

const Sint32 pl07_unused_10[] = {	/* nothing reaches it */
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   85,     0 ),
	CG_NEXT( pl07_unused_10 ),
};

/* nml 43: plxx_lost2 */
const Sint32 pl07_nml_43[] = {
	CG_FRAME(     8,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_43_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_43_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck */
const Sint32 pl07_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_42_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_42_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl07_nml_39[] = {
	CG_FRAME(     1,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl07_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   150,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   152,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_00 ),
};

const Sint32 pl07_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   575,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   599,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   600,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   601,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   602,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   585,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   586,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   587,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   588,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   590,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   591,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   592,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   593,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   593,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   593,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   583,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   584,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_00 ),
};

const Sint32 pl07_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl07_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_01_loop ),
};

const Sint32 pl07_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl07_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl07_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl07_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_03_loop ),
};

const Sint32 pl07_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl07_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl07_dm_04_loop ),
};

const Sint32 pl07_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl07_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl07_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl07_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl07_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl07_dm_06_loop ),
};

const Sint32 pl07_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   576,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl07_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   576,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl07_dm_07_loop ),
};

const Sint32 pl07_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   577,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   578,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl07_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   576,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl07_dm_08_loop ),
};

const Sint32 pl07_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   578,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   579,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   578,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   577,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl07_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   576,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl07_dm_09_loop ),
};

const Sint32 pl07_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl07_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   586,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl07_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   587,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl07_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl07_dm_20[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   590,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl07_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   591,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl07_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   592,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl07_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   593,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl07_dm_27 ),
};

const Sint32 pl07_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   575,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   573,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   600,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   600,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   587,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl07_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   588,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl07_dm_33_loop ),
};

const Sint32 pl07_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   582,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   584,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_23_loop ),
};

const Sint32 pl07_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   580,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   581,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl07_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   585,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl07_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   586,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl07_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   587,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl07_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   588,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl07_dm_42[] = {
	CG_FRAME(     8,  FRAME_END,    0,    0,   589,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
};

const Sint32 pl07_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   586,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   407,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   174,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl07_dm_26[] = {
	CG_FRAME(    12,          0,    0,    0,   594,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   597,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   598,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   597,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl07_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   590,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   186,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   188,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl07_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   567,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   603,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   604,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   605,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   606,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   607,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   608,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   609,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   610,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   611,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   612,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   613,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   614,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   615, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   593,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   590,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   186,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   188,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl07_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   567,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   603,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   604,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   605,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   606,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   607,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   608,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   609,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   610,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   611,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   612,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   613,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   614,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   615, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   593,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_dm_48_loop ),
};

const Sint32 pl07_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   392, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393,     -1,  19,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   393,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   409,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x1221, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   411,     -1, 106,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1, 106,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   409,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396, 0x1322,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  21,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   398,     -1,  22,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   397,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  24,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400, 0x1123,  24,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  24,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   402,     -1,  25,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   401,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   399,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   151, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_07[] = {
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  26,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_08[] = {
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  24,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400, 0x1224,  24,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  24,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   402,     -1,  25,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   402,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   400,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   151, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_09[] = {
	CG_FRAME(     5,          0,    0,    0,   413,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  26,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403, 0x1325,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,  28,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,  29,   31,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   406, 0x1437,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   408,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   416,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417, 0x1120,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  33,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   417,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   462, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,  34,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   464,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   463,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   466,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_14[] = {
	CG_FRAME(     5,          0,    0,    0,   419, 0x1322,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,  89,   85,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421,     -1,  37,   85,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   421,     -1,  37,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   422,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   420,     -1,  89,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   419,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,   423, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  38,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_16[] = {
	CG_FRAME(     5,          4,    0,    0,   467, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468,     -1,  40,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   469,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   426, 0x1325,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,  42,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   426,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   425,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_89[] = {
	CG_FRAME(     3,          0,    0,    0,   425,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426, 0x1325,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   427,     -1,  42,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   427,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   426,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   425,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   428, 0x1120,  43,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   429,     -1,  43,   14,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   430,     -1, 101,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1, 101,    0,   3,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_18_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_24[] = {
	CG_FRAME(     4,          0,    0,    0,   428, 0x1120,  49,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   429,     -1,  49,   46,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   430,     -1, 101,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   431,     -1, 101,    0,   3,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   471,     -1, 101,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472, 0x1221, 101,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   473,     -1,  44,   15,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1, 101,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   471,     -1, 101,    0,   3,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_25[] = {
	CG_FRAME(     3,          0,    0,    0,   471,     -1, 101,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472, 0x1221, 101,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   473,     -1,  50,   47,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,  50,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   471,     -1, 101,    0,   3,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_20[] = {
	CG_FRAME(     1,          0,    0,    0,   432,     -1, 101,    0,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   433, 0x1322, 101,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   434,     -1,  45,   16,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   435,     -1,  45,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   436,     -1, 101,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   435,     -1, 101,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433,     -1, 101,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   432,     -1, 101,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   437,     -1, 101,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438, 0x1123, 101,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   439,     -1,  46,   17,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   438,     -1, 101,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   437,     -1, 101,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_27[] = {
	CG_FRAME(     2,          0,    0,    0,   437,     -1, 101,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438, 0x1123, 101,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   439,     -1,  46,   48,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   438,     -1, 101,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   437,     -1, 101,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_22[] = {
	CG_FRAME(     3,          0,    0,    0,   474,     -1, 101,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475, 0x1224, 101,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   476,     -1,  47,   18,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,  47,    0,   3,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   474,     -1, 101,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_28[] = {
	CG_FRAME(     3,          0,    0,    0,   474,     -1, 101,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475, 0x1224, 101,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   476,     -1,  54,   49,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,  54,    0,   3,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   474,     -1, 101,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_23[] = {
	CG_FRAME(     1,          0,    0,    0,   440,     -1, 101,    0,   0,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1, 101,    0,   0,    51,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442, 0x1325, 101,    0,   0,    54,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   443,     -1,  48,   19,   4,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   444,     -1,  48,   20,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1, 101,    0,   3,    54,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   441,     -1, 101,    0,   3,    51,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   440,     -1, 101,    0,   3,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   174,     -1, 101,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_29[] = {
	CG_FRAME(     1,          0,    0,    0,   440,     -1, 101,    0,   0,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1, 101,    0,   0,    51,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442, 0x1325, 101,    0,   0,    54,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   443,     -1,  55,  100,   4,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   444,     -1,  55,   50,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1, 101,    0,   3,    54,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   441,     -1, 101,    0,   3,    51,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   440,     -1, 101,    0,   3,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   174,     -1, 101,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_atck_26[] = {
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  51,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  51,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   447, 0x1322,  52,   87,   4,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   448,     -1,  52,   21,   0,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(    10,          0,    0,    0,   449,     -1,  52,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(    10,          0,    0,    0,   449,     -1,  52,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   450,     -1, 101,    0,   3,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_18_loop ),
};

const Sint32 pl07_own_85[] = {
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   543,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   201,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   202,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   203,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   204,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl07_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   542,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   543,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   543,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl07_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   543,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl07_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   200,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   201,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   202,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   204,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_86[] = {
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   543,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   201,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   202,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   203,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   204,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 0: pl07_K_nage0 */
const Sint32 pl07_own_00[] = {
	CG_FRAME(     6,          0,    0,    0,   544,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
};

const Sint32 pl07_own_00_loop[] = {
	CG_FRAME(    12,          0,    0,    0,   546,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   544, 0x300d,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    1,   544, 0x1014,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   545,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_NEXT( pl07_own_00_loop ),
};

/* own 1: pl07_K_nage1 */
const Sint32 pl07_own_01[] = {
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405, 0x1325,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 81: pl07_nage00 */
const Sint32 pl07_own_81[] = {
	CG_FRAME(     6,          0,    0,    2,   549,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   550,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   551, 0x3008,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   553,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   554,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   555,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   557,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_81_loop[] = {
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_81_loop ),
};

/* nml 58: pl_nage_on */
const Sint32 pl07_nml_58[] = {
	CG_FRAME(    15,          0,    0,    0,   543,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   404,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   174,     -1,   3,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_58_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_58_loop ),
};

/* nml 59: pl_nage_on */
const Sint32 pl07_nml_59[] = {
	CG_FRAME(    15,          0,    0,    0,   445,     -1,   3,    0,   3,    17,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,   3,    0,   3,    19,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   547,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   448,     -1,   3,    0,   3,    25,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   449,     -1,   3,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,   3,    0,   3,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_nml_59_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_nml_59_loop ),
};

/* own 2: pl07_sp80 */
const Sint32 pl07_own_02[] = {
	CG_FRAME(     1,          0,    0,    0,   145,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   564, 0x300a,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   565,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   564,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_02_loop ),
};

/* own 3: pl07_sp82 */
const Sint32 pl07_own_03[] = {
	CG_FRAME(     2,          0,    0,    1,   566,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_03_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_03_loop ),
};

/* own 4: pl07_sp90 */
const Sint32 pl07_own_04[] = {
	CG_FRAME(     1,          0,    0,    0,   145,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   146,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   145, 0x300a,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_04_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   560,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   561,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_04_loop ),
};

/* own 5: pl07_sp92 */
const Sint32 pl07_own_05[] = {
	CG_FRAME(     4,          0,    0,    0,   562,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   563,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_05_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_05_loop ),
};

const Sint32 pl07_atck_30[] = {
	CG_FRAME(     3,          0,    0,    0,   145,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   455, 0x1022,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   455, 0x1430,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   456,     -1,  56,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   457,     -1,  56,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   456,     -1,  56,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   457,     -1,  56,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   458,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   459,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   460,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   145,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_atck_30_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   145,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_atck_30_loop ),
};

const Sint32 pl07_atck_31[] = {
	CG_FRAME(     2,          0,    0,    0,   451, 0x1021,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452,     -1,  57,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   454,     -1,  59,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   453,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   452,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl07_nml_71[] = {
	CG_FRAME(     2,          0,    0,    0,   451, 0x1021,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452,     -1,  57,  106,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   454,     -1,  59,  107,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   453,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   452,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl07_nml_72[] = {
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403, 0x1325,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,  28,  108,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,  29,  109,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   406, 0x1437,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   408,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_06[] = {
	CG_FRAME(     1,          0,    0,    0,   478, 0x300a,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   212, 0x143d,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_06_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   497, 0x1023,  16,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   498,     -1,  16,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   499,     -1,  16,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   500,     -1,  16,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_06_loop ),
};

const Sint32 pl07_own_08[] = {
	CG_FRAME(     1,          0,    0,    0,   478, 0x300a,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   212, 0x143d,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_08_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   497, 0x1023,  65,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   498,     -1,  65,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   499,     -1,  65,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   500,     -1,  65,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_08_loop ),
};

const Sint32 pl07_own_10[] = {
	CG_FRAME(     1,          0,    0,    0,   478, 0x300a,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   212, 0x143d,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_10_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   497, 0x1023,  66,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   498,     -1,  66,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   499,     -1,  66,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   500,     -1,  66,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_10_loop ),
};

const Sint32 pl07_own_27[] = {
	CG_FRAME(     1,          0,    0,    0,   478, 0x143d,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  63,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   499,     -1,  79,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_27_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   497, 0x1023,  79,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   498,     -1,  79,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   499,     -1,  79,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   500,     -1,  79,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_27_loop ),
};

const Sint32 pl07_own_29[] = {
	CG_FRAME(     1,          0,    0,    0,   478, 0x143d,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  63,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   499,     -1,  80,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_29_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   497, 0x1023,  80,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   498,     -1,  80,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   499,     -1,  80,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   500,     -1,  80,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_29_loop ),
};

const Sint32 pl07_own_31[] = {
	CG_FRAME(     1,          0,    0,    0,   478, 0x143d,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  63,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   499,     -1,  81,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_31_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   497, 0x1023,  81,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   498,     -1,  81,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   499,     -1,  81,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   500,     -1,  81,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_31_loop ),
};

/* own 82: pl07_spa0 */
const Sint32 pl07_own_82[] = {
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396, 0x1322,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  21,  105,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   398,     -1,  22,  105,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   397,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_unused_11[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    0,   478, 0x143d,  15,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  15,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  15,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   497, 0x1023,  81,  105,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   498,     -1,  81,  105,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   499,     -1,  81,  105,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   500,     -1,  81,  105,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x00005050,
};

const Sint32 pl07_own_88[] = {
	CG_FRAME(     1,          0,    0,    0,   478, 0x300a,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   209,     -1,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_88_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   497,     -1,  81,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   498,     -1,  81,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   499,     -1,  81,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   500,     -1,  81,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_88_loop ),
};

const Sint32 pl07_own_07[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_09[] = {
	CG_FRAME(     5,  FRAME_END,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_11[] = {
	CG_FRAME(     6,  FRAME_END,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 33: pl07_sp32 (33 + atck_level) */
const Sint32 pl07_own_33[] = {
	CG_FRAME(     6,  FRAME_END,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_34[] = {
	CG_FRAME(     7,  FRAME_END,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_35[] = {
	CG_FRAME(     8,  FRAME_END,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_28[] = {
	CG_FRAME(     2,          0,    0,    0,   500,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   499,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   500,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   499,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   403,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   404,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   405,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   406,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   174,     -1,   3,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_28_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   176,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_28_loop ),
};

const Sint32 pl07_own_21[] = {
	CG_FRAME(     1,          0,    0,    0,   145,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   146, 0x301a,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   481, 0x143f,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   482,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   483,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1,  72,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   486,     -1,  73,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   500,     -1,  75,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_21_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   497, 0x1023,  75,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   498,     -1,  75,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,  75,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   500,     -1,  75,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_21_loop ),
};

const Sint32 pl07_own_23[] = {
	CG_FRAME(     1,          0,    0,    0,   145,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   146, 0x301a,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   481,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   482,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   483,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1,  72,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484, 0x143d,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   486,     -1,  73,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   500,     -1,  76,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_23_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   497, 0x1023,  76,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   498,     -1,  76,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   499,     -1,  76,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   500,     -1,  76,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_23_loop ),
};

const Sint32 pl07_own_25[] = {
	CG_FRAME(     1,          0,    0,    0,   145,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   146, 0x301a,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   481, 0x143f,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   482,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   483,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1,  72,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484, 0x143d,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   486,     -1,  73,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   500,     -1,  77,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_25_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   497, 0x1023,  77,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,  77,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   499,     -1,  77,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   500,     -1,  77,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_25_loop ),
};

const Sint32 pl07_own_22[] = {
	CG_FRAME(     1,          0,    0,    0,   488,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   148,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   150,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_36[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,  88,   79,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_36 ),
};

const Sint32 pl07_own_47[] = {
	CG_FRAME(     2,          0,    0,    0,   210,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   209,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   208,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   207,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_47 ),
};

const Sint32 pl07_own_48[] = {
	CG_FRAME(     2,          0,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_49[] = {
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   189,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_49_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   189,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_49_loop ),
};

/* own 50: pl07_sp20 */
const Sint32 pl07_own_50[] = {
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_50_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_50_loop ),
};

const Sint32 pl07_own_51[] = {
	CG_FRAME(     3,          0,    0,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   207,     -1,  97,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_51_loop[] = {
	CG_FRAME(     2,          0,    0,    2,   493, 0x1023,  97,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   494,     -1,  97,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    6,   495,     -1,  97,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   496,     -1,  97,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_51_loop ),
};

const Sint32 pl07_own_53[] = {
	CG_FRAME(     3,          0,    0,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   207,     -1,  97,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_53_loop[] = {
	CG_FRAME(     2,          0,    0,    2,   493, 0x1023,  97,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   494,     -1,  97,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    6,   495,     -1,  97,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   496,     -1,  97,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_53_loop ),
};

const Sint32 pl07_own_55[] = {
	CG_FRAME(     3,          0,    0,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   207,     -1,  97,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_55_loop[] = {
	CG_FRAME(     2,          0,    0,    2,   493, 0x1023,  97,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   494,     -1,  97,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    6,   495,     -1,  97,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   496,     -1,  97,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_55_loop ),
};

const Sint32 pl07_own_52[] = {
	CG_FRAME(     1,          0,    0,    0,   493, 0x1023,  98,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   493,     -1,  98,   63,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   494,     -1,  98,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   494,     -1,  98,   63,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   495,     -1,  98,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   495,     -1,  98,   63,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   496,     -1,  98,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   496,     -1,  98,   63,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_52 ),
};

const Sint32 pl07_own_54[] = {
	CG_FRAME(     1,          0,    0,    0,   493, 0x1023,  98,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   493,     -1,  98,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   494,     -1,  98,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   494,     -1,  98,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   495,     -1,  98,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   495,     -1,  98,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   496,     -1,  98,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   496,     -1,  98,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_54 ),
};

const Sint32 pl07_own_56[] = {
	CG_FRAME(     1,          0,    0,    0,   493, 0x1023,  98,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   493,     -1,  98,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   494,     -1,  98,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   494,     -1,  98,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   495,     -1,  98,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   495,     -1,  98,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   496,     -1,  98,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   496,     -1,  98,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_56 ),
};

/* own 12: pl07_sp50 (12 + atck_level) */
const Sint32 pl07_own_12[] = {
	CG_FRAME(     1,          0,    0,    1,   149, 0x3028,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   149,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489, 0x1052,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 15: pl07_sp52 */
const Sint32 pl07_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  67,   25,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489, 0x300b,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  67,   26,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,  67,   25,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,  67,   26,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,  67,   25,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,  67,   26,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,  67,   25,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,  67,   26,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     3,          0,    0,    0,   492,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   492,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_NEXT( pl07_own_15 ),
};

const Sint32 pl07_own_13[] = {
	CG_FRAME(     1,          0,    0,    1,   149, 0x3028,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   149,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   149,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489, 0x1052,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 16: pl07_sp52 */
const Sint32 pl07_own_16[] = {
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  67,   27,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489, 0x300b,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  67,   28,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  67,   27,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  67,   28,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  67,   27,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  67,   28,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  67,   27,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  67,   28,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   492,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   492,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_NEXT( pl07_own_16 ),
};

const Sint32 pl07_own_14[] = {
	CG_FRAME(     1,          0,    0,    1,   149, 0x3028,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   149,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   149,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   149,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489, 0x1052,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 17: pl07_sp52 */
const Sint32 pl07_own_17[] = {
	CG_FRAME(     1,          0,    0,    0,   489,     -1,  67,   29,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   489, 0x300b,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   489,     -1,  67,   30,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   489,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,  67,   29,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,  67,   30,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   491,     -1,  67,   29,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,    0,    0,   491,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   491,     -1,  67,   30,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   491,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     1,          0,    0,    0,   492,     -1,  67,   29,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     1,          0,    0,    0,   492,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     1,          0,    0,    0,   492,     -1,  67,   30,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   492,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_NEXT( pl07_own_17 ),
};

/* own 18: pl07_sp52; own 19: pl07_sp52; own 20: pl07_sp52 */
const Sint32 pl07_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   489, 0x3034,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   489,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   149,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_18_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_18_loop ),
};

const Sint32 pl07_own_57[] = {
	CG_FRAME(     2,          0,    0,    0,   145,     -1,  13,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   145,     -1,  13,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   146,     -1,  13,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_57_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   495, 0x1022,  96,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   496,     -1,  96,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   493,     -1,  96,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   494,     -1,  96,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_57_loop ),
};

const Sint32 pl07_own_60[] = {
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   240,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   507,     -1, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   508,     -1, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   523,     -1, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   508,     -1, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   523,     -1, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 63: pl07_sp70 (63 + atck_level) */
const Sint32 pl07_own_63[] = {
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   240,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     4,          0,    0,    0,   513, 0x3028, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
};

const Sint32 pl07_own_63_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   520,     -1, 102,   95,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   517,     -1, 102,   94,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   518,     -1, 102,   94,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   515,     -1, 102,   95,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1, 102,   95,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1, 102,   94,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   518,     -1, 102,   94,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   519,     -1, 102,   95,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   520,     -1, 102,   95,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1, 102,   94,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   514,     -1, 102,   94,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   515,     -1, 102,   95,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_NEXT( pl07_own_63_loop ),
};

const Sint32 pl07_own_64[] = {
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   240,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     4,          0,    0,    0,   513, 0x3028, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
};

const Sint32 pl07_own_64_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   520,     -1, 102,   97,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   517,     -1, 102,   97,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   518,     -1, 102,   96,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   515,     -1, 102,   96,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1, 102,   97,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1, 102,   97,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   518,     -1, 102,   96,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   519,     -1, 102,   96,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   520,     -1, 102,   97,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1, 102,   97,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   514,     -1, 102,   96,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   515,     -1, 102,   96,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_NEXT( pl07_own_64_loop ),
};

const Sint32 pl07_own_65[] = {
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   240,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     4,          0,    0,    0,   513, 0x3028, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
};

const Sint32 pl07_own_65_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   520,     -1, 102,  102,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   517,     -1, 102,  101,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   518,     -1, 102,  102,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   515,     -1, 102,  101,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1, 102,  102,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1, 102,  101,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   518,     -1, 102,  102,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   519,     -1, 102,  101,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   520,     -1, 102,  102,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1, 102,  101,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   514,     -1, 102,  102,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   515,     -1, 102,  101,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_NEXT( pl07_own_65_loop ),
};

/* own 66: pl07_sp73 (66 + atck_level) */
const Sint32 pl07_own_66[] = {
	CG_FRAME(     8,          0,    0,    0,   508,     -1, 102,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   507,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   521,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   522,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_67[] = {
	CG_FRAME(     8,          0,    0,    0,   508,     -1, 102,  103,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   507,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   521,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   522,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_68[] = {
	CG_FRAME(     8,          0,    0,    0,   508,     -1, 102,  104,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   507,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   521,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   522,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 69: pl07_sp60 (69 + atck_level) */
const Sint32 pl07_own_69[] = {
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_69_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   524, 0x1022,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   525,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    2,   526,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   531,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   528,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   529,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   534,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   535,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   532,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    4,   537,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   538,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   539,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   524,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   525,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   526,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   531,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   528,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    3,   529,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   534,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   535,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   532,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   537,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   538,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   539,     -1,  16,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_NEXT( pl07_own_69_loop ),
};

const Sint32 pl07_own_70[] = {
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_70_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   524, 0x1022,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   525,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    2,   526,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   531,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   528,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   529,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   534,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   535,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   532,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    4,   537,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   538,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   539,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   524,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   525,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   526,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   531,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   528,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    3,   529,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   534,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   535,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   532,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   537,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   538,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   539,     -1,  16,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_NEXT( pl07_own_70_loop ),
};

const Sint32 pl07_own_71[] = {
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   149,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_own_71_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   524, 0x1022,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   525,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    2,   526,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   531,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   528,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   529,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   534,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   535,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   532,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    4,   537,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   538,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   539,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   524,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   525,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   526,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   531,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   528,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    3,   529,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   534,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   535,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1,          0,    0,    1,   532,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     1,          0,    0,    1,   537,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     1,          0,    0,    1,   538,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   539,     -1,  16,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_NEXT( pl07_own_71_loop ),
};

const Sint32 pl07_unused_12[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    1,   541,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   480,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   541,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    19,          0,    0,    1,   480,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   148,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 75: pl07_sp62 (75 + atck_level) */
const Sint32 pl07_own_75[] = {
	CG_FRAME(     1,          0,    0,    0,   539,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   538,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   537,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   532,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   535,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   534,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   529,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   528,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   531,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   526,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   525,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   524,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_own_75 ),
};

/* own 78: pl07_sp63 (78 + atck_level) */
const Sint32 pl07_own_78[] = {
	CG_FRAME(     3,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   408,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl07_unused_13[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   146,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497, 0x1023,  75,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,  75,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   499,     -1,  75,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   500,     -1,  75,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x000070dc,
};

const Sint32 pl07_unused_14[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    1,    0,   239,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    2,    0,   240,     -1,   1,  101,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    3,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    4,    0,   240,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     6,          0,    5,    0,   241,     -1,   1,   97,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    6,    0,   240,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_NEXT( pl07_unused_14 ),
};

const Sint32 pl07_unused_15[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    1,    0,   239,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    2,    0,   240,     -1,   1,   94,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    3,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    4,    0,   240,     -1,   1,   97,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     6,          0,    5,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    6,    0,   240,     -1,   1,   94,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_NEXT( pl07_unused_15 ),
};

const Sint32 pl07_unused_16[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    1,    0,   239,     -1,   1,   94,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    2,    0,   240,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    2,    0,   240,     -1,   1,   97,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    3,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     3,          0,    3,    0,   241,     -1,   1,   94,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     6,          0,    4,    0,   240,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     6,          0,    5,    0,   241,     -1,   1,   97,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    6,    0,   240,     -1,   1,   94,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_NEXT( pl07_unused_16 ),
};

const Sint32 pl07_unused_17[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    1,    0,   239,     -1,   1,   98,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    2,    0,   240,     -1,   1,   98,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    3,    0,   241,     -1,   1,   98,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    4,    0,   240,     -1,   1,   98,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    6,    0,   240,     -1,   1,   98,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl07_unused_17 ),
};

const Sint32 *const pl07_ef_tbl[] = {
	pl07_ef_00, pl07_ef_00, pl07_ef_02, pl07_ef_03, pl07_ef_04, pl07_ef_05,
	pl07_ef_06, pl07_ef_07, pl07_ef_08, pl07_ef_09, pl07_ef_10, pl07_ef_11,
	pl07_ef_12, pl07_ef_13, pl07_ef_14, pl07_ef_15, pl07_ef_16, pl07_ef_17,
	pl07_ef_18, pl07_ef_19, pl07_ef_20, pl07_ef_21, pl07_ef_22, pl07_ef_23,
	pl07_ef_24, pl07_ef_25, pl07_ef_26, pl07_ef_27, pl07_ef_28, pl07_ef_29,
	pl07_ef_30, pl07_ef_31, pl07_ef_32, pl07_ef_33, pl07_ef_34, pl07_ef_35,
	pl07_ef_36, pl07_ef_37, pl07_ef_38, pl07_ef_39, pl07_ef_40, pl07_ef_41,
	pl07_ef_42, pl07_ef_43, pl07_ef_44, pl07_ef_45, pl07_ef_46, pl07_ef_47,
	pl07_ef_48, pl07_ef_49, pl07_ef_50, pl07_ef_51, pl07_ef_52, pl07_ef_53,
	pl07_ef_54, pl07_ef_55, pl07_ef_56, pl07_ef_57, pl07_ef_58, pl07_ef_59,
	pl07_ef_60, pl07_ef_61, pl07_ef_62, pl07_ef_63, pl07_ef_64, pl07_ef_65,
	pl07_ef_66, pl07_ef_67, pl07_ef_68, pl07_ef_69, pl07_ef_70, pl07_ef_70,
	pl07_ef_72, pl07_ef_73, pl07_ef_74, pl07_ef_75, pl07_ef_76, pl07_ef_77,
	pl07_ef_78, pl07_ef_79, pl07_ef_79, pl07_ef_79, pl07_ef_82, pl07_ef_82,
	pl07_ef_82, pl07_ef_82, pl07_ef_82, pl07_ef_82, pl07_ef_82, pl07_ef_82,
	pl07_ef_82, pl07_ef_82, pl07_ef_82, pl07_ef_82, pl07_ef_82, pl07_ef_82,
	pl07_ef_96, pl07_ef_97, pl07_ef_98, pl07_ef_99, pl07_ef_22, pl07_ef_101,
	pl07_ef_102, pl07_ef_103, pl07_ef_17, pl07_ef_105, pl07_ef_106, pl07_ef_107,
	pl07_ef_23, pl07_ef_109, pl07_ef_110, pl07_ef_111, pl07_ef_18, pl07_ef_113,
	pl07_ef_114, pl07_ef_115, pl07_ef_24, pl07_ef_117, pl07_ef_118, pl07_ef_119,
	pl07_ef_19, pl07_ef_121, pl07_ef_122, pl07_ef_123, pl07_ef_25, pl07_ef_125,
	pl07_ef_126, pl07_ef_127, pl07_ef_21, pl07_ef_129, pl07_ef_130, pl07_ef_131,
	pl07_ef_27, pl07_ef_133, pl07_ef_134, pl07_ef_135, pl07_ef_136, pl07_ef_137,
	pl07_ef_137, pl07_ef_137, pl07_ef_137, pl07_ef_137, pl07_ef_137, pl07_ef_143,
	0,
};

const Sint32 pl07_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl07_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl07_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     2,     -1 ),
};

const Sint32 pl07_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     3,     -1 ),
};

const Sint32 pl07_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     4,     -1 ),
};

const Sint32 pl07_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     5,     -1 ),
};

const Sint32 pl07_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     6,     -1 ),
};

const Sint32 pl07_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     7,     -1 ),
};

const Sint32 pl07_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     8,     -1 ),
};

const Sint32 pl07_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     9,     -1 ),
};

const Sint32 pl07_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    10,     -1 ),
};

const Sint32 pl07_ef_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    11,     -1 ),
};

const Sint32 pl07_ef_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    12,     -1 ),
};

const Sint32 pl07_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    13,     -1 ),
};

const Sint32 pl07_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    14,     -1 ),
};

const Sint32 pl07_ef_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    15,     -1 ),
};

const Sint32 pl07_ef_96[] = {
	0x00000002,
	0xffff0020,
};

const Sint32 pl07_ef_97[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    33,     -1 ),
};

const Sint32 pl07_ef_98[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    34,     -1 ),
};

const Sint32 pl07_ef_99[] = {
	0x00000002,
	0xffff0023,
};

const Sint32 pl07_ef_22[] = {
	0x00000002,
	0xffff0024,
};

const Sint32 pl07_ef_101[] = {
	0x00000002,
	0xffff0025,
};

const Sint32 pl07_ef_102[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    38,     -1 ),
};

const Sint32 pl07_ef_103[] = {
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    39,     -1 ),
	CG_NEXT( pl07_ef_16 ),
};

const Sint32 pl07_ef_17[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    40,     -1 ),
};

const Sint32 pl07_ef_105[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    41,     -1 ),
};

const Sint32 pl07_ef_106[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    42,     -1 ),
};

const Sint32 pl07_ef_107[] = {
	0x00000002,
	0xffff002b,
};

const Sint32 pl07_ef_23[] = {
	0x00000002,
	0xffff002c,
};

const Sint32 pl07_ef_109[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    45,     -1 ),
};

const Sint32 pl07_ef_110[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    46,     -1 ),
};

const Sint32 pl07_ef_111[] = {
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    47,     -1 ),
	CG_NEXT( pl07_ef_17 ),
};

const Sint32 pl07_ef_18[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    48,     -1 ),
};

const Sint32 pl07_ef_113[] = {
	0x00000002,
	0xffff0031,
};

const Sint32 pl07_ef_114[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    50,     -1 ),
};

const Sint32 pl07_ef_115[] = {
	0x00000002,
	0xffff0033,
};

const Sint32 pl07_ef_24[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    52,     -1 ),
};

const Sint32 pl07_ef_117[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    53,     -1 ),
};

const Sint32 pl07_ef_118[] = {
	0x00000002,
	0xffff0036,
};

const Sint32 pl07_ef_119[] = {
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    55,     -1 ),
	CG_NEXT( pl07_ef_18 ),
};

const Sint32 pl07_ef_19[] = {
	0x00000002,
	0xffff0038,
};

const Sint32 pl07_ef_121[] = {
	0x00000002,
	0xffff0039,
};

const Sint32 pl07_ef_122[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    58,     -1 ),
};

const Sint32 pl07_ef_123[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    59,     -1 ),
};

const Sint32 pl07_ef_25[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    60,     -1 ),
};

const Sint32 pl07_ef_125[] = {
	0x00000002,
	0xffff003d,
};

const Sint32 pl07_ef_126[] = {
	0x00000002,
	0xffff003e,
};

const Sint32 pl07_ef_127[] = {
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    63,     -1 ),
	CG_NEXT( pl07_ef_19 ),
};

const Sint32 pl07_ef_20[] = {
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   2,    0,   0,     0,  65,     0,  -1,      255,     2,      0,    0,     0 ),
	CG_FRAME(    66,          0,   -1,   -1,     2, 0x0000,  67,    0, 255,    -1,   1,     0,   0,        0,    68,      0,  255,   255 ),
};

const Sint32 pl07_ef_26[] = {
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   2,    0,   0,     0,  69,     0,  -1,      255,     2,      0,    0,     0 ),
	0xffff0046,
	0x00008002,
	0xffff0047,
	0x00007708,
};

const Sint32 pl07_ef_21[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    72,     -1 ),
};

const Sint32 pl07_ef_129[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    73,     -1 ),
};

const Sint32 pl07_ef_130[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    74,     -1 ),
};

const Sint32 pl07_ef_131[] = {
	0x00000002,
	0xffff004b,
};

const Sint32 pl07_ef_27[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    76,     -1 ),
};

const Sint32 pl07_ef_133[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    77,     -1 ),
};

const Sint32 pl07_ef_134[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    78,     -1 ),
};

const Sint32 pl07_ef_135[] = {
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    79,     -1 ),
	CG_NEXT( pl07_ef_21 ),
};

const Sint32 pl07_ef_28[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   278,     -1 ),
};

const Sint32 pl07_ef_29[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   279,     -1 ),
};

const Sint32 pl07_ef_30[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   280,     -1 ),
};

const Sint32 pl07_ef_31[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   289,     -1 ),
};

const Sint32 pl07_ef_32[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   290,     -1 ),
};

const Sint32 pl07_ef_33[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   291,     -1 ),
};

const Sint32 pl07_ef_34[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   300,     -1 ),
};

const Sint32 pl07_ef_35[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   301,     -1 ),
};

const Sint32 pl07_ef_36[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   302,     -1 ),
};

const Sint32 pl07_ef_37[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   311,     -1 ),
};

const Sint32 pl07_ef_38[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   312,     -1 ),
};

const Sint32 pl07_ef_39[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   313,     -1 ),
};

const Sint32 pl07_ef_40[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   314,     -1 ),
};

const Sint32 pl07_ef_41[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   315,     -1 ),
};

const Sint32 pl07_ef_42[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   316,     -1 ),
};

const Sint32 pl07_ef_43[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   317,     -1 ),
};

const Sint32 pl07_ef_44[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   318,     -1 ),
};

const Sint32 pl07_ef_45[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   319,     -1 ),
};

const Sint32 pl07_ef_46[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   320,     -1 ),
};

const Sint32 pl07_ef_47[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   321,     -1 ),
};

const Sint32 pl07_ef_48[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   326,     -1 ),
};

const Sint32 pl07_ef_49[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   327,     -1 ),
};

const Sint32 pl07_ef_50[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   328,     -1 ),
};

const Sint32 pl07_ef_51[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   337,     -1 ),
};

const Sint32 pl07_ef_52[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   338,     -1 ),
};

const Sint32 pl07_ef_53[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   339,     -1 ),
};

const Sint32 pl07_ef_54[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   340,     -1 ),
};

const Sint32 pl07_ef_55[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   341,     -1 ),
};

const Sint32 pl07_ef_56[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   342,     -1 ),
};

const Sint32 pl07_ef_57[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   343,     -1 ),
};

const Sint32 pl07_ef_58[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   344,     -1 ),
};

const Sint32 pl07_ef_59[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   345,     -1 ),
};

const Sint32 pl07_ef_60[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   346,     -1 ),
};

const Sint32 pl07_ef_61[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   347,     -1 ),
};

const Sint32 pl07_ef_62[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   275,     -1 ),
};

const Sint32 pl07_ef_63[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   276,     -1 ),
};

const Sint32 pl07_ef_64[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   277,     -1 ),
};

const Sint32 pl07_ef_65[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   277,     -1 ),
};

const Sint32 pl07_ef_66[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   267,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   268,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   269,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   270,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   271,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   272,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   273,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   274,     -1 ),
	CG_NEXT( pl07_ef_66 ),
};

const Sint32 pl07_ef_67[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   281,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   282,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   283,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   284,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   285,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   286,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   287,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   288,     -1 ),
	CG_NEXT( pl07_ef_67 ),
};

const Sint32 pl07_ef_68[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   329,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   330,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   331,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   332,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   333,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   334,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   335,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   336,     -1 ),
	CG_NEXT( pl07_ef_68 ),
};

const Sint32 pl07_ef_69[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   292,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   293,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   294,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   295,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   296,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   297,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   298,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   299,     -1 ),
	CG_NEXT( pl07_ef_69 ),
};

const Sint32 pl07_ef_70[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   303,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   304,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   305,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   306,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   307,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   308,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   309,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   310,     -1 ),
	CG_NEXT( pl07_ef_70 ),
};

const Sint32 pl07_ef_72[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   110,     -1 ),
};

const Sint32 pl07_ef_73[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   125,     -1 ),
};

const Sint32 pl07_ef_74[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   133,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   134,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   135,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   136,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   137,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   138,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   139,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   140,     -1 ),
};

const Sint32 pl07_ef_75[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    80,     -1 ),
};

const Sint32 pl07_ef_76[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    81,     -1 ),
};

const Sint32 pl07_ef_77[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    82,     -1 ),
};

const Sint32 pl07_ef_78[] = {
	CG_EF_FRAME(     2,          0,    0,    1,    88,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,    89,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,    90,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,    91,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,    92,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,    93,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,    94,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    1,    95,     -1 ),
	CG_NEXT( pl07_ef_78 ),
};

const Sint32 pl07_ef_79[] = {
	CG_EF_FRAME(     1,          0,    0,    1,    16,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    17,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    18,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    19,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    20,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    21,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    22,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    23,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    24,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    25,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    26,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    27,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    28,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    29,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    30,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    1,    31,     -1 ),
	CG_NEXT( pl07_ef_79 ),
};

const Sint32 pl07_ef_82[] = {
	0x000040ff,
	0xffff0142,
	0x00000002,
	0xffff0143,
};

const Sint32 pl07_ef_136[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   548,     -1 ),
};

const Sint32 pl07_ef_137[] = {
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1 ),
	CG_NEXT( pl07_ef_137 ),
};

const Sint32 pl07_ef_143[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   149,     -1 ),
};

const Sint32 *const pl07_shot_tbl[] = {
	pl07_shot_00, pl07_shot_01, pl07_shot_02, pl07_shot_03, pl07_shot_04, pl07_shot_05,
	pl07_shot_06, pl07_shot_07, pl07_shot_08, pl07_shot_09, pl07_shot_10, pl07_shot_11,
	pl07_shot_12, pl07_shot_13, pl07_shot_14, pl07_shot_15, pl07_shot_16, pl07_shot_17,
	0,
};

const Sint32 pl07_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    33,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    39,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_00 ),
};

const Sint32 pl07_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    33,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    39,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_01 ),
};

const Sint32 pl07_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    33,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    39,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_02 ),
};

const Sint32 pl07_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    43,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    47,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_03 ),
};

const Sint32 pl07_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    43,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    47,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_04 ),
};

const Sint32 pl07_shot_05[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    43,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    47,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_05 ),
};

const Sint32 pl07_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,    48,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    49,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    50,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    52,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    53,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    54,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    55,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_06 ),
};

const Sint32 pl07_shot_07[] = {
	CG_FRAME(     2,          0,    0,    0,    48,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    49,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    50,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    52,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    53,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    54,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    55,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_07 ),
};

const Sint32 pl07_shot_08[] = {
	CG_FRAME(     2,          0,    0,    0,    48,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    49,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    50,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    52,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    53,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    54,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    55,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_08 ),
};

const Sint32 pl07_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    63,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_09 ),
};

const Sint32 pl07_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    63,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_10 ),
};

const Sint32 pl07_shot_11[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    63,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_11 ),
};

const Sint32 pl07_shot_12[] = {
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    68,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    71,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_12 ),
};

const Sint32 pl07_shot_13[] = {
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    68,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    71,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_13 ),
};

const Sint32 pl07_shot_14[] = {
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    68,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    71,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_14 ),
};

const Sint32 pl07_shot_15[] = {
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    79,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_15 ),
};

const Sint32 pl07_shot_16[] = {
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    79,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_16 ),
};

const Sint32 pl07_shot_17[] = {
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    79,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl07_shot_17 ),
};
